// cu_fx.cpp -- the game code of QuakeC's copper/cu_fx.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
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
constexpr int velocity = 16;
constexpr int touch = 42;
constexpr int solid = 9;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int state = 529;
constexpr int cu_buddy = 4340;
constexpr int cu_attack_finished = 4290;
constexpr int cu_cnt = 4334;
constexpr int targetname = 91;
constexpr int use = 43;
constexpr int speed = 470;
constexpr int speed2 = 1983;
constexpr int wait = 511;
constexpr int size = 39;
constexpr int cu_finaldest = 4326;
constexpr int worldtype = 458;
constexpr int dest = 502;
constexpr int pos1 = 530;
constexpr int spawnflags = 89;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int maxs = 36;
constexpr int mins = 33;
constexpr int angles = 19;
constexpr int fixangle = 69;
constexpr int punchangle_x = 25;
constexpr int punchangle_y = 26;
constexpr int punchangle_z = 27;
constexpr int view_ofs_z = 64;
constexpr int v_angle_z = 72;
constexpr int cu_pain_finished = 4291;
constexpr int cu_super_time = 4301;
constexpr int delay = 512;
constexpr int cu_length = 4330;
constexpr int distance = 539;
constexpr int cu_strength = 4341;
constexpr int enemy = 75;
constexpr int count = 527;
constexpr int dmg = 518;
constexpr int deathtype = 495;
constexpr int frame = 30;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int watertype = 84;
constexpr int classname = 28;
constexpr int cu_rand = 1085;
constexpr int cu_type = 4339;
constexpr int alpha = 662;
constexpr int skin = 31;
constexpr int avelocity = 22;
constexpr int cu_lifetime_finished = 4342;
constexpr int volume = 540;
constexpr int mangle = 497;
constexpr int cu_model2 = 456;
constexpr int cu_model3 = 457;
constexpr int chain = 60;
constexpr int health = 48;
constexpr int max_health = 79;
constexpr int cu_healthtime = 4311;
constexpr int cu_think1 = 4329;
constexpr int cu_target4 = 4277;
constexpr int cu_target3 = 4276;
constexpr int cu_target2 = 4275;
constexpr int cu_alpha2 = 4278;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int particle = 42;
constexpr int makevectors = 2;
constexpr int nextent = 41;
constexpr int find = 17;
constexpr int setsize = 5;
constexpr int dprint = 22;
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int vtos = 24;
constexpr int precache_sound = 18;
constexpr int lightstyle = 31;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_fx.qc:14
void cu_gunshot (glm::vec3 cu_org)
{
	QCPP_ENTERF(22712, 3);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_GUNSHOT);
	qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
	// WriteCoord (cu_MSG_BROADCAST, cu_org_x);
	qc::WriteCoord(G->cVR_OffHand, cu_org.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_org_y);
	qc::WriteCoord(G->cVR_OffHand, cu_org.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_org_z);
	qc::WriteCoord(G->cVR_OffHand, cu_org.z);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:23
void cu_fx_beam (glm::vec3 cu_a, glm::vec3 cu_b, int cu_who)
{
	QCPP_ENTERF(22713, 3);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_LIGHTNING1);
	qc::WriteByte(G->cVR_OffHand, G->AID_LAVA_NAILS_);
	// WriteEntity (cu_MSG_BROADCAST, cu_who); WriteByte (cu_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, cu_who);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (cu_MSG_BROADCAST, cu_a_x);
	qc::WriteCoord(G->cVR_OffHand, cu_a.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_a_y);
	qc::WriteCoord(G->cVR_OffHand, cu_a.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_a_z);
	qc::WriteCoord(G->cVR_OffHand, cu_a.z);
	// WriteCoord (cu_MSG_BROADCAST, cu_b_x);
	qc::WriteCoord(G->cVR_OffHand, cu_b.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_b_y);
	qc::WriteCoord(G->cVR_OffHand, cu_b.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_b_z);
	qc::WriteCoord(G->cVR_OffHand, cu_b.z);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:36
void cu_s_explode1 ()
{
	QCPP_ENTERF(22714, 2);
	// void() cu_s_explode1 = [0,  cu_s_explode2] {}
	QCPP_STATE(0.0f, G->cu_s_explode2);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:37
void cu_s_explode2 ()
{
	QCPP_ENTERF(22715, 2);
	// void() cu_s_explode2 = [1,  cu_s_explode3] {}
	QCPP_STATE(1.0f, G->cu_s_explode3);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:38
void cu_s_explode3 ()
{
	QCPP_ENTERF(22716, 2);
	// void() cu_s_explode3 = [2,  cu_s_explode4] {}
	QCPP_STATE(2.0f, G->cu_s_explode4);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:39
void cu_s_explode4 ()
{
	QCPP_ENTERF(22717, 2);
	// void() cu_s_explode4 = [3,  cu_s_explode5] {}
	QCPP_STATE(3.0f, G->cu_s_explode5);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:40
void cu_s_explode5 ()
{
	QCPP_ENTERF(22718, 2);
	// void() cu_s_explode5 = [4,  cu_s_explode6] {}
	QCPP_STATE(4.0f, G->cu_s_explode6);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:41
void cu_s_explode6 ()
{
	QCPP_ENTERF(22719, 2);
	// void() cu_s_explode6 = [5,  cu_SUB_Remove] {}
	QCPP_STATE(5.0f, G->cu_SUB_Remove);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:47
void cu_BecomeBlast (float cu_blasttype)
{
	QCPP_ENTERF(22720, 3);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// if (cu_blasttype == 1)
	if (cu_blasttype == 1.0f)
	{
		// WriteByte (cu_MSG_BROADCAST, cu_TE_TAREXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else
		// WriteByte (cu_MSG_BROADCAST, cu_TE_EXPLOSION);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord (cu_MSG_BROADCAST, self.origin_x);
	}
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (cu_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// if (cu_blasttype == 2)
	if (cu_blasttype == 2.0f)
	{
		// setmodel (self, VR_ModelOr("progs/s_explo2.spr", "progs/s_explod.spr"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(75870, "progs/s_explo2.spr"), QSTR(57005, "progs/s_explod.spr"));
		QBUILTIN(qb::setmodel, G->self, F(OFS_RETURN));
		// else
		// setmodel (self, "progs/s_explod.spr");
	}
	else
	{
		QBUILTIN(qb::setmodel, G->self, QSTR(57005, "progs/s_explod.spr"));
		// self.movetype = cu_MOVETYPE_NONE;
	}
	QSETF(G->self, fld::movetype, 812970, 0.0f);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 812972, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = cu_SUB_Null;
	QSETI(G->self, fld::touch, 812974, G->cu_SUB_Null);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 812976, 0.0f);
	// cu_s_explode1 ();
	qc::cu_s_explode1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:69
void cu_BecomeExplosion ()
{
	QCPP_ENTERF(22721, 2);
	// void() cu_BecomeExplosion = { cu_BecomeBlast(0); }
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(812981, 1, qct::cu_BecomeBlast);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:70
void cu_BecomeTarExplosion ()
{
	QCPP_ENTERF(22722, 2);
	// void() cu_BecomeTarExplosion = { cu_BecomeBlast(1); }
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(812984, 1, qct::cu_BecomeBlast);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:71
void cu_BecomeWeakExplosion ()
{
	QCPP_ENTERF(22723, 2);
	// void() cu_BecomeWeakExplosion = { cu_BecomeBlast(2); }
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(812987, 1, qct::cu_BecomeBlast);
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:74
void cu_fx_explode ()
{
	QCPP_ENTERF(22724, 5);
	// cu_kaboom(self.origin, 0, self, 0);
	QSETV(OFS_PARM0, E(G->self)->origin);
	F(OFS_PARM1) = 0.0f;
	I(OFS_PARM2) = G->self;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(812993, 4, qct::cu_kaboom);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:86
int cu_kaboom (glm::vec3 cu_org, float cu_damg, int cu_parent, float)
{
	QCPP_ENTERF(22725, 1);
	int cu_boom;
	// cu_boom = spawn();
	cu_boom = QBUILTINI(qb::spawn);
	// setorigin(cu_boom, cu_org);
	QBUILTIN(qb::setorigin, cu_boom, cu_org);
	// cu_boom.nextthink = time;
	QSETF(cu_boom, fld::nextthink, 813000, G->time);
	// cu_boom.think = cu_BecomeExplosion;
	QSETI(cu_boom, fld::think, 813002, G->cu_BecomeExplosion);
	// if (cu_damg > 0) cu_T_RadiusDamage (cu_boom, cu_parent, cu_damg, cu_boom, cu_DMGTYPE_EXPLOSION);
	if (cu_damg > 0.0f)
	{
		qc::cu_T_RadiusDamage(cu_boom, cu_parent, cu_damg, cu_boom, G->TRUE_);
	}
	// return cu_boom;
	return QRET(cu_boom);
}

// copper/cu_fx.qc:104
void cu_fx_trail (glm::vec3 cu_a, glm::vec3 cu_b, float cu_color)
{
	QCPP_ENTERF(22726, 2);
	float cu_i, cu_maxd;
	glm::vec3 cu_dir;
	// cu_maxd = floor(vlen(cu_b-cu_a));
	cu_maxd = qbi::floor(qbi::vlen(cu_b - cu_a));
	// cu_dir = normalize(cu_b-cu_a);
	cu_dir = qbi::normalize(cu_b - cu_a);
	// for (cu_i=0; cu_i<cu_maxd; cu_i+=8)
	cu_i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_i < cu_maxd)) break;
		// particle(cu_a + cu_dir * cu_i, cu_dir, cu_color, 2);
		QBUILTIN(qb::particle, cu_a + (cu_dir * cu_i), cu_dir, cu_color, 2.0f);
		cu_i = cu_i + 8.0f;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:115
void cu_fx_ring (glm::vec3 cu_c, float cu_r, float cu_color)
{
	QCPP_ENTERF(22727, 2);
	float cu_segments, cu_ang, cu_i;
	glm::vec3 cu_a, cu_b;
	// cu_segments = ceil(cu_sqrt(2 * cu_r));
	cu_segments = qbi::ceil(qc::cu_sqrt(2.0f * cu_r));
	// for (cu_i=0; cu_i<cu_segments; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_i < cu_segments)) break;
		// cu_ang = (360.0/cu_segments) * cu_i;
		cu_ang = (360.0f / cu_segments) * cu_i;
		// makevectors('0 1 0' * cu_ang);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * cu_ang);
		// cu_a = v_forward * cu_r + cu_c;
		cu_a = (G->v_forward * cu_r) + cu_c;
		// cu_ang = (360.0/cu_segments) * (cu_i + 1);
		cu_ang = (360.0f / cu_segments) * (cu_i + 1.0f);
		// makevectors('0 1 0' * cu_ang);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * cu_ang);
		// cu_b = v_forward * cu_r + cu_c;
		cu_b = (G->v_forward * cu_r) + cu_c;
		// cu_fx_trail(cu_a,cu_b,cu_color);
		qc::cu_fx_trail(cu_a, cu_b, cu_color);
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:141
float cu_particlefield_should_sleep ()
{
	QCPP_ENTERF(22728, 3);
	int cu_client;
	// if (self.distance <= 0) return cu_FALSE;
	if (E(G->self)->distance <= 0.0f)
	{
		return QRET(0.0f);
	}
	// if (cu_clients > 4) return cu_FALSE; // probably dropping tons of particles anyway, don't bother
	if (G->cu_clients > 4.0f)
	{
		return QRET(0.0f);
	}
	// entity cu_client = nextent(world);
	cu_client = QBUILTINI(qb::nextent, G->world);
	// while (cu_client.classname == "player")
	for (;;)
	{
		QCPP_LOOP(3);
		if (!QCPP_SEQ(E(cu_client)->classname, QSTR(53483, "player"))) break;
		// if (vlen(cu_BoundsCenter(self.cu_buddy) - cu_client.origin) < self.distance)
		QSETV(OFS_RETURN, qc::cu_BoundsCenter(QI(QF(E(G->self)->cu_buddy))));
		if (qbi::vlen(QV(OFS_RETURN) - E(cu_client)->origin) < E(G->self)->distance)
		{
			// return cu_FALSE;
			return QRET(0.0f);
		}
		// cu_client = nextent(cu_client);
		cu_client = QBUILTINI(qb::nextent, cu_client);
	}
	// }
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_fx.qc:158
glm::vec3 cu_particlefield_dir (glm::vec3 cu_org)
{
	QCPP_ENTERF(22729, 5);
	glm::vec3 cu_dir, v0;
	// cu_dir = self.movedir;
	cu_dir = E(G->self)->movedir;
	// if (self.spawnflags & cu_PFIELD_INWARD) // in
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// cu_dir -= cu_org * vlen(self.movedir);
		v0 = cu_org * qbi::vlen(E(G->self)->movedir);
		cu_dir = cu_dir - v0;
		// return cu_dir;
		return QRET(cu_dir);
	}
	// else if (self.spawnflags & cu_PFIELD_OUTWARD) // out
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// cu_dir += cu_org * vlen(self.movedir);
		v0 = cu_org * qbi::vlen(E(G->self)->movedir);
		cu_dir = cu_dir + v0;
	}
	// return cu_dir;
	return QRET(cu_dir);
}

// copper/cu_fx.qc:173
void cu_particlefield_sweep (float cu_num)
{
	QCPP_ENTERF(22730, 2);
	float cu_d, cu_t, z, cu_frac, t6;
	glm::vec3 cu_plane, cu_porg, v0;
	// cu_plane = normalize(self.pos1);
	cu_plane = qbi::normalize(E(G->self)->pos1);
	// cu_d = cu_vabs(cu_plane) * self.dest * 2; // total distance
	QSETV(OFS_RETURN, qc::cu_vabs(cu_plane));
	cu_d = qdot(QV(OFS_RETURN), E(G->self)->dest) * 2.0f;
	// cu_t = time - self.cu_attack_finished;
	cu_t = G->time - E(G->self)->cu_attack_finished;
	// cu_frac = cu_t / (cu_d / vlen(self.pos1));
	t6 = cu_d / qbi::vlen(E(G->self)->pos1);
	cu_frac = cu_t / t6;
	// if (cu_frac > 1)
	if (cu_frac > 1.0f)
	{
		// if (self.spawnflags & cu_PFIELD_BURST)
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.state = 0;
			QSETF(G->self, fld::state, 813127, 0.0f);
			// self.cu_buddy = world;
			QSETI(G->self, fld::cu_buddy, 813129, G->world);
			// return; // done with a loop
			QCPP_LEAVE(); return;
		}
		// cu_frac = 0;
		cu_frac = 0.0f;
		// self.cu_attack_finished = time;
		QSETF(G->self, fld::cu_attack_finished, 813133, G->time);
	}
	// if (cu_particlefield_should_sleep()) return;
	t6 = qc::cu_particlefield_should_sleep() != 0.0f;
	if (QI(t6))
	{
		QCPP_LEAVE(); return;
	}
	// z = cu_d * (cu_frac - 0.5);
	z = cu_d * (cu_frac - 0.5f);
	// while (cu_num > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_num > 0.0f)) break;
		// cu_num -= 1;
		cu_num = cu_num - 1.0f;
		// cu_porg_x = cu_crandom() * self.dest_x;
		F(OFS_RETURN) = qc::cu_crandom();
		cu_porg.x = F(OFS_RETURN) * E(G->self)->dest.x;
		// cu_porg_y = cu_crandom() * self.dest_y;
		F(OFS_RETURN) = qc::cu_crandom();
		cu_porg.y = F(OFS_RETURN) * E(G->self)->dest.y;
		// cu_porg_z = (z - cu_plane_x * cu_porg_x - cu_plane_y * cu_porg_y) / cu_plane_z;
		cu_porg.z = ((z - (cu_plane.x * cu_porg.x)) - (cu_plane.y * cu_porg.y)) / cu_plane.z;
		// if (fabs(cu_porg_z) > self.dest_z)
		if (qbi::fabs(cu_porg.z) > E(G->self)->dest.z)
		{
			// continue; // reject outside bounds
			continue;
		}
		// if (self.worldtype == 0) // sweeping down x
		if (E(G->self)->worldtype == 0.0f)
		{
			// cu_porg = cu_Vector(cu_porg_z, cu_porg_x, cu_porg_y);
			cu_porg = qc::cu_Vector(cu_porg.z, cu_porg.x, cu_porg.y);
			// else if (self.worldtype == 1) // sweeping down y
		}
		else if (E(G->self)->worldtype == 1.0f)
		{
			// cu_porg = cu_Vector(cu_porg_x, cu_porg_z, cu_porg_y);
			cu_porg = qc::cu_Vector(cu_porg.x, cu_porg.z, cu_porg.y);
		}
		// particle (cu_porg + cu_BoundsCenter(self.cu_buddy), cu_particlefield_dir(cu_porg), self.health, self.speed2);
		v0 = cu_porg + qc::cu_BoundsCenter(QI(QF(E(G->self)->cu_buddy)));
		QSETV(OFS_RETURN, qc::cu_particlefield_dir(cu_porg));
		QBUILTIN(qb::particle, v0, QV(OFS_RETURN), E(G->self)->health, E(G->self)->speed2);
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:237
void cu_particlefield_burst (float cu_num)
{
	QCPP_ENTERF(22731, 1);
	float t0, t1;
	glm::vec3 cu_org, cu_org2, v0;
	// if (cu_particlefield_should_sleep()) return;
	t0 = qc::cu_particlefield_should_sleep() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// while (cu_num > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_num > 0.0f)) break;
		// cu_num -= 1;
		cu_num = cu_num - 1.0f;
		// cu_org = cu_Vector(cu_crandom(), cu_crandom(), cu_crandom());
		t0 = qc::cu_crandom();
		t1 = qc::cu_crandom();
		F(OFS_RETURN) = qc::cu_crandom();
		cu_org = qc::cu_Vector(t0, t1, F(OFS_RETURN));
		// cu_org2 = cu_vec_scale(cu_org, self.size);
		cu_org2 = qc::cu_vec_scale(cu_org, E(G->self)->size);
		// particle (cu_org2 + cu_BoundsCenter(self.cu_buddy), cu_particlefield_dir(cu_org), self.health, self.speed2);
		v0 = cu_org2 + qc::cu_BoundsCenter(QI(QF(E(G->self)->cu_buddy)));
		QSETV(OFS_RETURN, qc::cu_particlefield_dir(cu_org));
		QBUILTIN(qb::particle, v0, QV(OFS_RETURN), E(G->self)->health, E(G->self)->speed2);
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:252
void cu_particlefield_think ()
{
	QCPP_ENTERF(22732, 3);
	float cu_accum, t0;
	// if (self.cu_finaldest == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->cu_finaldest, G->VEC_ORIGIN_))
	{
		// self.cu_cnt += self.speed * self.wait;
		t0 = E(G->self)->speed * E(G->self)->wait;
		t0 = E(G->self)->cu_cnt + t0;
		QSETF(G->self, fld::cu_cnt, 813231, t0);
		// cu_accum = floor(self.cu_cnt);
		cu_accum = qbi::floor(E(G->self)->cu_cnt);
		// if (cu_accum > 0)
		if (cu_accum > 0.0f)
		{
			// cu_particlefield_burst(cu_accum);
			qc::cu_particlefield_burst(cu_accum);
			// self.cu_cnt -= cu_accum;
			QSETF(G->self, fld::cu_cnt, 813242, E(G->self)->cu_cnt - cu_accum);
		}
		// else
		// cu_particlefield_sweep(self.speed);
	}
	else
	{
		qc::cu_particlefield_sweep(E(G->self)->speed);
		// if (self.state)
	}
	if (E(G->self)->state != 0.0f)
	{
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 813252, G->time + E(G->self)->wait);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:274
void cu_particlefield_get_spot ()
{
	QCPP_ENTERF(22733, 2);
	// if (self.cu_buddy) return;
	if (E(G->self)->cu_buddy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.target == cu_string_null)
	if (QCPP_SEQ(E(G->self)->target, G->cu_string_null))
	{
		// self.cu_buddy = self;
		QSETI(G->self, fld::cu_buddy, 813261, G->self);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_buddy = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::cu_buddy, 813268, I(OFS_RETURN));
	// if (!self.cu_buddy) self.cu_buddy = self;
	if (!E(G->self)->cu_buddy)
	{
		QSETI(G->self, fld::cu_buddy, 813272, G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:289
void cu_particlefield_use ()
{
	QCPP_ENTERF(22734, 4);
	// if (self.spawnflags & cu_PFIELD_BURST)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// cu_particlefield_get_spot();
		qc::cu_particlefield_get_spot();
		// if (self.cu_finaldest == cu_VEC_ORIGIN)
		if (qveq(E(G->self)->cu_finaldest, G->VEC_ORIGIN_))
		{
			// cu_particlefield_burst(self.speed);
			qc::cu_particlefield_burst(E(G->self)->speed);
			// self.cu_buddy = world;
			QSETI(G->self, fld::cu_buddy, 813285, G->world);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.cu_attack_finished = time;
		QSETF(G->self, fld::cu_attack_finished, 813288, G->time);
		// self.state = 1;
		QSETF(G->self, fld::state, 813290, 1.0f);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 813294, G->time + E(G->self)->wait);
		// cu_particlefield_sweep(self.speed);
		qc::cu_particlefield_sweep(E(G->self)->speed);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = !self.state;
	QSETF(G->self, fld::state, 813301, !E(G->self)->state);
	// if (self.state)
	if (E(G->self)->state != 0.0f)
	{
		// cu_particlefield_get_spot();
		qc::cu_particlefield_get_spot();
		// self.cu_cnt = 0;
		QSETF(G->self, fld::cu_cnt, 813307, 0.0f);
		// self.think = cu_particlefield_think;
		QSETI(G->self, fld::think, 813309, G->cu_particlefield_think);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 813313, G->time + E(G->self)->wait);
		// }
		QCPP_LEAVE(); return;
	}
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 813316, 0.0f);
	// self.cu_buddy = world;
	QSETI(G->self, fld::cu_buddy, 813318, G->world);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED misc_particlefield_box (0 .6 1) (-8 -8 -8) (8 8 8) START_ON INWARD OUTWARD BURST
Makes dots appear continuously within its bounds. Trigger to toggle on or off. 

"size" dimensions of sparkly zone
"speed" number of clumps per second, default 10
"speed2" number of dots per clump, default 16
"health" color index (0-255). quake will use every color in the row (each row is 16 colors)
"movedir" give particles a velocity
"velocity" add a sweep effect - vector specifies direction and speed
"wait" dot interval, default 0.1
"distance" don't make dots if all players are farther away than this. 0 = always dots.

Flags:
INWARD		particles are sucked toward origin. additive with movedir.
OUTWARD		particles are blown out from origin. additive with movedir.
BURST		spew one second's worth of particles in one shot when triggered rather than toggling on/off

Color Reference:
0-15 grey (higher = lighter)
16-31 dirt brown (higher = lighter)
32-47 sky blue (higher = lighter)
48-63 grass green (higher = lighter)
64-79 red (higher = lighter)
80-95 green/orange (higher = lighter)
96-111 copper/gold (higher = lighter)
112-127 flesh tone (higher = lighter)
128-143 pale purple (higher = darker)
144-159 reddish purple (higher = darker)
160-175 pale beige (higher = darker)
176-191 turquoise (higher = darker)
192-207 yellow (higher = darker)
208-223 deep blue (higher = darker)
224-239 fire/lava (higher = lighter)
240-255 fullbright mess
*/
// copper/cu_fx.qc:418
void cu_misc_particlefield_box ()
{
	QCPP_ENTERF(22735, 1);
	float x, y, z, t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.think = cu_particlefield_think;
	QSETI(G->self, fld::think, 813325, G->cu_particlefield_think);
	// self.use = cu_particlefield_use;
	QSETI(G->self, fld::use, 813327, G->cu_particlefield_use);
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 10;
		QSETF(G->self, fld::speed, 813331, 10.0f);
	}
	// if (!self.speed2)
	if (!QI(E(G->self)->speed2))
	{
		// self.speed2 = 16;
		QSETF(G->self, fld::speed2, 813335, 16.0f);
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 0.1;
		QSETF(G->self, fld::wait, 813339, 0.100000001f);
	}
	// if (self.size == '0 0 0')
	if (qveq(E(G->self)->size, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// if (self.mangle != '0 0 0')
		if (qvne(E(G->self)->mangle, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// self.size = self.mangle;
			QSETV3(G->self, fld::size, 813348, E(G->self)->mangle);
			// else
			// self.size = '64 64 64';
		}
		else
		{
			QSETV3(G->self, fld::size, 813351, glm::vec3(64.0f, 64.0f, 64.0f));
			// setsize(self, -self.size * 0.5, self.size * 0.5); // set all values so we can see the field with r_showbboxes
		}
	}
	QBUILTIN(qb::setsize, G->self, (glm::vec3(0.0f, 0.0f, 0.0f) - E(G->self)->size) * 0.5f, E(G->self)->size * 0.5f);
	// self.size = self.size * 0.5;
	QSETV3(G->self, fld::size, 813364, E(G->self)->size * 0.5f);
	// self.cu_finaldest = self.velocity;
	QSETV3(G->self, fld::cu_finaldest, 813367, E(G->self)->velocity);
	// if (self.cu_finaldest != cu_VEC_ORIGIN)
	if (qvne(E(G->self)->cu_finaldest, G->VEC_ORIGIN_))
	{
		// self.velocity = cu_VEC_ORIGIN;
		QSETV3(G->self, fld::velocity, 813372, G->VEC_ORIGIN_);
		// x = fabs(self.cu_finaldest_x);
		x = qbi::fabs(E(G->self)->cu_finaldest.x);
		// y = fabs(self.cu_finaldest_y);
		y = qbi::fabs(E(G->self)->cu_finaldest.y);
		// z = fabs(self.cu_finaldest_z);
		z = qbi::fabs(E(G->self)->cu_finaldest.z);
		// if (z < y || z < x)
		if ((z < y) || (z < x))
		{
			// if (y < x)
			if (y < x)
			{
				// self.worldtype = 0;
				QSETF(G->self, fld::worldtype, 813389, 0.0f);
				// self.dest = cu_Vector(self.size_y, self.size_z, self.size_x);
				QSETV(OFS_RETURN, qc::cu_Vector(E(G->self)->size.y, E(G->self)->size.z, E(G->self)->size.x));
				QSETV3(G->self, fld::dest, 813395, QV(OFS_RETURN));
				// self.pos1 = cu_Vector(self.cu_finaldest_y, self.cu_finaldest_z, self.cu_finaldest_x);
				QSETV(OFS_RETURN, qc::cu_Vector(E(G->self)->cu_finaldest.y, E(G->self)->cu_finaldest.z, E(G->self)->cu_finaldest.x));
				QSETV3(G->self, fld::pos1, 813401, QV(OFS_RETURN));
				// else
				// self.worldtype = 1;
			}
			else
			{
				QSETF(G->self, fld::worldtype, 813404, 1.0f);
				// self.dest = cu_Vector(self.size_x, self.size_z, self.size_y);
				QSETV(OFS_RETURN, qc::cu_Vector(E(G->self)->size.x, E(G->self)->size.z, E(G->self)->size.y));
				QSETV3(G->self, fld::dest, 813410, QV(OFS_RETURN));
				// self.pos1 = cu_Vector(self.cu_finaldest_x, self.cu_finaldest_z, self.cu_finaldest_y);
				QSETV(OFS_RETURN, qc::cu_Vector(E(G->self)->cu_finaldest.x, E(G->self)->cu_finaldest.z, E(G->self)->cu_finaldest.y));
				QSETV3(G->self, fld::pos1, 813416, QV(OFS_RETURN));
				// else
				// self.worldtype = 2;
			}
		}
		else
		{
			QSETF(G->self, fld::worldtype, 813419, 2.0f);
			// self.dest = self.size;
			QSETV3(G->self, fld::dest, 813422, E(G->self)->size);
			// self.pos1 = self.cu_finaldest;
			QSETV3(G->self, fld::pos1, 813425, E(G->self)->cu_finaldest);
			// if (self.spawnflags & cu_PFIELD_START_ON)
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.think = cu_particlefield_use;
		QSETI(G->self, fld::think, 813431, G->cu_particlefield_use);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 813435, G->time + E(G->self)->wait);
	}
	// if ((self.spawnflags & (cu_PFIELD_INWARD | cu_PFIELD_OUTWARD)) == (cu_PFIELD_INWARD | cu_PFIELD_OUTWARD))
	if ((float)((int)E(G->self)->spawnflags & (int)6.0f) == 6.0f)
	{
		// self.spawnflags -= 6;
		QSETF(G->self, fld::spawnflags, 813443, E(G->self)->spawnflags - 6.0f);
	}
	// self.cu_cnt = 0;
	QSETF(G->self, fld::cu_cnt, 813445, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED misc_particlefield (0 .6 1) ? START_ON INWARD OUTWARD BURST
Makes dots appear continuously within its bounds. Trigger to toggle on or off. 

"speed" number of clumps per second
"speed2" number of dots per clump
"health" color index (0-255). quake will use every color in the row (each row is 16 colors)
"movedir" give particles a velocity
"distance" don't make dots if all players are farther away than this. 0 = always dots.

Flags:
INWARD		particles are sucked toward origin. additive with movedir.
OUTWARD		particles are blown out from origin. additive with movedir.
BURST		spew one second's worth of particles in one shot when triggered rather than toggling on/off

Color Reference:
0-15 grey (higher = lighter)
16-31 dirt brown (higher = lighter)
32-47 sky blue (higher = lighter)
48-63 grass green (higher = lighter)
64-79 red (higher = lighter)
80-95 green/orange (higher = lighter)
96-111 copper/gold (higher = lighter)
112-127 flesh tone (higher = lighter)
128-143 pale purple (higher = darker)
144-159 reddish purple (higher = darker)
160-175 pale beige (higher = darker)
176-191 turquoise (higher = darker)
192-207 yellow (higher = darker)
208-223 deep blue (higher = darker)
224-239 fire/lava (higher = lighter)
240-255 fullbright mess
*/
// copper/cu_fx.qc:519
void cu_misc_particlefield ()
{
	QCPP_ENTERF(22736, 3);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// setorigin(self,(self.absmin + self.absmax) * 0.5);
	QBUILTIN(qb::setorigin, G->self, (E(G->self)->absmin + E(G->self)->absmax) * 0.5f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 813458, 0.0f);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 813460, G->cu_string_null);
	// self.mins = self.maxs = cu_VEC_ORIGIN;
	QSETV3(G->self, fld::maxs, 813462, G->VEC_ORIGIN_);
	QSETV3(G->self, fld::mins, 813464, G->VEC_ORIGIN_);
	// cu_misc_particlefield_box();
	qc::cu_misc_particlefield_box();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:533
void cu_screenshake_go (int cu_targ, float cu_mag)
{
	QCPP_ENTERF(22737, 2);
	float t0, t1;
	glm::vec3 cu_kick;
	// if (cu_intermission)
	if (G->cu_intermission != 0.0f)
	{
		// cu_kick = cu_Vector(cu_crandom(),cu_crandom(),cu_crandom());
		t0 = qc::cu_crandom();
		t1 = qc::cu_crandom();
		F(OFS_RETURN) = qc::cu_crandom();
		cu_kick = qc::cu_Vector(t0, t1, F(OFS_RETURN));
		// cu_kick *= cu_clamp(cu_mag,1,4); // don't let vp wander too far, it might clip
		cu_kick = cu_kick * qc::cu_clamp(cu_mag, 1.0f, 4.0f);
		// setorigin(cu_targ, cu_targ.goalentity.origin + cu_kick); // goalentity = current info_intermission
		QBUILTIN(qb::setorigin, cu_targ, E(E(cu_targ)->goalentity)->origin + cu_kick);
		// if (cu_mag >= 1)
		if (cu_mag >= 1.0f)
		{
			// cu_kick_z = cu_crandom() * cu_mag;
			cu_kick.z = qc::cu_crandom() * cu_mag;
			// cu_mag *= 0.5;
			cu_mag = cu_mag * 0.5f;
			// cu_kick_x = cu_crandom() * cu_mag;
			cu_kick.x = qc::cu_crandom() * cu_mag;
			// cu_kick_y = cu_crandom() * cu_mag;
			cu_kick.y = qc::cu_crandom() * cu_mag;
			// cu_targ.angles = cu_targ.mangle + cu_kick;
			QSETV3(cu_targ, fld::angles, 813502, E(cu_targ)->mangle + cu_kick);
			// cu_targ.fixangle = 1;
			QSETF(cu_targ, fld::fixangle, 813504, 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_mag += 0.4;
	cu_mag = cu_mag + 0.400000006f;
	// if (cu_mag > 0.2)
	if (cu_mag > 0.200000003f)
	{
		// cu_targ.punchangle_x = cu_crandom() * cu_mag;
		t0 = qc::cu_crandom() * cu_mag;
		QSETF(cu_targ, fld::punchangle_x, 813512, t0);
		// cu_targ.punchangle_y = cu_crandom() * cu_mag;
		t0 = qc::cu_crandom() * cu_mag;
		QSETF(cu_targ, fld::punchangle_y, 813516, t0);
	}
	// if (cu_mag > 0.1)
	if (cu_mag > 0.100000001f)
	{
		// cu_targ.punchangle_z = cu_crandom() * cu_mag * 2;
		t0 = qc::cu_crandom() * cu_mag;
		QSETF(cu_targ, fld::punchangle_z, 813523, t0 * 2.0f);
	}
	// if (cu_targ.health > 0) // view_ofs_z == 0 is a byword for 'dead' elsewhere :/
	if (E(cu_targ)->health > 0.0f)
	{
		// cu_targ.view_ofs_z = cu_crandom() * cu_clamp(cu_mag * 2, 0, 4) + 22;
		F(OFS_RETURN) = qc::cu_crandom();
		t0 = F(OFS_RETURN);
		t0 = t0 * qc::cu_clamp(cu_mag * 2.0f, 0.0f, 4.0f);
		QSETF(cu_targ, fld::view_ofs_z, 813536, t0 + 22.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:579
void cu_screenshake_think ()
{
	QCPP_ENTERF(22738, 3);
	float cu_mag, cu_dmag, t0;
	int cu_t;
	// if (time > self.cu_pain_finished)
	if (G->time > E(G->self)->cu_pain_finished)
	{
		// cu_t = nextent(world);
		cu_t = QBUILTINI(qb::nextent, G->world);
		// while (cu_t.classname == "player")
		for (;;)
		{
			QCPP_LOOP(3);
			if (!QCPP_SEQ(E(cu_t)->classname, QSTR(53483, "player"))) break;
			// cu_t.v_angle_z = 0; // unroll
			QSETF(cu_t, fld::v_angle_z, 813548, 0.0f);
			// if (cu_intermission || cu_t.health <= 0)
			t0 = G->cu_intermission != 0.0f;
			if (!QI(t0))
			{
				t0 = E(cu_t)->health <= 0.0f;
			}
			if (G->cu_intermission || t0)
			{
				// cu_t.view_ofs_z = 0;
				QSETF(cu_t, fld::view_ofs_z, 813556, 0.0f);
				// else
				// cu_t.view_ofs_z = 22;
			}
			else
			{
				QSETF(cu_t, fld::view_ofs_z, 813559, 22.0f);
				// cu_t = nextent(cu_t);
			}
			cu_t = QBUILTINI(qb::nextent, cu_t);
		}
		// }
		// self.state = 0;
		QSETF(G->self, fld::state, 813565, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.cu_super_time + self.delay)
	if (G->time < (E(G->self)->cu_super_time + E(G->self)->delay))
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 813573, 1.0f);
		// cu_mag = 1 - ((self.cu_super_time + self.delay) - time) / self.delay;
		t0 = (E(G->self)->cu_super_time + E(G->self)->delay) - G->time;
		cu_mag = 1.0f - (t0 / E(G->self)->delay);
		// else if (time < self.cu_super_time + self.delay + self.cu_length)
	}
	else
	{
		t0 = E(G->self)->cu_super_time + E(G->self)->delay;
		if (G->time < (t0 + E(G->self)->cu_length))
		{
			// self.state = 2;
			QSETF(G->self, fld::state, 813590, 2.0f);
			// cu_mag = 1;
			cu_mag = 1.0f;
			// else if (time < self.cu_pain_finished)
		}
		else if (G->time < E(G->self)->cu_pain_finished)
		{
			// cu_mag = (self.cu_pain_finished - time) / self.wait;
			cu_mag = (E(G->self)->cu_pain_finished - G->time) / E(G->self)->wait;
			// self.state = 3;
			QSETF(G->self, fld::state, 813601, 3.0f);
			// else cu_mag = 0;
		}
		else
		{
			cu_mag = 0.0f;
			// cu_mag *= cu_mag; // power of 2 falloff seems smoother than linear
		}
	}
	cu_mag = cu_mag * cu_mag;
	// cu_t = nextent(world);
	cu_t = QBUILTINI(qb::nextent, G->world);
	// while (cu_t.classname == "player")
	for (;;)
	{
		QCPP_LOOP(3);
		if (!QCPP_SEQ(E(cu_t)->classname, QSTR(53483, "player"))) break;
		// cu_dmag = 1;
		cu_dmag = 1.0f;
		// if (self.distance)
		if (E(G->self)->distance != 0.0f)
		{
			// cu_dmag = cu_max(0, 1 - (vlen(self.origin - cu_t.origin) / self.distance));
			F(OFS_RETURN) = qbi::vlen(E(G->self)->origin - E(cu_t)->origin);
			cu_dmag = qc::cu_max(0.0f, 1.0f - (F(OFS_RETURN) / E(G->self)->distance));
		}
		// if (cu_dmag > 0)
		if (cu_dmag > 0.0f)
		{
			// cu_screenshake_go(cu_t, self.cu_strength * cu_mag * cu_dmag * cu_dmag);
			qc::cu_screenshake_go(cu_t, ((E(G->self)->cu_strength * cu_mag) * cu_dmag) * cu_dmag);
		}
		// cu_t = nextent(cu_t);
		cu_t = QBUILTINI(qb::nextent, cu_t);
	}
	// }
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 813641, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:633
void cu_screenshake_use ()
{
	QCPP_ENTERF(22739, 16);
	float t0;
	// self.cu_pain_finished = time + self.wait + self.delay + self.cu_length;
	t0 = (G->time + E(G->self)->wait) + E(G->self)->delay;
	t0 = t0 + E(G->self)->cu_length;
	QSETF(G->self, fld::cu_pain_finished, 813650, t0);
	// self.cu_super_time = time;
	QSETF(G->self, fld::cu_super_time, 813652, G->time);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 813655, G->time + 0.0500000007f);
	// self.think = cu_screenshake_think;
	QSETI(G->self, fld::think, 813657, G->cu_screenshake_think);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_screenshake (0 .5 .8) (-8 -8 -8) (8 8 8)
Shakes the screen. Jostles the view of all clients, but doesn't physically move their bounding boxes or apply velocities.
Keys
"length" Duration of full intensity quake. -1 will last literally forever.
"delay" Time to ramp up quake intensity from 0
"wait" Time to ramp down quake intensity to 0. Total quake duration is length + delay + wait.
"strength" Intensity of quake. 1 is a hearty rumble, 10 is spasmodic bordering on hilarious.
"distance" Fade the intensity to 0 at this distance from the entity. Default is 0 (global).
*/
// copper/cu_fx.qc:663
void cu_target_screenshake ()
{
	QCPP_ENTERF(22740, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.wait = cu_max(0, self.wait);
	F(OFS_RETURN) = qc::cu_max(0.0f, E(G->self)->wait);
	QSETF(G->self, fld::wait, 813667, F(OFS_RETURN));
	// self.delay = cu_max(0, self.delay);
	F(OFS_RETURN) = qc::cu_max(0.0f, E(G->self)->delay);
	QSETF(G->self, fld::delay, 813672, F(OFS_RETURN));
	// self.cu_length = cu_max(0, self.cu_length);
	F(OFS_RETURN) = qc::cu_max(0.0f, E(G->self)->cu_length);
	QSETF(G->self, fld::cu_length, 813677, F(OFS_RETURN));
	// self.distance = cu_max(0, self.distance);
	F(OFS_RETURN) = qc::cu_max(0.0f, E(G->self)->distance);
	QSETF(G->self, fld::distance, 813682, F(OFS_RETURN));
	// if (!self.delay && !self.cu_length && !self.wait)
	t0 = !E(G->self)->delay;
	if (QI(t0))
	{
		t1 = !E(G->self)->cu_length;
	}
	if ((t0 && t1) && !E(G->self)->wait)
	{
		// dprint("misc_screenshake will last 0 seconds\n");
		QBUILTIN(qb::dprint, QSTR(76033, "misc_screenshake will last 0 seconds\n"));
	}
	// if (!self.cu_strength)
	if (!QI(E(G->self)->cu_strength))
	{
		// if (self.volume)
		if (E(G->self)->volume != 0.0f)
		{
			// dprint("\bwarning:\b convert target_screenshake to .strength please");
			QBUILTIN(qb::dprint, QSTR(76034, "........ convert target_screenshake to .strength please"));
		}
		// self.cu_strength = 1;
		QSETF(G->self, fld::cu_strength, 813704, 1.0f);
	}
	// self.use = cu_screenshake_use;
	QSETI(G->self, fld::use, 813706, G->cu_screenshake_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:685
void cu_screenshake_oneshot (float cu_attack, float cu_sustain, float cu_release, float cu_str)
{
	QCPP_ENTERF(22741, 1);
	int cu_shake, cu_oself;
	// cu_shake = spawn();
	cu_shake = QBUILTINI(qb::spawn);
	// cu_shake.delay = cu_attack;
	QSETF(cu_shake, fld::delay, 813711, cu_attack);
	// cu_shake.cu_length = cu_sustain;
	QSETF(cu_shake, fld::cu_length, 813713, cu_sustain);
	// cu_shake.wait = cu_release;
	QSETF(cu_shake, fld::wait, 813715, cu_release);
	// cu_shake.cu_strength = cu_str;
	QSETF(cu_shake, fld::cu_strength, 813717, cu_str);
	// cu_oself = self;
	cu_oself = G->self;
	// self = cu_shake;
	G->self = cu_shake;
	// cu_target_screenshake();
	qc::cu_target_screenshake();
	// cu_screenshake_use();
	qc::cu_screenshake_use();
	// self = cu_oself;
	G->self = cu_oself;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:707
void cu_target_explosion_go ()
{
	QCPP_ENTERF(22742, 3);
	// if (self.dmg) cu_T_RadiusDamage (self, self.enemy, self.dmg, self, cu_DMGTYPE_EXPLOSION);
	if (E(G->self)->dmg != 0.0f)
	{
		qc::cu_T_RadiusDamage(G->self, QI(QF(E(G->self)->enemy)), E(G->self)->dmg, G->self, G->TRUE_);
	}
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "blob/death1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62050, "blob/death1.wav"), 1.0f, G->TRUE_);
		// cu_BecomeBlast(1);
		qc::cu_BecomeBlast(1.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_BecomeBlast(2);
		qc::cu_BecomeBlast(2.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_BecomeBlast(0);
	qc::cu_BecomeBlast(0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:722
void cu_target_explosion_use ()
{
	QCPP_ENTERF(22743, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_i, cu_tnext;
	int cu_bewm, t0;
	glm::vec3 cu_offset = QV(77445); // (read before written on a path: the VM's slot)
	// self.enemy = cu_SUB_PlayerizeActivator();
	I(OFS_RETURN) = qc::cu_SUB_PlayerizeActivator();
	QSETI(G->self, fld::enemy, 813758, I(OFS_RETURN));
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count == 1 && self.delay == 0 && self.cu_rand == 0)
	t0 = QI(E(G->self)->count == 1.0f);
	if (t0)
	{
		t1 = E(G->self)->delay == 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = E(G->self)->healamount == 0.0f;
	}
	if (QF(t0) && t1)
	{
		// cu_bewm = spawn();
		cu_bewm = QBUILTINI(qb::spawn);
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne(E(G->self)->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F(OFS_RETURN) = qbi::random();
			t0 = QI(F(OFS_RETURN) * E(G->self)->size.x);
			F(OFS_RETURN) = qbi::random();
			t1 = F(OFS_RETURN) * E(G->self)->size.y;
			F(OFS_RETURN) = qbi::random();
			QSETV(OFS_RETURN, qc::cu_Vector(QF(t0), t1, F(OFS_RETURN) * E(G->self)->size.z));
			cu_offset = QV(OFS_RETURN) - (E(G->self)->size * 0.5f);
		}
		// setorigin(cu_bewm, self.origin + cu_offset);
		QBUILTIN(qb::setorigin, cu_bewm, E(G->self)->origin + cu_offset);
		// cu_bewm.think = cu_target_explosion_go;
		QSETI(cu_bewm, fld::think, 813799, G->cu_target_explosion_go);
		// cu_bewm.enemy = self.enemy;
		QSETI(cu_bewm, fld::enemy, 813802, E(G->self)->enemy);
		// cu_bewm.spawnflags = self.spawnflags;
		QSETF(cu_bewm, fld::spawnflags, 813805, E(G->self)->spawnflags);
		// cu_bewm.nextthink = time;
		QSETF(cu_bewm, fld::nextthink, 813807, G->time);
		// cu_bewm.dmg = self.dmg;
		QSETF(cu_bewm, fld::dmg, 813810, E(G->self)->dmg);
		// cu_bewm.deathtype = self.deathtype;
		QSETI(cu_bewm, fld::deathtype, 813813, E(G->self)->deathtype);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_tnext = self.delay + self.cu_rand * random();
	t0 = QI(E(G->self)->delay);
	t1 = E(G->self)->healamount;
	t1 = t1 * qbi::random();
	cu_tnext = QF(t0) + t1;
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(cu_i < E(G->self)->count)) break;
		// cu_bewm = spawn();
		cu_bewm = QBUILTINI(qb::spawn);
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne(E(G->self)->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F(OFS_RETURN) = qbi::random();
			t0 = QI(F(OFS_RETURN) * E(G->self)->size.x);
			F(OFS_RETURN) = qbi::random();
			t1 = F(OFS_RETURN) * E(G->self)->size.y;
			F(OFS_RETURN) = qbi::random();
			QSETV(OFS_RETURN, qc::cu_Vector(QF(t0), t1, F(OFS_RETURN) * E(G->self)->size.z));
			cu_offset = QV(OFS_RETURN) - (E(G->self)->size * 0.5f);
		}
		// setorigin(cu_bewm, self.origin + cu_offset);
		QBUILTIN(qb::setorigin, cu_bewm, E(G->self)->origin + cu_offset);
		// cu_bewm.think = cu_target_explosion_go;
		QSETI(cu_bewm, fld::think, 813851, G->cu_target_explosion_go);
		// cu_bewm.enemy = self.enemy;
		QSETI(cu_bewm, fld::enemy, 813854, E(G->self)->enemy);
		// cu_bewm.spawnflags = self.spawnflags;
		QSETF(cu_bewm, fld::spawnflags, 813857, E(G->self)->spawnflags);
		// cu_bewm.nextthink = time + cu_tnext;
		QSETF(cu_bewm, fld::nextthink, 813860, G->time + cu_tnext);
		// cu_bewm.dmg = self.dmg;
		QSETF(cu_bewm, fld::dmg, 813863, E(G->self)->dmg);
		// cu_bewm.deathtype = self.deathtype;
		QSETI(cu_bewm, fld::deathtype, 813866, E(G->self)->deathtype);
		// cu_tnext += self.wait + random() * self.cu_rand;
		t0 = QI(E(G->self)->wait);
		F(OFS_RETURN) = qbi::random();
		cu_tnext = cu_tnext + (QF(t0) + (F(OFS_RETURN) * E(G->self)->healamount));
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_explosion (0 .5 .8) (-8 -8 -8) (8 8 8) TARBABY PUFF
Causes explosions, same appearance as a rocket/grenade blast. Set 'TARBABY' for a purple spawn-style explosion or 'PUFF' for the weak anti-shambler-style burst instead.

Keys
"count" number of times to explode after triggering, default 1
"delay" Time to wait before first explode
"wait" Static time to wait between explosions
"rand" Random time to wait before explosions (will sum both)
"dmg" Do splash damage, default 0
"deathtype" death message if the player is killed by your horrible trap
"size" explode somewhere randomly chosen within a box of this size
*/
// copper/cu_fx.qc:791
void cu_target_explosion ()
{
	QCPP_ENTERF(22744, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.count = cu_zeroconvertdefault(self.count, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->count, 1.0f);
	QSETF(G->self, fld::count, 813884, F(OFS_RETURN));
	// self.use = cu_target_explosion_use;
	QSETI(G->self, fld::use, 813886, G->cu_target_explosion_use);
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_precache_sound_safe("blob/death1.wav");
		qc::cu_precache_sound_safe(QSTR(62050, "blob/death1.wav"));
	}
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 813896, 1.0f);
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "joins the smithereens";
		QSETI(G->self, fld::deathtype, 813901, QSTR(76035, "joins the smithereens"));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:806
void cu_target_telefog_use ()
{
	QCPP_ENTERF(22745, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_i, cu_tnext, t0;
	int cu_tfog;
	glm::vec3 cu_offset = QV(77451); // (read before written on a path: the VM's slot)
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count == 1 && self.delay == 0 && self.cu_rand == 0)
	t0 = E(G->self)->count == 1.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->delay == 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(G->self)->healamount == 0.0f;
	}
	if (t0 && t1)
	{
		// cu_tfog = spawn();
		cu_tfog = QBUILTINI(qb::spawn);
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne(E(G->self)->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F(OFS_RETURN) = qbi::random();
			t0 = F(OFS_RETURN) * E(G->self)->size.x;
			F(OFS_RETURN) = qbi::random();
			t1 = F(OFS_RETURN) * E(G->self)->size.y;
			F(OFS_RETURN) = qbi::random();
			QSETV(OFS_RETURN, qc::cu_Vector(t0, t1, F(OFS_RETURN) * E(G->self)->size.z));
			cu_offset = QV(OFS_RETURN) - (E(G->self)->size * 0.5f);
		}
		// setorigin(cu_tfog, self.origin + cu_offset);
		QBUILTIN(qb::setorigin, cu_tfog, E(G->self)->origin + cu_offset);
		// cu_tfog.think = cu_teleport_flasher;
		QSETI(cu_tfog, fld::think, 813943, G->cu_teleport_flasher);
		// cu_tfog.nextthink = time;
		QSETF(cu_tfog, fld::nextthink, 813945, G->time);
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
		// cu_tfog = spawn();
		cu_tfog = QBUILTINI(qb::spawn);
		// if (self.size != cu_VEC_ORIGIN)
		if (qvne(E(G->self)->size, G->VEC_ORIGIN_))
		{
			// cu_offset = cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
			F(OFS_RETURN) = qbi::random();
			t0 = F(OFS_RETURN) * E(G->self)->size.x;
			F(OFS_RETURN) = qbi::random();
			t1 = F(OFS_RETURN) * E(G->self)->size.y;
			F(OFS_RETURN) = qbi::random();
			QSETV(OFS_RETURN, qc::cu_Vector(t0, t1, F(OFS_RETURN) * E(G->self)->size.z));
			cu_offset = QV(OFS_RETURN) - (E(G->self)->size * 0.5f);
		}
		// setorigin(cu_tfog, self.origin + cu_offset);
		QBUILTIN(qb::setorigin, cu_tfog, E(G->self)->origin + cu_offset);
		// cu_tfog.think = cu_teleport_flasher;
		QSETI(cu_tfog, fld::think, 813983, G->cu_teleport_flasher);
		// cu_tfog.nextthink = time + cu_tnext;
		QSETF(cu_tfog, fld::nextthink, 813986, G->time + cu_tnext);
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

/*cu:QUAKED target_telefog (0 .5 .8) (-8 -8 -8) (8 8 8) 
Causes a flash of teleport fog.

Keys
"count" number of times to flash after triggering, default 1
"delay" Time to wait before first flash
"wait" Static ime to wait between flashes
"rand" Random time to wait before flashes (will sum both)
"size" Flash somewhere randomly chosen within a box of this size
*/
// copper/cu_fx.qc:858
void cu_target_telefog ()
{
	QCPP_ENTERF(22746, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.count = cu_zeroconvertdefault(self.count, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->count, 1.0f);
	QSETF(G->self, fld::count, 814004, F(OFS_RETURN));
	// self.use = cu_target_telefog_use;
	QSETI(G->self, fld::use, 814006, G->cu_target_telefog_use);
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 1;
		QSETF(G->self, fld::wait, 814010, 1.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:873
void cu_bubble_split ()
{
	QCPP_ENTERF(22747, 3);
	float t0;
	int cu_bubble;
	// if (pointcontents(self.origin + '0 0 8') != self.watertype)
	QBUILTIN(qb::pointcontents, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
	if (F(OFS_RETURN) != E(G->self)->watertype)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_bubble = cu_bubble_spawn(self.origin);
	cu_bubble = qc::cu_bubble_spawn(E(G->self)->origin);
	// cu_bubble.frame = 1;
	QSETF(cu_bubble, fld::frame, 814023, 1.0f);
	// cu_bubble.cu_cnt = floor(9 + random()*4);
	t0 = qbi::random() * 4.0f;
	F(OFS_RETURN) = qbi::floor(9.0f + t0);
	QSETF(cu_bubble, fld::cu_cnt, 814029, F(OFS_RETURN));
	// cu_bubble.velocity = self.velocity + '0 0 2';
	QSETV3(cu_bubble, fld::velocity, 814033, E(G->self)->velocity + glm::vec3(0.0f, 0.0f, 2.0f));
	// self.frame = 1;
	QSETF(G->self, fld::frame, 814035, 1.0f);
	// self.cu_cnt = 10;
	QSETF(G->self, fld::cu_cnt, 814037, 10.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:887
void cu_bubble_remove ()
{
	QCPP_ENTERF(22748, 2);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(814041, 1, 14); // remove
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:892
void cu_bubble_bob ()
{
	QCPP_ENTERF(22749, 3);
	float cu_rnd1, cu_rnd2, cu_rnd3, t0;
	int t1;
	// if (pointcontents(self.origin + '0 0 8') != self.watertype)
	QBUILTIN(qb::pointcontents, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
	if (F(OFS_RETURN) != E(G->self)->watertype)
	{
		// cu_SUB_Remove();
		qc::cu_SUB_Remove();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.65)
	t0 = qbi::random() < 0.649999976f;
	if (QI(t0))
	{
		// self.cu_cnt = self.cu_cnt + 1;
		QSETF(G->self, fld::cu_cnt, 814056, E(G->self)->cu_cnt + 1.0f);
	}
	// if (self.cu_cnt >= 18)
	if (E(G->self)->cu_cnt >= 18.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.cu_cnt == 8)
	if (E(G->self)->cu_cnt == 8.0f)
	{
		// cu_bubble_split();
		qc::cu_bubble_split();
	}
	// cu_rnd1 = self.velocity_x + cu_crandom() * 20;
	t0 = E(G->self)->velocity.x;
	t1 = QI(qc::cu_crandom() * 20.0f);
	cu_rnd1 = t0 + QF(t1);
	// cu_rnd2 = self.velocity_y + cu_crandom() * 20;
	t0 = E(G->self)->velocity.y;
	t1 = QI(qc::cu_crandom() * 20.0f);
	cu_rnd2 = t0 + QF(t1);
	// cu_rnd3 = self.velocity_z + cu_crandom() * 15;
	t0 = E(G->self)->velocity.z;
	t1 = QI(qc::cu_crandom() * 15.0f);
	cu_rnd3 = t0 + QF(t1);
	// if (cu_rnd1 > 10)
	if (cu_rnd1 > 10.0f)
	{
		// cu_rnd1 = 5;
		cu_rnd1 = 5.0f;
	}
	// if (cu_rnd1 < -10)
	if (cu_rnd1 < -10.0f)
	{
		// cu_rnd1 = -5;
		cu_rnd1 = -5.0f;
	}
	// if (cu_rnd2 > 10)
	if (cu_rnd2 > 10.0f)
	{
		// cu_rnd2 = 5;
		cu_rnd2 = 5.0f;
	}
	// if (cu_rnd2 < -10)
	if (cu_rnd2 < -10.0f)
	{
		// cu_rnd2 = -5;
		cu_rnd2 = -5.0f;
	}
	// if (cu_rnd3 < 20)
	if (cu_rnd3 < 20.0f)
	{
		// cu_rnd3 = 25;
		cu_rnd3 = 25.0f;
	}
	// if (cu_rnd3 > 40)
	if (cu_rnd3 > 40.0f)
	{
		// cu_rnd3 = 35;
		cu_rnd3 = 35.0f;
	}
	// self.velocity_x = cu_rnd1;
	QSETF(G->self, fld::velocity, 814097, cu_rnd1);
	// self.velocity_y = cu_rnd2;
	QSETF(G->self, fld::velocity_y, 814099, cu_rnd2);
	// self.velocity_z = cu_rnd3;
	QSETF(G->self, fld::velocity_z, 814101, cu_rnd3);
	// self.nextthink = time + 0.25;
	QSETF(G->self, fld::nextthink, 814104, G->time + 0.25f);
	// self.think = cu_bubble_bob;
	QSETI(G->self, fld::think, 814106, G->cu_bubble_bob);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:937
int cu_bubble_spawn (glm::vec3 cu_org)
{
	QCPP_ENTERF(22750, 1);
	int cu_bubble, t0;
	// cu_bubble = spawn();
	cu_bubble = QBUILTINI(qb::spawn);
	// cu_bubble.watertype = pointcontents(cu_org);
	QBUILTIN(qb::pointcontents, cu_org);
	QSETF(cu_bubble, fld::watertype, 814113, F(OFS_RETURN));
	// setmodel (cu_bubble, "progs/s_bubble.spr");
	QBUILTIN(qb::setmodel, cu_bubble, QSTR(56742, "progs/s_bubble.spr"));
	// setorigin (cu_bubble, cu_org);
	QBUILTIN(qb::setorigin, cu_bubble, cu_org);
	// cu_bubble.movetype = cu_MOVETYPE_NOCLIP;
	QSETF(cu_bubble, fld::movetype, 814121, G->FL_CLIENT_);
	// cu_bubble.solid = cu_SOLID_NOT;
	QSETF(cu_bubble, fld::solid, 814123, 0.0f);
	// setsize (cu_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, cu_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// cu_bubble.velocity = '0 0 18';
	QSETV3(cu_bubble, fld::velocity, 814129, glm::vec3(0.0f, 0.0f, 18.0f));
	// cu_bubble.nextthink = time + 0.25;
	QSETF(cu_bubble, fld::nextthink, 814132, G->time + 0.25f);
	// cu_bubble.think = cu_bubble_bob;
	QSETI(cu_bubble, fld::think, 814134, G->cu_bubble_bob);
	// cu_bubble.touch = cu_SUB_RemoveSoon;
	QSETI(cu_bubble, fld::touch, 814136, G->cu_SUB_RemoveSoon);
	// cu_bubble.classname = "bubble";
	QSETI(cu_bubble, fld::classname, 814138, QSTR(56743, "bubble"));
	// if (random() < 0.2)
	t0 = QI(qbi::random() < 0.200000003f);
	if (t0)
	{
		// cu_bubble.frame = 1;
		QSETF(cu_bubble, fld::frame, 814143, 1.0f);
		// cu_bubble.cu_cnt = 11;
		QSETF(cu_bubble, fld::cu_cnt, 814145, 11.0f);
		// return cu_bubble;
		return QRET(cu_bubble);
	}
	// cu_bubble.frame = 0;
	QSETF(cu_bubble, fld::frame, 814148, 0.0f);
	// cu_bubble.cu_cnt = 0;
	QSETF(cu_bubble, fld::cu_cnt, 814150, 0.0f);
	// return cu_bubble;
	return QRET(cu_bubble);
}

// copper/cu_fx.qc:971
void cu_make_bubbles ()
{
	QCPP_ENTERF(22751, 2);
	// cu_bubble_spawn(self.origin);
	qc::cu_bubble_spawn(E(G->self)->origin);
	// self.nextthink = time + random() + 0.5;
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::nextthink, 814158, (G->time + F(OFS_RETURN)) + 0.5f);
	// self.think = cu_make_bubbles;
	QSETI(G->self, fld::think, 814160, G->cu_make_bubbles);
	// };
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:979
void cu_air_bubbles_make ()
{
	QCPP_ENTERF(22752, 4);
	float t0, t1;
	glm::vec3 cu_org;
	// cu_org = self.origin;
	cu_org = E(G->self)->origin;
	// if (self.size != cu_VEC_ORIGIN)
	if (qvne(E(G->self)->size, G->VEC_ORIGIN_))
	{
		// cu_org += cu_Vector(random() * self.size_x, random() * self.size_y, random() * self.size_z) - self.size * 0.5;
		F(OFS_RETURN) = qbi::random();
		t0 = F(OFS_RETURN) * E(G->self)->size.x;
		F(OFS_RETURN) = qbi::random();
		t1 = F(OFS_RETURN) * E(G->self)->size.y;
		F(OFS_RETURN) = qbi::random();
		QSETV(OFS_RETURN, qc::cu_Vector(t0, t1, F(OFS_RETURN) * E(G->self)->size.z));
		cu_org = cu_org + (QV(OFS_RETURN) - (E(G->self)->size * 0.5f));
	}
	// cu_bubble_spawn(cu_org);
	qc::cu_bubble_spawn(cu_org);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:989
void cu_air_bubbles_think ()
{
	QCPP_ENTERF(22753, 2);
	float t0;
	// if (!self.state)
	if (!QI(E(G->self)->state))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.wait && !self.cu_rand)
	if (!E(G->self)->wait && !E(G->self)->healamount)
	{
		// self.wait = cu_zeroconvertdefault(self.wait, 1);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->wait, 1.0f);
		QSETF(G->self, fld::wait, 814200, F(OFS_RETURN));
		// self.cu_rand = cu_zeroconvertdefault(self.cu_rand, 1);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->healamount, 1.0f);
		QSETF(G->self, fld::cu_rand, 814205, F(OFS_RETURN));
	}
	// if (!cu_particlefield_should_sleep())
	t0 = qc::cu_particlefield_should_sleep();
	if (!QI(t0))
	{
		// cu_air_bubbles_make();
		qc::cu_air_bubbles_make();
	}
	// self.nextthink = time + random() * self.cu_rand + self.wait;
	F(OFS_RETURN) = qbi::random();
	t0 = (G->time + (F(OFS_RETURN) * E(G->self)->healamount)) + E(G->self)->wait;
	QSETF(G->self, fld::nextthink, 814217, t0);
	// self.think = cu_air_bubbles_think;
	QSETI(G->self, fld::think, 814219, G->cu_air_bubbles_think);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1012
void cu_air_bubbles_use ()
{
	QCPP_ENTERF(22754, 4);
	float cu_i, t0;
	// if (self.spawnflags & 8)
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// if (cu_particlefield_should_sleep())
		t0 = qc::cu_particlefield_should_sleep() != 0.0f;
		if (QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// for (float cu_i = 0; cu_i < self.count; cu_i++)
		cu_i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(cu_i < E(G->self)->count)) break;
			// cu_air_bubbles_make();
			qc::cu_air_bubbles_make();
			// }
			cu_i = cu_i + 1.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = !(self.state);
	QSETF(G->self, fld::state, 814240, !E(G->self)->state);
	// if (self.state)
	if (E(G->self)->state != 0.0f)
	{
		// self.think = cu_air_bubbles_think;
		QSETI(G->self, fld::think, 814245, G->cu_air_bubbles_think);
		// self.nextthink = time + random() * self.cu_rand + self.wait;
		F(OFS_RETURN) = qbi::random();
		t0 = (G->time + (F(OFS_RETURN) * E(G->self)->healamount)) + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 814253, t0);
	}
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED air_bubbles (0 .5 .8) (-8 -8 -8) (8 8 8) START_OFF ? ? BURST
air bubble emitter. always bubbles. trigger to toggle on or off. check BURST to make a one-time triggerable bubbler.

"wait" bubble interval, default 1
"rand" random extra interval, default 1
"size" size of random bubble emission zone, default '0 0 0'
"count" bubbles to emit at once if single burst
"distance" don't emit bubbles if no players are closer than this distance, default 1024
*/
// copper/cu_fx.qc:1056
void cu_air_bubbles ()
{
	QCPP_ENTERF(22755, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove (self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model ("progs/s_bubble.spr");
	QBUILTIN(qb::precache_model, QSTR(56742, "progs/s_bubble.spr"));
	// self.wait = cu_zeroconvertdefault(self.wait, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->wait, 1.0f);
	QSETF(G->self, fld::wait, 814270, F(OFS_RETURN));
	// self.cu_rand = cu_zeroconvertdefault(self.cu_rand, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->healamount, 1.0f);
	QSETF(G->self, fld::cu_rand, 814275, F(OFS_RETURN));
	// self.think = cu_air_bubbles_think;
	QSETI(G->self, fld::think, 814277, G->cu_air_bubbles_think);
	// if (self.targetname == cu_string_null && (self.spawnflags & 1))
	t0 = QCPP_SEQ(E(G->self)->targetname, G->cu_string_null);
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	}
	if (t0 && t1)
	{
		// cu_dprint3("\bwarning:\b air_bubbles at ", vtos(self.origin), " with start_off and no targetname\n");
		QBUILTIN(qb::vtos, E(G->self)->origin);
		qc::cu_dprint3(QSTR(76036, "........ air_bubbles at "), QI(F(OFS_RETURN)), QSTR(76037, " with start_off and no targetname\n"));
	}
	// if (self.targetname != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->targetname, G->cu_string_null)))
	{
		// self.use = cu_air_bubbles_use;
		QSETI(G->self, fld::use, 814295, G->cu_air_bubbles_use);
		// self.state = !(self.spawnflags & 1);
		QSETF(G->self, fld::state, 814300, !(float)((int)E(G->self)->spawnflags & (int)1.0f));
		// if (!self.state)
		if (QI(E(G->self)->state)) goto s814308;
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = 1;
	QSETF(G->self, fld::state, 814306, 1.0f);
	// if (self.spawnflags & 8)
s814308:
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 814315, G->time + E(G->self)->wait);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1091
void cu_target_debris_use ()
{
	QCPP_ENTERF(22756, 3);
	float cu_tries = F(77455); // (read before written on a path: the VM's slot)
	float cu_i, cu_spd, t7;
	int cu_chunk, t0;
	glm::vec3 cu_org = QV(77458); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir, v0;
	// if (self.noise != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// sound (self, cu_CHAN_VOICE, self.noise, self.volume, self.distance);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, E(G->self)->distance);
	}
	// for (cu_i = 0; cu_i < self.count; cu_i++)
	cu_i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(cu_i < E(G->self)->count)) break;
		// while (cu_tries < 32)
s814331:
		QCPP_LOOP(2);
		if (cu_tries < 32.0f)
		{
			// cu_org_x = (random()-0.5) * self.size_x + self.origin_x;
			t0 = QI(qbi::random() + -0.5f);
			t0 = QI(QF(t0) * E(G->self)->size.x);
			cu_org.x = QF(t0) + E(G->self)->origin.x;
			// cu_org_y = (random()-0.5) * self.size_y + self.origin_y;
			t0 = QI(qbi::random() + -0.5f);
			t0 = QI(QF(t0) * E(G->self)->size.y);
			cu_org.y = QF(t0) + E(G->self)->origin.y;
			// cu_org_z = (random()-0.5) * self.size_z + self.origin_z;
			t0 = QI(qbi::random() + -0.5f);
			t0 = QI(QF(t0) * E(G->self)->size.z);
			cu_org.z = QF(t0) + E(G->self)->origin.z;
			// if (pointcontents(cu_org) == cu_CONTENT_SOLID)
			QBUILTIN(qb::pointcontents, cu_org);
			if (F(OFS_RETURN) == G->CONTENT_SOLID_)
			{
				// cu_tries += 1;
				cu_tries = cu_tries + 1.0f;
				// if (cu_tries == 32) return;
				if (!(cu_tries == 32.0f)) goto s814331;
				QCPP_LEAVE(); return;
			}
			// cu_dir_x = cu_crandom() + self.mangle_x * 2;
		}
		F(OFS_RETURN) = qc::cu_crandom();
		cu_dir.x = F(OFS_RETURN) + (E(G->self)->mangle.x * 2.0f);
		// cu_dir_y = cu_crandom() + self.mangle_y * 2;
		F(OFS_RETURN) = qc::cu_crandom();
		cu_dir.y = F(OFS_RETURN) + (E(G->self)->mangle.y * 2.0f);
		// cu_dir_z = cu_crandom() + self.mangle_z * 2;
		F(OFS_RETURN) = qc::cu_crandom();
		cu_dir.z = F(OFS_RETURN) + (E(G->self)->mangle.z * 2.0f);
		// cu_spd = self.speed * (0.8 + 0.4 * random());
		t0 = QI(E(G->self)->speed);
		t7 = 0.400000006f * qbi::random();
		t7 = 0.800000012f + t7;
		cu_spd = QF(t0) * t7;
		// cu_chunk = cu_toss_projectile(cu_org, normalize(cu_dir) * cu_spd, "debris");
		v0 = qbi::normalize(cu_dir) * cu_spd;
		cu_chunk = qc::cu_toss_projectile(cu_org, v0, QSTR(76038, "debris"));
		// cu_chunk.cu_type = "debris";
		QSETI(cu_chunk, fld::cu_type, 814387, QSTR(76038, "debris"));
		// cu_chunk.solid = cu_SOLID_NOT;
		QSETF(cu_chunk, fld::solid, 814389, 0.0f);
		// if (self.cu_cnt == 3 && cu_i % self.cu_cnt == 2)
		t0 = QI(E(G->self)->cu_cnt == 3.0f);
		if (t0)
		{
			t7 = qc::mod(cu_i, E(G->self)->cu_cnt) == 2.0f;
		}
		if (QF(t0) && t7)
		{
			// setmodel(cu_chunk, self.cu_model3);
			QBUILTIN(qb::setmodel, cu_chunk, QF(E(G->self)->map));
			// else if (self.cu_cnt >= 2 && cu_i % self.cu_cnt == 1)
		}
		else
		{
			t0 = QI(E(G->self)->cu_cnt >= 2.0f);
			if (t0)
			{
				t7 = qc::mod(cu_i, E(G->self)->cu_cnt) == 1.0f;
			}
			if (QF(t0) && t7)
			{
				// setmodel(cu_chunk, self.cu_model2);
				QBUILTIN(qb::setmodel, cu_chunk, QF(E(G->self)->wad));
				// else if (cu_i % self.cu_cnt == 0)
			}
			else
			{
				t0 = QI(qc::mod(cu_i, E(G->self)->cu_cnt) == 0.0f);
				if (t0)
				{
					// setmodel(cu_chunk, self.model);
					QBUILTIN(qb::setmodel, cu_chunk, QF(E(G->self)->model));
				}
				// setsize(cu_chunk, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
			}
		}
		QBUILTIN(qb::setsize, cu_chunk, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// cu_chunk.frame = self.frame;
		QSETF(cu_chunk, fld::frame, 814433, E(G->self)->frame);
		// cu_chunk.alpha = self.alpha;
		QSETF(cu_chunk, fld::alpha, 814436, E(G->self)->alpha);
		// cu_chunk.skin = self.skin;
		QSETF(cu_chunk, fld::skin, 814439, E(G->self)->skin);
		// cu_chunk.avelocity = cu_Vector(random(),random(),random()) * 400;
		t0 = QI(qbi::random());
		t7 = qbi::random();
		F(OFS_RETURN) = qbi::random();
		v0 = qc::cu_Vector(QF(t0), t7, F(OFS_RETURN)) * 400.0f;
		QSETV3(cu_chunk, fld::avelocity, 814451, v0);
		// cu_chunk.angles = cu_Vector(random(),random(),random()) * 120;
		t0 = QI(qbi::random());
		t7 = qbi::random();
		F(OFS_RETURN) = qbi::random();
		v0 = qc::cu_Vector(QF(t0), t7, F(OFS_RETURN)) * 120.0f;
		QSETV3(cu_chunk, fld::angles, 814463, v0);
		// cu_chunk.cu_lifetime_finished = time + 6 + random() * 6;
		t0 = QI(G->time + 6.0f);
		t7 = qbi::random() * 6.0f;
		t0 = QI(QF(t0) + t7);
		QSETF(cu_chunk, fld::cu_lifetime_finished, 814469, QF(t0));
		// }
		cu_i = cu_i + 1.0f;
	}
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_debris (0.5 0.5 0.5) (-8 -8 -8) (8 8 8)
emitter of chunks of debris

Keys
"count" number of chunks to emit, default 3
"delay" time to wait before first emit
"speed" speed of chunks
"mangle" override chunk direction, defaults to omni
"size" random location of chunks within bounds of this size

"model"	specify a different model for debris (use "model2" and "model3" for variety)
"frame"	will be copied to spawned chunks
"skin"	will be copied to spawned chunks
"alpha"	will be copied to spawned chunks
*/
// copper/cu_fx.qc:1191
void cu_target_debris ()
{
	QCPP_ENTERF(22757, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.speed = cu_zeroconvertdefault(self.speed, 128);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 128.0f);
	QSETF(G->self, fld::speed, 814481, F(OFS_RETURN));
	// self.count = cu_zeroconvertdefault(self.count, 3);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->count, 3.0f);
	QSETF(G->self, fld::count, 814486, F(OFS_RETURN));
	// self.use = cu_target_debris_use;
	QSETI(G->self, fld::use, 814488, G->cu_target_debris_use);
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault_saturate(E(G->self)->volume, 1.0f);
	QSETF(G->self, fld::volume, 814493, F(OFS_RETURN));
	// if (!self.distance)
	if (!QI(E(G->self)->distance))
	{
		// self.distance = 1;
		QSETF(G->self, fld::distance, 814497, 1.0f);
	}
	// if (self.mangle != cu_VEC_ORIGIN)
	if (qvne(E(G->self)->mangle, G->VEC_ORIGIN_))
	{
		// if (cu_is_angular(self.mangle))
		t0 = qc::cu_is_angular(E(G->self)->mangle) != 0.0f;
		if (QI(t0))
		{
			// makevectors(self.mangle);
			QBUILTIN(qb::makevectors, E(G->self)->mangle);
			// self.mangle = v_forward;
			QSETV3(G->self, fld::mangle, 814508, G->v_forward);
			// else
			// self.mangle = normalize(self.mangle);
		}
		else
		{
			QSETV(OFS_RETURN, qbi::normalize(E(G->self)->mangle));
			QSETV3(G->self, fld::mangle, 814513, QV(OFS_RETURN));
			// if (self.noise != cu_string_null)
		}
	}
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		// precache_sound(self.noise);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if (self.model != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->model, G->cu_string_null)))
	{
		// precache_model(self.model);
		QBUILTIN(qb::precache_model, QF(E(G->self)->model));
		// self.cu_cnt = 1;
		QSETF(G->self, fld::cu_cnt, 814525, 1.0f);
		// if (self.cu_model2 != cu_string_null)
		if (!QI(QCPP_SNE(E(G->self)->wad, G->cu_string_null))) goto s814574;
		// precache_model(self.cu_model2);
		QBUILTIN(qb::precache_model, QF(E(G->self)->wad));
		// self.cu_cnt = 2;
		QSETF(G->self, fld::cu_cnt, 814532, 2.0f);
		// if (self.cu_model3 != cu_string_null)
		if (!QI(QCPP_SNE(E(G->self)->map, G->cu_string_null))) goto s814574;
		// precache_model(self.cu_model3);
		QBUILTIN(qb::precache_model, QF(E(G->self)->map));
		// self.cu_cnt = 3;
		QSETF(G->self, fld::cu_cnt, 814539, 3.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// self.cu_cnt = 3;
	QSETF(G->self, fld::cu_cnt, 814542, 3.0f);
	// self.model = VR_ModelOr("progs/debris1.mdl", "progs/vr_rock1.mdl");
	I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76039, "progs/debris1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"));
	QSETI(G->self, fld::model, 814547, I(OFS_RETURN));
	// self.cu_model2 = VR_ModelOr("progs/debris2.mdl", "progs/vr_rock1.mdl");
	I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76040, "progs/debris2.mdl"), QSTR(53712, "progs/vr_rock1.mdl"));
	QSETI(G->self, fld::cu_model2, 814552, I(OFS_RETURN));
	// self.cu_model3 = VR_ModelOr("progs/debris3.mdl", "progs/vr_rock1.mdl");
	I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76041, "progs/debris3.mdl"), QSTR(53712, "progs/vr_rock1.mdl"));
	QSETI(G->self, fld::cu_model3, 814557, I(OFS_RETURN));
	// precache_model(VR_ModelOr("progs/debris1.mdl", "progs/vr_rock1.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76039, "progs/debris1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
	// precache_model(VR_ModelOr("progs/debris2.mdl", "progs/vr_rock1.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76040, "progs/debris2.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
	// precache_model(VR_ModelOr("progs/debris3.mdl", "progs/vr_rock1.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(76041, "progs/debris3.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
	// }
s814574:
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1263
void cu_target_fade_add (int cu_e)
{
	QCPP_ENTERF(22758, 2);
	int cu_fader;
	// if (self.enemy)
	if (E(G->self)->enemy)
	{
		// cu_fader = spawn();
		cu_fader = QBUILTINI(qb::spawn);
		// cu_fader.classname = "fader";
		QSETI(cu_fader, fld::classname, 814579, QSTR(76042, "fader"));
		// cu_fader.enemy = cu_e;
		QSETI(cu_fader, fld::enemy, 814581, cu_e);
		// cu_fader.chain = self.chain;
		QSETI(cu_fader, fld::chain, 814584, E(G->self)->chain);
		// self.chain = cu_fader;
		QSETI(G->self, fld::chain, 814586, cu_fader);
		// }
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_e;
	QSETI(G->self, fld::enemy, 814589, cu_e);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1284
void cu_target_fade_find ()
{
	QCPP_ENTERF(22759, 2);
	int cu_tf;
	// if (self.enemy) return;
	if (E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// entity cu_tf = world;
	cu_tf = G->world;
	// if (self.target != cu_string_null) do {
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// cu_tf = find(cu_tf, targetname, self.target);
		for (;;)
		{
			QCPP_LOOP(4);
			cu_tf = QBUILTINI(qb::find, cu_tf, fld::targetname, QF(E(G->self)->target));
			// if (!cu_tf) break;
			if (!cu_tf)
			{
				break;
			}
			// cu_target_fade_add(cu_tf);
			qc::cu_target_fade_add(cu_tf);
		}
		// } while (1);
	}
	// if (!(self.spawnflags & cu_SPAWN_ALT_TARG))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
	{
		// if (self.cu_target2 != cu_string_null) do {
		if (QI(QCPP_SNE(E(G->self)->cu_target2, G->cu_string_null)))
		{
			// cu_tf = find(cu_tf, targetname, self.cu_target2);
			for (;;)
			{
				QCPP_LOOP(4);
				cu_tf = QBUILTINI(qb::find, cu_tf, fld::targetname, QF(E(G->self)->cu_target2));
				// if (!cu_tf) break;
				if (!cu_tf)
				{
					break;
				}
				// cu_target_fade_add(cu_tf);
				qc::cu_target_fade_add(cu_tf);
			}
			// } while (1);
		}
		// if (self.cu_target3 != cu_string_null) do {
		if (QI(QCPP_SNE(E(G->self)->cu_target3, G->cu_string_null)))
		{
			// cu_tf = find(cu_tf, targetname, self.cu_target3);
			for (;;)
			{
				QCPP_LOOP(4);
				cu_tf = QBUILTINI(qb::find, cu_tf, fld::targetname, QF(E(G->self)->cu_target3));
				// if (!cu_tf) break;
				if (!cu_tf)
				{
					break;
				}
				// cu_target_fade_add(cu_tf);
				qc::cu_target_fade_add(cu_tf);
			}
			// } while (1);
		}
		// if (self.cu_target4 != cu_string_null) do {
		if (QI(QCPP_SNE(E(G->self)->cu_target4, G->cu_string_null)))
		{
			// cu_tf = find(cu_tf, targetname, self.cu_target4);
			for (;;)
			{
				QCPP_LOOP(4);
				cu_tf = QBUILTINI(qb::find, cu_tf, fld::targetname, QF(E(G->self)->cu_target4));
				// if (!cu_tf) break;
				if (!cu_tf)
				{
					// }
					QCPP_LEAVE(); return;
				}
				// cu_target_fade_add(cu_tf);
				qc::cu_target_fade_add(cu_tf);
			}
			// } while (1);
		}
		// }
	}
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1315
void cu_target_fade_cleanup ()
{
	QCPP_ENTERF(22760, 1);
	int cu_t, cu_ot;
	// entity cu_t = self.chain;
	cu_t = E(G->self)->chain;
	// while (cu_t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// cu_ot = cu_t;
		cu_ot = cu_t;
		// cu_t = cu_t.chain;
		cu_t = E(cu_t)->chain;
		// remove(cu_ot);
		QBUILTIN(qb::remove, cu_ot);
	}
	// }
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 814659, G->world);
	// self.chain = world;
	QSETI(G->self, fld::chain, 814661, G->world);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1329
void cu_target_fade_set (float cu_f)
{
	QCPP_ENTERF(22761, 4);
	int cu_t, cu_e, t0;
	// self.cu_strength = cu_f;
	QSETF(G->self, fld::cu_strength, 814664, cu_f);
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_f == 0) cu_f = -1;
	if (cu_f == 0.0f)
	{
		cu_f = -1.0f;
	}
	// entity cu_t = self;
	cu_t = G->self;
	// while (cu_t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_t) break;
		// cu_e = cu_t.enemy;
		cu_e = E(cu_t)->enemy;
		// cu_e.alpha = cu_f;
		QSETF(cu_e, fld::alpha, 814675, cu_f);
		// if ((cu_e.style || cu_e.cu_switchshadstyle))
		t0 = QI(E(cu_e)->style);
		if (QF(t0) || E(cu_e)->cu_switchshadstyle)
		{
			// if (cu_e.cu_alpha2)
			if (E(cu_e)->cu_alpha2 != 0.0f)
			{
				// cu_bmodel_lightstyle(cu_e, cu_zeroconvert(cu_e.cu_alpha2));
				F(OFS_RETURN) = qc::cu_zeroconvert(E(cu_e)->cu_alpha2);
				qc::cu_bmodel_lightstyle(cu_e, F(OFS_RETURN));
				// else if (cu_e.style)
			}
			else if (E(cu_e)->style != 0.0f)
			{
				// lightstyle(cu_e.style, cu_light_str(cu_f));
				I(OFS_RETURN) = qc::cu_light_str(cu_f);
				QBUILTIN(qb::lightstyle, E(cu_e)->style, F(OFS_RETURN));
			}
			// cu_t = cu_t.chain;
		}
		cu_t = E(cu_t)->chain;
	}
	// }
	// if (self.style)
	if (E(G->self)->style != 0.0f)
	{
		// lightstyle(self.style, cu_light_str(cu_f));
		I(OFS_RETURN) = qc::cu_light_str(cu_f);
		QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1354
void cu_target_fade_lerp (float cu_a_from, float cu_a_to, float cu_f)
{
	QCPP_ENTERF(22762, 2);
	float cu_blend;
	// if (cu_f >= 1)
	if (cu_f >= 1.0f)
	{
		// cu_blend = cu_a_to;
		cu_blend = cu_a_to;
		// else if (cu_f <= 0)
	}
	else if (cu_f <= 0.0f)
	{
		// cu_blend = cu_a_from;
		cu_blend = cu_a_from;
		// else
		// cu_blend = cu_lerp(cu_a_from, cu_a_to, cu_f);
	}
	else
	{
		cu_blend = qc::cu_lerp(cu_a_from, cu_a_to, cu_f);
		// cu_target_fade_set(cu_blend);
	}
	qc::cu_target_fade_set(cu_blend);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1370
void cu_target_fade_think ()
{
	QCPP_ENTERF(22763, 7);
	float cu_f, cu_n, cu_d;
	// cu_n = time - self.cu_TIME_START;
	cu_n = G->time - E(G->self)->cu_healthtime;
	// cu_d = self.cu_TIME_END - self.cu_TIME_START;
	cu_d = E(G->self)->cu_pain_finished - E(G->self)->cu_healthtime;
	// if (cu_d == 0)
	if (cu_d == 0.0f)
	{
		// cu_f = 1;
		cu_f = 1.0f;
		// else
		// cu_f = cu_n / cu_d;
	}
	else
	{
		cu_f = cu_n / cu_d;
		// cu_target_fade_lerp(self.cu_ALPHA_START, self.cu_ALPHA_END, cu_f);
	}
	qc::cu_target_fade_lerp(E(G->self)->health, E(G->self)->max_health, cu_f);
	// if (cu_f >= 1)
	if (cu_f >= 1.0f)
	{
		// self.cu_think1();
		QCALLD(E(G->self)->cu_think1);
		// }
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 814746, G->time + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1387
void cu_target_fade_to (float cu_a, float cu_tlen, int cu_endfn)
{
	QCPP_ENTERF(22764, 17);
	// self.cu_ALPHA_START = self.cu_strength;
	QSETF(G->self, fld::health, 814750, E(G->self)->cu_strength);
	// self.cu_ALPHA_END = cu_a;
	QSETF(G->self, fld::max_health, 814752, cu_a);
	// self.cu_TIME_START = time;
	QSETF(G->self, fld::cu_healthtime, 814754, G->time);
	// self.cu_TIME_END = time + cu_tlen;
	QSETF(G->self, fld::cu_pain_finished, 814757, G->time + cu_tlen);
	// self.think = cu_target_fade_think;
	QSETI(G->self, fld::think, 814759, G->cu_target_fade_think);
	// self.nextthink = time;
	QSETF(G->self, fld::nextthink, 814761, G->time);
	// self.cu_think1 = cu_endfn;
	QSETI(G->self, fld::cu_think1, 814763, cu_endfn);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1399
void cu_target_fade_time_done ()
{
	QCPP_ENTERF(22765, 3);
	// if (self.state)
	if (E(G->self)->state != 0.0f)
	{
		// if (self.noise2 != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
		{
			// sound (self, cu_CHAN_VOICE, self.noise2, self.volume, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
		}
		// else
		// if (self.noise4 != cu_string_null)
	}
	else if (QI(QCPP_SNE(E(G->self)->noise4, G->cu_string_null)))
	{
		// sound (self, cu_CHAN_VOICE, self.noise4, self.volume, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise4)), E(G->self)->volume, G->TRUE_);
	}
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 814789, G->time + 1.0f);
	// self.think = cu_target_fade_cleanup;
	QSETI(G->self, fld::think, 814791, G->cu_target_fade_cleanup);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1415
void cu_target_fade_time ()
{
	QCPP_ENTERF(22766, 3);
	float t0;
	// if (time < self.cu_attack_finished) return;
	if (G->time < E(G->self)->cu_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// cu_target_fade_find();
	qc::cu_target_fade_find();
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 814803, 1.0f);
		// cu_target_fade_set(self.alpha);
		qc::cu_target_fade_set(E(G->self)->alpha);
		// else
		// self.state = 1 - self.state;
	}
	else
	{
		QSETF(G->self, fld::state, 814810, 1.0f - E(G->self)->state);
		// if (self.state)
	}
	if (E(G->self)->state != 0.0f)
	{
		// if (self.noise != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
		{
			// sound(self, cu_CHAN_VOICE, self.noise, self.volume, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// cu_target_fade_to(self.cu_alpha2, self.delay + self.speed, cu_target_fade_time_done);
		qc::cu_target_fade_to(E(G->self)->cu_alpha2, E(G->self)->delay + E(G->self)->speed, G->cu_target_fade_time_done);
		// self.cu_attack_finished = time + self.delay + self.speed;
		t0 = (G->time + E(G->self)->delay) + E(G->self)->speed;
		QSETF(G->self, fld::cu_attack_finished, 814835, t0);
		// else
		// if (self.noise3 != cu_string_null)
	}
	else
	{
		if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
		{
			// sound(self, cu_CHAN_VOICE, self.noise3, self.volume, cu_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
		}
		// cu_target_fade_to(self.alpha, self.delay + self.speed2, cu_target_fade_time_done);
		qc::cu_target_fade_to(E(G->self)->alpha, E(G->self)->delay + E(G->self)->speed2, G->cu_target_fade_time_done);
		// self.cu_attack_finished = time + self.delay + self.speed2;
		t0 = (G->time + E(G->self)->delay) + E(G->self)->speed2;
		QSETF(G->self, fld::cu_attack_finished, 814858, t0);
		// if (self.delay > 0)
	}
	if (E(G->self)->delay > 0.0f)
	{
		// self.cu_TIME_START = time + self.delay;
		QSETF(G->self, fld::cu_healthtime, 814865, G->time + E(G->self)->delay);
		// self.nextthink = self.cu_TIME_START;
		QSETF(G->self, fld::nextthink, 814868, E(G->self)->cu_healthtime);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1455
void cu_target_fade_dist_done ()
{
	QCPP_ENTERF(22767, 6);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 814872, G->time + 1.0f);
	// self.think = cu_target_fade_cleanup;
	QSETI(G->self, fld::think, 814874, G->cu_target_fade_cleanup);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1461
void cu_target_fade_dist ()
{
	QCPP_ENTERF(22768, 3);
	float cu_dist, cu_f, t0;
	int t1;
	glm::vec3 cu_dir, v0;
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_attack_finished = time + self.speed;
	QSETF(G->self, fld::cu_attack_finished, 814883, G->time + E(G->self)->speed);
	// cu_target_fade_find();
	qc::cu_target_fade_find();
	// cu_dir = cu_vec_scale(cu_SUB_PlayerizeActivator().origin - self.origin, self.dest);
	v0 = E(qc::cu_SUB_PlayerizeActivator())->origin;
	cu_dir = qc::cu_vec_scale(v0 - E(G->self)->origin, E(G->self)->dest);
	// if (self.movedir)
	if (!qvnot(E(G->self)->movedir))
	{
		// cu_dist = cu_dir * self.movedir;
		cu_dist = qdot(cu_dir, E(G->self)->movedir);
		// if (self.spawnflags & 1)
		if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
		{
			// cu_dist = cu_max(0,cu_dist);
			cu_dist = qc::cu_max(0.0f, cu_dist);
			// else
			// cu_dist = fabs(cu_dist);
		}
		else
		{
			cu_dist = qbi::fabs(cu_dist);
			// else
			// cu_dist = vlen(cu_dir);
		}
	}
	else
	{
		cu_dist = qbi::vlen(cu_dir);
		// cu_f = (cu_dist - self.lip) / self.distance;
	}
	t1 = QI(E(G->self)->distance);
	cu_f = (cu_dist - E(G->self)->lip) / QF(t1);
	// if (cu_f > 1) // outside
	if (cu_f > 1.0f)
	{
		// cu_f = 1;
		cu_f = 1.0f;
		// if (self.state == 3 || self.state == 1)
		t0 = E(G->self)->state == 3.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->state == 1.0f);
		}
		if (t0 || QF(t1))
		{
			// self.state = 0;
			QSETF(G->self, fld::state, 814929, 0.0f);
			// if (self.noise4 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise4, self.volume, cu_ATTN_NORM);
			if (QI(QCPP_SNE(E(G->self)->noise4, G->cu_string_null)))
			{
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise4)), E(G->self)->volume, G->TRUE_);
			}
			// cu_SUB_UseTargetsAlt(cu_target4);
			qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
		}
		// else if (cu_f < 0) // center
	}
	else if (cu_f < 0.0f)
	{
		// cu_f = 0;
		cu_f = 0.0f;
		// if (self.state == 1)
		if (E(G->self)->state == 1.0f)
		{
			// self.state = 2;
			QSETF(G->self, fld::state, 814949, 2.0f);
			// if (self.noise2 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise2, self.volume, cu_ATTN_NORM);
			if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
			{
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
			}
			// cu_SUB_UseTargetsAlt(cu_target3);
			qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
		}
		// else // transition
		// if (self.state == 0)
	}
	else if (E(G->self)->state == 0.0f)
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 814966, 1.0f);
		// if (self.noise != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise, self.volume, cu_ATTN_NORM);
		if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// cu_SUB_UseTargetsAlt(cu_target2);
		qc::cu_SUB_UseTargetsAlt(fld::cu_target2);
		// else if (self.state == 2)
	}
	else if (E(G->self)->state == 2.0f)
	{
		// self.state = 3;
		QSETF(G->self, fld::state, 814983, 3.0f);
		// if (self.noise3 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise3, self.volume, cu_ATTN_NORM);
		if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
		}
		// cu_f = cu_lerp(self.alpha, self.cu_alpha2, 1 - cu_f);
	}
	cu_f = qc::cu_lerp(E(G->self)->alpha, E(G->self)->cu_alpha2, 1.0f - cu_f);
	// cu_target_fade_to(cu_f, self.speed, cu_target_fade_dist_done);
	qc::cu_target_fade_to(cu_f, E(G->self)->speed, G->cu_target_fade_dist_done);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1535
void cu_target_fade_hold_bottom ()
{
	QCPP_ENTERF(22769, 5);
	// self.state = cu_STATE_BOTTOM;
	QSETF(G->self, fld::state, 815005, G->TRUE_);
	// if (self.noise4 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise4, self.volume, cu_ATTN_NORM);
	if (QI(QCPP_SNE(E(G->self)->noise4, G->cu_string_null)))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise4)), E(G->self)->volume, G->TRUE_);
	}
	// cu_SUB_UseTargetsAlt(cu_target4);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target4);
	// self.think = cu_target_fade_cleanup;
	QSETI(G->self, fld::think, 815018, G->cu_target_fade_cleanup);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 815021, G->time + 1.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1544
void cu_target_fade_down ()
{
	QCPP_ENTERF(22770, 6);
	// self.state = cu_STATE_DOWN;
	QSETF(G->self, fld::state, 815024, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// cu_target_fade_to(self.alpha, self.speed2, cu_target_fade_hold_bottom);
	qc::cu_target_fade_to(E(G->self)->alpha, E(G->self)->speed2, G->cu_target_fade_hold_bottom);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1550
void cu_target_fade_hold_top ()
{
	QCPP_ENTERF(22771, 5);
	// self.state = cu_STATE_TOP;
	QSETF(G->self, fld::state, 815031, 0.0f);
	// if (self.noise2 != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise2, self.volume, cu_ATTN_NORM);
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	}
	// cu_SUB_UseTargetsAlt(cu_target3);
	qc::cu_SUB_UseTargetsAlt(fld::cu_target3);
	// self.nextthink = time + self.wait;
	QSETF(G->self, fld::nextthink, 815046, G->time + E(G->self)->wait);
	// self.think = cu_target_fade_down;
	QSETI(G->self, fld::think, 815048, G->cu_target_fade_down);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1560
void cu_target_fade_hold ()
{
	QCPP_ENTERF(22772, 3);
	float cu_t;
	// if (self.state == cu_STATE_BOTTOM)
	if (E(G->self)->state == G->TRUE_)
	{
		// cu_target_fade_find();
		qc::cu_target_fade_find();
		// self.state = cu_STATE_UP;
		QSETF(G->self, fld::state, 815055, G->VR_ATT_DAGGER_);
		// if (self.noise != cu_string_null) sound (self, cu_CHAN_VOICE, self.noise, self.volume, cu_ATTN_NORM);
		if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// cu_target_fade_to(self.cu_alpha2, self.speed, cu_target_fade_hold_top);
		qc::cu_target_fade_to(E(G->self)->cu_alpha2, E(G->self)->speed, G->cu_target_fade_hold_top);
		// cu_SUB_UseTargetsAlt(cu_target2);
		qc::cu_SUB_UseTargetsAlt(fld::cu_target2);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.state == cu_STATE_TOP)
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 815078, G->time + E(G->self)->wait);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.state == cu_STATE_DOWN)
	if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.state = cu_STATE_UP;
		QSETF(G->self, fld::state, 815084, G->VR_ATT_DAGGER_);
		// cu_t = (self.cu_TIME_END - time) / self.speed2;
		cu_t = (E(G->self)->cu_pain_finished - G->time) / E(G->self)->speed2;
		// cu_target_fade_to(self.cu_alpha2, cu_t * self.speed, cu_target_fade_hold_top);
		qc::cu_target_fade_to(E(G->self)->cu_alpha2, cu_t * E(G->self)->speed, G->cu_target_fade_hold_top);
		// }
		QCPP_LEAVE(); return;
	}
	// else if (self.state == cu_STATE_UP)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fx.qc:1591
void cu_target_fade_init ()
{
	QCPP_ENTERF(22773, 1);
	// cu_target_fade_find();
	qc::cu_target_fade_find();
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// dprint("\bERROR:\b target_fade has no targets\n");
		QBUILTIN(qb::dprint, QSTR(76043, "...... target_fade has no targets\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_target_fade_set(self.alpha);
	qc::cu_target_fade_set(E(G->self)->alpha);
	// self.think = cu_target_fade_cleanup;
	QSETI(G->self, fld::think, 815111, G->cu_target_fade_cleanup);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 815114, G->time + 1.0f);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED target_fade (.5 .5 .2) (-8 -8 -8) (8 8 8) ONE_WAY REVERSE BY_DISTANCE HOLD
Changes the alpha of its targets over time from 'alpha' to 'alpha2'. Triggering again will fade it back, unless ONE_WAY is set.
Set REVERSE to swap the values.

If this targets brushmodels with switchable shadows or lightstyles, the lighting will fade appropriately.

"alpha"		starting translucency. -1 for clear
"alpha2"	ending translucency. -1 for clear
"delay"		pause before beginning to blend
"speed"		time to spend blending, -1 for instant.
"speed2"	time to spend blending back, if different than "speed". -1 for instant.
"style"		fade this lightstyle directly
"noise"		sound to play on begin fade
"noise2"	sound to play on end fade
"noise3"	sound to play on begin reverse fade
"noise4"	sound to play on end reverse fade
"volume"	volume for sounds (default 1.0)

If BY_DISTANCE is checked, it will set alpha immediately based on how far the activator is from its origin. 
"distance"	max distance beyond which alpha will be set to 'alpha'
"lip"		min distance within which alpha will be set to 'alpha2'
"angle/angles"	constrain distance measurement to this axis (like a fogblend)
ONE_WAY in distance mode constrains motion along 'angle' to the positive direction, instead of symmetrically.
"dest"		alternate distance constraint (scale position by these three values)

If HOLD is checked, it will exhibit door-like behavior when triggered: triggering multiple times while fading is ignored, triggering while faded extends the wait, and triggering while fading back starts fading out again. If not triggered when faded out, it will wait for 'wait' seconds until returning.

Alt Target Pattern: in distance mode, target is fading object, target2 on begin fade (enter distance range), target3 on complete fade (enter lip range), target4 on exit distance range
*/
// copper/cu_fx.qc:1665
void cu_target_fade ()
{
	QCPP_ENTERF(22774, 1);
	float cu_ta, t0;
	int t1;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.state = 0;
	QSETF(G->self, fld::state, 815121, 0.0f);
	// self.alpha = cu_zeroconvertdefault(self.alpha, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->alpha, 1.0f);
	QSETF(G->self, fld::alpha, 815126, F(OFS_RETURN));
	// self.cu_alpha2 = cu_zeroconvert(self.cu_alpha2);
	F(OFS_RETURN) = qc::cu_zeroconvert(E(G->self)->cu_alpha2);
	QSETF(G->self, fld::cu_alpha2, 815130, F(OFS_RETURN));
	// self.volume = cu_zeroconvertdefault_saturate(self.volume, 1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault_saturate(E(G->self)->volume, 1.0f);
	QSETF(G->self, fld::volume, 815135, F(OFS_RETURN));
	// if (self.noise != cu_string_null) precache_sound(self.noise);
	if (QI(QCPP_SNE(E(G->self)->noise, G->cu_string_null)))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if (self.noise2 != cu_string_null) precache_sound(self.noise2);
	if (QI(QCPP_SNE(E(G->self)->noise2, G->cu_string_null)))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	}
	// if (self.noise3 != cu_string_null) precache_sound(self.noise3);
	if (QI(QCPP_SNE(E(G->self)->noise3, G->cu_string_null)))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	}
	// if (self.noise4 != cu_string_null) precache_sound(self.noise4);
	if (QI(QCPP_SNE(E(G->self)->noise4, G->cu_string_null)))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	}
	// if (self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_ta = self.alpha;
		cu_ta = E(G->self)->alpha;
		// self.alpha = self.cu_alpha2;
		QSETF(G->self, fld::alpha, 815163, E(G->self)->cu_alpha2);
		// self.cu_alpha2 = cu_ta;
		QSETF(G->self, fld::cu_alpha2, 815165, cu_ta);
		// self.spawnflags -= 2;
		QSETF(G->self, fld::spawnflags, 815169, E(G->self)->spawnflags - 2.0f);
	}
	// if ((self.spawnflags & 4) && self.distance > 0)
	t0 = (float)((int)E(G->self)->spawnflags & (int)4.0f);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->distance > 0.0f);
	}
	if (t0 && QF(t1))
	{
		// self.speed = cu_zeroconvertdefault(self.speed, 0.2);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 0.200000003f);
		QSETF(G->self, fld::speed, 815182, F(OFS_RETURN));
		// if (!self.dest) self.dest = '1 1 1';
		if (qvnot(E(G->self)->dest))
		{
			QSETV3(G->self, fld::dest, 815187, glm::vec3(1.0f, 1.0f, 1.0f));
		}
		// self.use = cu_target_fade_dist;
		QSETI(G->self, fld::use, 815189, G->cu_target_fade_dist);
		// self.distance -= self.lip;
		t0 = E(G->self)->distance - E(G->self)->lip;
		QSETF(G->self, fld::distance, 815194, t0);
		// if (self.angles)
		if (!qvnot(E(G->self)->angles))
		{
			// cu_SetMovedir();
			qc::cu_SetMovedir();
		}
		// else
		// self.speed = cu_zeroconvertdefault(self.speed, 1);
	}
	else
	{
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed, 1.0f);
		QSETF(G->self, fld::speed, 815204, F(OFS_RETURN));
		// self.speed2 = cu_zeroconvertdefault(self.speed2, self.speed);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->speed2, E(G->self)->speed);
		QSETF(G->self, fld::speed2, 815209, F(OFS_RETURN));
		// if (self.spawnflags & 8)
		if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
		{
			// self.use = cu_target_fade_hold;
			QSETI(G->self, fld::use, 815215, G->cu_target_fade_hold);
			// self.state = cu_STATE_BOTTOM;
			QSETF(G->self, fld::state, 815217, G->TRUE_);
			// self.wait = cu_zeroconvertdefault(self.wait, 3);
			F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->wait, 3.0f);
			QSETF(G->self, fld::wait, 815222, F(OFS_RETURN));
			// else
			// self.use = cu_target_fade_time;
		}
		else
		{
			QSETI(G->self, fld::use, 815225, G->cu_target_fade_time);
			// self.think = cu_target_fade_init;
		}
	}
	QSETI(G->self, fld::think, 815227, G->cu_target_fade_init);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 815230, G->time + 0.200000003f);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_gunshot ()
{
	float *const qg = qcvm->globals;
	qc::cu_gunshot (QV(OFS_PARM0));
	QCPP_DONEG();
}
void cu_fx_beam ()
{
	float *const qg = qcvm->globals;
	qc::cu_fx_beam (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void cu_s_explode1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_s_explode1 ();
	QCPP_DONEG();
}
void cu_s_explode2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_s_explode2 ();
	QCPP_DONEG();
}
void cu_s_explode3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_s_explode3 ();
	QCPP_DONEG();
}
void cu_s_explode4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_s_explode4 ();
	QCPP_DONEG();
}
void cu_s_explode5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_s_explode5 ();
	QCPP_DONEG();
}
void cu_s_explode6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_s_explode6 ();
	QCPP_DONEG();
}
void cu_BecomeBlast ()
{
	float *const qg = qcvm->globals;
	qc::cu_BecomeBlast (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_BecomeExplosion ()
{
	float *const qg = qcvm->globals;
	qc::cu_BecomeExplosion ();
	QCPP_DONEG();
}
void cu_BecomeTarExplosion ()
{
	float *const qg = qcvm->globals;
	qc::cu_BecomeTarExplosion ();
	QCPP_DONEG();
}
void cu_BecomeWeakExplosion ()
{
	float *const qg = qcvm->globals;
	qc::cu_BecomeWeakExplosion ();
	QCPP_DONEG();
}
void cu_fx_explode ()
{
	float *const qg = qcvm->globals;
	qc::cu_fx_explode ();
	QCPP_DONEG();
}
void cu_kaboom ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_kaboom (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void cu_fx_trail ()
{
	float *const qg = qcvm->globals;
	qc::cu_fx_trail (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void cu_fx_ring ()
{
	float *const qg = qcvm->globals;
	qc::cu_fx_ring (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void cu_particlefield_should_sleep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_particlefield_should_sleep ();
}
void cu_particlefield_dir ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_particlefield_dir (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_particlefield_sweep ()
{
	float *const qg = qcvm->globals;
	qc::cu_particlefield_sweep (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_particlefield_burst ()
{
	float *const qg = qcvm->globals;
	qc::cu_particlefield_burst (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_particlefield_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_particlefield_think ();
	QCPP_DONEG();
}
void cu_particlefield_get_spot ()
{
	float *const qg = qcvm->globals;
	qc::cu_particlefield_get_spot ();
	QCPP_DONEG();
}
void cu_particlefield_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_particlefield_use ();
	QCPP_DONEG();
}
void cu_misc_particlefield_box ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_particlefield_box ();
	QCPP_DONEG();
}
void cu_misc_particlefield ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_particlefield ();
	QCPP_DONEG();
}
void cu_screenshake_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_screenshake_go (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_screenshake_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_screenshake_think ();
	QCPP_DONEG();
}
void cu_screenshake_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_screenshake_use ();
	QCPP_DONEG();
}
void cu_target_screenshake ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_screenshake ();
	QCPP_DONEG();
}
void cu_screenshake_oneshot ()
{
	float *const qg = qcvm->globals;
	qc::cu_screenshake_oneshot (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void cu_target_explosion_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_explosion_go ();
	QCPP_DONEG();
}
void cu_target_explosion_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_explosion_use ();
	QCPP_DONEG();
}
void cu_target_explosion ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_explosion ();
	QCPP_DONEG();
}
void cu_target_telefog_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_telefog_use ();
	QCPP_DONEG();
}
void cu_target_telefog ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_telefog ();
	QCPP_DONEG();
}
void cu_bubble_split ()
{
	float *const qg = qcvm->globals;
	qc::cu_bubble_split ();
	QCPP_DONEG();
}
void cu_bubble_remove ()
{
	float *const qg = qcvm->globals;
	qc::cu_bubble_remove ();
	QCPP_DONEG();
}
void cu_bubble_bob ()
{
	float *const qg = qcvm->globals;
	qc::cu_bubble_bob ();
	QCPP_DONEG();
}
void cu_bubble_spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_bubble_spawn (QV(OFS_PARM0));
}
void cu_make_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::cu_make_bubbles ();
	QCPP_DONEG();
}
void cu_air_bubbles_make ()
{
	float *const qg = qcvm->globals;
	qc::cu_air_bubbles_make ();
	QCPP_DONEG();
}
void cu_air_bubbles_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_air_bubbles_think ();
	QCPP_DONEG();
}
void cu_air_bubbles_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_air_bubbles_use ();
	QCPP_DONEG();
}
void cu_air_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::cu_air_bubbles ();
	QCPP_DONEG();
}
void cu_target_debris_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_debris_use ();
	QCPP_DONEG();
}
void cu_target_debris ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_debris ();
	QCPP_DONEG();
}
void cu_target_fade_add ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_add (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_fade_find ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_find ();
	QCPP_DONEG();
}
void cu_target_fade_cleanup ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_cleanup ();
	QCPP_DONEG();
}
void cu_target_fade_set ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_set (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_target_fade_lerp ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_lerp (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void cu_target_fade_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_think ();
	QCPP_DONEG();
}
void cu_target_fade_to ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_to (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void cu_target_fade_time_done ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_time_done ();
	QCPP_DONEG();
}
void cu_target_fade_time ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_time ();
	QCPP_DONEG();
}
void cu_target_fade_dist_done ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_dist_done ();
	QCPP_DONEG();
}
void cu_target_fade_dist ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_dist ();
	QCPP_DONEG();
}
void cu_target_fade_hold_bottom ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_hold_bottom ();
	QCPP_DONEG();
}
void cu_target_fade_down ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_down ();
	QCPP_DONEG();
}
void cu_target_fade_hold_top ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_hold_top ();
	QCPP_DONEG();
}
void cu_target_fade_hold ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_hold ();
	QCPP_DONEG();
}
void cu_target_fade_init ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade_init ();
	QCPP_DONEG();
}
void cu_target_fade ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fade ();
	QCPP_DONEG();
}
} // namespace qct
