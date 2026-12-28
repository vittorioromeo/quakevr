// honey_mon_dog.cpp -- the game code of QuakeC's honey_mon_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_mon_dog.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dog_start = 8385;
constexpr int dog_stand1 = 5018;
constexpr int dog_walk1 = 5027;
constexpr int dog_run1 = 5035;
constexpr int dog_atta1 = 5047;
constexpr int dog_leap1 = 5055;
constexpr int dog_pain = 5086;
constexpr int dog_die = 5105;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_mon_dog.qc:2
void dog_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_start);
	float t0, t1;
	int n;
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE && self.cnt != 0)
	t0 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->cnt != 0.0f;
	}
	if (t0 && t1)
	{
		// self.cnt = self.cnt - 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		// n = spawn();
		n = bi::spawn ().ofs ();
		// setorigin(n, self.origin);
		bi::setorigin (Ent (n), E (G->self)->origin);
		// n.angles = self.angles;
		Ent (n).set (&qfields::angles, E (G->self)->angles);
		// n.classname = "monster_dog";
		Ent (n).set (&qfields::classname, qstr::monster_dog);
		// n.spawnflags = self.spawnflags;
		Ent (n).set (&qfields::spawnflags, E (G->self)->spawnflags);
		// n.target = self.target;
		Ent (n).set (&qfields::target, E (G->self)->target);
		// n.killtarget = self.killtarget;
		Ent (n).set (&qfields::killtarget, E (G->self)->killtarget);
		// n.health = 25;
		Ent (n).set (&qfields::health, 25.0f);
		// n.th_stand = dog_stand1;
		Ent (n).set (&qfields::th_stand, game::Fn (fnum::dog_stand1));
		// n.th_walk = dog_walk1;
		Ent (n).set (&qfields::th_walk, game::Fn (fnum::dog_walk1));
		// n.th_run = dog_run1;
		Ent (n).set (&qfields::th_run, game::Fn (fnum::dog_run1));
		// n.th_pain = dog_pain;
		Ent (n).set (&qfields::th_pain, game::Fn (fnum::dog_pain));
		// n.th_die = dog_die;
		Ent (n).set (&qfields::th_die, game::Fn (fnum::dog_die));
		// n.th_melee = dog_atta1;
		Ent (n).set (&qfields::th_melee, game::Fn (fnum::dog_atta1));
		// n.th_missile = dog_leap1;
		Ent (n).set (&qfields::th_missile, game::Fn (fnum::dog_leap1));
		// if(self.cnt <= -1){
		if (E (G->self)->cnt <= -1.0f)
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// WriteByte(MSG_ALL, SVC_UPDATESTAT);
			qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte(MSG_ALL, 12);
			qc::WriteByte (to::everyone (), 12.0f);
			// WriteLong (MSG_ALL, total_monsters);
			qc::WriteLong (to::everyone (), G->total_monsters);
		}
		// }else{
		// n = self;
	}
	else
	{
		n = G->self.ofs ();
		// n.solid = SOLID_SLIDEBOX;
	}
	Ent (n).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	Ent (n).set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(n, "progs/dog.mdl");
	bi::setmodel (Ent (n), qstr::progs_dog_mdl);
	// setsize(n, '-32 -32 -24', '32 32 40');
	bi::setsize (Ent (n), glm::vec3 (-32.0f, -32.0f, -24.0f), glm::vec3 (32.0f, 32.0f, 40.0f));
	// self = n;
	G->self = Ent (n);
	// teleport_glitter();
	qc::teleport_glitter (game::self ());
	// walkmonster_start();
	qc::walkmonster_start (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
