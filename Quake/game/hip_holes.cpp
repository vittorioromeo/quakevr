// hip_holes.cpp -- the game code of QuakeC's hip_holes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/weapons.h"
#include "gview/hip_holes.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if(!self.model)
	if (QCPP_SNOT (self->model))
	{
		// self.model = "progs/s_blood1.spr";
		self.set (&qfields::model, qstr::progs_s_blood1_spr);
	}
	// precache_model(self.model);
	bi::precache_model (self->model);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// if(self.angles == '0 -1 0')
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		// self.angles = '-90 0 0';
		self.set (&qfields::angles, glm::vec3 (-90.0f, 0.0f, 0.0f));
		// else if(self.angles == '0 -2 0')
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		// self.angles = '90 0 0';
		self.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
	}
	// makeforward(self.angles);
	bi::makeforward (self->angles);
	// setorigin(self, self.origin - (v_forward * 0.2));
	bi::setorigin (self, self->origin - (G->v_forward * 0.200000003f));
	// makestatic(self);
	bi::makestatic (self);
	// };
}

// hip_holes.qc:38
void InitBulletHoles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::InitBulletHoles);
	// precache_model("progs/s_bullet.spr");
	bi::precache_model (qstr::progs_s_bullet_spr);
	// bulletholes = nullentity;
	G->bulletholes = G->nullentity;
	// lastbullet = nullentity;
	G->lastbullet = G->nullentity;
	// numbulletholes = 0;
	G->numbulletholes = 0.0f;
	// lastbulletholeroll = 0;
	G->lastbulletholeroll = 0.0f;
	// };
}

// hip_holes.qc:48
void remove_bullethole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::remove_bullethole);
	int ent;
	// if(bulletholes == nullentity)
	if (G->bulletholes == G->nullentity)
	{
		// objerror("remove_bullethole: bulletholes == nullentity! ");
		bi::objerror (qstr::remove_bullethole_bulletholes_nullentity);
	}
	// ent = bulletholes;
	ent = G->bulletholes.ofs ();
	// if(ent.classname != "bullethole")
	if (QI (QCPP_SNE (E (ent)->classname, qstr::bullethole)))
	{
		// objerror("remove_bullethole: Tried to remove non-bullethole!");
		bi::objerror (qstr::remove_bullethole_tried_to_remove_non);
	}
	// bulletholes = bulletholes.lastvictim;
	G->bulletholes = E (G->bulletholes)->lastvictim;
	// remove(ent);
	bi::remove (Ent (ent));
	// if(lastbullet == ent)
	if (G->lastbullet.ofs () == ent)
	{
		// lastbullet = nullentity;
		G->lastbullet = G->nullentity;
	}
	// numbulletholes = numbulletholes - 1;
	G->numbulletholes = G->numbulletholes - 1.0f;
	// };
}

// hip_holes.qc:76
void placebullethole (Ent self, glm::vec3 pos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::placebullethole);
	float t3;
	int new_, t2;
	glm::vec3 norm;
	// new = spawn();
	new_ = bi::spawn ().ofs ();
	// new.owner = new;
	Ent (new_).set (&qfields::owner, Ent (new_));
	// new.movetype = MOVETYPE_NONE;
	Ent (new_).set (&qfields::movetype, 0.0f);
	// new.solid = SOLID_NOT;
	Ent (new_).set (&qfields::solid, 0.0f);
	// new.classname = "bullethole";
	Ent (new_).set (&qfields::classname, qstr::bullethole);
	// setmodel(new, "progs/s_bullet.spr");
	bi::setmodel (Ent (new_), qstr::progs_s_bullet_spr);
	// setsize(new, '0 0 0', '0 0 0');
	bi::setsize (Ent (new_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// norm = trace_plane_normal;
	norm = G->trace_plane_normal;
	// norm_x = 0 - norm_x;
	norm.x = 0.0f - norm.x;
	// norm_y = 0 - norm_y;
	norm.y = 0.0f - norm.y;
	// new.angles = vectoangles(norm);
	Ent (new_).set (&qfields::angles, bi::vectoangles (norm));
	// new.angles_z = lastbulletholeroll;
	QSETF (new_, fld::angles_z, 367176, G->lastbulletholeroll);
	// lastbulletholeroll = lastbulletholeroll + 35 + 15 * random();
	t2 = QI (G->lastbulletholeroll + 35.0f);
	t3 = 15.0f * qbi::random ();
	G->lastbulletholeroll = QF (t2) + t3;
	// if(lastbulletholeroll > 360)
	if (G->lastbulletholeroll > 360.0f)
	{
		// lastbulletholeroll = 0;
		G->lastbulletholeroll = 0.0f;
	}
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl (self->angles);
	// setorigin(new, pos - (v_forward * (0.03 + new.angles_z / 450)));
	bi::setorigin (Ent (new_), pos - (G->v_forward * (0.0299999993f + (E (new_)->angles.z / 450.0f))));
	// new.think = remove_bullethole;
	Ent (new_).set (&qfields::think, G->remove_bullethole);
	// new.nextthink = time + 250 + (150 * random());
	t2 = QI (G->time + 250.0f);
	t3 = 150.0f * qbi::random ();
	t2 = QI (QF (t2) + t3);
	Ent (new_).set (&qfields::nextthink, QF (t2));
	// numbulletholes = numbulletholes + 1;
	G->numbulletholes = G->numbulletholes + 1.0f;
	// if(numbulletholes > 64)
	if (G->numbulletholes > 64.0f)
	{
		// remove_bullethole();
		qc::remove_bullethole ();
	}
	// if(lastbullet != nullentity)
	if (G->lastbullet != G->nullentity)
	{
		// lastbullet.lastvictim = new;
		G->lastbullet.set (&qfields::lastvictim, Ent (new_));
		// else
		// bulletholes = new;
	}
	else
	{
		G->bulletholes = Ent (new_);
		// new.lastvictim = nullentity;
	}
	Ent (new_).set (&qfields::lastvictim, G->nullentity);
	// lastbullet = new;
	G->lastbullet = Ent (new_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void wallsprite ()
{
	float* const qg = qcvm->globals;
	qc::wallsprite (game::self ());
	QCPP_DONEG ();
}
void InitBulletHoles ()
{
	float* const qg = qcvm->globals;
	qc::InitBulletHoles ();
	QCPP_DONEG ();
}
void remove_bullethole ()
{
	float* const qg = qcvm->globals;
	qc::remove_bullethole ();
	QCPP_DONEG ();
}
void placebullethole ()
{
	float* const qg = qcvm->globals;
	qc::placebullethole (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
