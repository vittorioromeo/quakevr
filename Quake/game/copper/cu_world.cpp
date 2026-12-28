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
	QCPP_FN (cu_worldspawn);
	G->cu_lastspawn = G->world;
	G->cu_startingserverflags = G->serverflags;
	qc::cu_InitBodyQueue ();
	// moved to lights.qc
	qc::cu_InitLightStyles ();
	if (!QI (self->gravity))
	{
		if (QCPP_SEQ (G->mapname, QS ("e1m8")))
		{
			self.set (&qfields::gravity, 100.0f);
		}
		else
		{
			self.set (&qfields::gravity, 800.0f);
		}
	}
	bi::cvar_set (QS ("sv_gravity"), Str (QI (bi::ftos (self->gravity).bits ())));
	if (QCPP_SEQ (G->mapname, QS ("e4m5")))
	{
		G->cu_sandyMadeThis = 1.0f;
	}
	G->teamplay = bi::cvar (QS ("teamplay"));
	G->cu_skill = bi::cvar (QS ("skill"));
	// shut up FTEQCC warning
	QSETF (self, fld::cu_light_lev, 795158, 0.0f);
	// -1 -> 0 switch, if world has fog values
	qc::cu_fog_fixKeys (self);
	// default if there are no keys placed in the map
	G->cu_keyType = QS ("Key");
	if (bi::cvar (QS ("pr_checkextension")) != 0.0f)
	{
		if (bi::cu_checkextension (QS ("QUAKE_EX").id ()) != 0.0f)
		{
			G->cu_isKex = 1.0f;
		}
		// absolute madness. see void() target_music_use
	}
	G->cu_cdtrack = QCPP_ADDRESS (G->world, fld::sounds, 795171);
	// get weapon precaches
	qc::cu_W_Precache ();
	bi::precache_sound (QS ("misc/null.wav"));
	// landing thud
	bi::precache_sound (QS ("demon/dland2.wav"));
	// landing splash
	bi::precache_sound (QS ("misc/h2ohit1.wav"));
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
	// suit (finish)
	bi::precache_sound (QS ("items/suit2.wav"));
	// pent (finish)
	bi::precache_sound (QS ("items/protect2.wav"));
	// pent (protect)
	bi::precache_sound (QS ("items/protect3.wav"));
	// ring (finish)
	bi::precache_sound (QS ("items/inv2.wav"));
	// ring (idle)
	bi::precache_sound (QS ("items/inv3.wav"));
	// quad (finish)
	bi::precache_sound (QS ("items/damage2.wav"));
	// quad (attack)
	bi::precache_sound (QS ("items/damage3.wav"));
	// ammo pick up
	bi::precache_sound (QS ("weapons/lock4.wav"));
	// weapon up
	bi::precache_sound (QS ("weapons/pkup.wav"));
	// armor up
	bi::precache_sound (QS ("items/armor1.wav"));
	// backpacks can play either of these
	qc::cu_precache_sound3 (QS ("items/pack.wav"));
	qc::cu_precache_sound3 (QS ("items/patch.wav"));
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
	// copper: diving water sound
	bi::precache_sound (QS ("misc/w_under.wav"));
	// copper: diving water sound
	bi::precache_sound (QS ("misc/w_under2.wav"));
	// lava burn
	bi::precache_sound (QS ("player/lburn1.wav"));
	// lava burn
	bi::precache_sound (QS ("player/lburn2.wav"));
	// swimming
	bi::precache_sound (QS ("misc/water1.wav"));
	// swimming
	bi::precache_sound (QS ("misc/water2.wav"));
	bi::precache_model (QS ("progs/player.mdl"));
	bi::precache_model (QS ("progs/eyes.mdl"));
	bi::precache_model (QS ("progs/h_player.mdl"));
	bi::precache_model (QS ("progs/gib1.mdl"));
	bi::precache_model (QS ("progs/gib2.mdl"));
	bi::precache_model (QS ("progs/gib3.mdl"));
	// drowning bubbles
	bi::precache_model (QS ("progs/s_bubble.spr"));
	// sprite explosion
	bi::precache_model (QS ("progs/s_explod.spr"));
	// sprite weak explosion
	bi::precache_model (Str (QI (qc::VR_ModelOr (QS ("progs/s_explo2.spr"), QS ("progs/s_explod.spr")).bits ())));
	// for lightning gun
	bi::precache_model (QS ("progs/bolt.mdl"));
	// for lightning gun
	bi::precache_model (QS ("progs/bolt2.mdl"));
	// for boss shock
	bi::precache_model (QS ("progs/bolt3.mdl"));
	// for testing
	bi::precache_model (QS ("progs/lavaball.mdl"));
	bi::precache_model (QS ("progs/missile.mdl"));
	bi::precache_model (QS ("progs/grenade.mdl"));
	bi::precache_model (QS ("progs/spike.mdl"));
	bi::precache_model (QS ("progs/backpack.mdl"));
	bi::precache_model (QS ("progs/zom_gib.mdl"));
}

// copper/cu_world.qc:229
void cu_bodyqueue ()
{
	const FnFrame frame (fnum::cu_bodyqueue);
}

// copper/cu_world.qc:233
void cu_InitBodyQueue ()
{
	QCPP_FN (cu_InitBodyQueue);
	int cu_bq = bi::spawn ().ofs ();
	Ent (cu_bq).set (&qfields::classname, QS ("bodyqueue"));
	Ent (cu_bq).set (&qfields::owner, Ent (cu_bq));
	G->cu_bodyqueue_head = Ent (cu_bq);
	float cu_i = 0.0f;
	while (frame.turn () && (cu_i < 5.0f))
	{
		cu_bq = bi::spawn ().ofs ();
		Ent (cu_bq).set (&qfields::classname, QS ("bodyqueue"));
		Ent (cu_bq).set (&qfields::owner, E (G->cu_bodyqueue_head)->owner);
		G->cu_bodyqueue_head.set (&qfields::owner, Ent (cu_bq));
		cu_i = cu_i + 1.0f;
	}
}

// copper/cu_world.qc:264
void cu_CopyToBodyQueue (Ent cu_ent)
{
	QCPP_FN (cu_CopyToBodyQueue);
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
