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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	int t7 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 ad_lightn_start, ad_lightn_finish, v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	// if (self.spawnflags & ad_TRAP_TRACKING) ad_TargetMovedir(self, ad_TRUE);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_TRACKING) != 0.0f)
	{
		qc::ad_TargetMovedir (game::self (), G->self, 1.0f);
	}
	// if (self.ad_classtype == ad_CT_LIGHTSHOOTER) {
	if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
	{
		// if (self.t_width < time) {
		if (E (G->self)->t_width < G->time)
		{
			// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
			// self.t_width = time + 0.6;
			t7 = QCPP_ADDRESS (G->self, fld::t_width, 534404);
			QCPP_STOREP (t7, QI (G->time + 0.600000024f));
		}
		// else if (self.noise != "")
	}
	else if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	// if (self.ad_classtype == ad_CT_SPIKESHOOTER) {
	if (E (G->self)->ad_classtype == qk::ad_CT_SPIKESHOOTER)
	{
		// ad_launch_projectile (self.origin, self.movedir, self.ad_classproj ,self.speed);
		qc::ad_launch_projectile (game::self (),
		                          E (G->self)->origin,
		                          E (G->self)->movedir,
		                          E (G->self)->ad_classproj,
		                          E (G->self)->speed);
		// else if (self.ad_classtype == ad_CT_GRENADESHOOTER) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_GRENADESHOOTER)
	{
		// self.ad_finaldest = self.movedir * self.speed;
		v0 = E (G->self)->movedir * E (G->self)->speed;
		game::self ().set (&qfields::ad_finaldest, v0);
		// self.ad_finaldest_z = ad_ELEV_ZAXIS;
		QSETF (G->self, fld::ad_finaldest_z, 534433, qk::ad_ELEV_ZAXIS);
		// self.finalangle = ad_vecrand(100,200,ad_FALSE);
		QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
		QSETV3 (G->self, fld::finalangle, 534439, QV (OFS_RETURN));
		// ad_Launch_Grenade(self.origin, self.ad_finaldest, self.finalangle, self.ad_classproj);
		qc::ad_Launch_Grenade (game::self (),
		                       E (G->self)->origin,
		                       E (G->self)->ad_finaldest,
		                       E (G->self)->finalangle,
		                       E (G->self)->ad_classproj);
		// else if (self.ad_classtype == ad_CT_ROCKETSHOOTER) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_ROCKETSHOOTER)
	{
		// if (self.spawnflags == ad_TRAP_LAVAROCKET) self.finalangle = ad_vecrand(100,200,ad_FALSE);
		if (E (G->self)->spawnflags == qk::ad_TRAP_LAVAROCKET)
		{
			QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
			QSETV3 (G->self, fld::finalangle, 534457, QV (OFS_RETURN));
			// else self.finalangle = '0 0 0';
		}
		else
		{
			game::self ().set (&qfields::finalangle, glm::vec3 (0.0f, 0.0f, 0.0f));
			// ad_Launch_Missile (self.origin, self.movedir, self.finalangle, self.ad_classproj, self.speed);
		}
		qc::ad_Launch_Missile (game::self (),
		                       E (G->self)->origin,
		                       E (G->self)->movedir,
		                       E (G->self)->finalangle,
		                       E (G->self)->ad_classproj,
		                       E (G->self)->speed);
		// else if (self.ad_classtype == ad_CT_LIGHTSHOOTER) {
	}
	else if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
	{
		// if (ad_CheckZeroVector(self.dest1)) return;
		t0 = qc::ad_CheckZeroVector (E (G->self)->dest1) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// self.effects = self.effects | ad_EF_MUZZLEFLASH;
		game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
		// ad_lightn_start = ad_lightn_finish = '0 0 0';
		ad_lightn_finish = glm::vec3 (0.0f, 0.0f, 0.0f);
		ad_lightn_start = glm::vec3 (0.0f, 0.0f, 0.0f);
		// if (ad_CheckZeroVector(self.pos1) == ad_FALSE) {
		F (OFS_RETURN) = qc::ad_CheckZeroVector (E (G->self)->pos1);
		if (F (OFS_RETURN) == 0.0f)
		{
			// ad_lightn_start_x = self.pos1_x * ad_crandom();
			t0 = E (G->self)->pos1.x;
			ad_lightn_start.x = t0 * qc::ad_crandom ();
			// ad_lightn_start_y = self.pos1_y * ad_crandom();
			t0 = E (G->self)->pos1.y;
			ad_lightn_start.y = t0 * qc::ad_crandom ();
			// ad_lightn_start_z = self.pos1_z * ad_crandom();
			t0 = E (G->self)->pos1.z;
			ad_lightn_start.z = t0 * qc::ad_crandom ();
		}
		// ad_lightn_start = ad_lightn_start + self.origin;
		ad_lightn_start = ad_lightn_start + E (G->self)->origin;
		// if (ad_CheckZeroVector(self.pos2) == ad_FALSE) {
		F (OFS_RETURN) = qc::ad_CheckZeroVector (E (G->self)->pos2);
		if (F (OFS_RETURN) == 0.0f)
		{
			// ad_lightn_finish_x = self.pos2_x * ad_crandom();
			t0 = E (G->self)->pos2.x;
			ad_lightn_finish.x = t0 * qc::ad_crandom ();
			// ad_lightn_finish_y = self.pos2_y * ad_crandom();
			t0 = E (G->self)->pos2.y;
			ad_lightn_finish.y = t0 * qc::ad_crandom ();
			// ad_lightn_finish_z = self.pos2_z * ad_crandom();
			t0 = E (G->self)->pos2.z;
			ad_lightn_finish.z = t0 * qc::ad_crandom ();
		}
		// ad_lightn_finish = ad_lightn_finish + self.dest1;
		ad_lightn_finish = ad_lightn_finish + E (G->self)->dest1;
		// traceline(ad_lightn_start, ad_lightn_finish, ad_TRUE, self);
		bi::traceline (ad_lightn_start, ad_lightn_finish, 1.0f, G->self);
		// if (self.spawnflags & ad_TRAP_LIGHTDUST && random() < 0.7) {
		t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_LIGHTDUST);
		t7 = QI (t0 != 0.0f);
		if (t7)
		{
			t7 = QI (qbi::random () < 0.699999988f);
		}
		if (t0 && QF (t7))
		{
			// ad_newmis = spawn();
			G->ad_newmis = Ent (bi::spawn ().ofs ());
			// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
			G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
			// ad_newmis.movetype = ad_MOVETYPE_TOSS;
			G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_TOSS);
			// ad_newmis.solid = ad_SOLID_NOT;
			G->ad_newmis.set (&qfields::solid, 0.0f);
			// setmodel(ad_newmis, ad_MODEL_PROJ_SMOKE);
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SMOKE));
			// setorigin(ad_newmis, trace_endpos);
			bi::setorigin (G->ad_newmis, G->trace_endpos);
			// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			// self.ad_pos3 = normalize(ad_lightn_finish - ad_lightn_start);
			QSETV (OFS_RETURN, qbi::normalize (ad_lightn_finish - ad_lightn_start));
			QSETV3 (G->self, fld::ad_pos3, 534546, QV (OFS_RETURN));
			// self.ad_pos3 = vectoangles(self.ad_pos3);
			bi::vectoangles (E (G->self)->ad_pos3);
			QSETV3 (G->self, fld::ad_pos3, 534550, QV (OFS_RETURN));
			// makevectors(self.ad_pos3);
			bi::makevectors (E (G->self)->ad_pos3);
			// ad_newmis.velocity = (ad_crandom()*v_right)*150 + v_forward*(150+random()*300);
			F (OFS_RETURN) = qc::ad_crandom ();
			v0 = (F (OFS_RETURN) * G->v_right) * 150.0f;
			t0 = qbi::random () * 300.0f;
			v0 = v0 + (G->v_forward * (150.0f + t0));
			G->ad_newmis.set (&qfields::velocity, v0);
			// ad_newmis.nextthink = time + 1 + random()*3;
			t0 = G->time + 1.0f;
			t7 = QI (qbi::random () * 3.0f);
			t0 = t0 + QF (t7);
			t7 = QCPP_ADDRESS (G->ad_newmis, fld::nextthink, 534568);
			QCPP_STOREP (t7, QI (t0));
			// ad_newmis.think = ad_SUB_Remove;
			G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
		}
		// if (self.spawnflags & ad_TRAP_LIGHTPART)
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_LIGHTPART) != 0.0f)
		{
			// ad_particle_explode(trace_endpos, 5+random()*5, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_LOSTUP);
			t0 = qbi::random () * 5.0f;
			qc::ad_particle_explode (game::self (), G->trace_endpos, 5.0f + t0, 1.0f, qk::ad_PARTICLE_BURST_BLUE, qk::ad_PARTICLE_BURST_LOSTUP);
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte (ad_MSG_BROADCAST, self.lip);
		qc::WriteByte (to::everyoneLossy (), E (G->self)->lip);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity (to::everyoneLossy (), G->self);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, ad_lightn_start_x);
		qc::WriteCoord (to::everyoneLossy (), ad_lightn_start.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_lightn_start_y);
		qc::WriteCoord (to::everyoneLossy (), ad_lightn_start.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_lightn_start_z);
		qc::WriteCoord (to::everyoneLossy (), ad_lightn_start.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
		// ad_LightningDamage (ad_lightn_start, trace_endpos, self, self.dmg);
		qc::ad_LightningDamage (ad_lightn_start, G->trace_endpos, G->self, E (G->self)->dmg);
	}
	// if (self.waitmin > 0 && time < self.ad_pausetime) {
	t0 = E (G->self)->waitmin > 0.0f;
	if (QI (t0))
	{
		t7 = QI (G->time < E (G->self)->ad_pausetime);
	}
	if (t0 && QF (t7))
	{
		// self.think = ad_trap_shooter_fire;
		game::self ().set (&qfields::think, G->ad_trap_shooter_fire);
		// self.nextthink = time + self.ad_waitmin2;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_waitmin2);
		// };
		return;
	}
	// if (self.spawnflags & ad_TRAP_TOGGLE) {
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAP_TOGGLE) != 0.0f)
	{
		// self.think = ad_trap_shooter_fire;
		game::self ().set (&qfields::think, G->ad_trap_shooter_fire);
		// self.nextthink = time + self.wait + random()*self.delay;
		t0 = G->time + E (G->self)->wait;
		F (OFS_RETURN) = qbi::random ();
		t0 = t0 + (F (OFS_RETURN) * E (G->self)->delay);
		game::self ().set (&qfields::nextthink, t0);
		// };
		return;
	}
	// else self.state = ad_STATE_OFF;
	game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	// };
}

// ad/ad_traps.qc:173
void ad_trap_shooter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_shooter_use);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (game::self ());
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (game::self ());
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		// self.state = ad_STATE_ON;
		game::self ().set (&qfields::state, qk::ad_STATE_ON);
		// if (self.waitmin > 0) self.ad_pausetime = time + self.waitmin;
		if (E (G->self)->waitmin > 0.0f)
		{
			game::self ().set (&qfields::ad_pausetime, G->time + E (G->self)->waitmin);
		}
		// if (!self.ad_waitmin2) self.ad_waitmin2 = 0.1;
		if (!QI (E (G->self)->ad_waitmin2))
		{
			game::self ().set (&qfields::ad_waitmin2, 0.100000001f);
		}
		// else self.state = ad_STATE_OFF;
	}
	else
	{
		game::self ().set (&qfields::state, qk::ad_STATE_OFF);
		// ad_trap_shooter_fire();
	}
	qc::ad_trap_shooter_fire ();
	// };
}

// ad/ad_traps.qc:194
void ad_spikeshooter_use ()
{
	const FnFrame frame (fnum::ad_spikeshooter_use);
	// void() ad_spikeshooter_use = {};
}

// ad/ad_traps.qc:198
void ad_trap_shooter_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// };
}

// ad/ad_traps.qc:205
void ad_trap_spikeshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_spikeshooter);
	float t0;
	// if (self.spawnflags & ad_TRAP_SNGSPIKE) {
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_SNGSPIKE) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_SNG;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_SNG));
		// self.noise = "weapons/spike2.wav";
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		// self.ad_classproj = ad_CT_PROJ_SNG;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_SNG);
		// if (!self.speed) self.speed = ad_SPEED_TRAPSPIKE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_TRAPSPIKE);
		}
		// else if (self.spawnflags & ad_TRAP_LASER) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LASER) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_LASER;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_LASER));
		// self.noise = ad_SOUND_LASER_FIRE;
		self.set (&qfields::noise, game::Str (G->ad_SOUND_LASER_FIRE));
		// self.ad_classproj = ad_CT_PROJ_LASER;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_LASER);
		// if (!self.speed) self.speed = ad_SPEED_LASER;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_LASER);
		}
		// precache_sound (ad_SOUND_LASER_HIT);
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
		// else if (self.spawnflags & ad_TRAP_WIZSPIKE) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_WIZSPIKE) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_WIZ;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WIZ));
		// self.noise = "weapons/spike2.wav";
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
		// self.ad_classproj = ad_CT_PROJ_WIZ;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_WIZ);
		// if (!self.speed) self.speed = ad_SPEED_WIZSPIKE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_WIZSPIKE);
		}
		// else if (self.spawnflags & ad_TRAP_HELLSPIKE) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_HELLSPIKE) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_HKN;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_HKN));
		// self.noise = "weapons/spike2.wav";
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		// self.volume = 0.5;
		self.set (&qfields::volume, 0.5f);
		// self.ad_classproj = ad_CT_PROJ_HKN;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_HKN);
		// if (!self.speed) self.speed = ad_SPEED_HKSPIKE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_HKSPIKE);
		}
		// else {
		// self.mdl = ad_MODEL_PROJ_NG;
	}
	else
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_NG));
		// self.noise = "weapons/spike2.wav";
		self.set (&qfields::noise, qstr::weapons_spike2_wav);
		// self.ad_classproj = ad_CT_PROJ_NG;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_NG);
		// if (!self.speed) self.speed = ad_SPEED_TRAPSPIKE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_TRAPSPIKE);
		}
		// precache_model (self.mdl);
	}
	bi::precache_model (self->mdl);
	// precache_sound (self.noise);
	bi::precache_sound (self->noise);
	// self.ad_classtype = ad_CT_SPIKESHOOTER;
	self.set (&qfields::ad_classtype, qk::ad_CT_SPIKESHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// ad_SetMovedir ();
	qc::ad_SetMovedir (self);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	self.set (&qfields::ad_estate_use, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.ad_angletarget = self.target;
		self.set (&qfields::ad_angletarget, self->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		self.set (&qfields::nextthink, t0);
		// self.think = ad_TargetMovedirReturn;
		self.set (&qfields::think, G->ad_TargetMovedirReturn);
	}
	// };
}

// ad/ad_traps.qc:285
void ad_trap_grenadeshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_grenadeshooter);
	int t0;
	// self.mdl = ad_MODEL_PROJ_GRENADE;
	self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GRENADE));
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.noise = "weapons/grenade.wav";
	self.set (&qfields::noise, qstr::weapons_grenade_wav);
	// precache_sound (self.noise);
	bi::precache_sound (self->noise);
	// if (self.spawnflags & ad_TRAP_LARGEGRENADE) {
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LARGEGRENADE) != 0.0f)
	{
		// self.ad_classproj = ad_CT_PROJ_GL;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_GL);
		// if(!self.speed) self.speed = ad_SPEED_PLAYGRENADE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_PLAYGRENADE);
		}
		// else {
		// self.ad_classproj = ad_CT_PROJ_GLMON;
	}
	else
	{
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_GLMON);
		// if(!self.speed) self.speed = ad_SPEED_PLAYGRENADE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_PLAYGRENADE);
		}
		// self.ad_classtype = ad_CT_GRENADESHOOTER;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_GRENADESHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// ad_SetMovedir ();
	qc::ad_SetMovedir (self);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	self.set (&qfields::ad_estate_use, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.ad_angletarget = self.target;
		self.set (&qfields::ad_angletarget, self->target);
		// self.nextthink = time + 1 + random();
		t0 = QI (G->time + 1.0f);
		t0 = QI (QF (t0) + qbi::random ());
		self.set (&qfields::nextthink, QF (t0));
		// self.think = ad_TargetMovedirReturn;
		self.set (&qfields::think, G->ad_TargetMovedirReturn);
	}
	// };
}

// ad/ad_traps.qc:344
void ad_trap_rocketshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_rocketshooter);
	float t0;
	// if (self.spawnflags & ad_TRAP_LAVAROCKET) {
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LAVAROCKET) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_LAVA;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_LAVA));
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// self.noise = "boss1/throw.wav";
		self.set (&qfields::noise, qstr::boss1_throw_wav);
		// precache_sound (self.noise);
		bi::precache_sound (self->noise);
		// self.ad_classproj = ad_CT_PROJ_LAVA;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_LAVA);
		// if (!self.speed) self.speed = ad_SPEED_LAVABALL;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_LAVABALL);
		}
		// else if (self.spawnflags & ad_TRAP_FIREROCKET) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_FIREROCKET) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_GARGOYLE;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GARGOYLE));
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// self.noise = "gargoyle/attack1.wav";
		self.set (&qfields::noise, qstr::gargoyle_attack1_wav);
		// precache_sound (self.noise);
		bi::precache_sound (self->noise);
		// self.ad_classproj = ad_CT_PROJ_GARG;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_GARG);
		// if (!self.speed) self.speed = ad_SPEED_GARGMISSILE;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_GARGMISSILE);
		}
		// else if (self.spawnflags & ad_TRAP_JIMROCKET) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_JIMROCKET) != 0.0f)
	{
		// self.mdl = ad_MODEL_PROJ_ROCKET;
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_ROCKET));
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// self.noise = "weapons/sgun1.wav";
		self.set (&qfields::noise, qstr::weapons_sgun1_wav);
		// precache_sound (self.noise);
		bi::precache_sound (self->noise);
		// precache_sound ("jim/rocket_hit.wav");
		bi::precache_sound (qstr::jim_rocket_hit_wav);
		// self.ad_classproj = ad_CT_PROJ_JIM2;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_JIM2);
		// if (!self.speed) self.speed = ad_SPEED_RLPLAYER;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_RLPLAYER);
		}
		// else {
		// self.mdl = ad_MODEL_PROJ_ROCKET;
	}
	else
	{
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_ROCKET));
		// precache_model (self.mdl);
		bi::precache_model (self->mdl);
		// self.noise = "weapons/sgun1.wav";
		self.set (&qfields::noise, qstr::weapons_sgun1_wav);
		// precache_sound (self.noise);
		bi::precache_sound (self->noise);
		// self.ad_classproj = ad_CT_PROJ_ROCKET;
		self.set (&qfields::ad_classproj, qk::ad_CT_PROJ_ROCKET);
		// if (!self.speed) self.speed = ad_SPEED_RLPLAYER;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, qk::ad_SPEED_RLPLAYER);
		}
		// self.ad_classtype = ad_CT_ROCKETSHOOTER;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_ROCKETSHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	// if (!self.volume) self.volume = 1;
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 1.0f);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// ad_SetMovedir ();
	qc::ad_SetMovedir (self);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	self.set (&qfields::ad_estate_use, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.ad_angletarget = self.target;
		self.set (&qfields::ad_angletarget, self->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		self.set (&qfields::nextthink, t0);
		// self.think = ad_TargetMovedirReturn;
		self.set (&qfields::think, G->ad_TargetMovedirReturn);
	}
	// };
}

// ad/ad_traps.qc:429
void ad_trap_lightningshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_lightningshooter);
	int t0;
	// self.noise = "weapons/lhit.wav";
	self.set (&qfields::noise, qstr::weapons_lhit_wav);
	// precache_sound (self.noise);
	bi::precache_sound (self->noise);
	// self.ad_classtype = ad_CT_LIGHTSHOOTER;
	self.set (&qfields::ad_classtype, qk::ad_CT_LIGHTSHOOTER);
	// if (self.wait <= 0) self.wait = 1;
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.delay < 0) self.delay = 0;
	if (self->delay < 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	// if (!self.volume) self.volume = 0.75;
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.75f);
	}
	// self.t_width = 0;  // Light sound timer
	self.set (&qfields::t_width, 0.0f);
	// if (self.dmg < 1) {
	if (self->dmg < 1.0f)
	{
		// self.dmg = 15;
		self.set (&qfields::dmg, 15.0f);
		// if (self.spawnflags & ad_TRAP_LIGHTLARGE) self.dmg = 30;
		if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LIGHTLARGE) != 0.0f)
		{
			self.set (&qfields::dmg, 30.0f);
		}
		// if (self.spawnflags & ad_TRAP_LIGHTLARGE) self.lip = ad_TE_LIGHTNING3;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_LIGHTLARGE) != 0.0f)
	{
		self.set (&qfields::lip, TE_LIGHTNING3);
		// else self.lip = ad_TE_LIGHTNING2;
	}
	else
	{
		self.set (&qfields::lip, TE_LIGHTNING2);
		// if (self.target == "") {
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// dprint("\b[TRAP]\b Lightning trap missing target!\n");
		bi::dprint (qstr::lightning_trap_missing_target_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_shooter_use;
	self.set (&qfields::ad_estate_use, G->ad_trap_shooter_use);
	// self.ad_estate_reset = ad_trap_shooter_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trap_shooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// self.ad_angletarget = self.target;
	self.set (&qfields::ad_angletarget, self->target);
	// self.nextthink = time + 1 + random();
	t0 = QI (G->time + 1.0f);
	t0 = QI (QF (t0) + qbi::random ());
	self.set (&qfields::nextthink, QF (t0));
	// self.think = ad_TargetMovedirReturn;
	self.set (&qfields::think, G->ad_TargetMovedirReturn);
	// };
}

// ad/ad_traps.qc:495
void ad_trap_gasshooter_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_touch);
	// if (other == self.owner) return;
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// if (other.health < 1) return;
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (other.ad_classtype == self.owner.ad_classtype) return;
	if (E (G->other)->ad_classtype == E (E (G->self)->owner)->ad_classtype)
	{
		return;
	}
	// self.ad_attack_finished = time + 1;
	game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
	// if (other.flags & ad_FL_CLIENT) {
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// if (self.owner.spawnflags & ad_TRAP_GASFIRE)
		if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)qk::ad_TRAP_GASFIRE) != 0.0f)
		{
			// ad_ApplyFireDmg(other, self.owner.dmg, self.owner.dmg);
			qc::ad_ApplyFireDmg (G->other, E (E (G->self)->owner)->dmg, E (E (G->self)->owner)->dmg);
			// else if (self.owner.spawnflags & ad_TRAP_GASPOISON)
		}
		else if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)qk::ad_TRAP_GASPOISON) != 0.0f)
		{
			// ad_PoisonDeBuff(other);
			qc::ad_PoisonDeBuff (G->other);
			// else ad_T_Damage (other, self, self, self.owner.dmg, ad_NOARMOR);
		}
		else
		{
			qc::ad_T_Damage (G->other, G->self, G->self, E (E (G->self)->owner)->dmg, qk::ad_NOARMOR);
			// else if (other.flags & ad_FL_MONSTER) ad_T_Damage (other, self, self, ad_DAMAGE_MONFLAME, ad_NOARMOR);
		}
	}
	else if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, qk::ad_DAMAGE_MONFLAME, qk::ad_NOARMOR);
		// else ad_T_Damage (other, self, self, self.owner.dmg, ad_NOARMOR);
	}
	else
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (E (G->self)->owner)->dmg, qk::ad_NOARMOR);
		// self.velocity = '0 0 0';
	}
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_traps.qc:522
void ad_trap_gasshooter_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_think);
	float t0;
	int t1;
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if (self.cnt > 6) remove(self);
	if (self->cnt > 6.0f)
	{
		bi::remove (self);
		// };
		return;
	}
	// self.frame = self.cnt;
	self.set (&qfields::frame, self->cnt);
	// self.nextthink = time + 0.1 + random() * 0.05;
	t0 = G->time + 0.100000001f;
	t1 = QI (qbi::random () * 0.0500000007f);
	t0 = t0 + QF (t1);
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_traps.qc:533
void ad_trap_gasshooter_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_spawn);
	float t0;
	int ad_partemit, t1;
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.state = ad_STATE_OFF;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	// if (self.state == ad_STATE_OFF) return;
	if (self->state == qk::ad_STATE_OFF)
	{
		return;
	}
	// if (self.spawnflags & ad_TRAP_TRACKING) ad_TargetMovedir(self, ad_FALSE);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_TRACKING) != 0.0f)
	{
		qc::ad_TargetMovedir (self, self, 0.0f);
	}
	// ad_partemit = spawn();
	ad_partemit = bi::spawn ().ofs ();
	// ad_partemit.ad_classtype = ad_CT_TEMPSTREAM;
	Ent (ad_partemit).set (&qfields::ad_classtype, qk::ad_CT_TEMPSTREAM);
	// ad_partemit.owner = self;
	Ent (ad_partemit).set (&qfields::owner, self);
	// ad_partemit.frame = ad_partemit.cnt = 0;
	Ent (ad_partemit).set (&qfields::cnt, 0.0f);
	Ent (ad_partemit).set (&qfields::frame, 0.0f);
	// ad_partemit.movetype = ad_MOVETYPE_FLY; // Fly, no gravity, but contact
	Ent (ad_partemit).set (&qfields::movetype, qk::MOVETYPE_FLY);
	// ad_partemit.solid = ad_SOLID_TRIGGER;  // collision, touch required
	Ent (ad_partemit).set (&qfields::solid, qk::SOLID_TRIGGER);
	// setmodel (ad_partemit, self.mdl);
	bi::setmodel (Ent (ad_partemit), self->mdl);
	// setorigin (ad_partemit, self.origin);
	bi::setorigin (Ent (ad_partemit), self->origin);
	// setsize (ad_partemit, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (Ent (ad_partemit), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// ad_partemit.oldorigin = ad_vecrand(0,20,ad_TRUE);
	Ent (ad_partemit).set (&qfields::oldorigin, qc::ad_vecrand (0.0f, 20.0f, 1.0f));
	// ad_partemit.velocity = (self.movedir * self.speed) + ad_partemit.oldorigin;
	v0 = (self->movedir * self->speed) + E (ad_partemit)->oldorigin;
	Ent (ad_partemit).set (&qfields::velocity, v0);
	// ad_partemit.angles_z = random() * 360;
	t0 = qbi::random () * 360.0f;
	QSETF (ad_partemit, fld::angles_z, 535246, t0);
	// if (ad_engine == ad_ENG_DPEXT) ad_partemit.effects = ad_partemit.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		Ent (ad_partemit).set (&qfields::effects, E (ad_partemit)->effects + qk::ad_EF_NOSHADOW);
	}
	// ad_partemit.nextthink = time + 0.1 + random() * 0.05;
	t0 = G->time + 0.100000001f;
	t1 = QI (qbi::random () * 0.0500000007f);
	t0 = t0 + QF (t1);
	Ent (ad_partemit).set (&qfields::nextthink, t0);
	// ad_partemit.think = ad_trap_gasshooter_think;
	Ent (ad_partemit).set (&qfields::think, G->ad_trap_gasshooter_think);
	// ad_partemit.touch = ad_trap_gasshooter_touch;
	Ent (ad_partemit).set (&qfields::touch, G->ad_trap_gasshooter_touch);
	// if (self.spawnflags & ad_TRAP_TOGGLE || self.ad_waitmin2 > time) {
	t0 = (float)((int)self->spawnflags & (int)qk::ad_TRAP_TOGGLE);
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI (self->ad_waitmin2 > G->time);
	}
	if (t0 || QF (t1))
	{
		// self.think = ad_trap_gasshooter_spawn;
		self.set (&qfields::think, G->ad_trap_gasshooter_spawn);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// };
		return;
	}
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
	// };
}

// ad/ad_traps.qc:579
void ad_trap_gasshooter_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_off);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// if (self.state == ad_STATE_ON)
	if (self->state == qk::ad_STATE_ON)
	{
		// sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
		// else sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
		// self.state = ad_STATE_OFF;
	}
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// };
}

// ad/ad_traps.qc:590
void ad_trap_gasshooter_reset (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// };
}

// ad/ad_traps.qc:599
void ad_trap_gasshooter_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_on);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_ON;
	self.set (&qfields::state, qk::ad_STATE_ON);
	// sound (self, ad_CHAN_VOICE, self.noise1, 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, 1.0f, qk::ATTN_NORM);
	// self.ad_waitmin2 = time + self.waitmin;
	self.set (&qfields::ad_waitmin2, G->time + self->waitmin);
	// ad_trap_gasshooter_spawn();
	qc::ad_trap_gasshooter_spawn (self);
	// };
}

// ad/ad_traps.qc:609
void ad_trap_gasshooter_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter_use);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_ON) {
	if (self->state == qk::ad_STATE_ON)
	{
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, qk::ad_STATE_OFF);
		// sound (self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->noise2, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else ad_trap_gasshooter_on();
	qc::ad_trap_gasshooter_on (self);
	// };
}

// ad/ad_traps.qc:627
void ad_trap_gasshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_gasshooter);
	float t0;
	// if (self.spawnflags & ad_TRAP_GASFIRE) {
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_GASFIRE) != 0.0f)
	{
		// self.mdl = ad_SBURST_FLAME;
		self.set (&qfields::mdl, game::Str (G->ad_SBURST_FLAME));
		// self.noise1 = "traps/flame_loop.wav";
		self.set (&qfields::noise1, qstr::traps_flame_loop_wav);
		// self.noise2 = "traps/flame_off.wav";
		self.set (&qfields::noise2, qstr::traps_flame_off_wav);
		// else if (self.spawnflags & ad_TRAP_GASPOISON) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_GASPOISON) != 0.0f)
	{
		// self.mdl = ad_SBURST_POISON;
		self.set (&qfields::mdl, game::Str (G->ad_SBURST_POISON));
		// self.noise1 = "traps/steam_loop.wav";
		self.set (&qfields::noise1, qstr::traps_steam_loop_wav);
		// self.noise2 = "traps/steam_off.wav";
		self.set (&qfields::noise2, qstr::traps_steam_off_wav);
		// else {
		// self.spawnflags = self.spawnflags | ad_TRAP_GASSTEAM;
	}
	else
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_TRAP_GASSTEAM));
		// self.mdl = ad_SBURST_STEAM;
		self.set (&qfields::mdl, game::Str (G->ad_SBURST_STEAM));
		// self.noise1 = "traps/steam_loop.wav";
		self.set (&qfields::noise1, qstr::traps_steam_loop_wav);
		// self.noise2 = "traps/steam_off.wav";
		self.set (&qfields::noise2, qstr::traps_steam_off_wav);
		// if (self.spawnflags & ad_TRAP_GASSILENT) {
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_GASSILENT) != 0.0f)
	{
		// self.noise1 = ad_SOUND_EMPTY;
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		// self.noise2 = ad_SOUND_EMPTY;
		self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_sound (self.noise1);
	bi::precache_sound (self->noise1);
	// precache_sound (self.noise2);
	bi::precache_sound (self->noise2);
	// self.ad_classtype = ad_CT_GASSHOOTER;
	self.set (&qfields::ad_classtype, qk::ad_CT_GASSHOOTER);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (!self.dmg) self.dmg = 1;
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 1.0f);
	}
	// if (self.speed < 1) self.speed = 200;
	if (self->speed < 1.0f)
	{
		self.set (&qfields::speed, 200.0f);
	}
	// if (self.wait <0.05) self.wait = 0.05;
	if (self->wait < 0.0500000007f)
	{
		self.set (&qfields::wait, 0.0500000007f);
	}
	// if (self.waitmin <=0) self.waitmin = 0.5;
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 0.5f);
	}
	// if (self.spawnflags & ad_TRAP_TOGGLE) self.waitmin = ad_LARGE_TIMER;
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAP_TOGGLE) != 0.0f)
	{
		self.set (&qfields::waitmin, qk::ad_LARGE_TIMER);
	}
	// if (self.angles_y == 0) self.angles_y = 360;
	if (self->angles.y == 0.0f)
	{
		QSETF (self, fld::angles_y, 535443, 360.0f);
	}
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// ad_SetMovedir();
	qc::ad_SetMovedir (self);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trap_gasshooter_use;
	self.set (&qfields::ad_estate_use, G->ad_trap_gasshooter_use);
	// self.ad_estate_reset = ad_trap_gasshooter_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trap_gasshooter_reset);
	// self.ad_estate_off = ad_trap_gasshooter_off;
	self.set (&qfields::ad_estate_off, G->ad_trap_gasshooter_off);
	// self.ad_estate_on = ad_trap_gasshooter_on;
	self.set (&qfields::ad_estate_on, G->ad_trap_gasshooter_on);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.ad_angletarget = self.target;
		self.set (&qfields::ad_angletarget, self->target);
		// self.nextthink = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		self.set (&qfields::nextthink, t0);
		// self.think = ad_TargetMovedirReturn;
		self.set (&qfields::think, G->ad_TargetMovedirReturn);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trap_shooter_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_shooter_fire ();
	QCPP_DONEG ();
}
void ad_trap_shooter_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_shooter_use ();
	QCPP_DONEG ();
}
void ad_spikeshooter_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_spikeshooter_use ();
	QCPP_DONEG ();
}
void ad_trap_shooter_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_shooter_reset (game::self ());
	QCPP_DONEG ();
}
void ad_trap_spikeshooter ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_spikeshooter (game::self ());
	QCPP_DONEG ();
}
void ad_trap_grenadeshooter ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_grenadeshooter (game::self ());
	QCPP_DONEG ();
}
void ad_trap_rocketshooter ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_rocketshooter (game::self ());
	QCPP_DONEG ();
}
void ad_trap_lightningshooter ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_lightningshooter (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_touch ();
	QCPP_DONEG ();
}
void ad_trap_gasshooter_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_think (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter_spawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_spawn (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_off (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_reset (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_on (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter_use (game::self ());
	QCPP_DONEG ();
}
void ad_trap_gasshooter ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_gasshooter (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
