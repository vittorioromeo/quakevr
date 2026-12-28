// vr_mg3_demodog.cpp -- the game code of QuakeC's vr_mg3_demodog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_dog.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_demodog.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_DemoDog_Available = 8527;
constexpr int MG3_DemoDog_Precache = 8528;
constexpr int MG3_DemoGrenadeExplode = 8529;
constexpr int MG3_DemoGrenadeTouch = 8530;
constexpr int MG3_DemoDog_Grenade = 8531;
constexpr int MG3_DemoDog_Die = 8532;
constexpr int MG3_DemoDog_LeapHit = 8533;
constexpr int monster_demodog = 8534;
constexpr int SUB_Null = 879;
constexpr int s_explode1 = 2849;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_demodog.qc:41
float MG3_DemoDog_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_Available);
	// float() MG3_DemoDog_Available = { return fileexists(MG3_DEMODOG_MDL); };
	return bi::fileexists (Str (G->MG3_DEMODOG_MDL_));
}

// vr_mg3_demodog.qc:44
void MG3_DemoDog_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_Precache);
	// precache_model(MG3_DEMODOG_MDL);
	bi::precache_model (Str (G->MG3_DEMODOG_MDL_));
	bi::precache_model (qstr::progs_grenade_mdl);
	bi::precache_model (qstr::progs_gib3_mdl);
	bi::precache_sound (qstr::weapons_grenade_wav);
	bi::precache_sound (qstr::weapons_bounce_wav);
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	bi::precache_sound (qstr::player_udeath_wav);
}

// vr_mg3_demodog.qc:55
void MG3_DemoGrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoGrenadeExplode);
	G->vr_mg3_demo_blasts = G->vr_mg3_demo_blasts + 1.0f;
	if (G->vr_mg3_demo_watch)
	{
		G->vr_mg3_demo_nearest = qbi::min_ (G->vr_mg3_demo_nearest,
		                                    qbi::vlen (E (G->vr_mg3_demo_watch)->origin - E (G->self)->origin));
	}
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->world);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_r_exp3_wav, 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	bi::setmodel (G->self, qstr::progs_s_explod_spr);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::playFrame (game::Fn (fnum::s_explode1));
}

// vr_mg3_demodog.qc:74
void MG3_DemoGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoGrenadeTouch);
	if (G->other == E (G->self)->owner)
	{
		// don't explode on owner
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		qc::MG3_DemoGrenadeExplode ();
		return;
	}
	qc::sound (G->self, qk::CHAN_VOICE, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// vr_mg3_demodog.qc:95
void MG3_DemoDog_Grenade (Ent self, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_Grenade);
	glm::vec3 v;
	v.x = 100.0f * qc::crandom ();
	v.y = 100.0f * qc::crandom ();
	v.z = 200.0f + (100.0f * qbi::random ());
	v = v * 1.5f;
	if (xUp != 0.0f)
	{
		v.x = 0.0f;
		v.y = 0.0f;
	}
	bi::makevectors (self->angles);
	v = v + (G->v_forward * 100.0f);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_grenade_wav, 1.0f, qk::ATTN_NORM);
	int g_ = bi::spawn ().ofs ();
	Ent (g_).set (&qfields::owner, self);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (g_).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (g_).set (&qfields::classname, qstr::grenade);
	Ent (g_).set (&qfields::dmg, 60.0f);
	Ent (g_).set (&qfields::velocity, v);
	Ent (g_).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (g_).set (&qfields::angles, bi::vectoangles (E (g_)->velocity));
	Ent (g_).set (&qfields::touch, game::Fn (fnum::MG3_DemoGrenadeTouch));
	float fuse = 2.5f + (0.25f * qc::crandom ());
	Ent (g_).set (&qfields::nextthink, G->time + fuse);
	Ent (g_).set (&qfields::think, game::Fn (fnum::MG3_DemoGrenadeExplode));
	bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (g_), self->origin);
	// (a physics object you can catch: vr_grenade_catch)
	qc::VR_Grenade_Make (Ent (g_), game::Fn (fnum::MG3_DemoGrenadeExplode), fuse, 0.0f);
	G->vr_mg3_demo_grenades = G->vr_mg3_demo_grenades + 1.0f;
}

// vr_mg3_demodog.qc:131
void MG3_DemoDog_Die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_Die);
	qc::MG3_DemoDog_Grenade (self, 0.0f);
	qc::MG3_DemoDog_Grenade (self, 0.0f);
	qc::MG3_DemoDog_Grenade (self, 0.0f);
	if (G->skill > 2.0f && qbi::random () > 0.699999988f)
	{
		qc::MG3_DemoDog_Grenade (self, 1.0f);
	}
	qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
	if (self->vr_headless || self->vr_limbcut)
	{
		// (its ragdoll, headless or a limb short: vr_decap.qc)
		qc::VR_Decap_ZombieDie (self);
		return;
	}
	// (upstream: always gibbed, its pieces thrown as hard)
	self.set (&qfields::health, qbi::min_ (self->health, -50.0f));
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	qc::ThrowHead (self, qstr::progs_h_dog_mdl, self->health);
}

// vr_mg3_demodog.qc:155
float MG3_DemoDog_LeapHit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_LeapHit);
	if (((E (G->self)->vr_mg3_mon != qk::MG3_MON_DEMODOG) || !(float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)) ||
	    E (G->self)->health <= 0.0f)
	{
		return 0.0f;
	}
	qc::T_Damage (G->self, G->other, G->other, 200.0f);
	return 1.0f;
}

/*QUAKED monster_demodog (1 0 0) (-32 -32 -24) (32 32 40) Ambush
Dawn of the Machine: the demo dog. 25 health; a rottweiler with a bomb pack: its leap onto you kills it, and however it
dies three grenades spill (60 each, 2.5 s). Needs the Dawn of the Machine data (its model is read from it in place),
else it is not there.
*/
// vr_mg3_demodog.qc:170
void monster_demodog (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_demodog);
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_DemoDog_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::MG3_DemoDog_Precache ();
	self.set (&qfields::vr_mg3_mon, qk::MG3_MON_DEMODOG);
	self.set (&qfields::classname, qstr::monster_dog);
	qc::monster_dog (self);
	if (QI (QCPP_SNE (self->model, qstr::empty)))
	{
		// setmodel(self, MG3_DEMODOG_MDL);
		bi::setmodel (self, Str (G->MG3_DEMODOG_MDL_));
		// (monster_dog's)
		bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 16.0f));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
