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
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int cvar = 38;
constexpr int cu_checkextension = 21736;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_worldspawn = 22144;
constexpr int cu_bodyqueue = 22145;
constexpr int cu_InitBodyQueue = 22146;
constexpr int cu_CopyToBodyQueue = 22147;
} // namespace fnum
using game::FnFrame;
using game::Ent;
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
void cu_worldspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_worldspawn, 3);
	const Ent self = game::self ();
	float t0;
	// cu_lastspawn = world;
	G->cu_lastspawn = G->world;
	// cu_startingserverflags = serverflags;
	G->cu_startingserverflags = G->serverflags;
	// cu_InitBodyQueue ();
	qc::cu_InitBodyQueue();
	// cu_InitLightStyles(); // moved to lights.qc
	qc::cu_InitLightStyles();
	// if (!self.gravity)
	if (!QI(self->gravity))
	{
		// if (mapname == "e1m8")
		if (QCPP_SEQ(G->mapname, QSTR(75865, "e1m8")))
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
	QBUILTIN(qb::ftos, self->gravity);
	QBUILTIN(qb::cvar_set, QSTR(51111, "sv_gravity"), F(OFS_RETURN));
	// if (mapname == "e4m5") cu_sandyMadeThis = cu_TRUE;
	if (QCPP_SEQ(G->mapname, QSTR(75866, "e4m5")))
	{
		G->cu_sandyMadeThis = G->TRUE_;
	}
	// teamplay = cvar("teamplay");
	G->teamplay = QBUILTINF(qb::cvar, QSTR(51114, "teamplay"));
	// cu_skill = cvar("skill");
	G->cu_skill = QBUILTINF(qb::cvar, QSTR(51107, "skill"));
	// self.cu_light_lev = 0; // shut up FTEQCC warning
	QSETF(G->self, fld::cu_light_lev, 795158, 0.0f);
	// cu_fog_fixKeys(); // -1 -> 0 switch, if world has fog values
	qc::cu_fog_fixKeys();
	// cu_keyType = "Key"; // default if there are no keys placed in the map
	G->cu_keyType = game::Str (QSTR(75757, "Key"));
	// if (cvar("pr_checkextension"))
	t0 = QBUILTINF(qb::cvar, QSTR(67897, "pr_checkextension")) != 0.0f;
	if (QI(t0))
	{
		// if (cu_checkextension("QUAKE_EX"))
		t0 = QBUILTINF(qb::cu_checkextension, QSTR(75867, "QUAKE_EX")) != 0.0f;
		if (QI(t0))
		{
			// cu_isKex = cu_TRUE;
			G->cu_isKex = G->TRUE_;
		}
		// cu_cdtrack = &world.sounds; // absolute madness. see void() target_music_use
	}
	G->cu_cdtrack = QCPP_ADDRESS(G->world, fld::sounds, 795171);
	// cu_W_Precache ();   // get weapon precaches
	qc::cu_W_Precache();
	// precache_sound ("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// precache_sound ("demon/dland2.wav");  // landing thud
	QBUILTIN(qb::precache_sound, QSTR(53818, "demon/dland2.wav"));
	// precache_sound ("misc/h2ohit1.wav");  // landing splash
	QBUILTIN(qb::precache_sound, QSTR(61168, "misc/h2ohit1.wav"));
	// precache_sound ("items/itembk2.wav");  // item respawn sound
	QBUILTIN(qb::precache_sound, QSTR(53877, "items/itembk2.wav"));
	// precache_sound ("player/plyrjmp8.wav");  // player jump
	QBUILTIN(qb::precache_sound, QSTR(56561, "player/plyrjmp8.wav"));
	// precache_sound ("player/land.wav");   // player landing
	QBUILTIN(qb::precache_sound, QSTR(53912, "player/land.wav"));
	// precache_sound ("player/land2.wav");  // player hurt landing
	QBUILTIN(qb::precache_sound, QSTR(56591, "player/land2.wav"));
	// precache_sound ("player/drown1.wav");  // drowning pain
	QBUILTIN(qb::precache_sound, QSTR(56801, "player/drown1.wav"));
	// precache_sound ("player/drown2.wav");  // drowning pain
	QBUILTIN(qb::precache_sound, QSTR(56802, "player/drown2.wav"));
	// precache_sound ("player/gasp1.wav");  // gasping for air
	QBUILTIN(qb::precache_sound, QSTR(54521, "player/gasp1.wav"));
	// precache_sound ("player/gasp2.wav");  // taking breath
	QBUILTIN(qb::precache_sound, QSTR(54522, "player/gasp2.wav"));
	// precache_sound ("player/h2odeath.wav");  // drowning death
	QBUILTIN(qb::precache_sound, QSTR(56814, "player/h2odeath.wav"));
	// precache_sound ("misc/talk.wav");   // talk
	QBUILTIN(qb::precache_sound, QSTR(54050, "misc/talk.wav"));
	// precache_sound ("player/teledth1.wav");  // telefrag
	QBUILTIN(qb::precache_sound, QSTR(56800, "player/teledth1.wav"));
	// precache_sound ("misc/r_tele1.wav");  // teleport sounds
	QBUILTIN(qb::precache_sound, QSTR(56854, "misc/r_tele1.wav"));
	// precache_sound ("misc/r_tele2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56855, "misc/r_tele2.wav"));
	// precache_sound ("misc/r_tele3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56856, "misc/r_tele3.wav"));
	// precache_sound ("misc/r_tele4.wav");
	QBUILTIN(qb::precache_sound, QSTR(53948, "misc/r_tele4.wav"));
	// precache_sound ("misc/r_tele5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56857, "misc/r_tele5.wav"));
	// precache_sound ("items/suit2.wav");   // suit (finish)
	QBUILTIN(qb::precache_sound, QSTR(54008, "items/suit2.wav"));
	// precache_sound ("items/protect2.wav");  // pent (finish)
	QBUILTIN(qb::precache_sound, QSTR(54004, "items/protect2.wav"));
	// precache_sound ("items/protect3.wav");  // pent (protect)
	QBUILTIN(qb::precache_sound, QSTR(53769, "items/protect3.wav"));
	// precache_sound ("items/inv2.wav");   // ring (finish)
	QBUILTIN(qb::precache_sound, QSTR(54012, "items/inv2.wav"));
	// precache_sound ("items/inv3.wav");   // ring (idle)
	QBUILTIN(qb::precache_sound, QSTR(54013, "items/inv3.wav"));
	// precache_sound ("items/damage2.wav");  // quad (finish)
	QBUILTIN(qb::precache_sound, QSTR(54017, "items/damage2.wav"));
	// precache_sound ("items/damage3.wav");  // quad (attack)
	QBUILTIN(qb::precache_sound, QSTR(53834, "items/damage3.wav"));
	// precache_sound ("weapons/lock4.wav");  // ammo pick up
	QBUILTIN(qb::precache_sound, QSTR(53947, "weapons/lock4.wav"));
	// precache_sound ("weapons/pkup.wav");  // weapon up
	QBUILTIN(qb::precache_sound, QSTR(53931, "weapons/pkup.wav"));
	// precache_sound ("items/armor1.wav");  // armor up
	QBUILTIN(qb::precache_sound, QSTR(53900, "items/armor1.wav"));
	// cu_precache_sound3("items/pack.wav"); // backpacks can play either of these
	qc::cu_precache_sound3(QSTR(75769, "items/pack.wav"));
	// cu_precache_sound3("items/patch.wav");
	qc::cu_precache_sound3(QSTR(75770, "items/patch.wav"));
	// precache_sound ("player/gib.wav");   // player gib sound
	QBUILTIN(qb::precache_sound, QSTR(56829, "player/gib.wav"));
	// precache_sound ("player/udeath.wav");  // player gib sound
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// precache_sound ("player/tornoff2.wav");  // gib sound
	QBUILTIN(qb::precache_sound, QSTR(55763, "player/tornoff2.wav"));
	// precache_sound ("player/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56805, "player/pain1.wav"));
	// precache_sound ("player/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56806, "player/pain2.wav"));
	// precache_sound ("player/pain3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56807, "player/pain3.wav"));
	// precache_sound ("player/pain4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56808, "player/pain4.wav"));
	// precache_sound ("player/pain5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56809, "player/pain5.wav"));
	// precache_sound ("player/pain6.wav");
	QBUILTIN(qb::precache_sound, QSTR(56810, "player/pain6.wav"));
	// precache_sound ("player/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56815, "player/death1.wav"));
	// precache_sound ("player/death2.wav");
	QBUILTIN(qb::precache_sound, QSTR(56816, "player/death2.wav"));
	// precache_sound ("player/death3.wav");
	QBUILTIN(qb::precache_sound, QSTR(56817, "player/death3.wav"));
	// precache_sound ("player/death4.wav");
	QBUILTIN(qb::precache_sound, QSTR(56818, "player/death4.wav"));
	// precache_sound ("player/death5.wav");
	QBUILTIN(qb::precache_sound, QSTR(56819, "player/death5.wav"));
	// precache_sound ("player/h2ojump.wav");  // player jumping into water
	QBUILTIN(qb::precache_sound, QSTR(56590, "player/h2ojump.wav"));
	// precache_sound ("player/slimbrn2.wav");  // player enter slime
	QBUILTIN(qb::precache_sound, QSTR(56567, "player/slimbrn2.wav"));
	// precache_sound ("player/inh2o.wav");  // player enter water
	QBUILTIN(qb::precache_sound, QSTR(56566, "player/inh2o.wav"));
	// precache_sound ("player/inlava.wav");  // player enter lava
	QBUILTIN(qb::precache_sound, QSTR(56565, "player/inlava.wav"));
	// precache_sound ("misc/outwater.wav");  // leaving water sound
	QBUILTIN(qb::precache_sound, QSTR(56564, "misc/outwater.wav"));
	// precache_sound ("misc/w_under.wav");  // copper: diving water sound
	QBUILTIN(qb::precache_sound, QSTR(75868, "misc/w_under.wav"));
	// precache_sound ("misc/w_under2.wav");  // copper: diving water sound
	QBUILTIN(qb::precache_sound, QSTR(75869, "misc/w_under2.wav"));
	// precache_sound ("player/lburn1.wav");  // lava burn
	QBUILTIN(qb::precache_sound, QSTR(56803, "player/lburn1.wav"));
	// precache_sound ("player/lburn2.wav");  // lava burn
	QBUILTIN(qb::precache_sound, QSTR(56804, "player/lburn2.wav"));
	// precache_sound ("misc/water1.wav");   // swimming
	QBUILTIN(qb::precache_sound, QSTR(56559, "misc/water1.wav"));
	// precache_sound ("misc/water2.wav");   // swimming
	QBUILTIN(qb::precache_sound, QSTR(56560, "misc/water2.wav"));
	// precache_model ("progs/player.mdl");
	QBUILTIN(qb::precache_model, QSTR(55482, "progs/player.mdl"));
	// precache_model ("progs/eyes.mdl");
	QBUILTIN(qb::precache_model, QSTR(56552, "progs/eyes.mdl"));
	// precache_model ("progs/h_player.mdl");
	QBUILTIN(qb::precache_model, QSTR(53722, "progs/h_player.mdl"));
	// precache_model ("progs/gib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(53702, "progs/gib1.mdl"));
	// precache_model ("progs/gib2.mdl");
	QBUILTIN(qb::precache_model, QSTR(53703, "progs/gib2.mdl"));
	// precache_model ("progs/gib3.mdl");
	QBUILTIN(qb::precache_model, QSTR(53704, "progs/gib3.mdl"));
	// precache_model ("progs/s_bubble.spr"); // drowning bubbles
	QBUILTIN(qb::precache_model, QSTR(56742, "progs/s_bubble.spr"));
	// precache_model ("progs/s_explod.spr"); // sprite explosion
	QBUILTIN(qb::precache_model, QSTR(57005, "progs/s_explod.spr"));
	// precache_model (VR_ModelOr("progs/s_explo2.spr", "progs/s_explod.spr")); // sprite weak explosion
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(75870, "progs/s_explo2.spr"), QSTR(57005, "progs/s_explod.spr"))));
	// precache_model ("progs/bolt.mdl");  // for lightning gun
	QBUILTIN(qb::precache_model, QSTR(55595, "progs/bolt.mdl"));
	// precache_model ("progs/bolt2.mdl");  // for lightning gun
	QBUILTIN(qb::precache_model, QSTR(61176, "progs/bolt2.mdl"));
	// precache_model ("progs/bolt3.mdl");  // for boss shock
	QBUILTIN(qb::precache_model, QSTR(61177, "progs/bolt3.mdl"));
	// precache_model ("progs/lavaball.mdl"); // for testing
	QBUILTIN(qb::precache_model, QSTR(56721, "progs/lavaball.mdl"));
	// precache_model ("progs/missile.mdl");
	QBUILTIN(qb::precache_model, QSTR(56739, "progs/missile.mdl"));
	// precache_model ("progs/grenade.mdl");
	QBUILTIN(qb::precache_model, QSTR(54214, "progs/grenade.mdl"));
	// precache_model ("progs/spike.mdl");
	QBUILTIN(qb::precache_model, QSTR(57017, "progs/spike.mdl"));
	// precache_model ("progs/backpack.mdl");
	QBUILTIN(qb::precache_model, QSTR(54033, "progs/backpack.mdl"));
	// precache_model ("progs/zom_gib.mdl");
	QBUILTIN(qb::precache_model, QSTR(55616, "progs/zom_gib.mdl"));
	// }
}

// copper/cu_world.qc:229
void cu_bodyqueue ()
{
	const FnFrame frame (fnum::cu_bodyqueue, 1);
	// }
}

// copper/cu_world.qc:233
void cu_InitBodyQueue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitBodyQueue, 1);
	float cu_i;
	int cu_bq;
	// cu_bq = spawn();
	cu_bq = QBUILTINI(qb::spawn);
	// cu_bq.classname = "bodyqueue";
	Ent (cu_bq).set (&qfields::classname, game::Str (QSTR(75871, "bodyqueue")));
	// cu_bq.owner = cu_bq;
	Ent (cu_bq).set (&qfields::owner, Ent (cu_bq));
	// cu_bodyqueue_head = cu_bq;
	G->cu_bodyqueue_head = Ent (cu_bq);
	// float cu_i = 0;
	cu_i = 0.0f;
	// while (cu_i < 5)
	for (;;)
	{
		frame.loop (2);
		if (!(cu_i < 5.0f)) break;
		// cu_bq = spawn();
		cu_bq = QBUILTINI(qb::spawn);
		// cu_bq.classname = "bodyqueue";
		Ent (cu_bq).set (&qfields::classname, game::Str (QSTR(75871, "bodyqueue")));
		// cu_bq.owner = cu_bodyqueue_head.owner;
		Ent (cu_bq).set (&qfields::owner, E(G->cu_bodyqueue_head)->owner);
		// cu_bodyqueue_head.owner = cu_bq;
		Ent (G->cu_bodyqueue_head).set (&qfields::owner, Ent (cu_bq));
		// cu_i++;
		cu_i = cu_i + 1.0f;
	}
	// }
	// }
}

// copper/cu_world.qc:264
void cu_CopyToBodyQueue (int cu_ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CopyToBodyQueue, 26);
	// cu_bodyqueue_head.angles = cu_ent.angles;
	Ent (G->cu_bodyqueue_head).set (&qfields::angles, E(cu_ent)->angles);
	// cu_bodyqueue_head.model = cu_ent.model;
	Ent (G->cu_bodyqueue_head).set (&qfields::model, E(cu_ent)->model);
	// cu_bodyqueue_head.modelindex = cu_ent.modelindex;
	Ent (G->cu_bodyqueue_head).set (&qfields::modelindex, E(cu_ent)->modelindex);
	// cu_bodyqueue_head.frame = cu_ent.frame;
	Ent (G->cu_bodyqueue_head).set (&qfields::frame, E(cu_ent)->frame);
	// cu_bodyqueue_head.colormap = cu_ent.colormap;
	Ent (G->cu_bodyqueue_head).set (&qfields::colormap, E(cu_ent)->colormap);
	// cu_bodyqueue_head.movetype = cu_ent.movetype;
	Ent (G->cu_bodyqueue_head).set (&qfields::movetype, E(cu_ent)->movetype);
	// cu_bodyqueue_head.velocity = cu_ent.velocity;
	Ent (G->cu_bodyqueue_head).set (&qfields::velocity, E(cu_ent)->velocity);
	// cu_bodyqueue_head.flags = 0;
	Ent (G->cu_bodyqueue_head).set (&qfields::flags, 0.0f);
	// setorigin (cu_bodyqueue_head, cu_ent.origin);
	QBUILTIN(qb::setorigin, G->cu_bodyqueue_head, E(cu_ent)->origin);
	// setsize (cu_bodyqueue_head, cu_ent.mins, cu_ent.maxs);
	QBUILTIN(qb::setsize, G->cu_bodyqueue_head, E(cu_ent)->mins, E(cu_ent)->maxs);
	// cu_bodyqueue_head = cu_bodyqueue_head.owner;
	G->cu_bodyqueue_head = E(G->cu_bodyqueue_head)->owner;
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_worldspawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_worldspawn ();
	QCPP_DONEG();
}
void cu_bodyqueue ()
{
	float *const qg = qcvm->globals;
	qc::cu_bodyqueue ();
	QCPP_DONEG();
}
void cu_InitBodyQueue ()
{
	float *const qg = qcvm->globals;
	qc::cu_InitBodyQueue ();
	QCPP_DONEG();
}
void cu_CopyToBodyQueue ()
{
	float *const qg = qcvm->globals;
	qc::cu_CopyToBodyQueue (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
