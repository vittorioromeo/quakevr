// world.cpp -- the game code of QuakeC's world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_reload.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/weapons.h"
#include "gview/world.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int main = 4631;
constexpr int VR_World_Precache = 4632;
constexpr int worldspawn = 4633;
constexpr int StartFrame = 4634;
constexpr int bodyque = 4635;
constexpr int InitBodyQue = 4636;
constexpr int CopyToBodyQue = 4637;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// world.qc:2
void main_ ()
{
	QCPP_FN (main);
	bi::dprint (QS ("main function\n"));
	bi::precache_sound (QS ("misc/menu1.wav"));
	bi::precache_sound (QS ("misc/menu2.wav"));
	bi::precache_sound (QS ("misc/menu3.wav"));
	bi::precache_sound (QS ("ambience/water1.wav"));
	bi::precache_sound (QS ("ambience/wind2.wav"));
	bi::precache_sound (QS ("items/inv3.wav"));
}

// world.qc:178
void VR_World_Precache ()
{
	QCPP_FN (VR_World_Precache);
	bi::precache_sound (QS ("vr/splash_small1.wav"));
	bi::precache_sound (QS ("vr/splash_small2.wav"));
	bi::precache_sound (QS ("vr/splash_small3.wav"));
	bi::precache_sound (QS ("vr/splash_small4.wav"));
	bi::precache_sound (QS ("vr/splash_big1.wav"));
	bi::precache_sound (QS ("vr/splash_big2.wav"));
	bi::precache_sound (QS ("vr/splash_big3.wav"));
	bi::precache_sound (QS ("vr/splash_big4.wav"));
	bi::precache_sound (QS ("vr/splash_out1.wav"));
	bi::precache_sound (QS ("vr/plip1.wav"));
	bi::precache_sound (QS ("vr/plip2.wav"));
	bi::precache_sound (QS ("vr/plip3.wav"));
	bi::precache_sound (QS ("vr/plip4.wav"));
	bi::precache_sound (QS ("vr/slosh1.wav"));
	bi::precache_sound (QS ("vr/slosh2.wav"));
	bi::precache_sound (QS ("vr/slosh3.wav"));
	bi::precache_sound (QS ("vr/slosh4.wav"));
	bi::precache_sound (QS ("vr/stroke1.wav"));
	bi::precache_sound (QS ("vr/stroke2.wav"));
	bi::precache_sound (QS ("vr/stroke3.wav"));
	bi::precache_sound (QS ("vr/stroke4.wav"));
	// strokes under water (synthesised: make_sounds.py)
	bi::precache_sound (QS ("vr/swim_soft1.wav"));
	bi::precache_sound (QS ("vr/swim_soft2.wav"));
	bi::precache_sound (QS ("vr/swim_soft3.wav"));
	bi::precache_sound (QS ("vr/swim_hard1.wav"));
	bi::precache_sound (QS ("vr/swim_hard2.wav"));
	bi::precache_sound (QS ("vr/swim_hard3.wav"));
	bi::precache_sound (QS ("vr/headshot.wav"));
	bi::precache_sound (QS ("vr/shove.wav"));
	bi::precache_sound (QS ("vr/bash.wav"));
	bi::precache_sound (QS ("vr/bash_parry.wav"));
	bi::precache_sound (QS ("vr/parry.wav"));
	// (your weapon knocked out: vr_playerdisarm.qc VR_PD_Disarm)
	bi::precache_sound (QS ("vr/disarm_clang.wav"));
	bi::precache_sound (QS ("vr/disarm_sting.wav"));
	// the neck snap's crack (vr_foegrab_throw.qc; Misc/quakevr/make_necksnap_sound.py)
	bi::precache_sound (QS ("vr/necksnap.wav"));
	// counter-attacks (vr_counter_sound; vr_melee.qc): the window opening,
	bi::precache_sound (QS ("vr/counter_open.wav"));
	// and a counter landing
	bi::precache_sound (QS ("vr/counter.wav"));
	// a caught grenade lit (vr_grenade.qc),
	bi::precache_sound (QS ("vr/grenade_fuse.wav"));
	// and its ticks
	bi::precache_sound (QS ("vr/grenade_tick.wav"));
	// a hand grenade taken from the pouch or put back (vr_grenade.qc),
	bi::precache_sound (QS ("vr/grenade_pouch.wav"));
	// its pin pulled
	bi::precache_sound (QS ("vr/grenade_pin.wav"));
	// pommel, hilt and butt strikes (VR_Melee_HitSound)
	bi::precache_sound (QS ("vr/pommel1.wav"));
	bi::precache_sound (QS ("vr/pommel2.wav"));
	bi::precache_sound (QS ("vr/pommel3.wav"));
	// slaps (VR_Melee_HitSound, vr_melee_slap)
	bi::precache_sound (QS ("vr/slap1.wav"));
	bi::precache_sound (QS ("vr/slap2.wav"));
	bi::precache_sound (QS ("vr/slap3.wav"));
	// a slap's whoosh, landing or not (VR_Melee_Whoosh)
	bi::precache_sound (QS ("vr/slap_whoosh1.wav"));
	bi::precache_sound (QS ("vr/slap_whoosh2.wav"));
	// a thrown gib's splat
	bi::precache_sound (QS ("zombie/z_miss.wav"));
	bi::precache_sound (QS ("fisthit.wav"));
	bi::precache_sound (QS ("knight/sword1.wav"));
	bi::precache_sound (QS ("knight/sword2.wav"));
	bi::precache_sound (QS ("vr/phys/grab_wood1.wav"));
	bi::precache_sound (QS ("vr/phys/grab_wood2.wav"));
	bi::precache_sound (QS ("vr/phys/grab_wood3.wav"));
	bi::precache_sound (QS ("vr/phys/grab_metal1.wav"));
	bi::precache_sound (QS ("vr/phys/grab_metal2.wav"));
	bi::precache_sound (QS ("vr/phys/grab_metal3.wav"));
	bi::precache_sound (QS ("vr/phys/grab_stone1.wav"));
	bi::precache_sound (QS ("vr/phys/grab_stone2.wav"));
	bi::precache_sound (QS ("vr/phys/grab_stone3.wav"));
	bi::precache_sound (QS ("vr/phys/flesh_m1.wav"));
	bi::precache_sound (QS ("vr/phys/flesh_m2.wav"));
	bi::precache_sound (QS ("vr/phys/flesh_m3.wav"));
	bi::precache_sound (QS ("vr/phys/flesh_m4.wav"));
	bi::precache_model (QS ("progs/v_ksword.mdl"));
	bi::precache_model (QS ("progs/v_hksword.mdl"));
	// (the dagger: a kind of the knight's sword, VR_SWORDKIND_DAGGER)
	bi::precache_model (QS ("progs/v_dagger.mdl"));
	// (the spear: a kind of the knight's sword, VR_SWORDKIND_SPEAR)
	bi::precache_model (QS ("progs/v_spear.mdl"));
	// VR: the ogres' chainsaw (vr_chainsaw.qc)
	qc::VR_Chainsaw_Precache ();
	// VR: the crowbar (vr_crowbar.qc)
	qc::VR_Crowbar_Precache ();
	// VR: the toolgun (vr_toolgun.qc)
	qc::VR_Toolgun_Precache ();
	// VR: the nail pistol (vr_nailpistol.qc)
	qc::VR_NailPistol_Precache ();
	// VR: the flare gun (vr_flaregun.qc)
	qc::VR_FlareGun_Precache ();
	// VR: the heavy revolver (vr_revolver.qc)
	qc::VR_Revolver_Precache ();
	// VR: Dawn of the Machine's weapons, when its data is there (vr_mg3_weapons.qc)
	qc::VR_MG3_Weapons_Precache ();
	// VR: the grunts' shotguns and the enforcers' laser rifles (vr_enemyguns.qc)
	qc::VR_EnemyGuns_Precache ();
	// VR: rocks and bricks lying about (vr_debris.qc)
	qc::VR_Debris_Precache ();
	// VR: the bayonet (vr_bayonet.qc: a prop on its own; the shotguns' attachment)
	qc::VR_Bayonet_Precache ();
	// VR: small gibs' squishes (vr_smallgibs.qc)
	qc::VR_SmallGib_Precache ();
	// VR: wooden crates (vr_crates.qc)
	qc::VR_Crates_Precache ();
	// VR: immersive reloading's shells and sounds (vr_reload.qc)
	qc::VR_Reload_Precache ();
	// VR: armed humanoid replacements' bodies and weapons, when on (vr_armedrepl.qc)
	qc::VR_AGR_Precache ();
	// VR: the armed kinds' armour debris models and break sounds (vr_armedrepl.qc)
	qc::VR_AGR_PrecacheArmour ();
	// VR: and the player's (vr_playerplates.qc)
	qc::VR_PP_Precache ();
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
	QCPP_FN (worldspawn);
	// elitereload (2026-12-05): the skill global as StartFrame sets it, now before the map's entities spawn. StartFrame
	// runs only after them, so every spawn function read 0 (Easy): no Hard/Nightmare elite roll, no skill alternative ammo,
	// Easy's bayonet chance, whatever the skill (ROUND26 "elitereload").
	G->skill = qbi::cvar_hget (G->cvarh_skill);
	// (what the files on disk make available: the precaches below and every spawn function read it)
	qc::VR_Pack_Refresh ();
	G->vr_save_campaign = qbi::cvar_hget (G->cvarh_vr_campaign);
	float t0 = 1.0f + qc::VR_Pack_Hipnotic ();
	G->vr_save_packmask = t0 + (2.0f * qc::VR_Pack_Rogue ());
	G->lastspawn = G->world;
	game::self ().set (&qfields::health, 0.0f);
	// QVR: the map's flames, as they spawn (vr_walltorch.qc)
	G->vr_fire_spots = 0.0f;
	// QVR: recording mode is the map's own (info_vr_trailer sets it: vr_trailer.qc)
	bi::cvar_set (QS ("vr_recording_clean_map"), QS ("0"));
	if (QCPP_SEQ (G->mapname, QS ("vrtutorial")))
	{
		// QVR: the tutorial started once: VR starts in the hub from now on
		bi::cvar_set (QS ("vr_tutorial_started"), QS ("1"));
	}
	qc::BotInit ();
	qc::InitBodyQue ();
	qc::InitBulletHoles ();
	if (QCPP_SEQ (E (G->self)->model, QS ("maps/e1m8.bsp")))
	{
		bi::cvar_set (QS ("sv_gravity"), QS ("100"));
	}
	else
	{
		bi::cvar_set (QS ("sv_gravity"), QS ("800"));
	}
	G->fog_global_density = E (G->world)->ideal_yaw;
	G->fog_global_color = E (G->world)->view_ofs;
	// get weapon precaches
	qc::W_Precache ();
	// precache the runes
	qc::RunePrecache ();
	// landing thud
	bi::precache_sound (QS ("demon/dland2.wav"));
	// QVR: a ragdoll smashed into a wall or the floor (VR_RagSmash)
	bi::precache_sound (QS ("zombie/z_hit.wav"));
	// landing splash
	bi::precache_sound (QS ("misc/h2ohit1.wav"));
	// VR: Quake VR's own sounds and models every map has (below)
	qc::VR_World_Precache ();
	// item respawn sound
	bi::precache_sound (QS ("items/itembk2.wav"));
	// player jump
	bi::precache_sound (QS ("player/plyrjmp8.wav"));
	// player landing
	bi::precache_sound (QS ("player/land.wav"));
	// player hurt landing
	bi::precache_sound (QS ("player/land2.wav"));
	// drowning pain
	bi::precache_sound (QS ("player/drown1.wav"));
	// drowning pain
	bi::precache_sound (QS ("player/drown2.wav"));
	// gasping for air
	bi::precache_sound (QS ("player/gasp1.wav"));
	// taking breath
	bi::precache_sound (QS ("player/gasp2.wav"));
	// drowning death
	bi::precache_sound (QS ("player/h2odeath.wav"));
	// talk
	bi::precache_sound (QS ("misc/talk.wav"));
	// telefrag
	bi::precache_sound (QS ("player/teledth1.wav"));
	// teleport sounds
	bi::precache_sound (QS ("misc/r_tele1.wav"));
	bi::precache_sound (QS ("misc/r_tele2.wav"));
	bi::precache_sound (QS ("misc/r_tele3.wav"));
	bi::precache_sound (QS ("misc/r_tele4.wav"));
	bi::precache_sound (QS ("misc/r_tele5.wav"));
	// ammo pick up
	bi::precache_sound (QS ("weapons/lock4.wav"));
	// weapon up
	bi::precache_sound (QS ("weapons/pkup.wav"));
	// armor up
	bi::precache_sound (QS ("items/armor1.wav"));
	// lightning
	bi::precache_sound (QS ("weapons/lhit.wav"));
	// lightning start
	bi::precache_sound (QS ("weapons/lstart.wav"));
	bi::precache_sound (QS ("items/damage3.wav"));
	bi::precache_sound (QS ("misc/secret.wav"));
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		bi::precache_sound (QS ("honey/ting1.wav"));
		bi::precache_sound (QS ("honey/ting2.wav"));
		bi::precache_sound (QS ("honey/ting3.wav"));
		bi::precache_sound (QS ("honey/ting4.wav"));
	}
	bi::precache_sound (QS ("buttons/switch02.wav"));
	// lightning for boss
	bi::precache_sound (QS ("misc/power.wav"));
	// player gib sound
	bi::precache_sound (QS ("player/gib.wav"));
	// player gib sound
	bi::precache_sound (QS ("player/udeath.wav"));
	// gib sound
	bi::precache_sound (QS ("player/tornoff2.wav"));
	bi::precache_sound (QS ("player/pain1.wav"));
	bi::precache_sound (QS ("player/pain2.wav"));
	bi::precache_sound (QS ("player/pain3.wav"));
	bi::precache_sound (QS ("player/pain4.wav"));
	bi::precache_sound (QS ("player/pain5.wav"));
	bi::precache_sound (QS ("player/pain6.wav"));
	bi::precache_sound (QS ("player/death1.wav"));
	bi::precache_sound (QS ("player/death2.wav"));
	bi::precache_sound (QS ("player/death3.wav"));
	bi::precache_sound (QS ("player/death4.wav"));
	bi::precache_sound (QS ("player/death5.wav"));
	// ax swoosh
	bi::precache_sound (QS ("weapons/ax1.wav"));
	// ax hit meat
	bi::precache_sound (QS ("player/axhit1.wav"));
	// a blade going into flesh, the grapple's hook too
	bi::precache_sound (QS ("vr/blade_flesh_in.wav"));
	// and pulled out of it
	bi::precache_sound (QS ("vr/blade_flesh_out.wav"));
	// precache_sound(QVR_SOUND_AXHIT_VOICE);      // ... a player hit by one, his grunt (his voice: vr_voice)
	bi::precache_sound (Str (G->QVR_SOUND_AXHIT_VOICE_));
	// ax hit world
	bi::precache_sound (QS ("player/axhit2.wav"));
	// player jumping into water
	bi::precache_sound (QS ("player/h2ojump.wav"));
	// player enter slime
	bi::precache_sound (QS ("player/slimbrn2.wav"));
	// player enter water
	bi::precache_sound (QS ("player/inh2o.wav"));
	// player enter lava
	bi::precache_sound (QS ("player/inlava.wav"));
	// leaving water sound
	bi::precache_sound (QS ("misc/outwater.wav"));
	// lava burn
	bi::precache_sound (QS ("player/lburn1.wav"));
	// lava burn
	bi::precache_sound (QS ("player/lburn2.wav"));
	// swimming
	bi::precache_sound (QS ("misc/water1.wav"));
	// swimming
	bi::precache_sound (QS ("misc/water2.wav"));
	bi::precache_sound (QS ("misc/flys.wav"));
	// QVR: stops the flies (VR_Head_StopFlies), a fire's crackle (VR_Burn_Crackle)
	bi::precache_sound (QS ("misc/null.wav"));
	// QVR: a burning body's crackle (VR_Burn_Crackle; the wall torches' loop)
	bi::precache_sound (QS ("ambience/fire1.wav"));
	bi::precache_sound (QS ("misc/shortexp.wav"));
	bi::precache_sound (QS ("misc/longexpl.wav"));
	bi::precache_sound (QS ("misc/foot1.wav"));
	bi::precache_sound (QS ("misc/foot2.wav"));
	bi::precache_sound (QS ("misc/foot3.wav"));
	bi::precache_sound (QS ("misc/foot4.wav"));
	bi::precache_sound (QS ("misc/foot5.wav"));
	bi::precache_sound (QS ("misc/foot6.wav"));
	bi::precache_sound (QS ("misc/foot7.wav"));
	bi::precache_model (QS ("progs/player.mdl"));
	// (the avatar's own ragdolls, each build's: vr_deathdoll.qc)
	qc::VR_DeathDoll_Precache ();
	bi::precache_model (QS ("progs/eyes.mdl"));
	bi::precache_model (QS ("progs/h_player.mdl"));
	bi::precache_model (QS ("progs/gib1.mdl"));
	bi::precache_model (QS ("progs/gib2.mdl"));
	bi::precache_model (QS ("progs/gib3.mdl"));
	// drowning bubbles
	bi::precache_model (QS ("progs/s_bubble.spr"));
	// sprite explosion
	bi::precache_model (QS ("progs/s_explod.spr"));
	bi::precache_model (QS ("progs/v_axe.mdl"));
	bi::precache_model (QS ("progs/v_shot.mdl"));
	bi::precache_model (QS ("progs/v_nail.mdl"));
	bi::precache_model (QS ("progs/v_rock.mdl"));
	bi::precache_model (QS ("progs/v_shot2.mdl"));
	bi::precache_model (QS ("progs/v_nail2.mdl"));
	bi::precache_model (QS ("progs/v_rock2.mdl"));
	bi::precache_model (QS ("progs/v_laserg.mdl"));
	bi::precache_model (QS ("progs/v_hammer.mdl"));
	bi::precache_model (QS ("progs/v_prox.mdl"));
	bi::precache_model (QS ("progs/proxbomb.mdl"));
	// for lightning gun
	bi::precache_model (QS ("progs/bolt.mdl"));
	// for lightning gun
	bi::precache_model (QS ("progs/bolt2.mdl"));
	// for boss shock
	bi::precache_model (QS ("progs/bolt3.mdl"));
	// for testing
	bi::precache_model (QS ("progs/lavaball.mdl"));
	bi::precache_model (QS ("progs/lasrspik.mdl"));
	bi::precache_model (QS ("progs/missile.mdl"));
	bi::precache_model (QS ("progs/grenade.mdl"));
	bi::precache_model (QS ("progs/spike.mdl"));
	bi::precache_model (QS ("progs/s_spike.mdl"));
	bi::precache_model (QS ("progs/backpack.mdl"));
	bi::precache_model (QS ("progs/zom_gib.mdl"));
	bi::precache_model (QS ("progs/v_light.mdl"));
	bi::precache_model (QS ("progs/hand.mdl"));
	bi::precache_model (QS ("progs/wpnbutton.mdl"));
	// fist hit world
	bi::precache_sound (QS ("fisthit.wav"));
	// out of ammo
	bi::precache_sound (QS ("gunclick.wav"));
	// force grab
	bi::precache_sound (QS ("forcegrab.wav"));
	// reload
	bi::precache_sound (QS ("reload1.wav"));
	// shield impact
	bi::precache_sound (QS ("enforcer/enfstop.wav"));
	bi::precache_sound (QS ("items/damage2.wav"));
	bi::precache_model (QS ("progs/v_lava.mdl"));
	bi::precache_model (QS ("progs/v_lava2.mdl"));
	bi::precache_model (QS ("progs/v_multi.mdl"));
	bi::precache_model (QS ("progs/v_multi2.mdl"));
	bi::precache_model (QS ("progs/v_light_plasma.mdl"));
	bi::precache_model (QS ("progs/mervup.mdl"));
	bi::precache_model (QS ("progs/hook.mdl"));
	bi::precache_model (QS ("progs/v_grpple.mdl"));
	if (G->vr_have_plasma != 0.0f)
	{
		bi::precache_sound (QS ("plasma/explode.wav"));
		bi::precache_sound (QS ("plasma/flight.wav"));
		bi::precache_sound (QS ("plasma/fire.wav"));
		bi::precache_model (QS ("progs/plasma.mdl"));
	}
	if (G->vr_have_shield != 0.0f)
	{
		bi::precache_sound (QS ("shield/hit.wav"));
		bi::precache_model (QS ("progs/shield.mdl"));
		bi::precache_model (QS ("progs/p_shield.mdl"));
	}
	if (G->vr_have_belt != 0.0f)
	{
		bi::precache_sound (QS ("belt/use.wav"));
	}
	if (G->vr_have_multirockets != 0.0f)
	{
		bi::precache_model (QS ("progs/rockup.mdl"));
		bi::precache_model (QS ("progs/rockup_d.mdl"));
	}
	if (G->vr_have_lava != 0.0f)
	{
		bi::precache_model (QS ("progs/lspike.mdl"));
	}
	bi::lightstyle (0.0f, QS ("m"));
	bi::lightstyle (1.0f, QS ("mmnmmommommnonmmonqnmmo"));
	bi::lightstyle (2.0f, QS ("abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"));
	bi::lightstyle (3.0f, QS ("mmmmmaaaaammmmmaaaaaabcdefgabcdefg"));
	bi::lightstyle (4.0f, QS ("mamamamamama"));
	bi::lightstyle (5.0f, QS ("jklmnopqrstuvwxyzyxwvutsrqponmlkj"));
	bi::lightstyle (6.0f, QS ("nmonqnmomnmomomno"));
	bi::lightstyle (7.0f, QS ("mmmaaaabcdefgmmmmaaaammmaamm"));
	bi::lightstyle (8.0f, QS ("mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"));
	bi::lightstyle (9.0f, QS ("aaaaaaaazzzzzzzz"));
	bi::lightstyle (10.0f, QS ("mmamammmmammamamaaamammma"));
	bi::lightstyle (11.0f, QS ("abcdefghijklmnopqrrqponmlkjihgfedcba"));
	bi::lightstyle (63.0f, QS ("a"));
	qc::StopEarthQuake ();
	G->footsteps = 1.0f;
	// AD support: AD's world setup in an AD map (vr_ad_bridge.qc)
	qc::AD_WorldSpawn (game::self ());
	// Copper's world setup in a Copper map (vr_copper_bridge.qc)
	qc::CU_WorldSpawn (game::self ());
	// QVR: Survival Arena's wave director (vr_arena.qc; nothing runs unless the map is an arena map or vr_arena is set)
	qc::VR_ARENA_WorldSpawn ();
}

// world.qc:604
void StartFrame ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: StartFrame");
	QCPP_FN (StartFrame);
	qc::BotFrame ();
	F (OFS_PARM0) = G->cvarh_teamplay;
	QCPP_BUILTIN (339919, 1, 241); // cvar_hget
	G->teamplay = F (OFS_RETURN);
	F (OFS_PARM0) = G->cvarh_skill;
	QCPP_BUILTIN (339922, 1, 241); // cvar_hget
	G->skill = F (OFS_RETURN);
	qc::VR_CVars_Frame ();
	// QVR: the stealth AI switched off: the monsters back to Quake's AI (vr_stealth.qc)
	qc::VR_Stealth_Frame ();
	// QVR: Show Melee Arcs: the arcs and reaches the engine draws (fight.qc)
	qc::VR_MeleeArc_ShowFrame ();
	// QVR: Show Disarm Volumes: the armed humanoids' disarm volumes the engine draws (vr_disarmviz.qc)
	qc::VR_DV_Frame ();
	// QVR: Show Aim Cones: the ranged monsters' cones the engine draws (vr_aimcone.qc)
	qc::VR_AimCone_ShowFrame ();
	// QVR: Debug's Go to a Lesson (vrtutorial only: vr_tutorial.qc)
	qc::VR_Tutorial_Frame ();
	// QVR: the trailer scene's reset and log (vrtrailer only: vr_trailer.qc)
	qc::VR_Trailer_Frame ();
	qc::VR_Buttons_ChoiceFrame (); // the hub's chosen campaign's button held in (buttons.cpp)
	qc::MG_WorldFrame ();
	// QVR: armed humanoid replacements' loadouts, once a player is in (vr_armedrepl.qc)
	qc::VR_AGR_Frame ();
	// QVR: Survival Arena: the players down to their fists, once its clients are in (vr_arena.qc)
	qc::VR_ARENA_Frame ();
	// QVR: settled gibs, heads and limbs past Most Settled Gore, the farthest first (vr_dmloose.qc, qtune)
	qc::VR_GoreTrim_Frame ();
	// QVR: deathmatch's loose gibs and dropped weapons capped, the oldest first (vr_dmloose.qc, B13b)
	qc::VR_DMLoose_Frame ();
	qc::MGH_PowerupFrame ();
	qc::MG3_Frame ();
	// AD support: AD's frame in an AD map (vr_ad_bridge.qc)
	qc::AD_Frame ();
	// Copper's frame in a Copper map (vr_copper_bridge.qc)
	qc::CU_Frame ();
	// AD support: the fuelled guns lying about have their tanks (vr_ad_enemyguns.qc)
	qc::VR_FuelTank_Frame ();
	// AD support: the flails lying about have their heads (vr_ad_melee.qc)
	qc::VR_FlailHead_Frame ();
	// Quoth support: an entity's second name (targetname2) made, once a map (vr_quoth.qc)
	qc::VR_Quoth_Frame ();
	// the Super Axe's glow and chain (vr_mg3_weapons.qc)
	qc::VR_MG3_Weapons_Frame ();
	// VR: vr_deadanim_test (vr_deadanim.qc)
	qc::VR_DeadAnim_TestFrame ();
	// VR: dead monsters animating again, logged (vr_debug_deadanim, vr_deadanim.qc)
	qc::VR_DeadAnim_Frame ();
	// VR: monsters in slime and lava burn (vr_liquids.qc)
	qc::VR_Liquids_Frame ();
	// QVR: Rogue's buzzsaws cut the ragdolls in their blades (rogue_buzzsaw.qc)
	qc::VR_Buzzsaw_Frame ();
	// VR: wet up to where the liquid comes (vr_wounds.qc)
	qc::VR_Wounds_Frame ();
	// VR: at a new map's first frame, its crates (vr_crates.qc; before the rocks and bricks: they keep clear)
	qc::VR_Crates_Frame ();
	// VR: at a new map's first frame, its rocks and bricks (vr_debris.qc)
	qc::VR_Debris_Frame ();
	// VR: guns lying about load as held ones do (vr_reload.qc)
	qc::VR_Reload_PropsFrame ();
	// VR: the situational knockdowns' tests (vr_kdtrig_test; vr_kdtrig.qc)
	qc::VR_KdTrig_Frame ();
	// VR: monsters guard their heads from a hand swung at them (vr_ragdoll_active_guard, vr_hitreact.qc)
	qc::VR_Guard_Frame ();
	// VR: visible mapper flames burn tracked hands/body (vr_burning.qc)
	qc::VR_Burn_MapFrame ();
	// VR: nails through a torch's flame become lava nails (vr_burning.qc)
	qc::VR_Burn_NailFrame ();
	// VR: wood in lava catches fire (vr_burning.qc)
	qc::VR_Burn_LavaFrame ();
	// VR: monsters and bodies touching the map's flames catch fire (vr_burning.qc)
	qc::VR_Burn_MapBodiesFrame ();
	// VR: lava nails going into water are put out (vr_burning.qc)
	qc::VR_Burn_LavaNailsWater ();
	// VR: the grappling hooks whose guns lie about (vr_grapple.qc)
	qc::VR_Grapple_WorldFrame ();
	// VR: things you threw hurt you once vr_throw_self_grace is over (vr_carry.qc)
	qc::VR_Throw_SelfFrame ();
	// VR: Debug > Show Hit Zones (vr_decap.qc; hitzones: was only in the tests' frame, never shipped)
	qc::VR_Decap_DebugFrame ();
#ifdef QVR_TESTS
	// the tests' frames, once each (vr_testutil.qc)
	qc::VR_TestsFrame ();
#endif
	G->framecount = G->framecount + 1.0f;
}

// world.qc:663
void bodyque ()
{
	const FnFrame frame (fnum::bodyque);
}

// world.qc:668
void InitBodyQue ()
{
	QCPP_FN (InitBodyQue);
	G->bodyque_head = Ent (bi::spawn ().ofs ());
	G->bodyque_head.set (&qfields::classname, QS ("bodyque"));
	bi::spawn ();
	G->bodyque_head.set (&qfields::owner, Ent (I (OFS_RETURN)));
	Ent (E (G->bodyque_head)->owner).set (&qfields::classname, QS ("bodyque"));
	int t0 = E (G->bodyque_head)->owner.ofs ();
	Ent (t0).set (&qfields::owner, bi::spawn ());
	Ent (E (E (G->bodyque_head)->owner)->owner).set (&qfields::classname, QS ("bodyque"));
	t0 = E (E (G->bodyque_head)->owner)->owner.ofs ();
	Ent (t0).set (&qfields::owner, bi::spawn ());
	Ent (E (E (E (G->bodyque_head)->owner)->owner)->owner).set (&qfields::classname, QS ("bodyque"));
	Ent (E (E (E (G->bodyque_head)->owner)->owner)->owner).set (&qfields::owner, G->bodyque_head);
}

// world.qc:684
void CopyToBodyQue (Ent ent)
{
	QCPP_FN (CopyToBodyQue);
	G->bodyque_head.set (&qfields::skin, E (ent)->skin);
	G->bodyque_head.set (&qfields::angles, E (ent)->angles);
	G->bodyque_head.set (&qfields::model, E (ent)->model);
	G->bodyque_head.set (&qfields::modelindex, E (ent)->modelindex);
	G->bodyque_head.set (&qfields::frame, E (ent)->frame);
	G->bodyque_head.set (&qfields::colormap, E (ent)->colormap);
	G->bodyque_head.set (&qfields::movetype, E (ent)->movetype);
	G->bodyque_head.set (&qfields::velocity, E (ent)->velocity);
	G->bodyque_head.set (&qfields::flags, 0.0f);
	// VR: his plates as he lay dead, the body's own (vr_deathdoll.qc's too)
	G->bodyque_head.set (&qfields::vr_pp_type, E (ent)->vr_pp_type);
	G->bodyque_head.set (&qfields::vr_pp_mask, E (ent)->vr_pp_mask);
	bi::setorigin (G->bodyque_head, E (ent)->origin);
	bi::setsize (G->bodyque_head, E (ent)->mins, E (ent)->maxs);
	G->bodyque_head = E (G->bodyque_head)->owner;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
