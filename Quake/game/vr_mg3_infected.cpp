// vr_mg3_infected.cpp -- the game code of QuakeC's vr_mg3_infected.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_infected.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_INFECT_ROWS_ = 22171;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int walkmove = 29;
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_sound = 18;
constexpr int traceline = 15;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Infected_RiseSound = 8489;
constexpr int MG3_Infected_PrecacheZombie = 8490;
constexpr int MG3_Infected_PrecacheFiend = 8491;
constexpr int VR_Infect_PrecacheDog = 8492;
constexpr int VR_Infect_PrecacheKnight = 8493;
constexpr int VR_Infect_PrecacheHKnight = 8494;
constexpr int VR_Infect_PrecacheShalrath = 8495;
constexpr int MG3_Infected_SetEnemy = 8496;
constexpr int MG3_Infected_Room = 8497;
constexpr int MG3_Infected_DropWeapon = 8498;
constexpr int MG3_Infected_BecomeFiend = 8499;
constexpr int MG3_Infected_BecomeZombie = 8500;
constexpr int VR_Infect_ByName = 8501;
constexpr int VR_Infect_Precache = 8502;
constexpr int VR_Infect_UiCount = 8503;
constexpr int VR_Infect_UiName = 8504;
constexpr int VR_Infect_Toolgun = 8505;
constexpr int VR_Infect_Become = 8506;
constexpr int MG3_Infected_Turn = 8507;
constexpr int MG3_Infected_Mark = 8508;
constexpr int monster_army_infected = 8509;
constexpr int monster_knight_infected = 8510;
constexpr int monster_enforcer_infected = 8511;
constexpr int MG3_HKnight_Resurrect = 8512;
constexpr int MG3_HKnight_TestRise = 8513;
constexpr int MG3_HKnight_Lie = 8514;
constexpr int MG3_HKnight_RiseStep = 8515;
constexpr int MG3_HKnight_Rise = 8516;
constexpr int monster_hell_knight_infected = 8517;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_infected.qc:301
void ArrayGet_VR_INFECT_ROWS (float __indexg)
{
	QCPP_ENTERF(24936, 2);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 31.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 8.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::VR_INFECT_ROWS_); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::VR_INFECT_ROWS_ + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::VR_INFECT_ROWS_ + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 5); return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 6); return;
					}
				}
				if (__indexg < 12.0f)
				{
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 8); return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 9); return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 10); return;
					}
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 11); return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 13); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 14); return;
				}
			}
			if (__indexg < 23.0f)
			{
				if (__indexg < 19.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 15); return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 16); return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 17); return;
					}
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 20); return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 21); return;
				}
			}
			if (__indexg < 27.0f)
			{
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 22); return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 23); return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 24); return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 25); return;
				}
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 28); return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 29); return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 38.0f)
			{
				if (__indexg < 34.0f)
				{
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 30); return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 31); return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG(g::VR_INFECT_ROWS_ + 32); return;
					}
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 33); return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 34); return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 35); return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 36); return;
				}
			}
			if (__indexg < 42.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 39); return;
				}
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 40); return;
				}
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 42); return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 44); return;
			}
		}
		if (__indexg < 53.0f)
		{
			if (__indexg < 49.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 45); return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 46); return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG(g::VR_INFECT_ROWS_ + 47); return;
				}
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 48); return;
			}
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 49); return;
			}
			if (__indexg < 51.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 50); return;
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 51); return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 52); return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 53); return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 54); return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG(g::VR_INFECT_ROWS_ + 55); return;
			}
		}
		if (__indexg < 57.0f)
		{
			QCPP_RETURNG(g::VR_INFECT_ROWS_ + 56); return;
		}
		if (__indexg < 58.0f)
		{
			QCPP_RETURNG(g::VR_INFECT_ROWS_ + 57); return;
		}
		if (__indexg < 59.0f)
		{
			QCPP_RETURNG(g::VR_INFECT_ROWS_ + 58); return;
		}
		if (__indexg < 60.0f)
		{
			QCPP_RETURNG(g::VR_INFECT_ROWS_ + 59); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 60.0f));
	QCPP_RETURNG(g::VR_INFECT_ROWS_ + 59); return;
}


// vr_mg3_infected.qc:66
int MG3_Infected_RiseSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_RiseSound, 4);
	// return VR_SoundOr("owned/mg3/infected/death1_rev.wav", "hknight/sight1.wav", "sound/owned/mg3/infected/death1_rev.wav");
	I(OFS_PARM0) = QSTR(62984, "owned/mg3/infected/death1_rev.wav");
	I(OFS_PARM1) = QSTR(53639, "hknight/sight1.wav");
	I(OFS_PARM2) = QSTR(62985, "sound/owned/mg3/infected/death1_rev.wav");
	QCPP_CALL(400356, 3, qct::VR_SoundOr);
	return I(OFS_RETURN);
}

// vr_mg3_infected.qc:71
void MG3_Infected_PrecacheZombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_PrecacheZombie, 2);
	// precache_model("progs/zombie.mdl");
	I(OFS_PARM0) = QSTR(55615, "progs/zombie.mdl");
	QCPP_BUILTIN(400359, 1, 19); // precache_model
	// precache_model("progs/h_zombie.mdl");
	I(OFS_PARM0) = QSTR(53720, "progs/h_zombie.mdl");
	QCPP_BUILTIN(400361, 1, 19); // precache_model
	// precache_model("progs/zom_gib.mdl");
	I(OFS_PARM0) = QSTR(55616, "progs/zom_gib.mdl");
	QCPP_BUILTIN(400363, 1, 19); // precache_model
	// precache_sound("zombie/z_idle.wav");
	I(OFS_PARM0) = QSTR(53636, "zombie/z_idle.wav");
	QCPP_BUILTIN(400365, 1, 18); // precache_sound
	// precache_sound("zombie/z_idle1.wav");
	I(OFS_PARM0) = QSTR(55617, "zombie/z_idle1.wav");
	QCPP_BUILTIN(400367, 1, 18); // precache_sound
	// precache_sound("zombie/z_shot1.wav");
	I(OFS_PARM0) = QSTR(55618, "zombie/z_shot1.wav");
	QCPP_BUILTIN(400369, 1, 18); // precache_sound
	// precache_sound("zombie/z_gib.wav");
	I(OFS_PARM0) = QSTR(55619, "zombie/z_gib.wav");
	QCPP_BUILTIN(400371, 1, 18); // precache_sound
	// precache_sound("zombie/z_pain.wav");
	I(OFS_PARM0) = QSTR(55620, "zombie/z_pain.wav");
	QCPP_BUILTIN(400373, 1, 18); // precache_sound
	// precache_sound("zombie/z_pain1.wav");
	I(OFS_PARM0) = QSTR(55621, "zombie/z_pain1.wav");
	QCPP_BUILTIN(400375, 1, 18); // precache_sound
	// precache_sound("zombie/z_fall.wav");
	I(OFS_PARM0) = QSTR(55622, "zombie/z_fall.wav");
	QCPP_BUILTIN(400377, 1, 18); // precache_sound
	// precache_sound("zombie/z_miss.wav");
	I(OFS_PARM0) = QSTR(55197, "zombie/z_miss.wav");
	QCPP_BUILTIN(400379, 1, 18); // precache_sound
	// precache_sound("zombie/z_hit.wav");
	I(OFS_PARM0) = QSTR(55623, "zombie/z_hit.wav");
	QCPP_BUILTIN(400381, 1, 18); // precache_sound
	// precache_sound("zombie/idle_w2.wav");
	I(OFS_PARM0) = QSTR(55624, "zombie/idle_w2.wav");
	QCPP_BUILTIN(400383, 1, 18); // precache_sound
	// precache_sound("player/udeath.wav");
	I(OFS_PARM0) = QSTR(53745, "player/udeath.wav");
	QCPP_BUILTIN(400385, 1, 18); // precache_sound
	// };
}

// vr_mg3_infected.qc:89
void MG3_Infected_PrecacheFiend ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_PrecacheFiend, 2);
	// precache_model("progs/demon.mdl");
	I(OFS_PARM0) = QSTR(55468, "progs/demon.mdl");
	QCPP_BUILTIN(400388, 1, 19); // precache_model
	// precache_model("progs/h_demon.mdl");
	I(OFS_PARM0) = QSTR(53708, "progs/h_demon.mdl");
	QCPP_BUILTIN(400390, 1, 19); // precache_model
	// precache_sound("demon/ddeath.wav");
	I(OFS_PARM0) = QSTR(55572, "demon/ddeath.wav");
	QCPP_BUILTIN(400392, 1, 18); // precache_sound
	// precache_sound("demon/dhit2.wav");
	I(OFS_PARM0) = QSTR(55573, "demon/dhit2.wav");
	QCPP_BUILTIN(400394, 1, 18); // precache_sound
	// precache_sound("demon/djump.wav");
	I(OFS_PARM0) = QSTR(55574, "demon/djump.wav");
	QCPP_BUILTIN(400396, 1, 18); // precache_sound
	// precache_sound("demon/dpain1.wav");
	I(OFS_PARM0) = QSTR(55575, "demon/dpain1.wav");
	QCPP_BUILTIN(400398, 1, 18); // precache_sound
	// precache_sound("demon/idle1.wav");
	I(OFS_PARM0) = QSTR(55576, "demon/idle1.wav");
	QCPP_BUILTIN(400400, 1, 18); // precache_sound
	// precache_sound("demon/sight2.wav");
	I(OFS_PARM0) = QSTR(53632, "demon/sight2.wav");
	QCPP_BUILTIN(400402, 1, 18); // precache_sound
	// precache_sound("player/udeath.wav");
	I(OFS_PARM0) = QSTR(53745, "player/udeath.wav");
	QCPP_BUILTIN(400404, 1, 18); // precache_sound
	// };
}

// vr_mg3_infected.qc:102
void VR_Infect_PrecacheDog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheDog, 2);
	// precache_model("progs/h_dog.mdl");
	I(OFS_PARM0) = QSTR(53707, "progs/h_dog.mdl");
	QCPP_BUILTIN(400407, 1, 19); // precache_model
	// precache_model("progs/dog.mdl");
	I(OFS_PARM0) = QSTR(55469, "progs/dog.mdl");
	QCPP_BUILTIN(400409, 1, 19); // precache_model
	// precache_sound("dog/dattack1.wav");
	I(OFS_PARM0) = QSTR(55568, "dog/dattack1.wav");
	QCPP_BUILTIN(400411, 1, 18); // precache_sound
	// precache_sound("dog/ddeath.wav");
	I(OFS_PARM0) = QSTR(55569, "dog/ddeath.wav");
	QCPP_BUILTIN(400413, 1, 18); // precache_sound
	// precache_sound("dog/dpain1.wav");
	I(OFS_PARM0) = QSTR(55570, "dog/dpain1.wav");
	QCPP_BUILTIN(400415, 1, 18); // precache_sound
	// precache_sound("dog/dsight.wav");
	I(OFS_PARM0) = QSTR(53637, "dog/dsight.wav");
	QCPP_BUILTIN(400417, 1, 18); // precache_sound
	// precache_sound("dog/idle.wav");
	I(OFS_PARM0) = QSTR(55571, "dog/idle.wav");
	QCPP_BUILTIN(400419, 1, 18); // precache_sound
	// };
}

// vr_mg3_infected.qc:113
void VR_Infect_PrecacheKnight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheKnight, 2);
	// precache_model("progs/knight.mdl");
	I(OFS_PARM0) = QSTR(55473, "progs/knight.mdl");
	QCPP_BUILTIN(400422, 1, 19); // precache_model
	// precache_model("progs/h_knight.mdl");
	I(OFS_PARM0) = QSTR(53711, "progs/h_knight.mdl");
	QCPP_BUILTIN(400424, 1, 19); // precache_model
	// precache_sound("knight/kdeath.wav");
	I(OFS_PARM0) = QSTR(55557, "knight/kdeath.wav");
	QCPP_BUILTIN(400426, 1, 18); // precache_sound
	// precache_sound("knight/khurt.wav");
	I(OFS_PARM0) = QSTR(55558, "knight/khurt.wav");
	QCPP_BUILTIN(400428, 1, 18); // precache_sound
	// precache_sound("knight/ksight.wav");
	I(OFS_PARM0) = QSTR(53629, "knight/ksight.wav");
	QCPP_BUILTIN(400430, 1, 18); // precache_sound
	// precache_sound("knight/sword1.wav");
	I(OFS_PARM0) = QSTR(54513, "knight/sword1.wav");
	QCPP_BUILTIN(400432, 1, 18); // precache_sound
	// precache_sound("knight/sword2.wav");
	I(OFS_PARM0) = QSTR(54237, "knight/sword2.wav");
	QCPP_BUILTIN(400434, 1, 18); // precache_sound
	// precache_sound("knight/idle.wav");
	I(OFS_PARM0) = QSTR(55559, "knight/idle.wav");
	QCPP_BUILTIN(400436, 1, 18); // precache_sound
	// };
}

// vr_mg3_infected.qc:125
void VR_Infect_PrecacheHKnight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheHKnight, 2);
	// precache_model("progs/hknight.mdl");
	I(OFS_PARM0) = QSTR(55472, "progs/hknight.mdl");
	QCPP_BUILTIN(400439, 1, 19); // precache_model
	// precache_model("progs/k_spike.mdl");
	I(OFS_PARM0) = QSTR(55560, "progs/k_spike.mdl");
	QCPP_BUILTIN(400441, 1, 19); // precache_model
	// precache_model("progs/h_hellkn.mdl");
	I(OFS_PARM0) = QSTR(53710, "progs/h_hellkn.mdl");
	QCPP_BUILTIN(400443, 1, 19); // precache_model
	// precache_sound("hknight/attack1.wav");
	I(OFS_PARM0) = QSTR(55561, "hknight/attack1.wav");
	QCPP_BUILTIN(400445, 1, 18); // precache_sound
	// precache_sound("hknight/death1.wav");
	I(OFS_PARM0) = QSTR(55562, "hknight/death1.wav");
	QCPP_BUILTIN(400447, 1, 18); // precache_sound
	// precache_sound("hknight/pain1.wav");
	I(OFS_PARM0) = QSTR(55563, "hknight/pain1.wav");
	QCPP_BUILTIN(400449, 1, 18); // precache_sound
	// precache_sound("hknight/sight1.wav");
	I(OFS_PARM0) = QSTR(53639, "hknight/sight1.wav");
	QCPP_BUILTIN(400451, 1, 18); // precache_sound
	// precache_sound("hknight/hit.wav");
	I(OFS_PARM0) = QSTR(55564, "hknight/hit.wav");
	QCPP_BUILTIN(400453, 1, 18); // precache_sound
	// precache_sound("hknight/slash1.wav");
	I(OFS_PARM0) = QSTR(55565, "hknight/slash1.wav");
	QCPP_BUILTIN(400455, 1, 18); // precache_sound
	// precache_sound("hknight/idle.wav");
	I(OFS_PARM0) = QSTR(55566, "hknight/idle.wav");
	QCPP_BUILTIN(400457, 1, 18); // precache_sound
	// precache_sound("hknight/grunt.wav");
	I(OFS_PARM0) = QSTR(55567, "hknight/grunt.wav");
	QCPP_BUILTIN(400459, 1, 18); // precache_sound
	// precache_sound("knight/sword1.wav");
	I(OFS_PARM0) = QSTR(54513, "knight/sword1.wav");
	QCPP_BUILTIN(400461, 1, 18); // precache_sound
	// precache_sound("knight/sword2.wav");
	I(OFS_PARM0) = QSTR(54237, "knight/sword2.wav");
	QCPP_BUILTIN(400463, 1, 18); // precache_sound
	// };
}

// vr_mg3_infected.qc:142
void VR_Infect_PrecacheShalrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheShalrath, 2);
	// precache_model("progs/shalrath.mdl");
	I(OFS_PARM0) = QSTR(55477, "progs/shalrath.mdl");
	QCPP_BUILTIN(400466, 1, 19); // precache_model
	// precache_model("progs/h_shal.mdl");
	I(OFS_PARM0) = QSTR(53715, "progs/h_shal.mdl");
	QCPP_BUILTIN(400468, 1, 19); // precache_model
	// precache_model("progs/v_spike.mdl");
	I(OFS_PARM0) = QSTR(55604, "progs/v_spike.mdl");
	QCPP_BUILTIN(400470, 1, 19); // precache_model
	// precache_sound("shalrath/attack.wav");
	I(OFS_PARM0) = QSTR(55605, "shalrath/attack.wav");
	QCPP_BUILTIN(400472, 1, 18); // precache_sound
	// precache_sound("shalrath/attack2.wav");
	I(OFS_PARM0) = QSTR(55606, "shalrath/attack2.wav");
	QCPP_BUILTIN(400474, 1, 18); // precache_sound
	// precache_sound("shalrath/death.wav");
	I(OFS_PARM0) = QSTR(55607, "shalrath/death.wav");
	QCPP_BUILTIN(400476, 1, 18); // precache_sound
	// precache_sound("shalrath/idle.wav");
	I(OFS_PARM0) = QSTR(55608, "shalrath/idle.wav");
	QCPP_BUILTIN(400478, 1, 18); // precache_sound
	// precache_sound("shalrath/pain.wav");
	I(OFS_PARM0) = QSTR(55609, "shalrath/pain.wav");
	QCPP_BUILTIN(400480, 1, 18); // precache_sound
	// precache_sound("shalrath/sight.wav");
	I(OFS_PARM0) = QSTR(53654, "shalrath/sight.wav");
	QCPP_BUILTIN(400482, 1, 18); // precache_sound
	// };
}

// vr_mg3_infected.qc:157
void MG3_Infected_SetEnemy (int xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_SetEnemy, 3);
	const Ent self = game::self ();
	int t1 = I(86367); // (read before written on a path: the VM's slot)
	int f, t0;
	// if(!self.enemy || self.enemy.classname != xClass)
	t0 = QI(QCPP_ENOT(self->enemy));
	if (!t0)
	{
		t1 = QI(QCPP_SNE(E(self->enemy)->classname, xClass));
	}
	if (QF(t0) || QF(t1))
	{
		// return;
		return;
	}
	// entity f = VR_Player();
	f = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(f != world && f.health <= 0)
	for (;;)
	{
		frame.loop (2);
		t0 = QI(f != G->world.ofs ());
		if (t0)
		{
			t1 = QI(E(f)->health <= 0.0f);
		}
		if (!(QF(t0) && QF(t1))) break;
		// f = VR_NextPlayer(f);
		f = QBUILTINI(qb::find, f, fld::classname, QSTR(53483, "player"));
	}
	// }
	// if(f != world)
	if (f != G->world.ofs ())
	{
		// if(self.enemy.enemy == self)
		if (E(self->enemy)->enemy == G->self)
		{
			// self.enemy.enemy = f;
			Ent (self->enemy).set (&qfields::enemy, Ent (f));
		}
		// self.enemy = f;
		self.set (&qfields::enemy, Ent (f));
	}
	// };
}

// vr_mg3_infected.qc:182
float MG3_Infected_Room (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_Room, 2);
	const Ent self = game::self ();
	float oldFlags, side, lift, room;
	glm::vec3 at;
	// float oldFlags = self.flags;
	oldFlags = self->flags;
	// for(side = 0; side < 5; side = side + 1)
	side = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(side < 5.0f)) break;
		// vector at = xAt;
		at = xAt;
		// if(side == 1) { at_x = at_x + 24; }
		switch (qcpp_case(side))
		{
		case 1:
			at.x = at.x + 24.0f;
			// else if(side == 2) { at_x = at_x - 24; }
			break;
		case 2:
			at.x = at.x - 24.0f;
			// else if(side == 3) { at_y = at_y + 24; }
			break;
		case 3:
			at.y = at.y + 24.0f;
			// else if(side == 4) { at_y = at_y - 24; }
			break;
		case 4:
			at.y = at.y - 24.0f;
			break;
		}
		// for(lift = 0; lift < 4; lift = lift + 1)
		lift = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(lift < 4.0f)) break;
			// setorigin(self, at + '0 0 8' * lift);
			QBUILTIN(qb::setorigin, G->self, at + (glm::vec3(0.0f, 0.0f, 8.0f) * lift));
			// self.flags = self.flags | FL_ONGROUND | FL_PARTIALGROUND;
			self.set (&qfields::flags, (float)((int)(float)((int)self->flags | (int)G->FL_ONGROUND_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
			// float room = walkmove(0, 0);
			room = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
			// self.flags = oldFlags;
			self.set (&qfields::flags, oldFlags);
			// if(room)
			if (room != 0.0f)
			{
				// return TRUE;
				return G->TRUE_;
			}
			// }
			lift = lift + 1.0f;
		}
		// }
		side = side + 1.0f;
	}
	// setorigin(self, xAt);
	QBUILTIN(qb::setorigin, G->self, xAt);
	// return FALSE;
	return 0.0f;
}

// vr_mg3_infected.qc:214
void MG3_Infected_DropWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_DropWeapon, 4);
	const Ent self = game::self ();
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float t2 = F(86377); // (read before written on a path: the VM's slot)
	float before, t0;
	// float before = vr_mg3_infected_drops;
	before = G->vr_mg3_infected_drops;
	// if(self.vr_ag)
	if (self->vr_ag != 0.0f)
	{
		// VR_AG_Dying();
		qc::VR_AG_Dying();
		// if(self.vr_ag_kind < 2 || self.vr_wp_had) { VR_AG_SoldierDrop(); } // (the gun holders: VR_AM_GUN_KINDS)
		if ((self->vr_ag_kind < 2.0f) || self->vr_wp_had)
		{
			qc::VR_AG_SoldierDrop();
		}
		// VR_AgArmor_Shed(self, self.health);
		qc::VR_AgArmor_Shed(G->self.ofs (), self->health);
		// self.vr_ag = 0;
		self.set (&qfields::vr_ag, 0.0f);
		// self.vr_agr = 0;
		self.set (&qfields::vr_agr, 0.0f);
		// self.vr_attrs = self.vr_attrs - (self.vr_attrs & VR_ATTR_ELITE);
		t0 = self->vr_attrs - (float)((int)self->vr_attrs & (int)G->VR_ATT_DAGGER_);
		self.set (&qfields::vr_attrs, t0);
		// self.vr_hum_look = 0;
		self.set (&qfields::vr_hum_look, 0.0f);
		// vr_mg3_infected_drops++;
		G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
		// else if(self.classname == "monster_army")
	}
	else if (QCPP_SEQ(self->classname, QSTR(53651, "monster_army")))
	{
		// VR_DropEnemyGun(WID_GRUNTGUN);
		qc::VR_DropEnemyGun(15.0f);
		// vr_mg3_infected_drops++;
		G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
		// else if(self.classname == "monster_enforcer")
	}
	else if (QCPP_SEQ(self->classname, QSTR(53646, "monster_enforcer")))
	{
		// VR_DropEnemyGun(WID_ENFRIFLE);
		qc::VR_DropEnemyGun(16.0f);
		// vr_mg3_infected_drops++;
		G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
		// else if((self.classname == "monster_knight" || self.classname == "monster_hell_knight") &&
	}
	else
	{
		t0 = QCPP_SEQ(self->classname, QSTR(53524, "monster_knight"));
		if (!QI(t0))
		{
			t1 = QCPP_SEQ(self->classname, QSTR(53638, "monster_hell_knight"));
		}
		t0 = t0 || t1;
		if (QI(t0))
		{
			// !(!VR_OtherFlags() && (self.spawnflags & 2))) // (a statue has none: knight_die's test)
			t1 = !qc::VR_OtherFlags();
			if (QI(t1))
			{
				t2 = (float)((int)self->spawnflags & (int)2.0f);
			}
			t1 = !(t1 && t2);
		}
		if (t0 && t1)
		{
			// VR_DropKnightSword(self.classname == "monster_hell_knight");
			qc::VR_DropKnightSword(float(QCPP_SEQ(self->classname, QSTR(53638, "monster_hell_knight"))));
			// vr_mg3_infected_drops++;
			G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
		}
		// if(vr_mg3_infected_drops > before)
	}
	if (G->vr_mg3_infected_drops > before)
	{
		// dprint(sprintf("mg3: the infected %s drops his weapon as he turns\n", self.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62986, "mg3: the infected %s drops his weapon as he turns\n"), self->classname.bits ()));
	}
	// };
}

// vr_mg3_infected.qc:255
void MG3_Infected_BecomeFiend ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_BecomeFiend, 3);
	const Ent self = game::self ();
	// setmodel(self, "progs/demon.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55468, "progs/demon.mdl"));
	// setsize(self, '-16 -16 -24', '16 16 24'); // (monster_demon1's)
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 24.0f));
	// self.noise = "demon/sight2.wav";
	self.set (&qfields::noise, game::Str (QSTR(53632, "demon/sight2.wav")));
	// self.health = 300;
	self.set (&qfields::health, 300.0f);
	// self.max_health = 300;
	self.set (&qfields::max_health, 300.0f);
	// self.th_stand = demon1_stand1;
	self.set (&qfields::th_stand, G->demon1_stand1);
	// self.th_walk = demon1_walk1;
	self.set (&qfields::th_walk, G->demon1_walk1);
	// self.th_run = demon1_run1;
	self.set (&qfields::th_run, G->demon1_run1);
	// self.th_die = demon_die;
	self.set (&qfields::th_die, G->demon_die);
	// self.th_melee = Demon_MeleeAttack;
	self.set (&qfields::th_melee, G->Demon_MeleeAttack);
	// self.th_missile = demon1_jump1;
	self.set (&qfields::th_missile, G->demon1_jump1);
	// self.th_pain = demon1_pain;
	self.set (&qfields::th_pain, G->demon1_pain);
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_demon, MG3_DEMON_DEATH9, MG3_DEMON_DEATH1, -1, -1);
	qc::VR_Knockdown_SetupReverse(G->cvarh_vr_knockdown_chance_demon, G->MG3_DEMON_DEATH9_, G->MG3_DEMON_DEATH1_, -1.0f, -1.0f);
	// };
}

// vr_mg3_infected.qc:272
void MG3_Infected_BecomeZombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_BecomeZombie, 3);
	const Ent self = game::self ();
	// setmodel(self, "progs/zombie.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55615, "progs/zombie.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 24'); // (monster_zombie's)
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 24.0f));
	// self.noise = "zombie/z_idle.wav";
	self.set (&qfields::noise, game::Str (QSTR(53636, "zombie/z_idle.wav")));
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// self.max_health = 60;
	self.set (&qfields::max_health, 60.0f);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	self.set (&qfields::th_walk, G->zombie_walk1);
	// self.th_run = zombie_run1;
	self.set (&qfields::th_run, G->zombie_run1);
	// self.th_die = zombie_die;
	self.set (&qfields::th_die, G->zombie_die);
	// self.th_missile = zombie_missile;
	self.set (&qfields::th_missile, G->zombie_missile);
	// self.th_melee = world.th_melee; // (none: the zombie's flesh is its missile)
	self.set (&qfields::th_melee, E(G->world)->th_melee);
	// self.th_pain = zombie_pain;
	self.set (&qfields::th_pain, G->zombie_pain);
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, MG3_ZOMBIE_PAINE12, zombie_paine13);
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_zombie, G->MG3_ZOMBIE_PAINE12_, G->zombie_paine13.num ());
	// };
}

// vr_mg3_infected.qc:317
float VR_Infect_ByName (int xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_ByName, 1);
	float i;
	bool t0;
	// for(float i = 0; i < VR_INFECT_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 10.0f)) break;
		// if(VR_INFECT_ROWS[i].name == xName) { return i; }
		t0 = QCPP_SEQ((qc::ArrayGet_VR_INFECT_ROWS(i * 6.0f), I(OFS_RETURN)), xName);
		if (t0)
		{
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_mg3_infected.qc:327
void VR_Infect_Precache (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_Precache, 4);
	float t0;
	int f;
	// if(xRow <= 0 || xRow >= VR_INFECT_N) { return; }
	if ((xRow <= 0.0f) || (xRow >= 10.0f))
	{
		return;
	}
	// void() f = VR_INFECT_ROWS[xRow].precache;
	f = (qc::ArrayGet_VR_INFECT_ROWS((xRow * 6.0f) + 2.0f), I(OFS_RETURN));
	// f();
	QCALLD(f);
	// if(VR_INFECT_ROWS[xRow].fallback) { VR_Infect_Precache(VR_INFECT_ROWS[xRow].fallback); }
	t0 = (qc::ArrayGet_VR_INFECT_ROWS((xRow * 6.0f) + 5.0f), F(OFS_RETURN)) != 0.0f;
	if (QI(t0))
	{
		qc::VR_Infect_Precache((qc::ArrayGet_VR_INFECT_ROWS((xRow * 6.0f) + 5.0f), F(OFS_RETURN)));
	}
	// precache_sound("player/udeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// };
}

// vr_mg3_infected.qc:336
float VR_Infect_UiCount ()
{
	const FnFrame frame (fnum::VR_Infect_UiCount, 1);
	// float() VR_Infect_UiCount = { return VR_INFECT_N; };
	return 10.0f;
}

// vr_mg3_infected.qc:337
int VR_Infect_UiName (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_UiName, 3);
	// string(float xRow) VR_Infect_UiName = { return VR_INFECT_ROWS[max(0, min(VR_INFECT_N - 1, xRow))].name; };
	F(OFS_RETURN) = qbi::min_(9.0f, xRow);
	return (qc::ArrayGet_VR_INFECT_ROWS(qbi::max_(0.0f, F(OFS_RETURN)) * 6.0f), I(OFS_RETURN));
}

// vr_mg3_infected.qc:342
void VR_Infect_Toolgun (int e, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_Toolgun, 2);
	// xRow = max(0, min(VR_INFECT_N - 1, floor(xRow)));
	F(OFS_RETURN) = qbi::floor(xRow);
	xRow = qbi::max_(0.0f, qbi::min_(9.0f, F(OFS_RETURN)));
	// e.vr_mg3_infected = xRow;
	Ent (e).set (&qfields::vr_mg3_infected, xRow);
	// VR_Infect_Precache(xRow);
	qc::VR_Infect_Precache(xRow);
	// if(xRow) { dprint(sprintf("infect: toolgun: %s infected with %s\n", e.classname, VR_INFECT_ROWS[xRow].name)); }
	if (xRow != 0.0f)
	{
		qc::ArrayGet_VR_INFECT_ROWS(xRow * 6.0f);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62988, "infect: toolgun: %s infected with %s\n"), E(e)->classname.bits (), F(OFS_RETURN)));
	}
	// };
}

// vr_mg3_infected.qc:351
void VR_Infect_Become (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_Become, 3);
	float monsters;
	int f;
	// self.classname = VR_INFECT_ROWS[xRow].classname;
	qc::ArrayGet_VR_INFECT_ROWS((xRow * 6.0f) + 1.0f);
	game::self ().set (&qfields::classname, game::Str (I(OFS_RETURN)));
	// self.th_melee = world.th_melee;
	game::self ().set (&qfields::th_melee, E(G->world)->th_melee);
	// self.th_missile = world.th_missile;
	game::self ().set (&qfields::th_missile, E(G->world)->th_missile);
	// self.th_vrshove = world.th_vrshove; // (the grunt's and the enforcer's shove: vr_enemyshove.qc)
	game::self ().set (&qfields::th_vrshove, E(G->world)->th_vrshove);
	// void() f = VR_INFECT_ROWS[xRow].become;
	f = (qc::ArrayGet_VR_INFECT_ROWS((xRow * 6.0f) + 3.0f), I(OFS_RETURN));
	// if(xRow == MG3_INFECTED_ZOMBIE || xRow == MG3_INFECTED_FIEND)
	if ((xRow == G->TRUE_) || (xRow == G->VR_ATT_DAGGER_))
	{
		// f();
		QCALLD(f);
		// };
		return;
	}
	// float monsters = total_monsters;
	monsters = G->total_monsters;
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// f();
	QCALLD(f);
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// total_monsters = monsters;
	G->total_monsters = monsters;
	// self.think = SUB_Null;
	game::self ().set (&qfields::think, G->SUB_Null);
	// self.nextthink = 0;
	game::self ().set (&qfields::nextthink, 0.0f);
	// self.max_health = self.health;
	game::self ().set (&qfields::max_health, E(G->self)->health);
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.flags = self.flags | FL_MONSTER;
	game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 25.0f));
	// self.use = monster_use;
	game::self ().set (&qfields::use, G->monster_use);
	// if(!self.yaw_speed) { self.yaw_speed = 20; }
	if (!QI(E(G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	// };
}

// vr_mg3_infected.qc:383
void MG3_Infected_Turn (int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_Turn, 5);
	float kind, wasDown, row, room, t1;
	int t2;
	glm::vec3 oldMins, ternary, oldMaxs, ternary_77511, at, newMins, newMaxs;
	// float kind = self.vr_mg3_infected;
	kind = E(G->self)->vr_mg3_infected;
	// float wasDown = self.vr_knockdown != 0; // (knocked down: his origin his ragdoll's pelvis, on the floor)
	wasDown = E(G->self)->vr_knockdown != 0.0f;
	// vector oldMins = wasDown ? self.vr_kd_mins : self.mins; // (the box he stood in: knocked down, the one he had standing)
	if (wasDown != 0.0f)
	{
		ternary = E(G->self)->vr_kd_mins;
	}
	else
	{
		ternary = E(G->self)->mins;
	}
	oldMins = ternary;
	// vector oldMaxs = wasDown ? self.vr_kd_maxs : self.maxs;
	if (wasDown != 0.0f)
	{
		ternary_77511 = E(G->self)->vr_kd_maxs;
	}
	else
	{
		ternary_77511 = E(G->self)->maxs;
	}
	oldMaxs = ternary_77511;
	// self.vr_mg3_infected = 0;
	game::self ().set (&qfields::vr_mg3_infected, 0.0f);
	// self.enemy = attacker;
	game::self ().set (&qfields::enemy, Ent (attacker));
	// vr_mg3_infected_turned = vr_mg3_infected_turned + 1;
	G->vr_mg3_infected_turned = G->vr_mg3_infected_turned + 1.0f;
	// MG3_Infected_DropWeapon(); // (before the new body: his class and spawnflags still the old monster's)
	qc::MG3_Infected_DropWeapon();
	// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
	// if(self.classname == "monster_army")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53651, "monster_army")))
	{
		// ThrowGib("progs/h_guard.mdl", self.health);
		qc::ThrowGib(QSTR(53705, "progs/h_guard.mdl"), E(G->self)->health);
	}
	// ThrowGib("progs/gib1.mdl", self.health);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
	// ThrowGib("progs/gib2.mdl", self.health);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
	// if(vr_decap_ent == self)
	if (G->vr_decap_ent == G->self)
	{
		// vr_decap_ent = world;
		G->vr_decap_ent = G->world;
	}
	// self.vr_decap_died = 0;
	game::self ().set (&qfields::vr_decap_died, 0.0f);
	// self.vr_headless = 0;
	game::self ().set (&qfields::vr_headless, 0.0f);
	// self.vr_limbcut = 0;
	game::self ().set (&qfields::vr_limbcut, 0.0f);
	// self.vr_corpse = 0;
	game::self ().set (&qfields::vr_corpse, 0.0f);
	// self.vr_corpse_dying = 0;
	game::self ().set (&qfields::vr_corpse_dying, 0.0f);
	// self.vr_knockdown = 0;
	game::self ().set (&qfields::vr_knockdown, 0.0f);
	// self.deadflag = DEAD_NO;
	game::self ().set (&qfields::deadflag, 0.0f);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.spawnflags = 0;
	game::self ().set (&qfields::spawnflags, 0.0f);
	// self.frame = 0;
	game::self ().set (&qfields::frame, 0.0f);
	// self.skin = 0;
	game::self ().set (&qfields::skin, 0.0f);
	// self.angles_x = 0;
	QSETF(G->self, fld::angles_x, 400903, 0.0f);
	// self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 400905, 0.0f);
	// self.pain_finished = time + 1;
	game::self ().set (&qfields::pain_finished, G->time + 1.0f);
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// vector at = self.origin;
	at = E(G->self)->origin;
	// float row = kind;
	row = kind;
	// float room = FALSE;
	room = 0.0f;
	// while(row > 0 && row < VR_INFECT_N)
	for (;;)
	{
		frame.loop (4);
		if (!((row > 0.0f) && (row < 10.0f))) break;
		// VR_Infect_Become(row);
		qc::VR_Infect_Become(row);
		// setorigin(self, at);
		QBUILTIN(qb::setorigin, G->self, at);
		// MG3_Infected_SetEnemy(self.classname);
		qc::MG3_Infected_SetEnemy(QI(E(G->self)->classname.bits ()));
		// if(wasDown)
		if (wasDown != 0.0f)
		{
			// traceline(self.origin + '0 0 8', self.origin - '0 0 64', TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f), E(G->self)->origin - glm::vec3(0.0f, 0.0f, 64.0f), G->TRUE_, G->self);
			// if(!trace_startsolid)
			if (!QI(G->trace_startsolid))
			{
				// setorigin(self, trace_endpos + '0 0 1' * (1 - self.mins_z));
				QBUILTIN(qb::setorigin, G->self, G->trace_endpos + (glm::vec3(0.0f, 0.0f, 1.0f) * (1.0f - E(G->self)->mins.z)));
			}
			// room = MG3_Infected_Room(self.origin);
		}
		room = qc::MG3_Infected_Room(E(G->self)->origin);
		// if(!room && oldMaxs_x > 0 && (row == MG3_INFECTED_ZOMBIE || row == MG3_INFECTED_FIEND))
		t2 = QI(oldMaxs.x > 0.0f);
		t1 = (!room) && QF(t2);
		if (QI(t1))
		{
			t2 = QI((row == G->TRUE_) || (row == G->VR_ATT_DAGGER_));
		}
		if (t1 && QF(t2))
		{
			// vector newMins = self.mins, newMaxs = self.maxs;
			newMins = E(G->self)->mins;
			newMaxs = E(G->self)->maxs;
			// setsize(self, oldMins, oldMaxs);
			QBUILTIN(qb::setsize, G->self, oldMins, oldMaxs);
			// room = MG3_Infected_Room(self.origin);
			room = qc::MG3_Infected_Room(E(G->self)->origin);
			// if(!room)
			if (!QI(room))
			{
				// setsize(self, newMins, newMaxs);
				QBUILTIN(qb::setsize, G->self, newMins, newMaxs);
			}
			// if(room || !VR_INFECT_ROWS[row].fallback)
		}
		t1 = room != 0.0f;
		if (!QI(t1))
		{
			t1 = !(qc::ArrayGet_VR_INFECT_ROWS((row * 6.0f) + 5.0f), F(OFS_RETURN));
		}
		if (room || t1)
		{
			// break;
			break;
		}
		// row = VR_INFECT_ROWS[row].fallback;
		row = (qc::ArrayGet_VR_INFECT_ROWS((row * 6.0f) + 5.0f), F(OFS_RETURN));
	}
	// }
	// if(!room)
	if (!QI(room))
	{
		// self.health = -100;
		game::self ().set (&qfields::health, -100.0f);
		// Killed(self, attacker);
		qc::Killed(G->self.ofs (), attacker);
		// return;
		return;
	}
	// if(row == MG3_INFECTED_FIEND)
	if (row == G->VR_ATT_DAGGER_)
	{
		// demon1_pain1();
		qc::demon1_pain1();
		// else if(row == MG3_INFECTED_ZOMBIE)
	}
	else if (row == G->TRUE_)
	{
		// zombie_paina1();
		qc::zombie_paina1();
		// else
		// if(VR_INFECT_ROWS[row].rise != "") { sound(self, CHAN_VOICE, VR_INFECT_ROWS[row].rise, 1, ATTN_NORM); }
	}
	else
	{
		t1 = QCPP_SNE((qc::ArrayGet_VR_INFECT_ROWS((row * 6.0f) + 4.0f), I(OFS_RETURN)), QSTR(53425, ""));
		if (QI(t1))
		{
			qc::ArrayGet_VR_INFECT_ROWS((row * 6.0f) + 4.0f);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		}
		// self.th_run();
		QCALLD(E(G->self)->th_run);
		// dprint(sprintf("infect: rose as %s (row %g of %g)\n", self.classname, row, kind));
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62989, "infect: rose as %s (row %g of %g)\n"), E(G->self)->classname.bits (), row, kind));
	// };
}

// vr_mg3_infected.qc:492
void MG3_Infected_Mark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_Mark, 2);
	// VR_Infect_Precache(self.vr_mg3_infected);
	F(OFS_PARM0) = E(G->self)->vr_mg3_infected;
	QCPP_CALL(401025, 1, qct::VR_Infect_Precache);
	// };
}

/*QUAKED monster_army_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected grunt. 30 health, a grunt's shotgun; killed, he bursts and gets up as a zombie
(counted once, as the zombie).
*/
// vr_mg3_infected.qc:501
void monster_army_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_army_infected, 3);
	// self.vr_mg3_infected = MG3_INFECTED_ZOMBIE;
	game::self ().set (&qfields::vr_mg3_infected, G->TRUE_);
	// MG3_Infected_Mark();
	qc::MG3_Infected_Mark();
	// self.classname = "monster_army";
	game::self ().set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// monster_army();
	qc::monster_army();
	// };
}

/*QUAKED monster_knight_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected knight. 75 health, a knight's sword; killed, he bursts and gets up as a zombie
(counted once, as the zombie).
*/
// vr_mg3_infected.qc:513
void monster_knight_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_knight_infected, 3);
	// self.vr_mg3_infected = MG3_INFECTED_ZOMBIE;
	game::self ().set (&qfields::vr_mg3_infected, G->TRUE_);
	// MG3_Infected_Mark();
	qc::MG3_Infected_Mark();
	// self.classname = "monster_knight";
	game::self ().set (&qfields::classname, game::Str (QSTR(53524, "monster_knight")));
	// monster_knight();
	qc::monster_knight();
	// };
}

/*QUAKED monster_enforcer_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected enforcer. 80 health, an enforcer's laser; killed, he bursts and gets up as a fiend
(counted once, as the fiend).
*/
// vr_mg3_infected.qc:525
void monster_enforcer_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_enforcer_infected, 3);
	// self.vr_mg3_infected = MG3_INFECTED_FIEND;
	game::self ().set (&qfields::vr_mg3_infected, G->VR_ATT_DAGGER_);
	// MG3_Infected_Mark();
	qc::MG3_Infected_Mark();
	// self.classname = "monster_enforcer";
	game::self ().set (&qfields::classname, game::Str (QSTR(53646, "monster_enforcer")));
	// monster_enforcer();
	qc::monster_enforcer();
	// };
}

// vr_mg3_infected.qc:535
void MG3_HKnight_Resurrect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_Resurrect, 7);
	// self.th_pain = hknight_pain;
	game::self ().set (&qfields::th_pain, G->hknight_pain);
	// self.th_run = hknight_run1;
	game::self ().set (&qfields::th_run, G->hknight_run1);
	// self.th_stand = hknight_stand1;
	game::self ().set (&qfields::th_stand, G->hknight_stand1);
	// ai_stand();
	qc::ai_stand();
	// };
}

// vr_mg3_infected.qc:544
float MG3_HKnight_TestRise ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_TestRise, 5);
	const Ent self = game::self ();
	int t0;
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(!walkmove(0, 0))
	t0 = QI(QBUILTINF(qb::walkmove, 0.0f, 0.0f));
	if (!t0)
	{
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// sound(self, CHAN_VOICE, MG3_Infected_RiseSound(), 1, ATTN_NORM);
	I(OFS_RETURN) = qc::MG3_Infected_RiseSound();
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	// return TRUE;
	return G->TRUE_;
}

// vr_mg3_infected.qc:557
void MG3_HKnight_Lie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_Lie, 4);
	const Ent self = game::self ();
	float ternary;
	// self.frame = (self.spawnflags & MG3_CORPSE_B) ? MG3_HKNIGHT_DEATHB1 + 8 : MG3_HKNIGHT_DEATH1 + 11;
	if ((float)((int)self->spawnflags & (int)G->IT_LASER_CANNON_) != 0.0f)
	{
		ternary = 62.0f;
	}
	else
	{
		ternary = 53.0f;
	}
	self.set (&qfields::frame, ternary);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.think = MG3_HKnight_Lie;
	self.set (&qfields::think, G->MG3_HKnight_Lie);
	// self.nextthink = time + 9999;
	self.set (&qfields::nextthink, G->time + 9999.0f);
	// };
}

// vr_mg3_infected.qc:567
void MG3_HKnight_RiseStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_RiseStep, 4);
	float first, ternary, d, t0;
	// float first = (self.spawnflags & MG3_CORPSE_B) ? MG3_HKNIGHT_DEATHB1 : MG3_HKNIGHT_DEATH1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->IT_LASER_CANNON_) != 0.0f)
	{
		ternary = G->MG3_HKNIGHT_DEATHB1_;
	}
	else
	{
		ternary = G->IID_V_SPHERE_;
	}
	first = ternary;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = MG3_HKnight_RiseStep;
	game::self ().set (&qfields::think, G->MG3_HKnight_RiseStep);
	// if(self.frame > first)
	if (E(G->self)->frame > first)
	{
		// self.frame = self.frame - 1;
		game::self ().set (&qfields::frame, E(G->self)->frame - 1.0f);
		// if(!(self.spawnflags & MG3_CORPSE_B))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->IT_LASER_CANNON_)))
		{
			// float d = self.frame - MG3_HKNIGHT_DEATH1 + 1;
			d = (E(G->self)->frame - G->IID_V_SPHERE_) + 1.0f;
			// if(d == 9) { ai_forward(-11); }
			if (d == 9.0f)
			{
				qc::ai_forward(-11.0f);
				// return;
				return;
			}
			// else if(d == 8) { ai_forward(-10); }
			if (d == 8.0f)
			{
				qc::ai_forward(-10.0f);
				// return;
				return;
			}
			// else if(d == 3) { ai_forward(-7); }
			if (d == 3.0f)
			{
				qc::ai_forward(-7.0f);
				// return;
				return;
			}
			// else if(d == 2) { ai_forward(-8); }
			if (d == 2.0f)
			{
				qc::ai_forward(-8.0f);
			}
			// return;
		}
		return;
	}
	// if(self.frame == first)
	if (E(G->self)->frame == first)
	{
		// self.frame = 0; // $stand1
		game::self ().set (&qfields::frame, 0.0f);
		// return;
		return;
	}
	// self.frame = 1; // $stand2
	game::self ().set (&qfields::frame, 1.0f);
	// if(!(self.spawnflags & MG3_CORPSE_B))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->IT_LASER_CANNON_)))
	{
		// ai_forward(-10);
		qc::ai_forward(-10.0f);
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & (MG3_CORPSE_A | MG3_CORPSE_B));
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)8454144.0f);
	game::self ().set (&qfields::spawnflags, t0);
	// self.think = hknight_run1;
	game::self ().set (&qfields::think, G->hknight_run1);
	// MG3_HKnight_Resurrect();
	qc::MG3_HKnight_Resurrect();
	// };
}

// vr_mg3_infected.qc:601
void MG3_HKnight_Rise ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_Rise, 1);
	float t0;
	// if(!MG3_HKnight_TestRise())
	t0 = qc::MG3_HKnight_TestRise();
	if (!QI(t0))
	{
		// self.think = MG3_HKnight_Rise;
		game::self ().set (&qfields::think, G->MG3_HKnight_Rise);
		// self.nextthink = time + 5;
		game::self ().set (&qfields::nextthink, G->time + 5.0f);
		// return;
		return;
	}
	// self.th_run = MG3_HKnight_RiseStep; // (rising: woken again or hurt, it goes on rising: HuntTarget thinks th_run)
	game::self ().set (&qfields::th_run, G->MG3_HKnight_RiseStep);
	// self.th_stand = MG3_HKnight_RiseStep;
	game::self ().set (&qfields::th_stand, G->MG3_HKnight_RiseStep);
	// self.pain_finished = time + 1.5;
	game::self ().set (&qfields::pain_finished, G->time + 1.5f);
	// MG3_HKnight_RiseStep();
	qc::MG3_HKnight_RiseStep();
	// };
}

/*QUAKED monster_hell_knight_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected death knight. 250 health, a death knight's sword and flames; killed, he bursts and
gets up as a fiend (counted once, as the fiend). With spawnflags 65536 (MG3's corpse A) or 8388608 (corpse B) he
lies as a corpse, not solid, until his targetname wakes him: then he rises (his death backwards) and fights.
*/
// vr_mg3_infected.qc:620
void monster_hell_knight_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_hell_knight_infected, 3);
	float corpse;
	// self.vr_mg3_infected = MG3_INFECTED_FIEND;
	game::self ().set (&qfields::vr_mg3_infected, G->VR_ATT_DAGGER_);
	// MG3_Infected_Mark();
	qc::MG3_Infected_Mark();
	// self.classname = "monster_hell_knight";
	game::self ().set (&qfields::classname, game::Str (QSTR(53638, "monster_hell_knight")));
	// float corpse = self.spawnflags & (MG3_CORPSE_A | MG3_CORPSE_B);
	corpse = (float)((int)E(G->self)->spawnflags & (int)8454144.0f);
	// monster_hell_knight();
	qc::monster_hell_knight();
	// if(!self.model || !corpse)
	if (QCPP_SNOT(E(G->self)->model) || (!corpse))
	{
		// return; // (removed, or an ordinary one)
		return;
	}
	// precache_sound(MG3_Infected_RiseSound());
	QBUILTIN(qb::precache_sound, QF(qc::MG3_Infected_RiseSound()));
	// self.th_stand = MG3_HKnight_Lie;
	game::self ().set (&qfields::th_stand, G->MG3_HKnight_Lie);
	// self.th_run = MG3_HKnight_Rise;
	game::self ().set (&qfields::th_run, G->MG3_HKnight_Rise);
	// self.th_walk = MG3_HKnight_Lie;
	game::self ().set (&qfields::th_walk, G->MG3_HKnight_Lie);
	// self.th_pain = SUB_NullPain;
	game::self ().set (&qfields::th_pain, G->SUB_NullPain);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_INFECT_ROWS ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_VR_INFECT_ROWS (F(OFS_PARM0));
}
void MG3_Infected_RiseSound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_Infected_RiseSound ();
}
void MG3_Infected_PrecacheZombie ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_PrecacheZombie ();
	QCPP_DONEG();
}
void MG3_Infected_PrecacheFiend ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_PrecacheFiend ();
	QCPP_DONEG();
}
void VR_Infect_PrecacheDog ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_PrecacheDog ();
	QCPP_DONEG();
}
void VR_Infect_PrecacheKnight ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_PrecacheKnight ();
	QCPP_DONEG();
}
void VR_Infect_PrecacheHKnight ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_PrecacheHKnight ();
	QCPP_DONEG();
}
void VR_Infect_PrecacheShalrath ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_PrecacheShalrath ();
	QCPP_DONEG();
}
void MG3_Infected_SetEnemy ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_SetEnemy (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Infected_Room ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Infected_Room (QV(OFS_PARM0));
}
void MG3_Infected_DropWeapon ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_DropWeapon ();
	QCPP_DONEG();
}
void MG3_Infected_BecomeFiend ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_BecomeFiend ();
	QCPP_DONEG();
}
void MG3_Infected_BecomeZombie ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_BecomeZombie ();
	QCPP_DONEG();
}
void VR_Infect_ByName ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Infect_ByName (I(OFS_PARM0));
}
void VR_Infect_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_Precache (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Infect_UiCount ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Infect_UiCount ();
}
void VR_Infect_UiName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Infect_UiName (F(OFS_PARM0));
}
void VR_Infect_Toolgun ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_Toolgun (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Infect_Become ()
{
	float *const qg = qcvm->globals;
	qc::VR_Infect_Become (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Infected_Turn ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_Turn (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Infected_Mark ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Infected_Mark ();
	QCPP_DONEG();
}
void monster_army_infected ()
{
	float *const qg = qcvm->globals;
	qc::monster_army_infected ();
	QCPP_DONEG();
}
void monster_knight_infected ()
{
	float *const qg = qcvm->globals;
	qc::monster_knight_infected ();
	QCPP_DONEG();
}
void monster_enforcer_infected ()
{
	float *const qg = qcvm->globals;
	qc::monster_enforcer_infected ();
	QCPP_DONEG();
}
void MG3_HKnight_Resurrect ()
{
	float *const qg = qcvm->globals;
	qc::MG3_HKnight_Resurrect ();
	QCPP_DONEG();
}
void MG3_HKnight_TestRise ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_HKnight_TestRise ();
}
void MG3_HKnight_Lie ()
{
	float *const qg = qcvm->globals;
	qc::MG3_HKnight_Lie ();
	QCPP_DONEG();
}
void MG3_HKnight_RiseStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_HKnight_RiseStep ();
	QCPP_DONEG();
}
void MG3_HKnight_Rise ()
{
	float *const qg = qcvm->globals;
	qc::MG3_HKnight_Rise ();
	QCPP_DONEG();
}
void monster_hell_knight_infected ()
{
	float *const qg = qcvm->globals;
	qc::monster_hell_knight_infected ();
	QCPP_DONEG();
}
} // namespace qct
