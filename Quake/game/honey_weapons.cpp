// honey_weapons.cpp -- the game code of QuakeC's honey_weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int eprint = 28;
} // namespace qb
} // namespace

namespace qc
{

// honey_weapons.qc:2
void splashy ()
{
	QCPP_ENTERF(8487, 2);
	// spawn_tfog(self.origin);
	qc::spawn_tfog(E(G->self)->origin);
	// self.think = splashy;
	QSETI(G->self, fld::think, 400324, G->splashy);
	// self.nextthink = time + 1;
	QSETF(G->self, fld::nextthink, 400327, G->time + 1.0f);
	// }
	QCPP_LEAVE(); return;
}

// honey_weapons.qc:9
void poopy (int lol)
{
	QCPP_ENTERF(8488, 4);
	int rnde;
	// rnde = find(world, classname, lol);
	rnde = QBUILTINI(qb::find, G->world, fld::classname, lol);
	// while(rnde){
	for (;;)
	{
		QCPP_LOOP(1);
		if (!rnde) break;
		// if(rnde.health > 0){
		if (E(rnde)->health > 0.0f)
		{
			// eprint(rnde);
			QBUILTIN(qb::eprint, rnde);
			// rnde.think = splashy;
			QSETI(rnde, fld::think, 400341, G->splashy);
			// rnde.nextthink = time + 0.1;
			QSETF(rnde, fld::nextthink, 400344, G->time + 0.100000001f);
		}
		// rnde = find(rnde, classname, lol);
		rnde = QBUILTINI(qb::find, rnde, fld::classname, lol);
	}
	// }
	// }
	QCPP_LEAVE(); return;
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
