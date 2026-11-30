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
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int makeforward = 200;
constexpr int setorigin = 3;
constexpr int makestatic = 47;
constexpr int objerror = 10;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int vectoangles = 44;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int wallsprite = 6516;
constexpr int InitBulletHoles = 6517;
constexpr int remove_bullethole = 6518;
constexpr int placebullethole = 6519;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

/*QUAKED wallsprite (0 1 0) (-8 -8 -8) (8 8 8)
Places a sprite on a wall.  Angles should be opposite of face.

"model" sprite to place on wall.  Default is "progs/s_blood1.spr".
*/
// hip_holes.qc:14
void wallsprite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::wallsprite, 3);
	const Ent self = game::self ();
	// if(!self.model)
	if (QCPP_SNOT(self->model))
	{
		// self.model = "progs/s_blood1.spr";
		self.set (&qfields::model, game::Str (QSTR(62099, "progs/s_blood1.spr")));
	}
	// precache_model(self.model);
	QBUILTIN(qb::precache_model, self->model.bits ());
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(self.angles == '0 -1 0')
	if (qveq(self->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		// self.angles = '-90 0 0';
		self.set (&qfields::angles, glm::vec3(-90.0f, 0.0f, 0.0f));
		// else if(self.angles == '0 -2 0')
	}
	else if (qveq(self->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		// self.angles = '90 0 0';
		self.set (&qfields::angles, glm::vec3(90.0f, 0.0f, 0.0f));
	}
	// makeforward(self.angles);
	QBUILTIN(qb::makeforward, self->angles);
	// setorigin(self, self.origin - (v_forward * 0.2));
	QBUILTIN(qb::setorigin, G->self, self->origin - (G->v_forward * 0.200000003f));
	// makestatic(self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

// hip_holes.qc:38
void InitBulletHoles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::InitBulletHoles, 2);
	// precache_model("progs/s_bullet.spr");
	I(OFS_PARM0) = QSTR(62103, "progs/s_bullet.spr");
	QCPP_BUILTIN(367128, 1, 19); // precache_model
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
	const FnFrame frame (fnum::remove_bullethole, 2);
	int ent;
	// if(bulletholes == nullentity)
	if (G->bulletholes == G->nullentity)
	{
		// objerror("remove_bullethole: bulletholes == nullentity! ");
		QBUILTIN(qb::objerror, QSTR(62104, "remove_bullethole: bulletholes == nullentity! "));
	}
	// ent = bulletholes;
	ent = G->bulletholes.ofs ();
	// if(ent.classname != "bullethole")
	if (QI(QCPP_SNE(E(ent)->classname, QSTR(62105, "bullethole"))))
	{
		// objerror("remove_bullethole: Tried to remove non-bullethole!");
		QBUILTIN(qb::objerror, QSTR(62106, "remove_bullethole: Tried to remove non-bullethole!"));
	}
	// bulletholes = bulletholes.lastvictim;
	G->bulletholes = E(G->bulletholes)->lastvictim;
	// remove(ent);
	QBUILTIN(qb::remove, ent);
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
void placebullethole (glm::vec3 pos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::placebullethole, 1);
	const Ent self = game::self ();
	float t3;
	int new_, t2;
	glm::vec3 norm;
	// new = spawn();
	new_ = QBUILTINI(qb::spawn);
	// new.owner = new;
	Ent (new_).set (&qfields::owner, Ent (new_));
	// new.movetype = MOVETYPE_NONE;
	Ent (new_).set (&qfields::movetype, 0.0f);
	// new.solid = SOLID_NOT;
	Ent (new_).set (&qfields::solid, 0.0f);
	// new.classname = "bullethole";
	Ent (new_).set (&qfields::classname, game::Str (QSTR(62105, "bullethole")));
	// setmodel(new, "progs/s_bullet.spr");
	QBUILTIN(qb::setmodel, new_, QSTR(62103, "progs/s_bullet.spr"));
	// setsize(new, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, new_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// norm = trace_plane_normal;
	norm = G->trace_plane_normal;
	// norm_x = 0 - norm_x;
	norm.x = 0.0f - norm.x;
	// norm_y = 0 - norm_y;
	norm.y = 0.0f - norm.y;
	// new.angles = vectoangles(norm);
	QBUILTIN(qb::vectoangles, norm);
	Ent (new_).set (&qfields::angles, QV(OFS_RETURN));
	// new.angles_z = lastbulletholeroll;
	QSETF(new_, fld::angles_z, 367176, G->lastbulletholeroll);
	// lastbulletholeroll = lastbulletholeroll + 35 + 15 * random();
	t2 = QI(G->lastbulletholeroll + 35.0f);
	t3 = 15.0f * qbi::random();
	G->lastbulletholeroll = QF(t2) + t3;
	// if(lastbulletholeroll > 360)
	if (G->lastbulletholeroll > 360.0f)
	{
		// lastbulletholeroll = 0;
		G->lastbulletholeroll = 0.0f;
	}
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl(self->angles);
	// setorigin(new, pos - (v_forward * (0.03 + new.angles_z / 450)));
	QBUILTIN(qb::setorigin, new_, pos - (G->v_forward * (0.0299999993f + (E(new_)->angles.z / 450.0f))));
	// new.think = remove_bullethole;
	Ent (new_).set (&qfields::think, G->remove_bullethole);
	// new.nextthink = time + 250 + (150 * random());
	t2 = QI(G->time + 250.0f);
	t3 = 150.0f * qbi::random();
	t2 = QI(QF(t2) + t3);
	Ent (new_).set (&qfields::nextthink, QF(t2));
	// numbulletholes = numbulletholes + 1;
	G->numbulletholes = G->numbulletholes + 1.0f;
	// if(numbulletholes > 64)
	if (G->numbulletholes > 64.0f)
	{
		// remove_bullethole();
		qc::remove_bullethole();
	}
	// if(lastbullet != nullentity)
	if (G->lastbullet != G->nullentity)
	{
		// lastbullet.lastvictim = new;
		Ent (G->lastbullet).set (&qfields::lastvictim, Ent (new_));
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
	float *const qg = qcvm->globals;
	qc::wallsprite ();
	QCPP_DONEG();
}
void InitBulletHoles ()
{
	float *const qg = qcvm->globals;
	qc::InitBulletHoles ();
	QCPP_DONEG();
}
void remove_bullethole ()
{
	float *const qg = qcvm->globals;
	qc::remove_bullethole ();
	QCPP_DONEG();
}
void placebullethole ()
{
	float *const qg = qcvm->globals;
	qc::placebullethole (QV(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
