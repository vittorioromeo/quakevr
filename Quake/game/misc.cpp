// misc.cpp -- the game code of QuakeC's misc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/rogue.h"
#include "decls/rogue_dragon.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/misc.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_null = 2402;
constexpr int info_notnull = 2403;
constexpr int light_use = 2404;
constexpr int light = 2405;
constexpr int light_fluoro = 2406;
constexpr int light_fluorospark = 2407;
constexpr int light_globe = 2408;
constexpr int FireAmbient = 2409;
constexpr int light_torch_small_walltorch = 2410;
constexpr int light_flame_large_yellow = 2411;
constexpr int light_flame_small_yellow = 2412;
constexpr int light_flame_small_white = 2413;
constexpr int misc_fireball = 2414;
constexpr int fire_fly = 2415;
constexpr int fire_touch = 2416;
constexpr int barrel_explode = 2417;
constexpr int VR_Explobox_Impact = 2418;
constexpr int VR_Explobox_Setup = 2419;
constexpr int misc_explobox = 2420;
constexpr int misc_explobox2 = 2421;
constexpr int spikeshooter_use = 2422;
constexpr int shooter_think = 2423;
constexpr int spikeshooter_kind = 2424;
constexpr int trap_spikeshooter = 2425;
constexpr int trap_shooter = 2426;
constexpr int trap_shooter_use = 2427;
constexpr int trap_switched_shooter = 2428;
constexpr int air_bubbles = 2429;
constexpr int make_bubbles = 2430;
constexpr int bubble_split = 2431;
constexpr int bubble_remove = 2432;
constexpr int bubble_bob = 2433;
constexpr int viewthing = 2434;
constexpr int func_wall_use = 2435;
constexpr int func_wall = 2436;
constexpr int func_illusionary = 2437;
constexpr int func_episodegate = 2438;
constexpr int func_bossgate = 2439;
constexpr int ambient_suck_wind = 2440;
constexpr int ambient_drone = 2441;
constexpr int ambient_flouro_buzz = 2442;
constexpr int ambient_drip = 2443;
constexpr int ambient_comp_hum = 2444;
constexpr int ambient_thunder = 2445;
constexpr int ambient_light_buzz = 2446;
constexpr int ambient_swamp1 = 2447;
constexpr int ambient_swamp2 = 2448;
constexpr int noise_think = 2449;
constexpr int misc_noisemaker = 2450;
constexpr int SUB_Remove = 881;
constexpr int VR_WallTorch_Handtouch = 1672;
constexpr int VR_WallTorch_LiveCrackle = 1691;
constexpr int T_MissileTouch = 2856;
constexpr int superspike_touch = 2889;
constexpr int superlavaspike_touch = 7398;
constexpr int light_fade_in = 8337;
constexpr int light_fade_out = 8338;
constexpr int air_bubbles_use = 8341;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm ambience_buzz1_wav {56717}; // "ambience/buzz1.wav"
constexpr game::StrImm ambience_comp1_wav {56747}; // "ambience/comp1.wav"
constexpr game::StrImm ambience_drip1_wav {56746}; // "ambience/drip1.wav"
constexpr game::StrImm ambience_drone6_wav {56745}; // "ambience/drone6.wav"
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm ambience_fl_hum1_wav {56716}; // "ambience/fl_hum1.wav"
constexpr game::StrImm ambience_suck1_wav {56744}; // "ambience/suck1.wav"
constexpr game::StrImm ambience_swamp1_wav {56749}; // "ambience/swamp1.wav"
constexpr game::StrImm ambience_swamp2_wav {56750}; // "ambience/swamp2.wav"
constexpr game::StrImm ambience_thunder1_wav {56748}; // "ambience/thunder1.wav"
constexpr game::StrImm bubble {56743}; // "bubble"
constexpr game::StrImm cbaabktsdtbccbrtbklcdfbabcbacacbclkkquak {56714}; // "cbaabktsdtbccbrtbklcdfbabcbacacbclkkquakeacbcbcbbklklc"
constexpr game::StrImm e2m3 {56729}; // "e2m3"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm explobox_blows_up_at {56725}; // "explobox: blows up at "
constexpr game::StrImm explobox_fell_out_of_level_at {56727}; // "explobox fell out of level at "
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm hit_s_at_1f_m_s {55140}; // "hit %s at %.1f m/s"
constexpr game::StrImm lavaball {56733}; // "lavaball"
constexpr game::StrImm lavagun_snail_wav {56740}; // "lavagun/snail.wav"
constexpr game::StrImm light {56715}; // "light"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm maps_b_exbox2_bsp {56728}; // "maps/b_exbox2.bsp"
constexpr game::StrImm maps_b_explob_bsp {56726}; // "maps/b_explob.bsp"
constexpr game::StrImm misc_spike_wav {56732}; // "misc/spike.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm progs_fireball_mdl {53450}; // "progs/fireball.mdl"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_flame_mdl {56719}; // "progs/flame.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm progs_lavarock_mdl {53451}; // "progs/lavarock.mdl"
constexpr game::StrImm progs_lspike_mdl {53426}; // "progs/lspike.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm r1m7 {56730}; // "r1m7"
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm walltorch_made_live_at_v_facing {56720}; // "walltorch: made live at %v, facing %g, crackle %g, takeab..."
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

/*QUAKED info_null (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for spotlights, etc.
*/
// misc.qc:6
void info_null (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_null);
	bi::remove (self);
}

/*QUAKED info_notnull (0 0.5 0) (-4 -4 -4) (4 4 4)
Used as a positional target for lightning.
*/
// misc.qc:14
void info_notnull ()
{
	const FnFrame frame (fnum::info_notnull);
}

// misc.qc:24
void light_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_use);
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		// HONEY
		if ((float)((int)self->spawnflags & (int)qk::SWITCH_TO_FADE) != 0.0f)
		{
			self.set (&qfields::think, game::Fn (fnum::light_fade_in));
			qc::light_fade_in (self);
		}
		else
		{
			bi::lightstyle (self->style, qstr::m);
		}
		self.set (&qfields::spawnflags, self->spawnflags - qk::START_OFF);
		return;
	}
	// HONEY
	if ((float)((int)self->spawnflags & (int)qk::SWITCH_TO_FLICKER) != 0.0f)
	{
		bi::lightstyle (self->style, qstr::cbaabktsdtbccbrtbklcdfbabcbacacbclkkquak);
	}
	else if ((float)((int)self->spawnflags & (int)qk::SWITCH_TO_FADE) != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::light_fade_out));
		qc::light_fade_out (self);
	}
	else
	{
		bi::lightstyle (self->style, qstr::a);
	}
	self.set (&qfields::spawnflags, self->spawnflags + qk::START_OFF);
}

/*QUAKED light (0 1 0) (-8 -8 -8) (8 8 8) START_OFF SWITCH_TO_FLICKER SWITCH_TO_FADE
Non-displayed light.
Default light value is 300
Default style is 0
If targeted, it will toggle between on or off.
*/
// misc.qc:56
void light (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light);
	if (QCPP_SNOT (self->targetname))
	{
		bi::remove (self);
		return;
	}
	if (!QI (self->waitmin))
	{
		self.set (&qfields::waitmin, 0.100000001f);
	}
	if (self->style >= 32.0f)
	{
		int e = bi::find (G->world, fld::targetname, self->targetname).ofs ();
		while (frame.turn () && QI (QCPP_SNE (E (e)->classname, qstr::light)))
		{
			e = bi::find (Ent (e), fld::targetname, self->targetname).ofs ();
		}
		if ((E (e)->style == self->style) && (e != self.ofs ()))
		{
			bi::remove (self);
			return;
		}
		self.set (&qfields::use, game::Fn (fnum::light_use));
		if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
		{
			bi::lightstyle (self->style, qstr::a);
			return;
		}
		bi::lightstyle (self->style, qstr::m);
		// for fading
		self.set (&qfields::cnt, 11.0f);
	}
}

/*QUAKED light_fluoro (0 1 0) (-8 -8 -8) (8 8 8) START_OFF
Non-displayed light.
Default light value is 300
Default style is 0
If targeted, it will toggle between on or off.
Makes steady fluorescent humming sound
*/
// misc.qc:102
void light_fluoro (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_fluoro);
	if (self->style >= 32.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::light_use));
		if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
		{
			bi::lightstyle (self->style, qstr::a);
		}
		else
		{
			bi::lightstyle (self->style, qstr::m);
		}
	}
	bi::precache_sound (qstr::ambience_fl_hum1_wav);
	bi::ambientsound (self->origin, qstr::ambience_fl_hum1_wav, 0.5f, qk::ATTN_STATIC);
}

/*QUAKED light_fluorospark (0 1 0) (-8 -8 -8) (8 8 8)
Non-displayed light.
Default light value is 300
Default style is 10
Makes sparking, broken fluorescent sound
*/
// misc.qc:123
void light_fluorospark (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_fluorospark);
	if (!QI (self->style))
	{
		self.set (&qfields::style, 10.0f);
	}
	bi::precache_sound (qstr::ambience_buzz1_wav);
	bi::ambientsound (self->origin, qstr::ambience_buzz1_wav, 0.5f, qk::ATTN_STATIC);
}

/*QUAKED light_globe (0 1 0) (-8 -8 -8) (8 8 8)
Sphere globe light.
Default light value is 300
Default style is 0
*/
// misc.qc:137
void light_globe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_globe);
	bi::precache_model (qstr::progs_s_light_spr);
	bi::setmodel (self, qstr::progs_s_light_spr);
	bi::makestatic (self);
}

// misc.qc:144
void FireAmbient (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireAmbient);
	bi::precache_sound (qstr::ambience_fire1_wav);
	bi::ambientsound (self->origin, qstr::ambience_fire1_wav, 0.5f, qk::ATTN_STATIC);
}

/*QUAKED light_torch_small_walltorch (0 .5 0) (-10 -10 -20) (10 10 20) Quiet
Short wall torch
Default light value is 300
Default style is 0
Quake VR: the player can take it off the wall (grip and pull, or force grab: vr_walltorch) and use it as a burning club
that lights the room round them; its baked light stays on the wall. Place it where a hand can reach it (or leave it out
of reach). Quiet: no crackle.
*/
// misc.qc:159
void light_torch_small_walltorch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_torch_small_walltorch);
	bi::precache_model (qstr::progs_flame_mdl);
	bi::setmodel (self, qstr::progs_flame_mdl);
	if (G->vr_spawn_live != 0.0f)
	{
		if (qbi::cvar_hget (G->cvarh_vr_walltorch) != 0.0f)
		{
			qc::VR_WallTorch_Setup (self);
		}
		if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
		{
			bi::precache_sound (qstr::ambience_fire1_wav);
			// (from its first think: vr_walltorch.qc; taken, it goes on)
			self.set (&qfields::think, game::Fn (fnum::VR_WallTorch_LiveCrackle));
			self.set (&qfields::nextthink, G->time + 0.0500000007f);
		}
		bi::dprint (bi::sprintf (qstr::walltorch_made_live_at_v_facing,
		                         self->origin,
		                         self->angles.y,
		                         float (self->think == game::Fn (fnum::VR_WallTorch_LiveCrackle)),
		                         float (self->handtouch == game::Fn (fnum::VR_WallTorch_Handtouch))));
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		qc::FireAmbient (self);
	}
	if (qbi::cvar_hget (G->cvarh_vr_walltorch) != 0.0f)
	{
		qc::VR_WallTorch_Setup (self);
		return;
	}
	// static wall torch: its visible flame also burns you
	qc::VR_FireSpot (self, 2.0f);
	bi::makestatic (self);
}

/*QUAKED light_flame_large_yellow (0 1 0) (-10 -10 -12) (12 12 18)
Large yellow flame ball
*/
// misc.qc:198
void light_flame_large_yellow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_large_yellow);
	bi::precache_model (qstr::progs_flame2_mdl);
	bi::setmodel (self, qstr::progs_flame2_mdl);
	self.set (&qfields::frame, 1.0f);
	if (G->vr_spawn_live != 0.0f)
	{
		// QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup (self, 2.0f, 1.0f);
		return;
	}
	qc::FireAmbient (self);
	// QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot (self, 1.0f);
	bi::makestatic (self);
}

/*QUAKED light_flame_small_yellow (0 1 0) (-8 -8 -8) (8 8 8) START_OFF
Small yellow flame ball
*/
// misc.qc:216
void light_flame_small_yellow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_small_yellow);
	bi::precache_model (qstr::progs_flame2_mdl);
	bi::setmodel (self, qstr::progs_flame2_mdl);
	if (G->vr_spawn_live != 0.0f)
	{
		// QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup (self, 1.0f, 1.0f);
		return;
	}
	qc::FireAmbient (self);
	// QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot (self, 0.0f);
	bi::makestatic (self);
}

/*QUAKED light_flame_small_white (0 1 0) (-10 -10 -40) (10 10 40) START_OFF
Small white flame ball
*/
// misc.qc:233
void light_flame_small_white (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_small_white);
	bi::precache_model (qstr::progs_flame2_mdl);
	bi::setmodel (self, qstr::progs_flame2_mdl);
	if (G->vr_spawn_live != 0.0f)
	{
		// QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup (self, 1.0f, 1.0f);
		return;
	}
	qc::FireAmbient (self);
	// QVR: it lights taken torches again (vr_walltorch.qc)
	qc::VR_FireSpot (self, 0.0f);
	bi::makestatic (self);
}

/*QUAKED misc_fireball (0 .5 .8) (-8 -8 -8) (8 8 8)
Lava Balls
*/
// misc.qc:256
void misc_fireball (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_fireball);
	bi::precache_model (qstr::progs_lavaball_mdl);
	self.set (&qfields::classname, qstr::fireball);
	self.set (&qfields::nextthink, G->time + (qbi::random () * 5.0f));
	self.set (&qfields::think, game::Fn (fnum::fire_fly));
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 1000.0f);
	}
}

// misc.qc:267
void fire_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fire_fly);
	int fireball = bi::spawn ().ofs ();
	Ent (fireball).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (fireball).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (fireball).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 1000.0f));
	QSETF (fireball, fld::velocity, 185599, (qbi::random () * 100.0f) - 50.0f);
	QSETF (fireball, fld::velocity_y, 185604, (qbi::random () * 100.0f) - 50.0f);
	QSETF (fireball, fld::velocity_z, 185610, self->speed + (qbi::random () * 200.0f));
	Ent (fireball).set (&qfields::classname, qstr::fireball);
	bi::setmodel (Ent (fireball), qstr::progs_lavaball_mdl);
	bi::setsize (Ent (fireball), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (fireball), self->origin);
	Ent (fireball).set (&qfields::nextthink, G->time + 5.0f);
	Ent (fireball).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (fireball).set (&qfields::touch, game::Fn (fnum::fire_touch));
	self.set (&qfields::nextthink, (G->time + (qbi::random () * 5.0f)) + 3.0f);
	self.set (&qfields::think, game::Fn (fnum::fire_fly));
}

// misc.qc:291
void fire_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fire_touch);
	// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	qc::T_Damage (G->other, G->self, G->self, 20.0f);
	bi::remove (G->self);
}

// misc.qc:301
void barrel_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::barrel_explode);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::classname, qstr::explo_box);
	// (blown up in a hand)
	qc::VR_Carry_Forget (G->self);
	game::self ().set (&qfields::origin, (E (G->self)->absmin + E (G->self)->absmax) * 0.5f);
	game::dprint (qstr::explobox_blows_up_at, E (G->self)->origin, qstr::nl);
	qc::T_RadiusDamage (G->self, G->self, 160.0f, G->world);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// misc.qc:331
void VR_Explobox_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Explobox_Impact);
	qc::VR_SolidProp_Impact (xSpeed);
	float threshold = qbi::cvar_hget (G->cvarh_vr_explobox_impact);
	if (((threshold <= 0.0f) || (xSpeed < threshold) || (E (G->self)->takedamage == qk::DAMAGE_NO)) ||
	    E (G->self)->health <= 0.0f)
	{
		return;
	}
	float t0 = xSpeed / threshold;
	bi::sprintf (qstr::hit_s_at_1f_m_s, G->other == G->world ? qstr::the_level.id () : E (G->other)->classname.id (), xSpeed);
	qc::VR_Prop_Impact (G->self, t0, E (G->self)->velocity, Str (QI (F (OFS_RETURN))), G->world);
}

// misc.qc:347
void VR_Explobox_Setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Explobox_Setup);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_explobox_physics)))
	{
		return;
	}
	// (handtouch, VR_Carry_Setup, MOVETYPE_TOSS, SOLID_BBOX as it is, vr_rigid 2, carry_solid, carry_rigid: the solid
	// props' one, vr_crates.cpp)
	qc::VR_SolidProp_Setup (self);
	self.set (&qfields::vr_impact, game::Fn (fnum::VR_Explobox_Impact));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

/*QUAKED misc_explobox (0 .5 .8) (0 0 0) (32 32 64)
TESTING THING
*/
// misc.qc:367
void misc_explobox (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_explobox);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::precache_model (qstr::maps_b_explob_bsp);
	bi::setmodel (self, qstr::maps_b_explob_bsp);
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	self.set (&qfields::health, 20.0f);
	self.set (&qfields::th_die, game::Fn (fnum::barrel_explode));
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// VR: monsters don't see through it (vr_crate_sight, vr_crates.qc)
	self.set (&qfields::vr_blocksight, 1.0f);
	QSETF (self, fld::origin_z, 185765, self->origin.z + 2.0f);
	float oldz = self->origin.z;
	bi::droptofloor ();
	if ((oldz - self->origin.z) > 250.0f)
	{
		game::dprint (qstr::explobox_fell_out_of_level_at, self->origin, qstr::nl);
		bi::remove (self);
		return;
	}
	qc::VR_Explobox_Setup (self);
}

/*QUAKED misc_explobox2 (0 .5 .8) (0 0 0) (32 32 64)
Smaller exploding box, REGISTERED ONLY
*/
// misc.qc:402
void misc_explobox2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_explobox2);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::precache_model2 (qstr::maps_b_exbox2_bsp);
	bi::setmodel (self, qstr::maps_b_exbox2_bsp);
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	self.set (&qfields::health, 20.0f);
	self.set (&qfields::th_die, game::Fn (fnum::barrel_explode));
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// VR: monsters don't see through it (vr_crate_sight, vr_crates.qc)
	self.set (&qfields::vr_blocksight, 1.0f);
	QSETF (self, fld::origin_z, 185807, self->origin.z + 2.0f);
	float oldz = self->origin.z;
	bi::droptofloor ();
	if ((oldz - self->origin.z) > 250.0f)
	{
		game::dprint (qstr::explobox_fell_out_of_level_at, self->origin, qstr::nl);
		bi::remove (self);
		return;
	}
	qc::VR_Explobox_Setup (self);
}

// misc.qc:433
void spikeshooter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikeshooter_use);
	const Ent self = game::self ();
	int newmis;
	// (the same choice its spawn precached for: misc.qc's fallbacks)
	float kind = qc::spikeshooter_kind (G->self);
	// VR: There is a bug in e2m3 where spikeshooters
	// VR: There is a bug in r1m7 where spikeshooters
	if (QCPP_SEQ (G->mapname, qstr::e2m3) || QCPP_SEQ (G->mapname, qstr::r1m7) ||
	    (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SUPERSPIKE) || !self->spawnflags)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
		newmis = qc::launch_spike (self->origin, self->movedir).ofs ();
		Ent (newmis).set (&qfields::velocity, self->movedir * 500.0f);
		if (!((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SUPERSPIKE) != 0.0f))
		{
			return;
		}
		Ent (newmis).set (&qfields::touch, game::Fn (fnum::superspike_touch));
		return;
	}
	if (kind == 1.0f)
	{
		if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SILENT)))
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::enforcer_enfire_wav, 1.0f, qk::ATTN_NORM);
		}
		// Keep trap timing independent of the Enforcer rifle.
		newmis = qc::LaunchLaser (self, self->origin, self->movedir, 690.0f).ofs ();
		Ent (newmis).set (&qfields::spawnflags, self->spawnflags);
		return;
	}
	if (kind == 2.0f)
	{
		newmis = qc::launch_fireball (self, self->origin, self->movedir).ofs ();
		return;
	}
	if (kind == 3.0f)
	{
		if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SILENT)))
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::misc_spike_wav, 1.0f, qk::ATTN_NORM);
		}
		int lavaball = bi::spawn ().ofs ();
		Ent (lavaball).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		Ent (lavaball).set (&qfields::solid, qk::SOLID_BBOX);
		Ent (lavaball).set (&qfields::classname, qstr::lavaball);
		Ent (lavaball).set (&qfields::velocity, self->movedir * 300.0f);
		Ent (lavaball).set (&qfields::angles, bi::vectoangles (E (lavaball)->velocity));
		Ent (lavaball).set (&qfields::owner, G->self);
		Ent (lavaball).set (&qfields::touch, game::Fn (fnum::T_MissileTouch));
		bi::setmodel (Ent (lavaball),
		              Str (QI (qc::VR_ModelOr (qstr::progs_lavarock_mdl, qstr::progs_lavaball_mdl).bits ())));
		bi::setsize (Ent (lavaball), glm::vec3 (-4.0f, -4.0f, -4.0f), glm::vec3 (4.0f, 4.0f, 4.0f));
		bi::setorigin (Ent (lavaball), self->origin);
		Ent (lavaball).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 400.0f));
		Ent (lavaball).set (&qfields::nextthink, G->time + 5.0f);
		Ent (lavaball).set (&qfields::think, game::Fn (fnum::SUB_Remove));
		return;
	}
	if (kind == 4.0f)
	{
		if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SILENT)))
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_sgun1_wav, 1.0f, qk::ATTN_NORM);
		}
		newmis = qc::VR_LaunchRocket (G->self, self->origin + (self->movedir * 8.0f), self->movedir).ofs ();
		return;
	}
	if (kind == 5.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
		newmis = qc::launch_lava_spike (self, self->origin, self->movedir).ofs ();
		Ent (newmis).set (&qfields::velocity, self->movedir * 500.0f);
		if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SUPERLAVA) != 0.0f)
		{
			Ent (newmis).set (&qfields::touch, game::Fn (fnum::superlavaspike_touch));
			return;
		}
		if (!((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_LAVASKILL) && (G->skill > 1.0f)))
		{
			return;
		}
		Ent (newmis).set (&qfields::touch, game::Fn (fnum::superlavaspike_touch));
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SILENT)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_spike2_wav, 1.0f, qk::ATTN_NORM);
	}
	newmis = qc::launch_spike (self->origin, self->movedir).ofs ();
	Ent (newmis).set (&qfields::velocity, self->movedir * 500.0f);
	if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_SUPERSPIKE) != 0.0f)
	{
		Ent (newmis).set (&qfields::touch, game::Fn (fnum::superspike_touch));
	}
}

// misc.qc:513
void shooter_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shooter_think);
	const Ent self = game::self ();
	if (self->state != 0.0f)
	{
		qc::spikeshooter_use ();
	}
	self.set (&qfields::nextthink, G->time + self->wait);
}

// misc.qc:535
float spikeshooter_kind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikeshooter_kind);
	if ((QCPP_SEQ (G->mapname, qstr::e2m3) || QCPP_SEQ (G->mapname, qstr::r1m7) ||
	     (float)((int)E (e)->spawnflags & (int)qk::SPAWNFLAG_SUPERSPIKE)) ||
	    !E (e)->spawnflags)
	{
		return 0.0f;
	}
	if ((float)((int)E (e)->spawnflags & (int)qk::SPAWNFLAG_LASER) != 0.0f)
	{
		return 1.0f;
	}
	if ((float)((int)E (e)->spawnflags & (int)qk::SPAWNFLAG_FIREBALL) && G->vr_have_fireball)
	{
		return 2.0f;
	}
	if ((float)((int)E (e)->spawnflags & (int)qk::SPAWNFLAG_LAVABALL) != 0.0f)
	{
		return 3.0f;
	}
	if ((float)((int)E (e)->spawnflags & (int)qk::SPAWNFLAG_ROCKET) != 0.0f)
	{
		return 4.0f;
	}
	// if(e.spawnflags & (SPAWNFLAG_SUPERLAVA | SPAWNFLAG_LAVASKILL | SPAWNFLAG_LAVASPIKE))
	if ((float)((int)E (e)->spawnflags & (int)224.0f) != 0.0f)
	{
		if (G->vr_have_lava != 0.0f)
		{
			return 5.0f;
		}
		return 0.0f;
	}
	return 0.0f;
}

/*QUAKED trap_spikeshooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lava superlava skilllava fireball
When triggered, fires a spike in the direction set in QuakeEd.
Laser, Lava and SuperLava are only for REGISTERED.
*/
// misc.qc:552
void trap_spikeshooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_spikeshooter);
	float kind = qc::spikeshooter_kind (self);
	qc::SetMovedir (self);
	self.set (&qfields::use, game::Fn (fnum::spikeshooter_use));
	if (kind == 1.0f)
	{
		bi::precache_model2 (qstr::progs_laser_mdl);
		bi::precache_sound2 (qstr::enforcer_enfire_wav);
		bi::precache_sound2 (qstr::enforcer_enfstop_wav);
		return;
	}
	if (kind == 2.0f)
	{
		bi::precache_model (qstr::progs_fireball_mdl);
		return;
	}
	if (kind == 3.0f)
	{
		bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_lavarock_mdl, qstr::progs_lavaball_mdl).bits ())));
		bi::precache_sound2 (qstr::misc_spike_wav);
		return;
	}
	if (kind == 4.0f)
	{
		bi::precache_model (qstr::progs_missile_mdl);
		bi::precache_sound (qstr::weapons_sgun1_wav);
		return;
	}
	if (kind == 5.0f)
	{
		bi::precache_model2 (qstr::progs_lspike_mdl);
		// lava nail gun cooldown
		bi::precache_sound2 (qstr::lavagun_snail_wav);
		bi::precache_sound2 (qstr::weapons_rocket1i_wav);
		bi::precache_sound2 (qstr::weapons_spike2_wav);
		return;
	}
	bi::precache_sound (qstr::weapons_spike2_wav);
}

/*QUAKED trap_shooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lavaball rocket silent
Continuously fires spikes.
"wait" time between spike (1.0 default)
"nextthink" delay before firing first spike, so multiple shooters can be stagered.
*/
// misc.qc:600
void trap_shooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_shooter);
	qc::trap_spikeshooter (self);
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	self.set (&qfields::state, 1.0f);
	self.set (&qfields::nextthink, (self->nextthink + self->wait) + self->ltime);
	self.set (&qfields::think, game::Fn (fnum::shooter_think));
}

// misc.qc:614
void trap_shooter_use (Ent self)
{
	const FnFrame frame (fnum::trap_shooter_use);
	self.set (&qfields::state, 1.0f - self->state);
}

/*QUAKED trap_switched_shooter (0 .5 .8) (-8 -8 -8) (8 8 8) superspike laser lavaball rocket silent
Continuously fires spikes.
"wait" time between spike (1.0 default)
"nextthink" delay before firing first spike, so multiple shooters can be stagered.
"state" 0 initially off, 1 initially on. (0 default)
*/
// misc.qc:625
void trap_switched_shooter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_switched_shooter);
	qc::trap_spikeshooter (self);
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 1.0f);
	}
	self.set (&qfields::nextthink, (self->nextthink + self->wait) + self->ltime);
	self.set (&qfields::think, game::Fn (fnum::shooter_think));
	self.set (&qfields::use, game::Fn (fnum::trap_shooter_use));
}

/*QUAKED air_bubbles (0 .5 .8) (-8 -8 -8) (8 8 8)

testing air bubbles
*/
// misc.qc:651
void air_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::air_bubbles);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_s_bubble_spr);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 15.0f);
	}
	if (!QI (self->count))
	{
		self.set (&qfields::count, 20.0f);
	}
	self.set (&qfields::count, qbi::ceil (self->count));
	self.set (&qfields::use, game::Fn (fnum::air_bubbles_use));
	self.set (&qfields::think, game::Fn (fnum::make_bubbles));
	self.set (&qfields::state, (float)((int)self->state & (int)1.0f));
	if (QCPP_SEQ (self->targetname, qstr::empty) || self->state)
	{
		self.set (&qfields::nextthink, G->time + 1.0f);
		self.set (&qfields::state, 1.0f);
	}
}

// misc.qc:681
void make_bubbles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::make_bubbles);
	int bubble = bi::spawn ().ofs ();
	Ent (bubble).set (&qfields::owner, self);
	bi::setmodel (Ent (bubble), qstr::progs_s_bubble_spr);
	bi::setorigin (Ent (bubble), self->origin);
	Ent (bubble).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (bubble).set (&qfields::solid, qk::SOLID_NOT);
	Ent (bubble).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (bubble, fld::velocity_z, 186224, self->speed);
	Ent (bubble).set (&qfields::nextthink, G->time + (0.5f * qbi::random ()));
	Ent (bubble).set (&qfields::think, game::Fn (fnum::bubble_bob));
	Ent (bubble).set (&qfields::touch, game::Fn (fnum::bubble_remove));
	Ent (bubble).set (&qfields::classname, qstr::bubble);
	Ent (bubble).set (&qfields::frame, 0.0f);
	Ent (bubble).set (&qfields::cnt, 0.0f);
	// bubble.count = self.count;
	Ent (bubble).set (&qfields::count, self->count);
	bi::setsize (Ent (bubble), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// self.nextthink = time + self.waitmin + random(); (no waitmin: 0, a bubble each half second or so)
	self.set (&qfields::nextthink, (G->time + self->waitmin) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::make_bubbles));
}

// misc.qc:713
void bubble_split (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bubble_split);
	int bubble = bi::spawn ().ofs ();
	Ent (bubble).set (&qfields::owner, self->owner);
	bi::setmodel (Ent (bubble), qstr::progs_s_bubble_spr);
	bi::setorigin (Ent (bubble), self->origin);
	Ent (bubble).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (bubble).set (&qfields::solid, qk::SOLID_NOT);
	Ent (bubble).set (&qfields::velocity, self->velocity);
	QSETF (bubble, fld::velocity_z, 186275, E (bubble)->velocity.z * 0.899999976f);
	Ent (bubble).set (&qfields::alpha, self->alpha);
	Ent (bubble).set (&qfields::nextthink, G->time + (0.5f * qbi::random ()));
	Ent (bubble).set (&qfields::think, game::Fn (fnum::bubble_bob));
	Ent (bubble).set (&qfields::touch, game::Fn (fnum::bubble_remove));
	Ent (bubble).set (&qfields::classname, qstr::bubble);
	Ent (bubble).set (&qfields::frame, 1.0f);
	self.set (&qfields::frame, 1.0f);
	// bubble.count = self.count;
	Ent (bubble).set (&qfields::count, self->count);
	// self.cnt = bubble.cnt = self.count * 0.5;
	int t0 = QI (self->count * 0.5f);
	Ent (bubble).set (&qfields::cnt, QF (t0));
	self.set (&qfields::cnt, QF (t0));
	bi::setsize (Ent (bubble), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	qc::bubble_bob (self);
}

// misc.qc:747
void bubble_remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bubble_remove);
	if (QCPP_SEQ (E (G->other)->classname, self->classname))
	{
		return;
	}
	bi::remove (self);
}

// misc.qc:757
void bubble_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bubble_bob);
	float maxz, minz;
	float rnd1 = bi::pointcontents (self->origin);
	if (rnd1 == qk::CONTENT_SOLID)
	{
		bi::remove (self);
	}
	else if (rnd1 == qk::CONTENT_EMPTY)
	{
		if (self->cnt < 16.0f)
		{
			self.set (&qfields::cnt, 16.0f);
		}
	}
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// HONEY
	if (self->cnt == qbi::ceil (self->count * 0.200000003f))
	{
		qc::bubble_split (self);
	}
	// if(self.cnt >= self.count) { // HONEY (its own: a drowning player's bubbles have no owner)
	if (self->cnt >= self->count)
	{
		bi::remove (self);
	}
	rnd1 = self->velocity.x + (-10.0f + (qbi::random () * 20.0f));
	float rnd2 = self->velocity.y + (-10.0f + (qbi::random () * 20.0f));
	float rnd3 = (self->velocity.z + 10.0f) + (qbi::random () * 10.0f);
	if (rnd1 > 10.0f)
	{
		rnd1 = 5.0f;
	}
	if (rnd1 < -10.0f)
	{
		rnd1 = -5.0f;
	}
	if (rnd2 > 10.0f)
	{
		rnd2 = 5.0f;
	}
	if (rnd2 < -10.0f)
	{
		rnd2 = -5.0f;
	}
	if (E (self->owner)->speed != 0.0f)
	{
		maxz = E (self->owner)->speed + 15.0f;
		minz = E (self->owner)->speed - 5.0f;
	}
	else
	{
		maxz = 30.0f;
		minz = 10.0f;
	}
	if (rnd3 < minz)
	{
		rnd3 = minz + 5.0f;
	}
	if (rnd3 > maxz)
	{
		rnd3 = maxz - 5.0f;
	}
	QSETF (self, fld::velocity, 186395, rnd1);
	QSETF (self, fld::velocity_y, 186397, rnd2);
	QSETF (self, fld::velocity_z, 186399, rnd3);
	self.set (&qfields::nextthink, G->time + (0.5f * qbi::random ()));
	self.set (&qfields::think, game::Fn (fnum::bubble_bob));
}

/*QUAKED viewthing (0 .5 .8) (-8 -8 -8) (8 8 8)

Just for the debugging level.  Don't use
*/
// misc.qc:829
void viewthing (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::viewthing);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::precache_model (qstr::progs_player_mdl);
	bi::setmodel (self, qstr::progs_player_mdl);
}

// misc.qc:846
void func_wall_use (Ent self)
{
	const FnFrame frame (fnum::func_wall_use);
	self.set (&qfields::frame, 1.0f - self->frame);
}

/*QUAKED func_wall (0 .5 .8) ?
This is just a solid wall if not inhibitted
*/
// misc.qc:854
void func_wall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_wall);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// so it doesn't get pushed by anything
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::use, game::Fn (fnum::func_wall_use));
	// VR: an external brush model (vrfiringrange's second row of monster buttons)
	qc::VR_PrecacheOwnModel (self);
	bi::setmodel (self, self->model);
}

/*QUAKED func_illusionary (0 .5 .8) ?
A simple entity that looks solid but lets you walk through it.
*/
// misc.qc:869
void func_illusionary (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_illusionary);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, self->model);
	bi::makestatic (self);
}

/*QUAKED func_episodegate (0 .5 .8) ? E1 E2 E3 E4
This bmodel will appear if the episode has allready been completed, so players can't reenter it.
*/
// misc.qc:882
void func_episodegate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_episodegate);
	if (!QI ((float)((int)G->serverflags & (int)self->spawnflags)))
	{
		// can still enter episode
		return;
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// so it doesn't get pushed by anything
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::use, game::Fn (fnum::func_wall_use));
	bi::setmodel (self, self->model);
}

/*QUAKED func_bossgate (0 .5 .8) ?
This bmodel appears unless players have all of the episode sigils.
*/
// misc.qc:898
void func_bossgate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_bossgate);
	if ((float)((int)G->serverflags & (int)15.0f) == 15.0f)
	{
		// all episodes completed
		return;
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// so it doesn't get pushed by anything
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::use, game::Fn (fnum::func_wall_use));
	bi::setmodel (self, self->model);
}

/*QUAKED ambient_suck_wind (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:912
void ambient_suck_wind (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_suck_wind);
	bi::precache_sound (qstr::ambience_suck1_wav);
	bi::ambientsound (self->origin, qstr::ambience_suck1_wav, 1.0f, qk::ATTN_IDLE);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_drone (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:921
void ambient_drone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_drone);
	bi::precache_sound (qstr::ambience_drone6_wav);
	bi::ambientsound (self->origin, qstr::ambience_drone6_wav, 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_flouro_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:930
void ambient_flouro_buzz (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_flouro_buzz);
	bi::precache_sound (qstr::ambience_buzz1_wav);
	bi::ambientsound (self->origin, qstr::ambience_buzz1_wav, 1.0f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_drip (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:938
void ambient_drip (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_drip);
	bi::precache_sound (qstr::ambience_drip1_wav);
	bi::ambientsound (self->origin, qstr::ambience_drip1_wav, 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_comp_hum (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:946
void ambient_comp_hum (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_comp_hum);
	bi::precache_sound (qstr::ambience_comp1_wav);
	bi::ambientsound (self->origin, qstr::ambience_comp1_wav, 1.0f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_thunder (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:954
void ambient_thunder (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_thunder);
	bi::precache_sound (qstr::ambience_thunder1_wav);
	bi::ambientsound (self->origin, qstr::ambience_thunder1_wav, 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_light_buzz (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:962
void ambient_light_buzz (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_light_buzz);
	bi::precache_sound (qstr::ambience_fl_hum1_wav);
	bi::ambientsound (self->origin, qstr::ambience_fl_hum1_wav, 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_swamp1 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:970
void ambient_swamp1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_swamp1);
	bi::precache_sound (qstr::ambience_swamp1_wav);
	bi::ambientsound (self->origin, qstr::ambience_swamp1_wav, 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

/*QUAKED ambient_swamp2 (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// misc.qc:978
void ambient_swamp2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ambient_swamp2);
	bi::precache_sound (qstr::ambience_swamp2_wav);
	bi::ambientsound (self->origin, qstr::ambience_swamp2_wav, 0.5f, qk::ATTN_STATIC);
	qc::SUB_Remove (self);
}

// misc.qc:989
void noise_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::noise_think);
	self.set (&qfields::nextthink, G->time + 0.5f);
	qc::sound (self, 1.0f, qstr::enforcer_enfire_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 2.0f, qstr::enforcer_enfstop_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 3.0f, qstr::enforcer_sight1_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 4.0f, qstr::enforcer_sight2_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 5.0f, qstr::enforcer_sight3_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 6.0f, qstr::enforcer_sight4_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (self, 7.0f, qstr::enforcer_pain1_wav, 1.0f, qk::ATTN_NORM);
}

/*QUAKED misc_noisemaker (1 0.5 0) (-10 -10 -10) (10 10 10)

For optimzation testing, starts a lot of sounds.
*/
// misc.qc:1007
void misc_noisemaker (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_noisemaker);
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	bi::precache_sound2 (qstr::enforcer_enfstop_wav);
	bi::precache_sound2 (qstr::enforcer_sight1_wav);
	bi::precache_sound2 (qstr::enforcer_sight2_wav);
	bi::precache_sound2 (qstr::enforcer_sight3_wav);
	bi::precache_sound2 (qstr::enforcer_sight4_wav);
	bi::precache_sound2 (qstr::enforcer_pain1_wav);
	bi::precache_sound2 (qstr::enforcer_pain2_wav);
	bi::precache_sound2 (qstr::enforcer_death1_wav);
	bi::precache_sound2 (qstr::enforcer_idle1_wav);
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
	self.set (&qfields::think, game::Fn (fnum::noise_think));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
