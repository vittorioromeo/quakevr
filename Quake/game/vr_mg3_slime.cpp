// vr_mg3_slime.cpp -- the game code of QuakeC's vr_mg3_slime.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_slime.h"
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
constexpr int angles_y = 20;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Slime_Explode = 8790;
constexpr int MG3_Slime_StartCheck = 8791;
constexpr int MG3_Slime_BlobTouch = 8792;
constexpr int MG3_Slime_Blob = 8793;
constexpr int MG3_Slime_Split = 8794;
constexpr int monster_slime = 8795;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm progs_tarbaby_mdl {56450}; // "progs/tarbaby.mdl"
constexpr game::StrImm progs_v_spike_mdl {55604}; // "progs/v_spike.mdl"
constexpr game::StrImm slime_blob {63096}; // "slime_blob"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_slime.qc:35
void MG3_Slime_Explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_Explode);
	glm::vec3 v0, v1;
	// sound(self, CHAN_VOICE, "blob/death1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::blob_death1_wav, 1.0f, G->TRUE_);
	// self.origin = self.origin - 8 * normalize(self.velocity);
	v0 = self->origin;
	v1 = 8.0f * qbi::normalize (self->velocity);
	self.set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TAREXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (self);
	// };
}

// vr_mg3_slime.qc:46
void MG3_Slime_StartCheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_StartCheck);
	float t0;
	// if(!walkmove(0, 0))
	t0 = bi::walkmove (0.0f, 0.0f);
	if (!QI (t0))
	{
		// mg3_slime_stuck = mg3_slime_stuck + 1;
		G->mg3_slime_stuck = G->mg3_slime_stuck + 1.0f;
		// MG3_Slime_Explode();
		qc::MG3_Slime_Explode (self);
		// return;
		return;
	}
	// self.think = FoundTarget;
	self.set (&qfields::think, G->FoundTarget);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_UPDATESTAT);
	qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_ALL, STAT_TOTALMONSTERS);
	qc::WriteByte (to::everyone (), G->IID_EMPATHY_SHIELDS_);
	// WriteLong(MSG_ALL, total_monsters);
	qc::WriteLong (to::everyone (), G->total_monsters);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// mg3_slime_children = mg3_slime_children + 1;
	G->mg3_slime_children = G->mg3_slime_children + 1.0f;
	// };
}

// vr_mg3_slime.qc:64
void MG3_Slime_BlobTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_BlobTouch);
	int c, t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
		return;
	}
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// mg3_slime_hits = mg3_slime_hits + 1;
		G->mg3_slime_hits = G->mg3_slime_hits + 1.0f;
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_RadiusDamage(self, self, 120, world);
		qc::T_RadiusDamage (G->self, G->self, 120.0f, G->world);
		// MG3_Slime_Explode();
		qc::MG3_Slime_Explode (game::self ());
		// return;
		return;
	}
	// entity c = spawn();
	c = bi::spawn ().ofs ();
	// c.classname = "monster_tarbaby";
	Ent (c).set (&qfields::classname, qstr::monster_tarbaby);
	// c.angles_y = crandom() * 180;
	t0 = QI (qc::crandom () * 180.0f);
	QSETF (c, fld::angles_y, 405393, QF (t0));
	// c.health = 80;
	Ent (c).set (&qfields::health, 80.0f);
	// setorigin(c, self.origin + '0 0 25');
	bi::setorigin (Ent (c), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 25.0f));
	// c.mg3_slime = self.mg3_slime;
	Ent (c).set (&qfields::mg3_slime, E (G->self)->mg3_slime);
	// c.mg3_slimekin = TRUE;
	Ent (c).set (&qfields::mg3_slimekin, G->TRUE_);
	// c.enemy = self.enemy;
	Ent (c).set (&qfields::enemy, E (G->self)->enemy);
	// c.ideal_yaw = c.angles_y;
	Ent (c).set (&qfields::ideal_yaw, E (c)->angles.y);
	// c.yaw_speed = 20;
	Ent (c).set (&qfields::yaw_speed, 20.0f);
	// c.view_ofs = '0 0 25';
	Ent (c).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// c.flags = c.flags | FL_MONSTER;
	Ent (c).set (&qfields::flags, (float)((int)E (c)->flags | (int)G->FL_MONSTER_));
	// c.th_stand = tbaby_stand1;
	Ent (c).set (&qfields::th_stand, G->tbaby_stand1);
	// c.th_walk = tbaby_walk1;
	Ent (c).set (&qfields::th_walk, G->tbaby_walk1);
	// c.th_run = tbaby_run1;
	Ent (c).set (&qfields::th_run, G->tbaby_run1);
	// c.th_missile = tbaby_jump1;
	Ent (c).set (&qfields::th_missile, G->tbaby_jump1);
	// c.th_melee = tbaby_jump1;
	Ent (c).set (&qfields::th_melee, G->tbaby_jump1);
	// c.th_die = tbaby_die1;
	Ent (c).set (&qfields::th_die, G->tbaby_die1);
	// c.use = monster_use;
	Ent (c).set (&qfields::use, G->monster_use);
	// c.solid = SOLID_SLIDEBOX;
	Ent (c).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// c.movetype = MOVETYPE_STEP;
	Ent (c).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(c, "progs/tarbaby.mdl");
	bi::setmodel (Ent (c), qstr::progs_tarbaby_mdl);
	// setsize(c, '-12 -12 -24', '12 12 24'); // (Quake VR's spawn's box: monster_tarbaby)
	bi::setsize (Ent (c), glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	// c.pausetime = 99999999;
	Ent (c).set (&qfields::pausetime, 100000000.0f);
	// c.think = MG3_Slime_StartCheck;
	Ent (c).set (&qfields::think, G->MG3_Slime_StartCheck);
	// c.nextthink = time + 0.1;
	Ent (c).set (&qfields::nextthink, G->time + 0.100000001f);
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_slime.qc:107
void MG3_Slime_Blob (Ent self, float xOffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_Blob);
	int m;
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// m.classname = "slime_blob";
	Ent (m).set (&qfields::classname, qstr::slime_blob);
	// m.owner = self;
	Ent (m).set (&qfields::owner, self);
	// m.enemy = self.enemy;
	Ent (m).set (&qfields::enemy, self->enemy);
	// m.mg3_slime = self.mg3_slime;
	Ent (m).set (&qfields::mg3_slime, self->mg3_slime);
	// m.solid = SOLID_BBOX;
	Ent (m).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// m.movetype = MOVETYPE_BOUNCE;
	Ent (m).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// setmodel(m, "progs/v_spike.mdl");
	bi::setmodel (Ent (m), qstr::progs_v_spike_mdl);
	// setsize(m, '0 0 0', '0 0 0');
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(m, self.origin + '0 0 16');
	bi::setorigin (Ent (m), self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	// makevectors(self.angles + '0 1 0' * xOffset);
	bi::makevectors (self->angles + (glm::vec3 (0.0f, 1.0f, 0.0f) * xOffset));
	// m.velocity = v_forward * 200;
	Ent (m).set (&qfields::velocity, G->v_forward * 200.0f);
	// m.velocity_z = 200;
	QSETF (m, fld::velocity_z, 405491, 200.0f);
	// m.avelocity = '300 300 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// m.touch = MG3_Slime_BlobTouch;
	Ent (m).set (&qfields::touch, G->MG3_Slime_BlobTouch);
	// m.think = SUB_Remove;
	Ent (m).set (&qfields::think, G->SUB_Remove);
	// m.nextthink = time + 5;
	Ent (m).set (&qfields::nextthink, G->time + 5.0f);
	// mg3_slime_blobs = mg3_slime_blobs + 1;
	G->mg3_slime_blobs = G->mg3_slime_blobs + 1.0f;
	// };
}

// vr_mg3_slime.qc:130
void MG3_Slime_Split (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_Split);
	float offset, t0;
	// if(self.mg3_slime <= 0)
	if (self->mg3_slime <= 0.0f)
	{
		// return;
		return;
	}
	// self.mg3_slime = self.mg3_slime - 1;
	self.set (&qfields::mg3_slime, self->mg3_slime - 1.0f);
	// float offset = 180 + crandom() * 20;
	t0 = qc::crandom () * 20.0f;
	offset = 180.0f + t0;
	// if(random() > 0.7)
	t0 = qbi::random () > 0.699999988f;
	if (QI (t0))
	{
		// offset = 120 + crandom() * 20;
		t0 = qc::crandom () * 20.0f;
		offset = 120.0f + t0;
		// MG3_Slime_Blob(-offset);
		qc::MG3_Slime_Blob (self, 0.0f - offset);
	}
	// MG3_Slime_Blob(crandom() * 20);
	qc::MG3_Slime_Blob (self, qc::crandom () * 20.0f);
	// MG3_Slime_Blob(offset);
	qc::MG3_Slime_Blob (self, offset);
	// };
}

/*QUAKED monster_slime (1 0 0) (-16 -16 -24) (16 16 24) Ambush
Dawn of the Machine's slime: a spawn that, blowing up, throws two or three blobs that become spawns where they land, which do the same once more (two generations). A blob landing on something alive blows up instead.
*/
// vr_mg3_slime.qc:148
void monster_slime (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_slime);
	// precache_model("progs/v_spike.mdl");
	bi::precache_model (qstr::progs_v_spike_mdl);
	// self.mg3_slime = 2;
	self.set (&qfields::mg3_slime, 2.0f);
	// self.mg3_slimekin = TRUE;
	self.set (&qfields::mg3_slimekin, G->TRUE_);
	// self.classname = "monster_tarbaby";
	self.set (&qfields::classname, qstr::monster_tarbaby);
	// monster_tarbaby();
	qc::monster_tarbaby (self);
	// if(self.model == "")
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// return; // (removed: not in this game)
		return;
	}
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// self.health = 80;
	self.set (&qfields::health, 80.0f);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Slime_Explode ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Slime_Explode (game::self ());
	QCPP_DONEG ();
}
void MG3_Slime_StartCheck ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Slime_StartCheck (game::self ());
	QCPP_DONEG ();
}
void MG3_Slime_BlobTouch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Slime_BlobTouch ();
	QCPP_DONEG ();
}
void MG3_Slime_Blob ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Slime_Blob (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_Slime_Split ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Slime_Split (game::self ());
	QCPP_DONEG ();
}
void monster_slime ()
{
	float* const qg = qcvm->globals;
	qc::monster_slime (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
