// vr_mg_corpses.cpp -- the game code of QuakeC's vr_mg_corpses.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/combat.h"
#include "decls/vr_mg3.h"
#include "gview/vr_mg_corpses.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int MG_poses = 10556;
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
constexpr int misc_corpse = 1774;
constexpr int VR_MG_PlacedBody = 1775;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_corpse_with_invalid_style {55484}; // "misc_corpse with invalid style."
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm progs_wizard_mdl {55481}; // "progs/wizard.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_corpses.qc:34
void ArrayGet_MG_poses (float __indexg)
{
	QCPP_ENTERF (24836);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 39.0f)
		{
			if (__indexg < 20.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::MG_poses);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::MG_poses + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::MG_poses + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::MG_poses + 3);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::MG_poses + 4);
							return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::MG_poses + 5);
							return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::MG_poses + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::MG_poses + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::MG_poses + 8);
						return;
					}
				}
				if (__indexg < 15.0f)
				{
					if (__indexg < 12.0f)
					{
						if (__indexg < 10.0f)
						{
							QCPP_RETURNG (g::MG_poses + 9);
							return;
						}
						if (__indexg < 11.0f)
						{
							QCPP_RETURNG (g::MG_poses + 10);
							return;
						}
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::MG_poses + 11);
						return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::MG_poses + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::MG_poses + 13);
						return;
					}
				}
				if (__indexg < 17.0f)
				{
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::MG_poses + 14);
						return;
					}
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::MG_poses + 15);
						return;
					}
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::MG_poses + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::MG_poses + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::MG_poses + 18);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				if (__indexg < 24.0f)
				{
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::MG_poses + 19);
						return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::MG_poses + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::MG_poses + 21);
						return;
					}
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG (g::MG_poses + 22);
						return;
					}
				}
				if (__indexg < 26.0f)
				{
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::MG_poses + 23);
						return;
					}
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::MG_poses + 24);
						return;
					}
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::MG_poses + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::MG_poses + 26);
					return;
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::MG_poses + 27);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG (g::MG_poses + 28);
						return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG (g::MG_poses + 29);
						return;
					}
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::MG_poses + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::MG_poses + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::MG_poses + 32);
					return;
				}
			}
			if (__indexg < 36.0f)
			{
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (g::MG_poses + 33);
					return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::MG_poses + 34);
					return;
				}
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::MG_poses + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::MG_poses + 36);
				return;
			}
			if (__indexg < 38.0f)
			{
				QCPP_RETURNG (g::MG_poses + 37);
				return;
			}
		}
		if (__indexg < 58.0f)
		{
			if (__indexg < 48.0f)
			{
				if (__indexg < 43.0f)
				{
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG (g::MG_poses + 38);
						return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::MG_poses + 39);
						return;
					}
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::MG_poses + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::MG_poses + 41);
						return;
					}
				}
				if (__indexg < 45.0f)
				{
					if (__indexg < 43.0f)
					{
						QCPP_RETURNG (g::MG_poses + 42);
						return;
					}
					if (__indexg < 44.0f)
					{
						QCPP_RETURNG (g::MG_poses + 43);
						return;
					}
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::MG_poses + 44);
					return;
				}
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG (g::MG_poses + 45);
					return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::MG_poses + 46);
					return;
				}
			}
			if (__indexg < 53.0f)
			{
				if (__indexg < 50.0f)
				{
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG (g::MG_poses + 47);
						return;
					}
					if (__indexg < 49.0f)
					{
						QCPP_RETURNG (g::MG_poses + 48);
						return;
					}
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::MG_poses + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::MG_poses + 50);
					return;
				}
				if (__indexg < 52.0f)
				{
					QCPP_RETURNG (g::MG_poses + 51);
					return;
				}
			}
			if (__indexg < 55.0f)
			{
				if (__indexg < 53.0f)
				{
					QCPP_RETURNG (g::MG_poses + 52);
					return;
				}
				if (__indexg < 54.0f)
				{
					QCPP_RETURNG (g::MG_poses + 53);
					return;
				}
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::MG_poses + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::MG_poses + 55);
				return;
			}
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG (g::MG_poses + 56);
				return;
			}
		}
		if (__indexg < 67.0f)
		{
			if (__indexg < 62.0f)
			{
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG (g::MG_poses + 57);
					return;
				}
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::MG_poses + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::MG_poses + 59);
					return;
				}
				if (__indexg < 61.0f)
				{
					QCPP_RETURNG (g::MG_poses + 60);
					return;
				}
			}
			if (__indexg < 64.0f)
			{
				if (__indexg < 62.0f)
				{
					QCPP_RETURNG (g::MG_poses + 61);
					return;
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG (g::MG_poses + 62);
					return;
				}
			}
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG (g::MG_poses + 63);
				return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG (g::MG_poses + 64);
				return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG (g::MG_poses + 65);
				return;
			}
		}
		if (__indexg < 72.0f)
		{
			if (__indexg < 69.0f)
			{
				if (__indexg < 67.0f)
				{
					QCPP_RETURNG (g::MG_poses + 66);
					return;
				}
				if (__indexg < 68.0f)
				{
					QCPP_RETURNG (g::MG_poses + 67);
					return;
				}
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::MG_poses + 68);
				return;
			}
			if (__indexg < 70.0f)
			{
				QCPP_RETURNG (g::MG_poses + 69);
				return;
			}
			if (__indexg < 71.0f)
			{
				QCPP_RETURNG (g::MG_poses + 70);
				return;
			}
		}
		if (__indexg < 74.0f)
		{
			if (__indexg < 72.0f)
			{
				QCPP_RETURNG (g::MG_poses + 71);
				return;
			}
			if (__indexg < 73.0f)
			{
				QCPP_RETURNG (g::MG_poses + 72);
				return;
			}
		}
		if (__indexg < 74.0f)
		{
			QCPP_RETURNG (g::MG_poses + 73);
			return;
		}
		if (__indexg < 75.0f)
		{
			QCPP_RETURNG (g::MG_poses + 74);
			return;
		}
		if (__indexg < 76.0f)
		{
			QCPP_RETURNG (g::MG_poses + 75);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 76.0f));
	QCPP_RETURNG (g::MG_poses + 75);
	return;
}


// vr_mg_corpses.qc:80
void misc_corpse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_corpse);
	float pose_frame, t0, t1, t2;
	int pose;
	// if(!vr_spawn_live && !MG_WorldGuard()) return;
	if (!G->vr_spawn_live && !qc::MG_WorldGuard (self))
	{
		return;
	}
	// if(MG3_RuneRemoved()) return; // Dawn of the Machine: not with this many runes
	t0 = qc::MG3_RuneRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(self.style < 0 || self.style >= MG_poses.length)
	if (self->style < 0.0f || self->style >= 38.0f)
	{
		// objerror("misc_corpse with invalid style.");
		bi::objerror (qstr::misc_corpse_with_invalid_style);
		// return;
		return;
	}
	// MG_poseInfo pose = MG_poses[self.style];
	t0 = self->style * 2.0f;
	t1 = (qc::ArrayGet_MG_poses (t0), F (OFS_RETURN));
	t2 = (qc::ArrayGet_MG_poses (t0 + 1.0f), F (OFS_RETURN));
	pose = QI (t1);
	pose_frame = t2;
	// precache_model(pose.mdl);
	bi::precache_model (Str (pose));
	// self.frame = pose.frame;
	self.set (&qfields::frame, pose_frame);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel (self, pose.mdl);
	bi::setmodel (self, Str (pose));
	// VR_MG_PlacedBody();
	qc::VR_MG_PlacedBody (self);
	// }
}

// vr_mg_corpses.qc:105
void VR_MG_PlacedBody (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG_PlacedBody);
	float t0;
	int m;
	// if(!cvar_hget(cvarh_vr_corpse_placed))
	t0 = qbi::cvar_hget (G->cvarh_vr_corpse_placed);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// string m = self.model;
	m = self->model.id ();
	// if(m == "progs/soldier.mdl")       { self.classname = "monster_army";        self.th_die = army_die; }
	if (QCPP_SEQ (m, qstr::progs_soldier_mdl))
	{
		self.set (&qfields::classname, qstr::monster_army);
		self.set (&qfields::th_die, G->army_die);
		// else if(m == "progs/ogre.mdl")     { self.classname = "monster_ogre";        self.th_die = ogre_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_ogre_mdl))
	{
		self.set (&qfields::classname, qstr::monster_ogre);
		self.set (&qfields::th_die, G->ogre_die);
		// else if(m == "progs/knight.mdl")   { self.classname = "monster_knight";      self.th_die = knight_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_knight_mdl))
	{
		self.set (&qfields::classname, qstr::monster_knight);
		self.set (&qfields::th_die, G->knight_die);
		// else if(m == "progs/hknight.mdl")  { self.classname = "monster_hell_knight"; self.th_die = hknight_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_hknight_mdl))
	{
		self.set (&qfields::classname, qstr::monster_hell_knight);
		self.set (&qfields::th_die, G->hknight_die);
		// else if(m == "progs/enforcer.mdl") { self.classname = "monster_enforcer";    self.th_die = enf_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_enforcer_mdl))
	{
		self.set (&qfields::classname, qstr::monster_enforcer);
		self.set (&qfields::th_die, G->enf_die);
		// else if(m == "progs/dog.mdl")      { self.classname = "monster_dog";         self.th_die = dog_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_dog_mdl))
	{
		self.set (&qfields::classname, qstr::monster_dog);
		self.set (&qfields::th_die, G->dog_die);
		// else if(m == "progs/demon.mdl")    { self.classname = "monster_demon1";      self.th_die = demon_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_demon_mdl))
	{
		self.set (&qfields::classname, qstr::monster_demon1);
		self.set (&qfields::th_die, G->demon_die);
		// else if(m == "progs/shambler.mdl") { self.classname = "monster_shambler";    self.th_die = sham_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_shambler_mdl))
	{
		self.set (&qfields::classname, qstr::monster_shambler);
		self.set (&qfields::th_die, G->sham_die);
		// else if(m == "progs/shalrath.mdl") { self.classname = "monster_shalrath";    self.th_die = shalrath_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_shalrath_mdl))
	{
		self.set (&qfields::classname, qstr::monster_shalrath);
		self.set (&qfields::th_die, G->shalrath_die);
		// else if(m == "progs/wizard.mdl")   { self.classname = "monster_wizard";      self.th_die = wiz_die; }
	}
	else if (QCPP_SEQ (m, qstr::progs_wizard_mdl))
	{
		self.set (&qfields::classname, qstr::monster_wizard);
		self.set (&qfields::th_die, G->wiz_die);
		// else if(m != "progs/player.mdl")   { return; } // (a player's body keeps misc_corpse: the global ragdoll settings)
	}
	else if (QI (QCPP_SNE (m, qstr::progs_player_mdl)))
	{
		return;
	}
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.health = -1;
	self.set (&qfields::health, -1.0f);
	// self.vr_corpse_placed = 1;
	self.set (&qfields::vr_corpse_placed, 1.0f);
	// self.vr_corpse_since = time;
	self.set (&qfields::vr_corpse_since, G->time);
	// VR_Corpse_Arm(self); // (lying still: its low box, its corpse health, not solid but touchable, takes damage)
	qc::VR_Corpse_Arm (self);
	// if(vr_corpse_head != "")
	if (QI (QCPP_SNE (G->vr_corpse_head, qstr::empty)))
	{
		// precache_model(vr_corpse_head);
		bi::precache_model (G->vr_corpse_head);
	}
	// precache_model(vr_corpse_gib1);
	bi::precache_model (G->vr_corpse_gib1);
	// precache_model(vr_corpse_gib2);
	bi::precache_model (G->vr_corpse_gib2);
	// precache_model(vr_corpse_gib3);
	bi::precache_model (G->vr_corpse_gib3);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_MG_poses ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_MG_poses (F (OFS_PARM0));
}
void misc_corpse ()
{
	float* const qg = qcvm->globals;
	qc::misc_corpse (game::self ());
	QCPP_DONEG ();
}
void VR_MG_PlacedBody ()
{
	float* const qg = qcvm->globals;
	qc::VR_MG_PlacedBody (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
