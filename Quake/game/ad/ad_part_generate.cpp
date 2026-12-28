// ad_part_generate.cpp -- the game code of QuakeC's ad/ad_part_generate.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "gview/ad/ad_part_generate.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int pos1 = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int ad_pos3_z = 3077;
constexpr int velocity = 16;
constexpr int classname = 28;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int origin = 10;
constexpr int ad_part_vol_z = 3767;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_emit_checksource = 10030;
constexpr int ad_emitdpp_particle = 10031;
constexpr int ad_emitdpp_fcircle = 10032;
constexpr int ad_pe_splash1 = 10033;
constexpr int ad_pe_splash2 = 10034;
constexpr int ad_pe_splash3 = 10035;
constexpr int ad_pe_splash4 = 10036;
constexpr int ad_pe_splash5 = 10037;
constexpr int ad_pe_splash6 = 10038;
constexpr int ad_emitepp_weather = 10039;
constexpr int ad_emit_weather_think = 10040;
constexpr int ad_emit_weather = 10041;
constexpr int ad_emit_particle = 10042;
constexpr int ad_particle_style = 10043;
constexpr int ad_particle_ring = 10044;
constexpr int ad_explosion_style = 10045;
constexpr int ad_particle_implode = 10046;
constexpr int ad_particle_explode = 10047;
constexpr int ad_particle_DPsmoke = 10048;
constexpr int ad_particle_stream = 10049;
constexpr int ad_particle_debuff = 10050;
constexpr int ad_particle_dust = 10051;
constexpr int ad_finish_particle = 10024;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_part_generate.qc:19
float ad_emit_checksource (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emit_checksource);
	if (self->ad_entno_unique != E (self->ad_pemit_source)->ad_entno_unique)
	{
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_STYLE_EMPTY);
	}
	if (self->ad_part_style == qk::ad_PARTICLE_STYLE_EMPTY)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	else if (self->ad_part_style != qk::ad_PARTICLE_STYLE_RESPAWN)
	{
		if ((float)((int)E (self->ad_pemit_source)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			self.set (&qfields::state, qk::ad_STATE_OFF);
		}
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_part_generate.qc:50
void ad_emitdpp_particle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emitdpp_particle);
	if (qc::ad_emit_checksource (self) != 0.0f)
	{
		return;
	}
	if (!QI (G->ad_ext_dppart))
	{
		self.set (&qfields::think, game::Fn (fnum::ad_emit_particle));
		self.set (&qfields::nextthink, G->time + qbi::random ());
		qc::ad_extend_particlechain ();
		return;
	}
	if (self->ad_pemit_target)
	{
		self.set (&qfields::ad_dpp_vel,
		          qbi::normalize (E (self->ad_pemit_target)->origin - E (self->ad_pemit_source)->origin));
	}
	if (!QI (qc::ad_CheckZeroVector (self->ad_part_vol)))
	{
		if (E (self->ad_pemit_source)->ad_bsporigin != 0.0f)
		{
			glm::vec3 v0 = E (self->ad_pemit_source)->origin;
			self.set (&qfields::pos1, v0 + qc::ad_bmodel_origin (self->ad_pemit_source));
		}
		else
		{
			self.set (&qfields::pos1, E (self->ad_pemit_source)->origin);
		}
		QSETF (self,
		       fld::pos1,
		       459923,
		       self->pos1.x + ((qbi::random () * (self->ad_part_vol.x * 2.0f)) - self->ad_part_vol.x));
		QSETF (self,
		       fld::pos1_y,
		       459933,
		       self->pos1.y + ((qbi::random () * (self->ad_part_vol.y * 2.0f)) - self->ad_part_vol.y));
		float t0 = self->pos1.z;
		F (OFS_RETURN) = qbi::random ();
		QSETF (self, fld::pos1_z, 459943, t0 + ((F (OFS_RETURN) * (self->ad_part_vol.z * 2.0f)) - self->ad_part_vol.z));
	}
	else
	{
		self.set (&qfields::pos1, E (self->ad_pemit_source)->origin);
	}
	self.set (&qfields::pos1, self->pos1 + E (self->ad_pemit_source)->ad_part_ofs);
	bi::particleeffectnum (self->ad_dpp_name);
	bi::pointparticles (F (OFS_RETURN), self->pos1, self->ad_dpp_vel, 1.0f);
	self.set (&qfields::think, game::Fn (fnum::ad_emitdpp_particle));
	self.set (&qfields::nextthink, (G->time + self->ad_dpp_wait) + (qbi::random () * self->ad_dpp_rnd));
}

// ad/ad_part_generate.qc:99
void ad_emitdpp_fcircle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emitdpp_fcircle);
	if (qc::ad_emit_checksource (self) != 0.0f)
	{
		return;
	}
	if (!QI (G->ad_ext_dppart))
	{
		self.set (&qfields::think, game::Fn (fnum::ad_emit_particle));
		self.set (&qfields::nextthink, G->time + qbi::random ());
		return;
	}
	float ad_loop_cnt = 4.0f;
	while (frame.turn () && (ad_loop_cnt > 0.0f))
	{
		ad_loop_cnt = ad_loop_cnt - 1.0f;
		glm::vec3 ad_circle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
		ad_circle_vec.y = ad_circle_vec.y + qbi::rint (qbi::random () * 360.0f);
		bi::makevectors (ad_circle_vec);
		glm::vec3 ad_circle_org = E (self->ad_pemit_source)->origin + (G->v_forward * self->ad_part_vol.x);
		bi::particleeffectnum (self->ad_dpp_name);
		bi::pointparticles (F (OFS_RETURN), ad_circle_org, self->ad_dpp_vel, 1.0f);
	}
	if (self->ad_part_vol.x == 56.0f)
	{
		bi::particleeffectnum (Str (G->ad_DPP_FCIRCLE_RING));
		bi::pointparticles (F (OFS_RETURN), E (self->ad_pemit_source)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_emitdpp_fcircle));
	self.set (&qfields::nextthink, (G->time + self->ad_dpp_wait) + (qbi::random () * self->ad_dpp_rnd));
}

// ad/ad_part_generate.qc:149
void ad_emitepp_weather (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emitepp_weather);
	if ((self->ad_attack_speed < G->time) && (self->speed > 0.0f))
	{
		self.set (&qfields::ad_attack_speed, (G->time + self->speed) + (qbi::random () * self->speed));
		float t91 = qc::ad_crandom ();
		QSETF (self, fld::ad_pos3_x, 460080, t91 * self->pos2.x);
		float t92 = qc::ad_crandom ();
		QSETF (self, fld::ad_pos3_y, 460085, t92 * self->pos2.y);
	}
	self.set (&qfields::t_width, self->pos1.x + (qbi::random () * self->pos1.z));
	self.set (&qfields::t_length, (self->count * 0.75f) + ((qbi::random () * 0.5f) * self->count));
	QSETF (self, fld::ad_pos3_z, 460110, (self->pos2.z * 0.75f) + ((qbi::random () * 0.5f) * self->pos2.z));
	if (qc::ad_query_weathersystem () == 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_emitepp_weather));
		self.set (&qfields::nextthink, G->time + 2.0f);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_PARTICLE_WEATHER_SNOW) != 0.0f)
	{
		bi::te_particlesnow (self->ad_bbmins, self->ad_bbmaxs, self->ad_pos3, self->t_length, self->t_width);
	}
	else
	{
		bi::te_particlerain (self->ad_bbmins, self->ad_bbmaxs, self->ad_pos3, self->t_length, self->t_width);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_emitepp_weather));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_part_generate.qc:189
void ad_emit_weather_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emit_weather_think);
	if (self->origin.z < (self->pos2.z + -4.0f))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (self, self->pos2 + glm::vec3 (0.0f, 0.0f, 12.0f));
		bi::setmodel (self, self->ad_headmdl);
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::playFrame (game::Fn (fnum::ad_pe_splash1), self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_emit_weather_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_part_generate.qc:205
void ad_emit_weather (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emit_weather);
	if (qc::ad_emit_checksource (self) != 0.0f)
	{
		return;
	}
	if (!QI (G->ad_ext_dppart))
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_emit_weather));
	if (!self->enemy)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	if (!QI ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT)))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	float t90 = qc::ad_range_distance (self, self->enemy, 1.0f);
	if (t90 < self->ad_wakeup_dist)
	{
		self.set (&qfields::nextthink, (G->time + self->ad_spawn_base) + (qbi::random () * self->ad_spawn_rand));
		if (!(self->ad_pemit_tcount < self->ad_part_limit))
		{
			return;
		}
		G->ad_part = qc::ad_fetch_particle ();
		if (!(E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE))
		{
			return;
		}
		G->ad_part.set (&qfields::owner, self);
		self.set (&qfields::ad_pemit_tcount, self->ad_pemit_tcount + 1.0f);
		G->ad_part.set (&qfields::movetype, self->ad_part_movetype);
		bi::setmodel (G->ad_part, self->ad_spr_name1);
		G->ad_part.set (&qfields::ad_headmdl, self->ad_spr_name2);
		bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		QSETF (G->ad_part, fld::velocity, 460238, self->ad_part_velrand.x * qbi::random ());
		QSETF (G->ad_part, fld::velocity_y, 460243, self->ad_part_velrand.y * qbi::random ());
		QSETF (G->ad_part, fld::velocity_z, 460248, self->ad_part_velrand.z * qbi::random ());
		G->ad_part.set (&qfields::velocity, E (G->ad_part)->velocity + self->ad_part_vel);
		QSETF (G->ad_part, fld::velocity_z, 460257, 0.0f - E (G->ad_part)->velocity.z);
		QSETF (G->ad_part, fld::pos1, 460262, self->pos1.x * qbi::random ());
		QSETF (G->ad_part, fld::pos1_y, 460267, self->pos1.y * qbi::random ());
		QSETF (G->ad_part, fld::pos1_z, 460269, 0.0f);
		G->ad_part.set (&qfields::pos1, E (G->ad_part)->pos1 + self->pos2);
		bi::setorigin (G->ad_part, E (G->ad_part)->pos1);
		bi::traceline (E (G->ad_part)->pos1, E (G->ad_part)->pos1 + glm::vec3 (0.0f, 0.0f, -4096.0f), 1.0f, self);
		G->ad_part.set (&qfields::pos2, G->trace_endpos);
		if (G->trace_inwater != 0.0f)
		{
			self.set (&qfields::height, 8.0f);
		}
		else
		{
			self.set (&qfields::count, 0.0f);
		}
		while (frame.turn () && (self->height > 0.0f))
		{
			if (qbi::fabs (E (G->ad_part)->pos2.z - E (G->ad_part)->pos1.z) < 8.0f)
			{
				self.set (&qfields::height, 0.0f);
			}
			QSETV3 (G->ad_part, fld::ad_pos3_x, 460307, E (G->ad_part)->pos1);
			QSETF (G->ad_part,
			       fld::ad_pos3_z,
			       460315,
			       E (G->ad_part)->pos1.z + ((E (G->ad_part)->pos2.z - E (G->ad_part)->pos1.z) * 0.5f));
			bi::traceline (E (G->ad_part)->pos1, E (G->ad_part)->ad_pos3, 1.0f, self);
			if (G->trace_inwater != 0.0f)
			{
				G->ad_part.set (&qfields::pos2, E (G->ad_part)->ad_pos3);
			}
			else
			{
				G->ad_part.set (&qfields::pos1, E (G->ad_part)->ad_pos3);
			}
			self.set (&qfields::height, self->height - 1.0f);
		}
		G->ad_part.set (&qfields::think, game::Fn (fnum::ad_emit_weather_think));
		G->ad_part.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	self.set (&qfields::nextthink, (G->time + self->ad_wakeup_timer) + (qbi::random () * self->ad_spawn_rand));
}

// ad/ad_part_generate.qc:289
void ad_emit_particle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_emit_particle);
	glm::vec3 ad_angle_vec, v0;
	if (qc::ad_emit_checksource (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_emit_particle));
	if (!self->enemy)
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	}
	if (!QI ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT)))
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	float t90 = qc::ad_range_distance (self, self->enemy, 1.0f);
	if (t90 < self->ad_wakeup_dist)
	{
		self.set (&qfields::nextthink, (G->time + self->ad_spawn_base) + (qbi::random () * self->ad_spawn_rand));
		if (!(self->ad_pemit_tcount < self->ad_part_limit))
		{
			return;
		}
		G->ad_part = qc::ad_fetch_particle ();
		if (!(E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE))
		{
			return;
		}
		G->ad_part.set (&qfields::owner, self);
		self.set (&qfields::ad_pemit_tcount, self->ad_pemit_tcount + 1.0f);
		// 6=Gravity, 8=Noclip, 10=Bounce
		G->ad_part.set (&qfields::movetype, self->ad_part_movetype);
		float ad_randno = qbi::random ();
		if (ad_randno < 0.300000012f)
		{
			bi::setmodel (G->ad_part, self->ad_spr_name1);
		}
		else if (ad_randno < 0.600000024f)
		{
			bi::setmodel (G->ad_part, self->ad_spr_name2);
		}
		else
		{
			bi::setmodel (G->ad_part, self->ad_spr_name3);
		}
		if (self->ad_spr_frame == 1.0f)
		{
			G->ad_part.set (&qfields::frame, qbi::rint (qbi::random () * 1.39999998f));
		}
		else if (self->ad_spr_frame == 2.0f)
		{
			G->ad_part.set (&qfields::frame, qbi::rint (qbi::random () * 2.0f));
		}
		else
		{
			G->ad_part.set (&qfields::frame, qbi::rint (qbi::random () * 3.4000001f));
		}
		bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		if (self->ad_part_veltype == qk::ad_PARTICLE_ORIGIN_CIRCLE)
		{
			ad_angle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
			ad_angle_vec.y = ad_angle_vec.y + self->ad_circular_angle;
			bi::makevectors (ad_angle_vec);
			G->ad_part.set (&qfields::origin, self->origin + (G->v_forward * self->ad_part_vol.x));
			bi::setorigin (G->ad_part, E (G->ad_part)->origin + self->ad_part_ofs);
			self.set (&qfields::ad_circular_angle, qc::ad_anglemod (self->ad_circular_angle + self->ad_part_vol.y));
		}
		else if (self->ad_part_veltype == qk::ad_PARTICLE_ORIGIN_RANDCIRCLE)
		{
			ad_angle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
			ad_angle_vec.y = ad_angle_vec.y + qbi::rint (qbi::random () * 360.0f);
			bi::makevectors (ad_angle_vec);
			G->ad_part.set (&qfields::origin, self->origin + (G->v_forward * self->ad_part_vol.x));
			bi::setorigin (G->ad_part, E (G->ad_part)->origin + self->ad_part_ofs);
		}
		else if (self->ad_part_veltype == qk::ad_PARTICLE_ORIGIN_SPIRAL)
		{
			ad_angle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
			ad_angle_vec.y = ad_angle_vec.y + self->ad_circular_angle;
			bi::makevectors (ad_angle_vec);
			if (self->lefty == 0.0f)
			{
				self.set (&qfields::lefty, 1.0f);
			}
			QSETF (self, fld::ad_part_vol_z, 460515, self->ad_part_vol.z + self->lefty);
			if (self->ad_part_vol.z == 0.0f)
			{
				self.set (&qfields::lefty, 1.0f);
			}
			if (self->ad_part_vol.z == self->ad_part_vol.x)
			{
				self.set (&qfields::lefty, -1.0f);
			}
			G->ad_part.set (&qfields::origin, self->origin + (G->v_forward * self->ad_part_vol.z));
			bi::setorigin (G->ad_part, E (G->ad_part)->origin + self->ad_part_ofs);
			self.set (&qfields::ad_circular_angle, qc::ad_anglemod (self->ad_circular_angle + self->ad_part_vol.y));
		}
		else if (self->ad_part_veltype == qk::ad_PARTICLE_ORIGIN_CENTER)
		{
			G->ad_part.set (&qfields::origin, E (self->ad_pemit_source)->origin + self->ad_part_ofs);
			bi::setorigin (G->ad_part, E (G->ad_part)->origin);
		}
		else
		{
			if (E (self->ad_pemit_source)->ad_bsporigin != 0.0f)
			{
				v0 = E (self->ad_pemit_source)->origin;
				v0 = v0 + qc::ad_bmodel_origin (self->ad_pemit_source);
				G->ad_part.set (&qfields::pos1, v0);
				G->ad_part.set (&qfields::origin, E (G->ad_part)->pos1);
				if (qc::ad_CheckZeroVector (self->ad_part_vol) != 0.0f)
				{
					self.set (&qfields::ad_part_vol, E (self->ad_pemit_source)->size * 0.5f);
				}
			}
			else
			{
				G->ad_part.set (&qfields::origin, E (self->ad_pemit_source)->origin + self->ad_part_ofs);
			}
			QSETF (G->ad_part,
			       fld::origin,
			       460598,
			       E (G->ad_part)->origin.x + ((qbi::random () * (self->ad_part_vol.x * 2.0f)) - self->ad_part_vol.x));
			QSETF (G->ad_part,
			       fld::origin_y,
			       460608,
			       E (G->ad_part)->origin.y + ((qbi::random () * (self->ad_part_vol.y * 2.0f)) - self->ad_part_vol.y));
			QSETF (G->ad_part,
			       fld::origin_z,
			       460618,
			       E (G->ad_part)->origin.z + ((qbi::random () * (self->ad_part_vol.z * 2.0f)) - self->ad_part_vol.z));
			bi::setorigin (G->ad_part, E (G->ad_part)->origin);
		}
		if (self->ad_pemit_target)
		{
			if (E (self->ad_pemit_target)->ad_bsporigin != 0.0f)
			{
				v0 = E (self->ad_pemit_target)->origin;
				v0 = v0 + qc::ad_bmodel_origin (self->ad_pemit_target);
				G->ad_part.set (&qfields::pos2, v0);
				ad_angle_vec = E (G->ad_part)->pos2 - E (G->ad_part)->origin;
				// Target -> Self
			}
			else
			{
				ad_angle_vec = E (self->ad_pemit_target)->origin - E (G->ad_part)->origin;
				// vector unit scale
			}
			ad_angle_vec = qbi::normalize (ad_angle_vec);
			G->ad_part.set (&qfields::velocity,
			                ad_angle_vec * ((qbi::random () * self->ad_part_vel.x) + self->ad_part_vel.x));
			if ((self->ad_part_velrand.x > 0.0f) || (self->ad_part_velrand.y > 0.0f) || (self->ad_part_velrand.z > 0.0f))
			{
				QSETF (G->ad_part,
				       fld::velocity,
				       460674,
				       (E (G->ad_part)->velocity.x + (qbi::random () * (self->ad_part_velrand.x * 2.0f))) -
				           self->ad_part_velrand.x);
				QSETF (G->ad_part,
				       fld::velocity_y,
				       460684,
				       (E (G->ad_part)->velocity.y + (qbi::random () * (self->ad_part_velrand.y * 2.0f))) -
				           self->ad_part_velrand.y);
				QSETF (G->ad_part,
				       fld::velocity_z,
				       460694,
				       (E (G->ad_part)->velocity.z + (qbi::random () * (self->ad_part_velrand.z * 2.0f))) -
				           self->ad_part_velrand.z);
			}
		}
		else if (self->ad_part_veltype == qk::ad_PARTICLE_ORIGIN_CENTER)
		{
			G->ad_part.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (G->ad_part, fld::velocity, 460708, self->ad_part_vel.x - (qbi::random () * (self->ad_part_vel.x * 2.0f)));
			QSETF (G->ad_part, fld::velocity_y, 460716, self->ad_part_vel.y - (qbi::random () * (self->ad_part_vel.y * 2.0f)));
			QSETF (G->ad_part, fld::velocity_z, 460724, self->ad_part_vel.z - (qbi::random () * (self->ad_part_vel.z * 2.0f)));
			G->ad_part.set (&qfields::velocity, E (G->ad_part)->velocity + self->ad_part_velbase);
		}
		else
		{
			G->ad_part.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (G->ad_part, fld::velocity, 460739, (qbi::random () * self->ad_part_vel.x) + self->ad_part_vel.x);
			QSETF (G->ad_part, fld::velocity_y, 460746, (qbi::random () * self->ad_part_vel.y) + self->ad_part_vel.y);
			QSETF (G->ad_part, fld::velocity_z, 460753, (qbi::random () * self->ad_part_vel.z) + self->ad_part_vel.z);
			G->ad_part.set (&qfields::velocity, E (G->ad_part)->velocity + self->ad_part_velbase);
			if ((self->ad_part_velrand.x > 0.0f) || (self->ad_part_velrand.y > 0.0f) || (self->ad_part_velrand.z > 0.0f))
			{
				QSETF (G->ad_part,
				       fld::velocity,
				       460779,
				       (E (G->ad_part)->velocity.x + (qbi::random () * (self->ad_part_velrand.x * 2.0f))) -
				           self->ad_part_velrand.x);
				QSETF (G->ad_part,
				       fld::velocity_y,
				       460789,
				       (E (G->ad_part)->velocity.y + (qbi::random () * (self->ad_part_velrand.y * 2.0f))) -
				           self->ad_part_velrand.y);
				QSETF (G->ad_part,
				       fld::velocity_z,
				       460799,
				       (E (G->ad_part)->velocity.z + (qbi::random () * (self->ad_part_velrand.z * 2.0f))) -
				           self->ad_part_velrand.z);
			}
		}
		if (self->ad_part_velrot != 0.0f)
		{
			// Rotate the same way first
			G->ad_part.set (&qfields::angles, E (self->enemy)->angles);
			G->ad_part.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (G->ad_part, fld::avelocity_y, 460815, self->ad_part_velrot + (qbi::random () * self->ad_part_velrot));
		}
		G->ad_part.set (&qfields::nextthink, (G->time + qbi::random ()) + self->ad_part_life);
		G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
		return;
	}
	self.set (&qfields::nextthink, (G->time + self->ad_wakeup_timer) + (qbi::random () * self->ad_spawn_rand));
}

// ad/ad_part_generate.qc:481
void ad_particle_style (Ent ad_part_ent, float ad_part_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_style);
	float ad_ring_rand = qbi::random ();
	if (ad_ring_rand < 0.400000006f)
	{
		if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GOLD));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_LGREEN));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GREY));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_BLUE));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_PURP));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_FIRE) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_TORCH1));
		}
		else
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_WHITE));
		}
	}
	else if (ad_ring_rand < 0.800000012f)
	{
		if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_YELLOW));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GREEN));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_RED));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GREY));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GREY));
		}
		else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_FIRE) != 0.0f)
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GOLD));
		}
		else
		{
			bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GREY));
		}
	}
	else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_YELLOW));
	}
	else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_GREEN));
	}
	else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_RED));
	}
	else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_BLUE));
	}
	else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_PURP));
	}
	else if ((float)((int)ad_part_style & (int)qk::ad_PARTICLE_BURST_FIRE) != 0.0f)
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_GREY));
	}
	else
	{
		bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_GREY));
	}
	G->ad_part.set (&qfields::frame, qbi::rint (qbi::random () * 3.0f));
}

// ad/ad_part_generate.qc:529
void ad_particle_ring (Ent self,
                       glm::vec3 ad_ring_org,
                       glm::vec3 ad_ring_dir,
                       glm::vec3 ad_ring_rdir,
                       float ad_ring_rad,
                       float ad_ring_qty,
                       float ad_ring_time,
                       float ad_ring_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_ring);
	float t2 = F (86474); // (read before written on a path: the VM's slot)
	int ad_dpp_string = I (77177); // (read before written on a path: the VM's slot)
	glm::vec3 ad_circle_vec;
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	float t1 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	t1 = G->ad_ext_dppart && t1;
	if (QI (t1))
	{
		t2 = E (G->world)->ad_sprite_particles == 0.0f;
	}
	if (t1 && t2)
	{
		if ((float)((int)ad_ring_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTY;
		}
		else if ((float)((int)ad_ring_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTG;
		}
		else if ((float)((int)ad_ring_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTR;
		}
		else if ((float)((int)ad_ring_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTB;
		}
		else if ((float)((int)ad_ring_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTP;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_RINGPARTW;
		}
	}
	else
	{
		t2 = G->ad_part_max - 1.0f;
		if ((G->ad_part_total + ad_ring_qty) >= t2)
		{
			return;
		}
	}
	float ad_ring_loop = 0.0f;
	float ad_ring_angle = 360.0f / ad_ring_qty;
	while (frame.turn () && (ad_ring_loop < ad_ring_qty))
	{
		t1 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
		t1 = G->ad_ext_dppart && t1;
		if (QI (t1))
		{
			t2 = E (G->world)->ad_sprite_particles == 0.0f;
		}
		if (t1 && t2)
		{
			ad_circle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
			ad_circle_vec.y = ad_circle_vec.y + (ad_ring_angle * ad_ring_loop);
			bi::makevectors (ad_circle_vec);
			glm::vec3 ad_circle_org = ad_ring_org + (G->v_forward * ad_ring_rad);
			bi::pointparticles (bi::particleeffectnum (Str (ad_dpp_string)), ad_circle_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			G->ad_part = qc::ad_fetch_particle ();
			if (E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE)
			{
				G->ad_part.set (&qfields::owner, self);
				G->ad_part.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
				qc::ad_particle_style (G->ad_part, ad_ring_style);
				ad_circle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
				ad_circle_vec.y = ad_circle_vec.y + (ad_ring_angle * ad_ring_loop);
				bi::makevectors (ad_circle_vec);
				G->ad_part.set (&qfields::origin, ad_ring_org + (G->v_forward * ad_ring_rad));
				bi::setorigin (G->ad_part, E (G->ad_part)->origin);
				bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
				QSETF (G->ad_part,
				       fld::velocity,
				       461095,
				       ad_ring_dir.x + ((qbi::random () * (ad_ring_rdir.x * 2.0f)) - ad_ring_rdir.x));
				QSETF (G->ad_part,
				       fld::velocity_y,
				       461102,
				       ad_ring_dir.y + ((qbi::random () * (ad_ring_rdir.y * 2.0f)) - ad_ring_rdir.y));
				QSETF (G->ad_part, fld::velocity_z, 461107, ad_ring_dir.z + (qbi::random () * ad_ring_rdir.z));
				t1 = qbi::random () * ad_ring_time;
				t2 = QF (QCPP_ADDRESS (G->ad_part, fld::nextthink, 461113));
				QCPP_STOREP (QI (t2), QI ((G->time + t1) + ad_ring_time));
				G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
			}
		}
		ad_ring_loop = ad_ring_loop + 1.0f;
	}
}

// ad/ad_part_generate.qc:604
void ad_explosion_style (Ent self, Ent ad_part_ent, glm::vec3 ad_part_org, float ad_expl_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_explosion_style);
	glm::vec3 ad_expl_vel;
	if ((float)((int)ad_expl_style & (int)qk::ad_PARTICLE_BURST_SHOCKWAVE) != 0.0f)
	{
		glm::vec3 ad_org_volume = glm::vec3 (0.0f, 0.0f, 0.0f);
		ad_org_volume.x = qc::ad_crandom () * 16.0f;
		ad_org_volume.y = qc::ad_crandom () * 16.0f;
		ad_part_ent.set (&qfields::origin, ad_part_org + ad_org_volume);
		bi::setorigin (ad_part_ent, E (ad_part_ent)->origin);
		if (qbi::random () < 0.300000012f)
		{
			ad_part_ent.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			if (qbi::random () < 0.5f)
			{
				bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTSML_GREY));
			}
			else
			{
				bi::setmodel (ad_part_ent, Str (G->ad_PART_DOTMED_GREY));
			}
			ad_part_ent.set (&qfields::frame, qbi::rint (qbi::random () * 3.0f));
			return;
		}
		ad_expl_vel.x = qc::ad_crandom () * 75.0f;
		ad_expl_vel.y = qc::ad_crandom () * 75.0f;
		ad_expl_vel.z = 150.0f + (qbi::random () * 150.0f);
		ad_part_ent.set (&qfields::velocity, ad_expl_vel);
		ad_part_ent.set (&qfields::avelocity, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		ad_part_ent.set (&qfields::movetype, qk::MOVETYPE_TOSS);
		ad_part_ent.set (&qfields::gravity, 0.75f);
		ad_part_ent.set (&qfields::flags, 0.0f);
		return;
	}
	if ((float)((int)ad_expl_style & (int)qk::ad_PARTICLE_BURST_SKULLUP) != 0.0f)
	{
		QSETF (ad_part_ent, fld::origin, 461183, ad_part_org.x + (qc::ad_crandom () * 8.0f));
		QSETF (ad_part_ent, fld::origin_y, 461188, ad_part_org.y + (qc::ad_crandom () * 8.0f));
		if (self->health < 0.0f)
		{
			QSETF (ad_part_ent, fld::origin_z, 461194, ad_part_org.z - qk::ad_MON_VIEWOFS);
		}
		else
		{
			QSETF (ad_part_ent, fld::origin_z, 461200, ad_part_org.z - (qc::ad_crandom () * qk::ad_MON_VIEWOFS));
		}
		bi::setorigin (ad_part_ent, E (ad_part_ent)->origin);
		QSETF (ad_part_ent, fld::velocity, 461207, qc::ad_crandom () * 8.0f);
		QSETF (ad_part_ent, fld::velocity_y, 461211, qc::ad_crandom () * 8.0f);
		QSETF (ad_part_ent, fld::velocity_z, 461215, qbi::random () * 25.0f);
		ad_part_ent.set (&qfields::avelocity, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		ad_part_ent.set (&qfields::movetype, qk::MOVETYPE_FLY);
		ad_part_ent.set (&qfields::flags, 0.0f);
		return;
	}
	if ((float)((int)ad_expl_style & (int)qk::ad_PARTICLE_BURST_LOSTUP) != 0.0f)
	{
		QSETF (ad_part_ent, fld::origin, 461234, ad_part_org.x + (qc::ad_crandom () * 4.0f));
		QSETF (ad_part_ent, fld::origin_y, 461239, ad_part_org.y + (qc::ad_crandom () * 4.0f));
		QSETF (ad_part_ent, fld::origin_z, 461241, ad_part_org.z);
		bi::setorigin (ad_part_ent, E (ad_part_ent)->origin);
		QSETF (ad_part_ent, fld::velocity, 461248, qc::ad_crandom () * 4.0f);
		QSETF (ad_part_ent, fld::velocity_y, 461252, qc::ad_crandom () * 4.0f);
		QSETF (ad_part_ent, fld::velocity_z, 461256, qbi::random () * 10.0f);
		ad_part_ent.set (&qfields::avelocity, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		ad_part_ent.set (&qfields::movetype, qk::MOVETYPE_FLY);
		ad_part_ent.set (&qfields::flags, 0.0f);
		return;
	}
	if ((float)((int)ad_expl_style & (int)qk::ad_PARTICLE_BURST_MINOTAUR) != 0.0f)
	{
		QSETF (ad_part_ent, fld::origin, 461275, ad_part_org.x + (qc::ad_crandom () * 8.0f));
		QSETF (ad_part_ent, fld::origin_y, 461280, ad_part_org.y + (qc::ad_crandom () * 8.0f));
		QSETF (ad_part_ent, fld::origin_z, 461285, ad_part_org.z - (qc::ad_crandom () * qk::ad_MON_VIEWOFS));
		bi::setorigin (ad_part_ent, E (ad_part_ent)->origin);
		QSETF (ad_part_ent, fld::velocity, 461292, qc::ad_crandom () * 8.0f);
		QSETF (ad_part_ent, fld::velocity_y, 461296, qc::ad_crandom () * 8.0f);
		QSETF (ad_part_ent, fld::velocity_z, 461300, qbi::random () * 35.0f);
		ad_part_ent.set (&qfields::avelocity, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		ad_part_ent.set (&qfields::movetype, qk::MOVETYPE_FLY);
		ad_part_ent.set (&qfields::flags, 0.0f);
		return;
	}
	if ((float)((int)ad_expl_style & (int)qk::ad_PARTICLE_BURST_UPWARD) != 0.0f)
	{
		QSETF (ad_part_ent, fld::origin, 461319, ad_part_org.x + (qc::ad_crandom () * 24.0f));
		QSETF (ad_part_ent, fld::origin_y, 461324, ad_part_org.y + (qc::ad_crandom () * 24.0f));
		QSETF (ad_part_ent, fld::origin_z, 461329, ad_part_org.z + (qbi::random () * 64.0f));
		bi::setorigin (ad_part_ent, E (ad_part_ent)->origin);
		QSETF (ad_part_ent, fld::velocity, 461336, qc::ad_crandom () * 16.0f);
		QSETF (ad_part_ent, fld::velocity_y, 461340, qc::ad_crandom () * 16.0f);
		QSETF (ad_part_ent, fld::velocity_z, 461345, 8.0f + (qbi::random () * 16.0f));
		ad_part_ent.set (&qfields::movetype, qk::MOVETYPE_FLY);
		ad_part_ent.set (&qfields::flags, 0.0f);
		return;
	}
	ad_part_ent.set (&qfields::origin, ad_part_org);
	bi::setorigin (ad_part_ent, E (ad_part_ent)->origin);
	ad_part_ent.set (&qfields::velocity, qc::ad_vecrand (0.0f, 16.0f, 1.0f));
	ad_part_ent.set (&qfields::avelocity, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
	ad_part_ent.set (&qfields::movetype, qk::MOVETYPE_FLY);
	ad_part_ent.set (&qfields::flags, 0.0f);
}

// ad/ad_part_generate.qc:710
void ad_particle_implode (Ent self, glm::vec3 ad_e_org, float ad_e_qty, float ad_e_speed, float ad_e_dist, float ad_p_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_implode);
	[[maybe_unused]] int ad_dpp_string;
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	if ((G->ad_part_total + ad_e_qty) >= (G->ad_part_max - 1.0f))
	{
		return;
	}
	float t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	if (G->ad_ext_dppart && t0 && (E (G->world)->ad_sprite_particles == 0.0f))
	{
		if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTY;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTG;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTR;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTB;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTP;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTW;
		}
	}
	float ad_e_loop = 0.0f;
	while (frame.turn () && (ad_e_loop < ad_e_qty))
	{
		// Keep on loopin!
		ad_e_loop = ad_e_loop + 1.0f;
		G->ad_part = qc::ad_fetch_particle ();
		if (!(E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE))
			continue;
		G->ad_part.set (&qfields::owner, self);
		qc::ad_particle_style (G->ad_part, ad_p_style);
		glm::vec3 ad_e_dir = qbi::normalize (qc::ad_vecrand (0.0f, 50.0f, 1.0f));
		glm::vec3 ad_e_finaldest = ad_e_org + (ad_e_dir * (ad_e_dist + (qbi::random () * 50.0f)));
		glm::vec3 ad_e_vdestdelta = ad_e_org - ad_e_finaldest;
		float ad_e_len = qbi::vlen (ad_e_vdestdelta);
		float ad_e_traveltime = ad_e_len / (ad_e_speed + (qbi::random () * 50.0f));
		bi::setorigin (G->ad_part, ad_e_finaldest);
		bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_part.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		G->ad_part.set (&qfields::velocity, ad_e_vdestdelta * (1.0f / ad_e_traveltime));
		G->ad_part.set (&qfields::nextthink, G->time + ad_e_traveltime);
		G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
	}
}

// ad/ad_part_generate.qc:774
void ad_particle_explode (Ent self, glm::vec3 ad_e_org, float ad_e_qty, float ad_e_time, float ad_p_style, float ad_e_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_explode);
	int ad_dpp_string;
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	ad_e_qty = qbi::rint (ad_e_qty);
	float t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	if (G->ad_ext_dppart && t0 && (E (G->world)->ad_sprite_particles == 0.0f))
	{
		if ((float)((int)ad_e_style & (int)qk::ad_PARTICLE_BURST_SHOCKWAVE) != 0.0f)
		{
			if ((float)((int)ad_e_style & (int)1.0f) != 0.0f)
			{
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_BURSTSHOCKWAVE1)),
				                    ad_e_org,
				                    glm::vec3 (0.0f, 0.0f, 0.0f),
				                    1.0f);
				return;
			}
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_BURSTSHOCKWAVE1)),
			                    ad_e_org,
			                    glm::vec3 (0.0f, 0.0f, 0.0f),
			                    1.0f);
			return;
		}
		if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTY;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTG;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTR;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTB;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTP;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTW;
		}
		bi::pointparticles (bi::particleeffectnum (Str (ad_dpp_string)), ad_e_org, glm::vec3 (0.0f, 0.0f, 0.0f), ad_e_qty);
		return;
	}
	if ((G->ad_part_total + ad_e_qty) >= (G->ad_part_max - 1.0f))
	{
		return;
	}
	float ad_e_loop = 0.0f;
	while (frame.turn () && (ad_e_loop < ad_e_qty))
	{
		// Keep on loopin!
		ad_e_loop = ad_e_loop + 1.0f;
		G->ad_part = qc::ad_fetch_particle ();
		if (!(E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE))
			continue;
		G->ad_part.set (&qfields::owner, self);
		qc::ad_particle_style (G->ad_part, ad_p_style);
		qc::ad_explosion_style (self, G->ad_part, ad_e_org, ad_e_style);
		bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_part.set (&qfields::nextthink, (G->time + (qbi::random () * ad_e_time)) + ad_e_time);
		G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
	}
}

// ad/ad_part_generate.qc:834
void ad_particle_DPsmoke (glm::vec3 ad_e_org, glm::vec3 ad_e_dest, float ad_e_qty, float ad_e_volume, float ad_e_speedqty, float ad_e_colour)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_DPsmoke);
	int ad_dpp_string;
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	ad_e_qty = qbi::rint (ad_e_qty);
	bool t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	if ((G->ad_ext_dppart && t0) && E (G->world)->ad_sprite_particles == 0.0f)
	{
		switch (qcpp_case (ad_e_colour))
		{
			case 1:
				ad_dpp_string = G->ad_DPP_VELSMOKEGREY2;
				break;
			case 2:
				ad_dpp_string = G->ad_DPP_VELSMOKEWHITE;
				break;
			case 3:
				ad_dpp_string = G->ad_DPP_VELSMOKETOXIC;
				break;
			case 4:
				ad_dpp_string = G->ad_DPP_VELSMOKEGREEN;
				break;
			case 5:
				ad_dpp_string = G->ad_DPP_VELSMOKEPURPLE;
				break;
			case 6:
				ad_dpp_string = G->ad_DPP_VELSMOKERED;
				break;
			case 7:
				ad_dpp_string = G->ad_DPP_VELSMOKEFIRE;
				break;
			default:
				ad_dpp_string = G->ad_DPP_VELSMOKEGREY1;
				break;
		}
		glm::vec3 ad_rnd_vec = qc::ad_vecrand (0.0f, ad_e_volume, 1.0f);
		ad_e_org = ad_e_org + ad_rnd_vec;
		ad_e_dest = ad_e_dest + ad_rnd_vec;
		float ad_e_speed = qbi::random () * ad_e_speedqty;
		glm::vec3 ad_e_vel = ((ad_e_dest - ad_e_org) * 0.015625f) * ad_e_speed;
		bi::pointparticles (bi::particleeffectnum (Str (ad_dpp_string)), ad_e_org, ad_e_vel, ad_e_qty);
	}
}

// ad/ad_part_generate.qc:879
void ad_particle_stream (Ent self,
                         glm::vec3 ad_e_org,
                         glm::vec3 ad_e_dest,
                         float ad_e_qty,
                         float ad_e_time,
                         float ad_e_volume,
                         float ad_e_speedqty,
                         float ad_p_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_stream);
	float ad_e_speed;
	int ad_dpp_string;
	glm::vec3 ad_rnd_vec;
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	ad_e_qty = qbi::rint (ad_e_qty);
	float t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	if (G->ad_ext_dppart && t0 && (E (G->world)->ad_sprite_particles == 0.0f))
	{
		if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTY;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTG;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTR;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTB;
		}
		else if ((float)((int)ad_p_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTP;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_BURSTPARTW;
		}
		ad_rnd_vec = qc::ad_vecrand (0.0f, ad_e_volume, 1.0f);
		ad_e_org = ad_e_org + ad_rnd_vec;
		ad_e_dest = ad_e_dest + ad_rnd_vec;
		ad_e_speed = qbi::random () * ad_e_speedqty;
		glm::vec3 ad_e_vel = qbi::normalize (ad_e_dest - ad_e_org) * ad_e_speed;
		bi::pointparticles (bi::particleeffectnum (Str (ad_dpp_string)), ad_e_org, ad_e_vel * 64.0f, ad_e_qty);
		return;
	}
	if ((G->ad_part_total + ad_e_qty) >= (G->ad_part_max - 1.0f))
	{
		return;
	}
	float ad_e_loop = 0.0f;
	while (frame.turn () && (ad_e_loop < ad_e_qty))
	{
		// Keep on loopin!
		ad_e_loop = ad_e_loop + 1.0f;
		ad_rnd_vec = qc::ad_vecrand (0.0f, ad_e_volume, 1.0f);
		ad_e_speed = qbi::random () * ad_e_speedqty;
		G->ad_part = qc::ad_fetch_particle ();
		if (!(E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE))
			continue;
		G->ad_part.set (&qfields::owner, self);
		qc::ad_particle_style (G->ad_part, ad_p_style);
		G->ad_part.set (&qfields::origin, ad_e_org + ad_rnd_vec);
		bi::setorigin (G->ad_part, E (G->ad_part)->origin);
		G->ad_part.set (&qfields::velocity, ((ad_e_dest + ad_rnd_vec) - ad_e_org) * ad_e_speed);
		QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		QSETV3 (G->ad_part, fld::avelocity, 461762, QV (OFS_RETURN));
		G->ad_part.set (&qfields::movetype, qk::MOVETYPE_FLY);
		G->ad_part.set (&qfields::flags, 0.0f);
		bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_part.set (&qfields::nextthink, (G->time + (qbi::random () * ad_e_time)) + ad_e_time);
		G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
	}
}

// ad/ad_part_generate.qc:943
void ad_particle_debuff (Ent self, glm::vec3 ad_debuff_center, float ad_debuff_volsize, float ad_debuff_qty, float ad_debuff_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_debuff);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int ad_dpp_string = I (77192); // (read before written on a path: the VM's slot)
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	float t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	t0 = G->ad_ext_dppart && t0;
	if (QI (t0))
	{
		t1 = E (G->world)->ad_sprite_particles == 0.0f;
	}
	if (t0 && t1)
	{
		if ((float)((int)ad_debuff_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTY;
		}
		else if ((float)((int)ad_debuff_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTG;
		}
		else if ((float)((int)ad_debuff_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTR;
		}
		else if ((float)((int)ad_debuff_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTB;
		}
		else if ((float)((int)ad_debuff_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTP;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_RINGPARTW;
		}
	}
	else
	{
		t1 = G->ad_part_max - 1.0f;
		if ((G->ad_part_total + ad_debuff_qty) >= t1)
		{
			return;
		}
	}
	float ad_debuff_loop = 0.0f;
	float ad_debuff_time = 2.0f;
	while (frame.turn () && (ad_debuff_loop < ad_debuff_qty))
	{
		glm::vec3 ad_debuff_vol = qc::ad_vecrand (0.0f, ad_debuff_volsize, 1.0f);
		glm::vec3 ad_debuff_org = ad_debuff_center + ad_debuff_vol;
		t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
		t0 = G->ad_ext_dppart && t0;
		if (QI (t0))
		{
			t1 = E (G->world)->ad_sprite_particles == 0.0f;
		}
		if (t0 && t1)
		{
			bi::pointparticles (bi::particleeffectnum (Str (ad_dpp_string)), ad_debuff_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			G->ad_part = qc::ad_fetch_particle ();
			if (E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE)
			{
				G->ad_part.set (&qfields::owner, self);
				G->ad_part.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
				qc::ad_particle_style (G->ad_part, ad_debuff_style);
				bi::setorigin (G->ad_part, ad_debuff_org);
				bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
				QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 2.0f, 1.0f));
				QSETV3 (G->ad_part, fld::velocity, 461882, QV (OFS_RETURN));
				QSETF (G->ad_part, fld::velocity_z, 461887, 8.0f + (qbi::random () * 24.0f));
				t0 = qbi::random () * ad_debuff_time;
				t1 = QF (QCPP_ADDRESS (G->ad_part, fld::nextthink, 461893));
				QCPP_STOREP (QI (t1), QI ((G->time + t0) + ad_debuff_time));
				G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
			}
		}
		ad_debuff_loop = ad_debuff_loop + 1.0f;
	}
}

// ad/ad_part_generate.qc:1007
void ad_particle_dust (Ent self, glm::vec3 ad_dust_center, float ad_dust_qty, float ad_dust_volsize, float ad_dust_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_particle_dust);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int ad_dpp_string = I (77207); // (read before written on a path: the VM's slot)
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != qk::ad_SVR_PARTICLES)
	{
		return;
	}
	float t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
	t0 = G->ad_ext_dppart && t0;
	if (QI (t0))
	{
		t1 = E (G->world)->ad_sprite_particles == 0.0f;
	}
	if (t0 && t1)
	{
		if ((float)((int)ad_dust_style & (int)qk::ad_PARTICLE_BURST_YELLOW) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTY;
		}
		else if ((float)((int)ad_dust_style & (int)qk::ad_PARTICLE_BURST_GREEN) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTG;
		}
		else if ((float)((int)ad_dust_style & (int)qk::ad_PARTICLE_BURST_RED) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTR;
		}
		else if ((float)((int)ad_dust_style & (int)qk::ad_PARTICLE_BURST_BLUE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTB;
		}
		else if ((float)((int)ad_dust_style & (int)qk::ad_PARTICLE_BURST_PURPLE) != 0.0f)
		{
			ad_dpp_string = G->ad_DPP_RINGPARTP;
		}
		else
		{
			ad_dpp_string = G->ad_DPP_RINGPARTW;
		}
	}
	else
	{
		t1 = G->ad_part_max - 1.0f;
		if ((G->ad_part_total + ad_dust_qty) >= t1)
		{
			return;
		}
	}
	float ad_dust_loop = 0.0f;
	float ad_dust_time = 1.0f;
	while (frame.turn () && (ad_dust_loop < ad_dust_qty))
	{
		glm::vec3 ad_dust_vol = qc::ad_vecrand (0.0f, ad_dust_volsize, 1.0f);
		glm::vec3 ad_dust_org = ad_dust_center + ad_dust_vol;
		t0 = (G->ad_ext_dppart != 0.0f) && (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) == 0.0f);
		t0 = G->ad_ext_dppart && t0;
		if (QI (t0))
		{
			t1 = E (G->world)->ad_sprite_particles == 0.0f;
		}
		if (t0 && t1)
		{
			bi::pointparticles (bi::particleeffectnum (Str (ad_dpp_string)), ad_dust_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			G->ad_part = qc::ad_fetch_particle ();
			if (E (G->ad_part)->ad_classtype == qk::ad_CT_PARTICLE)
			{
				G->ad_part.set (&qfields::owner, self);
				G->ad_part.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
				G->ad_part.set (&qfields::solid, qk::SOLID_NOT);
				qc::ad_particle_style (G->ad_part, ad_dust_style);
				bi::setorigin (G->ad_part, ad_dust_org);
				bi::setsize (G->ad_part, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
				QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, 35.0f, 1.0f));
				QSETV3 (G->ad_part, fld::velocity, 462002, QV (OFS_RETURN));
				QSETF (G->ad_part, fld::velocity_z, 462007, -100.0f - (qbi::random () * 100.0f));
				G->ad_part.set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
				t0 = qbi::random () * ad_dust_time;
				t1 = QF (QCPP_ADDRESS (G->ad_part, fld::nextthink, 462015));
				QCPP_STOREP (QI (t1), QI ((G->time + t0) + ad_dust_time));
				G->ad_part.set (&qfields::think, game::Fn (fnum::ad_finish_particle));
			}
		}
		ad_dust_loop = ad_dust_loop + 1.0f;
	}
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_part_generate[] = {
	// ad/ad_part_generate.qc:140
	{fnum::ad_pe_splash1, 0, fnum::ad_pe_splash2, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_pe_splash2, 1, fnum::ad_pe_splash3, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_pe_splash3, 2, fnum::ad_pe_splash4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_pe_splash4, 3, fnum::ad_pe_splash5, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_pe_splash5, 4, fnum::ad_pe_splash6, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
	{fnum::ad_pe_splash6, 5, fnum::ad_finish_particle, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.0500000007f); }},
};
// clang-format on
extern const game::FrameTable ad_part_generate_frames {frames_ad_part_generate, (int)Q_COUNTOF (frames_ad_part_generate)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
