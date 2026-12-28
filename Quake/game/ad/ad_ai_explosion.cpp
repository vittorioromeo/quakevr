// ad_ai_explosion.cpp -- the game code of QuakeC's ad/ad_ai_explosion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_ai_explosion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_s_explode1 = 10123;
constexpr int ad_s_explode2 = 10124;
constexpr int ad_s_explode3 = 10125;
constexpr int ad_s_explode4 = 10126;
constexpr int ad_s_explode5 = 10127;
constexpr int ad_s_explode6 = 10128;
constexpr int ad_SpawnExplosion_think = 10129;
constexpr int ad_SpawnExplosion = 10130;
constexpr int ad_SpawnProjectileSmoke = 10132;
constexpr int ad_SpawnVelocitySmoke = 10133;
constexpr int ad_ProjectileType = 10134;
constexpr int ad_SpawnProjectileMeat = 10135;
constexpr int ad_SpawnBlood = 10136;
constexpr int ad_spawn_touchblood = 10137;
constexpr int ad_SpawnMeatSpray = 10138;
constexpr int ad_SUB_Remove = 9731;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adshots_blood_on_s_s_nl {67595}; // "adshots: blood on %s (%s)\n"
constexpr game::StrImm empty {53425}; // ""
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_ai_explosion.qc:23
void ad_SpawnExplosion_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnExplosion_think);
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + self->speed);
}

// ad/ad_ai_explosion.qc:31
void ad_SpawnExplosion (float ad_sprite_type, glm::vec3 ad_org, Str ad_expl_sound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnExplosion);
	float ad_spr_speed = F (77215); // (read before written on a path: the VM's slot)
	int ad_spr_name = I (77213); // (read before written on a path: the VM's slot)
	float ad_spr_count = -1.0f;
	if (ad_sprite_type == qk::ad_EXPLODE_SMALL)
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEEXPLODE)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_SMALL;
			ad_spr_count = 5.0f;
			ad_spr_speed = 0.100000001f;
		}
	}
	else if (ad_sprite_type == qk::ad_EXPLODE_MED)
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEEXPLODE)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_MED;
			ad_spr_count = 13.0f;
			ad_spr_speed = 0.0500000007f;
		}
	}
	else if (ad_sprite_type == qk::ad_EXPLODE_BIG)
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEEXPLODE)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_BIG;
			ad_spr_count = 16.0f;
			ad_spr_speed = 0.0500000007f;
		}
	}
	else if (ad_sprite_type == qk::ad_EXPLODE_PLASMA_SMALL)
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEPLASMA)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_PLASMA_SMALL;
			ad_spr_count = 12.0f;
			ad_spr_speed = 0.0500000007f;
		}
	}
	else if ((ad_sprite_type == qk::ad_EXPLODE_PLASMA_MED) || (ad_sprite_type == qk::ad_EXPLODE_PLASMA_BIG))
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEPLASMABIG)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_PLASMA_BIG;
			ad_spr_count = 12.0f;
			ad_spr_speed = 0.0500000007f;
		}
	}
	else if (ad_sprite_type == qk::ad_EXPLODE_POISON_SMALL)
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEPOISON)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_POISON_SMALL;
			ad_spr_count = 12.0f;
			ad_spr_speed = 0.0500000007f;
		}
	}
	else if ((ad_sprite_type == qk::ad_EXPLODE_POISON_MED) || (ad_sprite_type == qk::ad_EXPLODE_POISON_BIG))
	{
		if (G->ad_ext_dppart != 0.0f)
		{
			bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEPOISONMED)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		else
		{
			ad_spr_name = G->ad_SEXP_POISON_MED;
			ad_spr_count = 12.0f;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_ELECT_SMALL || ad_sprite_type == ad_EXPLODE_ELECT_MED
		}
	}
	else
	{
		if ((ad_sprite_type == qk::ad_EXPLODE_ELECT_SMALL) || (ad_sprite_type == qk::ad_EXPLODE_ELECT_MED) ||
		    (ad_sprite_type == qk::ad_EXPLODE_ELECT_BIG))
		{
			if (G->ad_ext_dppart != 0.0f)
			{
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEPLASMA)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			}
			else
			{
				ad_spr_name = G->ad_SEXP_ELECTRIC;
				ad_spr_count = 4.0f;
				ad_spr_speed = 0.100000001f;
			}
		}
		else if (ad_sprite_type == qk::ad_EXPLODE_ICE_BIG)
		{
			if (G->ad_ext_dppart != 0.0f)
			{
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEPLASMA)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			}
			else
			{
				ad_spr_name = G->ad_SEXP_ICE_BIG;
				ad_spr_count = 9.0f;
				ad_spr_speed = 0.100000001f;
			}
		}
		else if (ad_sprite_type == qk::ad_EXPLODE_BURST_SMOKE)
		{
			if (G->ad_ext_dppart != 0.0f)
			{
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEBSMOKE)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			}
			else
			{
				ad_spr_name = G->ad_SBURST_SMOKE;
				ad_spr_count = 6.0f;
				ad_spr_speed = 0.0500000007f;
			}
		}
		else if (ad_sprite_type == qk::ad_EXPLODE_BURST_FLAME)
		{
			if (G->ad_ext_dppart != 0.0f)
			{
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEBFLAME)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			}
			else
			{
				ad_spr_name = G->ad_SBURST_FLAME;
				ad_spr_count = 6.0f;
				ad_spr_speed = 0.0500000007f;
			}
		}
		else if (ad_sprite_type == qk::ad_EXPLODE_BURST_POISON)
		{
			if (G->ad_ext_dppart != 0.0f)
			{
				bi::pointparticles (bi::particleeffectnum (Str (G->ad_DPP_TEBPOISON)), ad_org, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			}
			else
			{
				ad_spr_name = G->ad_SBURST_POISON;
				ad_spr_count = 6.0f;
				ad_spr_speed = 0.0500000007f;
			}
		}
		else
		{
			return;
		}
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_NONE);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setorigin (G->ad_newmis, ad_org);
	if (ad_spr_count > 0.0f)
	{
		// Setup sprite
		bi::setmodel (G->ad_newmis, Str (ad_spr_name));
		bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// Slightly transparent
		G->ad_newmis.set (&qfields::alpha, 0.850000024f);
		// Additive blending
		G->ad_newmis.set (&qfields::effects, 32.0f);
		// Total frames
		G->ad_newmis.set (&qfields::count, ad_spr_count);
		// Frame speed
		G->ad_newmis.set (&qfields::speed, ad_spr_speed);
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SpawnExplosion_think));
		G->ad_newmis.set (&qfields::nextthink, G->time + E (G->ad_newmis)->speed);
	}
	else
	{
		bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		G->ad_newmis.set (&qfields::nextthink, G->time + 4.0f);
	}
	if (QI (QCPP_SNE (ad_expl_sound, qstr::empty)))
	{
		qc::sound (G->ad_newmis, qk::CHAN_WEAPON, ad_expl_sound, 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_ai_explosion.qc:201
void ad_SpawnProjectileSmoke (glm::vec3 ad_org, float ad_velrnd, float ad_upbase, float ad_uprnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnProjectileSmoke);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SMOKE));
	bi::setorigin (G->ad_newmis, ad_org);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (ad_velrnd > 0.0f)
	{
		QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, ad_velrnd, 1.0f));
		QSETV3 (G->ad_newmis, fld::velocity, 469222, QV (OFS_RETURN));
	}
	else
	{
		G->ad_newmis.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	QSETF (G->ad_newmis, fld::velocity_z, 469230, ad_upbase + (qbi::random () * ad_uprnd));
	G->ad_newmis.set (&qfields::nextthink, (G->time + 1.0f) + (qbi::random () * 3.0f));
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
}

// ad/ad_ai_explosion.qc:218
void ad_SpawnVelocitySmoke (glm::vec3 ad_org, glm::vec3 ad_veldir, float ad_velbase, float ad_velrnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnVelocitySmoke);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_SMOKE));
	bi::setorigin (G->ad_newmis, ad_org);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::velocity, ad_veldir * (ad_velbase + (qbi::random () * ad_velrnd)));
	G->ad_newmis.set (&qfields::nextthink, (G->time + 1.0f) + (qbi::random () * 3.0f));
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
}

// ad/ad_ai_explosion.qc:233
void ad_ProjectileType (Ent ad_source, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ProjectileType);
	if (E (ad_source)->ad_poisonous != 0.0f)
	{
		bi::setmodel (ad_targ, Str (G->ad_MODEL_PROJ_FLESHP));
		ad_targ.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
	}
	else
	{
		if (E (ad_source)->ad_classgroup == qk::ad_CG_ROBOT || E (ad_source)->ad_classgroup == qk::ad_CG_STONE)
		{
			bi::setmodel (ad_targ, Str (G->ad_MODEL_PROJ_SMOKE));
			ad_targ.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_STONE);
		}
		else
		{
			bi::setmodel (ad_targ, Str (G->ad_MODEL_PROJ_FLESH));
			ad_targ.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_BLOOD);
		}
	}
	if (G->ad_ext_dppart != 0.0f)
	{
		qc::ad_DPP_blood_trail (ad_targ);
	}
}

// ad/ad_ai_explosion.qc:256
void ad_SpawnProjectileMeat (Ent ad_source, glm::vec3 ad_org, float ad_velrnd, float ad_upbase, float ad_uprnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnProjectileMeat);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_TEMPGIB);
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	qc::ad_ProjectileType (ad_source, G->ad_newmis);
	bi::setorigin (G->ad_newmis, ad_org);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, ad_velrnd, 1.0f));
	QSETV3 (G->ad_newmis, fld::velocity, 469330, QV (OFS_RETURN));
	QSETF (G->ad_newmis, fld::velocity_z, 469332, ad_upbase);
	(void)qbi::random (); // (drawn for nothing in the original too: a comma for a plus)
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, ad_velrnd, 0.0f));
	QSETV3 (G->ad_newmis, fld::avelocity, 469340, QV (OFS_RETURN));
	G->ad_newmis.set (&qfields::nextthink, (G->time + 1.0f) + (qbi::random () * 3.0f));
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
}

// ad/ad_ai_explosion.qc:277
void ad_SpawnBlood (Ent ad_targ, glm::vec3 ad_org, glm::vec3 ad_vel, float ad_part_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnBlood);
	float ad_part_col;
	float ad_loop_count = 0.0f;
	ad_vel = ad_vel * 0.100000001f;
	if (E (ad_targ)->ad_classgroup == qk::ad_CG_BREAKABLE)
	{
		ad_part_col = E (ad_targ)->ad_bleedcolour;
	}
	else if (E (ad_targ)->ad_poisonous != 0.0f)
	{
		ad_part_col = qk::ad_MON_BCOLOR_GREEN;
	}
	else if (E (ad_targ)->ad_classgroup == qk::ad_CG_ROBOT)
	{
		ad_part_col = qk::ad_MON_BCOLOR_YELLOW;
	}
	else if (E (ad_targ)->ad_bleedcolour > 0.0f)
	{
		ad_part_col = E (ad_targ)->ad_bleedcolour;
	}
	else
	{
		ad_part_col = qk::ad_MON_BCOLOR_RED;
	}
	while (frame.turn () && (ad_loop_count < 4.0f))
	{
		if (ad_loop_count == 2.0f && E (ad_targ)->ad_bleedcolour > 0.0f)
		{
			ad_part_col = E (ad_targ)->ad_bleedcolour;
		}
		bi::particle (ad_org, ad_vel, ad_part_col + qbi::rint (qbi::random () * 7.0f), ad_part_qty);
		ad_loop_count = ad_loop_count + 1.0f;
	}
}

// ad/ad_ai_explosion.qc:313
void ad_spawn_touchblood (Ent ad_source, Ent ad_targ, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_touchblood);
	glm::vec3 ad_org;
	if ((E (ad_targ)->ad_classgroup != qk::ad_CG_BREAKABLE) &&
	    qc::VR_HitNonFlesh (ad_targ, E (ad_source)->origin, E (ad_source)->velocity, qbi::max_ (ad_damage, 1.0f)))
	{
		return;
	}
	G->vr_ad_blood_sent = G->vr_ad_blood_sent + 1.0f;
	if (ad_targ == G->vr_ad_blood_watch)
	{
		G->vr_ad_blood_watched = G->vr_ad_blood_watched + 1.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::bprint (
		    bi::sprintf (qstr::adshots_blood_on_s_s_nl, E (ad_targ)->classname.bits (), E (ad_source)->classname.bits ()));
	}
	bi::makevectors (E (ad_source)->angles);
	glm::vec3 ad_vel = qbi::normalize (E (ad_source)->velocity);
	glm::vec3 v0 = ad_vel + (G->v_up * (qbi::random () - 0.5f));
	ad_vel = qbi::normalize (v0 + (G->v_right * (qbi::random () - 0.5f)));
	ad_vel = ad_vel + (2.0f * G->trace_plane_normal);
	ad_vel = ad_vel * 0.400000006f;
	if (qc::ad_CheckZeroVector (E (ad_source)->ad_meleeoffset) != 0.0f)
	{
		ad_org = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ad_org = qc::ad_attack_vector (E (ad_source)->ad_meleeoffset);
	}
	qc::ad_SpawnBlood (ad_targ, E (ad_source)->origin + ad_org, ad_vel, ad_damage);
}

// ad/ad_ai_explosion.qc:346
void ad_SpawnMeatSpray (Ent ad_source, Ent ad_targ, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnMeatSpray);
	glm::vec3 ad_org;
	bi::makevectors (E (ad_source)->angles);
	if (qc::ad_CheckZeroVector (E (ad_source)->ad_meleeoffset) != 0.0f)
	{
		ad_org = G->v_forward * 16.0f;
	}
	else
	{
		ad_org = qc::ad_attack_vector (E (ad_source)->ad_meleeoffset);
	}
	ad_org = ad_org + E (ad_source)->origin;
	if (E (ad_targ)->ad_bleedcolour != 0.0f)
	{
		qc::ad_SpawnBlood (ad_targ, ad_org, G->v_up * 2.0f, 100.0f);
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_TEMPGIB);
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_TEMPENT);
	G->ad_newmis.set (&qfields::owner, ad_source);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	qc::ad_ProjectileType (ad_targ, G->ad_newmis);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (G->ad_newmis, ad_org);
	float t0 = qc::ad_crandom () * 16.0f;
	G->ad_newmis.set (&qfields::velocity, (t0 * G->v_forward) + (ad_side * G->v_right));
	QSETF (G->ad_newmis, fld::velocity_z, 469515, (E (G->ad_newmis)->velocity.z + 150.0f) + (50.0f * qbi::random ()));
	QSETV (OFS_RETURN, qc::ad_vecrand (100.0f, 200.0f, 0.0f));
	QSETV3 (G->ad_newmis, fld::avelocity, 469521, QV (OFS_RETURN));
	G->ad_newmis.set (&qfields::nextthink, (G->time + 1.0f) + (qbi::random () * 3.0f));
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_ai_explosion[] = {
	// ad/ad_ai_explosion.qc:11
	{fnum::ad_s_explode1, 0, fnum::ad_s_explode2},
	{fnum::ad_s_explode2, 1, fnum::ad_s_explode3},
	{fnum::ad_s_explode3, 2, fnum::ad_s_explode4},
	{fnum::ad_s_explode4, 3, fnum::ad_s_explode5},
	{fnum::ad_s_explode5, 4, fnum::ad_s_explode6},
	{fnum::ad_s_explode6, 5, fnum::ad_SUB_Remove},
};
// clang-format on
extern const game::FrameTable ad_ai_explosion_frames {frames_ad_ai_explosion, (int)Q_COUNTOF (frames_ad_ai_explosion)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
