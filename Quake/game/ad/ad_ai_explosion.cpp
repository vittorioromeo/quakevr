// ad_ai_explosion.cpp -- the game code of QuakeC's ad/ad_ai_explosion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_ai_explosion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int avelocity = 22;
} // namespace fld
namespace qb
{
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int particle = 42;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int makevectors = 2;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_ai_explosion.qc:11
void ad_s_explode1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_explode1, 2);
	// void() ad_s_explode1 = [0, ad_s_explode2] {};
	QCPP_STATE(0.0f, G->ad_s_explode2);
}

// ad/ad_ai_explosion.qc:12
void ad_s_explode2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_explode2, 2);
	// void() ad_s_explode2 = [1, ad_s_explode3] {};
	QCPP_STATE(1.0f, G->ad_s_explode3);
}

// ad/ad_ai_explosion.qc:13
void ad_s_explode3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_explode3, 2);
	// void() ad_s_explode3 = [2, ad_s_explode4] {};
	QCPP_STATE(2.0f, G->ad_s_explode4);
}

// ad/ad_ai_explosion.qc:14
void ad_s_explode4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_explode4, 2);
	// void() ad_s_explode4 = [3, ad_s_explode5] {};
	QCPP_STATE(3.0f, G->ad_s_explode5);
}

// ad/ad_ai_explosion.qc:15
void ad_s_explode5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_explode5, 2);
	// void() ad_s_explode5 = [4, ad_s_explode6] {};
	QCPP_STATE(4.0f, G->ad_s_explode6);
}

// ad/ad_ai_explosion.qc:16
void ad_s_explode6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_s_explode6, 2);
	// void() ad_s_explode6 = [5, ad_SUB_Remove] {};
	QCPP_STATE(5.0f, G->ad_SUB_Remove);
}

// ad/ad_ai_explosion.qc:23
void ad_SpawnExplosion_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnExplosion_think, 8);
	const Ent self = game::self ();
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove();
		// };
		return;
	}
	// else self.nextthink = time + self.speed;
	self.set (&qfields::nextthink, G->time + self->speed);
	// };
}

// ad/ad_ai_explosion.qc:31
void ad_SpawnExplosion (float ad_sprite_type, glm::vec3 ad_org, int ad_expl_sound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnExplosion, 3);
	float ad_spr_speed = F(77215); // (read before written on a path: the VM's slot)
	float ad_spr_count, t0;
	int ad_spr_name = I(77213); // (read before written on a path: the VM's slot)
	// ad_spr_count = -1;
	ad_spr_count = -1.0f;
	// if (ad_sprite_type == ad_EXPLODE_SMALL) {
	if (ad_sprite_type == G->TRUE_)
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEEXPLODE), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEEXPLODE), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_SMALL;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_SMALL;
			// ad_spr_count = 5;
			ad_spr_count = 5.0f;
			// ad_spr_speed = 0.1;
			ad_spr_speed = 0.100000001f;
			// else if (ad_sprite_type == ad_EXPLODE_MED) {
		}
	}
	else if (ad_sprite_type == G->VR_ATT_DAGGER_)
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEEXPLODE), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEEXPLODE), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_MED;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_MED;
			// ad_spr_count = 13;
			ad_spr_count = 13.0f;
			// ad_spr_speed = 0.05;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_BIG) {
		}
	}
	else if (ad_sprite_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEEXPLODE), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEEXPLODE), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_BIG;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_BIG;
			// ad_spr_count = 16;
			ad_spr_count = 16.0f;
			// ad_spr_speed = 0.05;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_PLASMA_SMALL) {
		}
	}
	else if (ad_sprite_type == G->IID_WETSUIT_)
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEPLASMA), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEPLASMA), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_PLASMA_SMALL;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_PLASMA_SMALL;
			// ad_spr_count = 12;
			ad_spr_count = 12.0f;
			// ad_spr_speed = 0.05;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_PLASMA_MED || ad_sprite_type == ad_EXPLODE_PLASMA_BIG) {
		}
	}
	else if ((ad_sprite_type == G->IID_EMPATHY_SHIELDS_) || (ad_sprite_type == G->IID_HORN_OF_CONJURING_))
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEPLASMABIG), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEPLASMABIG), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_PLASMA_BIG;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_PLASMA_BIG;
			// ad_spr_count = 12;
			ad_spr_count = 12.0f;
			// ad_spr_speed = 0.05;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_POISON_SMALL) {
		}
	}
	else if (ad_sprite_type == G->MGP_POISE_)
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEPOISON), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEPOISON), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_POISON_SMALL;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_POISON_SMALL;
			// ad_spr_count = 12;
			ad_spr_count = 12.0f;
			// ad_spr_speed = 0.05;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_POISON_MED || ad_sprite_type == ad_EXPLODE_POISON_BIG) {
		}
	}
	else if ((ad_sprite_type == G->VR_GUARD_NEAR_) || (ad_sprite_type == G->SVC_TEMPENTITY_))
	{
		// if (ad_ext_dppart)
		if (G->ad_ext_dppart != 0.0f)
		{
			// pointparticles(particleeffectnum(ad_DPP_TEPOISONMED), ad_org, '0 0 0', 1);
			QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEPOISONMED), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// else {
			// ad_spr_name = ad_SEXP_POISON_MED;
		}
		else
		{
			ad_spr_name = G->ad_SEXP_POISON_MED;
			// ad_spr_count = 12;
			ad_spr_count = 12.0f;
			// ad_spr_speed = 0.05;
			ad_spr_speed = 0.0500000007f;
			// else if (ad_sprite_type == ad_EXPLODE_ELECT_SMALL || ad_sprite_type == ad_EXPLODE_ELECT_MED
		}
	}
	else
	{
		t0 = (ad_sprite_type == G->IID_LAVA_SUPER_NAILGUN_) || (ad_sprite_type == G->FL_MONSTER_);
		// || ad_sprite_type == ad_EXPLODE_ELECT_BIG) {
		if (t0 || (ad_sprite_type == G->IID_MULTI_ROCKET_))
		{
			// if (ad_ext_dppart)
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_TEPLASMA), ad_org, '0 0 0', 1);
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEPLASMA), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				// else {
				// ad_spr_name = ad_SEXP_ELECTRIC;
			}
			else
			{
				ad_spr_name = G->ad_SEXP_ELECTRIC;
				// ad_spr_count = 4;
				ad_spr_count = 4.0f;
				// ad_spr_speed = 0.1;
				ad_spr_speed = 0.100000001f;
				// else if (ad_sprite_type == ad_EXPLODE_ICE_BIG) {
			}
		}
		else if (ad_sprite_type == G->IID_MULTI_ROCKETS_)
		{
			// if (ad_ext_dppart)
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_TEPLASMA), ad_org, '0 0 0', 1);
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEPLASMA), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				// else {
				// ad_spr_name = ad_SEXP_ICE_BIG;
			}
			else
			{
				ad_spr_name = G->ad_SEXP_ICE_BIG;
				// ad_spr_count = 9;
				ad_spr_count = 9.0f;
				// ad_spr_speed = 0.1;
				ad_spr_speed = 0.100000001f;
				// else if (ad_sprite_type == ad_EXPLODE_BURST_SMOKE) {
			}
		}
		else if (ad_sprite_type == G->IID_EARTHQUAKE_)
		{
			// if (ad_ext_dppart)
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_TEBSMOKE), ad_org, '0 0 0', 1);
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEBSMOKE), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				// else {
				// ad_spr_name = ad_SBURST_SMOKE;
			}
			else
			{
				ad_spr_name = G->ad_SBURST_SMOKE;
				// ad_spr_count = 6;
				ad_spr_count = 6.0f;
				// ad_spr_speed = 0.05;
				ad_spr_speed = 0.0500000007f;
				// else if (ad_sprite_type == ad_EXPLODE_BURST_FLAME) {
			}
		}
		else if (ad_sprite_type == G->IID_V_SPHERE_)
		{
			// if (ad_ext_dppart)
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_TEBFLAME), ad_org, '0 0 0', 1);
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEBFLAME), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				// else {
				// ad_spr_name = ad_SBURST_FLAME;
			}
			else
			{
				ad_spr_name = G->ad_SBURST_FLAME;
				// ad_spr_count = 6;
				ad_spr_count = 6.0f;
				// ad_spr_speed = 0.05;
				ad_spr_speed = 0.0500000007f;
				// else if (ad_sprite_type == ad_EXPLODE_BURST_POISON) {
			}
		}
		else if (ad_sprite_type == G->QVR_DECAL_MELEEMARK_)
		{
			// if (ad_ext_dppart)
			if (G->ad_ext_dppart != 0.0f)
			{
				// pointparticles(particleeffectnum(ad_DPP_TEBPOISON), ad_org, '0 0 0', 1);
				QBUILTIN(qb::pointparticles, QBUILTINF(qb::particleeffectnum, G->ad_DPP_TEBPOISON), ad_org, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
				// else {
				// ad_spr_name = ad_SBURST_POISON;
			}
			else
			{
				ad_spr_name = G->ad_SBURST_POISON;
				// ad_spr_count = 6;
				ad_spr_count = 6.0f;
				// ad_spr_speed = 0.05;
				ad_spr_speed = 0.0500000007f;
				// else return;
			}
		}
		else
		{
			return;
			// ad_newmis = spawn();
		}
	}
	G->ad_newmis = Ent (QBUILTINI(qb::spawn));
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	Ent (G->ad_newmis).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_newmis.movetype = ad_MOVETYPE_NONE;
	Ent (G->ad_newmis).set (&qfields::movetype, 0.0f);
	// ad_newmis.solid = ad_SOLID_NOT;
	Ent (G->ad_newmis).set (&qfields::solid, 0.0f);
	// setorigin(ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// if (ad_spr_count > 0) {
	if (ad_spr_count > 0.0f)
	{
		// setmodel(ad_newmis, ad_spr_name); // Setup sprite
		QBUILTIN(qb::setmodel, G->ad_newmis, ad_spr_name);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_newmis.alpha = 0.85;  // Slightly transparent
		Ent (G->ad_newmis).set (&qfields::alpha, 0.850000024f);
		// ad_newmis.effects = 32;  // Additive blending
		Ent (G->ad_newmis).set (&qfields::effects, 32.0f);
		// ad_newmis.count = ad_spr_count; // Total frames
		Ent (G->ad_newmis).set (&qfields::count, ad_spr_count);
		// ad_newmis.speed = ad_spr_speed; // Frame speed
		Ent (G->ad_newmis).set (&qfields::speed, ad_spr_speed);
		// ad_newmis.think = ad_SpawnExplosion_think;
		Ent (G->ad_newmis).set (&qfields::think, G->ad_SpawnExplosion_think);
		// ad_newmis.nextthink = time + ad_newmis.speed;
		Ent (G->ad_newmis).set (&qfields::nextthink, G->time + E(G->ad_newmis)->speed);
		// else {
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	}
	else
	{
		QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_newmis.think = ad_SUB_Remove;
		Ent (G->ad_newmis).set (&qfields::think, G->ad_SUB_Remove);
		// ad_newmis.nextthink = time + 4;
		Ent (G->ad_newmis).set (&qfields::nextthink, G->time + 4.0f);
		// if (ad_expl_sound != "") {
	}
	if (QI(QCPP_SNE(ad_expl_sound, QSTR(53425, ""))))
	{
		// sound(ad_newmis, ad_CHAN_WEAPON, ad_expl_sound, 1, ad_ATTN_NORM);
		qc::sound(G->ad_newmis.ofs (), G->TRUE_, ad_expl_sound, 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_ai_explosion.qc:201
void ad_SpawnProjectileSmoke (glm::vec3 ad_org, float ad_velrnd, float ad_upbase, float ad_uprnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnProjectileSmoke, 1);
	int t0, t1;
	// ad_newmis = spawn();
	G->ad_newmis = Ent (QBUILTINI(qb::spawn));
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	Ent (G->ad_newmis).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_newmis.movetype = ad_MOVETYPE_TOSS;
	Ent (G->ad_newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_newmis.solid = ad_SOLID_NOT;
	Ent (G->ad_newmis).set (&qfields::solid, 0.0f);
	// setmodel(ad_newmis, ad_MODEL_PROJ_SMOKE);
	QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SMOKE);
	// setorigin(ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_velrnd > 0) ad_newmis.velocity = ad_vecrand(0,ad_velrnd,ad_TRUE);
	if (ad_velrnd > 0.0f)
	{
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, ad_velrnd, G->TRUE_));
		QSETV3(G->ad_newmis, fld::velocity, 469222, QV(OFS_RETURN));
		// else ad_newmis.velocity = '0 0 0';
	}
	else
	{
		Ent (G->ad_newmis).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_newmis.velocity_z = ad_upbase + random()*ad_uprnd;
	}
	t0 = QI(qbi::random() * ad_uprnd);
	QSETF(G->ad_newmis, fld::velocity_z, 469230, ad_upbase + QF(t0));
	// ad_newmis.nextthink = time + 1 + random()*3;
	t0 = QI(G->time + 1.0f);
	t1 = QI(qbi::random() * 3.0f);
	t0 = QI(QF(t0) + QF(t1));
	Ent (G->ad_newmis).set (&qfields::nextthink, QF(t0));
	// ad_newmis.think = ad_SUB_Remove;
	Ent (G->ad_newmis).set (&qfields::think, G->ad_SUB_Remove);
	// };
}

// ad/ad_ai_explosion.qc:218
void ad_SpawnVelocitySmoke (glm::vec3 ad_org, glm::vec3 ad_veldir, float ad_velbase, float ad_velrnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnVelocitySmoke, 1);
	float t1;
	int t0;
	glm::vec3 v0;
	// ad_newmis = spawn();
	G->ad_newmis = Ent (QBUILTINI(qb::spawn));
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	Ent (G->ad_newmis).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_newmis.movetype = ad_MOVETYPE_TOSS;
	Ent (G->ad_newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// ad_newmis.solid = ad_SOLID_NOT;
	Ent (G->ad_newmis).set (&qfields::solid, 0.0f);
	// setmodel(ad_newmis, ad_MODEL_PROJ_SMOKE);
	QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SMOKE);
	// setorigin(ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.velocity = ad_veldir * (ad_velbase + (random()*ad_velrnd));
	t0 = QI(qbi::random() * ad_velrnd);
	v0 = ad_veldir * (ad_velbase + QF(t0));
	Ent (G->ad_newmis).set (&qfields::velocity, v0);
	// ad_newmis.nextthink = time + 1 + random()*3;
	t0 = QI(G->time + 1.0f);
	t1 = qbi::random() * 3.0f;
	t0 = QI(QF(t0) + t1);
	Ent (G->ad_newmis).set (&qfields::nextthink, QF(t0));
	// ad_newmis.think = ad_SUB_Remove;
	Ent (G->ad_newmis).set (&qfields::think, G->ad_SUB_Remove);
	// };
}

// ad/ad_ai_explosion.qc:233
void ad_ProjectileType (int ad_source, int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ProjectileType, 3);
	// if (ad_source.ad_poisonous) {
	if (E(ad_source)->ad_poisonous != 0.0f)
	{
		// setmodel (ad_targ, ad_MODEL_PROJ_FLESHP);
		QBUILTIN(qb::setmodel, ad_targ, G->ad_MODEL_PROJ_FLESHP);
		// ad_targ.ad_gibtype = ad_GIBTYPE_POISON;
		Ent (ad_targ).set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// else if (ad_source.ad_classgroup == ad_CG_ROBOT || ad_source.ad_classgroup == ad_CG_STONE) {
	}
	else
	{
		if (E(ad_source)->ad_classgroup == G->ad_CG_ROBOT || E(ad_source)->ad_classgroup == G->ad_CG_STONE)
		{
			// setmodel (ad_targ, ad_MODEL_PROJ_SMOKE);
			QBUILTIN(qb::setmodel, ad_targ, G->ad_MODEL_PROJ_SMOKE);
			// ad_targ.ad_gibtype = ad_GIBTYPE_STONE;
			Ent (ad_targ).set (&qfields::ad_gibtype, G->TRUE_);
			// else {
			// setmodel (ad_targ, ad_MODEL_PROJ_FLESH);
		}
		else
		{
			QBUILTIN(qb::setmodel, ad_targ, G->ad_MODEL_PROJ_FLESH);
			// ad_targ.ad_gibtype = ad_GIBTYPE_BLOOD;
			Ent (ad_targ).set (&qfields::ad_gibtype, 0.0f);
			// if (ad_ext_dppart) ad_DPP_blood_trail(ad_targ);
		}
	}
	if (G->ad_ext_dppart != 0.0f)
	{
		qc::ad_DPP_blood_trail(ad_targ);
	}
	// };
}

// ad/ad_ai_explosion.qc:256
void ad_SpawnProjectileMeat (int ad_source, glm::vec3 ad_org, float ad_velrnd, float ad_upbase, float ad_uprnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnProjectileMeat, 1);
	float t1;
	int t0;
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (QBUILTINI(qb::spawn));
	// ad_newmis.ad_classtype = ad_CT_TEMPGIB;
	Ent (G->ad_newmis).set (&qfields::ad_classtype, G->VR_SHOVE_FRICTION_);
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	Ent (G->ad_newmis).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
	Ent (G->ad_newmis).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// ad_newmis.solid = ad_SOLID_NOT;
	Ent (G->ad_newmis).set (&qfields::solid, 0.0f);
	// ad_ProjectileType(ad_source, ad_newmis);
	qc::ad_ProjectileType(ad_source, G->ad_newmis.ofs ());
	// setorigin (ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.velocity = ad_vecrand(0,ad_velrnd,ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, ad_velrnd, G->TRUE_));
	QSETV3(G->ad_newmis, fld::velocity, 469330, QV(OFS_RETURN));
	// ad_newmis.velocity_z = ad_upbase, random()*ad_uprnd;
	QSETF(G->ad_newmis, fld::velocity_z, 469332, ad_upbase);
	t0 = QI(qbi::random() * ad_uprnd);
	// ad_newmis.avelocity = ad_vecrand(100,ad_velrnd,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, ad_velrnd, G->cVR_OffHand));
	QSETV3(G->ad_newmis, fld::avelocity, 469340, QV(OFS_RETURN));
	// ad_newmis.nextthink = time + 1 + random()*3;
	t0 = QI(G->time + 1.0f);
	t1 = qbi::random() * 3.0f;
	t0 = QI(QF(t0) + t1);
	Ent (G->ad_newmis).set (&qfields::nextthink, QF(t0));
	// ad_newmis.think = ad_SUB_Remove;
	Ent (G->ad_newmis).set (&qfields::think, G->ad_SUB_Remove);
	// };
}

// ad/ad_ai_explosion.qc:277
void ad_SpawnBlood (int ad_targ, glm::vec3 ad_org, glm::vec3 ad_vel, float ad_part_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnBlood, 5);
	float ad_loop_count, ad_part_col, t0;
	// ad_loop_count = 0;
	ad_loop_count = 0.0f;
	// ad_vel = ad_vel * 0.1;
	ad_vel = ad_vel * 0.100000001f;
	// if (ad_targ.ad_classgroup == ad_CG_BREAKABLE) ad_part_col = ad_targ.ad_bleedcolour;
	if (E(ad_targ)->ad_classgroup == G->ad_CG_BREAKABLE)
	{
		ad_part_col = E(ad_targ)->ad_bleedcolour;
		// else {
		// if (ad_targ.ad_poisonous) ad_part_col = ad_MON_BCOLOR_GREEN;
	}
	else if (E(ad_targ)->ad_poisonous != 0.0f)
	{
		ad_part_col = G->VR_DUMMY_TYPES_;
		// else if (ad_targ.ad_classgroup == ad_CG_ROBOT) ad_part_col = ad_MON_BCOLOR_YELLOW;
	}
	else if (E(ad_targ)->ad_classgroup == G->ad_CG_ROBOT)
	{
		ad_part_col = G->QVR_WPNFLAG_SSG_SPENT_;
		// else if (ad_targ.ad_bleedcolour > 0) ad_part_col = ad_targ.ad_bleedcolour;
	}
	else if (E(ad_targ)->ad_bleedcolour > 0.0f)
	{
		ad_part_col = E(ad_targ)->ad_bleedcolour;
		// else ad_part_col = ad_MON_BCOLOR_RED;
	}
	else
	{
		ad_part_col = G->ad_MON_BCOLOR_RED;
		// while(ad_loop_count < 4) {
	}
	for (;;)
	{
		frame.loop (2);
		if (!(ad_loop_count < 4.0f)) break;
		// if (ad_loop_count == 2 && ad_targ.ad_bleedcolour > 0) ad_part_col = ad_targ.ad_bleedcolour;
		if (ad_loop_count == 2.0f && E(ad_targ)->ad_bleedcolour > 0.0f)
		{
			ad_part_col = E(ad_targ)->ad_bleedcolour;
		}
		// particle (ad_org, ad_vel, ad_part_col + rint(random()*7), ad_part_qty);
		t0 = ad_part_col + qbi::rint(qbi::random() * 7.0f);
		QBUILTIN(qb::particle, ad_org, ad_vel, t0, ad_part_qty);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
}

// ad/ad_ai_explosion.qc:313
void ad_spawn_touchblood (int ad_source, int ad_targ, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_spawn_touchblood, 3);
	float t0;
	glm::vec3 ad_org, ad_vel, v0;
	// if (ad_targ.ad_classgroup != ad_CG_BREAKABLE &&
	t0 = E(ad_targ)->ad_classgroup != G->ad_CG_BREAKABLE;
	if (QI(t0))
	{
		// VR_HitNonFlesh(ad_targ, ad_source.origin, ad_source.velocity, max(ad_damage, 1))) return;
		F(OFS_RETURN) = qbi::max_(ad_damage, 1.0f);
		F(OFS_RETURN) = qc::VR_HitNonFlesh(ad_targ, E(ad_source)->origin, E(ad_source)->velocity, F(OFS_RETURN));
	}
	if (t0 && F(OFS_RETURN))
	{
		return;
	}
	// vr_ad_blood_sent++;
	G->vr_ad_blood_sent = G->vr_ad_blood_sent + 1.0f;
	// if (ad_targ == vr_ad_blood_watch) vr_ad_blood_watched++;
	if (ad_targ == G->vr_ad_blood_watch.ofs ())
	{
		G->vr_ad_blood_watched = G->vr_ad_blood_watched + 1.0f;
	}
	// if (cvar_hget(cvarh_vr_debug_shots)) bprint(sprintf("adshots: blood on %s (%s)\n", ad_targ.classname, ad_source.classname));
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(67595, "adshots: blood on %s (%s)\n"), E(ad_targ)->classname.bits (), E(ad_source)->classname.bits ()));
	}
	// makevectors(ad_source.angles);
	QBUILTIN(qb::makevectors, E(ad_source)->angles);
	// ad_vel = normalize (ad_source.velocity);
	ad_vel = qbi::normalize(E(ad_source)->velocity);
	// ad_vel = normalize(ad_vel + v_up*(random()- 0.5) + v_right*(random()- 0.5));
	t0 = qbi::random() - 0.5f;
	v0 = ad_vel + (G->v_up * t0);
	t0 = qbi::random() - 0.5f;
	ad_vel = qbi::normalize(v0 + (G->v_right * t0));
	// ad_vel = ad_vel + 2*trace_plane_normal;
	ad_vel = ad_vel + (2.0f * G->trace_plane_normal);
	// ad_vel = ad_vel * 0.4;
	ad_vel = ad_vel * 0.400000006f;
	// if (ad_CheckZeroVector(ad_source.ad_meleeoffset)) ad_org = '0 0 0';
	t0 = qc::ad_CheckZeroVector(E(ad_source)->ad_meleeoffset) != 0.0f;
	if (QI(t0))
	{
		ad_org = glm::vec3(0.0f, 0.0f, 0.0f);
		// else ad_org = ad_attack_vector(ad_source.ad_meleeoffset);
	}
	else
	{
		ad_org = qc::ad_attack_vector(E(ad_source)->ad_meleeoffset);
		// ad_SpawnBlood (ad_targ, ad_source.origin + ad_org, ad_vel, ad_damage);
	}
	qc::ad_SpawnBlood(ad_targ, E(ad_source)->origin + ad_org, ad_vel, ad_damage);
	// };
}

// ad/ad_ai_explosion.qc:346
void ad_SpawnMeatSpray (int ad_source, int ad_targ, float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpawnMeatSpray, 2);
	float t0, t1;
	glm::vec3 ad_org, v0;
	// makevectors(ad_source.angles);
	QBUILTIN(qb::makevectors, E(ad_source)->angles);
	// if (ad_CheckZeroVector(ad_source.ad_meleeoffset)) ad_org = v_forward * 16;
	t0 = qc::ad_CheckZeroVector(E(ad_source)->ad_meleeoffset) != 0.0f;
	if (QI(t0))
	{
		ad_org = G->v_forward * 16.0f;
		// else ad_org = ad_attack_vector(ad_source.ad_meleeoffset);
	}
	else
	{
		ad_org = qc::ad_attack_vector(E(ad_source)->ad_meleeoffset);
		// ad_org = ad_org + ad_source.origin;
	}
	ad_org = ad_org + E(ad_source)->origin;
	// if (ad_targ.ad_bleedcolour) ad_SpawnBlood(ad_targ, ad_org, v_up*2, 100);
	if (E(ad_targ)->ad_bleedcolour != 0.0f)
	{
		qc::ad_SpawnBlood(ad_targ, ad_org, G->v_up * 2.0f, 100.0f);
		// };
		return;
	}
	// ad_newmis = spawn ();
	G->ad_newmis = Ent (QBUILTINI(qb::spawn));
	// ad_newmis.ad_classtype = ad_CT_TEMPGIB;
	Ent (G->ad_newmis).set (&qfields::ad_classtype, G->VR_SHOVE_FRICTION_);
	// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
	Ent (G->ad_newmis).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
	// ad_newmis.owner = ad_source;
	Ent (G->ad_newmis).set (&qfields::owner, Ent (ad_source));
	// ad_newmis.movetype = ad_MOVETYPE_BOUNCE;
	Ent (G->ad_newmis).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// ad_newmis.solid = ad_SOLID_NOT;
	Ent (G->ad_newmis).set (&qfields::solid, 0.0f);
	// ad_ProjectileType(ad_targ, ad_newmis);
	qc::ad_ProjectileType(ad_targ, G->ad_newmis.ofs ());
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin (ad_newmis, ad_org);
	QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
	// ad_newmis.velocity = ((ad_crandom()*16) * v_forward) + (ad_side * v_right);
	t0 = qc::ad_crandom() * 16.0f;
	v0 = (t0 * G->v_forward) + (ad_side * G->v_right);
	Ent (G->ad_newmis).set (&qfields::velocity, v0);
	// ad_newmis.velocity_z = ad_newmis.velocity_z + 150 + 50*random();
	t0 = E(G->ad_newmis)->velocity.z + 150.0f;
	t1 = 50.0f * qbi::random();
	t0 = t0 + t1;
	QSETF(G->ad_newmis, fld::velocity_z, 469515, t0);
	// ad_newmis.avelocity = ad_vecrand(100,200,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand));
	QSETV3(G->ad_newmis, fld::avelocity, 469521, QV(OFS_RETURN));
	// ad_newmis.nextthink = time + 1 + random()*3;
	t0 = G->time + 1.0f;
	t1 = qbi::random() * 3.0f;
	t0 = t0 + t1;
	Ent (G->ad_newmis).set (&qfields::nextthink, t0);
	// ad_newmis.think = ad_SUB_Remove;
	Ent (G->ad_newmis).set (&qfields::think, G->ad_SUB_Remove);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_s_explode1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_explode1 ();
	QCPP_DONEG();
}
void ad_s_explode2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_explode2 ();
	QCPP_DONEG();
}
void ad_s_explode3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_explode3 ();
	QCPP_DONEG();
}
void ad_s_explode4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_explode4 ();
	QCPP_DONEG();
}
void ad_s_explode5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_explode5 ();
	QCPP_DONEG();
}
void ad_s_explode6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_s_explode6 ();
	QCPP_DONEG();
}
void ad_SpawnExplosion_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnExplosion_think ();
	QCPP_DONEG();
}
void ad_SpawnExplosion ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnExplosion (F(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void ad_SpawnProjectileSmoke ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnProjectileSmoke (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_SpawnVelocitySmoke ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnVelocitySmoke (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_ProjectileType ()
{
	float *const qg = qcvm->globals;
	qc::ad_ProjectileType (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_SpawnProjectileMeat ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnProjectileMeat (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void ad_SpawnBlood ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnBlood (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void ad_spawn_touchblood ()
{
	float *const qg = qcvm->globals;
	qc::ad_spawn_touchblood (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_SpawnMeatSpray ()
{
	float *const qg = qcvm->globals;
	qc::ad_SpawnMeatSpray (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
} // namespace qct
