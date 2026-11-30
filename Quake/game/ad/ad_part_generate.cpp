// ad_part_generate.cpp -- the game code of QuakeC's ad/ad_part_generate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_part_style = 3709;
constexpr int state = 529;
constexpr int ad_estate = 3338;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_dpp_vel = 3717;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int ad_attack_speed = 3422;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int t_width = 501;
constexpr int t_length = 500;
constexpr int ad_pos3_z = 3077;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int owner = 95;
constexpr int ad_pemit_tcount = 3710;
constexpr int ad_headmdl = 3242;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int pos2 = 533;
constexpr int height = 536;
constexpr int count = 527;
constexpr int frame = 30;
constexpr int origin = 10;
constexpr int ad_circular_angle = 3768;
constexpr int lefty = 471;
constexpr int ad_part_vol_z = 3767;
constexpr int ad_part_vol = 3765;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int angles = 19;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int gravity = 2784;
constexpr int flags = 76;
constexpr int solid = 9;
} // namespace fld
namespace qb
{
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int makevectors = 2;
constexpr int te_particlesnow = 9683;
constexpr int te_particlerain = 9682;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int find = 17;
constexpr int setsize = 5;
constexpr int traceline = 15;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_part_generate.qc:19
float ad_emit_checksource ()
{
	QCPP_ENTERF(10030, 5);
	// if (self.ad_entno_unique != self.ad_pemit_source.ad_entno_unique)
	if (E(G->self)->ad_entno_unique != E(E(G->self)->ad_pemit_source)->ad_entno_unique)
	{
		// self.ad_part_style = ad_PARTICLE_STYLE_EMPTY;
		QSETF(G->self, fld::ad_part_style, 459847, 0.0f);
	}
	// if (self.ad_part_style == ad_PARTICLE_STYLE_EMPTY) self.state = ad_STATE_OFF;
	if (E(G->self)->ad_part_style == G->cVR_OffHand)
	{
		QSETF(G->self, fld::state, 459852, G->VR_ATT_DAGGER_);
		// else if (self.ad_part_style != ad_PARTICLE_STYLE_RESPAWN) {
	}
	else if (E(G->self)->ad_part_style != G->VR_SHOVE_MINSPEED_)
	{
		// if (self.ad_pemit_source.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
		if ((float)((int)E(E(G->self)->ad_pemit_source)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			QSETF(G->self, fld::state, 459863, G->VR_ATT_DAGGER_);
		}
		// if (self.state == ad_STATE_OFF) { self.ad_estate = ad_ESTATE_OFF; return ad_TRUE; }
	}
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_estate, 459868, G->VR_ATT_DAGGER_);
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_part_generate.qc:50
void ad_emitdpp_particle ()
{
	QCPP_ENTERF(10031, 1);
	float t0;
	glm::vec3 v0;
	// if (ad_emit_checksource()) return;
	t0 = qc::ad_emit_checksource() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_ext_dppart) {
	if (!QI(G->ad_ext_dppart))
	{
		// self.think = ad_emit_particle;
		QSETI(G->self, fld::think, 459877, G->ad_emit_particle);
		// self.nextthink = time + random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::nextthink, 459881, G->time + F(OFS_RETURN));
		// ad_extend_particlechain();
		qc::ad_extend_particlechain();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_pemit_target) {
	if (E(G->self)->ad_pemit_target)
	{
		// self.ad_dpp_vel = normalize(self.ad_pemit_target.origin - self.ad_pemit_source.origin);
		v0 = E(E(G->self)->ad_pemit_target)->origin;
		QSETV(OFS_RETURN, qbi::normalize(v0 - E(E(G->self)->ad_pemit_source)->origin));
		QSETV3(G->self, fld::ad_dpp_vel, 459893, QV(OFS_RETURN));
	}
	// if (!ad_CheckZeroVector(self.ad_part_vol)) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_part_vol);
	if (!QI(t0))
	{
		// if (self.ad_pemit_source.ad_bsporigin)
		if (E(E(G->self)->ad_pemit_source)->ad_bsporigin != 0.0f)
		{
			// self.pos1 = self.ad_pemit_source.origin + ad_bmodel_origin(self.ad_pemit_source);
			v0 = E(E(G->self)->ad_pemit_source)->origin;
			v0 = v0 + qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_pemit_source)));
			QSETV3(G->self, fld::pos1, 459908, v0);
			// else self.pos1 = self.ad_pemit_source.origin;
		}
		else
		{
			v0 = E(E(G->self)->ad_pemit_source)->origin;
			QSETV3(G->self, fld::pos1, 459913, v0);
			// self.pos1_x = self.pos1_x + ( (random()*(self.ad_part_vol_x*2)) - self.ad_part_vol_x);
		}
		t0 = E(G->self)->pos1.x;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + ((F(OFS_RETURN) * (E(G->self)->ad_part_vol.x * 2.0f)) - E(G->self)->ad_part_vol.x);
		QSETF(G->self, fld::pos1, 459923, t0);
		// self.pos1_y = self.pos1_y + ( (random()*(self.ad_part_vol_y*2)) - self.ad_part_vol_y);
		t0 = E(G->self)->pos1.y;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + ((F(OFS_RETURN) * (E(G->self)->ad_part_vol.y * 2.0f)) - E(G->self)->ad_part_vol.y);
		QSETF(G->self, fld::pos1_y, 459933, t0);
		// self.pos1_z = self.pos1_z + ( (random()*(self.ad_part_vol_z*2)) - self.ad_part_vol_z);
		t0 = E(G->self)->pos1.z;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + ((F(OFS_RETURN) * (E(G->self)->ad_part_vol.z * 2.0f)) - E(G->self)->ad_part_vol.z);
		QSETF(G->self, fld::pos1_z, 459943, t0);
		// else self.pos1 = self.ad_pemit_source.origin;
	}
	else
	{
		v0 = E(E(G->self)->ad_pemit_source)->origin;
		QSETV3(G->self, fld::pos1, 459948, v0);
		// self.pos1 = self.pos1 + self.ad_pemit_source.ad_part_ofs;
	}
	v0 = E(G->self)->pos1 + E(E(G->self)->ad_pemit_source)->ad_part_ofs;
	QSETV3(G->self, fld::pos1, 459954, v0);
	// pointparticles(particleeffectnum(self.ad_dpp_name), self.pos1, self.ad_dpp_vel, 1);
	QBUILTIN(qb::particleeffectnum, QF(E(G->self)->ad_dpp_name));
	QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->pos1, E(G->self)->ad_dpp_vel, 1.0f);
	// self.think = ad_emitdpp_particle;
	QSETI(G->self, fld::think, 459963, G->ad_emitdpp_particle);
	// self.nextthink = time + self.ad_dpp_wait + (random() * self.ad_dpp_rnd);
	t0 = G->time + E(G->self)->ad_dpp_wait;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_dpp_rnd);
	QSETF(G->self, fld::nextthink, 459971, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:99
void ad_emitdpp_fcircle ()
{
	QCPP_ENTERF(10032, 1);
	float ad_loop_cnt, t1;
	glm::vec3 ad_circle_vec, ad_circle_org, v0;
	// if (ad_emit_checksource()) return;
	t1 = qc::ad_emit_checksource() != 0.0f;
	if (QI(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_ext_dppart) {
	if (!QI(G->ad_ext_dppart))
	{
		// self.think = ad_emit_particle;
		QSETI(G->self, fld::think, 459979, G->ad_emit_particle);
		// self.nextthink = time + random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::nextthink, 459983, G->time + F(OFS_RETURN));
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_loop_cnt = 4;
	ad_loop_cnt = 4.0f;
	// while(ad_loop_cnt > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loop_cnt > 0.0f)) break;
		// ad_loop_cnt = ad_loop_cnt - 1;
		ad_loop_cnt = ad_loop_cnt - 1.0f;
		// ad_circle_vec = '0 0 0';
		ad_circle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
		// ad_circle_vec_y = ad_circle_vec_y + rint(random()*360);
		ad_circle_vec.y = ad_circle_vec.y + qbi::rint(qbi::random() * 360.0f);
		// makevectors(ad_circle_vec);
		QBUILTIN(qb::makevectors, ad_circle_vec);
		// ad_circle_org = self.ad_pemit_source.origin + v_forward * self.ad_part_vol_x;
		v0 = E(E(G->self)->ad_pemit_source)->origin;
		ad_circle_org = v0 + (G->v_forward * E(G->self)->ad_part_vol.x);
		// pointparticles(particleeffectnum(self.ad_dpp_name), ad_circle_org, self.ad_dpp_vel, 1);
		QBUILTIN(qb::particleeffectnum, QF(E(G->self)->ad_dpp_name));
		QBUILTIN(qb::pointparticles, F(OFS_RETURN), ad_circle_org, E(G->self)->ad_dpp_vel, 1.0f);
	}
	// }
	// if (self.ad_part_vol_x == 56)
	if (E(G->self)->ad_part_vol.x == 56.0f)
	{
		// pointparticles(particleeffectnum(ad_DPP_FCIRCLE_RING), self.ad_pemit_source.origin, '0 0 0', 1);
		QBUILTIN(qb::particleeffectnum, G->ad_DPP_FCIRCLE_RING);
		QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(E(G->self)->ad_pemit_source)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
	}
	// self.think = ad_emitdpp_fcircle;
	QSETI(G->self, fld::think, 460021, G->ad_emitdpp_fcircle);
	// self.nextthink = time + self.ad_dpp_wait + (random() * self.ad_dpp_rnd);
	t1 = G->time + E(G->self)->ad_dpp_wait;
	F(OFS_RETURN) = qbi::random();
	t1 = t1 + (F(OFS_RETURN) * E(G->self)->ad_dpp_rnd);
	QSETF(G->self, fld::nextthink, 460029, t1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:140
void ad_pe_splash1 ()
{
	QCPP_ENTERF(10033, 5);
	// void() ad_pe_splash1 = [0, ad_pe_splash2] {self.nextthink = time+0.05;};
	QCPP_STATE(0.0f, G->ad_pe_splash2);
	QSETF(G->self, fld::nextthink, 460034, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:141
void ad_pe_splash2 ()
{
	QCPP_ENTERF(10034, 5);
	// void() ad_pe_splash2 = [1, ad_pe_splash3] {self.nextthink = time+0.05;};
	QCPP_STATE(1.0f, G->ad_pe_splash3);
	QSETF(G->self, fld::nextthink, 460039, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:142
void ad_pe_splash3 ()
{
	QCPP_ENTERF(10035, 5);
	// void() ad_pe_splash3 = [2, ad_pe_splash4] {self.nextthink = time+0.05;};
	QCPP_STATE(2.0f, G->ad_pe_splash4);
	QSETF(G->self, fld::nextthink, 460044, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:143
void ad_pe_splash4 ()
{
	QCPP_ENTERF(10036, 5);
	// void() ad_pe_splash4 = [3, ad_pe_splash5] {self.nextthink = time+0.05;};
	QCPP_STATE(3.0f, G->ad_pe_splash5);
	QSETF(G->self, fld::nextthink, 460049, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:144
void ad_pe_splash5 ()
{
	QCPP_ENTERF(10037, 5);
	// void() ad_pe_splash5 = [4, ad_pe_splash6] {self.nextthink = time+0.05;};
	QCPP_STATE(4.0f, G->ad_pe_splash6);
	QSETF(G->self, fld::nextthink, 460054, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:145
void ad_pe_splash6 ()
{
	QCPP_ENTERF(10038, 5);
	// void() ad_pe_splash6 = [5, ad_finish_particle] {self.nextthink = time+0.05;};
	QCPP_STATE(5.0f, G->ad_finish_particle);
	QSETF(G->self, fld::nextthink, 460059, G->time + 0.0500000007f);
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:149
void ad_emitepp_weather ()
{
	QCPP_ENTERF(10039, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_attack_speed < time && self.speed > 0) {
	t0 = E(G->self)->ad_attack_speed < G->time;
	if (QI(t0))
	{
		t1 = E(G->self)->speed > 0.0f;
	}
	if (t0 && t1)
	{
		// self.ad_attack_speed = time + self.speed + (random()*self.speed);
		t0 = G->time + E(G->self)->speed;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->speed);
		QSETF(G->self, fld::ad_attack_speed, 460075, t0);
		// self.ad_pos3_x = ad_crandom() * self.pos2_x;
		F(OFS_RETURN) = qc::ad_crandom();
		QSETF(G->self, fld::ad_pos3_x, 460080, F(OFS_RETURN) * E(G->self)->pos2.x);
		// self.ad_pos3_y = ad_crandom() * self.pos2_y;
		F(OFS_RETURN) = qc::ad_crandom();
		QSETF(G->self, fld::ad_pos3_y, 460085, F(OFS_RETURN) * E(G->self)->pos2.y);
	}
	// self.t_width = self.pos1_x + random()*self.pos1_z;
	t0 = E(G->self)->pos1.x;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->pos1.z);
	QSETF(G->self, fld::t_width, 460092, t0);
	// self.t_length = self.count * 0.75 + ((random() * 0.5) * self.count);
	t0 = E(G->self)->count * 0.75f;
	t1 = qbi::random() * 0.5f;
	t0 = t0 + (t1 * E(G->self)->count);
	QSETF(G->self, fld::t_length, 460101, t0);
	// self.ad_pos3_z = self.pos2_z * 0.75 + ((random() * 0.5) * self.pos2_z);
	t0 = E(G->self)->pos2.z * 0.75f;
	t1 = qbi::random() * 0.5f;
	t0 = t0 + (t1 * E(G->self)->pos2.z);
	QSETF(G->self, fld::ad_pos3_z, 460110, t0);
	// if (ad_query_weathersystem() == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_query_weathersystem();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// self.think = ad_emitepp_weather;
		QSETI(G->self, fld::think, 460115, G->ad_emitepp_weather);
		// self.nextthink = time + 2;
		QSETF(G->self, fld::nextthink, 460118, G->time + 2.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_PARTICLE_WEATHER_SNOW)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// te_particlesnow(self.ad_bbmins, self.ad_bbmaxs, self.ad_pos3, self.t_length, self.t_width);
		QBUILTIN(qb::te_particlesnow, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs, E(G->self)->ad_pos3, E(G->self)->t_length, E(G->self)->t_width);
		// else te_particlerain(self.ad_bbmins, self.ad_bbmaxs, self.ad_pos3, self.t_length, self.t_width);
	}
	else
	{
		QBUILTIN(qb::te_particlerain, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs, E(G->self)->ad_pos3, E(G->self)->t_length, E(G->self)->t_width);
		// self.think = ad_emitepp_weather;
	}
	QSETI(G->self, fld::think, 460138, G->ad_emitepp_weather);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 460141, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:189
void ad_emit_weather_think ()
{
	QCPP_ENTERF(10040, 5);
	// if (self.origin_z < (self.pos2_z-4)) {
	if (E(G->self)->origin.z < (E(G->self)->pos2.z + -4.0f))
	{
		// self.movetype = ad_MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 460149, 0.0f);
		// setorigin(self, self.pos2 + '0 0 12');
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2 + glm::vec3(0.0f, 0.0f, 12.0f));
		// setmodel(self, self.ad_headmdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->ad_headmdl));
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 460159, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_pe_splash1();
		qc::ad_pe_splash1();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_emit_weather_think;
	QSETI(G->self, fld::think, 460163, G->ad_emit_weather_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 460166, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:205
void ad_emit_weather ()
{
	QCPP_ENTERF(10041, 1);
	float t0;
	// if (ad_emit_checksource()) return;
	t0 = qc::ad_emit_checksource() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_ext_dppart) return;
	if (!QI(G->ad_ext_dppart))
	{
		QCPP_LEAVE(); return;
	}
	// self.think = ad_emit_weather;
	QSETI(G->self, fld::think, 460175, G->ad_emit_weather);
	// if (!self.enemy) self.enemy = find(world, classname, "player");
	if (!E(G->self)->enemy)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		QSETI(G->self, fld::enemy, 460183, I(OFS_RETURN));
	}
	// if ( !(self.enemy.flags & ad_FL_CLIENT) ) {
	if (!QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_)))
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 460190, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_range_distance(self.enemy, ad_TRUE) < self.ad_wakeup_dist) {
	F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
	if (F(OFS_RETURN) < E(G->self)->ad_wakeup_dist)
	{
		// self.nextthink = time + self.ad_spawn_base + (random()*self.ad_spawn_rand);
		t0 = G->time + E(G->self)->ad_spawn_base;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_spawn_rand);
		QSETF(G->self, fld::nextthink, 460205, t0);
		// if (self.ad_pemit_tcount < self.ad_part_limit) {
		if (!(E(G->self)->ad_pemit_tcount < E(G->self)->ad_part_limit)) goto s460350;
		// ad_part = ad_fetch_particle();
		G->ad_part = qc::ad_fetch_particle();
		// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
		if (!(E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)) goto s460350;
		// ad_part.owner = self;
		QSETI(G->ad_part, fld::owner, 460216, G->self);
		// self.ad_pemit_tcount = self.ad_pemit_tcount + 1;
		QSETF(G->self, fld::ad_pemit_tcount, 460220, E(G->self)->ad_pemit_tcount + 1.0f);
		// ad_part.movetype = self.ad_part_movetype;
		QSETF(G->ad_part, fld::movetype, 460223, E(G->self)->ad_part_movetype);
		// setmodel(ad_part, self.ad_spr_name1);
		QBUILTIN(qb::setmodel, G->ad_part, QF(E(G->self)->ad_spr_name1));
		// ad_part.ad_headmdl = self.ad_spr_name2;
		QSETI(G->ad_part, fld::ad_headmdl, 460229, E(G->self)->ad_spr_name2);
		// setsize(ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_part.velocity_x = self.ad_part_velrand_x * random();
		t0 = E(G->self)->ad_part_velrand.x;
		t0 = t0 * qbi::random();
		QSETF(G->ad_part, fld::velocity, 460238, t0);
		// ad_part.velocity_y = self.ad_part_velrand_y * random();
		t0 = E(G->self)->ad_part_velrand.y;
		t0 = t0 * qbi::random();
		QSETF(G->ad_part, fld::velocity_y, 460243, t0);
		// ad_part.velocity_z = self.ad_part_velrand_z * random();
		t0 = E(G->self)->ad_part_velrand.z;
		t0 = t0 * qbi::random();
		QSETF(G->ad_part, fld::velocity_z, 460248, t0);
		// ad_part.velocity = ad_part.velocity + self.ad_part_vel;
		QSETV3(G->ad_part, fld::velocity, 460253, E(G->ad_part)->velocity + E(G->self)->ad_part_vel);
		// ad_part.velocity_z = -ad_part.velocity_z;
		QSETF(G->ad_part, fld::velocity_z, 460257, 0.0f - E(G->ad_part)->velocity.z);
		// ad_part.pos1_x = self.pos1_x * random();
		t0 = E(G->self)->pos1.x;
		t0 = t0 * qbi::random();
		QSETF(G->ad_part, fld::pos1, 460262, t0);
		// ad_part.pos1_y = self.pos1_y * random();
		t0 = E(G->self)->pos1.y;
		t0 = t0 * qbi::random();
		QSETF(G->ad_part, fld::pos1_y, 460267, t0);
		// ad_part.pos1_z = 0;
		QSETF(G->ad_part, fld::pos1_z, 460269, 0.0f);
		// ad_part.pos1 = ad_part.pos1 + self.pos2;
		QSETV3(G->ad_part, fld::pos1, 460274, E(G->ad_part)->pos1 + E(G->self)->pos2);
		// setorigin(ad_part, ad_part.pos1);
		QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->pos1);
		// traceline (ad_part.pos1, ad_part.pos1 + '0 0 -4096', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->ad_part)->pos1, E(G->ad_part)->pos1 + glm::vec3(0.0f, 0.0f, -4096.0f), G->TRUE_, G->self);
		// ad_part.pos2 = trace_endpos;
		QSETV3(G->ad_part, fld::pos2, 460286, G->trace_endpos);
		// if (trace_inwater) self.height = 8;
		if (G->trace_inwater != 0.0f)
		{
			QSETF(G->self, fld::height, 460290, 8.0f);
			// else self.count = 0;
		}
		else
		{
			QSETF(G->self, fld::count, 460293, 0.0f);
			// while (self.height > 0) {
		}
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->height > 0.0f)) break;
			// if (fabs(ad_part.pos2_z-ad_part.pos1_z) < 8) self.height = 0;
			t0 = qbi::fabs(E(G->ad_part)->pos2.z - E(G->ad_part)->pos1.z) < 8.0f;
			if (QI(t0))
			{
				QSETF(G->self, fld::height, 460304, 0.0f);
			}
			// ad_part.ad_pos3 = ad_part.pos1;
			QSETV3(G->ad_part, fld::ad_pos3_x, 460307, E(G->ad_part)->pos1);
			// ad_part.ad_pos3_z = ad_part.pos1_z + ((ad_part.pos2_z - ad_part.pos1_z)*0.5);
			t0 = E(G->ad_part)->pos1.z + ((E(G->ad_part)->pos2.z - E(G->ad_part)->pos1.z) * 0.5f);
			QSETF(G->ad_part, fld::ad_pos3_z, 460315, t0);
			// traceline (ad_part.pos1, ad_part.ad_pos3, ad_TRUE, self);
			QBUILTIN(qb::traceline, E(G->ad_part)->pos1, E(G->ad_part)->ad_pos3, G->TRUE_, G->self);
			// if (trace_inwater) ad_part.pos2 = ad_part.ad_pos3;
			if (G->trace_inwater != 0.0f)
			{
				QSETV3(G->ad_part, fld::pos2, 460325, E(G->ad_part)->ad_pos3);
				// else ad_part.pos1 = ad_part.ad_pos3;
			}
			else
			{
				QSETV3(G->ad_part, fld::pos1, 460329, E(G->ad_part)->ad_pos3);
				// self.height = self.height - 1;
			}
			QSETF(G->self, fld::height, 460333, E(G->self)->height - 1.0f);
		}
		// }
		// ad_part.think = ad_emit_weather_think;
		QSETI(G->ad_part, fld::think, 460336, G->ad_emit_weather_think);
		// ad_part.nextthink = time + 0.1;
		QSETF(G->ad_part, fld::nextthink, 460339, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.ad_wakeup_timer + (random()*self.ad_spawn_rand);
	t0 = G->time + E(G->self)->ad_wakeup_timer;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_spawn_rand);
	QSETF(G->self, fld::nextthink, 460348, t0);
	// };
s460350:
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:289
void ad_emit_particle ()
{
	QCPP_ENTERF(10042, 1);
	float ad_randno, t1;
	int t2;
	glm::vec3 ad_angle_vec, v0;
	// if (ad_emit_checksource()) return;
	t1 = qc::ad_emit_checksource() != 0.0f;
	if (QI(t1))
	{
		QCPP_LEAVE(); return;
	}
	// self.think = ad_emit_particle;
	QSETI(G->self, fld::think, 460355, G->ad_emit_particle);
	// if (!self.enemy) self.enemy = find(world, classname, "player");
	if (!E(G->self)->enemy)
	{
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		QSETI(G->self, fld::enemy, 460363, I(OFS_RETURN));
	}
	// if ( !(self.enemy.flags & ad_FL_CLIENT) ) {
	if (!QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_)))
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 460370, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_range_distance(self.enemy, ad_TRUE) < self.ad_wakeup_dist) {
	F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->TRUE_);
	if (F(OFS_RETURN) < E(G->self)->ad_wakeup_dist)
	{
		// self.nextthink = time + self.ad_spawn_base + (random()*self.ad_spawn_rand);
		t1 = G->time + E(G->self)->ad_spawn_base;
		F(OFS_RETURN) = qbi::random();
		t1 = t1 + (F(OFS_RETURN) * E(G->self)->ad_spawn_rand);
		QSETF(G->self, fld::nextthink, 460385, t1);
		// if (self.ad_pemit_tcount < self.ad_part_limit) {
		if (!(E(G->self)->ad_pemit_tcount < E(G->self)->ad_part_limit)) goto s460834;
		// ad_part = ad_fetch_particle();
		G->ad_part = qc::ad_fetch_particle();
		// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
		if (!(E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)) goto s460834;
		// ad_part.owner = self;
		QSETI(G->ad_part, fld::owner, 460396, G->self);
		// self.ad_pemit_tcount = self.ad_pemit_tcount + 1;
		QSETF(G->self, fld::ad_pemit_tcount, 460400, E(G->self)->ad_pemit_tcount + 1.0f);
		// ad_part.movetype = self.ad_part_movetype;  // 6=Gravity, 8=Noclip, 10=Bounce
		QSETF(G->ad_part, fld::movetype, 460403, E(G->self)->ad_part_movetype);
		// ad_randno = random();
		ad_randno = qbi::random();
		// if (ad_randno < 0.3) setmodel(ad_part, self.ad_spr_name1);
		if (ad_randno < 0.300000012f)
		{
			QBUILTIN(qb::setmodel, G->ad_part, QF(E(G->self)->ad_spr_name1));
			// else if (ad_randno < 0.6) setmodel(ad_part, self.ad_spr_name2);
		}
		else if (ad_randno < 0.600000024f)
		{
			QBUILTIN(qb::setmodel, G->ad_part, QF(E(G->self)->ad_spr_name2));
			// else setmodel(ad_part, self.ad_spr_name3);
		}
		else
		{
			QBUILTIN(qb::setmodel, G->ad_part, QF(E(G->self)->ad_spr_name3));
			// if (self.ad_spr_frame == 1) ad_part.frame = rint(random()*1.4);
		}
		if (E(G->self)->ad_spr_frame == 1.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 1.39999998f);
			QSETF(G->ad_part, fld::frame, 460428, F(OFS_RETURN));
			// else if (self.ad_spr_frame == 2) ad_part.frame = rint(random()*2);
		}
		else if (E(G->self)->ad_spr_frame == 2.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
			QSETF(G->ad_part, fld::frame, 460437, F(OFS_RETURN));
			// else ad_part.frame = rint(random()*3.4);
		}
		else
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 3.4000001f);
			QSETF(G->ad_part, fld::frame, 460443, F(OFS_RETURN));
			// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// if (self.ad_part_veltype == ad_PARTICLE_ORIGIN_CIRCLE) {
		if (E(G->self)->ad_part_veltype == G->TRUE_)
		{
			// ad_angle_vec = '0 0 0';
			ad_angle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
			// ad_angle_vec_y = ad_angle_vec_y + self.ad_circular_angle;
			ad_angle_vec.y = ad_angle_vec.y + E(G->self)->ad_circular_angle;
			// makevectors(ad_angle_vec);
			QBUILTIN(qb::makevectors, ad_angle_vec);
			// ad_part.origin = self.origin + v_forward * self.ad_part_vol_x;
			v0 = E(G->self)->origin + (G->v_forward * E(G->self)->ad_part_vol.x);
			QSETV3(G->ad_part, fld::origin, 460461, v0);
			// setorigin (ad_part, ad_part.origin + self.ad_part_ofs);
			QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin + E(G->self)->ad_part_ofs);
			// self.ad_circular_angle = ad_anglemod(self.ad_circular_angle + self.ad_part_vol_y);
			F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->ad_circular_angle + E(G->self)->ad_part_vol.y);
			QSETF(G->self, fld::ad_circular_angle, 460473, F(OFS_RETURN));
			// else if (self.ad_part_veltype == ad_PARTICLE_ORIGIN_RANDCIRCLE) {
		}
		else if (E(G->self)->ad_part_veltype == G->VR_ATT_DAGGER_)
		{
			// ad_angle_vec = '0 0 0';
			ad_angle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
			// ad_angle_vec_y = ad_angle_vec_y + rint(random()*360);
			ad_angle_vec.y = ad_angle_vec.y + qbi::rint(qbi::random() * 360.0f);
			// makevectors(ad_angle_vec);
			QBUILTIN(qb::makevectors, ad_angle_vec);
			// ad_part.origin = self.origin + v_forward * self.ad_part_vol_x;
			v0 = E(G->self)->origin + (G->v_forward * E(G->self)->ad_part_vol.x);
			QSETV3(G->ad_part, fld::origin, 460490, v0);
			// setorigin (ad_part, ad_part.origin + self.ad_part_ofs);
			QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin + E(G->self)->ad_part_ofs);
			// else if (self.ad_part_veltype == ad_PARTICLE_ORIGIN_SPIRAL) {
		}
		else if (E(G->self)->ad_part_veltype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// ad_angle_vec = '0 0 0';
			ad_angle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
			// ad_angle_vec_y = ad_angle_vec_y + self.ad_circular_angle;
			ad_angle_vec.y = ad_angle_vec.y + E(G->self)->ad_circular_angle;
			// makevectors(ad_angle_vec);
			QBUILTIN(qb::makevectors, ad_angle_vec);
			// if (self.lefty == 0) self.lefty = 1;
			if (E(G->self)->lefty == 0.0f)
			{
				QSETF(G->self, fld::lefty, 460510, 1.0f);
			}
			// self.ad_part_vol_z = self.ad_part_vol_z + self.lefty;
			t1 = E(G->self)->ad_part_vol.z + E(G->self)->lefty;
			QSETF(G->self, fld::ad_part_vol_z, 460515, t1);
			// if (self.ad_part_vol_z == 0) self.lefty = 1;
			if (E(G->self)->ad_part_vol.z == 0.0f)
			{
				QSETF(G->self, fld::lefty, 460520, 1.0f);
			}
			// if (self.ad_part_vol_z == self.ad_part_vol_x) self.lefty = -1;
			if (E(G->self)->ad_part_vol.z == E(G->self)->ad_part_vol.x)
			{
				QSETF(G->self, fld::lefty, 460526, -1.0f);
			}
			// ad_part.origin = self.origin + v_forward * self.ad_part_vol_z;
			v0 = E(G->self)->origin + (G->v_forward * E(G->self)->ad_part_vol.z);
			QSETV3(G->ad_part, fld::origin, 460532, v0);
			// setorigin (ad_part, ad_part.origin + self.ad_part_ofs);
			QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin + E(G->self)->ad_part_ofs);
			// self.ad_circular_angle = ad_anglemod(self.ad_circular_angle + self.ad_part_vol_y);
			F(OFS_RETURN) = qc::ad_anglemod(E(G->self)->ad_circular_angle + E(G->self)->ad_part_vol.y);
			QSETF(G->self, fld::ad_circular_angle, 460544, F(OFS_RETURN));
			// else if (self.ad_part_veltype == ad_PARTICLE_ORIGIN_CENTER) {
		}
		else if (E(G->self)->ad_part_veltype == G->AID_LAVA_NAILS_)
		{
			// ad_part.origin = self.ad_pemit_source.origin + self.ad_part_ofs;
			v0 = E(E(G->self)->ad_pemit_source)->origin + E(G->self)->ad_part_ofs;
			QSETV3(G->ad_part, fld::origin, 460554, v0);
			// setorigin (ad_part, ad_part.origin);
			QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin);
			// else {
			// if (self.ad_pemit_source.ad_bsporigin) {
		}
		else
		{
			if (E(E(G->self)->ad_pemit_source)->ad_bsporigin != 0.0f)
			{
				// ad_part.pos1 = self.ad_pemit_source.origin + ad_bmodel_origin(self.ad_pemit_source);
				v0 = E(E(G->self)->ad_pemit_source)->origin;
				v0 = v0 + qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_pemit_source)));
				QSETV3(G->ad_part, fld::pos1, 460569, v0);
				// ad_part.origin = ad_part.pos1;
				QSETV3(G->ad_part, fld::origin, 460572, E(G->ad_part)->pos1);
				// if (ad_CheckZeroVector(self.ad_part_vol)) self.ad_part_vol = self.ad_pemit_source.size * 0.5;
				t1 = qc::ad_CheckZeroVector(E(G->self)->ad_part_vol) != 0.0f;
				if (QI(t1))
				{
					v0 = E(E(G->self)->ad_pemit_source)->size * 0.5f;
					QSETV3(G->self, fld::ad_part_vol, 460581, v0);
				}
				// else ad_part.origin = self.ad_pemit_source.origin + self.ad_part_ofs;
			}
			else
			{
				v0 = E(E(G->self)->ad_pemit_source)->origin + E(G->self)->ad_part_ofs;
				QSETV3(G->ad_part, fld::origin, 460588, v0);
				// ad_part.origin_x = ad_part.origin_x + ( (random()*(self.ad_part_vol_x*2)) - self.ad_part_vol_x);
			}
			t1 = E(G->ad_part)->origin.x;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 + ((F(OFS_RETURN) * (E(G->self)->ad_part_vol.x * 2.0f)) - E(G->self)->ad_part_vol.x);
			QSETF(G->ad_part, fld::origin, 460598, t1);
			// ad_part.origin_y = ad_part.origin_y + ( (random()*(self.ad_part_vol_y*2)) - self.ad_part_vol_y);
			t1 = E(G->ad_part)->origin.y;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 + ((F(OFS_RETURN) * (E(G->self)->ad_part_vol.y * 2.0f)) - E(G->self)->ad_part_vol.y);
			QSETF(G->ad_part, fld::origin_y, 460608, t1);
			// ad_part.origin_z = ad_part.origin_z + ( (random()*(self.ad_part_vol_z*2)) - self.ad_part_vol_z);
			t1 = E(G->ad_part)->origin.z;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 + ((F(OFS_RETURN) * (E(G->self)->ad_part_vol.z * 2.0f)) - E(G->self)->ad_part_vol.z);
			QSETF(G->ad_part, fld::origin_z, 460618, t1);
			// setorigin (ad_part, ad_part.origin);
			QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin);
			// if (self.ad_pemit_target) {
		}
		if (E(G->self)->ad_pemit_target)
		{
			// if (self.ad_pemit_target.ad_bsporigin) {
			if (E(E(G->self)->ad_pemit_target)->ad_bsporigin != 0.0f)
			{
				// ad_part.pos2 = self.ad_pemit_target.origin + ad_bmodel_origin(self.ad_pemit_target);
				v0 = E(E(G->self)->ad_pemit_target)->origin;
				v0 = v0 + qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_pemit_target)));
				QSETV3(G->ad_part, fld::pos2, 460634, v0);
				// ad_angle_vec = ad_part.pos2 - ad_part.origin;
				ad_angle_vec = E(G->ad_part)->pos2 - E(G->ad_part)->origin;
				// else
				// ad_angle_vec = self.ad_pemit_target.origin - ad_part.origin;  // Target -> Self
			}
			else
			{
				ad_angle_vec = E(E(G->self)->ad_pemit_target)->origin - E(G->ad_part)->origin;
				// ad_angle_vec = normalize(ad_angle_vec);         // vector unit scale
			}
			ad_angle_vec = qbi::normalize(ad_angle_vec);
			// ad_part.velocity = ad_angle_vec * ( (random()*self.ad_part_vel_x) + self.ad_part_vel_x);
			F(OFS_RETURN) = qbi::random();
			t2 = QI(E(G->self)->ad_part_vel.x);
			v0 = ad_angle_vec * ((F(OFS_RETURN) * E(G->self)->ad_part_vel.x) + QF(t2));
			QSETV3(G->ad_part, fld::velocity, 460653, v0);
			// if (self.ad_part_velrand_x > 0 || self.ad_part_velrand_y > 0 || self.ad_part_velrand_z > 0) {
			t1 = E(G->self)->ad_part_velrand.x > 0.0f;
			if (!QI(t1))
			{
				t2 = QI(E(G->self)->ad_part_velrand.y > 0.0f);
			}
			t1 = t1 || QF(t2);
			if (!QI(t1))
			{
				t2 = QI(E(G->self)->ad_part_velrand.z > 0.0f);
			}
			if (t1 || QF(t2))
			{
				// ad_part.velocity_x = ad_part.velocity_x + (random()*(self.ad_part_velrand_x*2)) - self.ad_part_velrand_x;
				t1 = E(G->ad_part)->velocity.x;
				F(OFS_RETURN) = qbi::random();
				t1 = t1 + (F(OFS_RETURN) * (E(G->self)->ad_part_velrand.x * 2.0f));
				t1 = t1 - E(G->self)->ad_part_velrand.x;
				QSETF(G->ad_part, fld::velocity, 460674, t1);
				// ad_part.velocity_y = ad_part.velocity_y + (random()*(self.ad_part_velrand_y*2)) - self.ad_part_velrand_y;
				t1 = E(G->ad_part)->velocity.y;
				F(OFS_RETURN) = qbi::random();
				t1 = t1 + (F(OFS_RETURN) * (E(G->self)->ad_part_velrand.y * 2.0f));
				t1 = t1 - E(G->self)->ad_part_velrand.y;
				QSETF(G->ad_part, fld::velocity_y, 460684, t1);
				// ad_part.velocity_z = ad_part.velocity_z + (random()*(self.ad_part_velrand_z*2)) - self.ad_part_velrand_z;
				t1 = E(G->ad_part)->velocity.z;
				F(OFS_RETURN) = qbi::random();
				t1 = t1 + (F(OFS_RETURN) * (E(G->self)->ad_part_velrand.z * 2.0f));
				t1 = t1 - E(G->self)->ad_part_velrand.z;
				QSETF(G->ad_part, fld::velocity_z, 460694, t1);
			}
			// else if (self.ad_part_veltype == ad_PARTICLE_ORIGIN_CENTER) {
		}
		else if (E(G->self)->ad_part_veltype == G->AID_LAVA_NAILS_)
		{
			// ad_part.velocity = '0 0 0';
			QSETV3(G->ad_part, fld::velocity, 460700, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_part.velocity_x = self.ad_part_vel_x - (random()*(self.ad_part_vel_x*2));
			t1 = E(G->self)->ad_part_vel.x;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 - (F(OFS_RETURN) * (E(G->self)->ad_part_vel.x * 2.0f));
			QSETF(G->ad_part, fld::velocity, 460708, t1);
			// ad_part.velocity_y = self.ad_part_vel_y - (random()*(self.ad_part_vel_y*2));
			t1 = E(G->self)->ad_part_vel.y;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 - (F(OFS_RETURN) * (E(G->self)->ad_part_vel.y * 2.0f));
			QSETF(G->ad_part, fld::velocity_y, 460716, t1);
			// ad_part.velocity_z = self.ad_part_vel_z - (random()*(self.ad_part_vel_z*2));
			t1 = E(G->self)->ad_part_vel.z;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 - (F(OFS_RETURN) * (E(G->self)->ad_part_vel.z * 2.0f));
			QSETF(G->ad_part, fld::velocity_z, 460724, t1);
			// ad_part.velocity = ad_part.velocity + self.ad_part_velbase;
			QSETV3(G->ad_part, fld::velocity, 460729, E(G->ad_part)->velocity + E(G->self)->ad_part_velbase);
			// else {
			// ad_part.velocity = '0 0 0';
		}
		else
		{
			QSETV3(G->ad_part, fld::velocity, 460732, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_part.velocity_x = random(self.ad_part_vel_x) + self.ad_part_vel_x;
			t1 = E(G->self)->ad_part_vel.x;
			t1 = qbi::random() * t1;
			t1 = t1 + E(G->self)->ad_part_vel.x;
			QSETF(G->ad_part, fld::velocity, 460739, t1);
			// ad_part.velocity_y = random(self.ad_part_vel_y) + self.ad_part_vel_y;
			t1 = E(G->self)->ad_part_vel.y;
			t1 = qbi::random() * t1;
			t1 = t1 + E(G->self)->ad_part_vel.y;
			QSETF(G->ad_part, fld::velocity_y, 460746, t1);
			// ad_part.velocity_z = random(self.ad_part_vel_z) + self.ad_part_vel_z;
			t1 = E(G->self)->ad_part_vel.z;
			t1 = qbi::random() * t1;
			t1 = t1 + E(G->self)->ad_part_vel.z;
			t2 = QCPP_ADDRESS(G->ad_part, fld::velocity_z, 460753);
			QCPP_STOREP(t2, QI(t1));
			// ad_part.velocity = ad_part.velocity + self.ad_part_velbase;
			QSETV3(G->ad_part, fld::velocity, 460758, E(G->ad_part)->velocity + E(G->self)->ad_part_velbase);
			// if (self.ad_part_velrand_x > 0 || self.ad_part_velrand_y > 0 || self.ad_part_velrand_z > 0) {
			t1 = E(G->self)->ad_part_velrand.x > 0.0f;
			if (!QI(t1))
			{
				t2 = QI(E(G->self)->ad_part_velrand.y > 0.0f);
			}
			t1 = t1 || QF(t2);
			if (!QI(t1))
			{
				t2 = QI(E(G->self)->ad_part_velrand.z > 0.0f);
			}
			if (t1 || QF(t2))
			{
				// ad_part.velocity_x = ad_part.velocity_x + (random()*(self.ad_part_velrand_x*2)) - self.ad_part_velrand_x;
				t1 = E(G->ad_part)->velocity.x;
				F(OFS_RETURN) = qbi::random();
				t1 = t1 + (F(OFS_RETURN) * (E(G->self)->ad_part_velrand.x * 2.0f));
				t1 = t1 - E(G->self)->ad_part_velrand.x;
				QSETF(G->ad_part, fld::velocity, 460779, t1);
				// ad_part.velocity_y = ad_part.velocity_y + (random()*(self.ad_part_velrand_y*2)) - self.ad_part_velrand_y;
				t1 = E(G->ad_part)->velocity.y;
				F(OFS_RETURN) = qbi::random();
				t1 = t1 + (F(OFS_RETURN) * (E(G->self)->ad_part_velrand.y * 2.0f));
				t1 = t1 - E(G->self)->ad_part_velrand.y;
				QSETF(G->ad_part, fld::velocity_y, 460789, t1);
				// ad_part.velocity_z = ad_part.velocity_z + (random()*(self.ad_part_velrand_z*2)) - self.ad_part_velrand_z;
				t1 = E(G->ad_part)->velocity.z;
				F(OFS_RETURN) = qbi::random();
				t1 = t1 + (F(OFS_RETURN) * (E(G->self)->ad_part_velrand.z * 2.0f));
				t1 = t1 - E(G->self)->ad_part_velrand.z;
				QSETF(G->ad_part, fld::velocity_z, 460799, t1);
			}
			// if (self.ad_part_velrot) {
		}
		if (E(G->self)->ad_part_velrot != 0.0f)
		{
			// ad_part.angles = self.enemy.angles;  // Rotate the same way first
			v0 = E(E(G->self)->enemy)->angles;
			QSETV3(G->ad_part, fld::angles, 460806, v0);
			// ad_part.avelocity = '0 0 0';
			QSETV3(G->ad_part, fld::avelocity, 460808, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_part.avelocity_y = self.ad_part_velrot + (random()*self.ad_part_velrot);
			t1 = E(G->self)->ad_part_velrot;
			F(OFS_RETURN) = qbi::random();
			t1 = t1 + (F(OFS_RETURN) * E(G->self)->ad_part_velrot);
			QSETF(G->ad_part, fld::avelocity_y, 460815, t1);
		}
		// ad_part.nextthink = time + random() + self.ad_part_life;
		F(OFS_RETURN) = qbi::random();
		t1 = (G->time + F(OFS_RETURN)) + E(G->self)->ad_part_life;
		QSETF(G->ad_part, fld::nextthink, 460821, t1);
		// ad_part.think = ad_finish_particle;
		QSETI(G->ad_part, fld::think, 460823, G->ad_finish_particle);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.ad_wakeup_timer + (random()*self.ad_spawn_rand);
	t1 = G->time + E(G->self)->ad_wakeup_timer;
	F(OFS_RETURN) = qbi::random();
	t1 = t1 + (F(OFS_RETURN) * E(G->self)->ad_spawn_rand);
	QSETF(G->self, fld::nextthink, 460832, t1);
	// };
s460834:
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:481
void ad_particle_style (int ad_part_ent, float ad_part_style)
{
	QCPP_ENTERF(10043, 1);
	float ad_ring_rand;
	// ad_ring_rand = random();
	ad_ring_rand = qbi::random();
	// if (ad_ring_rand < 0.4) {
	if (ad_ring_rand < 0.400000006f)
	{
		// if (ad_part_style & ad_PARTICLE_BURST_YELLOW) setmodel (ad_part_ent, ad_PART_DOTSML_GOLD);
		if ((float)((int)ad_part_style & (int)G->TRUE_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GOLD);
			// else if (ad_part_style & ad_PARTICLE_BURST_GREEN) setmodel (ad_part_ent, ad_PART_DOTSML_LGREEN);
		}
		else if ((float)((int)ad_part_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_LGREEN);
			// else if (ad_part_style & ad_PARTICLE_BURST_RED) setmodel (ad_part_ent, ad_PART_DOTSML_GREY);
		}
		else if ((float)((int)ad_part_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GREY);
			// else if (ad_part_style & ad_PARTICLE_BURST_BLUE) setmodel (ad_part_ent, ad_PART_DOTSML_BLUE);
		}
		else if ((float)((int)ad_part_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_BLUE);
			// else if (ad_part_style & ad_PARTICLE_BURST_PURPLE) setmodel (ad_part_ent, ad_PART_DOTSML_PURP);
		}
		else if ((float)((int)ad_part_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_PURP);
			// else if (ad_part_style & ad_PARTICLE_BURST_FIRE) setmodel (ad_part_ent, ad_PART_TORCH1);
		}
		else if ((float)((int)ad_part_style & (int)G->FL_MONSTER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_TORCH1);
			// else setmodel (ad_part_ent, ad_PART_DOTSML_WHITE);
		}
		else
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_WHITE);
			// else if (ad_ring_rand < 0.8) {
		}
	}
	else if (ad_ring_rand < 0.800000012f)
	{
		// if (ad_part_style & ad_PARTICLE_BURST_YELLOW) setmodel (ad_part_ent, ad_PART_DOTSML_YELLOW);
		if ((float)((int)ad_part_style & (int)G->TRUE_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_YELLOW);
			// else if (ad_part_style & ad_PARTICLE_BURST_GREEN) setmodel (ad_part_ent, ad_PART_DOTSML_GREEN);
		}
		else if ((float)((int)ad_part_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GREEN);
			// else if (ad_part_style & ad_PARTICLE_BURST_RED) setmodel (ad_part_ent, ad_PART_DOTSML_RED);
		}
		else if ((float)((int)ad_part_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_RED);
			// else if (ad_part_style & ad_PARTICLE_BURST_BLUE) setmodel (ad_part_ent, ad_PART_DOTSML_GREY);
		}
		else if ((float)((int)ad_part_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GREY);
			// else if (ad_part_style & ad_PARTICLE_BURST_PURPLE) setmodel (ad_part_ent, ad_PART_DOTSML_GREY);
		}
		else if ((float)((int)ad_part_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GREY);
			// else if (ad_part_style & ad_PARTICLE_BURST_FIRE) setmodel (ad_part_ent, ad_PART_DOTSML_GOLD);
		}
		else if ((float)((int)ad_part_style & (int)G->FL_MONSTER_) != 0.0f)
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GOLD);
			// else setmodel (ad_part_ent, ad_PART_DOTSML_GREY);
		}
		else
		{
			QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GREY);
			// else {
			// if (ad_part_style & ad_PARTICLE_BURST_YELLOW) setmodel (ad_part_ent, ad_PART_DOTMED_YELLOW);
		}
	}
	else if ((float)((int)ad_part_style & (int)G->TRUE_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_YELLOW);
		// else if (ad_part_style & ad_PARTICLE_BURST_GREEN) setmodel (ad_part_ent, ad_PART_DOTMED_GREEN);
	}
	else if ((float)((int)ad_part_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_GREEN);
		// else if (ad_part_style & ad_PARTICLE_BURST_RED) setmodel (ad_part_ent, ad_PART_DOTMED_RED);
	}
	else if ((float)((int)ad_part_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_RED);
		// else if (ad_part_style & ad_PARTICLE_BURST_BLUE) setmodel (ad_part_ent, ad_PART_DOTMED_BLUE);
	}
	else if ((float)((int)ad_part_style & (int)G->FL_CLIENT_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_BLUE);
		// else if (ad_part_style & ad_PARTICLE_BURST_PURPLE) setmodel (ad_part_ent, ad_PART_DOTMED_PURP);
	}
	else if ((float)((int)ad_part_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_PURP);
		// else if (ad_part_style & ad_PARTICLE_BURST_FIRE) setmodel (ad_part_ent, ad_PART_DOTMED_GREY);
	}
	else if ((float)((int)ad_part_style & (int)G->FL_MONSTER_) != 0.0f)
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_GREY);
		// else setmodel (ad_part_ent, ad_PART_DOTMED_GREY);
	}
	else
	{
		QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_GREY);
		// ad_part.frame = rint(random()*3);
	}
	F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
	QSETF(G->ad_part, fld::frame, 460981, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:529
void ad_particle_ring (glm::vec3 ad_ring_org, glm::vec3 ad_ring_dir, glm::vec3 ad_ring_rdir, float ad_ring_rad, float ad_ring_qty, float ad_ring_time, float ad_ring_style)
{
	QCPP_ENTERF(10044, 2);
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float ad_ring_loop, ad_ring_angle, t1;
	int ad_dpp_string = I(77177); // (read before written on a path: the VM's slot)
	glm::vec3 ad_circle_vec, ad_circle_org;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t1 = G->ad_ext_dppart != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t1 = G->ad_ext_dppart && t1;
	if (QI(t1))
	{
		t2 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
	}
	if (t1 && t2)
	{
		// if (ad_ring_style & ad_PARTICLE_BURST_YELLOW) ad_dpp_string = ad_DPP_RINGPARTY;
		if ((float)((int)ad_ring_style & (int)G->TRUE_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTY;
			// else if (ad_ring_style & ad_PARTICLE_BURST_GREEN) ad_dpp_string = ad_DPP_RINGPARTG;
		}
		else if ((float)((int)ad_ring_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTG;
			// else if (ad_ring_style & ad_PARTICLE_BURST_RED) ad_dpp_string = ad_DPP_RINGPARTR;
		}
		else if ((float)((int)ad_ring_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTR;
			// else if (ad_ring_style & ad_PARTICLE_BURST_BLUE) ad_dpp_string = ad_DPP_RINGPARTB;
		}
		else if ((float)((int)ad_ring_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTB;
			// else if (ad_ring_style & ad_PARTICLE_BURST_PURPLE) ad_dpp_string = ad_DPP_RINGPARTP;
		}
		else if ((float)((int)ad_ring_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTP;
			// else ad_dpp_string = ad_DPP_RINGPARTW;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_RINGPARTW;
			// else {
			// if ( (ad_part_total+ad_ring_qty) >= ad_part_max - 1) return;
		}
	}
	else
	{
		t2 = G->ad_part_max - 1.0f;
		if ((G->ad_part_total + ad_ring_qty) >= t2)
		{
			QCPP_LEAVE(); return;
		}
		// ad_ring_loop = 0;
	}
	ad_ring_loop = 0.0f;
	// ad_ring_angle = 360 / ad_ring_qty;
	ad_ring_angle = 360.0f / ad_ring_qty;
	// while (ad_ring_loop < ad_ring_qty) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_ring_loop < ad_ring_qty)) break;
		// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
		t1 = G->ad_ext_dppart != 0.0f;
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
			t1 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		t1 = G->ad_ext_dppart && t1;
		if (QI(t1))
		{
			t2 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
		}
		if (t1 && t2)
		{
			// ad_circle_vec = '0 0 0';
			ad_circle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
			// ad_circle_vec_y = ad_circle_vec_y + (ad_ring_angle * ad_ring_loop);
			ad_circle_vec.y = ad_circle_vec.y + (ad_ring_angle * ad_ring_loop);
			// makevectors(ad_circle_vec);
			QBUILTIN(qb::makevectors, ad_circle_vec);
			// ad_circle_org = ad_ring_org + (v_forward * ad_ring_rad);
			ad_circle_org = ad_ring_org + (G->v_forward * ad_ring_rad);
			// pointparticles(particleeffectnum(ad_dpp_string), ad_circle_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, ad_dpp_string), ad_circle_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_part = ad_fetch_particle();
		}
		else
		{
			G->ad_part = qc::ad_fetch_particle();
			// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
			if (E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)
			{
				// ad_part.owner = self;
				QSETI(G->ad_part, fld::owner, 461067, G->self);
				// ad_part.movetype = ad_MOVETYPE_NOCLIP;
				QSETF(G->ad_part, fld::movetype, 461069, G->FL_CLIENT_);
				// ad_particle_style(ad_part, ad_ring_style);
				qc::ad_particle_style(G->ad_part, ad_ring_style);
				// ad_circle_vec = '0 0 0';
				ad_circle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
				// ad_circle_vec_y = ad_circle_vec_y + (ad_ring_angle * ad_ring_loop);
				ad_circle_vec.y = ad_circle_vec.y + (ad_ring_angle * ad_ring_loop);
				// makevectors(ad_circle_vec);
				QBUILTIN(qb::makevectors, ad_circle_vec);
				// ad_part.origin = ad_ring_org + (v_forward * ad_ring_rad);
				QSETV3(G->ad_part, fld::origin, 461081, ad_ring_org + (G->v_forward * ad_ring_rad));
				// setorigin (ad_part, ad_part.origin);
				QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin);
				// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
				QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
				// ad_part.velocity_x = ad_ring_dir_x + ( (random()*(ad_ring_rdir_x*2)) - ad_ring_rdir_x);
				F(OFS_RETURN) = qbi::random();
				QSETF(G->ad_part, fld::velocity, 461095, ad_ring_dir.x + ((F(OFS_RETURN) * (ad_ring_rdir.x * 2.0f)) - ad_ring_rdir.x));
				// ad_part.velocity_y = ad_ring_dir_y + ( (random()*(ad_ring_rdir_y*2)) - ad_ring_rdir_y);
				F(OFS_RETURN) = qbi::random();
				QSETF(G->ad_part, fld::velocity_y, 461102, ad_ring_dir.y + ((F(OFS_RETURN) * (ad_ring_rdir.y * 2.0f)) - ad_ring_rdir.y));
				// ad_part.velocity_z = ad_ring_dir_z + (random()*ad_ring_rdir_z);
				t1 = qbi::random() * ad_ring_rdir.z;
				QSETF(G->ad_part, fld::velocity_z, 461107, ad_ring_dir.z + t1);
				// ad_part.nextthink = time + (random()*ad_ring_time) + ad_ring_time;
				t1 = qbi::random() * ad_ring_time;
				t2 = QF(QCPP_ADDRESS(G->ad_part, fld::nextthink, 461113));
				QCPP_STOREP(QI(t2), QI((G->time + t1) + ad_ring_time));
				// ad_part.think = ad_finish_particle;
				QSETI(G->ad_part, fld::think, 461115, G->ad_finish_particle);
			}
			// ad_ring_loop = ad_ring_loop + 1;
		}
		ad_ring_loop = ad_ring_loop + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:604
void ad_explosion_style (int ad_part_ent, glm::vec3 ad_part_org, float ad_expl_style)
{
	QCPP_ENTERF(10045, 3);
	float t5;
	glm::vec3 ad_org_volume, ad_expl_vel;
	// if (ad_expl_style & ad_PARTICLE_BURST_SHOCKWAVE) {
	if ((float)((int)ad_expl_style & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// ad_org_volume = '0 0 0';
		ad_org_volume = glm::vec3(0.0f, 0.0f, 0.0f);
		// ad_org_volume_x = ad_crandom()*16;
		ad_org_volume.x = qc::ad_crandom() * 16.0f;
		// ad_org_volume_y = ad_crandom()*16;
		ad_org_volume.y = qc::ad_crandom() * 16.0f;
		// ad_part_ent.origin = ad_part_org + ad_org_volume;
		QSETV3(ad_part_ent, fld::origin, 461129, ad_part_org + ad_org_volume);
		// setorigin (ad_part_ent, ad_part_ent.origin);
		QBUILTIN(qb::setorigin, ad_part_ent, E(ad_part_ent)->origin);
		// if (random() < 0.3) {
		t5 = qbi::random() < 0.300000012f;
		if (QI(t5))
		{
			// ad_part_ent.velocity = '0 0 0';
			QSETV3(ad_part_ent, fld::velocity, 461137, glm::vec3(0.0f, 0.0f, 0.0f));
			// if (random() < 0.5) setmodel (ad_part_ent, ad_PART_DOTSML_GREY);
			t5 = qbi::random() < 0.5f;
			if (QI(t5))
			{
				QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTSML_GREY);
				// else setmodel (ad_part_ent, ad_PART_DOTMED_GREY);
			}
			else
			{
				QBUILTIN(qb::setmodel, ad_part_ent, G->ad_PART_DOTMED_GREY);
				// ad_part_ent.frame = rint(random()*3);
			}
			F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
			QSETF(ad_part_ent, fld::frame, 461152, F(OFS_RETURN));
			// else {
			goto s461373;
		}
		// ad_expl_vel_x = ad_crandom() * 75;
		ad_expl_vel.x = qc::ad_crandom() * 75.0f;
		// ad_expl_vel_y = ad_crandom() * 75;
		ad_expl_vel.y = qc::ad_crandom() * 75.0f;
		// ad_expl_vel_z = 150 + random() * 150;
		t5 = qbi::random() * 150.0f;
		ad_expl_vel.z = 150.0f + t5;
		// ad_part_ent.velocity = ad_expl_vel;
		QSETV3(ad_part_ent, fld::velocity, 461162, ad_expl_vel);
		// ad_part_ent.avelocity = ad_vecrand(100,200,ad_FALSE);
		QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
		QSETV3(ad_part_ent, fld::avelocity, 461168, QV(OFS_RETURN));
		// ad_part_ent.movetype = ad_MOVETYPE_TOSS;
		QSETF(ad_part_ent, fld::movetype, 461170, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// ad_part_ent.gravity = 0.75;
		QSETF(ad_part_ent, fld::gravity, 461172, 0.75f);
		// ad_part_ent.flags = 0;
		QSETF(ad_part_ent, fld::flags, 461174, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_expl_style & ad_PARTICLE_BURST_SKULLUP) {
	if ((float)((int)ad_expl_style & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// ad_part_ent.origin_x = ad_part_org_x + ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::origin, 461183, ad_part_org.x + t5);
		// ad_part_ent.origin_y = ad_part_org_y + ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::origin_y, 461188, ad_part_org.y + t5);
		// if (self.health < 0) ad_part_ent.origin_z = ad_part_org_z - ad_MON_VIEWOFS;
		if (E(G->self)->health < 0.0f)
		{
			QSETF(ad_part_ent, fld::origin_z, 461194, ad_part_org.z - G->IID_NAILS_);
			// else ad_part_ent.origin_z = ad_part_org_z - ad_crandom()*ad_MON_VIEWOFS;
		}
		else
		{
			F(OFS_RETURN) = qc::ad_crandom();
			QSETF(ad_part_ent, fld::origin_z, 461200, ad_part_org.z - (F(OFS_RETURN) * G->IID_NAILS_));
			// setorigin (ad_part_ent, ad_part_ent.origin);
		}
		QBUILTIN(qb::setorigin, ad_part_ent, E(ad_part_ent)->origin);
		// ad_part_ent.velocity_x = ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::velocity, 461207, t5);
		// ad_part_ent.velocity_y = ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::velocity_y, 461211, t5);
		// ad_part_ent.velocity_z = random()*25;
		t5 = qbi::random() * 25.0f;
		QSETF(ad_part_ent, fld::velocity_z, 461215, t5);
		// ad_part_ent.avelocity = ad_vecrand(100,200,ad_FALSE);
		QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
		QSETV3(ad_part_ent, fld::avelocity, 461221, QV(OFS_RETURN));
		// ad_part_ent.movetype = ad_MOVETYPE_FLY;
		QSETF(ad_part_ent, fld::movetype, 461223, G->AID_LAVA_NAILS_);
		// ad_part_ent.flags = 0;
		QSETF(ad_part_ent, fld::flags, 461225, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_expl_style & ad_PARTICLE_BURST_LOSTUP) {
	if ((float)((int)ad_expl_style & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// ad_part_ent.origin_x = ad_part_org_x + ad_crandom()*4;
		t5 = qc::ad_crandom() * 4.0f;
		QSETF(ad_part_ent, fld::origin, 461234, ad_part_org.x + t5);
		// ad_part_ent.origin_y = ad_part_org_y + ad_crandom()*4;
		t5 = qc::ad_crandom() * 4.0f;
		QSETF(ad_part_ent, fld::origin_y, 461239, ad_part_org.y + t5);
		// ad_part_ent.origin_z = ad_part_org_z;
		QSETF(ad_part_ent, fld::origin_z, 461241, ad_part_org.z);
		// setorigin (ad_part_ent, ad_part_ent.origin);
		QBUILTIN(qb::setorigin, ad_part_ent, E(ad_part_ent)->origin);
		// ad_part_ent.velocity_x = ad_crandom()*4;
		t5 = qc::ad_crandom() * 4.0f;
		QSETF(ad_part_ent, fld::velocity, 461248, t5);
		// ad_part_ent.velocity_y = ad_crandom()*4;
		t5 = qc::ad_crandom() * 4.0f;
		QSETF(ad_part_ent, fld::velocity_y, 461252, t5);
		// ad_part_ent.velocity_z = random()*10;
		t5 = qbi::random() * 10.0f;
		QSETF(ad_part_ent, fld::velocity_z, 461256, t5);
		// ad_part_ent.avelocity = ad_vecrand(100,200,ad_FALSE);
		QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
		QSETV3(ad_part_ent, fld::avelocity, 461262, QV(OFS_RETURN));
		// ad_part_ent.movetype = ad_MOVETYPE_FLY;
		QSETF(ad_part_ent, fld::movetype, 461264, G->AID_LAVA_NAILS_);
		// ad_part_ent.flags = 0;
		QSETF(ad_part_ent, fld::flags, 461266, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_expl_style & ad_PARTICLE_BURST_MINOTAUR) {
	if ((float)((int)ad_expl_style & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		// ad_part_ent.origin_x = ad_part_org_x + ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::origin, 461275, ad_part_org.x + t5);
		// ad_part_ent.origin_y = ad_part_org_y + ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::origin_y, 461280, ad_part_org.y + t5);
		// ad_part_ent.origin_z = ad_part_org_z - ad_crandom()*ad_MON_VIEWOFS;
		F(OFS_RETURN) = qc::ad_crandom();
		QSETF(ad_part_ent, fld::origin_z, 461285, ad_part_org.z - (F(OFS_RETURN) * G->IID_NAILS_));
		// setorigin (ad_part_ent, ad_part_ent.origin);
		QBUILTIN(qb::setorigin, ad_part_ent, E(ad_part_ent)->origin);
		// ad_part_ent.velocity_x = ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::velocity, 461292, t5);
		// ad_part_ent.velocity_y = ad_crandom()*8;
		t5 = qc::ad_crandom() * 8.0f;
		QSETF(ad_part_ent, fld::velocity_y, 461296, t5);
		// ad_part_ent.velocity_z = random()*35;
		t5 = qbi::random() * 35.0f;
		QSETF(ad_part_ent, fld::velocity_z, 461300, t5);
		// ad_part_ent.avelocity = ad_vecrand(100,200,ad_FALSE);
		QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
		QSETV3(ad_part_ent, fld::avelocity, 461306, QV(OFS_RETURN));
		// ad_part_ent.movetype = ad_MOVETYPE_FLY;
		QSETF(ad_part_ent, fld::movetype, 461308, G->AID_LAVA_NAILS_);
		// ad_part_ent.flags = 0;
		QSETF(ad_part_ent, fld::flags, 461310, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_expl_style & ad_PARTICLE_BURST_UPWARD) {
	if ((float)((int)ad_expl_style & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
	{
		// ad_part_ent.origin_x = ad_part_org_x + ad_crandom()*24;
		t5 = qc::ad_crandom() * 24.0f;
		QSETF(ad_part_ent, fld::origin, 461319, ad_part_org.x + t5);
		// ad_part_ent.origin_y = ad_part_org_y + ad_crandom()*24;
		t5 = qc::ad_crandom() * 24.0f;
		QSETF(ad_part_ent, fld::origin_y, 461324, ad_part_org.y + t5);
		// ad_part_ent.origin_z = ad_part_org_z + random()*64;
		t5 = qbi::random() * 64.0f;
		QSETF(ad_part_ent, fld::origin_z, 461329, ad_part_org.z + t5);
		// setorigin (ad_part_ent, ad_part_ent.origin);
		QBUILTIN(qb::setorigin, ad_part_ent, E(ad_part_ent)->origin);
		// ad_part_ent.velocity_x = ad_crandom()*16;
		t5 = qc::ad_crandom() * 16.0f;
		QSETF(ad_part_ent, fld::velocity, 461336, t5);
		// ad_part_ent.velocity_y = ad_crandom()*16;
		t5 = qc::ad_crandom() * 16.0f;
		QSETF(ad_part_ent, fld::velocity_y, 461340, t5);
		// ad_part_ent.velocity_z = 8+random()*16;
		t5 = qbi::random() * 16.0f;
		QSETF(ad_part_ent, fld::velocity_z, 461345, 8.0f + t5);
		// ad_part_ent.movetype = ad_MOVETYPE_FLY;
		QSETF(ad_part_ent, fld::movetype, 461347, G->AID_LAVA_NAILS_);
		// ad_part_ent.flags = 0;
		QSETF(ad_part_ent, fld::flags, 461349, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_part_ent.origin = ad_part_org;
	QSETV3(ad_part_ent, fld::origin, 461352, ad_part_org);
	// setorigin (ad_part_ent, ad_part_ent.origin);
	QBUILTIN(qb::setorigin, ad_part_ent, E(ad_part_ent)->origin);
	// ad_part_ent.velocity = ad_vecrand(0,16,ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 16.0f, G->TRUE_));
	QSETV3(ad_part_ent, fld::velocity, 461361, QV(OFS_RETURN));
	// ad_part_ent.avelocity = ad_vecrand(100,200,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
	QSETV3(ad_part_ent, fld::avelocity, 461367, QV(OFS_RETURN));
	// ad_part_ent.movetype = ad_MOVETYPE_FLY;
	QSETF(ad_part_ent, fld::movetype, 461369, G->AID_LAVA_NAILS_);
	// ad_part_ent.flags = 0;
	QSETF(ad_part_ent, fld::flags, 461371, 0.0f);
	// };
s461373:
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:710
void ad_particle_implode (glm::vec3 ad_e_org, float ad_e_qty, float ad_e_speed, float ad_e_dist, float ad_p_style)
{
	QCPP_ENTERF(10046, 2);
	float ad_e_loop, ad_e_len, ad_e_traveltime, t0, t1;
	[[maybe_unused]] int ad_dpp_string;
	glm::vec3 ad_e_dir, ad_e_vdestdelta, ad_e_finaldest, v0;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// if ( (ad_part_total+ad_e_qty) >= ad_part_max - 1) return;
	t1 = G->ad_part_max - 1.0f;
	if ((G->ad_part_total + ad_e_qty) >= t1)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t0 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = G->ad_ext_dppart && t0;
	if (QI(t0))
	{
		t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (ad_p_style & ad_PARTICLE_BURST_YELLOW) ad_dpp_string = ad_DPP_BURSTPARTY;
		if ((float)((int)ad_p_style & (int)G->TRUE_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTY;
			// else if (ad_p_style & ad_PARTICLE_BURST_GREEN) ad_dpp_string = ad_DPP_BURSTPARTG;
		}
		else if ((float)((int)ad_p_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTG;
			// else if (ad_p_style & ad_PARTICLE_BURST_RED) ad_dpp_string = ad_DPP_BURSTPARTR;
		}
		else if ((float)((int)ad_p_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTR;
			// else if (ad_p_style & ad_PARTICLE_BURST_BLUE) ad_dpp_string = ad_DPP_BURSTPARTB;
		}
		else if ((float)((int)ad_p_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTB;
			// else if (ad_p_style & ad_PARTICLE_BURST_PURPLE) ad_dpp_string = ad_DPP_BURSTPARTP;
		}
		else if ((float)((int)ad_p_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTP;
			// else ad_dpp_string = ad_DPP_BURSTPARTW;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTW;
			// ad_e_loop = 0;
		}
	}
	ad_e_loop = 0.0f;
	// while (ad_e_loop < ad_e_qty) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_e_loop < ad_e_qty)) break;
		// ad_e_loop = ad_e_loop + 1; // Keep on loopin!
		ad_e_loop = ad_e_loop + 1.0f;
		// ad_part = ad_fetch_particle();
		G->ad_part = qc::ad_fetch_particle();
		// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
		if (!(E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)) continue;
		// ad_part.owner = self;
		QSETI(G->ad_part, fld::owner, 461430, G->self);
		// ad_particle_style(ad_part, ad_p_style);
		qc::ad_particle_style(G->ad_part, ad_p_style);
		// ad_e_dir = normalize(ad_vecrand(0,50,ad_TRUE));
		ad_e_dir = qbi::normalize(qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		// ad_e_finaldest = ad_e_org + ad_e_dir * (ad_e_dist + random()*50);
		t0 = qbi::random() * 50.0f;
		ad_e_finaldest = ad_e_org + (ad_e_dir * (ad_e_dist + t0));
		// ad_e_vdestdelta = ad_e_org - ad_e_finaldest;
		ad_e_vdestdelta = ad_e_org - ad_e_finaldest;
		// ad_e_len = vlen(ad_e_vdestdelta);
		ad_e_len = qbi::vlen(ad_e_vdestdelta);
		// ad_e_traveltime = ad_e_len / (ad_e_speed + random()*50);
		t0 = qbi::random() * 50.0f;
		ad_e_traveltime = ad_e_len / (ad_e_speed + t0);
		// setorigin(ad_part, ad_e_finaldest);
		QBUILTIN(qb::setorigin, G->ad_part, ad_e_finaldest);
		// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_part.movetype = ad_MOVETYPE_NOCLIP;
		QSETF(G->ad_part, fld::movetype, 461462, G->FL_CLIENT_);
		// ad_part.velocity = ad_e_vdestdelta * (1/ad_e_traveltime);
		v0 = ad_e_vdestdelta * (1.0f / ad_e_traveltime);
		QSETV3(G->ad_part, fld::velocity, 461466, v0);
		// ad_part.nextthink = time + ad_e_traveltime;
		QSETF(G->ad_part, fld::nextthink, 461469, G->time + ad_e_traveltime);
		// ad_part.think = ad_finish_particle;
		QSETI(G->ad_part, fld::think, 461471, G->ad_finish_particle);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:774
void ad_particle_explode (glm::vec3 ad_e_org, float ad_e_qty, float ad_e_time, float ad_p_style, float ad_e_style)
{
	QCPP_ENTERF(10047, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_e_loop, t0;
	int ad_dpp_string;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_e_qty = rint(ad_e_qty);
	ad_e_qty = qbi::rint(ad_e_qty);
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t0 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = G->ad_ext_dppart && t0;
	if (QI(t0))
	{
		t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (ad_e_style & ad_PARTICLE_BURST_SHOCKWAVE) {
		if ((float)((int)ad_e_style & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// if (ad_e_style & 1) pointparticles(particleeffectnum(ad_DPP_BURSTSHOCKWAVE1), ad_e_org, '0 0 0', 1);
			if ((float)((int)ad_e_style & (int)1.0f) != 0.0f)
			{
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_BURSTSHOCKWAVE1), ad_e_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				// else pointparticles(particleeffectnum(ad_DPP_BURSTSHOCKWAVE1), ad_e_org, '0 0 0', 1);
				goto s461586;
			}
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_BURSTSHOCKWAVE1), ad_e_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			goto s461586;
		}
		// if (ad_p_style & ad_PARTICLE_BURST_YELLOW) ad_dpp_string = ad_DPP_BURSTPARTY;
		if ((float)((int)ad_p_style & (int)G->TRUE_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTY;
			// else if (ad_p_style & ad_PARTICLE_BURST_GREEN) ad_dpp_string = ad_DPP_BURSTPARTG;
		}
		else if ((float)((int)ad_p_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTG;
			// else if (ad_p_style & ad_PARTICLE_BURST_RED) ad_dpp_string = ad_DPP_BURSTPARTR;
		}
		else if ((float)((int)ad_p_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTR;
			// else if (ad_p_style & ad_PARTICLE_BURST_BLUE) ad_dpp_string = ad_DPP_BURSTPARTB;
		}
		else if ((float)((int)ad_p_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTB;
			// else if (ad_p_style & ad_PARTICLE_BURST_PURPLE) ad_dpp_string = ad_DPP_BURSTPARTP;
		}
		else if ((float)((int)ad_p_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTP;
			// else ad_dpp_string = ad_DPP_BURSTPARTW;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTW;
			// pointparticles(particleeffectnum(ad_dpp_string), ad_e_org, '0 0 0', ad_e_qty);
		}
		QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, ad_dpp_string), ad_e_org, glm::vec3(0.0f, 0.0f, 0.0f), ad_e_qty);
		// };
		QCPP_LEAVE(); return;
	}
	// if ( (ad_part_total+ad_e_qty) >= ad_part_max - 1) return;
	if ((G->ad_part_total + ad_e_qty) >= (G->ad_part_max - 1.0f))
	{
		QCPP_LEAVE(); return;
	}
	// ad_e_loop = 0;
	ad_e_loop = 0.0f;
	// while (ad_e_loop < ad_e_qty) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_e_loop < ad_e_qty)) break;
		// ad_e_loop = ad_e_loop + 1; // Keep on loopin!
		ad_e_loop = ad_e_loop + 1.0f;
		// ad_part = ad_fetch_particle();
		G->ad_part = qc::ad_fetch_particle();
		// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
		if (!(E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)) continue;
		// ad_part.owner = self;
		QSETI(G->ad_part, fld::owner, 461564, G->self);
		// ad_particle_style(ad_part, ad_p_style);
		qc::ad_particle_style(G->ad_part, ad_p_style);
		// ad_explosion_style(ad_part, ad_e_org, ad_e_style);
		qc::ad_explosion_style(G->ad_part, ad_e_org, ad_e_style);
		// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_part.nextthink = ((time + (random() * ad_e_time)) + ad_e_time);
		t0 = qbi::random() * ad_e_time;
		QSETF(G->ad_part, fld::nextthink, 461581, (G->time + t0) + ad_e_time);
		// ad_part.think = ad_finish_particle;
		QSETI(G->ad_part, fld::think, 461583, G->ad_finish_particle);
	}
	// }
	// };
s461586:
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:834
void ad_particle_DPsmoke (glm::vec3 ad_e_org, glm::vec3 ad_e_dest, float ad_e_qty, float ad_e_volume, float ad_e_speedqty, float ad_e_colour)
{
	QCPP_ENTERF(10048, 2);
	float ad_e_speed;
	int ad_dpp_string;
	glm::vec3 ad_e_vel, ad_rnd_vec;
	bool t0;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_e_qty = rint(ad_e_qty);
	ad_e_qty = qbi::rint(ad_e_qty);
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t0 = G->ad_ext_dppart != 0.0f;
	if (t0)
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t0 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	if ((G->ad_ext_dppart && t0) && E(G->world)->ad_sprite_particles == G->cVR_OffHand)
	{
		// if (ad_e_colour == 1) ad_dpp_string = ad_DPP_VELSMOKEGREY2;
		switch (qcpp_case(ad_e_colour))
		{
		case 1:
			ad_dpp_string = G->ad_DPP_VELSMOKEGREY2;
			// else if (ad_e_colour == 2) ad_dpp_string = ad_DPP_VELSMOKEWHITE;
			break;
		case 2:
			ad_dpp_string = G->ad_DPP_VELSMOKEWHITE;
			// else if (ad_e_colour == 3) ad_dpp_string = ad_DPP_VELSMOKETOXIC;
			break;
		case 3:
			ad_dpp_string = G->ad_DPP_VELSMOKETOXIC;
			// else if (ad_e_colour == 4) ad_dpp_string = ad_DPP_VELSMOKEGREEN;
			break;
		case 4:
			ad_dpp_string = G->ad_DPP_VELSMOKEGREEN;
			// else if (ad_e_colour == 5) ad_dpp_string = ad_DPP_VELSMOKEPURPLE;
			break;
		case 5:
			ad_dpp_string = G->ad_DPP_VELSMOKEPURPLE;
			// else if (ad_e_colour == 6) ad_dpp_string = ad_DPP_VELSMOKERED;
			break;
		case 6:
			ad_dpp_string = G->ad_DPP_VELSMOKERED;
			// else if (ad_e_colour == 7) ad_dpp_string = ad_DPP_VELSMOKEFIRE;
			break;
		case 7:
			ad_dpp_string = G->ad_DPP_VELSMOKEFIRE;
			// else ad_dpp_string = ad_DPP_VELSMOKEGREY1;
			break;
		default:
			ad_dpp_string = G->ad_DPP_VELSMOKEGREY1;
			// ad_rnd_vec = ad_vecrand(0, ad_e_volume, ad_TRUE);
			break;
		}
		ad_rnd_vec = qc::ad_vecrand(0.0f, ad_e_volume, G->TRUE_);
		// ad_e_org = ad_e_org + ad_rnd_vec;
		ad_e_org = ad_e_org + ad_rnd_vec;
		// ad_e_dest = ad_e_dest + ad_rnd_vec;
		ad_e_dest = ad_e_dest + ad_rnd_vec;
		// ad_e_speed = random() * ad_e_speedqty;
		ad_e_speed = qbi::random() * ad_e_speedqty;
		// ad_e_vel = ((ad_e_dest - ad_e_org) * 0.015625) * ad_e_speed;
		ad_e_vel = ((ad_e_dest - ad_e_org) * 0.015625f) * ad_e_speed;
		// pointparticles(particleeffectnum(ad_dpp_string), ad_e_org, ad_e_vel, ad_e_qty);
		QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, ad_dpp_string), ad_e_org, ad_e_vel, ad_e_qty);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:879
void ad_particle_stream (glm::vec3 ad_e_org, glm::vec3 ad_e_dest, float ad_e_qty, float ad_e_time, float ad_e_volume, float ad_e_speedqty, float ad_p_style)
{
	QCPP_ENTERF(10049, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_e_loop, ad_e_speed, t0;
	int ad_dpp_string;
	glm::vec3 ad_e_vel, ad_rnd_vec;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_e_qty = rint(ad_e_qty);
	ad_e_qty = qbi::rint(ad_e_qty);
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t0 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = G->ad_ext_dppart && t0;
	if (QI(t0))
	{
		t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (ad_p_style & ad_PARTICLE_BURST_YELLOW) ad_dpp_string = ad_DPP_BURSTPARTY;
		if ((float)((int)ad_p_style & (int)G->TRUE_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTY;
			// else if (ad_p_style & ad_PARTICLE_BURST_GREEN) ad_dpp_string = ad_DPP_BURSTPARTG;
		}
		else if ((float)((int)ad_p_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTG;
			// else if (ad_p_style & ad_PARTICLE_BURST_RED) ad_dpp_string = ad_DPP_BURSTPARTR;
		}
		else if ((float)((int)ad_p_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTR;
			// else if (ad_p_style & ad_PARTICLE_BURST_BLUE) ad_dpp_string = ad_DPP_BURSTPARTB;
		}
		else if ((float)((int)ad_p_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTB;
			// else if (ad_p_style & ad_PARTICLE_BURST_PURPLE) ad_dpp_string = ad_DPP_BURSTPARTP;
		}
		else if ((float)((int)ad_p_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTP;
			// else ad_dpp_string = ad_DPP_BURSTPARTW;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTW;
			// ad_rnd_vec = ad_vecrand(0, ad_e_volume, ad_TRUE);
		}
		ad_rnd_vec = qc::ad_vecrand(0.0f, ad_e_volume, G->TRUE_);
		// ad_e_org = ad_e_org + ad_rnd_vec;
		ad_e_org = ad_e_org + ad_rnd_vec;
		// ad_e_dest = ad_e_dest + ad_rnd_vec;
		ad_e_dest = ad_e_dest + ad_rnd_vec;
		// ad_e_speed = random() * ad_e_speedqty;
		ad_e_speed = qbi::random() * ad_e_speedqty;
		// ad_e_vel = normalize(ad_e_dest - ad_e_org) * ad_e_speed;
		ad_e_vel = qbi::normalize(ad_e_dest - ad_e_org) * ad_e_speed;
		// pointparticles(particleeffectnum(ad_dpp_string), ad_e_org, ad_e_vel*64, ad_e_qty);
		QBUILTIN(qb::particleeffectnum, ad_dpp_string);
		QBUILTIN(qb::pointparticles, F(OFS_RETURN), ad_e_org, ad_e_vel * 64.0f, ad_e_qty);
		// };
		QCPP_LEAVE(); return;
	}
	// if ( (ad_part_total+ad_e_qty) >= ad_part_max - 1) return;
	if ((G->ad_part_total + ad_e_qty) >= (G->ad_part_max - 1.0f))
	{
		QCPP_LEAVE(); return;
	}
	// ad_e_loop = 0;
	ad_e_loop = 0.0f;
	// while (ad_e_loop < ad_e_qty) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_e_loop < ad_e_qty)) break;
		// ad_e_loop = ad_e_loop + 1; // Keep on loopin!
		ad_e_loop = ad_e_loop + 1.0f;
		// ad_rnd_vec = ad_vecrand(0, ad_e_volume, ad_TRUE);
		ad_rnd_vec = qc::ad_vecrand(0.0f, ad_e_volume, G->TRUE_);
		// ad_e_speed = random() * ad_e_speedqty;
		ad_e_speed = qbi::random() * ad_e_speedqty;
		// ad_part = ad_fetch_particle();
		G->ad_part = qc::ad_fetch_particle();
		// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
		if (!(E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)) continue;
		// ad_part.owner = self;
		QSETI(G->ad_part, fld::owner, 461742, G->self);
		// ad_particle_style(ad_part, ad_p_style);
		qc::ad_particle_style(G->ad_part, ad_p_style);
		// ad_part.origin = ad_e_org + ad_rnd_vec;
		QSETV3(G->ad_part, fld::origin, 461748, ad_e_org + ad_rnd_vec);
		// setorigin (ad_part, ad_part.origin);
		QBUILTIN(qb::setorigin, G->ad_part, E(G->ad_part)->origin);
		// ad_part.velocity = ((ad_e_dest + ad_rnd_vec) - ad_e_org) * ad_e_speed;
		QSETV3(G->ad_part, fld::velocity, 461756, ((ad_e_dest + ad_rnd_vec) - ad_e_org) * ad_e_speed);
		// ad_part.avelocity = ad_vecrand(100,200,ad_FALSE);
		QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
		QSETV3(G->ad_part, fld::avelocity, 461762, QV(OFS_RETURN));
		// ad_part.movetype = ad_MOVETYPE_FLY;
		QSETF(G->ad_part, fld::movetype, 461764, G->AID_LAVA_NAILS_);
		// ad_part.flags = 0;
		QSETF(G->ad_part, fld::flags, 461766, 0.0f);
		// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_part.nextthink = ((time + (random() * ad_e_time)) + ad_e_time);
		t0 = qbi::random() * ad_e_time;
		QSETF(G->ad_part, fld::nextthink, 461776, (G->time + t0) + ad_e_time);
		// ad_part.think = ad_finish_particle;
		QSETI(G->ad_part, fld::think, 461778, G->ad_finish_particle);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:943
void ad_particle_debuff (glm::vec3 ad_debuff_center, float ad_debuff_volsize, float ad_debuff_qty, float ad_debuff_style)
{
	QCPP_ENTERF(10050, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_debuff_loop, ad_debuff_time, t0;
	int ad_dpp_string = I(77192); // (read before written on a path: the VM's slot)
	glm::vec3 ad_debuff_org, ad_debuff_vol;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t0 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = G->ad_ext_dppart && t0;
	if (QI(t0))
	{
		t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (ad_debuff_style & ad_PARTICLE_BURST_YELLOW) ad_dpp_string = ad_DPP_RINGPARTY;
		if ((float)((int)ad_debuff_style & (int)G->TRUE_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTY;
			// else if (ad_debuff_style & ad_PARTICLE_BURST_GREEN) ad_dpp_string = ad_DPP_RINGPARTG;
		}
		else if ((float)((int)ad_debuff_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTG;
			// else if (ad_debuff_style & ad_PARTICLE_BURST_RED) ad_dpp_string = ad_DPP_RINGPARTR;
		}
		else if ((float)((int)ad_debuff_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTR;
			// else if (ad_debuff_style & ad_PARTICLE_BURST_BLUE) ad_dpp_string = ad_DPP_RINGPARTB;
		}
		else if ((float)((int)ad_debuff_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTB;
			// else if (ad_debuff_style & ad_PARTICLE_BURST_PURPLE) ad_dpp_string = ad_DPP_RINGPARTP;
		}
		else if ((float)((int)ad_debuff_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTP;
			// else ad_dpp_string = ad_DPP_RINGPARTW;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_RINGPARTW;
			// else {
			// if ( (ad_part_total+ad_debuff_qty) >= ad_part_max - 1) return;
		}
	}
	else
	{
		t1 = G->ad_part_max - 1.0f;
		if ((G->ad_part_total + ad_debuff_qty) >= t1)
		{
			QCPP_LEAVE(); return;
		}
		// ad_debuff_loop = 0;
	}
	ad_debuff_loop = 0.0f;
	// ad_debuff_time = 2;
	ad_debuff_time = 2.0f;
	// while (ad_debuff_loop < ad_debuff_qty) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_debuff_loop < ad_debuff_qty)) break;
		// ad_debuff_vol = ad_vecrand(0,ad_debuff_volsize,ad_TRUE);
		ad_debuff_vol = qc::ad_vecrand(0.0f, ad_debuff_volsize, G->TRUE_);
		// ad_debuff_org = ad_debuff_center + ad_debuff_vol;
		ad_debuff_org = ad_debuff_center + ad_debuff_vol;
		// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE)
		t0 = G->ad_ext_dppart != 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
			t0 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		t0 = G->ad_ext_dppart && t0;
		if (QI(t0))
		{
			t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// pointparticles(particleeffectnum(ad_dpp_string), ad_debuff_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, ad_dpp_string), ad_debuff_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_part = ad_fetch_particle();
		}
		else
		{
			G->ad_part = qc::ad_fetch_particle();
			// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
			if (E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)
			{
				// ad_part.owner = self;
				QSETI(G->ad_part, fld::owner, 461864, G->self);
				// ad_part.movetype = ad_MOVETYPE_NOCLIP;
				QSETF(G->ad_part, fld::movetype, 461866, G->FL_CLIENT_);
				// ad_particle_style(ad_part, ad_debuff_style);
				qc::ad_particle_style(G->ad_part, ad_debuff_style);
				// setorigin (ad_part, ad_debuff_org);
				QBUILTIN(qb::setorigin, G->ad_part, ad_debuff_org);
				// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
				QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
				// ad_part.velocity = ad_vecrand(0,2,ad_TRUE);
				QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 2.0f, G->TRUE_));
				QSETV3(G->ad_part, fld::velocity, 461882, QV(OFS_RETURN));
				// ad_part.velocity_z = 8 + random()*24;
				t0 = qbi::random() * 24.0f;
				QSETF(G->ad_part, fld::velocity_z, 461887, 8.0f + t0);
				// ad_part.nextthink = time + (random()*ad_debuff_time) + ad_debuff_time;
				t0 = qbi::random() * ad_debuff_time;
				t1 = QF(QCPP_ADDRESS(G->ad_part, fld::nextthink, 461893));
				QCPP_STOREP(QI(t1), QI((G->time + t0) + ad_debuff_time));
				// ad_part.think = ad_finish_particle;
				QSETI(G->ad_part, fld::think, 461895, G->ad_finish_particle);
			}
			// ad_debuff_loop = ad_debuff_loop + 1;
		}
		ad_debuff_loop = ad_debuff_loop + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_generate.qc:1007
void ad_particle_dust (glm::vec3 ad_dust_center, float ad_dust_qty, float ad_dust_volsize, float ad_dust_style)
{
	QCPP_ENTERF(10051, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_dust_loop, ad_dust_time, t0;
	int ad_dpp_string = I(77207); // (read before written on a path: the VM's slot)
	glm::vec3 ad_dust_org, ad_dust_vol;
	// if (ad_query_configflag(ad_SVR_PARTICLES) != ad_SVR_PARTICLES) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) != G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE) {
	t0 = G->ad_ext_dppart != 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
		t0 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	t0 = G->ad_ext_dppart && t0;
	if (QI(t0))
	{
		t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (ad_dust_style & ad_PARTICLE_BURST_YELLOW) ad_dpp_string = ad_DPP_RINGPARTY;
		if ((float)((int)ad_dust_style & (int)G->TRUE_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTY;
			// else if (ad_dust_style & ad_PARTICLE_BURST_GREEN) ad_dpp_string = ad_DPP_RINGPARTG;
		}
		else if ((float)((int)ad_dust_style & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTG;
			// else if (ad_dust_style & ad_PARTICLE_BURST_RED) ad_dpp_string = ad_DPP_RINGPARTR;
		}
		else if ((float)((int)ad_dust_style & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTR;
			// else if (ad_dust_style & ad_PARTICLE_BURST_BLUE) ad_dpp_string = ad_DPP_RINGPARTB;
		}
		else if ((float)((int)ad_dust_style & (int)G->FL_CLIENT_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTB;
			// else if (ad_dust_style & ad_PARTICLE_BURST_PURPLE) ad_dpp_string = ad_DPP_RINGPARTP;
		}
		else if ((float)((int)ad_dust_style & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTP;
			// else ad_dpp_string = ad_DPP_RINGPARTW;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_RINGPARTW;
			// else {
			// if ( (ad_part_total+ad_dust_qty) >= ad_part_max - 1) return;
		}
	}
	else
	{
		t1 = G->ad_part_max - 1.0f;
		if ((G->ad_part_total + ad_dust_qty) >= t1)
		{
			QCPP_LEAVE(); return;
		}
		// ad_dust_loop = 0;
	}
	ad_dust_loop = 0.0f;
	// ad_dust_time = 1;
	ad_dust_time = 1.0f;
	// while (ad_dust_loop < ad_dust_qty) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_dust_loop < ad_dust_qty)) break;
		// ad_dust_vol = ad_vecrand(0,ad_dust_volsize,ad_TRUE);
		ad_dust_vol = qc::ad_vecrand(0.0f, ad_dust_volsize, G->TRUE_);
		// ad_dust_org = ad_dust_center + ad_dust_vol;
		ad_dust_org = ad_dust_center + ad_dust_vol;
		// if (ad_ext_dppart && ad_query_configflag(ad_SVR_SPRPARTON) == ad_FALSE && world.ad_sprite_particles == ad_FALSE)
		t0 = G->ad_ext_dppart != 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::ad_query_configflag(G->FL_ONGROUND_);
			t0 = F(OFS_RETURN) == G->cVR_OffHand;
		}
		t0 = G->ad_ext_dppart && t0;
		if (QI(t0))
		{
			t1 = E(G->world)->ad_sprite_particles == G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// pointparticles(particleeffectnum(ad_dpp_string), ad_dust_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, ad_dpp_string), ad_dust_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_part = ad_fetch_particle();
		}
		else
		{
			G->ad_part = qc::ad_fetch_particle();
			// if (ad_part.ad_classtype == ad_CT_PARTICLE) {
			if (E(G->ad_part)->ad_classtype == G->GH_HOLD_SPEED_)
			{
				// ad_part.owner = self;
				QSETI(G->ad_part, fld::owner, 461982, G->self);
				// ad_part.movetype = ad_MOVETYPE_NOCLIP;
				QSETF(G->ad_part, fld::movetype, 461984, G->FL_CLIENT_);
				// ad_part.solid = ad_SOLID_NOT;
				QSETF(G->ad_part, fld::solid, 461986, 0.0f);
				// ad_particle_style(ad_part, ad_dust_style);
				qc::ad_particle_style(G->ad_part, ad_dust_style);
				// setorigin (ad_part, ad_dust_org);
				QBUILTIN(qb::setorigin, G->ad_part, ad_dust_org);
				// setsize (ad_part, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
				QBUILTIN(qb::setsize, G->ad_part, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
				// ad_part.velocity = ad_vecrand(0,35,ad_TRUE);
				QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 35.0f, G->TRUE_));
				QSETV3(G->ad_part, fld::velocity, 462002, QV(OFS_RETURN));
				// ad_part.velocity_z = -100 - random()*100;
				t0 = qbi::random() * 100.0f;
				QSETF(G->ad_part, fld::velocity_z, 462007, -100.0f - t0);
				// ad_part.avelocity = '300 300 300';
				QSETV3(G->ad_part, fld::avelocity, 462009, glm::vec3(300.0f, 300.0f, 300.0f));
				// ad_part.nextthink = time + (random()*ad_dust_time) + ad_dust_time;
				t0 = qbi::random() * ad_dust_time;
				t1 = QF(QCPP_ADDRESS(G->ad_part, fld::nextthink, 462015));
				QCPP_STOREP(QI(t1), QI((G->time + t0) + ad_dust_time));
				// ad_part.think = ad_finish_particle;
				QSETI(G->ad_part, fld::think, 462017, G->ad_finish_particle);
			}
			// ad_dust_loop = ad_dust_loop + 1;
		}
		ad_dust_loop = ad_dust_loop + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_emit_checksource ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_emit_checksource ();
}
void ad_emitdpp_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_emitdpp_particle ();
	QCPP_DONEG();
}
void ad_emitdpp_fcircle ()
{
	float *const qg = qcvm->globals;
	qc::ad_emitdpp_fcircle ();
	QCPP_DONEG();
}
void ad_pe_splash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pe_splash1 ();
	QCPP_DONEG();
}
void ad_pe_splash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pe_splash2 ();
	QCPP_DONEG();
}
void ad_pe_splash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pe_splash3 ();
	QCPP_DONEG();
}
void ad_pe_splash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pe_splash4 ();
	QCPP_DONEG();
}
void ad_pe_splash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pe_splash5 ();
	QCPP_DONEG();
}
void ad_pe_splash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pe_splash6 ();
	QCPP_DONEG();
}
void ad_emitepp_weather ()
{
	float *const qg = qcvm->globals;
	qc::ad_emitepp_weather ();
	QCPP_DONEG();
}
void ad_emit_weather_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_emit_weather_think ();
	QCPP_DONEG();
}
void ad_emit_weather ()
{
	float *const qg = qcvm->globals;
	qc::ad_emit_weather ();
	QCPP_DONEG();
}
void ad_emit_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_emit_particle ();
	QCPP_DONEG();
}
void ad_particle_style ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_style (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_particle_ring ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_ring (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	QCPP_DONEG();
}
void ad_explosion_style ()
{
	float *const qg = qcvm->globals;
	qc::ad_explosion_style (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_particle_implode ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_implode (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void ad_particle_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_explode (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void ad_particle_DPsmoke ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_DPsmoke (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void ad_particle_stream ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_stream (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
	QCPP_DONEG();
}
void ad_particle_debuff ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_debuff (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_particle_dust ()
{
	float *const qg = qcvm->globals;
	qc::ad_particle_dust (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
} // namespace qct
