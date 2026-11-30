// rogue_lightnin.cpp -- the game code of QuakeC's rogue_lightnin.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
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
constexpr int targetname = 91;
constexpr int nextthink = 46;
constexpr int spawnflags = 89;
constexpr int items = 58;
constexpr int ltrailLastUsed = 2817;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int use = 43;
constexpr int currentammo = 53;
constexpr int weapon = 50;
constexpr int frags = 49;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int WriteVec3 = 273;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// rogue_lightnin.qc:11
void ltrail_chain ()
{
	QCPP_ENTERF(7541, 1);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 383771, G->SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lightnin.qc:18
void ltrail_fire ()
{
	QCPP_ENTERF(7542, 3);
	int myTarget;
	// if(self.classname != "ltrail_end")
	if (QI(QCPP_SNE(E(G->self)->classname, QSTR(62407, "ltrail_end"))))
	{
		// sound(self, CHAN_VOICE, "weapons/lhit.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
		// myTarget = find(world, targetname, self.target);
		myTarget = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (MSG_BROADCAST, self);
		qc::WriteEntity(G->cVR_OffHand, G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// WriteVec3(MSG_BROADCAST, myTarget.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(myTarget)->origin);
		// LightningDamage(self.origin, myTarget.origin, self, self.currentammo);
		qc::LightningDamage(E(G->self)->origin, E(myTarget)->origin, G->self, E(G->self)->currentammo);
	}
	// if(self.items < time)
	if (E(G->self)->items < G->time)
	{
		// self.think = ltrail_chain;
		QSETI(G->self, fld::think, 383814, G->ltrail_chain);
		// self.nextthink = time + self.frags;
		QSETF(G->self, fld::nextthink, 383818, G->time + E(G->self)->frags);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ltrail_fire;
	QSETI(G->self, fld::think, 383821, G->ltrail_fire);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 383824, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_lightnin.qc:47
void ltrail_start_fire ()
{
	QCPP_ENTERF(7543, 4);
	// if(self.spawnflags & LT_TOGGLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if(other.classname != "ltrail_end")
		if (QI(QCPP_SNE(E(G->other)->classname, QSTR(62407, "ltrail_end"))))
		{
			// if(self.spawnflags & LT_ACTIVE)
			if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// self.spawnflags = self.spawnflags - LT_ACTIVE;
				QSETF(G->self, fld::spawnflags, 383840, E(G->self)->spawnflags - G->VR_ATT_DAGGER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.spawnflags = self.spawnflags + LT_ACTIVE;
			QSETF(G->self, fld::spawnflags, 383845, E(G->self)->spawnflags + G->VR_ATT_DAGGER_);
			// else if(!(self.spawnflags & LT_ACTIVE))
		}
		else if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.classname ==  "ltrail_start")
	}
	if (QCPP_SEQ(E(G->self)->classname, QSTR(56611, "ltrail_start")))
	{
		// self.items = time + self.weapon;
		QSETF(G->self, fld::items, 383857, G->time + E(G->self)->weapon);
		// ltrail_fire();
		qc::ltrail_fire();
		// self.ltrailLastUsed = time;
		QSETF(G->self, fld::ltrailLastUsed, 383860, G->time);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.classname == "ltrail_relay")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(56612, "ltrail_relay")))
	{
		// self.items = time + self.weapon;
		QSETF(G->self, fld::items, 383868, G->time + E(G->self)->weapon);
		// ltrail_fire();
		qc::ltrail_fire();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ltrail_chain;
	QSETI(G->self, fld::think, 383872, G->ltrail_chain);
	// self.nextthink = time + self.frags;
	QSETF(G->self, fld::nextthink, 383876, G->time + E(G->self)->frags);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ltrail_start (0 1 0) (-8 -8 -8) (8 8 8) LT_TOGGLE
Starting point of a lightning trail.
Set currentammo to amount of damage you want the lightning to do.
Default is 25.

Set frags to amount of time before next item is triggered.
Default is 0.3 seconds.

Set weapon to amount of time to be firing the lightning.
Default is 0.3 seconds.

Set the LT_TOGGLE checkbox if you want the lightning shooter to continuously fire until triggered again.
*/
// rogue_lightnin.qc:105
void ltrail_start ()
{
	QCPP_ENTERF(7544, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ltrailLastUsed = time;
	QSETF(G->self, fld::ltrailLastUsed, 383890, G->time);
	// precache_sound("weapons/lhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 383894, 0.0f);
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 383896, G->VR_ATT_DAGGER_);
	// self.use = ltrail_start_fire;
	QSETI(G->self, fld::use, 383898, G->ltrail_start_fire);
	// if(self.currentammo == 0)
	if (E(G->self)->currentammo == 0.0f)
	{
		// self.currentammo = 25;
		QSETF(G->self, fld::currentammo, 383903, 25.0f);
	}
	// if(self.weapon == 0)
	if (E(G->self)->weapon == 0.0f)
	{
		// self.weapon = 0.3;
		QSETF(G->self, fld::weapon, 383908, 0.300000012f);
	}
	// if(self.frags == 0)
	if (E(G->self)->frags == 0.0f)
	{
		// self.frags = 0.3;
		QSETF(G->self, fld::frags, 383913, 0.300000012f);
	}
	// if(self.spawnflags & LT_ACTIVE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.items = time + 99999999;
		QSETF(G->self, fld::items, 383920, G->time + 100000000.0f);
		// self.think = ltrail_fire;
		QSETI(G->self, fld::think, 383922, G->ltrail_fire);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 383925, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ltrail_relay (0 1 0) (-8 -8 -8) (8 8 8)
Relay point of a lightning trail.
Set currentammo to amount of damage you want the lightning to do.
Default is 25.

Set frags to amount of time before next item is triggered.
Default is 0.3 seconds.

Set weapon to amount of time to be firing the lightning.
Default is 0.3 seconds.
*/
// rogue_lightnin.qc:144
void ltrail_relay ()
{
	QCPP_ENTERF(7545, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound("weapons/lhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 383941, 0.0f);
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 383943, G->VR_ATT_DAGGER_);
	// self.use = ltrail_start_fire;
	QSETI(G->self, fld::use, 383945, G->ltrail_start_fire);
	// if(self.currentammo == 0)
	if (E(G->self)->currentammo == 0.0f)
	{
		// self.currentammo = 25;
		QSETF(G->self, fld::currentammo, 383950, 25.0f);
	}
	// if(self.weapon == 0)
	if (E(G->self)->weapon == 0.0f)
	{
		// self.weapon = 0.3;
		QSETF(G->self, fld::weapon, 383955, 0.300000012f);
	}
	// if(self.frags == 0)
	if (E(G->self)->frags == 0.0f)
	{
		// self.frags = 0.3;
		QSETF(G->self, fld::frags, 383960, 0.300000012f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED ltrail_end (0 1 0) (-8 -8 -8) (8 8 8)
Ending point of a lightning trail.
Does not fire any lightning.

Set frags to amount of time before next item is triggered.
Default is 0.3 seconds.
*/
// rogue_lightnin.qc:170
void ltrail_end ()
{
	QCPP_ENTERF(7546, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound("weapons/lhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 383976, 0.0f);
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 383978, G->VR_ATT_DAGGER_);
	// self.use = ltrail_start_fire;
	QSETI(G->self, fld::use, 383980, G->ltrail_start_fire);
	// if(self.currentammo == 0)
	if (E(G->self)->currentammo == 0.0f)
	{
		// self.currentammo = 25;
		QSETF(G->self, fld::currentammo, 383985, 25.0f);
	}
	// if(self.weapon == 0)
	if (E(G->self)->weapon == 0.0f)
	{
		// self.weapon = 0.3;
		QSETF(G->self, fld::weapon, 383990, 0.300000012f);
	}
	// if(self.frags == 0)
	if (E(G->self)->frags == 0.0f)
	{
		// self.frags = 0.3;
		QSETF(G->self, fld::frags, 383995, 0.300000012f);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ltrail_chain ()
{
	float *const qg = qcvm->globals;
	qc::ltrail_chain ();
	QCPP_DONEG();
}
void ltrail_fire ()
{
	float *const qg = qcvm->globals;
	qc::ltrail_fire ();
	QCPP_DONEG();
}
void ltrail_start_fire ()
{
	float *const qg = qcvm->globals;
	qc::ltrail_start_fire ();
	QCPP_DONEG();
}
void ltrail_start ()
{
	float *const qg = qcvm->globals;
	qc::ltrail_start ();
	QCPP_DONEG();
}
void ltrail_relay ()
{
	float *const qg = qcvm->globals;
	qc::ltrail_relay ();
	QCPP_DONEG();
}
void ltrail_end ()
{
	float *const qg = qcvm->globals;
	qc::ltrail_end ();
	QCPP_DONEG();
}
} // namespace qct
