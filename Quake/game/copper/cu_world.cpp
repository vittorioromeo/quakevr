// cu_world.cpp -- the game code of QuakeC's copper/cu_world.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/vr.h"
#include "gview/copper/cu_world.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int cu_light_lev = 4310;
constexpr int sounds = 100;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_worldspawn = 22144;
constexpr int cu_bodyqueue = 22145;
constexpr int cu_InitBodyQueue = 22146;
constexpr int cu_CopyToBodyQueue = 22147;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bodyqueue {75871}; // "bodyqueue"
constexpr game::StrImm demon_dland2_wav {53818}; // "demon/dland2.wav"
constexpr game::StrImm e1m8 {75865}; // "e1m8"
constexpr game::StrImm e4m5 {75866}; // "e4m5"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_inv2_wav {54012}; // "items/inv2.wav"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm items_itembk2_wav {53877}; // "items/itembk2.wav"
constexpr game::StrImm items_pack_wav {75769}; // "items/pack.wav"
constexpr game::StrImm items_patch_wav {75770}; // "items/patch.wav"
constexpr game::StrImm items_protect2_wav {54004}; // "items/protect2.wav"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm items_suit2_wav {54008}; // "items/suit2.wav"
constexpr game::StrImm key {75757}; // "Key"
constexpr game::StrImm misc_h2ohit1_wav {61168}; // "misc/h2ohit1.wav"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm misc_outwater_wav {56564}; // "misc/outwater.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm misc_w_under2_wav {75869}; // "misc/w_under2.wav"
constexpr game::StrImm misc_w_under_wav {75868}; // "misc/w_under.wav"
constexpr game::StrImm misc_water1_wav {56559}; // "misc/water1.wav"
constexpr game::StrImm misc_water2_wav {56560}; // "misc/water2.wav"
constexpr game::StrImm player_death1_wav {56815}; // "player/death1.wav"
constexpr game::StrImm player_death2_wav {56816}; // "player/death2.wav"
constexpr game::StrImm player_death3_wav {56817}; // "player/death3.wav"
constexpr game::StrImm player_death4_wav {56818}; // "player/death4.wav"
constexpr game::StrImm player_death5_wav {56819}; // "player/death5.wav"
constexpr game::StrImm player_drown1_wav {56801}; // "player/drown1.wav"
constexpr game::StrImm player_drown2_wav {56802}; // "player/drown2.wav"
constexpr game::StrImm player_gasp1_wav {54521}; // "player/gasp1.wav"
constexpr game::StrImm player_gasp2_wav {54522}; // "player/gasp2.wav"
constexpr game::StrImm player_gib_wav {56829}; // "player/gib.wav"
constexpr game::StrImm player_h2odeath_wav {56814}; // "player/h2odeath.wav"
constexpr game::StrImm player_h2ojump_wav {56590}; // "player/h2ojump.wav"
constexpr game::StrImm player_inh2o_wav {56566}; // "player/inh2o.wav"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm player_land_wav {53912}; // "player/land.wav"
constexpr game::StrImm player_lburn1_wav {56803}; // "player/lburn1.wav"
constexpr game::StrImm player_lburn2_wav {56804}; // "player/lburn2.wav"
constexpr game::StrImm player_pain1_wav {56805}; // "player/pain1.wav"
constexpr game::StrImm player_pain2_wav {56806}; // "player/pain2.wav"
constexpr game::StrImm player_pain3_wav {56807}; // "player/pain3.wav"
constexpr game::StrImm player_pain4_wav {56808}; // "player/pain4.wav"
constexpr game::StrImm player_pain5_wav {56809}; // "player/pain5.wav"
constexpr game::StrImm player_pain6_wav {56810}; // "player/pain6.wav"
constexpr game::StrImm player_plyrjmp8_wav {56561}; // "player/plyrjmp8.wav"
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm player_teledth1_wav {56800}; // "player/teledth1.wav"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm pr_checkextension {67897}; // "pr_checkextension"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_bolt2_mdl {61176}; // "progs/bolt2.mdl"
constexpr game::StrImm progs_bolt3_mdl {61177}; // "progs/bolt3.mdl"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_eyes_mdl {56552}; // "progs/eyes.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_explo2_spr {75870}; // "progs/s_explo2.spr"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm quake_ex {75867}; // "QUAKE_EX"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm sv_gravity {51111}; // "sv_gravity"
constexpr game::StrImm teamplay {51114}; // "teamplay"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

/*cu:QUAKED worldspawn (0 0 0) ?

Keys:
"light" default light level
"message" sets the title of the map
"sounds" CD track to play
"wad" which graphics wads to use. semicolon delineated, no spaces
"worldtype" style of keys to spawn
    0 = medieval
    1 = metal
    2 = base
"gravity" how fast your dreams come crashing down

"_sunlight" "#"
"_sun_mangle" "# # 0" yaw pitch roll. pitch is 90 to -90 degrees up to down.
"_sunlight_color" "# # #"

"_dirt" use dirtmapping
"_dirtdepth" length of dirt rays, default 128.
"_dirtscale" Scale factor used in dirt calculations, default 1 (higher is darker)
"_dirtgain" Exponent used in dirt calculation, default 1 (lower is darker)
*/
// copper/cu_world.qc:64
void cu_worldspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_worldspawn);
	G->cu_lastspawn = G->world;
	G->cu_startingserverflags = G->serverflags;
	qc::cu_InitBodyQueue ();
	// moved to lights.qc
	qc::cu_InitLightStyles ();
	if (!QI (self->gravity))
	{
		if (QCPP_SEQ (G->mapname, qstr::e1m8))
		{
			self.set (&qfields::gravity, 100.0f);
		}
		else
		{
			self.set (&qfields::gravity, 800.0f);
		}
	}
	bi::cvar_set (qstr::sv_gravity, Str (QI (bi::ftos (self->gravity).bits ())));
	if (QCPP_SEQ (G->mapname, qstr::e4m5))
	{
		G->cu_sandyMadeThis = 1.0f;
	}
	G->teamplay = bi::cvar (qstr::teamplay);
	G->cu_skill = bi::cvar (qstr::skill);
	// shut up FTEQCC warning
	QSETF (self, fld::cu_light_lev, 795158, 0.0f);
	// -1 -> 0 switch, if world has fog values
	qc::cu_fog_fixKeys (self);
	// default if there are no keys placed in the map
	G->cu_keyType = qstr::key;
	if (bi::cvar (qstr::pr_checkextension) != 0.0f)
	{
		if (bi::cu_checkextension (qstr::quake_ex.id ()) != 0.0f)
		{
			G->cu_isKex = 1.0f;
		}
		// absolute madness. see void() target_music_use
	}
	G->cu_cdtrack = QCPP_ADDRESS (G->world, fld::sounds, 795171);
	// get weapon precaches
	qc::cu_W_Precache ();
	bi::precache_sound (qstr::misc_null_wav);
	// landing thud
	bi::precache_sound (qstr::demon_dland2_wav);
	// landing splash
	bi::precache_sound (qstr::misc_h2ohit1_wav);
	// item respawn sound
	bi::precache_sound (qstr::items_itembk2_wav);
	// player jump
	bi::precache_sound (qstr::player_plyrjmp8_wav);
	// player landing
	bi::precache_sound (qstr::player_land_wav);
	// player hurt landing
	bi::precache_sound (qstr::player_land2_wav);
	// drowning pain
	bi::precache_sound (qstr::player_drown1_wav);
	// drowning pain
	bi::precache_sound (qstr::player_drown2_wav);
	// gasping for air
	bi::precache_sound (qstr::player_gasp1_wav);
	// taking breath
	bi::precache_sound (qstr::player_gasp2_wav);
	// drowning death
	bi::precache_sound (qstr::player_h2odeath_wav);
	// talk
	bi::precache_sound (qstr::misc_talk_wav);
	// telefrag
	bi::precache_sound (qstr::player_teledth1_wav);
	// teleport sounds
	bi::precache_sound (qstr::misc_r_tele1_wav);
	bi::precache_sound (qstr::misc_r_tele2_wav);
	bi::precache_sound (qstr::misc_r_tele3_wav);
	bi::precache_sound (qstr::misc_r_tele4_wav);
	bi::precache_sound (qstr::misc_r_tele5_wav);
	// suit (finish)
	bi::precache_sound (qstr::items_suit2_wav);
	// pent (finish)
	bi::precache_sound (qstr::items_protect2_wav);
	// pent (protect)
	bi::precache_sound (qstr::items_protect3_wav);
	// ring (finish)
	bi::precache_sound (qstr::items_inv2_wav);
	// ring (idle)
	bi::precache_sound (qstr::items_inv3_wav);
	// quad (finish)
	bi::precache_sound (qstr::items_damage2_wav);
	// quad (attack)
	bi::precache_sound (qstr::items_damage3_wav);
	// ammo pick up
	bi::precache_sound (qstr::weapons_lock4_wav);
	// weapon up
	bi::precache_sound (qstr::weapons_pkup_wav);
	// armor up
	bi::precache_sound (qstr::items_armor1_wav);
	// backpacks can play either of these
	qc::cu_precache_sound3 (qstr::items_pack_wav);
	qc::cu_precache_sound3 (qstr::items_patch_wav);
	// player gib sound
	bi::precache_sound (qstr::player_gib_wav);
	// player gib sound
	bi::precache_sound (qstr::player_udeath_wav);
	// gib sound
	bi::precache_sound (qstr::player_tornoff2_wav);
	bi::precache_sound (qstr::player_pain1_wav);
	bi::precache_sound (qstr::player_pain2_wav);
	bi::precache_sound (qstr::player_pain3_wav);
	bi::precache_sound (qstr::player_pain4_wav);
	bi::precache_sound (qstr::player_pain5_wav);
	bi::precache_sound (qstr::player_pain6_wav);
	bi::precache_sound (qstr::player_death1_wav);
	bi::precache_sound (qstr::player_death2_wav);
	bi::precache_sound (qstr::player_death3_wav);
	bi::precache_sound (qstr::player_death4_wav);
	bi::precache_sound (qstr::player_death5_wav);
	// player jumping into water
	bi::precache_sound (qstr::player_h2ojump_wav);
	// player enter slime
	bi::precache_sound (qstr::player_slimbrn2_wav);
	// player enter water
	bi::precache_sound (qstr::player_inh2o_wav);
	// player enter lava
	bi::precache_sound (qstr::player_inlava_wav);
	// leaving water sound
	bi::precache_sound (qstr::misc_outwater_wav);
	// copper: diving water sound
	bi::precache_sound (qstr::misc_w_under_wav);
	// copper: diving water sound
	bi::precache_sound (qstr::misc_w_under2_wav);
	// lava burn
	bi::precache_sound (qstr::player_lburn1_wav);
	// lava burn
	bi::precache_sound (qstr::player_lburn2_wav);
	// swimming
	bi::precache_sound (qstr::misc_water1_wav);
	// swimming
	bi::precache_sound (qstr::misc_water2_wav);
	bi::precache_model (qstr::progs_player_mdl);
	bi::precache_model (qstr::progs_eyes_mdl);
	bi::precache_model (qstr::progs_h_player_mdl);
	bi::precache_model (qstr::progs_gib1_mdl);
	bi::precache_model (qstr::progs_gib2_mdl);
	bi::precache_model (qstr::progs_gib3_mdl);
	// drowning bubbles
	bi::precache_model (qstr::progs_s_bubble_spr);
	// sprite explosion
	bi::precache_model (qstr::progs_s_explod_spr);
	// sprite weak explosion
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_s_explo2_spr, qstr::progs_s_explod_spr).bits ())));
	// for lightning gun
	bi::precache_model (qstr::progs_bolt_mdl);
	// for lightning gun
	bi::precache_model (qstr::progs_bolt2_mdl);
	// for boss shock
	bi::precache_model (qstr::progs_bolt3_mdl);
	// for testing
	bi::precache_model (qstr::progs_lavaball_mdl);
	bi::precache_model (qstr::progs_missile_mdl);
	bi::precache_model (qstr::progs_grenade_mdl);
	bi::precache_model (qstr::progs_spike_mdl);
	bi::precache_model (qstr::progs_backpack_mdl);
	bi::precache_model (qstr::progs_zom_gib_mdl);
}

// copper/cu_world.qc:229
void cu_bodyqueue ()
{
	const FnFrame frame (fnum::cu_bodyqueue);
}

// copper/cu_world.qc:233
void cu_InitBodyQueue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitBodyQueue);
	int cu_bq = bi::spawn ().ofs ();
	Ent (cu_bq).set (&qfields::classname, qstr::bodyqueue);
	Ent (cu_bq).set (&qfields::owner, Ent (cu_bq));
	G->cu_bodyqueue_head = Ent (cu_bq);
	float cu_i = 0.0f;
	while (frame.turn () && (cu_i < 5.0f))
	{
		cu_bq = bi::spawn ().ofs ();
		Ent (cu_bq).set (&qfields::classname, qstr::bodyqueue);
		Ent (cu_bq).set (&qfields::owner, E (G->cu_bodyqueue_head)->owner);
		G->cu_bodyqueue_head.set (&qfields::owner, Ent (cu_bq));
		cu_i = cu_i + 1.0f;
	}
}

// copper/cu_world.qc:264
void cu_CopyToBodyQueue (Ent cu_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CopyToBodyQueue);
	G->cu_bodyqueue_head.set (&qfields::angles, E (cu_ent)->angles);
	G->cu_bodyqueue_head.set (&qfields::model, E (cu_ent)->model);
	G->cu_bodyqueue_head.set (&qfields::modelindex, E (cu_ent)->modelindex);
	G->cu_bodyqueue_head.set (&qfields::frame, E (cu_ent)->frame);
	G->cu_bodyqueue_head.set (&qfields::colormap, E (cu_ent)->colormap);
	G->cu_bodyqueue_head.set (&qfields::movetype, E (cu_ent)->movetype);
	G->cu_bodyqueue_head.set (&qfields::velocity, E (cu_ent)->velocity);
	G->cu_bodyqueue_head.set (&qfields::flags, 0.0f);
	bi::setorigin (G->cu_bodyqueue_head, E (cu_ent)->origin);
	bi::setsize (G->cu_bodyqueue_head, E (cu_ent)->mins, E (cu_ent)->maxs);
	G->cu_bodyqueue_head = E (G->cu_bodyqueue_head)->owner;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
