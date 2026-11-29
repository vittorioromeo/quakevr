// world.cpp -- the game code of QuakeC's world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int skin = 31;
constexpr int angles = 19;
constexpr int model = 29;
constexpr int modelindex = 0;
constexpr int frame = 30;
constexpr int colormap = 77;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int vr_pp_type = 547;
constexpr int vr_pp_mask = 548;
} // namespace fld
namespace qb
{
constexpr int cvar_set = 49;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int lightstyle = 31;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// world.qc:2
void main_ ()
{
	QCPP_ENTERF(4631, 2);
	// dprint("main function\n");
	I(OFS_PARM0) = QSTR(61117, "main function\n");
	QCPP_BUILTIN(339377, 1, 22); // dprint
	// precache_sound("misc/menu1.wav");
	I(OFS_PARM0) = QSTR(61118, "misc/menu1.wav");
	QCPP_BUILTIN(339379, 1, 18); // precache_sound
	// precache_sound("misc/menu2.wav");
	I(OFS_PARM0) = QSTR(61119, "misc/menu2.wav");
	QCPP_BUILTIN(339381, 1, 18); // precache_sound
	// precache_sound("misc/menu3.wav");
	I(OFS_PARM0) = QSTR(61120, "misc/menu3.wav");
	QCPP_BUILTIN(339383, 1, 18); // precache_sound
	// precache_sound("ambience/water1.wav");
	I(OFS_PARM0) = QSTR(61121, "ambience/water1.wav");
	QCPP_BUILTIN(339385, 1, 18); // precache_sound
	// precache_sound("ambience/wind2.wav");
	I(OFS_PARM0) = QSTR(61122, "ambience/wind2.wav");
	QCPP_BUILTIN(339387, 1, 18); // precache_sound
	// precache_sound("items/inv3.wav");
	I(OFS_PARM0) = QSTR(54006, "items/inv3.wav");
	QCPP_BUILTIN(339389, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

// world.qc:178
void VR_World_Precache ()
{
	QCPP_ENTERF(4632, 2);
	// precache_sound("vr/splash_small1.wav");
	I(OFS_PARM0) = QSTR(61123, "vr/splash_small1.wav");
	QCPP_BUILTIN(339392, 1, 18); // precache_sound
	// precache_sound("vr/splash_small2.wav");
	I(OFS_PARM0) = QSTR(61124, "vr/splash_small2.wav");
	QCPP_BUILTIN(339394, 1, 18); // precache_sound
	// precache_sound("vr/splash_small3.wav");
	I(OFS_PARM0) = QSTR(61125, "vr/splash_small3.wav");
	QCPP_BUILTIN(339396, 1, 18); // precache_sound
	// precache_sound("vr/splash_small4.wav");
	I(OFS_PARM0) = QSTR(61126, "vr/splash_small4.wav");
	QCPP_BUILTIN(339398, 1, 18); // precache_sound
	// precache_sound("vr/splash_big1.wav");
	I(OFS_PARM0) = QSTR(61127, "vr/splash_big1.wav");
	QCPP_BUILTIN(339400, 1, 18); // precache_sound
	// precache_sound("vr/splash_big2.wav");
	I(OFS_PARM0) = QSTR(61128, "vr/splash_big2.wav");
	QCPP_BUILTIN(339402, 1, 18); // precache_sound
	// precache_sound("vr/splash_big3.wav");
	I(OFS_PARM0) = QSTR(61129, "vr/splash_big3.wav");
	QCPP_BUILTIN(339404, 1, 18); // precache_sound
	// precache_sound("vr/splash_big4.wav");
	I(OFS_PARM0) = QSTR(61130, "vr/splash_big4.wav");
	QCPP_BUILTIN(339406, 1, 18); // precache_sound
	// precache_sound("vr/splash_out1.wav");
	I(OFS_PARM0) = QSTR(61131, "vr/splash_out1.wav");
	QCPP_BUILTIN(339408, 1, 18); // precache_sound
	// precache_sound("vr/plip1.wav");
	I(OFS_PARM0) = QSTR(61132, "vr/plip1.wav");
	QCPP_BUILTIN(339410, 1, 18); // precache_sound
	// precache_sound("vr/plip2.wav");
	I(OFS_PARM0) = QSTR(61133, "vr/plip2.wav");
	QCPP_BUILTIN(339412, 1, 18); // precache_sound
	// precache_sound("vr/plip3.wav");
	I(OFS_PARM0) = QSTR(61134, "vr/plip3.wav");
	QCPP_BUILTIN(339414, 1, 18); // precache_sound
	// precache_sound("vr/plip4.wav");
	I(OFS_PARM0) = QSTR(61135, "vr/plip4.wav");
	QCPP_BUILTIN(339416, 1, 18); // precache_sound
	// precache_sound("vr/slosh1.wav");
	I(OFS_PARM0) = QSTR(61136, "vr/slosh1.wav");
	QCPP_BUILTIN(339418, 1, 18); // precache_sound
	// precache_sound("vr/slosh2.wav");
	I(OFS_PARM0) = QSTR(61137, "vr/slosh2.wav");
	QCPP_BUILTIN(339420, 1, 18); // precache_sound
	// precache_sound("vr/slosh3.wav");
	I(OFS_PARM0) = QSTR(61138, "vr/slosh3.wav");
	QCPP_BUILTIN(339422, 1, 18); // precache_sound
	// precache_sound("vr/slosh4.wav");
	I(OFS_PARM0) = QSTR(61139, "vr/slosh4.wav");
	QCPP_BUILTIN(339424, 1, 18); // precache_sound
	// precache_sound("vr/stroke1.wav");
	I(OFS_PARM0) = QSTR(61140, "vr/stroke1.wav");
	QCPP_BUILTIN(339426, 1, 18); // precache_sound
	// precache_sound("vr/stroke2.wav");
	I(OFS_PARM0) = QSTR(61141, "vr/stroke2.wav");
	QCPP_BUILTIN(339428, 1, 18); // precache_sound
	// precache_sound("vr/stroke3.wav");
	I(OFS_PARM0) = QSTR(61142, "vr/stroke3.wav");
	QCPP_BUILTIN(339430, 1, 18); // precache_sound
	// precache_sound("vr/stroke4.wav");
	I(OFS_PARM0) = QSTR(61143, "vr/stroke4.wav");
	QCPP_BUILTIN(339432, 1, 18); // precache_sound
	// precache_sound("vr/swim_soft1.wav"); // strokes under water (synthesised: make_sounds.py)
	I(OFS_PARM0) = QSTR(61144, "vr/swim_soft1.wav");
	QCPP_BUILTIN(339434, 1, 18); // precache_sound
	// precache_sound("vr/swim_soft2.wav");
	I(OFS_PARM0) = QSTR(61145, "vr/swim_soft2.wav");
	QCPP_BUILTIN(339436, 1, 18); // precache_sound
	// precache_sound("vr/swim_soft3.wav");
	I(OFS_PARM0) = QSTR(61146, "vr/swim_soft3.wav");
	QCPP_BUILTIN(339438, 1, 18); // precache_sound
	// precache_sound("vr/swim_hard1.wav");
	I(OFS_PARM0) = QSTR(61147, "vr/swim_hard1.wav");
	QCPP_BUILTIN(339440, 1, 18); // precache_sound
	// precache_sound("vr/swim_hard2.wav");
	I(OFS_PARM0) = QSTR(61148, "vr/swim_hard2.wav");
	QCPP_BUILTIN(339442, 1, 18); // precache_sound
	// precache_sound("vr/swim_hard3.wav");
	I(OFS_PARM0) = QSTR(61149, "vr/swim_hard3.wav");
	QCPP_BUILTIN(339444, 1, 18); // precache_sound
	// precache_sound("vr/headshot.wav");
	I(OFS_PARM0) = QSTR(56951, "vr/headshot.wav");
	QCPP_BUILTIN(339446, 1, 18); // precache_sound
	// precache_sound("vr/shove.wav");
	I(OFS_PARM0) = QSTR(54560, "vr/shove.wav");
	QCPP_BUILTIN(339448, 1, 18); // precache_sound
	// precache_sound("vr/bash.wav");
	I(OFS_PARM0) = QSTR(54559, "vr/bash.wav");
	QCPP_BUILTIN(339450, 1, 18); // precache_sound
	// precache_sound("vr/bash_parry.wav");
	I(OFS_PARM0) = QSTR(54558, "vr/bash_parry.wav");
	QCPP_BUILTIN(339452, 1, 18); // precache_sound
	// precache_sound("vr/parry.wav");
	I(OFS_PARM0) = QSTR(53818, "vr/parry.wav");
	QCPP_BUILTIN(339454, 1, 18); // precache_sound
	// precache_sound("vr/disarm_clang.wav"); // (your weapon knocked out: vr_playerdisarm.qc VR_PD_Disarm)
	I(OFS_PARM0) = QSTR(61150, "vr/disarm_clang.wav");
	QCPP_BUILTIN(339456, 1, 18); // precache_sound
	// precache_sound("vr/disarm_sting.wav");
	I(OFS_PARM0) = QSTR(61151, "vr/disarm_sting.wav");
	QCPP_BUILTIN(339458, 1, 18); // precache_sound
	// precache_sound("vr/necksnap.wav"); // the neck snap's crack (vr_foegrab_throw.qc; Misc/quakevr/make_necksnap_sound.py)
	I(OFS_PARM0) = QSTR(61152, "vr/necksnap.wav");
	QCPP_BUILTIN(339460, 1, 18); // precache_sound
	// precache_sound("vr/counter_open.wav"); // counter-attacks (vr_counter_sound; vr_melee.qc): the window opening,
	I(OFS_PARM0) = QSTR(54530, "vr/counter_open.wav");
	QCPP_BUILTIN(339462, 1, 18); // precache_sound
	// precache_sound("vr/counter.wav");      // and a counter landing
	I(OFS_PARM0) = QSTR(54535, "vr/counter.wav");
	QCPP_BUILTIN(339464, 1, 18); // precache_sound
	// precache_sound("vr/grenade_fuse.wav"); // a caught grenade lit (vr_grenade.qc),
	I(OFS_PARM0) = QSTR(54628, "vr/grenade_fuse.wav");
	QCPP_BUILTIN(339466, 1, 18); // precache_sound
	// precache_sound("vr/grenade_tick.wav"); // and its ticks
	I(OFS_PARM0) = QSTR(54656, "vr/grenade_tick.wav");
	QCPP_BUILTIN(339468, 1, 18); // precache_sound
	// precache_sound("vr/grenade_pouch.wav"); // a hand grenade taken from the pouch or put back (vr_grenade.qc),
	I(OFS_PARM0) = QSTR(54673, "vr/grenade_pouch.wav");
	QCPP_BUILTIN(339470, 1, 18); // precache_sound
	// precache_sound("vr/grenade_pin.wav"); // its pin pulled
	I(OFS_PARM0) = QSTR(54632, "vr/grenade_pin.wav");
	QCPP_BUILTIN(339472, 1, 18); // precache_sound
	// precache_sound("vr/pommel1.wav"); // pommel, hilt and butt strikes (VR_Melee_HitSound)
	I(OFS_PARM0) = QSTR(54499, "vr/pommel1.wav");
	QCPP_BUILTIN(339474, 1, 18); // precache_sound
	// precache_sound("vr/pommel2.wav");
	I(OFS_PARM0) = QSTR(54229, "vr/pommel2.wav");
	QCPP_BUILTIN(339476, 1, 18); // precache_sound
	// precache_sound("vr/pommel3.wav");
	I(OFS_PARM0) = QSTR(54500, "vr/pommel3.wav");
	QCPP_BUILTIN(339478, 1, 18); // precache_sound
	// precache_sound("vr/slap1.wav"); // slaps (VR_Melee_HitSound, vr_melee_slap)
	I(OFS_PARM0) = QSTR(54495, "vr/slap1.wav");
	QCPP_BUILTIN(339480, 1, 18); // precache_sound
	// precache_sound("vr/slap2.wav");
	I(OFS_PARM0) = QSTR(54496, "vr/slap2.wav");
	QCPP_BUILTIN(339482, 1, 18); // precache_sound
	// precache_sound("vr/slap3.wav");
	I(OFS_PARM0) = QSTR(54497, "vr/slap3.wav");
	QCPP_BUILTIN(339484, 1, 18); // precache_sound
	// precache_sound("vr/slap_whoosh1.wav"); // a slap's whoosh, landing or not (VR_Melee_Whoosh)
	I(OFS_PARM0) = QSTR(54504, "vr/slap_whoosh1.wav");
	QCPP_BUILTIN(339486, 1, 18); // precache_sound
	// precache_sound("vr/slap_whoosh2.wav");
	I(OFS_PARM0) = QSTR(54503, "vr/slap_whoosh2.wav");
	QCPP_BUILTIN(339488, 1, 18); // precache_sound
	// precache_sound("zombie/z_miss.wav"); // a thrown gib's splat
	I(OFS_PARM0) = QSTR(55190, "zombie/z_miss.wav");
	QCPP_BUILTIN(339490, 1, 18); // precache_sound
	// precache_sound("fisthit.wav");
	I(OFS_PARM0) = QSTR(53739, "fisthit.wav");
	QCPP_BUILTIN(339492, 1, 18); // precache_sound
	// precache_sound("knight/sword1.wav");
	I(OFS_PARM0) = QSTR(54506, "knight/sword1.wav");
	QCPP_BUILTIN(339494, 1, 18); // precache_sound
	// precache_sound("knight/sword2.wav");
	I(OFS_PARM0) = QSTR(54230, "knight/sword2.wav");
	QCPP_BUILTIN(339496, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_wood1.wav");
	I(OFS_PARM0) = QSTR(54224, "vr/phys/grab_wood1.wav");
	QCPP_BUILTIN(339498, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_wood2.wav");
	I(OFS_PARM0) = QSTR(54225, "vr/phys/grab_wood2.wav");
	QCPP_BUILTIN(339500, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_wood3.wav");
	I(OFS_PARM0) = QSTR(54226, "vr/phys/grab_wood3.wav");
	QCPP_BUILTIN(339502, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_metal1.wav");
	I(OFS_PARM0) = QSTR(54218, "vr/phys/grab_metal1.wav");
	QCPP_BUILTIN(339504, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_metal2.wav");
	I(OFS_PARM0) = QSTR(54219, "vr/phys/grab_metal2.wav");
	QCPP_BUILTIN(339506, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_metal3.wav");
	I(OFS_PARM0) = QSTR(54220, "vr/phys/grab_metal3.wav");
	QCPP_BUILTIN(339508, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_stone1.wav");
	I(OFS_PARM0) = QSTR(54221, "vr/phys/grab_stone1.wav");
	QCPP_BUILTIN(339510, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_stone2.wav");
	I(OFS_PARM0) = QSTR(54222, "vr/phys/grab_stone2.wav");
	QCPP_BUILTIN(339512, 1, 18); // precache_sound
	// precache_sound("vr/phys/grab_stone3.wav");
	I(OFS_PARM0) = QSTR(54223, "vr/phys/grab_stone3.wav");
	QCPP_BUILTIN(339514, 1, 18); // precache_sound
	// precache_sound("vr/phys/flesh_m1.wav");
	I(OFS_PARM0) = QSTR(61153, "vr/phys/flesh_m1.wav");
	QCPP_BUILTIN(339516, 1, 18); // precache_sound
	// precache_sound("vr/phys/flesh_m2.wav");
	I(OFS_PARM0) = QSTR(61154, "vr/phys/flesh_m2.wav");
	QCPP_BUILTIN(339518, 1, 18); // precache_sound
	// precache_sound("vr/phys/flesh_m3.wav");
	I(OFS_PARM0) = QSTR(61155, "vr/phys/flesh_m3.wav");
	QCPP_BUILTIN(339520, 1, 18); // precache_sound
	// precache_sound("vr/phys/flesh_m4.wav");
	I(OFS_PARM0) = QSTR(61156, "vr/phys/flesh_m4.wav");
	QCPP_BUILTIN(339522, 1, 18); // precache_sound
	// precache_model("progs/v_ksword.mdl");
	I(OFS_PARM0) = QSTR(53582, "progs/v_ksword.mdl");
	QCPP_BUILTIN(339524, 1, 19); // precache_model
	// precache_model("progs/v_hksword.mdl");
	I(OFS_PARM0) = QSTR(54119, "progs/v_hksword.mdl");
	QCPP_BUILTIN(339526, 1, 19); // precache_model
	// precache_model("progs/v_dagger.mdl"); // (the dagger: a kind of the knight's sword, VR_SWORDKIND_DAGGER)
	I(OFS_PARM0) = QSTR(53578, "progs/v_dagger.mdl");
	QCPP_BUILTIN(339528, 1, 19); // precache_model
	// precache_model("progs/v_spear.mdl"); // (the spear: a kind of the knight's sword, VR_SWORDKIND_SPEAR)
	I(OFS_PARM0) = QSTR(53579, "progs/v_spear.mdl");
	QCPP_BUILTIN(339530, 1, 19); // precache_model
	// VR_Chainsaw_Precache(); // VR: the ogres' chainsaw (vr_chainsaw.qc)
	QCPP_CALL(339531, 0, qct::VR_Chainsaw_Precache);
	// VR_Crowbar_Precache(); // VR: the crowbar (vr_crowbar.qc)
	QCPP_CALL(339532, 0, qct::VR_Crowbar_Precache);
	// VR_Toolgun_Precache(); // VR: the toolgun (vr_toolgun.qc)
	QCPP_CALL(339533, 0, qct::VR_Toolgun_Precache);
	// VR_NailPistol_Precache(); // VR: the nail pistol (vr_nailpistol.qc)
	QCPP_CALL(339534, 0, qct::VR_NailPistol_Precache);
	// VR_FlareGun_Precache(); // VR: the flare gun (vr_flaregun.qc)
	QCPP_CALL(339535, 0, qct::VR_FlareGun_Precache);
	// VR_Revolver_Precache(); // VR: the heavy revolver (vr_revolver.qc)
	QCPP_CALL(339536, 0, qct::VR_Revolver_Precache);
	// VR_MG3_Weapons_Precache(); // VR: Dawn of the Machine's weapons, when its data is there (vr_mg3_weapons.qc)
	QCPP_CALL(339537, 0, qct::VR_MG3_Weapons_Precache);
	// VR_EnemyGuns_Precache(); // VR: the grunts' shotguns and the enforcers' laser rifles (vr_enemyguns.qc)
	QCPP_CALL(339538, 0, qct::VR_EnemyGuns_Precache);
	// VR_Debris_Precache(); // VR: rocks and bricks lying about (vr_debris.qc)
	QCPP_CALL(339539, 0, qct::VR_Debris_Precache);
	// VR_Bayonet_Precache(); // VR: the bayonet (vr_bayonet.qc: a prop on its own; the shotguns' attachment)
	QCPP_CALL(339540, 0, qct::VR_Bayonet_Precache);
	// VR_SmallGib_Precache(); // VR: small gibs' squishes (vr_smallgibs.qc)
	QCPP_CALL(339541, 0, qct::VR_SmallGib_Precache);
	// VR_Crates_Precache(); // VR: wooden crates (vr_crates.qc)
	QCPP_CALL(339542, 0, qct::VR_Crates_Precache);
	// VR_Reload_Precache(); // VR: immersive reloading's shells and sounds (vr_reload.qc)
	QCPP_CALL(339543, 0, qct::VR_Reload_Precache);
	// VR_AGR_Precache(); // VR: armed humanoid replacements' bodies and weapons, when on (vr_armedrepl.qc)
	QCPP_CALL(339544, 0, qct::VR_AGR_Precache);
	// VR_AGR_PrecacheArmour(); // VR: the armed kinds' armour debris models and break sounds (vr_armedrepl.qc)
	QCPP_CALL(339545, 0, qct::VR_AGR_PrecacheArmour);
	// VR_PP_Precache(); // VR: and the player's (vr_playerplates.qc)
	QCPP_CALL(339546, 0, qct::VR_PP_Precache);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED worldspawn (0 0 0) ?
Only used for the world entity.
Set message to the level name.
Set sounds to the cd track to play.

World Types:
0: medieval
1: metal
2: base
*/
// world.qc:290
void worldspawn ()
{
	QCPP_ENTERF(4633, 1);
	float t0, t1;
	// VR_Pack_Refresh(); // (what the files on disk make available: the precaches below and every spawn function read it)
	qc::VR_Pack_Refresh();
	// vr_save_campaign = cvar_hget(cvarh_vr_campaign);
	G->vr_save_campaign = qbi::cvar_hget(G->cvarh_vr_campaign);
	// vr_save_packmask = 1 + VR_Pack_Hipnotic() + 2 * VR_Pack_Rogue();
	t0 = 1.0f + qc::VR_Pack_Hipnotic();
	t1 = 2.0f * qc::VR_Pack_Rogue();
	G->vr_save_packmask = t0 + t1;
	// lastspawn = world;
	G->lastspawn = G->world;
	// self.health = 0;
	QSETF(G->self, fld::health, 339558, 0.0f);
	// vr_fire_spots = 0; // QVR: the map's flames, as they spawn (vr_walltorch.qc)
	G->vr_fire_spots = 0.0f;
	// cvar_set("vr_recording_clean_map", "0"); // QVR: recording mode is the map's own (info_vr_trailer sets it: vr_trailer.qc)
	QBUILTIN(qb::cvar_set, QSTR(61157, "vr_recording_clean_map"), QSTR(53518, "0"));
	// if(mapname == "vrtutorial")
	if (QCPP_SEQ(G->mapname, QSTR(54057, "vrtutorial")))
	{
		// cvar_set("vr_tutorial_started", "1"); // QVR: the tutorial started once: VR starts in the hub from now on
		QBUILTIN(qb::cvar_set, QSTR(53364, "vr_tutorial_started"), QSTR(54846, "1"));
	}
	// BotInit();
	qc::BotInit();
	// InitBodyQue();
	qc::InitBodyQue();
	// InitBulletHoles();
	qc::InitBulletHoles();
	// if(self.model == "maps/e1m8.bsp")
	if (QCPP_SEQ(E(G->self)->model, QSTR(61158, "maps/e1m8.bsp")))
	{
		// cvar_set("sv_gravity", "100");
		QBUILTIN(qb::cvar_set, QSTR(51104, "sv_gravity"), QSTR(61159, "100"));
		// else
		// cvar_set("sv_gravity", "800");
	}
	else
	{
		QBUILTIN(qb::cvar_set, QSTR(51104, "sv_gravity"), QSTR(61160, "800"));
		// fog_global_density = world.ideal_yaw;
	}
	G->fog_global_density = E(G->world)->ideal_yaw;
	// fog_global_color  = world.view_ofs;
	G->fog_global_color = E(G->world)->view_ofs;
	// W_Precache();   // get weapon precaches
	qc::W_Precache();
	// RunePrecache(); // precache the runes
	qc::RunePrecache();
	// precache_sound("demon/dland2.wav");        // landing thud
	QBUILTIN(qb::precache_sound, QSTR(53811, "demon/dland2.wav"));
	// precache_sound("zombie/z_hit.wav");        // QVR: a ragdoll smashed into a wall or the floor (VR_RagSmash)
	QBUILTIN(qb::precache_sound, QSTR(55616, "zombie/z_hit.wav"));
	// precache_sound("misc/h2ohit1.wav");        // landing splash
	QBUILTIN(qb::precache_sound, QSTR(61161, "misc/h2ohit1.wav"));
	// VR_World_Precache(); // VR: Quake VR's own sounds and models every map has (below)
	qc::VR_World_Precache();
	// precache_sound("items/itembk2.wav");        // item respawn sound
	QBUILTIN(qb::precache_sound, QSTR(53870, "items/itembk2.wav"));
	// precache_sound("player/plyrjmp8.wav");        // player jump
	QBUILTIN(qb::precache_sound, QSTR(56554, "player/plyrjmp8.wav"));
	// precache_sound("player/land.wav");            // player landing
	QBUILTIN(qb::precache_sound, QSTR(53905, "player/land.wav"));
	// precache_sound("player/land2.wav");        // player hurt landing
	QBUILTIN(qb::precache_sound, QSTR(56584, "player/land2.wav"));
	// precache_sound("player/drown1.wav");        // drowning pain
	QBUILTIN(qb::precache_sound, QSTR(56794, "player/drown1.wav"));
	// precache_sound("player/drown2.wav");        // drowning pain
	QBUILTIN(qb::precache_sound, QSTR(56795, "player/drown2.wav"));
	// precache_sound("player/gasp1.wav");        // gasping for air
	QBUILTIN(qb::precache_sound, QSTR(54514, "player/gasp1.wav"));
	// precache_sound("player/gasp2.wav");        // taking breath
	QBUILTIN(qb::precache_sound, QSTR(54515, "player/gasp2.wav"));
	// precache_sound("player/h2odeath.wav");        // drowning death
	QBUILTIN(qb::precache_sound, QSTR(56807, "player/h2odeath.wav"));
	// precache_sound("misc/talk.wav");            // talk
	QBUILTIN(qb::precache_sound, QSTR(54043, "misc/talk.wav"));
	// precache_sound("player/teledth1.wav");        // telefrag
	QBUILTIN(qb::precache_sound, QSTR(56793, "player/teledth1.wav"));
	// precache_sound("misc/r_tele1.wav");        // teleport sounds
	QBUILTIN(qb::precache_sound, QSTR(56847, "misc/r_tele1.wav"));
	// precache_sound("misc/r_tele2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56848, "misc/r_tele2.wav"));
	// precache_sound("misc/r_tele3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56849, "misc/r_tele3.wav"));
	// precache_sound("misc/r_tele4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53941, "misc/r_tele4.wav"));
	// precache_sound("misc/r_tele5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56850, "misc/r_tele5.wav"));
	// precache_sound("weapons/lock4.wav");        // ammo pick up
	QBUILTIN(qb::precache_sound, QSTR(53940, "weapons/lock4.wav"));
	// precache_sound("weapons/pkup.wav");        // weapon up
	QBUILTIN(qb::precache_sound, QSTR(53924, "weapons/pkup.wav"));
	// precache_sound("items/armor1.wav");        // armor up
	QBUILTIN(qb::precache_sound, QSTR(53893, "items/armor1.wav"));
	// precache_sound("weapons/lhit.wav");        //lightning
	QBUILTIN(qb::precache_sound, QSTR(57005, "weapons/lhit.wav"));
	// precache_sound("weapons/lstart.wav");        //lightning start
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lstart.wav"));
	// precache_sound("items/damage3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53827, "items/damage3.wav"));
	// precache_sound("misc/secret.wav");
	QBUILTIN(qb::precache_sound, QSTR(56838, "misc/secret.wav"));
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions() != 0.0f;
	if (QI(t0))
	{
		// precache_sound("honey/ting1.wav");
		QBUILTIN(qb::precache_sound, QSTR(61162, "honey/ting1.wav"));
		// precache_sound("honey/ting2.wav");
		QBUILTIN(qb::precache_sound, QSTR(61163, "honey/ting2.wav"));
		// precache_sound("honey/ting3.wav");
		QBUILTIN(qb::precache_sound, QSTR(61164, "honey/ting3.wav"));
		// precache_sound("honey/ting4.wav");
		QBUILTIN(qb::precache_sound, QSTR(61165, "honey/ting4.wav"));
	}
	// precache_sound("buttons/switch02.wav");
	QBUILTIN(qb::precache_sound, QSTR(56429, "buttons/switch02.wav"));
	// precache_sound("misc/power.wav");            //lightning for boss
	QBUILTIN(qb::precache_sound, QSTR(55492, "misc/power.wav"));
	// precache_sound("player/gib.wav");            // player gib sound
	QBUILTIN(qb::precache_sound, QSTR(56822, "player/gib.wav"));
	// precache_sound("player/udeath.wav");        // player gib sound
	QBUILTIN(qb::precache_sound, QSTR(53738, "player/udeath.wav"));
	// precache_sound("player/tornoff2.wav");        // gib sound
	QBUILTIN(qb::precache_sound, QSTR(55756, "player/tornoff2.wav"));
	// precache_sound("player/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56798, "player/pain1.wav"));
	// precache_sound("player/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56799, "player/pain2.wav"));
	// precache_sound("player/pain3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56800, "player/pain3.wav"));
	// precache_sound("player/pain4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56801, "player/pain4.wav"));
	// precache_sound("player/pain5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56802, "player/pain5.wav"));
	// precache_sound("player/pain6.wav");
	QBUILTIN(qb::precache_sound, QSTR(56803, "player/pain6.wav"));
	// precache_sound("player/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56808, "player/death1.wav"));
	// precache_sound("player/death2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56809, "player/death2.wav"));
	// precache_sound("player/death3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56810, "player/death3.wav"));
	// precache_sound("player/death4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56811, "player/death4.wav"));
	// precache_sound("player/death5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56812, "player/death5.wav"));
	// precache_sound("weapons/ax1.wav");            // ax swoosh
	QBUILTIN(qb::precache_sound, QSTR(54505, "weapons/ax1.wav"));
	// precache_sound("player/axhit1.wav");        // ax hit meat
	QBUILTIN(qb::precache_sound, QSTR(61166, "player/axhit1.wav"));
	// precache_sound("vr/blade_flesh_in.wav");    // a blade going into flesh, the grapple's hook too
	QBUILTIN(qb::precache_sound, QSTR(55822, "vr/blade_flesh_in.wav"));
	// precache_sound("vr/blade_flesh_out.wav");   // and pulled out of it
	QBUILTIN(qb::precache_sound, QSTR(58307, "vr/blade_flesh_out.wav"));
	// precache_sound(QVR_SOUND_AXHIT_VOICE);      // ... a player hit by one, his grunt (his voice: vr_voice)
	QBUILTIN(qb::precache_sound, G->QVR_SOUND_AXHIT_VOICE_);
	// precache_sound("player/axhit2.wav");        // ax hit world
	QBUILTIN(qb::precache_sound, QSTR(53740, "player/axhit2.wav"));
	// precache_sound("player/h2ojump.wav");        // player jumping into water
	QBUILTIN(qb::precache_sound, QSTR(56583, "player/h2ojump.wav"));
	// precache_sound("player/slimbrn2.wav");        // player enter slime
	QBUILTIN(qb::precache_sound, QSTR(56560, "player/slimbrn2.wav"));
	// precache_sound("player/inh2o.wav");        // player enter water
	QBUILTIN(qb::precache_sound, QSTR(56559, "player/inh2o.wav"));
	// precache_sound("player/inlava.wav");        // player enter lava
	QBUILTIN(qb::precache_sound, QSTR(56558, "player/inlava.wav"));
	// precache_sound("misc/outwater.wav");        // leaving water sound
	QBUILTIN(qb::precache_sound, QSTR(56557, "misc/outwater.wav"));
	// precache_sound("player/lburn1.wav");        // lava burn
	QBUILTIN(qb::precache_sound, QSTR(56796, "player/lburn1.wav"));
	// precache_sound("player/lburn2.wav");        // lava burn
	QBUILTIN(qb::precache_sound, QSTR(56797, "player/lburn2.wav"));
	// precache_sound("misc/water1.wav");            // swimming
	QBUILTIN(qb::precache_sound, QSTR(56552, "misc/water1.wav"));
	// precache_sound("misc/water2.wav");            // swimming
	QBUILTIN(qb::precache_sound, QSTR(56553, "misc/water2.wav"));
	// precache_sound("misc/flys.wav");
	QBUILTIN(qb::precache_sound, QSTR(56813, "misc/flys.wav"));
	// precache_sound("misc/null.wav"); // QVR: stops the flies (VR_Head_StopFlies), a fire's crackle (VR_Burn_Crackle)
	QBUILTIN(qb::precache_sound, QSTR(54319, "misc/null.wav"));
	// precache_sound("ambience/fire1.wav"); // QVR: a burning body's crackle (VR_Burn_Crackle; the wall torches' loop)
	QBUILTIN(qb::precache_sound, QSTR(55264, "ambience/fire1.wav"));
	// precache_sound("misc/shortexp.wav");
	QBUILTIN(qb::precache_sound, QSTR(61167, "misc/shortexp.wav"));
	// precache_sound("misc/longexpl.wav");
	QBUILTIN(qb::precache_sound, QSTR(61168, "misc/longexpl.wav"));
	// precache_sound("misc/foot1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56768, "misc/foot1.wav"));
	// precache_sound("misc/foot2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56770, "misc/foot2.wav"));
	// precache_sound("misc/foot3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56772, "misc/foot3.wav"));
	// precache_sound("misc/foot4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56774, "misc/foot4.wav"));
	// precache_sound("misc/foot5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56775, "misc/foot5.wav"));
	// precache_sound("misc/foot6.wav");
	QBUILTIN(qb::precache_sound, QSTR(56776, "misc/foot6.wav"));
	// precache_sound("misc/foot7.wav");
	QBUILTIN(qb::precache_sound, QSTR(56777, "misc/foot7.wav"));
	// precache_model("progs/player.mdl");
	QBUILTIN(qb::precache_model, QSTR(55475, "progs/player.mdl"));
	// VR_DeathDoll_Precache(); // (the avatar's own ragdolls, each build's: vr_deathdoll.qc)
	qc::VR_DeathDoll_Precache();
	// precache_model("progs/eyes.mdl");
	QBUILTIN(qb::precache_model, QSTR(56545, "progs/eyes.mdl"));
	// precache_model("progs/h_player.mdl");
	QBUILTIN(qb::precache_model, QSTR(53715, "progs/h_player.mdl"));
	// precache_model("progs/gib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(53695, "progs/gib1.mdl"));
	// precache_model("progs/gib2.mdl");
	QBUILTIN(qb::precache_model, QSTR(53696, "progs/gib2.mdl"));
	// precache_model("progs/gib3.mdl");
	QBUILTIN(qb::precache_model, QSTR(53697, "progs/gib3.mdl"));
	// precache_model("progs/s_bubble.spr");    // drowning bubbles
	QBUILTIN(qb::precache_model, QSTR(56735, "progs/s_bubble.spr"));
	// precache_model("progs/s_explod.spr");    // sprite explosion
	QBUILTIN(qb::precache_model, QSTR(56998, "progs/s_explod.spr"));
	// precache_model("progs/v_axe.mdl");
	QBUILTIN(qb::precache_model, QSTR(54080, "progs/v_axe.mdl"));
	// precache_model("progs/v_shot.mdl");
	QBUILTIN(qb::precache_model, QSTR(54087, "progs/v_shot.mdl"));
	// precache_model("progs/v_nail.mdl");
	QBUILTIN(qb::precache_model, QSTR(54093, "progs/v_nail.mdl"));
	// precache_model("progs/v_rock.mdl");
	QBUILTIN(qb::precache_model, QSTR(54101, "progs/v_rock.mdl"));
	// precache_model("progs/v_shot2.mdl");
	QBUILTIN(qb::precache_model, QSTR(54090, "progs/v_shot2.mdl"));
	// precache_model("progs/v_nail2.mdl");
	QBUILTIN(qb::precache_model, QSTR(54097, "progs/v_nail2.mdl"));
	// precache_model("progs/v_rock2.mdl");
	QBUILTIN(qb::precache_model, QSTR(54107, "progs/v_rock2.mdl"));
	// precache_model("progs/v_laserg.mdl");
	QBUILTIN(qb::precache_model, QSTR(54116, "progs/v_laserg.mdl"));
	// precache_model("progs/v_hammer.mdl");
	QBUILTIN(qb::precache_model, QSTR(54083, "progs/v_hammer.mdl"));
	// precache_model("progs/v_prox.mdl");
	QBUILTIN(qb::precache_model, QSTR(54105, "progs/v_prox.mdl"));
	// precache_model("progs/proxbomb.mdl");
	QBUILTIN(qb::precache_model, QSTR(54209, "progs/proxbomb.mdl"));
	// precache_model("progs/bolt.mdl");        // for lightning gun
	QBUILTIN(qb::precache_model, QSTR(55588, "progs/bolt.mdl"));
	// precache_model("progs/bolt2.mdl");        // for lightning gun
	QBUILTIN(qb::precache_model, QSTR(61169, "progs/bolt2.mdl"));
	// precache_model("progs/bolt3.mdl");        // for boss shock
	QBUILTIN(qb::precache_model, QSTR(61170, "progs/bolt3.mdl"));
	// precache_model("progs/lavaball.mdl");    // for testing
	QBUILTIN(qb::precache_model, QSTR(56714, "progs/lavaball.mdl"));
	// precache_model("progs/lasrspik.mdl");
	QBUILTIN(qb::precache_model, QSTR(56956, "progs/lasrspik.mdl"));
	// precache_model("progs/missile.mdl");
	QBUILTIN(qb::precache_model, QSTR(56732, "progs/missile.mdl"));
	// precache_model("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54207, "progs/grenade.mdl"));
	// precache_model("progs/spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(57010, "progs/spike.mdl"));
	// precache_model("progs/s_spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(57011, "progs/s_spike.mdl"));
	// precache_model("progs/backpack.mdl");
	QBUILTIN(qb::precache_model, QSTR(54026, "progs/backpack.mdl"));
	// precache_model("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55609, "progs/zom_gib.mdl"));
	// precache_model("progs/v_light.mdl");
	QBUILTIN(qb::precache_model, QSTR(54112, "progs/v_light.mdl"));
	// precache_model("progs/hand.mdl");
	QBUILTIN(qb::precache_model, QSTR(54076, "progs/hand.mdl"));
	// precache_model("progs/wpnbutton.mdl");
	QBUILTIN(qb::precache_model, QSTR(61171, "progs/wpnbutton.mdl"));
	// precache_sound("fisthit.wav");        // fist hit world
	QBUILTIN(qb::precache_sound, QSTR(53739, "fisthit.wav"));
	// precache_sound("gunclick.wav");       // out of ammo
	QBUILTIN(qb::precache_sound, QSTR(54705, "gunclick.wav"));
	// precache_sound("forcegrab.wav");      // force grab
	QBUILTIN(qb::precache_sound, QSTR(54183, "forcegrab.wav"));
	// precache_sound("reload1.wav");        // reload
	QBUILTIN(qb::precache_sound, QSTR(57254, "reload1.wav"));
	// precache_sound("enforcer/enfstop.wav");    // shield impact
	QBUILTIN(qb::precache_sound, QSTR(55583, "enforcer/enfstop.wav"));
	// precache_sound("items/damage2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54010, "items/damage2.wav"));
	// precache_model("progs/v_lava.mdl");
	QBUILTIN(qb::precache_model, QSTR(54094, "progs/v_lava.mdl"));
	// precache_model("progs/v_lava2.mdl");
	QBUILTIN(qb::precache_model, QSTR(54098, "progs/v_lava2.mdl"));
	// precache_model("progs/v_multi.mdl");
	QBUILTIN(qb::precache_model, QSTR(54102, "progs/v_multi.mdl"));
	// precache_model("progs/v_multi2.mdl");
	QBUILTIN(qb::precache_model, QSTR(54108, "progs/v_multi2.mdl"));
	// precache_model("progs/v_light_plasma.mdl");
	QBUILTIN(qb::precache_model, QSTR(54113, "progs/v_light_plasma.mdl"));
	// precache_model("progs/mervup.mdl");
	QBUILTIN(qb::precache_model, QSTR(54208, "progs/mervup.mdl"));
	// precache_model("progs/hook.mdl");
	QBUILTIN(qb::precache_model, QSTR(55833, "progs/hook.mdl"));
	// precache_model("progs/v_grpple.mdl");
	QBUILTIN(qb::precache_model, QSTR(54078, "progs/v_grpple.mdl"));
	// if(vr_have_plasma)
	if (G->vr_have_plasma != 0.0f)
	{
		// precache_sound("plasma/explode.wav");
		QBUILTIN(qb::precache_sound, QSTR(61172, "plasma/explode.wav"));
		// precache_sound("plasma/flight.wav");
		QBUILTIN(qb::precache_sound, QSTR(61173, "plasma/flight.wav"));
		// precache_sound("plasma/fire.wav");
		QBUILTIN(qb::precache_sound, QSTR(61174, "plasma/fire.wav"));
		// precache_model("progs/plasma.mdl");
		QBUILTIN(qb::precache_model, QSTR(53422, "progs/plasma.mdl"));
	}
	// if(vr_have_shield)
	if (G->vr_have_shield != 0.0f)
	{
		// precache_sound("shield/hit.wav");
		QBUILTIN(qb::precache_sound, QSTR(61175, "shield/hit.wav"));
		// precache_model("progs/shield.mdl");
		QBUILTIN(qb::precache_model, QSTR(53432, "progs/shield.mdl"));
		// precache_model("progs/p_shield.mdl");
		QBUILTIN(qb::precache_model, QSTR(53433, "progs/p_shield.mdl"));
	}
	// if(vr_have_belt) { precache_sound("belt/use.wav"); }
	if (G->vr_have_belt != 0.0f)
	{
		QBUILTIN(qb::precache_sound, QSTR(56569, "belt/use.wav"));
	}
	// if(vr_have_multirockets)
	if (G->vr_have_multirockets != 0.0f)
	{
		// precache_model("progs/rockup.mdl");
		QBUILTIN(qb::precache_model, QSTR(53420, "progs/rockup.mdl"));
		// precache_model("progs/rockup_d.mdl");
		QBUILTIN(qb::precache_model, QSTR(53421, "progs/rockup_d.mdl"));
	}
	// if(vr_have_lava) { precache_model("progs/lspike.mdl"); }
	if (G->vr_have_lava != 0.0f)
	{
		QBUILTIN(qb::precache_model, QSTR(53419, "progs/lspike.mdl"));
	}
	// lightstyle(0, "m");
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55412, "m"));
	// lightstyle(1, "mmnmmommommnonmmonqnmmo");
	QBUILTIN(qb::lightstyle, 1.0f, QSTR(55415, "mmnmmommommnonmmonqnmmo"));
	// lightstyle(2, "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba");
	QBUILTIN(qb::lightstyle, 2.0f, QSTR(55416, "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"));
	// lightstyle(3, "mmmmmaaaaammmmmaaaaaabcdefgabcdefg");
	QBUILTIN(qb::lightstyle, 3.0f, QSTR(55417, "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"));
	// lightstyle(4, "mamamamamama");
	QBUILTIN(qb::lightstyle, 4.0f, QSTR(61176, "mamamamamama"));
	// lightstyle(5,"jklmnopqrstuvwxyzyxwvutsrqponmlkj");
	QBUILTIN(qb::lightstyle, 5.0f, QSTR(55419, "jklmnopqrstuvwxyzyxwvutsrqponmlkj"));
	// lightstyle(6, "nmonqnmomnmomomno");
	QBUILTIN(qb::lightstyle, 6.0f, QSTR(55420, "nmonqnmomnmomomno"));
	// lightstyle(7, "mmmaaaabcdefgmmmmaaaammmaamm");
	QBUILTIN(qb::lightstyle, 7.0f, QSTR(55421, "mmmaaaabcdefgmmmmaaaammmaamm"));
	// lightstyle(8, "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa");
	QBUILTIN(qb::lightstyle, 8.0f, QSTR(55422, "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"));
	// lightstyle(9, "aaaaaaaazzzzzzzz");
	QBUILTIN(qb::lightstyle, 9.0f, QSTR(55423, "aaaaaaaazzzzzzzz"));
	// lightstyle(10, "mmamammmmammamamaaamammma");
	QBUILTIN(qb::lightstyle, 10.0f, QSTR(55424, "mmamammmmammamamaaamammma"));
	// lightstyle(11, "abcdefghijklmnopqrrqponmlkjihgfedcba");
	QBUILTIN(qb::lightstyle, 11.0f, QSTR(55425, "abcdefghijklmnopqrrqponmlkjihgfedcba"));
	// lightstyle(63, "a");
	QBUILTIN(qb::lightstyle, 63.0f, QSTR(55400, "a"));
	// StopEarthQuake();
	qc::StopEarthQuake();
	// footsteps = 1;
	G->footsteps = 1.0f;
	// AD_WorldSpawn(); // AD support: AD's world setup in an AD map (vr_ad_bridge.qc)
	qc::AD_WorldSpawn();
	// CU_WorldSpawn(); // Copper's world setup in a Copper map (vr_copper_bridge.qc)
	qc::CU_WorldSpawn();
	// VR_ARENA_WorldSpawn(); // QVR: Survival Arena's wave director (vr_arena.qc; nothing runs unless the map is an arena map or vr_arena is set)
	qc::VR_ARENA_WorldSpawn();
	// };
	QCPP_LEAVE(); return;
}

// world.qc:604
void StartFrame ()
{
	QCPP_ENTERF(4634, 1);
	// BotFrame();
	QCPP_CALL(339908, 0, qct::BotFrame);
	// teamplay = cvar_hget(cvarh_teamplay);
	F(OFS_PARM0) = G->cvarh_teamplay;
	QCPP_BUILTIN(339910, 1, 241); // cvar_hget
	G->teamplay = F(OFS_RETURN);
	// skill = cvar_hget(cvarh_skill);
	F(OFS_PARM0) = G->cvarh_skill;
	QCPP_BUILTIN(339913, 1, 241); // cvar_hget
	G->skill = F(OFS_RETURN);
	// VR_CVars_Frame();
	QCPP_CALL(339915, 0, qct::VR_CVars_Frame);
	// VR_Stealth_Frame(); // QVR: the stealth AI switched off: the monsters back to Quake's AI (vr_stealth.qc)
	QCPP_CALL(339916, 0, qct::VR_Stealth_Frame);
	// VR_MeleeArc_ShowFrame(); // QVR: Show Melee Arcs: the arcs and reaches the engine draws (fight.qc)
	QCPP_CALL(339917, 0, qct::VR_MeleeArc_ShowFrame);
	// VR_DV_Frame(); // QVR: Show Disarm Volumes: the armed humanoids' disarm volumes the engine draws (vr_disarmviz.qc)
	QCPP_CALL(339918, 0, qct::VR_DV_Frame);
	// VR_AimCone_ShowFrame(); // QVR: Show Aim Cones: the ranged monsters' cones the engine draws (vr_aimcone.qc)
	QCPP_CALL(339919, 0, qct::VR_AimCone_ShowFrame);
	// VR_Tutorial_Frame(); // QVR: Debug's Go to a Lesson (vrtutorial only: vr_tutorial.qc)
	QCPP_CALL(339920, 0, qct::VR_Tutorial_Frame);
	// VR_Trailer_Frame(); // QVR: the trailer scene's reset and log (vrtrailer only: vr_trailer.qc)
	QCPP_CALL(339921, 0, qct::VR_Trailer_Frame);
	// MG_WorldFrame();
	QCPP_CALL(339922, 0, qct::MG_WorldFrame);
	// VR_AGR_Frame(); // QVR: armed humanoid replacements' loadouts, once a player is in (vr_armedrepl.qc)
	QCPP_CALL(339923, 0, qct::VR_AGR_Frame);
	// VR_ARENA_Frame(); // QVR: Survival Arena: the players down to their fists, once its clients are in (vr_arena.qc)
	QCPP_CALL(339924, 0, qct::VR_ARENA_Frame);
	// VR_GoreTrim_Frame(); // QVR: settled gibs, heads and limbs past Most Settled Gore, the farthest first (vr_dmloose.qc, qtune)
	QCPP_CALL(339925, 0, qct::VR_GoreTrim_Frame);
	// VR_DMLoose_Frame(); // QVR: deathmatch's loose gibs and dropped weapons capped, the oldest first (vr_dmloose.qc, B13b)
	QCPP_CALL(339926, 0, qct::VR_DMLoose_Frame);
	// MGH_PowerupFrame();
	QCPP_CALL(339927, 0, qct::MGH_PowerupFrame);
	// MG3_Frame();
	QCPP_CALL(339928, 0, qct::MG3_Frame);
	// AD_Frame(); // AD support: AD's frame in an AD map (vr_ad_bridge.qc)
	QCPP_CALL(339929, 0, qct::AD_Frame);
	// CU_Frame(); // Copper's frame in a Copper map (vr_copper_bridge.qc)
	QCPP_CALL(339930, 0, qct::CU_Frame);
	// VR_FuelTank_Frame(); // AD support: the fuelled guns lying about have their tanks (vr_ad_enemyguns.qc)
	QCPP_CALL(339931, 0, qct::VR_FuelTank_Frame);
	// VR_FlailHead_Frame(); // AD support: the flails lying about have their heads (vr_ad_melee.qc)
	QCPP_CALL(339932, 0, qct::VR_FlailHead_Frame);
	// VR_Quoth_Frame(); // Quoth support: an entity's second name (targetname2) made, once a map (vr_quoth.qc)
	QCPP_CALL(339933, 0, qct::VR_Quoth_Frame);
	// VR_MG3_Weapons_Frame(); // the Super Axe's glow and chain (vr_mg3_weapons.qc)
	QCPP_CALL(339934, 0, qct::VR_MG3_Weapons_Frame);
	// VR_DeadAnim_TestFrame(); // VR: vr_deadanim_test (vr_deadanim.qc)
	QCPP_CALL(339935, 0, qct::VR_DeadAnim_TestFrame);
	// VR_DeadAnim_Frame(); // VR: dead monsters animating again, logged (vr_debug_deadanim, vr_deadanim.qc)
	QCPP_CALL(339936, 0, qct::VR_DeadAnim_Frame);
	// VR_Liquids_Frame(); // VR: monsters in slime and lava burn (vr_liquids.qc)
	QCPP_CALL(339937, 0, qct::VR_Liquids_Frame);
	// VR_Buzzsaw_Frame(); // QVR: Rogue's buzzsaws cut the ragdolls in their blades (rogue_buzzsaw.qc)
	QCPP_CALL(339938, 0, qct::VR_Buzzsaw_Frame);
	// VR_Wounds_Frame(); // VR: wet up to where the liquid comes (vr_wounds.qc)
	QCPP_CALL(339939, 0, qct::VR_Wounds_Frame);
	// VR_Crates_Frame(); // VR: at a new map's first frame, its crates (vr_crates.qc; before the rocks and bricks: they keep clear)
	QCPP_CALL(339940, 0, qct::VR_Crates_Frame);
	// VR_Debris_Frame(); // VR: at a new map's first frame, its rocks and bricks (vr_debris.qc)
	QCPP_CALL(339941, 0, qct::VR_Debris_Frame);
	// VR_Reload_PropsFrame(); // VR: guns lying about load as held ones do (vr_reload.qc)
	QCPP_CALL(339942, 0, qct::VR_Reload_PropsFrame);
	// VR_KdTrig_Frame(); // VR: the situational knockdowns' tests (vr_kdtrig_test; vr_kdtrig.qc)
	QCPP_CALL(339943, 0, qct::VR_KdTrig_Frame);
	// VR_Guard_Frame(); // VR: monsters guard their heads from a hand swung at them (vr_ragdoll_active_guard, vr_hitreact.qc)
	QCPP_CALL(339944, 0, qct::VR_Guard_Frame);
	// VR_Burn_MapFrame(); // VR: visible mapper flames burn tracked hands/body (vr_burning.qc)
	QCPP_CALL(339945, 0, qct::VR_Burn_MapFrame);
	// VR_Burn_NailFrame(); // VR: nails through a torch's flame become lava nails (vr_burning.qc)
	QCPP_CALL(339946, 0, qct::VR_Burn_NailFrame);
	// VR_Burn_LavaFrame(); // VR: wood in lava catches fire (vr_burning.qc)
	QCPP_CALL(339947, 0, qct::VR_Burn_LavaFrame);
	// VR_Burn_MapBodiesFrame(); // VR: monsters and bodies touching the map's flames catch fire (vr_burning.qc)
	QCPP_CALL(339948, 0, qct::VR_Burn_MapBodiesFrame);
	// VR_Burn_LavaNailsWater(); // VR: lava nails going into water are put out (vr_burning.qc)
	QCPP_CALL(339949, 0, qct::VR_Burn_LavaNailsWater);
	// VR_Grapple_WorldFrame(); // VR: the grappling hooks whose guns lie about (vr_grapple.qc)
	QCPP_CALL(339950, 0, qct::VR_Grapple_WorldFrame);
	// VR_Throw_SelfFrame(); // VR: things you threw hurt you once vr_throw_self_grace is over (vr_carry.qc)
	QCPP_CALL(339951, 0, qct::VR_Throw_SelfFrame);
	// VR_Decap_DebugFrame(); // VR: Debug > Show Hit Zones (vr_decap.qc; hitzones: was only in the tests' frame, never shipped)
	QCPP_CALL(339952, 0, qct::VR_Decap_DebugFrame);
#ifdef QVR_TESTS
	// VR_TestsFrame(); // the tests' frames, once each (vr_testutil.qc)
	QCPP_CALL(339953, 0, qct::VR_TestsFrame);
#endif
	// framecount = framecount + 1;
	G->framecount = G->framecount + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// world.qc:663
void bodyque ()
{
	QCPP_ENTERF(4635, 1);
	// };
	QCPP_LEAVE(); return;
}

// world.qc:668
void InitBodyQue ()
{
	QCPP_ENTERF(4636, 1);
	int t0;
	// bodyque_head = spawn();
	G->bodyque_head = QBUILTINI(qb::spawn);
	// bodyque_head.classname = "bodyque";
	QSETI(G->bodyque_head, fld::classname, 339959, QSTR(57273, "bodyque"));
	// bodyque_head.owner = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->bodyque_head, fld::owner, 339962, I(OFS_RETURN));
	// bodyque_head.owner.classname = "bodyque";
	QSETI(E(G->bodyque_head)->owner, fld::classname, 339965, QSTR(57273, "bodyque"));
	// bodyque_head.owner.owner = spawn();
	t0 = E(G->bodyque_head)->owner;
	QBUILTIN(qb::spawn);
	QSETI(t0, fld::owner, 339969, I(OFS_RETURN));
	// bodyque_head.owner.owner.classname = "bodyque";
	QSETI(E(E(G->bodyque_head)->owner)->owner, fld::classname, 339973, QSTR(57273, "bodyque"));
	// bodyque_head.owner.owner.owner = spawn();
	t0 = E(E(G->bodyque_head)->owner)->owner;
	QBUILTIN(qb::spawn);
	QSETI(t0, fld::owner, 339978, I(OFS_RETURN));
	// bodyque_head.owner.owner.owner.classname = "bodyque";
	QSETI(E(E(E(G->bodyque_head)->owner)->owner)->owner, fld::classname, 339983, QSTR(57273, "bodyque"));
	// bodyque_head.owner.owner.owner.owner = bodyque_head;
	QSETI(E(E(E(G->bodyque_head)->owner)->owner)->owner, fld::owner, 339988, G->bodyque_head);
	// };
	QCPP_LEAVE(); return;
}

// world.qc:684
void CopyToBodyQue (int ent)
{
	QCPP_ENTERF(4637, 35);
	// bodyque_head.skin = ent.skin;
	QSETF(G->bodyque_head, fld::skin, 339992, E(ent)->skin);
	// bodyque_head.angles = ent.angles;
	QSETV3(G->bodyque_head, fld::angles, 339995, E(ent)->angles);
	// bodyque_head.model = ent.model;
	QSETI(G->bodyque_head, fld::model, 339998, E(ent)->model);
	// bodyque_head.modelindex = ent.modelindex;
	QSETF(G->bodyque_head, fld::modelindex, 340001, E(ent)->modelindex);
	// bodyque_head.frame = ent.frame;
	QSETF(G->bodyque_head, fld::frame, 340004, E(ent)->frame);
	// bodyque_head.colormap = ent.colormap;
	QSETF(G->bodyque_head, fld::colormap, 340007, E(ent)->colormap);
	// bodyque_head.movetype = ent.movetype;
	QSETF(G->bodyque_head, fld::movetype, 340010, E(ent)->movetype);
	// bodyque_head.velocity = ent.velocity;
	QSETV3(G->bodyque_head, fld::velocity, 340013, E(ent)->velocity);
	// bodyque_head.flags = 0;
	QSETF(G->bodyque_head, fld::flags, 340015, 0.0f);
	// bodyque_head.vr_pp_type = ent.vr_pp_type; // VR: his plates as he lay dead, the body's own (vr_deathdoll.qc's too)
	QSETF(G->bodyque_head, fld::vr_pp_type, 340018, E(ent)->vr_pp_type);
	// bodyque_head.vr_pp_mask = ent.vr_pp_mask;
	QSETF(G->bodyque_head, fld::vr_pp_mask, 340021, E(ent)->vr_pp_mask);
	// setorigin(bodyque_head, ent.origin);
	QBUILTIN(qb::setorigin, G->bodyque_head, E(ent)->origin);
	// setsize(bodyque_head, ent.mins, ent.maxs);
	QBUILTIN(qb::setsize, G->bodyque_head, E(ent)->mins, E(ent)->maxs);
	// bodyque_head = bodyque_head.owner;
	G->bodyque_head = E(G->bodyque_head)->owner;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void main_ ()
{
	float *const qg = qcvm->globals;
	qc::main_ ();
	QCPP_DONEG();
}
void VR_World_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_World_Precache ();
	QCPP_DONEG();
}
void worldspawn ()
{
	float *const qg = qcvm->globals;
	qc::worldspawn ();
	QCPP_DONEG();
}
void StartFrame ()
{
	float *const qg = qcvm->globals;
	qc::StartFrame ();
	QCPP_DONEG();
}
void bodyque ()
{
	float *const qg = qcvm->globals;
	qc::bodyque ();
	QCPP_DONEG();
}
void InitBodyQue ()
{
	float *const qg = qcvm->globals;
	qc::InitBodyQue ();
	QCPP_DONEG();
}
void CopyToBodyQue ()
{
	float *const qg = qcvm->globals;
	qc::CopyToBodyQue (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
