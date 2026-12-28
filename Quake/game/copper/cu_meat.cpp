// cu_meat.cpp -- the game code of QuakeC's copper/cu_meat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_meat.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int origin_z = 12;
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int count = 527;
constexpr int cu_model2 = 456;
constexpr int cu_model3 = 457;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_GibVelocityForHealth = 21928;
constexpr int cu_ThrowGib = 21929;
constexpr int cu_ThrowHead = 21930;
constexpr int cu_GibSpray = 21931;
constexpr int cu_Gib = 21932;
constexpr int cu_SpawnMeatSpray = 21933;
constexpr int cu_SpawnBlood = 21934;
constexpr int cu_meat_noise = 21935;
constexpr int cu_target_meat_fireworks_do = 21936;
constexpr int cu_target_meat_fireworks_go = 21937;
constexpr int cu_target_meat_fireworks_use = 21938;
constexpr int cu_target_meat_fireworks = 21939;
constexpr int cu_misc_meat_fireworks = 21940;
constexpr int cu_SUB_Null = 21828;
constexpr int cu_SUB_Remove = 21829;
constexpr int cu_projectile_toss_think = 22048;
constexpr int cu_projectile_touch_null = 22052;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm func_void {75708}; // "func_void"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_gib_wav {56829}; // "player/gib.wav"
constexpr game::StrImm player_teledth1_wav {56800}; // "player/teledth1.wav"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm target_meat_fireworks_nl {75709}; // "target_meat_fireworks\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_meat.qc:20
glm::vec3 cu_GibVelocityForHealth (float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GibVelocityForHealth);
	glm::vec3 cu_v;
	cu_v.x = 150.0f * qc::cu_crandom ();
	cu_v.y = 150.0f * qc::cu_crandom ();
	cu_v.z = 150.0f + (150.0f * qbi::random ());
	float cu_voom = qc::cu_max (1.0f, qc::cu_min (10.0f, (cu_dm * cu_dm) / 5000.0f));
	return cu_v * cu_voom;
}

// copper/cu_meat.qc:34
Ent cu_ThrowGib (Ent self, Str cu_gibname, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ThrowGib);
	int cu_gib = bi::spawn ().ofs ();
	Ent (cu_gib).set (&qfields::cu_trueowner, self);
	Ent (cu_gib).set (&qfields::owner, self);
	Ent (cu_gib).set (&qfields::touch, game::Fn (fnum::cu_projectile_touch_null));
	Ent (cu_gib).set (&qfields::cu_th_die, game::Fn (fnum::cu_SUB_Remove));
	Ent (cu_gib).set (&qfields::think, game::Fn (fnum::cu_projectile_toss_think));
	Ent (cu_gib).set (&qfields::nextthink, G->time);
	Ent (cu_gib).set (&qfields::touch, game::Fn (fnum::cu_projectile_touch_null));
	Ent (cu_gib).set (&qfields::cu_lifetime_finished, (G->time + 6.0f) + (qbi::random () * 6.0f));
	bi::setmodel (Ent (cu_gib), cu_gibname);
	bi::setsize (Ent (cu_gib), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (Ent (cu_gib), self->origin);
	Ent (cu_gib).set (&qfields::cu_oldvelocity, cu_vel);
	Ent (cu_gib).set (&qfields::velocity, cu_vel);
	int t0 = QI (qbi::random ());
	float t1 = qbi::random ();
	Ent (cu_gib).set (&qfields::avelocity, qc::cu_Vector (QF (t0), t1, qbi::random ()) * 600.0f);
	Ent (cu_gib).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (cu_gib).set (&qfields::cu_type, qstr::gib);
	return Ent (cu_gib);
}

// copper/cu_meat.qc:62
void cu_ThrowHead (Ent self, Str cu_gibname, float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ThrowHead);
	bi::setmodel (self, cu_gibname);
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	QSETV (OFS_RETURN, qc::cu_GibVelocityForHealth (cu_dm));
	self.set (&qfields::velocity, self->velocity + QV (OFS_RETURN));
	QSETF (self, fld::origin_z, 786927, self->origin.z - 24.0f);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::cu_type, qstr::head);
	glm::vec3 v0 = qc::cu_crandom () * glm::vec3 (0.0f, 600.0f, 0.0f);
	self.set (&qfields::avelocity, v0);
}

// copper/cu_meat.qc:83
void cu_GibSpray (Ent self, Str cu_headmdl, float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GibSpray);
	qc::cu_ThrowGib (self, qstr::progs_gib1_mdl, qc::cu_GibVelocityForHealth (cu_dm));
	qc::cu_ThrowGib (self, qstr::progs_gib2_mdl, qc::cu_GibVelocityForHealth (cu_dm));
	qc::cu_ThrowGib (self, qstr::progs_gib3_mdl, qc::cu_GibVelocityForHealth (cu_dm));
	if (QCPP_SNE (self->classname, qstr::player) && QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::func_void))
	{
		qc::cu_SUB_Remove (self);
		return;
	}
	qc::cu_ThrowHead (self, cu_headmdl, cu_dm);
}

// copper/cu_meat.qc:98
void cu_Gib (Ent self, Str cu_headmdl, float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Gib);
	qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
	qc::cu_GibSpray (self, cu_headmdl, cu_dm);
}

// copper/cu_meat.qc:111
void cu_SpawnMeatSpray (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SpawnMeatSpray);
	glm::vec3 cu_mvel = cu_vel;
	cu_mvel.z = cu_mvel.z + (250.0f + (50.0f * qbi::random ()));
	int cu_meat = qc::cu_toss_projectile (game::self (), cu_org, cu_mvel, qstr::gib).ofs ();
	Ent (cu_meat).set (&qfields::cu_type, qstr::gib);
	Ent (cu_meat).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	Ent (cu_meat).set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	qc::cu_SUB_ChangeModel (Ent (cu_meat), qstr::progs_zom_gib_mdl);
}

// copper/cu_meat.qc:133
void cu_SpawnBlood (glm::vec3 cu_org, glm::vec3 cu_vel, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SpawnBlood);
	bi::particle (cu_org, cu_vel * 0.100000001f, 73.0f, cu_damage * 2.0f);
}

// copper/cu_meat.qc:143
void cu_meat_noise (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_meat_noise);
	float cu_r = qbi::random ();
	if (cu_r < 0.25f)
	{
		qc::sound (self, qk::CHAN_BODY, qstr::player_teledth1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (cu_r < 0.5f)
	{
		qc::sound (self, qk::CHAN_BODY, qstr::player_tornoff2_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (cu_r < 0.75f)
	{
		qc::sound (self, qk::CHAN_BODY, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_BODY, qstr::player_gib_wav, 1.0f, qk::ATTN_NORM);
}

// copper/cu_meat.qc:156
void cu_target_meat_fireworks_do (Ent self, Str cu_gibname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks_do);
	glm::vec3 cu_spray = glm::vec3 (1.0f, 1.0f, 1.0f) - E (self->owner)->mangle;
	int t3 = QI (cu_spray.x * qc::cu_crandom ());
	cu_spray.x = QF (t3) + (E (self->owner)->mangle.x * 4.0f);
	t3 = QI (cu_spray.y * qc::cu_crandom ());
	cu_spray.y = QF (t3) + (E (self->owner)->mangle.y * 4.0f);
	t3 = QI (cu_spray.z * qc::cu_crandom ());
	cu_spray.z = QF (t3) + (E (self->owner)->mangle.z * 4.0f);
	cu_spray = cu_spray * (E (self->owner)->speed * 2.0f);
	int cu_gib = qc::cu_ThrowGib (self, cu_gibname, cu_spray).ofs ();
	bi::setorigin (Ent (cu_gib), self->origin + self->pos1);
}

// copper/cu_meat.qc:170
void cu_target_meat_fireworks_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks_go);
	qc::cu_meat_noise (self);
	QSETF (self, fld::pos1_x, 787087, (qbi::random () + -0.5f) * E (self->owner)->size.x);
	QSETF (self, fld::pos1_y, 787094, (qbi::random () + -0.5f) * E (self->owner)->size.y);
	QSETF (self, fld::pos1_z, 787101, (qbi::random () + -0.5f) * E (self->owner)->size.z);
	float cu_i = 0.0f;
	while (frame.turn () && (cu_i < 3.0f))
	{
		glm::vec3 cu_spray = glm::vec3 (1.0f, 1.0f, 1.0f) - E (self->owner)->mangle;
		cu_spray.x = cu_spray.x * qc::cu_crandom ();
		cu_spray.y = cu_spray.y * qc::cu_crandom ();
		cu_spray.z = cu_spray.z * qc::cu_crandom ();
		cu_spray = cu_spray + E (self->owner)->mangle;
		qc::cu_SpawnMeatSpray (self->origin + self->pos1, (cu_spray * E (self->owner)->speed) * 4.0f);
		cu_i = cu_i + 1.0f;
	}
	qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->model.bits ())));
	if (E (self->owner)->cu_cnt == 2.0f)
	{
		qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->wad.bits ())));
	}
	else
	{
		qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->model.bits ())));
	}
	if (E (self->owner)->cu_cnt == 3.0f)
	{
		qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->map.bits ())));
		return;
	}
	qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->model.bits ())));
}

// copper/cu_meat.qc:203
void cu_target_meat_fireworks_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks_use);
	qc::cu_playercount_convert (self, fld::count);
	if (((self->count == 1.0f) && (self->delay == 0.0f)) && self->healamount == 0.0f)
	{
		qc::cu_target_meat_fireworks_go (self);
		return;
	}
	float cu_tnext = self->delay + (self->healamount * qbi::random ());
	float cu_i = 0.0f;
	while (frame.turn () && (cu_i < self->count))
	{
		int cu_meats = bi::spawn ().ofs ();
		Ent (cu_meats).set (&qfields::owner, self);
		bi::setorigin (Ent (cu_meats), self->origin);
		Ent (cu_meats).set (&qfields::think, game::Fn (fnum::cu_target_meat_fireworks_go));
		Ent (cu_meats).set (&qfields::nextthink, G->time + cu_tnext);
		cu_tnext = cu_tnext + (self->wait + (self->healamount * qbi::random ()));
		cu_i = cu_i + 1.0f;
	}
}

/*cu:QUAKED target_meat_fireworks (0.7 .0 .2) (-16 -16 -16) (16 16 16)
trigger for meat

Keys
"count" number of times of meat after triggering, default 1
"delay" time to wait before first meat
"wait" time to wait between meat
"rand" max random additional to wait before meat
"speed" speed of meat
"mangle" override meat direction, defaults to up
"size" random location of bursts within bounds of this size
*/
// copper/cu_meat.qc:254
void cu_target_meat_fireworks (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks);
	bi::dprint (qstr::target_meat_fireworks_nl);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	// delayed emitters have owner as this also
	self.set (&qfields::owner, self);
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 128.0f));
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, 1.0f));
	self.set (&qfields::use, game::Fn (fnum::cu_target_meat_fireworks_use));
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 1.0f);
	}
	if (qveq (self->mangle, qk::VEC_ORIGIN))
	{
		self.set (&qfields::mangle, qk::cu_VEC_UP);
	}
	else
	{
		self.set (&qfields::mangle, qbi::normalize (self->mangle));
	}
	if (QI (QCPP_SNE (self->model, G->cu_string_null)))
	{
		bi::precache_model (self->model);
		self.set (&qfields::cu_cnt, 1.0f);
		if (!QI (QCPP_SNE (self->wad, G->cu_string_null)))
		{
			return;
		}
		bi::precache_model (self->wad);
		self.set (&qfields::cu_cnt, 2.0f);
		if (!QI (QCPP_SNE (self->map, G->cu_string_null)))
		{
			return;
		}
		bi::precache_model (self->map);
		self.set (&qfields::cu_cnt, 3.0f);
		return;
	}
	self.set (&qfields::cu_cnt, 3.0f);
	self.set (&qfields::model, qstr::progs_gib1_mdl);
	QSETI (self, fld::cu_model2, 787261, qstr::progs_gib2_mdl.id ());
	QSETI (self, fld::cu_model3, 787263, qstr::progs_gib3_mdl.id ());
}

// copper/cu_meat.qc:298
void cu_misc_meat_fireworks (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_meat_fireworks);
	qc::cu_target_meat_fireworks (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
