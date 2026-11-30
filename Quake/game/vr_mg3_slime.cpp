// vr_mg3_slime.cpp -- the game code of QuakeC's vr_mg3_slime.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin = 10;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int takedamage = 59;
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int mg3_slime = 707;
constexpr int mg3_slimekin = 708;
constexpr int enemy = 75;
constexpr int ideal_yaw = 85;
constexpr int yaw_speed = 86;
constexpr int view_ofs = 62;
constexpr int flags = 76;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_melee = 466;
constexpr int th_die = 468;
constexpr int use = 43;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int pausetime = 515;
constexpr int owner = 95;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
constexpr int touch = 42;
constexpr int skin = 31;
constexpr int th_pain = 467;
} // namespace fld
namespace qb
{
constexpr int WriteVec3 = 273;
constexpr int walkmove = 29;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_slime.qc:35
void MG3_Slime_Explode ()
{
	QCPP_ENTERF(8790, 6);
	glm::vec3 v0, v1;
	// sound(self, CHAN_VOICE, "blob/death1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62050, "blob/death1.wav"), 1.0f, G->TRUE_);
	// self.origin = self.origin - 8 * normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 405329, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TAREXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_slime.qc:46
void MG3_Slime_StartCheck ()
{
	QCPP_ENTERF(8791, 3);
	float t0;
	// if(!walkmove(0, 0))
	t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
	if (!QI(t0))
	{
		// mg3_slime_stuck = mg3_slime_stuck + 1;
		G->mg3_slime_stuck = G->mg3_slime_stuck + 1.0f;
		// MG3_Slime_Explode();
		qc::MG3_Slime_Explode();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = FoundTarget;
	QSETI(G->self, fld::think, 405350, G->FoundTarget);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 405353, G->time + 0.100000001f);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_UPDATESTAT);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_ALL, STAT_TOTALMONSTERS);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_EMPATHY_SHIELDS_);
	// WriteLong(MSG_ALL, total_monsters);
	qc::WriteLong(G->VR_ATT_DAGGER_, G->total_monsters);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 405365, G->VR_ATT_DAGGER_);
	// mg3_slime_children = mg3_slime_children + 1;
	G->mg3_slime_children = G->mg3_slime_children + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_slime.qc:64
void MG3_Slime_BlobTouch ()
{
	QCPP_ENTERF(8792, 3);
	int c, t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// mg3_slime_hits = mg3_slime_hits + 1;
		G->mg3_slime_hits = G->mg3_slime_hits + 1.0f;
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_RadiusDamage(self, self, 120, world);
		qc::T_RadiusDamage(G->self, G->self, 120.0f, G->world);
		// MG3_Slime_Explode();
		qc::MG3_Slime_Explode();
		// return;
		QCPP_LEAVE(); return;
	}
	// entity c = spawn();
	c = QBUILTINI(qb::spawn);
	// c.classname = "monster_tarbaby";
	QSETI(c, fld::classname, 405389, QSTR(53521, "monster_tarbaby"));
	// c.angles_y = crandom() * 180;
	t0 = QI(qc::crandom() * 180.0f);
	QSETF(c, fld::angles_y, 405393, QF(t0));
	// c.health = 80;
	QSETF(c, fld::health, 405395, 80.0f);
	// setorigin(c, self.origin + '0 0 25');
	QBUILTIN(qb::setorigin, c, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 25.0f));
	// c.mg3_slime = self.mg3_slime;
	QSETF(c, fld::mg3_slime, 405403, E(G->self)->mg3_slime);
	// c.mg3_slimekin = TRUE;
	QSETF(c, fld::mg3_slimekin, 405405, G->TRUE_);
	// c.enemy = self.enemy;
	QSETI(c, fld::enemy, 405408, E(G->self)->enemy);
	// c.ideal_yaw = c.angles_y;
	QSETF(c, fld::ideal_yaw, 405411, E(c)->angles.y);
	// c.yaw_speed = 20;
	QSETF(c, fld::yaw_speed, 405413, 20.0f);
	// c.view_ofs = '0 0 25';
	QSETV3(c, fld::view_ofs, 405415, glm::vec3(0.0f, 0.0f, 25.0f));
	// c.flags = c.flags | FL_MONSTER;
	QSETF(c, fld::flags, 405419, (float)((int)E(c)->flags | (int)G->FL_MONSTER_));
	// c.th_stand = tbaby_stand1;
	QSETI(c, fld::th_stand, 405421, G->tbaby_stand1);
	// c.th_walk = tbaby_walk1;
	QSETI(c, fld::th_walk, 405423, G->tbaby_walk1);
	// c.th_run = tbaby_run1;
	QSETI(c, fld::th_run, 405425, G->tbaby_run1);
	// c.th_missile = tbaby_jump1;
	QSETI(c, fld::th_missile, 405427, G->tbaby_jump1);
	// c.th_melee = tbaby_jump1;
	QSETI(c, fld::th_melee, 405429, G->tbaby_jump1);
	// c.th_die = tbaby_die1;
	QSETI(c, fld::th_die, 405431, G->tbaby_die1);
	// c.use = monster_use;
	QSETI(c, fld::use, 405433, G->monster_use);
	// c.solid = SOLID_SLIDEBOX;
	QSETF(c, fld::solid, 405435, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// c.movetype = MOVETYPE_STEP;
	QSETF(c, fld::movetype, 405437, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(c, "progs/tarbaby.mdl");
	QBUILTIN(qb::setmodel, c, QSTR(56450, "progs/tarbaby.mdl"));
	// setsize(c, '-12 -12 -24', '12 12 24'); // (Quake VR's spawn's box: monster_tarbaby)
	QBUILTIN(qb::setsize, c, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 24.0f));
	// c.pausetime = 99999999;
	QSETF(c, fld::pausetime, 405446, 100000000.0f);
	// c.think = MG3_Slime_StartCheck;
	QSETI(c, fld::think, 405448, G->MG3_Slime_StartCheck);
	// c.nextthink = time + 0.1;
	QSETF(c, fld::nextthink, 405451, G->time + 0.100000001f);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_slime.qc:107
void MG3_Slime_Blob (float xOffset)
{
	QCPP_ENTERF(8793, 1);
	int m;
	// entity m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = "slime_blob";
	QSETI(m, fld::classname, 405458, QSTR(63096, "slime_blob"));
	// m.owner = self;
	QSETI(m, fld::owner, 405460, G->self);
	// m.enemy = self.enemy;
	QSETI(m, fld::enemy, 405463, E(G->self)->enemy);
	// m.mg3_slime = self.mg3_slime;
	QSETF(m, fld::mg3_slime, 405466, E(G->self)->mg3_slime);
	// m.solid = SOLID_BBOX;
	QSETF(m, fld::solid, 405468, G->VR_ATT_DAGGER_);
	// m.movetype = MOVETYPE_BOUNCE;
	QSETF(m, fld::movetype, 405470, G->MOVETYPE_BOUNCE_);
	// setmodel(m, "progs/v_spike.mdl");
	QBUILTIN(qb::setmodel, m, QSTR(55604, "progs/v_spike.mdl"));
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(m, self.origin + '0 0 16');
	QBUILTIN(qb::setorigin, m, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f));
	// makevectors(self.angles + '0 1 0' * xOffset);
	QBUILTIN(qb::makevectors, E(G->self)->angles + (glm::vec3(0.0f, 1.0f, 0.0f) * xOffset));
	// m.velocity = v_forward * 200;
	QSETV3(m, fld::velocity, 405489, G->v_forward * 200.0f);
	// m.velocity_z = 200;
	QSETF(m, fld::velocity_z, 405491, 200.0f);
	// m.avelocity = '300 300 300';
	QSETV3(m, fld::avelocity, 405493, glm::vec3(300.0f, 300.0f, 300.0f));
	// m.touch = MG3_Slime_BlobTouch;
	QSETI(m, fld::touch, 405495, G->MG3_Slime_BlobTouch);
	// m.think = SUB_Remove;
	QSETI(m, fld::think, 405497, G->SUB_Remove);
	// m.nextthink = time + 5;
	QSETF(m, fld::nextthink, 405500, G->time + 5.0f);
	// mg3_slime_blobs = mg3_slime_blobs + 1;
	G->mg3_slime_blobs = G->mg3_slime_blobs + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_slime.qc:130
void MG3_Slime_Split ()
{
	QCPP_ENTERF(8794, 3);
	float offset, t0;
	// if(self.mg3_slime <= 0)
	if (E(G->self)->mg3_slime <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.mg3_slime = self.mg3_slime - 1;
	QSETF(G->self, fld::mg3_slime, 405510, E(G->self)->mg3_slime - 1.0f);
	// float offset = 180 + crandom() * 20;
	t0 = qc::crandom() * 20.0f;
	offset = 180.0f + t0;
	// if(random() > 0.7)
	t0 = qbi::random() > 0.699999988f;
	if (QI(t0))
	{
		// offset = 120 + crandom() * 20;
		t0 = qc::crandom() * 20.0f;
		offset = 120.0f + t0;
		// MG3_Slime_Blob(-offset);
		qc::MG3_Slime_Blob(0.0f - offset);
	}
	// MG3_Slime_Blob(crandom() * 20);
	qc::MG3_Slime_Blob(qc::crandom() * 20.0f);
	// MG3_Slime_Blob(offset);
	qc::MG3_Slime_Blob(offset);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_slime (1 0 0) (-16 -16 -24) (16 16 24) Ambush
Dawn of the Machine's slime: a spawn that, blowing up, throws two or three blobs that become spawns where they land, which do the same once more (two generations). A blob landing on something alive blows up instead.
*/
// vr_mg3_slime.qc:148
void monster_slime ()
{
	QCPP_ENTERF(8795, 2);
	// precache_model("progs/v_spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(55604, "progs/v_spike.mdl"));
	// self.mg3_slime = 2;
	QSETF(G->self, fld::mg3_slime, 405531, 2.0f);
	// self.mg3_slimekin = TRUE;
	QSETF(G->self, fld::mg3_slimekin, 405533, G->TRUE_);
	// self.classname = "monster_tarbaby";
	QSETI(G->self, fld::classname, 405535, QSTR(53521, "monster_tarbaby"));
	// monster_tarbaby();
	qc::monster_tarbaby();
	// if(self.model == "")
	if (QCPP_SEQ(E(G->self)->model, QSTR(53425, "")))
	{
		// return; // (removed: not in this game)
		QCPP_LEAVE(); return;
	}
	// self.skin = 0;
	QSETF(G->self, fld::skin, 405542, 0.0f);
	// self.health = 80;
	QSETF(G->self, fld::health, 405544, 80.0f);
	// self.th_pain = SUB_NullPain;
	QSETI(G->self, fld::th_pain, 405546, G->SUB_NullPain);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Slime_Explode ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Slime_Explode ();
	QCPP_DONEG();
}
void MG3_Slime_StartCheck ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Slime_StartCheck ();
	QCPP_DONEG();
}
void MG3_Slime_BlobTouch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Slime_BlobTouch ();
	QCPP_DONEG();
}
void MG3_Slime_Blob ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Slime_Blob (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Slime_Split ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Slime_Split ();
	QCPP_DONEG();
}
void monster_slime ()
{
	float *const qg = qcvm->globals;
	qc::monster_slime ();
	QCPP_DONEG();
}
} // namespace qct
