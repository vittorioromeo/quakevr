// cu_meat.cpp -- the game code of QuakeC's copper/cu_meat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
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
constexpr int cu_trueowner = 4347;
constexpr int owner = 95;
constexpr int touch = 42;
constexpr int cu_th_die = 4287;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int cu_lifetime_finished = 4342;
constexpr int cu_oldvelocity = 4344;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int movetype = 8;
constexpr int cu_type = 4339;
constexpr int frame = 30;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int view_ofs = 62;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int count = 527;
constexpr int speed = 470;
constexpr int use = 43;
constexpr int wait = 511;
constexpr int mangle = 497;
constexpr int cu_cnt = 4334;
constexpr int model = 29;
constexpr int cu_model2 = 456;
constexpr int cu_model3 = 457;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int particle = 42;
constexpr int dprint = 22;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_meat.qc:20
glm::vec3 cu_GibVelocityForHealth (float cu_dm)
{
	QCPP_ENTERF(21928, 1);
	float cu_voom, t3;
	glm::vec3 cu_v;
	// cu_v_x = 150 * cu_crandom();
	cu_v.x = 150.0f * qc::cu_crandom();
	// cu_v_y = 150 * cu_crandom();
	cu_v.y = 150.0f * qc::cu_crandom();
	// cu_v_z = 150 + 150 * random();
	t3 = 150.0f * qbi::random();
	cu_v.z = 150.0f + t3;
	// cu_voom = cu_max(1, cu_min(10, cu_dm * cu_dm / 5000));
	F(OFS_RETURN) = qc::cu_min(10.0f, (cu_dm * cu_dm) / 5000.0f);
	cu_voom = qc::cu_max(1.0f, F(OFS_RETURN));
	// return cu_v * cu_voom;
	return QRET(cu_v * cu_voom);
}

// copper/cu_meat.qc:34
int cu_ThrowGib (int cu_gibname, glm::vec3 cu_vel)
{
	QCPP_ENTERF(21929, 1);
	float t1;
	int cu_gib, t0;
	glm::vec3 v0;
	// cu_gib = spawn();
	cu_gib = QBUILTINI(qb::spawn);
	// cu_gib.owner = cu_gib.cu_trueowner = self;
	QSETI(cu_gib, fld::cu_trueowner, 786847, G->self);
	QSETI(cu_gib, fld::owner, 786849, G->self);
	// cu_gib.touch = cu_projectile_touch_null;
	QSETI(cu_gib, fld::touch, 786851, G->cu_projectile_touch_null);
	// cu_gib.cu_th_die = cu_SUB_Remove;
	QSETI(cu_gib, fld::cu_th_die, 786853, G->cu_SUB_Remove);
	// cu_gib.think = cu_projectile_toss_think;
	QSETI(cu_gib, fld::think, 786855, G->cu_projectile_toss_think);
	// cu_gib.nextthink = time;
	QSETF(cu_gib, fld::nextthink, 786857, G->time);
	// cu_gib.touch = cu_projectile_touch_null;
	QSETI(cu_gib, fld::touch, 786859, G->cu_projectile_touch_null);
	// cu_gib.cu_lifetime_finished = time + 6 + random() * 6;
	t0 = QI(G->time + 6.0f);
	t1 = qbi::random() * 6.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(cu_gib, fld::cu_lifetime_finished, 786865, QF(t0));
	// setmodel(cu_gib, cu_gibname);
	QBUILTIN(qb::setmodel, cu_gib, cu_gibname);
	// setsize (cu_gib, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
	QBUILTIN(qb::setsize, cu_gib, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (cu_gib, self.origin);
	QBUILTIN(qb::setorigin, cu_gib, E(G->self)->origin);
	// cu_gib.velocity = cu_gib.cu_oldvelocity = cu_vel;
	QSETV3(cu_gib, fld::cu_oldvelocity, 786877, cu_vel);
	QSETV3(cu_gib, fld::velocity, 786879, cu_vel);
	// cu_gib.avelocity = cu_Vector(random(),random(),random()) * 600;
	t0 = QI(qbi::random());
	t1 = qbi::random();
	F(OFS_RETURN) = qbi::random();
	v0 = qc::cu_Vector(QF(t0), t1, F(OFS_RETURN)) * 600.0f;
	QSETV3(cu_gib, fld::avelocity, 786891, v0);
	// cu_gib.movetype = cu_MOVETYPE_BOUNCE;
	QSETF(cu_gib, fld::movetype, 786893, G->MOVETYPE_BOUNCE_);
	// cu_gib.cu_type = "gib";
	QSETI(cu_gib, fld::cu_type, 786895, QSTR(54301, "gib"));
	// return cu_gib;
	return QRET(cu_gib);
}

// copper/cu_meat.qc:62
void cu_ThrowHead (int cu_gibname, float cu_dm)
{
	QCPP_ENTERF(21930, 3);
	int t0;
	glm::vec3 v0;
	// setmodel (self, cu_gibname);
	QBUILTIN(qb::setmodel, G->self, cu_gibname);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 786901, 0.0f);
	// self.think = cu_SUB_Null;
	QSETI(G->self, fld::think, 786903, G->cu_SUB_Null);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 786905, 0.0f);
	// self.movetype = cu_MOVETYPE_BOUNCE;
	QSETF(G->self, fld::movetype, 786907, G->MOVETYPE_BOUNCE_);
	// self.takedamage = cu_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 786909, 0.0f);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 786911, 0.0f);
	// self.view_ofs = '0 0 8';
	QSETV3(G->self, fld::view_ofs, 786913, glm::vec3(0.0f, 0.0f, 8.0f));
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// self.velocity += cu_GibVelocityForHealth(cu_dm);
	QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(cu_dm));
	QSETV3(G->self, fld::velocity, 786923, E(G->self)->velocity + QV(OFS_RETURN));
	// self.origin_z = self.origin_z - 24;
	QSETF(G->self, fld::origin_z, 786927, E(G->self)->origin.z - 24.0f);
	// self.flags = self.flags - (self.flags & cu_FL_ONGROUND);
	t0 = QI(E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	QSETF(G->self, fld::flags, 786933, QF(t0));
	// self.cu_type = "head";
	QSETI(G->self, fld::cu_type, 786935, QSTR(57789, "head"));
	// self.avelocity = cu_crandom() * '0 600 0';
	v0 = qc::cu_crandom() * glm::vec3(0.0f, 600.0f, 0.0f);
	QSETV3(G->self, fld::avelocity, 786939, v0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:83
void cu_GibSpray (int cu_headmdl, float cu_dm)
{
	QCPP_ENTERF(21931, 2);
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_ThrowGib ("progs/gib1.mdl", cu_GibVelocityForHealth(cu_dm));
	QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(cu_dm));
	qc::cu_ThrowGib(QSTR(53702, "progs/gib1.mdl"), QV(OFS_RETURN));
	// cu_ThrowGib ("progs/gib2.mdl", cu_GibVelocityForHealth(cu_dm));
	QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(cu_dm));
	qc::cu_ThrowGib(QSTR(53703, "progs/gib2.mdl"), QV(OFS_RETURN));
	// cu_ThrowGib ("progs/gib3.mdl", cu_GibVelocityForHealth(cu_dm));
	QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(cu_dm));
	qc::cu_ThrowGib(QSTR(53704, "progs/gib3.mdl"), QV(OFS_RETURN));
	// if (self.classname != "player" && cu_damage_attacker.classname == "func_void" )
	t0 = QI(QCPP_SNE(E(G->self)->classname, QSTR(53483, "player")));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(G->cu_damage_attacker)->classname, QSTR(75708, "func_void")));
	}
	if (QF(t0) && QF(t1))
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ThrowHead (cu_headmdl, cu_dm);
	qc::cu_ThrowHead(cu_headmdl, cu_dm);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:98
void cu_Gib (int cu_headmdl, float cu_dm)
{
	QCPP_ENTERF(21932, 6);
	// sound (self, cu_CHAN_VOICE, "player/udeath.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
	// cu_GibSpray(cu_headmdl, cu_dm);
	qc::cu_GibSpray(cu_headmdl, cu_dm);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:111
void cu_SpawnMeatSpray (glm::vec3 cu_org, glm::vec3 cu_vel)
{
	QCPP_ENTERF(21933, 2);
	float t1;
	int cu_meat;
	glm::vec3 cu_mvel;
	// cu_mvel = cu_vel;
	cu_mvel = cu_vel;
	// cu_mvel_z += 250 + 50 * random();
	t1 = 50.0f * qbi::random();
	cu_mvel.z = cu_mvel.z + (250.0f + t1);
	// cu_meat = cu_toss_projectile(cu_org, cu_mvel, "gib");
	cu_meat = qc::cu_toss_projectile(cu_org, cu_mvel, QSTR(54301, "gib"));
	// cu_meat.cu_type = "gib";
	QSETI(cu_meat, fld::cu_type, 786990, QSTR(54301, "gib"));
	// cu_meat.avelocity = '3000 1000 2000';
	QSETV3(cu_meat, fld::avelocity, 786992, glm::vec3(3000.0f, 1000.0f, 2000.0f));
	// cu_meat.cu_lifetime_finished = time + 1;
	QSETF(cu_meat, fld::cu_lifetime_finished, 786995, G->time + 1.0f);
	// cu_SUB_ChangeModel(cu_meat, "progs/zom_gib.mdl");
	qc::cu_SUB_ChangeModel(cu_meat, QSTR(55616, "progs/zom_gib.mdl"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:133
void cu_SpawnBlood (glm::vec3 cu_org, glm::vec3 cu_vel, float cu_damage)
{
	QCPP_ENTERF(21934, 7);
	// particle (cu_org, cu_vel*0.1, 73, cu_damage*2);
	QBUILTIN(qb::particle, cu_org, cu_vel * 0.100000001f, 73.0f, cu_damage * 2.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:143
void cu_meat_noise ()
{
	QCPP_ENTERF(21935, 1);
	float cu_r;
	// float cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// sound (self, cu_CHAN_BODY, "player/teledth1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r < 0.5)
	if (cu_r < 0.5f)
	{
		// sound (self, cu_CHAN_BODY, "player/tornoff2.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_r < 0.75)
	if (cu_r < 0.75f)
	{
		// sound (self, cu_CHAN_BODY, "player/udeath.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_BODY, "player/gib.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56829, "player/gib.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:156
void cu_target_meat_fireworks_do (int cu_gibname)
{
	QCPP_ENTERF(21936, 4);
	int cu_gib, t3;
	glm::vec3 cu_spray;
	// cu_spray = '1 1 1' - self.owner.mangle;
	cu_spray = glm::vec3(1.0f, 1.0f, 1.0f) - E(E(G->self)->owner)->mangle;
	// cu_spray_x = cu_spray_x * cu_crandom() + self.owner.mangle_x * 4;
	t3 = QI(cu_spray.x * qc::cu_crandom());
	cu_spray.x = QF(t3) + (E(E(G->self)->owner)->mangle.x * 4.0f);
	// cu_spray_y = cu_spray_y * cu_crandom() + self.owner.mangle_y * 4;
	t3 = QI(cu_spray.y * qc::cu_crandom());
	cu_spray.y = QF(t3) + (E(E(G->self)->owner)->mangle.y * 4.0f);
	// cu_spray_z = cu_spray_z * cu_crandom() + self.owner.mangle_z * 4;
	t3 = QI(cu_spray.z * qc::cu_crandom());
	cu_spray.z = QF(t3) + (E(E(G->self)->owner)->mangle.z * 4.0f);
	// cu_spray *= self.owner.speed * 2;
	cu_spray = cu_spray * (E(E(G->self)->owner)->speed * 2.0f);
	// cu_gib = cu_ThrowGib(cu_gibname, cu_spray);
	cu_gib = qc::cu_ThrowGib(cu_gibname, cu_spray);
	// setorigin(cu_gib, self.origin + self.pos1);
	QBUILTIN(qb::setorigin, cu_gib, E(G->self)->origin + E(G->self)->pos1);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:170
void cu_target_meat_fireworks_go ()
{
	QCPP_ENTERF(21937, 1);
	float cu_i, t3;
	glm::vec3 cu_spray, v0;
	// cu_meat_noise();
	qc::cu_meat_noise();
	// self.pos1_x = (random()-0.5) * self.owner.size_x;
	t3 = qbi::random() + -0.5f;
	t3 = t3 * E(E(G->self)->owner)->size.x;
	QSETF(G->self, fld::pos1_x, 787087, t3);
	// self.pos1_y = (random()-0.5) * self.owner.size_y;
	t3 = qbi::random() + -0.5f;
	t3 = t3 * E(E(G->self)->owner)->size.y;
	QSETF(G->self, fld::pos1_y, 787094, t3);
	// self.pos1_z = (random()-0.5) * self.owner.size_z;
	t3 = qbi::random() + -0.5f;
	t3 = t3 * E(E(G->self)->owner)->size.z;
	QSETF(G->self, fld::pos1_z, 787101, t3);
	// for (cu_i = 0; cu_i < 3; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_i < 3.0f)) break;
		// cu_spray = '1 1 1' - self.owner.mangle;
		cu_spray = glm::vec3(1.0f, 1.0f, 1.0f) - E(E(G->self)->owner)->mangle;
		// cu_spray_x *= cu_crandom();
		cu_spray.x = cu_spray.x * qc::cu_crandom();
		// cu_spray_y *= cu_crandom();
		cu_spray.y = cu_spray.y * qc::cu_crandom();
		// cu_spray_z *= cu_crandom();
		cu_spray.z = cu_spray.z * qc::cu_crandom();
		// cu_spray += self.owner.mangle;
		cu_spray = cu_spray + E(E(G->self)->owner)->mangle;
		// cu_SpawnMeatSpray(self.origin + self.pos1, cu_spray * self.owner.speed * 4);
		v0 = E(G->self)->origin + E(G->self)->pos1;
		qc::cu_SpawnMeatSpray(v0, (cu_spray * E(E(G->self)->owner)->speed) * 4.0f);
		// }
		cu_i = cu_i + 1.0f;
	}
	// cu_target_meat_fireworks_do(self.owner.model);
	qc::cu_target_meat_fireworks_do(QI(QF(E(E(G->self)->owner)->model)));
	// if (self.owner.cu_cnt == 2)
	if (E(E(G->self)->owner)->cu_cnt == 2.0f)
	{
		// cu_target_meat_fireworks_do(self.owner.cu_model2);
		qc::cu_target_meat_fireworks_do(QI(QF(E(E(G->self)->owner)->wad)));
		// else
		// cu_target_meat_fireworks_do(self.owner.model);
	}
	else
	{
		qc::cu_target_meat_fireworks_do(QI(QF(E(E(G->self)->owner)->model)));
		// if (self.owner.cu_cnt == 3)
	}
	if (E(E(G->self)->owner)->cu_cnt == 3.0f)
	{
		// cu_target_meat_fireworks_do(self.owner.cu_model3);
		qc::cu_target_meat_fireworks_do(QI(QF(E(E(G->self)->owner)->map)));
		// }
		QCPP_LEAVE(); return;
	}
	// cu_target_meat_fireworks_do(self.owner.model);
	qc::cu_target_meat_fireworks_do(QI(QF(E(E(G->self)->owner)->model)));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:203
void cu_target_meat_fireworks_use ()
{
	QCPP_ENTERF(21938, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_i, cu_tnext, t0;
	int cu_meats;
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count == 1 && self.delay == 0 && self.cu_rand == 0)
	t0 = E(G->self)->count == 1.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->delay == 0.0f;
	}
	if ((t0 && t1) && E(G->self)->healamount == 0.0f)
	{
		// cu_target_meat_fireworks_go();
		qc::cu_target_meat_fireworks_go();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_tnext = self.delay + self.cu_rand * random();
	t0 = E(G->self)->delay;
	t1 = E(G->self)->healamount;
	t1 = t1 * qbi::random();
	cu_tnext = t0 + t1;
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(cu_i < E(G->self)->count)) break;
		// cu_meats = spawn();
		cu_meats = QBUILTINI(qb::spawn);
		// cu_meats.owner = self;
		QSETI(cu_meats, fld::owner, 787182, G->self);
		// setorigin(cu_meats, self.origin);
		QBUILTIN(qb::setorigin, cu_meats, E(G->self)->origin);
		// cu_meats.think = cu_target_meat_fireworks_go;
		QSETI(cu_meats, fld::think, 787187, G->cu_target_meat_fireworks_go);
		// cu_meats.nextthink = time + cu_tnext;
		QSETF(cu_meats, fld::nextthink, 787190, G->time + cu_tnext);
		// cu_tnext += self.wait + self.cu_rand * random();
		t0 = E(G->self)->wait;
		t1 = E(G->self)->healamount;
		t1 = t1 * qbi::random();
		cu_tnext = cu_tnext + (t0 + t1);
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
	QCPP_LEAVE(); return;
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
void cu_target_meat_fireworks ()
{
	QCPP_ENTERF(21939, 2);
	float t0;
	// dprint("target_meat_fireworks\n");
	QBUILTIN(qb::dprint, QSTR(75709, "target_meat_fireworks\n"));
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.owner = self; // delayed emitters have owner as this also
	QSETI(G->self, fld::owner, 787207, G->self);
	// self.speed = cu_zeroconvertdefault(self.speed, 128);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 128.0f);
	QSETF(G->self, fld::speed, 787212, F(OFS_RETURN));
	// self.count = cu_zeroconvertdefault(self.count, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->count, 1.0f);
	QSETF(G->self, fld::count, 787217, F(OFS_RETURN));
	// self.use = cu_target_meat_fireworks_use;
	QSETI(G->self, fld::use, 787219, G->cu_target_meat_fireworks_use);
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 787223, 1.0f);
	}
	// if (self.mangle == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->mangle, G->VEC_ORIGIN_))
	{
		// self.mangle = cu_VEC_UP;
		QSETV3(G->self, fld::mangle, 787228, G->cu_VEC_UP);
		// else
		// self.mangle = normalize(self.mangle);
	}
	else
	{
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->mangle));
		QSETV3(G->self, fld::mangle, 787233, QV(OFS_RETURN));
		// if (self.model != cu_string_null)
	}
	if (QI(QCPP_SNE(E(G->self)->model, G->cu_string_null)))
	{
		// precache_model(self.model);
		QBUILTIN(qb::precache_model, QF(E(G->self)->model));
		// self.cu_cnt = 1;
		QSETF(G->self, fld::cu_cnt, 787240, 1.0f);
		// if (self.cu_model2 != cu_string_null)
		if (!QI(QCPP_SNE(E(G->self)->wad, G->cu_string_null))) goto s787265;
		// precache_model(self.cu_model2);
		QBUILTIN(qb::precache_model, QF(E(G->self)->wad));
		// self.cu_cnt = 2;
		QSETF(G->self, fld::cu_cnt, 787247, 2.0f);
		// if (self.cu_model3 != cu_string_null)
		if (!QI(QCPP_SNE(E(G->self)->map, G->cu_string_null))) goto s787265;
		// precache_model(self.cu_model3);
		QBUILTIN(qb::precache_model, QF(E(G->self)->map));
		// self.cu_cnt = 3;
		QSETF(G->self, fld::cu_cnt, 787254, 3.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_cnt = 3;
	QSETF(G->self, fld::cu_cnt, 787257, 3.0f);
	// self.model = "progs/gib1.mdl";
	QSETI(G->self, fld::model, 787259, QSTR(53702, "progs/gib1.mdl"));
	// self.cu_model2 = "progs/gib2.mdl";
	QSETI(G->self, fld::cu_model2, 787261, QSTR(53703, "progs/gib2.mdl"));
	// self.cu_model3 = "progs/gib3.mdl";
	QSETI(G->self, fld::cu_model3, 787263, QSTR(53704, "progs/gib3.mdl"));
	// }
s787265:
	QCPP_LEAVE(); return;
}

// copper/cu_meat.qc:298
void cu_misc_meat_fireworks ()
{
	QCPP_ENTERF(21940, 1);
	// void() cu_misc_meat_fireworks = {cu_target_meat_fireworks();}
	QCPP_CALL(787266, 0, qct::cu_target_meat_fireworks);
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_GibVelocityForHealth ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_GibVelocityForHealth (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_ThrowGib ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_ThrowGib (I(OFS_PARM0), QV(OFS_PARM1));
}
void cu_ThrowHead ()
{
	float *const qg = qcvm->globals;
	qc::cu_ThrowHead (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_GibSpray ()
{
	float *const qg = qcvm->globals;
	qc::cu_GibSpray (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_Gib ()
{
	float *const qg = qcvm->globals;
	qc::cu_Gib (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_SpawnMeatSpray ()
{
	float *const qg = qcvm->globals;
	qc::cu_SpawnMeatSpray (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void cu_SpawnBlood ()
{
	float *const qg = qcvm->globals;
	qc::cu_SpawnBlood (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void cu_meat_noise ()
{
	float *const qg = qcvm->globals;
	qc::cu_meat_noise ();
	QCPP_DONEG();
}
void cu_target_meat_fireworks_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_meat_fireworks_do (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_meat_fireworks_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_meat_fireworks_go ();
	QCPP_DONEG();
}
void cu_target_meat_fireworks_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_meat_fireworks_use ();
	QCPP_DONEG();
}
void cu_target_meat_fireworks ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_meat_fireworks ();
	QCPP_DONEG();
}
void cu_misc_meat_fireworks ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_meat_fireworks ();
	QCPP_DONEG();
}
} // namespace qct
