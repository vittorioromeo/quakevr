// cu_meat.cpp -- the game code of QuakeC's copper/cu_meat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_meat.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	float cu_voom, t3;
	glm::vec3 cu_v;
	// cu_v_x = 150 * cu_crandom();
	cu_v.x = 150.0f * qc::cu_crandom ();
	// cu_v_y = 150 * cu_crandom();
	cu_v.y = 150.0f * qc::cu_crandom ();
	// cu_v_z = 150 + 150 * random();
	t3 = 150.0f * qbi::random ();
	cu_v.z = 150.0f + t3;
	// cu_voom = cu_max(1, cu_min(10, cu_dm * cu_dm / 5000));
	cu_voom = qc::cu_max (1.0f, qc::cu_min (10.0f, (cu_dm * cu_dm) / 5000.0f));
	// return cu_v * cu_voom;
	return cu_v * cu_voom;
}

// copper/cu_meat.qc:34
Ent cu_ThrowGib (Ent self, Str cu_gibname, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ThrowGib);
	float t1;
	int cu_gib, t0;
	glm::vec3 v0;
	// cu_gib = spawn();
	cu_gib = bi::spawn ().ofs ();
	// cu_gib.owner = cu_gib.cu_trueowner = self;
	Ent (cu_gib).set (&qfields::cu_trueowner, self);
	Ent (cu_gib).set (&qfields::owner, self);
	// cu_gib.touch = cu_projectile_touch_null;
	Ent (cu_gib).set (&qfields::touch, G->cu_projectile_touch_null);
	// cu_gib.cu_th_die = cu_SUB_Remove;
	Ent (cu_gib).set (&qfields::cu_th_die, G->cu_SUB_Remove);
	// cu_gib.think = cu_projectile_toss_think;
	Ent (cu_gib).set (&qfields::think, G->cu_projectile_toss_think);
	// cu_gib.nextthink = time;
	Ent (cu_gib).set (&qfields::nextthink, G->time);
	// cu_gib.touch = cu_projectile_touch_null;
	Ent (cu_gib).set (&qfields::touch, G->cu_projectile_touch_null);
	// cu_gib.cu_lifetime_finished = time + 6 + random() * 6;
	t0 = QI (G->time + 6.0f);
	t1 = qbi::random () * 6.0f;
	t0 = QI (QF (t0) + t1);
	Ent (cu_gib).set (&qfields::cu_lifetime_finished, QF (t0));
	// setmodel(cu_gib, cu_gibname);
	bi::setmodel (Ent (cu_gib), cu_gibname);
	// setsize (cu_gib, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	bi::setsize (Ent (cu_gib), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (cu_gib, self.origin);
	bi::setorigin (Ent (cu_gib), self->origin);
	// cu_gib.velocity = cu_gib.cu_oldvelocity = cu_vel;
	Ent (cu_gib).set (&qfields::cu_oldvelocity, cu_vel);
	Ent (cu_gib).set (&qfields::velocity, cu_vel);
	// cu_gib.avelocity = cu_Vector(random(),random(),random()) * 600;
	t0 = QI (qbi::random ());
	t1 = qbi::random ();
	F (OFS_RETURN) = qbi::random ();
	v0 = qc::cu_Vector (QF (t0), t1, F (OFS_RETURN)) * 600.0f;
	Ent (cu_gib).set (&qfields::avelocity, v0);
	// cu_gib.movetype = cu_MOVETYPE_BOUNCE;
	Ent (cu_gib).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// cu_gib.cu_type = "gib";
	Ent (cu_gib).set (&qfields::cu_type, qstr::gib);
	// return cu_gib;
	return Ent (cu_gib);
}

// copper/cu_meat.qc:62
void cu_ThrowHead (Ent self, Str cu_gibname, float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ThrowHead);
	int t0;
	glm::vec3 v0;
	// setmodel (self, cu_gibname);
	bi::setmodel (self, cu_gibname);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// self.think = cu_SUB_Null;
	self.set (&qfields::think, G->cu_SUB_Null);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.movetype = cu_MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// self.takedamage = cu_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.view_ofs = '0 0 8';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
	// setsize (self, '-16 -16 0', '16 16 56');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// self.velocity += cu_GibVelocityForHealth(cu_dm);
	QSETV (OFS_RETURN, qc::cu_GibVelocityForHealth (cu_dm));
	self.set (&qfields::velocity, self->velocity + QV (OFS_RETURN));
	// self.origin_z = self.origin_z - 24;
	QSETF (self, fld::origin_z, 786927, self->origin.z - 24.0f);
	// self.flags = self.flags - (self.flags & cu_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.cu_type = "head";
	self.set (&qfields::cu_type, qstr::head);
	// self.avelocity = cu_crandom() * '0 600 0';
	v0 = qc::cu_crandom () * glm::vec3 (0.0f, 600.0f, 0.0f);
	self.set (&qfields::avelocity, v0);
	// }
}

// copper/cu_meat.qc:83
void cu_GibSpray (Ent self, Str cu_headmdl, float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GibSpray);
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_ThrowGib ("progs/gib1.mdl", cu_GibVelocityForHealth(cu_dm));
	qc::cu_ThrowGib (self, qstr::progs_gib1_mdl, qc::cu_GibVelocityForHealth (cu_dm));
	// cu_ThrowGib ("progs/gib2.mdl", cu_GibVelocityForHealth(cu_dm));
	qc::cu_ThrowGib (self, qstr::progs_gib2_mdl, qc::cu_GibVelocityForHealth (cu_dm));
	// cu_ThrowGib ("progs/gib3.mdl", cu_GibVelocityForHealth(cu_dm));
	qc::cu_ThrowGib (self, qstr::progs_gib3_mdl, qc::cu_GibVelocityForHealth (cu_dm));
	// if (self.classname != "player" && cu_damage_attacker.classname == "func_void" )
	t0 = QI (QCPP_SNE (self->classname, qstr::player));
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::func_void));
	}
	if (QF (t0) && QF (t1))
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove (self);
		// return;
		return;
	}
	// cu_ThrowHead (cu_headmdl, cu_dm);
	qc::cu_ThrowHead (self, cu_headmdl, cu_dm);
	// }
}

// copper/cu_meat.qc:98
void cu_Gib (Ent self, Str cu_headmdl, float cu_dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Gib);
	// sound (self, cu_CHAN_VOICE, "player/udeath.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
	// cu_GibSpray(cu_headmdl, cu_dm);
	qc::cu_GibSpray (self, cu_headmdl, cu_dm);
	// }
}

// copper/cu_meat.qc:111
void cu_SpawnMeatSpray (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SpawnMeatSpray);
	float t1;
	int cu_meat;
	glm::vec3 cu_mvel;
	// cu_mvel = cu_vel;
	cu_mvel = cu_vel;
	// cu_mvel_z += 250 + 50 * random();
	t1 = 50.0f * qbi::random ();
	cu_mvel.z = cu_mvel.z + (250.0f + t1);
	// cu_meat = cu_toss_projectile(cu_org, cu_mvel, "gib");
	cu_meat = qc::cu_toss_projectile (game::self (), cu_org, cu_mvel, qstr::gib).ofs ();
	// cu_meat.cu_type = "gib";
	Ent (cu_meat).set (&qfields::cu_type, qstr::gib);
	// cu_meat.avelocity = '3000 1000 2000';
	Ent (cu_meat).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	// cu_meat.cu_lifetime_finished = time + 1;
	Ent (cu_meat).set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// cu_SUB_ChangeModel(cu_meat, "progs/zom_gib.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_meat), qstr::progs_zom_gib_mdl);
	// }
}

// copper/cu_meat.qc:133
void cu_SpawnBlood (glm::vec3 cu_org, glm::vec3 cu_vel, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SpawnBlood);
	// particle (cu_org, cu_vel*0.1, 73, cu_damage*2);
	bi::particle (cu_org, cu_vel * 0.100000001f, 73.0f, cu_damage * 2.0f);
	// }
}

// copper/cu_meat.qc:143
void cu_meat_noise (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_meat_noise);
	float cu_r;
	// float cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// sound (self, cu_CHAN_BODY, "player/teledth1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_teledth1_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// sound (self, cu_CHAN_BODY, "player/tornoff2.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_tornoff2_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (cu_r < 0.75)
	if (cu_r < 0.75f)
	{
		// sound (self, cu_CHAN_BODY, "player/udeath.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// sound (self, cu_CHAN_BODY, "player/gib.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_gib_wav, 1.0f, G->TRUE_);
	// }
}

// copper/cu_meat.qc:156
void cu_target_meat_fireworks_do (Ent self, Str cu_gibname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks_do);
	int cu_gib, t3;
	glm::vec3 cu_spray;
	// cu_spray = '1 1 1' - self.owner.mangle;
	cu_spray = glm::vec3 (1.0f, 1.0f, 1.0f) - E (self->owner)->mangle;
	// cu_spray_x = cu_spray_x * cu_crandom() + self.owner.mangle_x * 4;
	t3 = QI (cu_spray.x * qc::cu_crandom ());
	cu_spray.x = QF (t3) + (E (self->owner)->mangle.x * 4.0f);
	// cu_spray_y = cu_spray_y * cu_crandom() + self.owner.mangle_y * 4;
	t3 = QI (cu_spray.y * qc::cu_crandom ());
	cu_spray.y = QF (t3) + (E (self->owner)->mangle.y * 4.0f);
	// cu_spray_z = cu_spray_z * cu_crandom() + self.owner.mangle_z * 4;
	t3 = QI (cu_spray.z * qc::cu_crandom ());
	cu_spray.z = QF (t3) + (E (self->owner)->mangle.z * 4.0f);
	// cu_spray *= self.owner.speed * 2;
	cu_spray = cu_spray * (E (self->owner)->speed * 2.0f);
	// cu_gib = cu_ThrowGib(cu_gibname, cu_spray);
	cu_gib = qc::cu_ThrowGib (self, cu_gibname, cu_spray).ofs ();
	// setorigin(cu_gib, self.origin + self.pos1);
	bi::setorigin (Ent (cu_gib), self->origin + self->pos1);
	// }
}

// copper/cu_meat.qc:170
void cu_target_meat_fireworks_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks_go);
	float cu_i, t3;
	glm::vec3 cu_spray, v0;
	// cu_meat_noise();
	qc::cu_meat_noise (self);
	// self.pos1_x = (random()-0.5) * self.owner.size_x;
	t3 = qbi::random () + -0.5f;
	t3 = t3 * E (self->owner)->size.x;
	QSETF (self, fld::pos1_x, 787087, t3);
	// self.pos1_y = (random()-0.5) * self.owner.size_y;
	t3 = qbi::random () + -0.5f;
	t3 = t3 * E (self->owner)->size.y;
	QSETF (self, fld::pos1_y, 787094, t3);
	// self.pos1_z = (random()-0.5) * self.owner.size_z;
	t3 = qbi::random () + -0.5f;
	t3 = t3 * E (self->owner)->size.z;
	QSETF (self, fld::pos1_z, 787101, t3);
	// for (cu_i = 0; cu_i < 3; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < 3.0f))
			break;
		// cu_spray = '1 1 1' - self.owner.mangle;
		cu_spray = glm::vec3 (1.0f, 1.0f, 1.0f) - E (self->owner)->mangle;
		// cu_spray_x *= cu_crandom();
		cu_spray.x = cu_spray.x * qc::cu_crandom ();
		// cu_spray_y *= cu_crandom();
		cu_spray.y = cu_spray.y * qc::cu_crandom ();
		// cu_spray_z *= cu_crandom();
		cu_spray.z = cu_spray.z * qc::cu_crandom ();
		// cu_spray += self.owner.mangle;
		cu_spray = cu_spray + E (self->owner)->mangle;
		// cu_SpawnMeatSpray(self.origin + self.pos1, cu_spray * self.owner.speed * 4);
		v0 = self->origin + self->pos1;
		qc::cu_SpawnMeatSpray (v0, (cu_spray * E (self->owner)->speed) * 4.0f);
		// }
		cu_i = cu_i + 1.0f;
	}
	// cu_target_meat_fireworks_do(self.owner.model);
	qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->model.bits ())));
	// if (self.owner.cu_cnt == 2)
	if (E (self->owner)->cu_cnt == 2.0f)
	{
		// cu_target_meat_fireworks_do(self.owner.cu_model2);
		qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->wad.bits ())));
		// else
		// cu_target_meat_fireworks_do(self.owner.model);
	}
	else
	{
		qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->model.bits ())));
		// if (self.owner.cu_cnt == 3)
	}
	if (E (self->owner)->cu_cnt == 3.0f)
	{
		// cu_target_meat_fireworks_do(self.owner.cu_model3);
		qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->map.bits ())));
		// }
		return;
	}
	// cu_target_meat_fireworks_do(self.owner.model);
	qc::cu_target_meat_fireworks_do (self, Str (QI (E (self->owner)->model.bits ())));
	// }
}

// copper/cu_meat.qc:203
void cu_target_meat_fireworks_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_meat_fireworks_use);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_i, cu_tnext, t0;
	int cu_meats;
	// cu_playercount_convert(count);
	qc::cu_playercount_convert (self, fld::count);
	// if (self.count == 1 && self.delay == 0 && self.cu_rand == 0)
	t0 = self->count == 1.0f;
	if (QI (t0))
	{
		t1 = self->delay == 0.0f;
	}
	if ((t0 && t1) && self->healamount == 0.0f)
	{
		// cu_target_meat_fireworks_go();
		qc::cu_target_meat_fireworks_go (self);
		// return;
		return;
	}
	// cu_tnext = self.delay + self.cu_rand * random();
	t0 = self->delay;
	t1 = self->healamount;
	t1 = t1 * qbi::random ();
	cu_tnext = t0 + t1;
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < self->count))
			break;
		// cu_meats = spawn();
		cu_meats = bi::spawn ().ofs ();
		// cu_meats.owner = self;
		Ent (cu_meats).set (&qfields::owner, self);
		// setorigin(cu_meats, self.origin);
		bi::setorigin (Ent (cu_meats), self->origin);
		// cu_meats.think = cu_target_meat_fireworks_go;
		Ent (cu_meats).set (&qfields::think, G->cu_target_meat_fireworks_go);
		// cu_meats.nextthink = time + cu_tnext;
		Ent (cu_meats).set (&qfields::nextthink, G->time + cu_tnext);
		// cu_tnext += self.wait + self.cu_rand * random();
		t0 = self->wait;
		t1 = self->healamount;
		t1 = t1 * qbi::random ();
		cu_tnext = cu_tnext + (t0 + t1);
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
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
	float t0;
	// dprint("target_meat_fireworks\n");
	bi::dprint (qstr::target_meat_fireworks_nl);
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// self.owner = self; // delayed emitters have owner as this also
	self.set (&qfields::owner, self);
	// self.speed = cu_zeroconvertdefault(self.speed, 128);
	self.set (&qfields::speed, qc::cu_zeroconvertdefault (self->speed, 128.0f));
	// self.count = cu_zeroconvertdefault(self.count, 1);
	self.set (&qfields::count, qc::cu_zeroconvertdefault (self->count, 1.0f));
	// self.use = cu_target_meat_fireworks_use;
	self.set (&qfields::use, G->cu_target_meat_fireworks_use);
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
	}
	// if (self.mangle == cu_VEC_ORIGIN)
	if (qveq (self->mangle, G->VEC_ORIGIN_))
	{
		// self.mangle = cu_VEC_UP;
		self.set (&qfields::mangle, G->cu_VEC_UP);
		// else
		// self.mangle = normalize(self.mangle);
	}
	else
	{
		self.set (&qfields::mangle, qbi::normalize (self->mangle));
		// if (self.model != cu_string_null)
	}
	if (QI (QCPP_SNE (self->model, G->cu_string_null)))
	{
		// precache_model(self.model);
		bi::precache_model (self->model);
		// self.cu_cnt = 1;
		self.set (&qfields::cu_cnt, 1.0f);
		// if (self.cu_model2 != cu_string_null)
		if (!QI (QCPP_SNE (self->wad, G->cu_string_null)))
		{
			return;
		}
		// precache_model(self.cu_model2);
		bi::precache_model (self->wad);
		// self.cu_cnt = 2;
		self.set (&qfields::cu_cnt, 2.0f);
		// if (self.cu_model3 != cu_string_null)
		if (!QI (QCPP_SNE (self->map, G->cu_string_null)))
		{
			return;
		}
		// precache_model(self.cu_model3);
		bi::precache_model (self->map);
		// self.cu_cnt = 3;
		self.set (&qfields::cu_cnt, 3.0f);
		// }
		return;
	}
	// self.cu_cnt = 3;
	self.set (&qfields::cu_cnt, 3.0f);
	// self.model = "progs/gib1.mdl";
	self.set (&qfields::model, qstr::progs_gib1_mdl);
	// self.cu_model2 = "progs/gib2.mdl";
	QSETI (self, fld::cu_model2, 787261, qstr::progs_gib2_mdl.id ());
	// self.cu_model3 = "progs/gib3.mdl";
	QSETI (self, fld::cu_model3, 787263, qstr::progs_gib3_mdl.id ());
	// }
}

// copper/cu_meat.qc:298
void cu_misc_meat_fireworks (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_meat_fireworks);
	// void() cu_misc_meat_fireworks = {cu_target_meat_fireworks();}
	qc::cu_target_meat_fireworks (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_GibVelocityForHealth ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_GibVelocityForHealth (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void cu_ThrowGib ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_ThrowGib (game::self (), Str (I (OFS_PARM0)), QV (OFS_PARM1)).ofs ();
}
void cu_ThrowHead ()
{
	float* const qg = qcvm->globals;
	qc::cu_ThrowHead (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_GibSpray ()
{
	float* const qg = qcvm->globals;
	qc::cu_GibSpray (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_Gib ()
{
	float* const qg = qcvm->globals;
	qc::cu_Gib (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_SpawnMeatSpray ()
{
	float* const qg = qcvm->globals;
	qc::cu_SpawnMeatSpray (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_SpawnBlood ()
{
	float* const qg = qcvm->globals;
	qc::cu_SpawnBlood (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_meat_noise ()
{
	float* const qg = qcvm->globals;
	qc::cu_meat_noise (game::self ());
	QCPP_DONEG ();
}
void cu_target_meat_fireworks_do ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_meat_fireworks_do (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_target_meat_fireworks_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_meat_fireworks_go (game::self ());
	QCPP_DONEG ();
}
void cu_target_meat_fireworks_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_meat_fireworks_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_meat_fireworks ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_meat_fireworks (game::self ());
	QCPP_DONEG ();
}
void cu_misc_meat_fireworks ()
{
	float* const qg = qcvm->globals;
	qc::cu_misc_meat_fireworks (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
