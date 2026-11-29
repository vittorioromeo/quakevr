// ad_pushable.cpp -- the game code of QuakeC's ad/ad_pushable.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int state = 529;
constexpr int ad_inpain = 3065;
constexpr int oldorigin = 13;
constexpr int ad_attack_finished = 3034;
constexpr int lefty = 471;
constexpr int ad_meleeattack = 3453;
constexpr int flags = 76;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int movedir = 96;
constexpr int movedir_z = 98;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_move_state = 3402;
constexpr int ad_move_state_y = 3403;
constexpr int t_length = 500;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_pain_finished = 3035;
constexpr int ad_idletimer = 3504;
constexpr int ad_message2 = 3217;
constexpr int ad_oldenemy = 3030;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int ad_meleetimer = 3455;
constexpr int finalangle = 524;
constexpr int ad_finaldest = 3068;
constexpr int ad_pos3 = 3075;
constexpr int health = 48;
constexpr int targetname = 91;
constexpr int enemy = 75;
constexpr int origin = 10;
constexpr int ad_brkvol = 3364;
constexpr int message = 99;
constexpr int ad_deathtarget = 3524;
constexpr int target = 90;
constexpr int alpha = 662;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int ad_estate = 3338;
constexpr int takedamage = 59;
constexpr int spawnflags = 89;
constexpr int origin_z = 12;
constexpr int style = 461;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int noise3 = 104;
constexpr int ad_bleedcolour = 3243;
constexpr int ad_classgroup = 3227;
constexpr int ad_bsporigin = 3191;
constexpr int mdl = 496;
constexpr int mangle = 497;
constexpr int angles = 19;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int waitmin = 537;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int max_health = 79;
constexpr int t_width = 501;
constexpr int use = 43;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_reset = 3344;
constexpr int touch = 42;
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
} // namespace

namespace qc
{

// ad/ad_pushable.qc:93
void ad_func_pushable_push ()
{
	QCPP_ENTERF(10003, 7);
	// self.movetype = ad_MOVETYPE_STEP; // Default monster move type
	QSETF(G->self, fld::movetype, 458428, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX; // Discrete movement stepping
	QSETF(G->self, fld::solid, 458430, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.state = ad_STATE_PUSH;  // Can be moved by player
	QSETF(G->self, fld::state, 458432, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:101
void ad_func_pushable_solid ()
{
	QCPP_ENTERF(10004, 9);
	// self.movetype = ad_MOVETYPE_PUSH; // Blocks projectiles
	QSETF(G->self, fld::movetype, 458435, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;   // Square bounding box
	QSETF(G->self, fld::solid, 458437, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.state = ad_STATE_SOLID;  // No world interaction
	QSETF(G->self, fld::state, 458439, G->VR_ATT_DAGGER_);
	// self.ad_inpain = ad_FALSE;   // Reset touch flag
	QSETF(G->self, fld::ad_inpain, 458441, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:110
void ad_func_pushable_movement ()
{
	QCPP_ENTERF(10005, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.oldorigin == self.origin && !self.ad_inpain) return;
	t0 = qveq(E(G->self)->oldorigin, E(G->self)->origin);
	if (QI(t0))
	{
		t1 = !E(G->self)->ad_inpain;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 458459, E(G->self)->origin);
	// self.ad_inpain = ad_FALSE;
	QSETF(G->self, fld::ad_inpain, 458461, 0.0f);
	// if (self.ad_attack_finished < time && self.state == ad_STATE_PUSH) {
	t0 = E(G->self)->ad_attack_finished < G->time;
	if (QI(t0))
	{
		t1 = E(G->self)->state == G->TRUE_;
	}
	if (t0 && t1)
	{
		// self.ad_attack_finished = time + self.waitmin + (random()*self.waitmin);
		t0 = G->time + E(G->self)->waitmin;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->waitmin);
		QSETF(G->self, fld::ad_attack_finished, 458476, t0);
		// self.lefty = self.ad_meleeattack;
		QSETF(G->self, fld::lefty, 458479, E(G->self)->ad_meleeattack);
		// while (self.lefty == self.ad_meleeattack) {
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->ad_meleeattack)) break;
			// self.lefty = rint(random()*3);
			F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
			QSETF(G->self, fld::lefty, 458488, F(OFS_RETURN));
		}
		// }
		// self.ad_meleeattack = self.lefty;
		QSETF(G->self, fld::ad_meleeattack, 458492, E(G->self)->lefty);
		// if (self.ad_meleeattack == 1)
		if (E(G->self)->ad_meleeattack == 1.0f)
		{
			// sound (self, ad_CHAN_AUTO, self.noise1, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise1)), 1.0f, G->TRUE_);
			// else if (self.ad_meleeattack == 2)
		}
		else if (E(G->self)->ad_meleeattack == 2.0f)
		{
			// sound (self, ad_CHAN_AUTO, self.noise2, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_AUTO, self.noise3, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->cVR_OffHand, QI(QF(E(G->self)->noise3)), 1.0f, G->TRUE_);
			// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		}
	}
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 458524, t0);
	// self.velocity_x = self.ad_finaldest_x * self.speed;
	t0 = E(G->self)->ad_finaldest.x * E(G->self)->speed;
	QSETF(G->self, fld::velocity_x, 458529, t0);
	// self.velocity_y = self.ad_finaldest_y * self.speed;
	t0 = E(G->self)->ad_finaldest.y * E(G->self)->speed;
	QSETF(G->self, fld::velocity_y, 458534, t0);
	// if (!(self.spawnflags & ad_PUSH_NOFLRCHECK)) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_)))
	{
		// makevectors(self.finalangle);
		QBUILTIN(qb::makevectors, E(G->self)->finalangle);
		// self.movedir = normalize(v_forward);
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		QSETV3(G->self, fld::movedir, 458543, QV(OFS_RETURN));
		// self.movedir_z = 0;
		QSETF(G->self, fld::movedir_z, 458545, 0.0f);
		// self.ad_bbmins = self.origin + self.mins;
		QSETV3(G->self, fld::ad_bbmins, 458550, E(G->self)->origin + E(G->self)->mins);
		// self.ad_bbmaxs = self.origin + self.maxs;
		QSETV3(G->self, fld::ad_bbmaxs, 458555, E(G->self)->origin + E(G->self)->maxs);
		// self.ad_move_state = self.ad_bbmins;
		QSETV3(G->self, fld::ad_move_state, 458558, E(G->self)->ad_bbmins);
		// self.ad_move_state_x = self.ad_move_state_x + (self.size_x*0.5);
		t0 = E(G->self)->ad_move_state.x + (E(G->self)->size.x * 0.5f);
		QSETF(G->self, fld::ad_move_state, 458564, t0);
		// self.ad_move_state_y = self.ad_move_state_y + (self.size_y*0.5);
		t0 = E(G->self)->ad_move_state.y + (E(G->self)->size.y * 0.5f);
		QSETF(G->self, fld::ad_move_state_y, 458570, t0);
		// traceline(self.ad_move_state, self.ad_move_state+'0 0 -1024', ad_FALSE, self);
		QBUILTIN(qb::traceline, E(G->self)->ad_move_state, E(G->self)->ad_move_state + glm::vec3(0.0f, 0.0f, -1024.0f), G->cVR_OffHand, G->self);
		// self.t_length = fabs(trace_endpos_z - self.ad_move_state_z);
		F(OFS_RETURN) = qbi::fabs(G->trace_endpos.z - E(G->self)->ad_move_state.z);
		QSETF(G->self, fld::t_length, 458582, F(OFS_RETURN));
		// if (self.t_length > 0) {
		if (E(G->self)->t_length > 0.0f)
		{
			// self.velocity = self.velocity + (self.movedir*self.t_width);
			v0 = E(G->self)->velocity + (E(G->self)->movedir * E(G->self)->t_width);
			QSETV3(G->self, fld::velocity_x, 458592, v0);
			// self.think = ad_func_pushable_movement;
			QSETI(G->self, fld::think, 458594, G->ad_func_pushable_movement);
			// self.nextthink = time + 0.05;
			QSETF(G->self, fld::nextthink, 458597, G->time + 0.0500000007f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:180
void ad_func_pushable_touch ()
{
	QCPP_ENTERF(10006, 4);
	float t1 = F(86457); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_FUNCPUSHABLE && other.state == ad_STATE_PUSH) {
	if (E(G->other)->ad_classtype == G->ad_CT_FUNCPUSHABLE && E(G->other)->state == G->TRUE_)
	{
		// ad_func_pushable_solid();
		qc::ad_func_pushable_solid();
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_inpain = ad_TRUE;
	QSETF(G->self, fld::ad_inpain, 458618, G->TRUE_);
	// self.ad_pain_finished = time + 0.5;
	t1 = QF(QCPP_ADDRESS(G->self, fld::ad_pain_finished, 458621));
	QCPP_STOREP(QI(t1), QI(G->time + 0.5f));
	// if (self.ad_message2 != "" && self.ad_idletimer < time) {
	t0 = QCPP_SNE(E(G->self)->ad_message2, QSTR(53418, ""));
	if (QI(t0))
	{
		t1 = E(G->self)->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// if (self.wait > 0) self.ad_idletimer = time + self.wait;
		if (E(G->self)->wait > 0.0f)
		{
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_idletimer, 458635));
			QCPP_STOREP(QI(t1), QI(G->time + E(G->self)->wait));
		}
		// ad_centerprint(other, self.ad_message2);
		qc::ad_centerprint(G->other, QI(QF(E(G->self)->ad_message2)));
		// if (self.wait < 0) self.ad_message2 = "";
		if (E(G->self)->wait < 0.0f)
		{
			QSETI(G->self, fld::ad_message2, 458643, QSTR(53418, ""));
		}
		// if (self.ad_oldenemy != other || self.ad_meleetimer < time) {
	}
	if (E(G->self)->ad_oldenemy != G->other || E(G->self)->ad_meleetimer < G->time)
	{
		// self.ad_oldenemy = other;
		QSETI(G->self, fld::ad_oldenemy, 458652, G->other);
		// self.dest1 = self.ad_oldenemy.origin;
		v0 = E(E(G->self)->ad_oldenemy)->origin;
		QSETV3(G->self, fld::dest1, 458656, v0);
		// self.dest2 = self.ad_oldenemy.view_ofs;
		v0 = E(E(G->self)->ad_oldenemy)->view_ofs;
		QSETV3(G->self, fld::dest2, 458660, v0);
		// self.ad_meleetimer = time + 0.01;
		QSETF(G->self, fld::ad_meleetimer, 458663, G->time + 0.00999999978f);
	}
	// self.finalangle = self.ad_oldenemy.angles;
	v0 = E(E(G->self)->ad_oldenemy)->angles;
	QSETV3(G->self, fld::finalangle, 458667, v0);
	// self.ad_finaldest = self.ad_oldenemy.velocity;
	v0 = E(E(G->self)->ad_oldenemy)->velocity;
	QSETV3(G->self, fld::ad_finaldest, 458671, v0);
	// self.ad_pos3 = self.dest1 - self.dest2;
	QSETV3(G->self, fld::ad_pos3, 458676, E(G->self)->dest1 - E(G->self)->dest2);
	// self.ad_bbmins = self.origin + self.mins;
	QSETV3(G->self, fld::ad_bbmins, 458681, E(G->self)->origin + E(G->self)->mins);
	// self.ad_bbmaxs = self.origin + self.maxs;
	QSETV3(G->self, fld::ad_bbmaxs, 458686, E(G->self)->origin + E(G->self)->maxs);
	// if (self.ad_pos3_z >= self.ad_bbmaxs_z)
	if (E(G->self)->ad_pos3.z >= E(G->self)->ad_bbmaxs.z)
	{
		// ad_func_pushable_solid();  // Stop the bmodel interacting with player
		qc::ad_func_pushable_solid();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_func_pushable_push();  // bmodel can be moved (again)
	qc::ad_func_pushable_push();
	// ad_func_pushable_movement(); // Move the pushable block
	qc::ad_func_pushable_movement();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:249
void ad_func_pushable_pain (int ad_inflictor, int, float ad_damage)
{
	QCPP_ENTERF(10007, 3);
	float ad_loop_count = F(77130); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 ad_vel, v0;
	// if (!(self.spawnflags & ad_PUSH_DAMAGE)) {self.health = ad_MEGADEATH; return;}
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QSETF(G->self, fld::health, 458700, G->ad_MEGADEATH);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors(ad_inflictor.angles);
	QBUILTIN(qb::makevectors, E(ad_inflictor)->angles);
	// ad_vel = -v_up*2;
	ad_vel = (glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 2.0f;
	// while(ad_loop_count < 4) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loop_count < 4.0f)) break;
		// particle (ad_inflictor.origin, ad_vel*0.1, self.ad_bleedcolour + rint(random()*7), ad_damage);
		v0 = ad_vel * 0.100000001f;
		t0 = E(G->self)->ad_bleedcolour;
		t0 = t0 + qbi::rint(qbi::random() * 7.0f);
		QBUILTIN(qb::particle, E(ad_inflictor)->origin, v0, t0, ad_damage);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:270
void ad_func_pushable_death ()
{
	QCPP_ENTERF(10008, 3);
	float t0;
	int t1;
	// if (!(self.spawnflags & ad_PUSH_DAMAGE)) {self.health = ad_MEGADEATH; return;}
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		QSETF(G->self, fld::health, 458731, G->ad_MEGADEATH);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 458741, QV(OFS_RETURN));
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53418, ""))))
	{
		// self.enemy = find (world, targetname, self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::enemy, 458750, I(OFS_RETURN));
		// if (self.enemy.ad_classtype == ad_CT_FUNCBREAKSPN) {
		if (E(E(G->self)->enemy)->ad_classtype == G->ad_CT_FUNCBREAKSPN)
		{
			// self.enemy.origin = self.oldorigin;
			QSETV3(E(G->self)->enemy, fld::origin, 458758, E(G->self)->oldorigin);
			// setorigin(self.enemy, self.enemy.origin);
			QBUILTIN(qb::setorigin, QF(E(G->self)->enemy), E(E(G->self)->enemy)->origin);
			// self.enemy.ad_brkvol = self.size;
			QSETV3(E(G->self)->enemy, fld::ad_brkvol, 458766, E(G->self)->size);
			// ad_trigger_ent(self.enemy, self.ad_activate);
			qc::ad_trigger_ent(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->ad_activate)));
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
		qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	}
	// if (self.ad_deathtarget != "") ad_trigger_strs(self.ad_deathtarget, self.ad_activate);
	if (QI(QCPP_SNE(E(G->self)->ad_deathtarget, QSTR(53418, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_deathtarget)), QI(QF(E(G->self)->ad_activate)));
	}
	// if (self.target != "") ad_trigger_strs(self.target, self.ad_activate);
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53418, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->ad_activate)));
	}
	// if (self.ad_activate.flags & ad_FL_CLIENT && self.message != "")
	t0 = (float)((int)E(E(G->self)->ad_activate)->flags & (int)G->FL_CLIENT_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SNE(E(G->self)->message, QSTR(53418, "")));
	}
	if (t0 && QF(t1))
	{
		// ad_centerprint (self.ad_activate, self.message);
		qc::ad_centerprint(QI(QF(E(G->self)->ad_activate)), QI(QF(E(G->self)->message)));
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.target = self.ad_deathtarget = self.message = "";
		QSETI(G->self, fld::message, 458826, QSTR(53418, ""));
		QSETI(G->self, fld::ad_deathtarget, 458828, QSTR(53418, ""));
		QSETI(G->self, fld::target, 458830, QSTR(53418, ""));
	}
	// self.ad_move_state = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::ad_move_state, 458834, QV(OFS_RETURN));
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
		qc::ad_trigger_ent(G->trace_ent, G->self);
	}
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:338
void ad_pushable_controller_think ()
{
	QCPP_ENTERF(10009, 10);
	int t0, t1;
	// self.think = ad_pushable_controller_think;
	QSETI(G->self, fld::think, 458855, G->ad_pushable_controller_think);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 458858);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(E(G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_pain_finished > time && self.owner.state == ad_STATE_PUSH) {
	t0 = QI(E(E(G->self)->owner)->ad_pain_finished > G->time);
	if (t0)
	{
		t1 = QI(E(E(G->self)->owner)->state == G->TRUE_);
	}
	if (QF(t0) && QF(t1))
	{
		// if (self.owner.alpha > self.owner.ad_waitmin2) {
		if (!(E(E(G->self)->owner)->alpha > E(E(G->self)->owner)->ad_waitmin2)) goto s458904;
		// self.owner.alpha = self.owner.alpha - 0.01;
		QSETF(E(G->self)->owner, fld::alpha, 458885, E(E(G->self)->owner)->alpha - 0.00999999978f);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		QSETF(G->self, fld::nextthink, 458888, G->time + G->ad_FADEMODEL_TIME);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.owner.alpha < 1.00) {
	if (E(E(G->self)->owner)->alpha < 1.0f)
	{
		// self.owner.alpha = self.owner.alpha + 0.01;
		QSETF(E(G->self)->owner, fld::alpha, 458899, E(E(G->self)->owner)->alpha + 0.00999999978f);
		// self.nextthink = time + ad_FADEMODEL_TIME;
		QSETF(G->self, fld::nextthink, 458902, G->time + G->ad_FADEMODEL_TIME);
	}
	// };
s458904:
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:365
void ad_func_pushable_controller_setup ()
{
	QCPP_ENTERF(10010, 2);
	int t0;
	// if (!self.ad_attachment) self.ad_attachment = spawn();
	if (!E(G->self)->ad_attachment)
	{
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 458908, I(OFS_RETURN));
	}
	// self.ad_attachment.owner = self;
	QSETI(E(G->self)->ad_attachment, fld::owner, 458911, G->self);
	// self.ad_attachment.ad_classtype = ad_CT_CONTROL;
	QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 458914, G->MIN_CHARMER_DISTANCE_);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_attachment, fld::movetype, 458917, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_attachment, fld::solid, 458920, 0.0f);
	// self.ad_attachment.origin = ad_bmodel_origin(self);
	t0 = E(G->self)->ad_attachment;
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(t0, fld::origin, 458925, QV(OFS_RETURN));
	// setorigin(self.ad_attachment, self.ad_attachment.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(E(G->self)->ad_attachment)->origin);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_attachment.think = ad_pushable_controller_think;
	QSETI(E(G->self)->ad_attachment, fld::think, 458936, G->ad_pushable_controller_think);
	// self.ad_attachment.nextthink = time + 0.1;
	QSETF(E(G->self)->ad_attachment, fld::nextthink, 458940, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:388
void ad_func_pushable_use ()
{
	QCPP_ENTERF(10011, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) ad_entity_state_on();
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		qc::ad_entity_state_on();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_func_pushable_push();
	qc::ad_func_pushable_push();
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 458953, t0);
	// self.velocity_z = self.t_width;
	QSETF(G->self, fld::velocity_z, 458956, E(G->self)->t_width);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:402
void ad_func_pushable_reset ()
{
	QCPP_ENTERF(10012, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// setorigin(self, ad_VEC_ORIGIN);
	QBUILTIN(qb::setorigin, G->self, G->VEC_ORIGIN_);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 458967, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity_x, 458969, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:415
void ad_func_pushable_off ()
{
	QCPP_ENTERF(10013, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 458978, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 458980, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 458982, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53418, ""));
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 458987, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:429
void ad_func_pushable_on ()
{
	QCPP_ENTERF(10014, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 458998, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 459000, G->TRUE_);
	// ad_func_pushable_push();
	qc::ad_func_pushable_push();
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// if (!self.ad_attachment) ad_func_pushable_controller_setup();
	if (!E(G->self)->ad_attachment)
	{
		qc::ad_func_pushable_controller_setup();
	}
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 459009, G->VR_ATT_DAGGER_);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 459012, E(G->self)->max_health);
	// if (!(self.spawnflags & ad_PUSH_FLOATING)) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// self.origin_z = self.origin_z + 4;
		QSETF(G->self, fld::origin_z, 459019, E(G->self)->origin.z + 4.0f);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 459025, t0);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_func_pushable_solid();
	qc::ad_func_pushable_solid();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_pushable.qc:460
void ad_func_pushable ()
{
	QCPP_ENTERF(10015, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.style < ad_PTYPE_ROCK || self.style > ad_PTYPE_CUSTOM)
	if (E(G->self)->style < G->TRUE_ || E(G->self)->style > G->MOVETYPE_BOUNCE_)
	{
		// self.style = ad_PTYPE_ROCK;
		QSETF(G->self, fld::style, 459041, G->TRUE_);
	}
	// if (self.style == ad_PTYPE_WOOD) {
	if (E(G->self)->style == G->VR_ATT_DAGGER_)
	{
		// self.noise1 = ad_SOUND_PUSH_WOOD1;
		QSETI(G->self, fld::noise1, 459046, G->ad_SOUND_PUSH_WOOD1);
		// self.noise2 = ad_SOUND_PUSH_WOOD2;
		QSETI(G->self, fld::noise2, 459048, G->ad_SOUND_PUSH_WOOD2);
		// self.noise3 = ad_SOUND_PUSH_WOOD3;
		QSETI(G->self, fld::noise3, 459050, G->ad_SOUND_PUSH_WOOD3);
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 112;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			QSETF(G->self, fld::ad_bleedcolour, 459055, 112.0f);
		}
		// else if (self.style == ad_PTYPE_GLASS) {
	}
	else if (E(G->self)->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.noise1 = ad_SOUND_PUSH_GLASS1;
		QSETI(G->self, fld::noise1, 459061, G->ad_SOUND_PUSH_GLASS1);
		// self.noise2 = ad_SOUND_PUSH_GLASS2;
		QSETI(G->self, fld::noise2, 459063, G->ad_SOUND_PUSH_GLASS2);
		// self.noise3 = ad_SOUND_PUSH_GLASS3;
		QSETI(G->self, fld::noise3, 459065, G->ad_SOUND_PUSH_GLASS3);
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 96;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			QSETF(G->self, fld::ad_bleedcolour, 459070, 96.0f);
		}
		// else if (self.style == ad_PTYPE_METAL) {
	}
	else if (E(G->self)->style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.noise1 = ad_SOUND_PUSH_METAL1;
		QSETI(G->self, fld::noise1, 459076, G->ad_SOUND_PUSH_METAL1);
		// self.noise2 = ad_SOUND_PUSH_METAL2;
		QSETI(G->self, fld::noise2, 459078, G->ad_SOUND_PUSH_METAL2);
		// self.noise3 = ad_SOUND_PUSH_METAL3;
		QSETI(G->self, fld::noise3, 459080, G->ad_SOUND_PUSH_METAL3);
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 80;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			QSETF(G->self, fld::ad_bleedcolour, 459085, 80.0f);
		}
		// else if (self.style == ad_PTYPE_BRICK) {
	}
	else if (E(G->self)->style == G->AID_LAVA_NAILS_)
	{
		// self.noise1 = ad_SOUND_PUSH_BRICK1;
		QSETI(G->self, fld::noise1, 459091, G->ad_SOUND_PUSH_BRICK1);
		// self.noise2 = ad_SOUND_PUSH_BRICK2;
		QSETI(G->self, fld::noise2, 459093, G->ad_SOUND_PUSH_BRICK2);
		// self.noise3 = ad_SOUND_PUSH_BRICK3;
		QSETI(G->self, fld::noise3, 459095, G->ad_SOUND_PUSH_BRICK3);
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 80;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			QSETF(G->self, fld::ad_bleedcolour, 459100, 80.0f);
		}
		// else if (self.style == ad_PTYPE_CUSTOM) {
	}
	else if (E(G->self)->style == G->MOVETYPE_BOUNCE_)
	{
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53418, "")))
		{
			QSETI(G->self, fld::noise1, 459109, G->ad_SOUND_EMPTY);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53418, "")))
		{
			QSETI(G->self, fld::noise2, 459114, G->ad_SOUND_EMPTY);
		}
		// if (self.noise3 == "") self.noise3 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise3, QSTR(53418, "")))
		{
			QSETI(G->self, fld::noise3, 459119, G->ad_SOUND_EMPTY);
		}
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 1;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			QSETF(G->self, fld::ad_bleedcolour, 459124, 1.0f);
		}
		// else {
		// self.noise1 = ad_SOUND_PUSH_ROCK1;
	}
	else
	{
		QSETI(G->self, fld::noise1, 459127, G->ad_SOUND_PUSH_ROCK1);
		// self.noise2 = ad_SOUND_PUSH_ROCK2;
		QSETI(G->self, fld::noise2, 459129, G->ad_SOUND_PUSH_ROCK2);
		// self.noise3 = ad_SOUND_PUSH_ROCK3;
		QSETI(G->self, fld::noise3, 459131, G->ad_SOUND_PUSH_ROCK3);
		// if (self.ad_bleedcolour <= 0) self.ad_bleedcolour = 80;
		if (E(G->self)->ad_bleedcolour <= 0.0f)
		{
			QSETF(G->self, fld::ad_bleedcolour, 459136, 80.0f);
		}
		// precache_sound (self.noise1);
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// self.ad_classtype = ad_CT_FUNCPUSHABLE;
	QSETF(G->self, fld::ad_classtype, 459144, G->ad_CT_FUNCPUSHABLE);
	// self.ad_classgroup = ad_CG_BREAKABLE;
	QSETF(G->self, fld::ad_classgroup, 459146, G->ad_CG_BREAKABLE);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 459148, G->TRUE_);
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 459151, E(G->self)->model);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 459154, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 459156, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 459160, 1.0f);
	}
	// if (!self.wait) self.wait = 2;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 459164, 2.0f);
	}
	// if (!self.waitmin) self.waitmin = 0.5;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 459168, 0.5f);
	}
	// self.waitmin = self.waitmin * 0.5;
	QSETF(G->self, fld::waitmin, 459172, E(G->self)->waitmin * 0.5f);
	// self.state = ad_STATE_PUSH;
	QSETF(G->self, fld::state, 459174, G->TRUE_);
	// self.ad_pain_finished = -1;
	QSETF(G->self, fld::ad_pain_finished, 459176, -1.0f);
	// if (!self.ad_waitmin2) self.ad_waitmin2 = 0.6;
	if (!QI(E(G->self)->ad_waitmin2))
	{
		QSETF(G->self, fld::ad_waitmin2, 459180, 0.600000024f);
	}
	// self.alpha = 1;
	QSETF(G->self, fld::alpha, 459182, 1.0f);
	// self.ad_th_pain = ad_func_pushable_pain;
	QSETI(G->self, fld::ad_th_pain, 459184, G->ad_func_pushable_pain);
	// self.ad_th_die = ad_func_pushable_death;
	QSETI(G->self, fld::ad_th_die, 459186, G->ad_func_pushable_death);
	// if (self.health <= 0) {
	if (E(G->self)->health <= 0.0f)
	{
		// if (self.spawnflags & ad_PUSH_DAMAGE) self.health = 1;
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QSETF(G->self, fld::health, 459195, 1.0f);
			// else self.health = ad_MEGADEATH;
		}
		else
		{
			QSETF(G->self, fld::health, 459198, G->ad_MEGADEATH);
			// self.max_health = self.health;
		}
	}
	QSETF(G->self, fld::max_health, 459201, E(G->self)->health);
	// ad_func_pushable_solid();
	qc::ad_func_pushable_solid();
	// setmodel(self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin(self, ad_VEC_ORIGIN);
	QBUILTIN(qb::setorigin, G->self, G->VEC_ORIGIN_);
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.t_width = rint((self.size_x + self.size_y) * 0.5);
	F(OFS_RETURN) = qbi::rint((E(G->self)->size.x + E(G->self)->size.y) * 0.5f);
	QSETF(G->self, fld::t_width, 459219, F(OFS_RETURN));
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
	// self.use = ad_entity_state_use;
	QSETI(G->self, fld::use, 459229, G->ad_entity_state_use);
	// self.ad_estate_use = ad_func_pushable_use;
	QSETI(G->self, fld::ad_estate_use, 459231, G->ad_func_pushable_use);
	// self.ad_estate_on = ad_func_pushable_on;
	QSETI(G->self, fld::ad_estate_on, 459233, G->ad_func_pushable_on);
	// self.ad_estate_off = ad_func_pushable_off;
	QSETI(G->self, fld::ad_estate_off, 459235, G->ad_func_pushable_off);
	// self.ad_estate_reset = ad_func_pushable_reset;
	QSETI(G->self, fld::ad_estate_reset, 459237, G->ad_func_pushable_reset);
	// self.touch = ad_func_pushable_touch;
	QSETI(G->self, fld::touch, 459239, G->ad_func_pushable_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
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
