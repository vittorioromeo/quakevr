// ad_traps.cpp -- the game code of QuakeC's ad/ad_traps.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_traps.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int t_width = 501;
constexpr int ad_finaldest_z = 3070;
constexpr int finalangle = 524;
constexpr int ad_pos3 = 3075;
constexpr int nextthink = 46;
constexpr int angles_z = 21;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_trap_shooter_fire = 11366;
constexpr int ad_trap_shooter_use = 11367;
constexpr int ad_spikeshooter_use = 11368;
constexpr int ad_trap_shooter_reset = 11369;
constexpr int ad_trap_spikeshooter = 11370;
constexpr int ad_trap_grenadeshooter = 11371;
constexpr int ad_trap_rocketshooter = 11372;
constexpr int ad_trap_lightningshooter = 11373;
constexpr int ad_trap_gasshooter_touch = 11374;
constexpr int ad_trap_gasshooter_think = 11375;
constexpr int ad_trap_gasshooter_spawn = 11376;
constexpr int ad_trap_gasshooter_off = 11377;
constexpr int ad_trap_gasshooter_reset = 11378;
constexpr int ad_trap_gasshooter_on = 11379;
constexpr int ad_trap_gasshooter_use = 11380;
constexpr int ad_trap_gasshooter = 11381;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_TargetMovedirReturn = 9734;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss1_throw_wav {61934}; // "boss1/throw.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gargoyle_attack1_wav {68597}; // "gargoyle/attack1.wav"
constexpr game::StrImm jim_rocket_hit_wav {67650}; // "jim/rocket_hit.wav"
constexpr game::StrImm lightning_trap_missing_target_nl {68598}; // "...... Lightning trap missing target!\n"
constexpr game::StrImm traps_flame_loop_wav {68599}; // "traps/flame_loop.wav"
constexpr game::StrImm traps_flame_off_wav {68600}; // "traps/flame_off.wav"
constexpr game::StrImm traps_steam_loop_wav {68601}; // "traps/steam_loop.wav"
constexpr game::StrImm traps_steam_off_wav {68602}; // "traps/steam_off.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_traps.qc:52
void ad_trap_shooter_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_shooter_fire);
	float t0;
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_TRACKING) != 0.0f)
	{
		qc::ad_TargetMovedir (game::self (), G->self, 1.0f);
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
	{
		if (E (G->self)->t_width < G->time)
		{
			qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
			QSETF (G->self, fld::t_width, 534404, G->time + 0.600000024f);
		}
	}
	else if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_SPIKESHOOTER)
	{
		qc::ad_launch_projectile (game::self (),
		                          E (G->self)->origin,
		                          E (G->self)->movedir,
		                          E (G->self)->ad_classproj,
		                          E (G->self)->speed);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_GRENADESHOOTER)
	{
		game::self ().set (&qfields::ad_finaldest, E (G->self)->movedir * E (G->self)->speed);
		QSETF (G->self, fld::ad_finaldest_z, 534433, qk::ad_ELEV_ZAXIS);
		QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		QSETV3 (G->self, fld::finalangle, 534439, QV (OFS_RETURN));
		qc::ad_Launch_Grenade (game::self (),
		                       E (G->self)->origin,
		                       E (G->self)->ad_finaldest,
		                       E (G->self)->finalangle,
		                       E (G->self)->ad_classproj);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ROCKETSHOOTER)
	{
		if (E (G->self)->spawnflags == qk::ad_TRAP_LAVAROCKET)
		{
			QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
			QSETV3 (G->self, fld::finalangle, 534457, QV (OFS_RETURN));
		}
		else
		{
			game::self ().set (&qfields::finalangle, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		qc::ad_Launch_Missile (game::self (),
		                       E (G->self)->origin,
		                       E (G->self)->movedir,
		                       E (G->self)->finalangle,
		                       E (G->self)->ad_classproj,
		                       E (G->self)->speed);
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
	{
		if (qc::ad_CheckZeroVector (E (G->self)->dest1) != 0.0f)
		{
			return;
		}
		game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
		glm::vec3 ad_lightn_finish = glm::vec3 (0.0f, 0.0f, 0.0f);
		glm::vec3 ad_lightn_start = glm::vec3 (0.0f, 0.0f, 0.0f);
		if (qc::ad_CheckZeroVector (E (G->self)->pos1) == 0.0f)
		{
			t0 = E (G->self)->pos1.x;
			ad_lightn_start.x = t0 * qc::ad_crandom ();
			t0 = E (G->self)->pos1.y;
			ad_lightn_start.y = t0 * qc::ad_crandom ();
			t0 = E (G->self)->pos1.z;
			ad_lightn_start.z = t0 * qc::ad_crandom ();
		}
		ad_lightn_start = ad_lightn_start + E (G->self)->origin;
		if (qc::ad_CheckZeroVector (E (G->self)->pos2) == 0.0f)
		{
			t0 = E (G->self)->pos2.x;
			ad_lightn_finish.x = t0 * qc::ad_crandom ();
			t0 = E (G->self)->pos2.y;
			ad_lightn_finish.y = t0 * qc::ad_crandom ();
			t0 = E (G->self)->pos2.z;
			ad_lightn_finish.z = t0 * qc::ad_crandom ();
		}
		ad_lightn_finish = ad_lightn_finish + E (G->self)->dest1;
		bi::traceline (ad_lightn_start, ad_lightn_finish, 1.0f, G->self);
		t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_LIGHTDUST);
		int t7 = QI ((t0 != 0.0f) && (qbi::random () < 0.699999988f));
		if (t0 && QF (t7))
		{
			G->ad_newmis = Ent (bi::spawn ().ofs ());
			G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_TOSS);
			G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SMOKE));
			bi::setorigin (G->ad_newmis, G->trace_endpos);
			bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			QSETV (OFS_RETURN, qbi::normalize (ad_lightn_finish - ad_lightn_start));
			QSETV3 (G->self, fld::ad_pos3, 534546, QV (OFS_RETURN));
			bi::vectoangles (E (G->self)->ad_pos3);
			QSETV3 (G->self, fld::ad_pos3, 534550, QV (OFS_RETURN));
			bi::makevectors (E (G->self)->ad_pos3);
			float t92 = qc::ad_crandom ();
			G->ad_newmis.set (&qfields::velocity,
			                  ((t92 * G->v_right) * 150.0f) + (G->v_forward * (150.0f + (qbi::random () * 300.0f))));
			QSETF (G->ad_newmis, fld::nextthink, 534568, (G->time + 1.0f) + (qbi::random () * 3.0f));
			G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_LIGHTPART) != 0.0f)
		{
			qc::ad_particle_explode (game::self (),
			                         G->trace_endpos,
			                         5.0f + (qbi::random () * 5.0f),
			                         1.0f,
			                         qk::ad_PARTICLE_BURST_BLUE,
			                         qk::ad_PARTICLE_BURST_LOSTUP);
		}
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), E (G->self)->lip);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteCoord (to::everyoneLossy (), ad_lightn_start.x);
		qc::WriteCoord (to::everyoneLossy (), ad_lightn_start.y);
		qc::WriteCoord (to::everyoneLossy (), ad_lightn_start.z);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
		qc::ad_LightningDamage (ad_lightn_start, G->trace_endpos, G->self, E (G->self)->dmg);
	}
	if ((E (G->self)->waitmin > 0.0f) && (G->time < E (G->self)->ad_pausetime))
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_trap_shooter_fire));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_waitmin2);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_TOGGLE) != 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_trap_shooter_fire));
		game::self ().set (&qfields::nextthink, (G->time + E (G->self)->wait) + (qbi::random () * E (G->self)->delay));
		return;
	}
	game::self ().set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_traps.qc:173
void ad_trap_shooter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_shooter_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		game::self ().set (&qfields::state, qk::ad_STATE_ON);
		if (E (G->self)->waitmin > 0.0f)
		{
			game::self ().set (&qfields::ad_pausetime, G->time + E (G->self)->waitmin);
		}
		if (!QI (E (G->self)->ad_waitmin2))
		{
			game::self ().set (&qfields::ad_waitmin2, 0.100000001f);
		}
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	}
	qc::ad_trap_shooter_fire ();
}

// ad/ad_traps.qc:194
void ad_spikeshooter_use ()
{
	const FnFrame frame (fnum::ad_spikeshooter_use);
}

// ad/ad_traps.qc:198
void ad_trap_shooter_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_shooter_reset);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_traps.qc:205
void ad_trap_spikeshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_spikeshooter);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_SNGSPIKE) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_SNG));
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_SNG);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_TRAPSPIKE);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LASER) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_LASER));
		self.set (&qfields::noise, game::Str (G->ad_SOUND_LASER_FIRE));
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_LASER);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_LASER);
		}
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_WIZSPIKE) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WIZ));
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		self.set (&qfields::volume, 0.5f);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_WIZ);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_WIZSPIKE);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_HELLSPIKE) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_HKN));
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		self.set (&qfields::volume, 0.5f);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_HKN);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_HKSPIKE);
		}
	}
	else
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_NG));
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_NG);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_TRAPSPIKE);
		}
	}
	bi::precache_model (self->mdl);
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_classtype, qk::ad_CT_SPIKESHOOTER);
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	self.set (&qfields::mangle, self->angles);
	qc::ad_SetMovedir (self);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trap_shooter_use));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trap_shooter_reset));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_angletarget, self->target);
		self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_TargetMovedirReturn));
	}
}

// ad/ad_traps.qc:285
void ad_trap_grenadeshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_grenadeshooter);
	self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GRENADE));
	bi::precache_model (self->mdl);
	self.set (&qfields::noise, qstr::weapons_grenade_wav);
	bi::precache_sound (self->noise);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LARGEGRENADE) != 0.0f)
	{
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_GL);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_PLAYGRENADE);
		}
	}
	else
	{
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_GLMON);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_PLAYGRENADE);
		}
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_GRENADESHOOTER);
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	self.set (&qfields::mangle, self->angles);
	qc::ad_SetMovedir (self);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trap_shooter_use));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trap_shooter_reset));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_angletarget, self->target);
		self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_TargetMovedirReturn));
	}
}

// ad/ad_traps.qc:344
void ad_trap_rocketshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_rocketshooter);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LAVAROCKET) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_LAVA));
		bi::precache_model (self->mdl);
		self.set (&qfields::noise, qstr::boss1_throw_wav);
		bi::precache_sound (self->noise);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_LAVA);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_LAVABALL);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_FIREROCKET) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GARGOYLE));
		bi::precache_model (self->mdl);
		self.set (&qfields::noise, qstr::gargoyle_attack1_wav);
		bi::precache_sound (self->noise);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_GARG);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_GARGMISSILE);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_JIMROCKET) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_ROCKET));
		bi::precache_model (self->mdl);
		self.set (&qfields::noise, qstr::weapons_sgun1_wav);
		bi::precache_sound (self->noise);
		bi::precache_sound (qstr::jim_rocket_hit_wav);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_JIM2);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_RLPLAYER);
		}
	}
	else
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_ROCKET));
		bi::precache_model (self->mdl);
		self.set (&qfields::noise, qstr::weapons_sgun1_wav);
		bi::precache_sound (self->noise);
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_ROCKET);
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_RLPLAYER);
		}
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_ROCKETSHOOTER);
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	self.set (&qfields::mangle, self->angles);
	qc::ad_SetMovedir (self);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trap_shooter_use));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trap_shooter_reset));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_angletarget, self->target);
		self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_TargetMovedirReturn));
	}
}

// ad/ad_traps.qc:429
void ad_trap_lightningshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_lightningshooter);
	self.set (&qfields::noise, qstr::weapons_lhit_wav);
	bi::precache_sound (self->noise);
	self.set (&qfields::ad_classtype, qk::ad_CT_LIGHTSHOOTER);
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.75f);
	}
	// Light sound timer
	self.set (&qfields::t_width, 0.0f);
	if (self->dmg < 1.0f)
	{
		self.set (&qfields::dmg, 15.0f);
		if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LIGHTLARGE) != 0.0f)
		{
			self.set (&qfields::dmg, 30.0f);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LIGHTLARGE) != 0.0f)
	{
		self.set (&qfields::lip, TE_LIGHTNING3);
	}
	else
	{
		self.set (&qfields::lip, TE_LIGHTNING2);
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::lightning_trap_missing_target_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trap_shooter_use));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trap_shooter_reset));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	self.set (&qfields::ad_angletarget, self->target);
	self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::ad_TargetMovedirReturn));
}

// ad/ad_traps.qc:495
void ad_trap_gasshooter_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_touch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->other)->ad_classtype == E (E (G->self)->owner)->ad_classtype)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)qk::ad_TRAP_GASFIRE) != 0.0f)
		{
			qc::ad_ApplyFireDmg (G->other, E (E (G->self)->owner)->dmg, E (E (G->self)->owner)->dmg);
		}
		else if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)qk::ad_TRAP_GASPOISON) != 0.0f)
		{
			qc::ad_PoisonDeBuff (G->other);
		}
		else
		{
			qc::ad_T_Damage (G->other, G->self, G->self, E (E (G->self)->owner)->dmg, qk::ad_NOARMOR);
		}
	}
	else if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_DAMAGE_MONFLAME, qk::ad_NOARMOR);
	}
	else
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (E (G->self)->owner)->dmg, qk::ad_NOARMOR);
	}
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_traps.qc:522
void ad_trap_gasshooter_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_think);
	self.set (&qfields::cnt, self->cnt + 1.0f);
	if (self->cnt > 6.0f)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::frame, self->cnt);
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.0500000007f));
}

// ad/ad_traps.qc:533
void ad_trap_gasshooter_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_spawn);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_TRACKING) != 0.0f)
	{
		qc::ad_TargetMovedir (self, self, 0.0f);
	}
	int ad_partemit = bi::spawn ().ofs ();
	Ent (ad_partemit).set (&qfields::ad_classtype, qk::ad_CT_TEMPSTREAM);
	Ent (ad_partemit).set (&qfields::owner, self);
	Ent (ad_partemit).set (&qfields::cnt, 0.0f);
	Ent (ad_partemit).set (&qfields::frame, 0.0f);
	// Fly, no gravity, but contact
	Ent (ad_partemit).set (&qfields::movetype, qk::MOVETYPE_FLY);
	// collision, touch required
	Ent (ad_partemit).set (&qfields::solid, qk::SOLID_TRIGGER);
	bi::setmodel (Ent (ad_partemit), self->mdl);
	bi::setorigin (Ent (ad_partemit), self->origin);
	bi::setsize (Ent (ad_partemit), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	Ent (ad_partemit).set (&qfields::oldorigin, qc::ad_vecrand (0.0f, 20.0f, 1.0f));
	Ent (ad_partemit).set (&qfields::velocity, (self->movedir * self->speed) + E (ad_partemit)->oldorigin);
	QSETF (ad_partemit, fld::angles_z, 535246, qbi::random () * 360.0f);
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		Ent (ad_partemit).set (&qfields::effects, E (ad_partemit)->effects + qk::ad_EF_NOSHADOW);
	}
	Ent (ad_partemit).set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.0500000007f));
	Ent (ad_partemit).set (&qfields::think, game::Fn (fnum::ad_trap_gasshooter_think));
	Ent (ad_partemit).set (&qfields::touch, game::Fn (fnum::ad_trap_gasshooter_touch));
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_TOGGLE) || (self->ad_waitmin2 > G->time))
	{
		self.set (&qfields::think, game::Fn (fnum::ad_trap_gasshooter_spawn));
		self.set (&qfields::nextthink, G->time + self->wait);
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
}

// ad/ad_traps.qc:579
void ad_trap_gasshooter_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (self->state == qk::ad_STATE_ON)
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_traps.qc:590
void ad_trap_gasshooter_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_reset);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_traps.qc:599
void ad_trap_gasshooter_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_ON);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_waitmin2, G->time + self->waitmin);
	qc::ad_trap_gasshooter_spawn (self);
}

// ad/ad_traps.qc:609
void ad_trap_gasshooter_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_use);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (self->state == qk::ad_STATE_ON)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::ad_trap_gasshooter_on (self);
}

// ad/ad_traps.qc:627
void ad_trap_gasshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_GASFIRE) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_SBURST_FLAME));
		self.set (&qfields::noise1, qstr::traps_flame_loop_wav);
		self.set (&qfields::noise2, qstr::traps_flame_off_wav);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_GASPOISON) != 0.0f)
	{
		self.set (&qfields::mdl, game::Str (G->ad_SBURST_POISON));
		self.set (&qfields::noise1, qstr::traps_steam_loop_wav);
		self.set (&qfields::noise2, qstr::traps_steam_off_wav);
	}
	else
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_TRAP_GASSTEAM));
		self.set (&qfields::mdl, game::Str (G->ad_SBURST_STEAM));
		self.set (&qfields::noise1, qstr::traps_steam_loop_wav);
		self.set (&qfields::noise2, qstr::traps_steam_off_wav);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_GASSILENT) != 0.0f)
	{
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	bi::precache_model (self->mdl);
	bi::precache_sound (self->noise1);
	bi::precache_sound (self->noise2);
	self.set (&qfields::ad_classtype, qk::ad_CT_GASSHOOTER);
	// No world interaction
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 1.0f);
	}
	if (self->speed < 1.0f)
	{
		self.set (&qfields::speed, 200.0f);
	}
	if (self->wait < 0.0500000007f)
	{
		self.set (&qfields::wait, 0.0500000007f);
	}
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 0.5f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_TOGGLE) != 0.0f)
	{
		self.set (&qfields::waitmin, qk::ad_LARGE_TIMER);
	}
	if (self->angles.y == 0.0f)
	{
		QSETF (self, fld::angles_y, 535443, 360.0f);
	}
	self.set (&qfields::mangle, self->angles);
	qc::ad_SetMovedir (self);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trap_gasshooter_use));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trap_gasshooter_reset));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_trap_gasshooter_off));
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_trap_gasshooter_on));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::state, qk::ad_STATE_OFF);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_angletarget, self->target);
		self.set (&qfields::nextthink, (G->time + 1.0f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_TargetMovedirReturn));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
