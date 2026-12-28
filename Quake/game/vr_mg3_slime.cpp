// vr_mg3_slime.cpp -- the game code of QuakeC's vr_mg3_slime.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int angles_y = 20;
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Slime_Explode = 8790;
constexpr int MG3_Slime_StartCheck = 8791;
constexpr int MG3_Slime_BlobTouch = 8792;
constexpr int MG3_Slime_Blob = 8793;
constexpr int MG3_Slime_Split = 8794;
constexpr int monster_slime = 8795;
constexpr int FoundTarget = 629;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
constexpr int monster_use = 2451;
constexpr int tbaby_walk1 = 6115;
constexpr int tbaby_run1 = 6140;
constexpr int tbaby_jump1 = 6170;
constexpr int tbaby_die1 = 6176;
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
	qc::sound (self, qk::CHAN_VOICE, qstr::blob_death1_wav, 1.0f, qk::ATTN_NORM);
	glm::vec3 v0 = self->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (self->velocity);
	self.set (&qfields::origin, v0 - v1);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TAREXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), self->origin);
	qc::BecomeExplosion (self);
}

// vr_mg3_slime.qc:46
void MG3_Slime_StartCheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_StartCheck);
	if (!QI (bi::walkmove (0.0f, 0.0f)))
	{
		G->mg3_slime_stuck = G->mg3_slime_stuck + 1.0f;
		qc::MG3_Slime_Explode (self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::FoundTarget));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	G->total_monsters = G->total_monsters + 1.0f;
	qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
	qc::WriteByte (to::everyone (), qk::STAT_TOTALMONSTERS);
	qc::WriteLong (to::everyone (), G->total_monsters);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	G->mg3_slime_children = G->mg3_slime_children + 1.0f;
}

// vr_mg3_slime.qc:64
void MG3_Slime_BlobTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_BlobTouch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (E (G->other)->health != 0.0f)
	{
		G->mg3_slime_hits = G->mg3_slime_hits + 1.0f;
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		qc::T_RadiusDamage (G->self, G->self, 120.0f, G->world);
		qc::MG3_Slime_Explode (game::self ());
		return;
	}
	int c = bi::spawn ().ofs ();
	Ent (c).set (&qfields::classname, qstr::monster_tarbaby);
	QSETF (c, fld::angles_y, 405393, qc::crandom () * 180.0f);
	Ent (c).set (&qfields::health, 80.0f);
	bi::setorigin (Ent (c), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 25.0f));
	Ent (c).set (&qfields::mg3_slime, E (G->self)->mg3_slime);
	Ent (c).set (&qfields::mg3_slimekin, 1.0f);
	Ent (c).set (&qfields::enemy, E (G->self)->enemy);
	Ent (c).set (&qfields::ideal_yaw, E (c)->angles.y);
	Ent (c).set (&qfields::yaw_speed, 20.0f);
	Ent (c).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	Ent (c).set (&qfields::flags, (float)((int)E (c)->flags | (int)qk::FL_MONSTER));
	Ent (c).set (&qfields::th_stand, G->tbaby_stand1);
	Ent (c).set (&qfields::th_walk, game::Fn (fnum::tbaby_walk1));
	Ent (c).set (&qfields::th_run, game::Fn (fnum::tbaby_run1));
	Ent (c).set (&qfields::th_missile, game::Fn (fnum::tbaby_jump1));
	Ent (c).set (&qfields::th_melee, game::Fn (fnum::tbaby_jump1));
	Ent (c).set (&qfields::th_die, game::Fn (fnum::tbaby_die1));
	Ent (c).set (&qfields::use, game::Fn (fnum::monster_use));
	Ent (c).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (c).set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (Ent (c), qstr::progs_tarbaby_mdl);
	// (Quake VR's spawn's box: monster_tarbaby)
	bi::setsize (Ent (c), glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	Ent (c).set (&qfields::pausetime, 100000000.0f);
	Ent (c).set (&qfields::think, game::Fn (fnum::MG3_Slime_StartCheck));
	Ent (c).set (&qfields::nextthink, G->time + 0.100000001f);
	bi::remove (G->self);
}

// vr_mg3_slime.qc:107
void MG3_Slime_Blob (Ent self, float xOffset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_Blob);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, qstr::slime_blob);
	Ent (m).set (&qfields::owner, self);
	Ent (m).set (&qfields::enemy, self->enemy);
	Ent (m).set (&qfields::mg3_slime, self->mg3_slime);
	Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (m).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	bi::setmodel (Ent (m), qstr::progs_v_spike_mdl);
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (m), self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	bi::makevectors (self->angles + (glm::vec3 (0.0f, 1.0f, 0.0f) * xOffset));
	Ent (m).set (&qfields::velocity, G->v_forward * 200.0f);
	QSETF (m, fld::velocity_z, 405491, 200.0f);
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (m).set (&qfields::touch, game::Fn (fnum::MG3_Slime_BlobTouch));
	Ent (m).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (m).set (&qfields::nextthink, G->time + 5.0f);
	G->mg3_slime_blobs = G->mg3_slime_blobs + 1.0f;
}

// vr_mg3_slime.qc:130
void MG3_Slime_Split (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Slime_Split);
	if (self->mg3_slime <= 0.0f)
	{
		return;
	}
	self.set (&qfields::mg3_slime, self->mg3_slime - 1.0f);
	float offset = 180.0f + (qc::crandom () * 20.0f);
	if (qbi::random () > 0.699999988f)
	{
		offset = 120.0f + (qc::crandom () * 20.0f);
		qc::MG3_Slime_Blob (self, 0.0f - offset);
	}
	qc::MG3_Slime_Blob (self, qc::crandom () * 20.0f);
	qc::MG3_Slime_Blob (self, offset);
}

/*QUAKED monster_slime (1 0 0) (-16 -16 -24) (16 16 24) Ambush
Dawn of the Machine's slime: a spawn that, blowing up, throws two or three blobs that become spawns where they land, which do the same once more (two generations). A blob landing on something alive blows up instead.
*/
// vr_mg3_slime.qc:148
void monster_slime (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_slime);
	bi::precache_model (qstr::progs_v_spike_mdl);
	self.set (&qfields::mg3_slime, 2.0f);
	self.set (&qfields::mg3_slimekin, 1.0f);
	self.set (&qfields::classname, qstr::monster_tarbaby);
	qc::monster_tarbaby (self);
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// (removed: not in this game)
		return;
	}
	self.set (&qfields::skin, 0.0f);
	self.set (&qfields::health, 80.0f);
	self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
