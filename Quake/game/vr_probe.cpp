// vr_probe.cpp -- the game code of QuakeC's vr_probe.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "gview/vr_probe.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int pow = 59;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int fileexists = 301;
constexpr int remove = 14;
constexpr int nextent = 41;
constexpr int substring = 62;
constexpr int sprintf = 65;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Probe_DispenserKind = 9658;
constexpr int VR_Probe_ClassKind = 9659;
constexpr int VR_Probe_Make = 9660;
constexpr int VR_Probe_Kinds = 9661;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_probe.qc:28
float VR_Probe_DispenserKind (float choice)
{
	const FnFrame frame (fnum::VR_Probe_DispenserKind, 2);
	// if(choice == 0) { return 0; }   // grunt
	if (choice == 0.0f)
	{
		return 0.0f;
	}
	// if(choice == 1) { return 4; }   // ogre
	if (choice == 1.0f)
	{
		return 4.0f;
	}
	// if(choice == 2) { return 7; }   // zombie
	if (choice == 2.0f)
	{
		return 7.0f;
	}
	// if(choice == 3) { return 6; }   // shambler
	if (choice == 3.0f)
	{
		return 6.0f;
	}
	// if(choice == 4) { return 9; }   // scrag
	if (choice == 4.0f)
	{
		return 9.0f;
	}
	// if(choice == 5) { return 2; }   // knight
	if (choice == 5.0f)
	{
		return 2.0f;
	}
	// if(choice == 6) { return 3; }   // death knight
	if (choice == 6.0f)
	{
		return 3.0f;
	}
	// if(choice == 7) { return 10; }  // rottweiler
	if (choice == 7.0f)
	{
		return 10.0f;
	}
	// if(choice == 8) { return 1; }   // enforcer
	if (choice == 8.0f)
	{
		return 1.0f;
	}
	// if(choice == 9) { return 5; }   // fiend
	if (choice == 9.0f)
	{
		return 5.0f;
	}
	// if(choice == 10) { return 8; }  // vore
	if (choice == 10.0f)
	{
		return 8.0f;
	}
	// if(choice == 11) { return 11; } // spawn
	if (choice == 11.0f)
	{
		return 11.0f;
	}
	// if(choice == 12) { return 13; } // gremlin
	if (choice == 12.0f)
	{
		return 13.0f;
	}
	// if(choice == 13) { return 14; } // centroid
	if (choice == 13.0f)
	{
		return 14.0f;
	}
	// if(choice == 14) { return 15; } // mummy
	if (choice == 14.0f)
	{
		return 15.0f;
	}
	// if(choice == 15) { return 19; } // phantom swordsman
	if (choice == 15.0f)
	{
		return 19.0f;
	}
	// if(choice == 16) { return 16; } // wrath
	if (choice == 16.0f)
	{
		return 16.0f;
	}
	// if(choice == 17) { return 17; } // overlord
	if (choice == 17.0f)
	{
		return 17.0f;
	}
	// if(choice == 18) { return 20; } // Guardian
	if (choice == 18.0f)
	{
		return 20.0f;
	}
	// if(choice == 19) { return 21; } // dragon
	if (choice == 19.0f)
	{
		return 21.0f;
	}
	// if(choice == 20) { return 22; } // marksman ogre
	if (choice == 20.0f)
	{
		return 22.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_probe.qc:55
float VR_Probe_ClassKind (int c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Probe_ClassKind, 2);
	// if(c == "monster_army") { return 0; }
	if (QCPP_SEQ(c, QSTR(53651, "monster_army")))
	{
		return 0.0f;
	}
	// if(c == "monster_enforcer") { return 1; }
	if (QCPP_SEQ(c, QSTR(53646, "monster_enforcer")))
	{
		return 1.0f;
	}
	// if(c == "monster_knight") { return 2; }
	if (QCPP_SEQ(c, QSTR(53524, "monster_knight")))
	{
		return 2.0f;
	}
	// if(c == "monster_hell_knight") { return 3; }
	if (QCPP_SEQ(c, QSTR(53638, "monster_hell_knight")))
	{
		return 3.0f;
	}
	// if(c == "monster_ogre") { return 4; }
	if (QCPP_SEQ(c, QSTR(53624, "monster_ogre")))
	{
		return 4.0f;
	}
	// if(c == "monster_demon1") { return 5; }
	if (QCPP_SEQ(c, QSTR(53520, "monster_demon1")))
	{
		return 5.0f;
	}
	// if(c == "monster_shambler") { return 6; }
	if (QCPP_SEQ(c, QSTR(53630, "monster_shambler")))
	{
		return 6.0f;
	}
	// if(c == "monster_zombie") { return 7; }
	if (QCPP_SEQ(c, QSTR(53635, "monster_zombie")))
	{
		return 7.0f;
	}
	// if(c == "monster_shalrath") { return 8; }
	if (QCPP_SEQ(c, QSTR(53653, "monster_shalrath")))
	{
		return 8.0f;
	}
	// if(c == "monster_wizard") { return 9; }
	if (QCPP_SEQ(c, QSTR(53633, "monster_wizard")))
	{
		return 9.0f;
	}
	// if(c == "monster_dog") { return 10; }
	if (QCPP_SEQ(c, QSTR(53519, "monster_dog")))
	{
		return 10.0f;
	}
	// if(c == "monster_tarbaby") { return 11; }
	if (QCPP_SEQ(c, QSTR(53521, "monster_tarbaby")))
	{
		return 11.0f;
	}
	// if(c == "monster_fish") { return 12; }
	if (QCPP_SEQ(c, QSTR(53523, "monster_fish")))
	{
		return 12.0f;
	}
	// if(c == "monster_gremlin") { return 13; }
	if (QCPP_SEQ(c, QSTR(53518, "monster_gremlin")))
	{
		return 13.0f;
	}
	// if(c == "monster_scourge") { return 14; }
	if (QCPP_SEQ(c, QSTR(53656, "monster_scourge")))
	{
		return 14.0f;
	}
	// if(c == "monster_mummy") { return 15; }
	if (QCPP_SEQ(c, QSTR(53721, "monster_mummy")))
	{
		return 15.0f;
	}
	// if(c == "monster_wrath") { return 16; }
	if (QCPP_SEQ(c, QSTR(53644, "monster_wrath")))
	{
		return 16.0f;
	}
	// if(c == "monster_super_wrath") { return 17; }
	if (QCPP_SEQ(c, QSTR(53774, "monster_super_wrath")))
	{
		return 17.0f;
	}
	// if(c == "monster_eel") { return 18; }
	if (QCPP_SEQ(c, QSTR(53522, "monster_eel")))
	{
		return 18.0f;
	}
	// if(c == "monster_sword") { return 19; }
	if (QCPP_SEQ(c, QSTR(53775, "monster_sword")))
	{
		return 19.0f;
	}
	// if(c == "monster_morph") { return 20; }
	if (QCPP_SEQ(c, QSTR(53776, "monster_morph")))
	{
		return 20.0f;
	}
	// if(c == "monster_dragon") { return 21; }
	if (QCPP_SEQ(c, QSTR(53660, "monster_dragon")))
	{
		return 21.0f;
	}
	// if(c == "monster_ogre_marksman") { return 22; }
	if (QCPP_SEQ(c, QSTR(53665, "monster_ogre_marksman")))
	{
		return 22.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_probe.qc:85
void VR_Probe_Make (float kind, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Probe_Make, 4);
	float bit, choice, total, gremlins, dm, t0;
	int oldSelf, mdl;
	bool t1;
	// if(kind < 0 || kind >= VR_PROBE_KINDS)
	t1 = kind >= G->SVC_TEMPENTITY_;
	if ((kind < 0.0f) || t1)
	{
		// return;
		return;
	}
	// float bit = pow(2, kind);
	bit = QBUILTINF(qb::pow, 2.0f, kind);
	// if(vr_probe_ready & bit)
	if ((float)((int)G->vr_probe_ready & (int)bit) != 0.0f)
	{
		// return;
		return;
	}
	// vr_probe_ready = vr_probe_ready | bit;
	G->vr_probe_ready = (float)((int)G->vr_probe_ready | (int)bit);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = spawn();
	G->self = game::Ent (QBUILTINI(qb::spawn));
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// if(kind < VR_DUMMY_TYPES)
	if (kind < G->VR_DUMMY_TYPES_)
	{
		// vr_dummy_tried = vr_dummy_tried | bit;
		G->vr_dummy_tried = (float)((int)G->vr_dummy_tried | (int)bit);
		// if(VR_Dummy_Make(kind))
		t0 = qc::VR_Dummy_Make(kind) != 0.0f;
		if (QI(t0))
		{
			// vr_dummy_available = vr_dummy_available | bit;
			G->vr_dummy_available = (float)((int)G->vr_dummy_available | (int)bit);
		}
		// self = oldSelf;
		G->self = game::Ent (oldSelf);
		// return;
		return;
	}
	// float choice = 15;
	choice = 15.0f;
	// if(kind == 20) { choice = 18; }
	switch (qcpp_case(kind))
	{
	case 20:
		choice = 18.0f;
		// else if(kind == 21) { choice = 19; }
		break;
	case 21:
		choice = 19.0f;
		// else if(kind == 22) { choice = 20; }
		break;
	case 22:
		choice = 20.0f;
		break;
	}
	// string mdl = VR_EnemyDispenser_Model(choice);
	mdl = qc::VR_EnemyDispenser_Model(choice);
	// if(mdl != NULLSTR && !fileexists(mdl))
	t0 = QCPP_SNE(mdl, I(616));
	if (QI(t0))
	{
		t1 = !QBUILTINF(qb::fileexists, mdl);
	}
	if (t0 && t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// self = oldSelf;
		G->self = game::Ent (oldSelf);
		// return;
		return;
	}
	// float total = total_monsters;
	total = G->total_monsters;
	// float gremlins = NumGremlins;
	gremlins = G->NumGremlins;
	// float dm = deathmatch;
	dm = G->deathmatch;
	// deathmatch = 0;
	G->deathmatch = 0.0f;
	// VR_EnemyDispenser_Spawn(choice);
	qc::VR_EnemyDispenser_Spawn(choice);
	// deathmatch = dm;
	G->deathmatch = dm;
	// total_monsters = total;
	G->total_monsters = total;
	// NumGremlins = gremlins;
	G->NumGremlins = gremlins;
	// self = oldSelf;
	G->self = game::Ent (oldSelf);
	// };
}

// vr_probe.qc:139
void VR_Probe_Kinds (float pass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Probe_Kinds, 2);
	float kind, dummies, test, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t2 = I(86476); // (read before written on a path: the VM's slot)
	int e, last;
	// if(pass == 1)
	if (pass == 1.0f)
	{
		// vr_probe_ready = 0;
		G->vr_probe_ready = 0.0f;
		// vr_probe_counted = total_monsters;
		G->vr_probe_counted = G->total_monsters;
	}
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return; // (no dispensers, dummies' types or test spawns in a multiplayer game; its monsters spawn as the map's)
		return;
	}
	// if(pass == 1)
	if (pass == 1.0f)
	{
		// for(e = nextent(world); e; e = nextent(e))
		e = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if(e.flags & FL_MONSTER)
			if ((float)((int)E(e)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// kind = VR_Probe_ClassKind(e.classname);
				kind = qc::VR_Probe_ClassKind(QI(E(e)->classname.bits ()));
				// if(kind >= 0)
				if (kind >= 0.0f)
				{
					// vr_probe_ready = vr_probe_ready | pow(2, kind);
					QBUILTIN(qb::pow, 2.0f, kind);
					G->vr_probe_ready = (float)((int)G->vr_probe_ready | (int)F(OFS_RETURN));
				}
				// }
			}
			e = QBUILTINI(qb::nextent, e);
		}
	}
	// float dummies = FALSE;
	dummies = 0.0f;
	// entity last = world; // (the map's entities only: the probes come after them)
	last = G->world.ofs ();
	// for(e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// last = e;
		last = e;
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// for(e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(pass == 2 && (e.classname == "func_enemy_dispenser" || e.classname == "func_vr_spawner"))
		t0 = pass == 2.0f;
		if (QI(t0))
		{
			t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(66908, "func_enemy_dispenser")));
			if (!t1)
			{
				t2 = QI(QCPP_SEQ(E(e)->classname, QSTR(66909, "func_vr_spawner")));
			}
			t1 = QI(QF(t1) || QF(t2));
		}
		if (t0 && QF(t1))
		{
			// VR_Probe_Make(VR_Probe_DispenserKind(e.weapon), e.origin);
			F(OFS_RETURN) = qc::VR_Probe_DispenserKind(E(e)->weapon);
			qc::VR_Probe_Make(F(OFS_RETURN), E(e)->origin);
			// else if(pass == 2 && VR_IsDummy(e))
		}
		else
		{
			t0 = pass == 2.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_IsDummy(e);
			}
			if (t0 && F(OFS_RETURN))
			{
				// dummies = TRUE;
				dummies = G->TRUE_;
				// else if(pass == 1 && !(e.flags & FL_MONSTER) && substring(e.classname, 0, 8) == "monster_")
			}
			else
			{
				t0 = pass == 1.0f;
				if (QI(t0))
				{
					t1 = QI(!(float)((int)E(e)->flags & (int)G->FL_MONSTER_));
				}
				t0 = t0 && QF(t1);
				if (QI(t0))
				{
					t1 = QI(QCPP_SEQ(QBUILTINI(qb::substring, E(e)->classname.bits (), 0.0f, 8.0f), QSTR(57159, "monster_")));
				}
				if (t0 && QF(t1))
				{
					// VR_Probe_Make(VR_Probe_ClassKind(e.classname), e.origin); // (waiting for a trigger)
					F(OFS_RETURN) = qc::VR_Probe_ClassKind(QI(E(e)->classname.bits ()));
					qc::VR_Probe_Make(F(OFS_RETURN), E(e)->origin);
				}
				// if(e == last)
			}
		}
		if (e == last)
		{
			// break;
			break;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// if(pass == 1)
	if (pass == 1.0f)
	{
		// return;
		return;
	}
	// if(dummies)
	if (dummies != 0.0f)
	{
		// for(kind = 0; kind < VR_DUMMY_TYPES; kind++)
		kind = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(kind < G->VR_DUMMY_TYPES_)) break;
			// VR_Probe_Make(kind, '0 0 0');
			qc::VR_Probe_Make(kind, glm::vec3(0.0f, 0.0f, 0.0f));
			// }
			kind = kind + 1.0f;
		}
	}
	// float test = cvar_hget(cvarh_vr_probe_test_spawn);
	test = qbi::cvar_hget(G->cvarh_vr_probe_test_spawn);
	// if(test >= 2)
	if (test >= 2.0f)
	{
		// for(kind = 0; kind < VR_PROBE_KINDS; kind++)
		kind = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(kind < G->SVC_TEMPENTITY_)) goto s443755;
			// VR_Probe_Make(kind, '0 0 0');
			qc::VR_Probe_Make(kind, glm::vec3(0.0f, 0.0f, 0.0f));
			// }
			kind = kind + 1.0f;
		}
	}
	// else if(test >= 1)
	if (test >= 1.0f)
	{
		// VR_Probe_Make(VR_Probe_DispenserKind(cvar_hget(cvarh_vr_test_spawn)), '0 0 0');
		qc::VR_Probe_Make(qc::VR_Probe_DispenserKind(qbi::cvar_hget(G->cvarh_vr_test_spawn)), glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// vr_probe_counted, total_monsters));
s443755:
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(66910, "probes: kinds ready %g (bits), monsters counted %g before, %..."), G->vr_probe_ready, G->vr_probe_counted, G->total_monsters));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Probe_DispenserKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Probe_DispenserKind (F(OFS_PARM0));
}
void VR_Probe_ClassKind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Probe_ClassKind (I(OFS_PARM0));
}
void VR_Probe_Make ()
{
	float *const qg = qcvm->globals;
	qc::VR_Probe_Make (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Probe_Kinds ()
{
	float *const qg = qcvm->globals;
	qc::VR_Probe_Kinds (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
