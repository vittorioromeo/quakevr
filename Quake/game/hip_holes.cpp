// hip_holes.cpp -- the game code of QuakeC's hip_holes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/weapons.h"
#include "gview/hip_holes.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"

namespace
{
namespace fld
{
constexpr int angles_z = 21;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int wallsprite = 6516;
constexpr int InitBulletHoles = 6517;
constexpr int remove_bullethole = 6518;
constexpr int placebullethole = 6519;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bullethole {62105}; // "bullethole"
constexpr game::StrImm progs_s_blood1_spr {62099}; // "progs/s_blood1.spr"
constexpr game::StrImm progs_s_bullet_spr {62103}; // "progs/s_bullet.spr"
constexpr game::StrImm remove_bullethole_bulletholes_nullentity {62104}; // "remove_bullethole: bulletholes == nullentity! "
constexpr game::StrImm remove_bullethole_tried_to_remove_non {62106}; // "remove_bullethole: Tried to remove non-bullethole!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

/*QUAKED wallsprite (0 1 0) (-8 -8 -8) (8 8 8)
Places a sprite on a wall.  Angles should be opposite of face.

"model" sprite to place on wall.  Default is "progs/s_blood1.spr".
*/
// hip_holes.qc:14
void wallsprite (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wallsprite);
	if (QCPP_SNOT (self->model))
	{
		self.set (&qfields::model, qstr::progs_s_blood1_spr);
	}
	bi::precache_model (self->model);
	bi::setmodel (self, self->model);
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (-90.0f, 0.0f, 0.0f));
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
	}
	bi::makeforward (self->angles);
	bi::setorigin (self, self->origin - (G->v_forward * 0.200000003f));
	bi::makestatic (self);
}

// hip_holes.qc:38
void InitBulletHoles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::InitBulletHoles);
	bi::precache_model (qstr::progs_s_bullet_spr);
	G->bulletholes = G->nullentity;
	G->lastbullet = G->nullentity;
	G->numbulletholes = 0.0f;
	G->lastbulletholeroll = 0.0f;
}

// hip_holes.qc:48
void remove_bullethole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::remove_bullethole);
	if (G->bulletholes == G->nullentity)
	{
		bi::objerror (qstr::remove_bullethole_bulletholes_nullentity);
	}
	int ent = G->bulletholes.ofs ();
	if (QI (QCPP_SNE (E (ent)->classname, qstr::bullethole)))
	{
		bi::objerror (qstr::remove_bullethole_tried_to_remove_non);
	}
	G->bulletholes = E (G->bulletholes)->lastvictim;
	bi::remove (Ent (ent));
	if (G->lastbullet.ofs () == ent)
	{
		G->lastbullet = G->nullentity;
	}
	G->numbulletholes = G->numbulletholes - 1.0f;
}

// hip_holes.qc:76
void placebullethole (Ent self, glm::vec3 pos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::placebullethole);
	int new_ = bi::spawn ().ofs ();
	Ent (new_).set (&qfields::owner, Ent (new_));
	Ent (new_).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (new_).set (&qfields::solid, qk::SOLID_NOT);
	Ent (new_).set (&qfields::classname, qstr::bullethole);
	bi::setmodel (Ent (new_), qstr::progs_s_bullet_spr);
	bi::setsize (Ent (new_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	glm::vec3 norm = G->trace_plane_normal;
	norm.x = 0.0f - norm.x;
	norm.y = 0.0f - norm.y;
	Ent (new_).set (&qfields::angles, bi::vectoangles (norm));
	QSETF (new_, fld::angles_z, 367176, G->lastbulletholeroll);
	G->lastbulletholeroll = (G->lastbulletholeroll + 35.0f) + (15.0f * qbi::random ());
	if (G->lastbulletholeroll > 360.0f)
	{
		G->lastbulletholeroll = 0.0f;
	}
	qc::makeforward_mdl (self->angles);
	bi::setorigin (Ent (new_), pos - (G->v_forward * (0.0299999993f + (E (new_)->angles.z / 450.0f))));
	Ent (new_).set (&qfields::think, game::Fn (fnum::remove_bullethole));
	Ent (new_).set (&qfields::nextthink, (G->time + 250.0f) + (150.0f * qbi::random ()));
	G->numbulletholes = G->numbulletholes + 1.0f;
	if (G->numbulletholes > 64.0f)
	{
		qc::remove_bullethole ();
	}
	if (G->lastbullet != G->nullentity)
	{
		G->lastbullet.set (&qfields::lastvictim, Ent (new_));
	}
	else
	{
		G->bulletholes = Ent (new_);
	}
	Ent (new_).set (&qfields::lastvictim, G->nullentity);
	G->lastbullet = Ent (new_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
