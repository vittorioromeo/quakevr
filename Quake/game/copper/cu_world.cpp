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
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_light_lev = 4310;
constexpr int sounds = 100;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0;
	// cu_lastspawn = world;
	G->cu_lastspawn = G->world;
	// cu_startingserverflags = serverflags;
	G->cu_startingserverflags = G->serverflags;
	// cu_InitBodyQueue ();
	qc::cu_InitBodyQueue ();
	// cu_InitLightStyles(); // moved to lights.qc
	qc::cu_InitLightStyles ();
	// if (!self.gravity)
	if (!QI (self->gravity))
	{
		// if (mapname == "e1m8")
		if (QCPP_SEQ (G->mapname, qstr::e1m8))
		{
			// self.gravity = 100;
			self.set (&qfields::gravity, 100.0f);
			// else
			// self.gravity = 800;
		}
		else
		{
			self.set (&qfields::gravity, 800.0f);
			// cvar_set("sv_gravity", ftos(self.gravity));
		}
	}
	bi::cvar_set (qstr::sv_gravity, Str (QI (bi::ftos (self->gravity).bits ())));
	// if (mapname == "e4m5") cu_sandyMadeThis = cu_TRUE;
	if (QCPP_SEQ (G->mapname, qstr::e4m5))
	{
		G->cu_sandyMadeThis = G->TRUE_;
	}
	// teamplay = cvar("teamplay");
	G->teamplay = bi::cvar (qstr::teamplay);
	// cu_skill = cvar("skill");
	G->cu_skill = bi::cvar (qstr::skill);
	// self.cu_light_lev = 0; // shut up FTEQCC warning
	QSETF (self, fld::cu_light_lev, 795158, 0.0f);
	// cu_fog_fixKeys(); // -1 -> 0 switch, if world has fog values
	qc::cu_fog_fixKeys (self);
	// cu_keyType = "Key"; // default if there are no keys placed in the map
	G->cu_keyType = qstr::key;
	// if (cvar("pr_checkextension"))
	t0 = bi::cvar (qstr::pr_checkextension) != 0.0f;
	if (QI (t0))
	{
		// if (cu_checkextension("QUAKE_EX"))
		t0 = bi::cu_checkextension (qstr::quake_ex.id ()) != 0.0f;
		if (QI (t0))
		{
			// cu_isKex = cu_TRUE;
			G->cu_isKex = G->TRUE_;
		}
		// cu_cdtrack = &world.sounds; // absolute madness. see void() target_music_use
	}
	G->cu_cdtrack = QCPP_ADDRESS (G->world, fld::sounds, 795171);
	// cu_W_Precache ();   // get weapon precaches
	qc::cu_W_Precache ();
	// precache_sound ("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// precache_sound ("demon/dland2.wav");  // landing thud
	bi::precache_sound (qstr::demon_dland2_wav);
	// precache_sound ("misc/h2ohit1.wav");  // landing splash
	bi::precache_sound (qstr::misc_h2ohit1_wav);
	// precache_sound ("items/itembk2.wav");  // item respawn sound
	bi::precache_sound (qstr::items_itembk2_wav);
	// precache_sound ("player/plyrjmp8.wav");  // player jump
	bi::precache_sound (qstr::player_plyrjmp8_wav);
	// precache_sound ("player/land.wav");   // player landing
	bi::precache_sound (qstr::player_land_wav);
	// precache_sound ("player/land2.wav");  // player hurt landing
	bi::precache_sound (qstr::player_land2_wav);
	// precache_sound ("player/drown1.wav");  // drowning pain
	bi::precache_sound (qstr::player_drown1_wav);
	// precache_sound ("player/drown2.wav");  // drowning pain
	bi::precache_sound (qstr::player_drown2_wav);
	// precache_sound ("player/gasp1.wav");  // gasping for air
	bi::precache_sound (qstr::player_gasp1_wav);
	// precache_sound ("player/gasp2.wav");  // taking breath
	bi::precache_sound (qstr::player_gasp2_wav);
	// precache_sound ("player/h2odeath.wav");  // drowning death
	bi::precache_sound (qstr::player_h2odeath_wav);
	// precache_sound ("misc/talk.wav");   // talk
	bi::precache_sound (qstr::misc_talk_wav);
	// precache_sound ("player/teledth1.wav");  // telefrag
	bi::precache_sound (qstr::player_teledth1_wav);
	// precache_sound ("misc/r_tele1.wav");  // teleport sounds
	bi::precache_sound (qstr::misc_r_tele1_wav);
	// precache_sound ("misc/r_tele2.wav");
	bi::precache_sound (qstr::misc_r_tele2_wav);
	// precache_sound ("misc/r_tele3.wav");
	bi::precache_sound (qstr::misc_r_tele3_wav);
	// precache_sound ("misc/r_tele4.wav");
	bi::precache_sound (qstr::misc_r_tele4_wav);
	// precache_sound ("misc/r_tele5.wav");
	bi::precache_sound (qstr::misc_r_tele5_wav);
	// precache_sound ("items/suit2.wav");   // suit (finish)
	bi::precache_sound (qstr::items_suit2_wav);
	// precache_sound ("items/protect2.wav");  // pent (finish)
	bi::precache_sound (qstr::items_protect2_wav);
	// precache_sound ("items/protect3.wav");  // pent (protect)
	bi::precache_sound (qstr::items_protect3_wav);
	// precache_sound ("items/inv2.wav");   // ring (finish)
	bi::precache_sound (qstr::items_inv2_wav);
	// precache_sound ("items/inv3.wav");   // ring (idle)
	bi::precache_sound (qstr::items_inv3_wav);
	// precache_sound ("items/damage2.wav");  // quad (finish)
	bi::precache_sound (qstr::items_damage2_wav);
	// precache_sound ("items/damage3.wav");  // quad (attack)
	bi::precache_sound (qstr::items_damage3_wav);
	// precache_sound ("weapons/lock4.wav");  // ammo pick up
	bi::precache_sound (qstr::weapons_lock4_wav);
	// precache_sound ("weapons/pkup.wav");  // weapon up
	bi::precache_sound (qstr::weapons_pkup_wav);
	// precache_sound ("items/armor1.wav");  // armor up
	bi::precache_sound (qstr::items_armor1_wav);
	// cu_precache_sound3("items/pack.wav"); // backpacks can play either of these
	qc::cu_precache_sound3 (qstr::items_pack_wav);
	// cu_precache_sound3("items/patch.wav");
	qc::cu_precache_sound3 (qstr::items_patch_wav);
	// precache_sound ("player/gib.wav");   // player gib sound
	bi::precache_sound (qstr::player_gib_wav);
	// precache_sound ("player/udeath.wav");  // player gib sound
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_sound ("player/tornoff2.wav");  // gib sound
	bi::precache_sound (qstr::player_tornoff2_wav);
	// precache_sound ("player/pain1.wav");
	bi::precache_sound (qstr::player_pain1_wav);
	// precache_sound ("player/pain2.wav");
	bi::precache_sound (qstr::player_pain2_wav);
	// precache_sound ("player/pain3.wav");
	bi::precache_sound (qstr::player_pain3_wav);
	// precache_sound ("player/pain4.wav");
	bi::precache_sound (qstr::player_pain4_wav);
	// precache_sound ("player/pain5.wav");
	bi::precache_sound (qstr::player_pain5_wav);
	// precache_sound ("player/pain6.wav");
	bi::precache_sound (qstr::player_pain6_wav);
	// precache_sound ("player/death1.wav");
	bi::precache_sound (qstr::player_death1_wav);
	// precache_sound ("player/death2.wav");
	bi::precache_sound (qstr::player_death2_wav);
	// precache_sound ("player/death3.wav");
	bi::precache_sound (qstr::player_death3_wav);
	// precache_sound ("player/death4.wav");
	bi::precache_sound (qstr::player_death4_wav);
	// precache_sound ("player/death5.wav");
	bi::precache_sound (qstr::player_death5_wav);
	// precache_sound ("player/h2ojump.wav");  // player jumping into water
	bi::precache_sound (qstr::player_h2ojump_wav);
	// precache_sound ("player/slimbrn2.wav");  // player enter slime
	bi::precache_sound (qstr::player_slimbrn2_wav);
	// precache_sound ("player/inh2o.wav");  // player enter water
	bi::precache_sound (qstr::player_inh2o_wav);
	// precache_sound ("player/inlava.wav");  // player enter lava
	bi::precache_sound (qstr::player_inlava_wav);
	// precache_sound ("misc/outwater.wav");  // leaving water sound
	bi::precache_sound (qstr::misc_outwater_wav);
	// precache_sound ("misc/w_under.wav");  // copper: diving water sound
	bi::precache_sound (qstr::misc_w_under_wav);
	// precache_sound ("misc/w_under2.wav");  // copper: diving water sound
	bi::precache_sound (qstr::misc_w_under2_wav);
	// precache_sound ("player/lburn1.wav");  // lava burn
	bi::precache_sound (qstr::player_lburn1_wav);
	// precache_sound ("player/lburn2.wav");  // lava burn
	bi::precache_sound (qstr::player_lburn2_wav);
	// precache_sound ("misc/water1.wav");   // swimming
	bi::precache_sound (qstr::misc_water1_wav);
	// precache_sound ("misc/water2.wav");   // swimming
	bi::precache_sound (qstr::misc_water2_wav);
	// precache_model ("progs/player.mdl");
	bi::precache_model (qstr::progs_player_mdl);
	// precache_model ("progs/eyes.mdl");
	bi::precache_model (qstr::progs_eyes_mdl);
	// precache_model ("progs/h_player.mdl");
	bi::precache_model (qstr::progs_h_player_mdl);
	// precache_model ("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model ("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model ("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_model ("progs/s_bubble.spr"); // drowning bubbles
	bi::precache_model (qstr::progs_s_bubble_spr);
	// precache_model ("progs/s_explod.spr"); // sprite explosion
	bi::precache_model (qstr::progs_s_explod_spr);
	// precache_model (VR_ModelOr("progs/s_explo2.spr", "progs/s_explod.spr")); // sprite weak explosion
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_s_explo2_spr, qstr::progs_s_explod_spr).bits ())));
	// precache_model ("progs/bolt.mdl");  // for lightning gun
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_model ("progs/bolt2.mdl");  // for lightning gun
	bi::precache_model (qstr::progs_bolt2_mdl);
	// precache_model ("progs/bolt3.mdl");  // for boss shock
	bi::precache_model (qstr::progs_bolt3_mdl);
	// precache_model ("progs/lavaball.mdl"); // for testing
	bi::precache_model (qstr::progs_lavaball_mdl);
	// precache_model ("progs/missile.mdl");
	bi::precache_model (qstr::progs_missile_mdl);
	// precache_model ("progs/grenade.mdl");
	bi::precache_model (qstr::progs_grenade_mdl);
	// precache_model ("progs/spike.mdl");
	bi::precache_model (qstr::progs_spike_mdl);
	// precache_model ("progs/backpack.mdl");
	bi::precache_model (qstr::progs_backpack_mdl);
	// precache_model ("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// }
}

// copper/cu_world.qc:229
void cu_bodyqueue ()
{
	const FnFrame frame (fnum::cu_bodyqueue);
	// }
}

// copper/cu_world.qc:233
void cu_InitBodyQueue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitBodyQueue);
	float cu_i;
	int cu_bq;
	// cu_bq = spawn();
	cu_bq = bi::spawn ().ofs ();
	// cu_bq.classname = "bodyqueue";
	Ent (cu_bq).set (&qfields::classname, qstr::bodyqueue);
	// cu_bq.owner = cu_bq;
	Ent (cu_bq).set (&qfields::owner, Ent (cu_bq));
	// cu_bodyqueue_head = cu_bq;
	G->cu_bodyqueue_head = Ent (cu_bq);
	// float cu_i = 0;
	cu_i = 0.0f;
	// while (cu_i < 5)
	for (;;)
	{
		frame.loop ();
		if (!(cu_i < 5.0f))
			break;
		// cu_bq = spawn();
		cu_bq = bi::spawn ().ofs ();
		// cu_bq.classname = "bodyqueue";
		Ent (cu_bq).set (&qfields::classname, qstr::bodyqueue);
		// cu_bq.owner = cu_bodyqueue_head.owner;
		Ent (cu_bq).set (&qfields::owner, E (G->cu_bodyqueue_head)->owner);
		// cu_bodyqueue_head.owner = cu_bq;
		G->cu_bodyqueue_head.set (&qfields::owner, Ent (cu_bq));
		// cu_i++;
		cu_i = cu_i + 1.0f;
	}
	// }
	// }
}

// copper/cu_world.qc:264
void cu_CopyToBodyQueue (Ent cu_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CopyToBodyQueue);
	// cu_bodyqueue_head.angles = cu_ent.angles;
	G->cu_bodyqueue_head.set (&qfields::angles, E (cu_ent)->angles);
	// cu_bodyqueue_head.model = cu_ent.model;
	G->cu_bodyqueue_head.set (&qfields::model, E (cu_ent)->model);
	// cu_bodyqueue_head.modelindex = cu_ent.modelindex;
	G->cu_bodyqueue_head.set (&qfields::modelindex, E (cu_ent)->modelindex);
	// cu_bodyqueue_head.frame = cu_ent.frame;
	G->cu_bodyqueue_head.set (&qfields::frame, E (cu_ent)->frame);
	// cu_bodyqueue_head.colormap = cu_ent.colormap;
	G->cu_bodyqueue_head.set (&qfields::colormap, E (cu_ent)->colormap);
	// cu_bodyqueue_head.movetype = cu_ent.movetype;
	G->cu_bodyqueue_head.set (&qfields::movetype, E (cu_ent)->movetype);
	// cu_bodyqueue_head.velocity = cu_ent.velocity;
	G->cu_bodyqueue_head.set (&qfields::velocity, E (cu_ent)->velocity);
	// cu_bodyqueue_head.flags = 0;
	G->cu_bodyqueue_head.set (&qfields::flags, 0.0f);
	// setorigin (cu_bodyqueue_head, cu_ent.origin);
	bi::setorigin (G->cu_bodyqueue_head, E (cu_ent)->origin);
	// setsize (cu_bodyqueue_head, cu_ent.mins, cu_ent.maxs);
	bi::setsize (G->cu_bodyqueue_head, E (cu_ent)->mins, E (cu_ent)->maxs);
	// cu_bodyqueue_head = cu_bodyqueue_head.owner;
	G->cu_bodyqueue_head = E (G->cu_bodyqueue_head)->owner;
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_worldspawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_worldspawn (game::self ());
	QCPP_DONEG ();
}
void cu_bodyqueue ()
{
	float* const qg = qcvm->globals;
	qc::cu_bodyqueue ();
	QCPP_DONEG ();
}
void cu_InitBodyQueue ()
{
	float* const qg = qcvm->globals;
	qc::cu_InitBodyQueue ();
	QCPP_DONEG ();
}
void cu_CopyToBodyQueue ()
{
	float* const qg = qcvm->globals;
	qc::cu_CopyToBodyQueue (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
