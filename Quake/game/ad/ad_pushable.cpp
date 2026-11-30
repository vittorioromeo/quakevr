// ad_pushable.cpp -- the game code of QuakeC's ad/ad_pushable.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_pushable.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int oldorigin = 13;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int movedir_z = 98;
constexpr int ad_move_state = 3402;
constexpr int ad_move_state_y = 3403;
constexpr int nextthink = 46;
constexpr int ad_pain_finished = 3035;
constexpr int ad_idletimer = 3504;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int particle = 42;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_pushable_push = 10003;
constexpr int ad_func_pushable_solid = 10004;
constexpr int ad_func_pushable_movement = 10005;
constexpr int ad_func_pushable_touch = 10006;
constexpr int ad_func_pushable_pain = 10007;
constexpr int ad_func_pushable_death = 10008;
constexpr int ad_pushable_controller_think = 10009;
constexpr int ad_func_pushable_controller_setup = 10010;
constexpr int ad_func_pushable_use = 10011;
constexpr int ad_func_pushable_reset = 10012;
constexpr int ad_func_pushable_off = 10013;
constexpr int ad_func_pushable_on = 10014;
constexpr int ad_func_pushable = 10015;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_pushable.qc:93
void ad_func_pushable_push ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_push, 7);
	const Ent self = game::self ();
	// self.movetype = ad_MOVETYPE_STEP; // Default monster move type
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX; // Discrete movement stepping
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.state = ad_STATE_PUSH;  // Can be moved by player
	self.set (&qfields::state, G->TRUE_);
	// };
}

// ad/ad_pushable.qc:101
void ad_func_pushable_solid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_solid, 9);
	const Ent self = game::self ();
	// self.movetype = ad_MOVETYPE_PUSH; // Blocks projectiles
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;   // Square bounding box
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.state = ad_STATE_SOLID;  // No world interaction
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.ad_inpain = ad_FALSE;   // Reset touch flag
	self.set (&qfields::ad_inpain, 0.0f);
	// };
}

// ad/ad_pushable.qc:110
void ad_func_pushable_movement ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_movement, 4);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.oldorigin == self.origin && !self.ad_inpain) return;
	t0 = qveq(self->oldorigin, self->origin);
	if (QI(t0))
	{
		t1 = !self->ad_inpain;
	}
	if (t0 && t1)
	{
		return;
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.ad_inpain = ad_FALSE;
	self.set (&qfields::ad_inpain, 0.0f);
	// if (self.ad_attack_finished < time && self.state == ad_STATE_PUSH) {
	t0 = self->ad_attack_finished < G->time;
	if (QI(t0))
	{
		t1 = self->state == G->TRUE_;
	}
	if (t0 && t1)
	{
		// self.ad_attack_finished = time + self.waitmin + (random()*self.waitmin);
		t0 = G->time + self->waitmin;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * self->waitmin);
		self.set (&qfields::ad_attack_finished, t0);
		// self.lefty = self.ad_meleeattack;
		self.set (&qfields::lefty, self->ad_meleeattack);
		// while (self.lefty == self.ad_meleeattack) {
		for (;;)
		{
			frame.loop (4);
			if (!(self->lefty == self->ad_meleeattack)) break;
			// self.lefty = rint(random()*3);
			F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
			self.set (&qfields::lefty, F(OFS_RETURN));
		}
		// }
		// self.ad_meleeattack = self.lefty;
		self.set (&qfields::ad_meleeattack, self->lefty);
		// if (self.ad_meleeattack == 1)
		if (self->ad_meleeattack == 1.0f)
		{
			// sound (self, ad_CHAN_AUTO, self.noise1, 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(self->noise1.bits ()), 1.0f, G->TRUE_);
			// else if (self.ad_meleeattack == 2)
		}
		else if (self->ad_meleeattack == 2.0f)
		{
			// sound (self, ad_CHAN_AUTO, self.noise2, 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(self->noise2.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_AUTO, self.noise3, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->cVR_OffHand, QI(self->noise3.bits ()), 1.0f, G->TRUE_);
			// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		}
	}
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.velocity_x = self.ad_finaldest_x * self.speed;
	t0 = self->ad_finaldest.x * self->speed;
	QSETF(G->self, fld::velocity_x, 458538, t0);
	// self.velocity_y = self.ad_finaldest_y * self.speed;
	t0 = self->ad_finaldest.y * self->speed;
	QSETF(G->self, fld::velocity_y, 458543, t0);
	// if (!(self.spawnflags & ad_PUSH_NOFLRCHECK)) {
	if (!QI((float)((int)self->spawnflags & (int)G->FL_CLIENT_)))
	{
		// makevectors(self.finalangle);
		QBUILTIN(qb::makevectors, self->finalangle);
		// self.movedir = normalize(v_forward);
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		self.set (&qfields::movedir, QV(OFS_RETURN));
		// self.movedir_z = 0;
		QSETF(G->self, fld::movedir_z, 458554, 0.0f);
		// self.ad_bbmins = self.origin + self.mins;
		self.set (&qfields::ad_bbmins, self->origin + self->mins);
		// self.ad_bbmaxs = self.origin + self.maxs;
		self.set (&qfields::ad_bbmaxs, self->origin + self->maxs);
		// self.ad_move_state = self.ad_bbmins;
		self.set (&qfields::ad_move_state, self->ad_bbmins);
		// self.ad_move_state_x = self.ad_move_state_x + (self.size_x*0.5);
		t0 = self->ad_move_state.x + (self->size.x * 0.5f);
		QSETF(G->self, fld::ad_move_state, 458573, t0);
		// self.ad_move_state_y = self.ad_move_state_y + (self.size_y*0.5);
		t0 = self->ad_move_state.y + (self->size.y * 0.5f);
		QSETF(G->self, fld::ad_move_state_y, 458579, t0);
		// traceline(self.ad_move_state, self.ad_move_state+'0 0 -1024', ad_FALSE, self);
		QBUILTIN(qb::traceline, self->ad_move_state, self->ad_move_state + glm::vec3(0.0f, 0.0f, -1024.0f), G->cVR_OffHand, G->self);
		// self.t_length = fabs(trace_endpos_z - self.ad_move_state_z);
		F(OFS_RETURN) = qbi::fabs(G->trace_endpos.z - self->ad_move_state.z);
		self.set (&qfields::t_length, F(OFS_RETURN));
		// if (self.t_length > 0) {
		if (self->t_length > 0.0f)
		{
			// self.velocity = self.velocity + (self.movedir*self.t_width);
			v0 = self->velocity + (self->movedir * self->t_width);
			QSETV3(G->self, fld::velocity_x, 458601, v0);
			// self.think = ad_func_pushable_movement;
			self.set (&qfields::think, G->ad_func_pushable_movement);
			// self.nextthink = time + 0.05;
			self.set (&qfields::nextthink, G->time + 0.0500000007f);
		}
		// };
	}
}

// ad/ad_pushable.qc:180
void ad_func_pushable_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_touch, 4);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_FUNCPUSHABLE && other.state == ad_STATE_PUSH) {
	if (E(G->other)->ad_classtype == G->ad_CT_FUNCPUSHABLE && E(G->other)->state == G->TRUE_)
	{
		// ad_func_pushable_solid();
		qc::ad_func_pushable_solid();
		// return;
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// self.ad_inpain = ad_TRUE;
	self.set (&qfields::ad_inpain, G->TRUE_);
	// self.ad_pain_finished = time + 0.5;
	t1 = QF(QCPP_ADDRESS(G->self, fld::ad_pain_finished, 458630));
	QCPP_STOREP(QI(t1), QI(G->time + 0.5f));
	// if (self.ad_message2 != "" && self.ad_idletimer < time) {
	t0 = QCPP_SNE(self->ad_message2, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = self->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// if (self.wait > 0) self.ad_idletimer = time + self.wait;
		if (self->wait > 0.0f)
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_idletimer, 458644));
			QCPP_STOREP(QI(t1), QI(G->time + self->wait));
		}
		// ad_centerprint(other, self.ad_message2);
		qc::ad_centerprint(G->other.ofs (), QI(self->ad_message2.bits ()));
		// if (self.wait < 0) self.ad_message2 = "";
		if (self->wait < 0.0f)
		{
			self.set (&qfields::ad_message2, game::Str (QSTR(53425, "")));
		}
		// if (self.ad_oldenemy != other || self.ad_meleetimer < time) {
	}
	if (self->ad_oldenemy != G->other || self->ad_meleetimer < G->time)
	{
		// self.ad_oldenemy = other;
		self.set (&qfields::ad_oldenemy, G->other);
		// self.dest1 = self.ad_oldenemy.origin;
		v0 = E(self->ad_oldenemy)->origin;
		self.set (&qfields::dest1, v0);
		// self.dest2 = self.ad_oldenemy.view_ofs;
		v0 = E(self->ad_oldenemy)->view_ofs;
		self.set (&qfields::dest2, v0);
		// self.ad_meleetimer = time + 0.01;
		self.set (&qfields::ad_meleetimer, G->time + 0.00999999978f);
	}
	// self.finalangle = self.ad_oldenemy.angles;
	v0 = E(self->ad_oldenemy)->angles;
	self.set (&qfields::finalangle, v0);
	// self.ad_finaldest = self.ad_oldenemy.velocity;
	v0 = E(self->ad_oldenemy)->velocity;
	self.set (&qfields::ad_finaldest, v0);
	// self.ad_pos3 = self.dest1 - self.dest2;
	self.set (&qfields::ad_pos3, self->dest1 - self->dest2);
	// self.ad_bbmins = self.origin + self.mins;
	self.set (&qfields::ad_bbmins, self->origin + self->mins);
	// self.ad_bbmaxs = self.origin + self.maxs;
	self.set (&qfields::ad_bbmaxs, self->origin + self->maxs);
	// if (self.ad_pos3_z >= self.ad_bbmaxs_z)
	if (self->ad_pos3.z >= self->ad_bbmaxs.z)
	{
		// ad_func_pushable_solid();  // Stop the bmodel interacting with player
		qc::ad_func_pushable_solid();
		// };
		return;
	}
	// ad_func_pushable_push();  // bmodel can be moved (again)
	qc::ad_func_pushable_push();
	// ad_func_pushable_movement(); // Move the pushable block
	qc::ad_func_pushable_movement();
	// };
}

// ad/ad_pushable.qc:249
void ad_func_pushable_pain (int ad_inflictor, int, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_pain, 3);
	const Ent self = game::self ();
	float ad_loop_count = F(77147); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 ad_vel, v0;
	// if (!(self.spawnflags & ad_PUSH_DAMAGE)) {self.health = ad_MEGADEATH; return;}
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		self.set (&qfields::health, G->ad_MEGADEATH);
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// makevectors(ad_inflictor.angles);
	QBUILTIN(qb::makevectors, E(ad_inflictor)->angles);
	// ad_vel = -v_up*2;
	ad_vel = (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 2.0f;
	// while(ad_loop_count < 4) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_loop_count < 4.0f)) break;
		// particle (ad_inflictor.origin, ad_vel*0.1, self.ad_bleedcolour + rint(random()*7), ad_damage);
		v0 = ad_vel * 0.100000001f;
		t0 = self->ad_bleedcolour;
		t0 = t0 + qbi::rint(qbi::random() * 7.0f);
		QBUILTIN(qb::particle, E(ad_inflictor)->origin, v0, t0, ad_damage);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
}

// ad/ad_pushable.qc:270
void ad_func_pushable_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_death, 3);
	float t0;
	int t1;
	// if (!(self.spawnflags & ad_PUSH_DAMAGE)) {self.health = ad_MEGADEATH; return;}
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		game::self ().set (&qfields::health, G->ad_MEGADEATH);
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
	QSETV3(G->self, fld::oldorigin, 458750, QV(OFS_RETURN));
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// self.enemy = find (world, targetname, self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->ad_target2.bits ());
		game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (self.enemy.ad_classtype == ad_CT_FUNCBREAKSPN) {
		if (E(E(G->self)->enemy)->ad_classtype == G->ad_CT_FUNCBREAKSPN)
		{
			// self.enemy.origin = self.oldorigin;
			Ent (E(G->self)->enemy).set (&qfields::origin, E(G->self)->oldorigin);
			// setorigin(self.enemy, self.enemy.origin);
			QBUILTIN(qb::setorigin, E(G->self)->enemy.bits (), E(E(G->self)->enemy)->origin);
			// self.enemy.ad_brkvol = self.size;
			Ent (E(G->self)->enemy).set (&qfields::ad_brkvol, E(G->self)->size);
			// ad_trigger_ent(self.enemy, self.ad_activate);
			qc::ad_trigger_ent(QI(E(G->self)->enemy.bits ()), QI(E(G->self)->ad_activate.bits ()));
		}
		// if (self.ad_death_dmg > 0) {
	}
	if (E(G->self)->ad_death_dmg > 0.0f)
	{
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->oldorigin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->oldorigin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->oldorigin.z);
		// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.oldorigin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->TRUE_, E(G->self)->oldorigin, G->ad_SOUND_REXP3);
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self.ofs (), G->self.ofs (), E(G->self)->ad_death_dmg, G->world.ofs (), G->FL_CLIENT_);
	}
	// if (self.ad_deathtarget != "") ad_trigger_strs(self.ad_deathtarget, self.ad_activate);
	if (QI(QCPP_SNE(E(G->self)->ad_deathtarget, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(E(G->self)->ad_deathtarget.bits ()), QI(E(G->self)->ad_activate.bits ()));
	}
	// if (self.target != "") ad_trigger_strs(self.target, self.ad_activate);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(E(G->self)->target.bits ()), QI(E(G->self)->ad_activate.bits ()));
	}
	// if (self.ad_activate.flags & ad_FL_CLIENT && self.message != "")
	t0 = (float)((int)E(E(G->self)->ad_activate)->flags & (int)G->FL_CLIENT_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SNE(E(G->self)->message, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// ad_centerprint (self.ad_activate, self.message);
		qc::ad_centerprint(QI(E(G->self)->ad_activate.bits ()), QI(E(G->self)->message.bits ()));
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.target = self.ad_deathtarget = self.message = "";
		game::self ().set (&qfields::message, game::Str (QSTR(53425, "")));
		game::self ().set (&qfields::ad_deathtarget, game::Str (QSTR(53425, "")));
		game::self ().set (&qfields::target, game::Str (QSTR(53425, "")));
	}
	// self.ad_move_state = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
	QSETV3(G->self, fld::ad_move_state, 458843, QV(OFS_RETURN));
	// traceline(self.ad_move_state, self.ad_move_state + '0 0 1024', ad_FALSE, self);
	QBUILTIN(qb::traceline, E(G->self)->ad_move_state, E(G->self)->ad_move_state + glm::vec3(0.0f, 0.0f, 1024.0f), G->cVR_OffHand, G->self);
	// if (trace_ent != self && trace_ent.ad_classtype == ad_CT_FUNCPUSHABLE)
	t0 = G->trace_ent != G->self;
	if (QI(t0))
	{
		t1 = QI(E(G->trace_ent)->ad_classtype == G->ad_CT_FUNCPUSHABLE);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_ent(trace_ent, self);
		qc::ad_trigger_ent(G->trace_ent.ofs (), G->self.ofs ());
	}
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
}

// ad/ad_pushable.qc:338
void ad_pushable_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pushable_controller_think, 10);
	const Ent self = game::self ();
	int t0, t1;
	// self.think = ad_pushable_controller_think;
	self.set (&qfields::think, G->ad_pushable_controller_think);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 458867);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(self->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.owner.ad_pain_finished > time && self.owner.state == ad_STATE_PUSH) {
	t0 = QI(E(self->owner)->ad_pain_finished > G->time);
	if (t0)
	{
		t1 = QI(E(self->owner)->state == G->TRUE_);
	}
	if (QF(t0) && QF(t1))
	{
		// if (self.owner.alpha > self.owner.ad_waitmin2) {
		if (!(E(self->owner)->alpha > E(self->owner)->ad_waitmin2)) goto s458913;
		// self.owner.alpha = self.owner.alpha - 0.01;
		Ent (self->owner).set (&qfields::alpha, E(self->owner)->alpha - 0.00999999978f);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
		// };
		return;
	}
	// if (self.owner.alpha < 1.00) {
	if (E(self->owner)->alpha < 1.0f)
	{
		// self.owner.alpha = self.owner.alpha + 0.01;
		Ent (self->owner).set (&qfields::alpha, E(self->owner)->alpha + 0.00999999978f);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	}
	// };
s458913:
}

// ad/ad_pushable.qc:365
void ad_func_pushable_controller_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_controller_setup, 2);
	const Ent self = game::self ();
	int t0;
	// if (!self.ad_attachment) self.ad_attachment = spawn();
	if (!self->ad_attachment)
	{
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
	}
	// self.ad_attachment.owner = self;
	Ent (self->ad_attachment).set (&qfields::owner, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	Ent (self->ad_attachment).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
	// self.ad_attachment.origin = ad_bmodel_origin(self);
	t0 = self->ad_attachment.ofs ();
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
	Ent (t0).set (&qfields::origin, QV(OFS_RETURN));
	// setorigin(self.ad_attachment, self.ad_attachment.origin);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), E(self->ad_attachment)->origin);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_attachment.think = ad_pushable_controller_think;
	Ent (self->ad_attachment).set (&qfields::think, G->ad_pushable_controller_think);
	// self.ad_attachment.nextthink = time + 0.1;
	Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_pushable.qc:388
void ad_func_pushable_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_use, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) ad_entity_state_on();
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		qc::ad_entity_state_on();
		// };
		return;
	}
	// ad_func_pushable_push();
	qc::ad_func_pushable_push();
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	game::self ().set (&qfields::flags, t0);
	// self.velocity_z = self.t_width;
	QSETF(G->self, fld::velocity_z, 458965, E(G->self)->t_width);
	// };
}

// ad/ad_pushable.qc:402
void ad_func_pushable_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_reset, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// setorigin(self, ad_VEC_ORIGIN);
	QBUILTIN(qb::setorigin, G->self, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity_x, 458978, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_pushable.qc:415
void ad_func_pushable_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_off, 3);
	const Ent self = game::self ();
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// };
}

// ad/ad_pushable.qc:429
void ad_func_pushable_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable_on, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// ad_func_pushable_push();
	qc::ad_func_pushable_push();
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// if (!self.ad_attachment) ad_func_pushable_controller_setup();
	if (!self->ad_attachment)
	{
		qc::ad_func_pushable_controller_setup();
	}
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// if (!(self.spawnflags & ad_PUSH_FLOATING)) {
	if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// self.origin_z = self.origin_z + 4;
		QSETF(G->self, fld::origin_z, 459028, self->origin.z + 4.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
		self.set (&qfields::flags, t0);
		// };
		return;
	}
	// else ad_func_pushable_solid();
	qc::ad_func_pushable_solid();
	// };
}

// ad/ad_pushable.qc:460
void ad_func_pushable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pushable, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.style < ad_PTYPE_ROCK || self.style > ad_PTYPE_CUSTOM)
	if (E(G->self)->style < G->TRUE_ || E(G->self)->style > G->MOVETYPE_BOUNCE_)
	{
		// self.style = ad_PTYPE_ROCK;
		game::self ().set (&qfields::style, G->TRUE_);
	}
	// if (self.style == ad_PTYPE_WOOD) {
	if (E(G->self)->style == G->VR_ATT_DAGGER_)
	{
		// self.noise1 = ad_SOUND_PUSH_WOOD1;
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_WOOD1));
		// self.noise2 = ad_SOUND_PUSH_WOOD2;
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_WOOD2));
		// self.noise3 = ad_SOUND_PUSH_WOOD3;
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_WOOD3));
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 112;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 112.0f);
		}
		// else if (self.style == ad_PTYPE_GLASS) {
	}
	else if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.noise1 = ad_SOUND_PUSH_GLASS1;
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_GLASS1));
		// self.noise2 = ad_SOUND_PUSH_GLASS2;
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_GLASS2));
		// self.noise3 = ad_SOUND_PUSH_GLASS3;
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_GLASS3));
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 96;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 96.0f);
		}
		// else if (self.style == ad_PTYPE_METAL) {
	}
	else if (E(G->self)->style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.noise1 = ad_SOUND_PUSH_METAL1;
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_METAL1));
		// self.noise2 = ad_SOUND_PUSH_METAL2;
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_METAL2));
		// self.noise3 = ad_SOUND_PUSH_METAL3;
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_METAL3));
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 80;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 80.0f);
		}
		// else if (self.style == ad_PTYPE_BRICK) {
	}
	else if (E(G->self)->style == G->AID_LAVA_NAILS_)
	{
		// self.noise1 = ad_SOUND_PUSH_BRICK1;
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_BRICK1));
		// self.noise2 = ad_SOUND_PUSH_BRICK2;
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_BRICK2));
		// self.noise3 = ad_SOUND_PUSH_BRICK3;
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_BRICK3));
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 80;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 80.0f);
		}
		// else if (self.style == ad_PTYPE_CUSTOM) {
	}
	else if (E(G->self)->style == G->MOVETYPE_BOUNCE_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
		{
			game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 1;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 1.0f);
		}
		// else {
		// self.noise1 = ad_SOUND_PUSH_ROCK1;
	}
	else
	{
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_PUSH_ROCK1));
		// self.noise2 = ad_SOUND_PUSH_ROCK2;
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_PUSH_ROCK2));
		// self.noise3 = ad_SOUND_PUSH_ROCK3;
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_PUSH_ROCK3));
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 80;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			game::self ().set (&qfields::ad_bleedcolour, 80.0f);
		}
		// precache_sound (self.noise1);
	}
	QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, E(G->self)->noise3.bits ());
	// self.ad_classtype = ad_CT_FUNCPUSHABLE;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCPUSHABLE);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// self.mangle = self.angles;
	game::self ().set (&qfields::mangle, E(G->self)->angles);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		game::self ().set (&qfields::speed, 1.0f);
	}
	// if (!self.wait) self.wait = 2;
	if (!QI(E(G->self)->wait))
	{
		game::self ().set (&qfields::wait, 2.0f);
	}
	// if (!self.waitmin) self.waitmin = 0.5;
	if (!QI(E(G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 0.5f);
	}
	// self.waitmin = self.waitmin * 0.5;
	game::self ().set (&qfields::waitmin, E(G->self)->waitmin * 0.5f);
	// self.state = ad_STATE_PUSH;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.ad_pain_finished = -1;
	game::self ().set (&qfields::ad_pain_finished, -1.0f);
	// if (!self.ad_waitmin2) self.ad_waitmin2 = 0.6;
	if (!QI(E(G->self)->ad_waitmin2))
	{
		game::self ().set (&qfields::ad_waitmin2, 0.600000024f);
	}
	// self.alpha = 1;
	game::self ().set (&qfields::alpha, 1.0f);
	// self.ad_th_pain = ad_func_pushable_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_func_pushable_pain);
	// self.ad_th_die = ad_func_pushable_death;
	game::self ().set (&qfields::ad_th_die, G->ad_func_pushable_death);
	// if (self.health <= 0) {
	if (E(G->self)->health <= 0.0f)
	{
		// if (self.spawnflags & ad_PUSH_DAMAGE) self.health = 1;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			game::self ().set (&qfields::health, 1.0f);
			// else self.health = ad_MEGADEATH;
		}
		else
		{
			game::self ().set (&qfields::health, G->ad_MEGADEATH);
			// self.max_health = self.health;
		}
	}
	game::self ().set (&qfields::max_health, E(G->self)->health);
	// ad_func_pushable_solid();
	qc::ad_func_pushable_solid();
	// setmodel(self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// setorigin(self, ad_VEC_ORIGIN);
	QBUILTIN(qb::setorigin, G->self, G->VEC_ORIGIN_);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.t_width = rint((self.size_x + self.size_y) * 0.5);
	F(OFS_RETURN) = qbi::rint((E(G->self)->size.x + E(G->self)->size.y) * 0.5f);
	game::self ().set (&qfields::t_width, F(OFS_RETURN));
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.use = ad_entity_state_use;
	game::self ().set (&qfields::use, G->ad_entity_state_use);
	// self.ad_estate_use = ad_func_pushable_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_pushable_use);
	// self.ad_estate_on = ad_func_pushable_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_pushable_on);
	// self.ad_estate_off = ad_func_pushable_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_pushable_off);
	// self.ad_estate_reset = ad_func_pushable_reset;
	game::self ().set (&qfields::ad_estate_reset, G->ad_func_pushable_reset);
	// self.touch = ad_func_pushable_touch;
	game::self ().set (&qfields::touch, G->ad_func_pushable_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_pushable_push ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_push ();
	QCPP_DONEG();
}
void ad_func_pushable_solid ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_solid ();
	QCPP_DONEG();
}
void ad_func_pushable_movement ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_movement ();
	QCPP_DONEG();
}
void ad_func_pushable_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_touch ();
	QCPP_DONEG();
}
void ad_func_pushable_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_func_pushable_death ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_death ();
	QCPP_DONEG();
}
void ad_pushable_controller_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_pushable_controller_think ();
	QCPP_DONEG();
}
void ad_func_pushable_controller_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_controller_setup ();
	QCPP_DONEG();
}
void ad_func_pushable_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_use ();
	QCPP_DONEG();
}
void ad_func_pushable_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_reset ();
	QCPP_DONEG();
}
void ad_func_pushable_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_off ();
	QCPP_DONEG();
}
void ad_func_pushable_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable_on ();
	QCPP_DONEG();
}
void ad_func_pushable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pushable ();
	QCPP_DONEG();
}
} // namespace qct
