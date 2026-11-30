// honey_weapons.cpp -- the game code of QuakeC's honey_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "gview/honey_weapons.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int eprint = 28;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int splashy = 8487;
constexpr int poopy = 8488;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_weapons.qc:2
void splashy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::splashy, 2);
	const Ent self = game::self ();
	// spawn_tfog(self.origin);
	qc::spawn_tfog(self->origin);
	// self.think = splashy;
	self.set (&qfields::think, G->splashy);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// }
}

// honey_weapons.qc:9
void poopy (int lol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::poopy, 4);
	int rnde;
	// rnde = find(world, classname, lol);
	rnde = QBUILTINI(qb::find, G->world, fld::classname, lol);
	// while(rnde){
	for (;;)
	{
		frame.loop (1);
		if (!rnde) break;
		// if(rnde.health > 0){
		if (E(rnde)->health > 0.0f)
		{
			// eprint(rnde);
			QBUILTIN(qb::eprint, rnde);
			// rnde.think = splashy;
			Ent (rnde).set (&qfields::think, G->splashy);
			// rnde.nextthink = time + 0.1;
			Ent (rnde).set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// rnde = find(rnde, classname, lol);
		rnde = QBUILTINI(qb::find, rnde, fld::classname, lol);
	}
	// }
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void splashy ()
{
	float *const qg = qcvm->globals;
	qc::splashy ();
	QCPP_DONEG();
}
void poopy ()
{
	float *const qg = qcvm->globals;
	qc::poopy (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
