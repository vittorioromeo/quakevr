// vr_debris.cpp -- the game code of QuakeC's vr_debris.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "bspfile.h"
#include "protocol.h"
#include "vr/vr_held.hpp"
#include "vr/vr_burn_server.hpp"
#include "vr/vr_hotmodels.hpp"
#include "vr/vr_edictindex.hpp"
#include "vr/cvars/vr_cvars_misc_d.hpp"
#include "vr/vr_dynamite_shape.hpp"
#include "vr/vr_lighter_server.hpp"
#include "vr_dynamite.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_debris.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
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
constexpr int VR_Debris_Precache = 1531;
constexpr int VR_Debris_Sound = 1532;
constexpr int VR_Debris_Is = 1533;
constexpr int VR_Debris_Impact = 1534;
constexpr int VR_Debris_Touch = 1535;
constexpr int VR_Debris_Setup = 1536;
constexpr int vr_debris_piece = 1537;
constexpr int VR_Debris_Frame = 1538;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm debris_s_knocks_at_1f_m {55069}; // "debris: %s knocks at %.1f m/s\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_vr_brick1_mdl {55058}; // "progs/vr_brick1.mdl"
constexpr game::StrImm progs_vr_brick2_mdl {55059}; // "progs/vr_brick2.mdl"
constexpr game::StrImm progs_vr_brick3_mdl {55060}; // "progs/vr_brick3.mdl"
constexpr game::StrImm progs_vr_brick4_mdl {55061}; // "progs/vr_brick4.mdl"
constexpr game::StrImm progs_vr_explosion_debris_mdl {55062}; // "progs/vr_explosion_debris.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm progs_vr_rock4_mdl {55056}; // "progs/vr_rock4.mdl"
constexpr game::StrImm progs_vr_rock5_mdl {55057}; // "progs/vr_rock5.mdl"
constexpr game::StrImm vr_brick {55070}; // "vr_brick"
constexpr game::StrImm vr_brick1_wav {55066}; // "vr/brick1.wav"
constexpr game::StrImm vr_brick2_wav {55067}; // "vr/brick2.wav"
constexpr game::StrImm vr_brick3_wav {55068}; // "vr/brick3.wav"
constexpr game::StrImm vr_debris_piece_at_v_s {55075}; // "vr_debris_piece at %v: %s is not a rock or a brick\n"
constexpr game::StrImm vr_rock {55071}; // "vr_rock"
constexpr game::StrImm vr_rock1_wav {55063}; // "vr/rock1.wav"
constexpr game::StrImm vr_rock2_wav {55064}; // "vr/rock2.wav"
constexpr game::StrImm vr_rock3_wav {55065}; // "vr/rock3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// Toolgun-only charges are ordinary carried objects. Reuse the saved grenade
// fields but never set vr_grenade (no pin, hand timer or grenade pickup logic).
namespace dynamite
{
constexpr const char* stickModel = "progs/vr_dynamite.mdl";
constexpr const char* bundleModel = "progs/vr_dynbundle.mdl";
constexpr const char* stickSound = "vr/dyn_blast.wav";
constexpr const char* bundleSound = "vr/dyn_heavy.wav";
constexpr float burning = 1.f, queued = 2.f;

static bool bundle (Ent e)
{
	return e->vr_debris == 4.f;
}

static void setup (Ent e, bool many)
{
	const float r = many ? 2.55f : 0.85f;
	const glm::vec3 extent {r, r, 4.5f};
	bi::setsize (e, -extent, extent);
	bi::setorigin (e, e->origin);
	VR_Debris_Setup (e, many ? 4.f : 3.f);
	e.set (&qfields::classname, Str::engine (many ? "vr_dynbundle" : "vr_dynamite"));
	e.set (&qfields::health, 1.f);
	e.set (&qfields::takedamage, 1.f);
	e.set (&qfields::vr_shot_radius, r + 1.f);
	const float duration = za::clamp (many ? qvr::vr_dynamite_bundle_fuse.value : qvr::vr_dynamite_fuse.value, 0.2f, 60.f);
	e.set (&qfields::vr_gren_full, duration);
	e.set (&qfields::vr_gren_fuse, duration);
	e.set (&qfields::skin, 0.f);
}

void supply (glm::vec3 at, bool many)
{
	const Ent e = bi::spawn ();
	bi::setmodel (e, Str::engine (many ? bundleModel : stickModel));
	bi::setorigin (e, at);
	setup (e, many);
}

float carveDamage (Ent e)
{
	const float scale = bundle (e) ? qvr::vr_dynamite_bundle_carve.value : qvr::vr_dynamite_carve.value;
	return 120.f * za::clamp (scale, 0.f, 5.f);
}

static glm::vec3 tip (Ent e, float remaining)
{
	const auto axes = qvr::held::axesFromAngles (&e->angles.x, false);
	return e->origin + axes * qvr::held::drawnModelPoint (e.ed (), qvr::dynamite::tipLocal (remaining / e->vr_gren_full));
}

static bool wet (int contents)
{
	return contents == CONTENTS_WATER || contents == CONTENTS_SLIME;
}

void ignite (Ent e, Ent by)
{
	QCPP_VM ();
	if (e->vr_gren_lit || wet (static_cast<int> (bi::pointcontents (tip (e, e->vr_gren_fuse)))))
		return;
	if (by.ofs () && (static_cast<int> (by->flags) & (FL_CLIENT | FL_MONSTER)))
		e.set (&qfields::vr_gren_thrower, by);
	e.set (&qfields::vr_gren_lit, burning);
	e.set (&qfields::vr_gren_fuse, G->time + e->vr_gren_fuse);
	e.set (&qfields::skin, e->skin + 128.f);
	if (qbi::cvar_hget (G->cvarh_developer))
		bi::dprint (
		    bi::sprintf (Str::engine ("dynamite: %s lit %.3f s left\n"), e->classname.bits (), e->vr_gren_fuse - G->time));
}

float hit (Ent e, Ent inflictor, Ent by, bool melee)
{
	if (e->vr_gren_lit == queued || !e->takedamage)
		return 0.f;
	if (inflictor->vr_adgun_poison > 0.f || inflictor->vr_tf_kind == 2.f)
		return 0.f;
	const auto heat = qvr::hot::kindOf (inflictor->model.c_str ());
	if (inflictor->vr_adgun_burn > 0.f || inflictor->vr_tf_kind == 1.f ||
	    inflictor->classname == Str::engine ("vr_burn") || VR_Burn_IsSource (inflictor) ||
	    heat == qvr::hot::Kind::Flame || heat == qvr::hot::Kind::Spray || heat == qvr::hot::Kind::Flare)
	{
		ignite (e, by);
		return 1.f;
	}
	if (melee)
		return 0.f;
	// Defer until the server frame, outside the shot trace / radius chain.
	// In particular a chain reaction must not recursively overwrite .chain.
	e.set (&qfields::vr_gren_thrower, by);
	e.set (&qfields::vr_gren_lit, queued);
	return 1.f;
}

static void explode (Ent e)
{
	QCPP_VM ();
	const bool many = bundle (e);
	const float damage = za::clamp (many ? qvr::vr_dynamite_bundle_damage.value : qvr::vr_dynamite_damage.value, 1.f, 1000.f);
	const auto at = e->origin;
	const Ent by = e->vr_gren_thrower;
	const game::SelfScope asCharge (e);
	e.set (&qfields::takedamage, 0.f);
	e.set (&qfields::vr_shot_radius, 0.f);
	VR_Carry_Forget (e);
	if (qbi::cvar_hget (G->cvarh_developer))
		bi::dprint (bi::sprintf (Str::engine ("dynamite: %s burst %.0f at %v\n"), e->classname.bits (), damage, at));
	T_RadiusDamage (e, by.ofs () && !by.ed ()->free ? by : Ent {}, damage, e);
	sound (e, 0.f, Str::engine (many ? bundleSound : stickSound), 1.f, 1.f);
	qc::WriteByte (to::everyoneLossy (), svc_temp_entity);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), at);
	bi::particle (at, glm::vec3 {0.f, 0.f, 1.f}, 224.f, many ? 96.f : 40.f);
	bi::remove (e);
}

// These sources have no map-flame volume. Query the server's class index,
// including when the charge and the source are outside every player's PVS.
static bool nearEmber (float now, Ent charge, const glm::vec3& a, const glm::vec3& b)
{
	for (const char* name : {"vr_flare", "vr_adflame", "vr_tankflame", "vr_dynamite", "vr_dynbundle"})
	{
		for (int i = qvr::edictindex::nextClassname (0, name); i > 0; i = qvr::edictindex::nextClassname (i, name))
		{
			const Ent src (EDICT_TO_PROG (EDICT_NUM (i)));
			if (src == charge || !src->modelindex || src->vr_adgun_poison > 0.f)
				continue;
			const auto delta = src->origin - b;
			if (glm::dot (delta, delta) > 16.f * 16.f)
				continue;
			if (src->vr_debris >= 3.f)
			{
				if (src->vr_gren_lit == burning && VR_PointSegmentDistance (tip (src, src->vr_gren_fuse - now), a, b) < 1.4f)
					return true;
			}
			else if ((src->vr_adgun_burn > 0.f || VR_Flare_Lit (src) ||
			          qvr::hot::kindOf (src->model.c_str ()) == qvr::hot::Kind::Flame) &&
			         VR_PointSegmentDistance (src->origin, a, b) <= 5.f)
				return true;
		}
	}
	return false;
}

// Dynamic flames, including those outside all clients' PVS. Map fixtures do not
// repeatedly ignite the growth already charred around them at map start.
static void sampleFlames (const qvr::ServerCtx& ctx)
{
	qvr::lighter::sampleWicks (ctx);
	for (const char* name :
	     {"vr_burn_flame", "vr_flare", "vr_adflame", "vr_tankflame", "fireball", "light_torch_small_walltorch"})
	{
		const bool wallTorch = q_strcasecmp (name, "light_torch_small_walltorch") == 0;
		for (int i = qvr::edictindex::nextClassname (0, name); i > 0; i = qvr::edictindex::nextClassname (i, name))
		{
			const Ent src (EDICT_TO_PROG (EDICT_NUM (i)));
			if (!src->modelindex || src->vr_adgun_poison > 0.f)
				continue;
			if (wallTorch)
			{
				if (src->wt_state > 0.f && src->wt_fire > 0.f)
					qvr::burnfx::serverSource (ctx, VR_WallTorch_Head (src), qvr::burnfx::Source::Flame);
			}
			else if (src->vr_adgun_burn > 0.f || (src->vr_flare_state > 0.f && VR_Flare_Lit (src)) ||
			         qvr::hot::kindOf (src->model.c_str ()) == qvr::hot::Kind::Flame)
				qvr::burnfx::serverSource (ctx, src->origin, qvr::burnfx::Source::Flame);
		}
	}
}

static void frame (const qvr::ServerCtx& ctx)
{
	QCPP_VM ();
	const bool present = qvr::edictindex::nextClassname (0, "vr_dynamite") > 0 ||
	                     qvr::edictindex::nextClassname (0, "vr_dynbundle") > 0;
	if (qvr::burnfx::serverTick (ctx, present))
		sampleFlames (ctx);
	if (!present)
		return;
	bool gathered = false;
	Ent torches {}, fires {};
	for (const char* name : {"vr_dynamite", "vr_dynbundle"})
	{
		for (int i = qvr::edictindex::nextClassname (0, name); i > 0; i = qvr::edictindex::nextClassname (i, name))
		{
			const Ent e (EDICT_TO_PROG (EDICT_NUM (i)));
			if (e->vr_gren_full <= 0.f)
				continue;
			const bool lit = e->vr_gren_lit == burning;
			const float left = lit ? e->vr_gren_fuse - G->time : e->vr_gren_fuse;
			if (e->vr_gren_lit == queued || left <= 0.f)
			{
				explode (e);
				continue;
			}
			// A lit charge keeps its igniter even in another player's hand.
			if (!lit && e->carry_player.ofs ())
				e.set (&qfields::vr_gren_thrower, e->carry_player);
			const glm::vec3 end = tip (e, left);
			const int contents = static_cast<int> (bi::pointcontents (end));
			if (lit)
			{
				const bool out = wet (contents);
				// One network byte: bit 7 lit, bits 0..6 consumed fraction.
				const float spent = za::clamp (1.f - left / e->vr_gren_full, 0.f, 1.f);
				e.set (&qfields::skin, static_cast<float> (static_cast<int> (spent * 127.f)) + (out ? 0.f : 128.f));
				if (out)
				{
					e.set (&qfields::vr_gren_lit, 0.f);
					e.set (&qfields::vr_gren_fuse, left);
					VR_Burn_Doused (end, 6.f, e);
					if (qbi::cvar_hget (G->cvarh_developer))
						bi::dprint (bi::sprintf (Str::engine ("dynamite: doused %.3f s left\n"), left));
				}
				continue;
			}
			if (wet (contents))
				continue;
			if (!gathered)
			{
				torches = VR_Burn_LitTorches ();
				fires = otherFires (true);
				gathered = true;
			}
			const glm::vec3 base = tip (e, 0.f);
			if (edict_t* lighter = qvr::lighter::touchesFuse (ctx, base, end))
				ignite (e, Ent (EDICT_TO_PROG (lighter)));
			else if (contents == CONTENTS_LAVA || touchesFire (e, torches, fires, base, end) ||
			         nearEmber (G->time, e, base, end) || qvr::burnfx::touches (ctx, end))
				ignite (e, e->carry_player);
		}
	}
}
} // namespace dynamite

// vr_debris.qc:16
void VR_Debris_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Precache);
	bi::precache_model (Str::engine (dynamite::stickModel));
	bi::precache_model (Str::engine (dynamite::bundleModel));
	bi::precache_sound (Str::engine (dynamite::stickSound));
	bi::precache_sound (Str::engine (dynamite::bundleSound));
	// vr_debris_done = FALSE;
	G->vr_debris_done = G->cVR_OffHand;
	// precache_model("progs/vr_rock1.mdl");
	bi::precache_model (qstr::progs_vr_rock1_mdl);
	// precache_model("progs/vr_rock2.mdl");
	bi::precache_model (qstr::progs_vr_rock2_mdl);
	// precache_model("progs/vr_rock3.mdl");
	bi::precache_model (qstr::progs_vr_rock3_mdl);
	// precache_model("progs/vr_rock4.mdl");
	bi::precache_model (qstr::progs_vr_rock4_mdl);
	// precache_model("progs/vr_rock5.mdl");
	bi::precache_model (qstr::progs_vr_rock5_mdl);
	// precache_model("progs/vr_brick1.mdl");
	bi::precache_model (qstr::progs_vr_brick1_mdl);
	// precache_model("progs/vr_brick2.mdl");
	bi::precache_model (qstr::progs_vr_brick2_mdl);
	// precache_model("progs/vr_brick3.mdl");
	bi::precache_model (qstr::progs_vr_brick3_mdl);
	// precache_model("progs/vr_brick4.mdl");
	bi::precache_model (qstr::progs_vr_brick4_mdl);
	// precache_model("progs/vr_explosion_debris.mdl"); // an explosion's chunks (the engine's: vr_explosiondebris.cpp)
	bi::precache_model (qstr::progs_vr_explosion_debris_mdl);
	// precache_sound("vr/rock1.wav"); // a stone's thud (Misc/quakevr/make_sounds.py)
	bi::precache_sound (qstr::vr_rock1_wav);
	// precache_sound("vr/rock2.wav");
	bi::precache_sound (qstr::vr_rock2_wav);
	// precache_sound("vr/rock3.wav");
	bi::precache_sound (qstr::vr_rock3_wav);
	// precache_sound("vr/brick1.wav"); // a brick's clack
	bi::precache_sound (qstr::vr_brick1_wav);
	// precache_sound("vr/brick2.wav");
	bi::precache_sound (qstr::vr_brick2_wav);
	// precache_sound("vr/brick3.wav");
	bi::precache_sound (qstr::vr_brick3_wav);
	// };
}

// vr_debris.qc:38
Str VR_Debris_Sound (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Sound);
	float k;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// if(e.vr_debris == 2)
	if (E (e)->vr_debris == 2.0f)
	{
		// return k < 1 ? "vr/brick1.wav" : (k < 2 ? "vr/brick2.wav" : "vr/brick3.wav");
		if (k < 1.0f)
		{
			ternary = qstr::vr_brick1_wav.id ();
			return Str (ternary);
		}
		if (k < 2.0f)
		{
			ternary_77502 = qstr::vr_brick2_wav.id ();
		}
		else
		{
			ternary_77502 = qstr::vr_brick3_wav.id ();
		}
		ternary = ternary_77502;
		return Str (ternary);
	}
	// return k < 1 ? "vr/rock1.wav" : (k < 2 ? "vr/rock2.wav" : "vr/rock3.wav");
	if (k < 1.0f)
	{
		ternary_77503 = qstr::vr_rock1_wav.id ();
		return Str (ternary_77503);
	}
	if (k < 2.0f)
	{
		ternary_77504 = qstr::vr_rock2_wav.id ();
	}
	else
	{
		ternary_77504 = qstr::vr_rock3_wav.id ();
	}
	ternary_77503 = ternary_77504;
	return Str (ternary_77503);
}

// vr_debris.qc:49
float VR_Debris_Is (Ent e)
{
	const FnFrame frame (fnum::VR_Debris_Is);
	// return e.vr_debris > 0; (dynamite uses 3/4 and has Soft material sounds, not stone/rock)
	return E (e)->vr_debris > 0.0f && E (e)->vr_debris < 3.0f;
}

// vr_debris.qc:57
void VR_Debris_Impact (Ent self, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Impact);
	float t0;
	// if(xSpeed < 1.5 || time < self.vr_debris_sound + 0.1)
	if (xSpeed < 1.5f || G->time < (self->vr_debris_sound + 0.100000001f))
	{
		// return;
		return;
	}
	// self.vr_debris_sound = time;
	self.set (&qfields::vr_debris_sound, G->time);
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("debris: %s knocks at %.1f m/s\n", self.classname, xSpeed));
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (bi::sprintf (qstr::debris_s_knocks_at_1f_m, self->classname.bits (), xSpeed));
	}
	// };
}

// vr_debris.qc:69
void VR_Debris_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Touch);
	// forcegrabbable_touch();
	qc::forcegrabbable_touch ();
	// };
}

// vr_debris.qc:74
void VR_Debris_Setup (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Setup);
	int ternary;
	// e.classname = kind == 2 ? "vr_brick" : "vr_rock";
	if (kind == 2.0f)
	{
		ternary = qstr::vr_brick.id ();
	}
	else
	{
		ternary = qstr::vr_rock.id ();
	}
	e.set (&qfields::classname, game::Str (ternary));
	// e.vr_debris = kind;
	e.set (&qfields::vr_debris, kind);
	// (MOVETYPE_TOSS, SOLID_NOT_BUT_TOUCHABLE, FL_FORCEGRABBABLE | FL_EASYHANDTOUCH, handtouch, throwhit, owner, a thrown
	// thing that deals no damage of its own and stays, VR_Carry_Setup: the light props' one, vr_crates.cpp)
	qc::VR_LightProp_Setup (e);
	// e.touch = VR_Debris_Touch;
	e.set (&qfields::touch, G->VR_Debris_Touch);
	// e.vr_impact = VR_Debris_Impact;
	e.set (&qfields::vr_impact, G->VR_Debris_Impact);
	// };
}

/*QUAKED vr_debris_piece (0.6 0.5 0.4) (-6 -6 0) (6 6 8)
Quake VR: one of the rocks or bricks that lie about the maps, placed by hand (the firing range's prop table): taken,
thrown and swung as they are, and tuned in Held Object Offsets. "model": progs/vr_rock1.mdl to vr_rock5.mdl, or
progs/vr_brick1.mdl (whole), vr_brick2.mdl (chipped), vr_brick3.mdl (a half), vr_brick4.mdl (a broken piece); the
first rock if not given. "angle": its yaw; "skin": which of its skins. Its size is the pieces' (vr_world_scale); it
rests on whatever is below its origin (within 128 units). Placed whatever Rocks and Bricks' options are.
*/
// vr_debris.qc:98
void vr_debris_piece (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_debris_piece);
	float kind;
	// if(self.model == "")
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// self.model = "progs/vr_rock1.mdl";
		self.set (&qfields::model, qstr::progs_vr_rock1_mdl);
	}
	if (self->model == Str::engine ("progs/vr_spillpad.mdl"))
	{
		bi::precache_model (self->model);
		bi::setmodel (self, self->model);
		const glm::vec3 extent {7.125f, 5.0625f, 0.625f};
		bi::setsize (self, -extent, extent);
		qc::VR_Debris_Setup (self, 1.f);
		return;
	}
	// setmodel(self, self.model); // (precached: VR_Debris_Precache)
	bi::setmodel (self, self->model);
	if (self->model == Str::engine (dynamite::stickModel) || self->model == Str::engine (dynamite::bundleModel))
	{
		dynamite::setup (self, self->model == Str::engine (dynamite::bundleModel));
		return;
	}
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f), self->origin - glm::vec3 (0.0f, 0.0f, 128.0f), G->TRUE_, self);
	// setorigin(self, trace_endpos);
	bi::setorigin (self, G->trace_endpos);
	// float kind = debrisplace(self);
	kind = bi::debrisplace (self);
	// if(!kind)
	if (!QI (kind))
	{
		// dprint(sprintf("vr_debris_piece at %v: %s is not a rock or a brick\n", self.origin, self.model));
		bi::dprint (bi::sprintf (qstr::vr_debris_piece_at_v_s, self->origin, self->model.bits ()));
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// VR_Debris_Setup(self, kind);
	qc::VR_Debris_Setup (self, kind);
	// };
}

// vr_debris.qc:118
void VR_Debris_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Frame);
	float n, i, kind;
	int e;
	dynamite::frame (qvr::ServerCtx {});
	// if(vr_debris_done)
	if (G->vr_debris_done != 0.0f)
	{
		// return;
		return;
	}
	// vr_debris_done = TRUE;
	G->vr_debris_done = G->TRUE_;
	// if(spawnServerFromSaveFile)
	if (G->spawnServerFromSaveFile != 0.0f)
	{
		// return; // a saved game: its entities replace these
		return;
	}
	// float n = debrisplan();
	n = bi::debrisplan ();
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// entity e = spawn();
		e = bi::spawn ().ofs ();
		// setmodel(e, debrismodel(i));
		bi::debrismodel (i);
		bi::setmodel (Ent (e), Str (QI (F (OFS_RETURN))));
		// float kind = debrisput(e, i); // its skin, size, turn, place and box
		kind = bi::debrisput (Ent (e), i);
		// if(!kind)
		if (!QI (kind))
		{
			// remove(e);
			bi::remove (Ent (e));
			// continue;
			// VR_Debris_Setup(e, kind);
		}
		else
		{
			qc::VR_Debris_Setup (Ent (e), kind);
			// }
		}
		i = i + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Debris_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Precache ();
	QCPP_DONEG ();
}
void VR_Debris_Sound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Debris_Sound (Ent (I (OFS_PARM0))).id ();
}
void VR_Debris_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Debris_Is (Ent (I (OFS_PARM0)));
}
void VR_Debris_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Impact (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Debris_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Touch ();
	QCPP_DONEG ();
}
void VR_Debris_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Setup (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void vr_debris_piece ()
{
	float* const qg = qcvm->globals;
	qc::vr_debris_piece (game::self ());
	QCPP_DONEG ();
}
void VR_Debris_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
