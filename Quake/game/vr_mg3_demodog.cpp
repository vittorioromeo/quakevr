// vr_mg3_demodog.cpp -- the game code of QuakeC's vr_mg3_demodog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int MG3_DemoDog_Available = 8527;
constexpr int MG3_DemoDog_Precache = 8528;
constexpr int MG3_DemoGrenadeExplode = 8529;
constexpr int MG3_DemoGrenadeTouch = 8530;
constexpr int MG3_DemoDog_Grenade = 8531;
constexpr int MG3_DemoDog_Die = 8532;
constexpr int MG3_DemoDog_LeapHit = 8533;
constexpr int monster_demodog = 8534;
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
	// precache_model("progs/grenade.mdl");
	bi::precache_model (qstr::progs_grenade_mdl);
	// precache_model("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_sound("weapons/grenade.wav");
	bi::precache_sound (qstr::weapons_grenade_wav);
	// precache_sound("weapons/bounce.wav");
	bi::precache_sound (qstr::weapons_bounce_wav);
	// precache_sound("weapons/r_exp3.wav");
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	// precache_sound("player/udeath.wav");
	bi::precache_sound (qstr::player_udeath_wav);
	// };
}

// vr_mg3_demodog.qc:55
void MG3_DemoGrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoGrenadeExplode);
	// vr_mg3_demo_blasts = vr_mg3_demo_blasts + 1;
	G->vr_mg3_demo_blasts = G->vr_mg3_demo_blasts + 1.0f;
	// if(vr_mg3_demo_watch)
	if (G->vr_mg3_demo_watch)
	{
		// vr_mg3_demo_nearest = min(vr_mg3_demo_nearest, vlen(vr_mg3_demo_watch.origin - self.origin));
		G->vr_mg3_demo_nearest = qbi::min_ (G->vr_mg3_demo_nearest,
		                                    qbi::vlen (E (G->vr_mg3_demo_watch)->origin - E (G->self)->origin));
	}
	// T_RadiusDamage(self, self.owner, self.dmg, world);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, G->world);
	// sound(self, CHAN_VOICE, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_r_exp3_wav, 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	bi::setmodel (G->self, qstr::progs_s_explod_spr);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	game::playFrame (G->s_explode1);
	// };
}

// vr_mg3_demodog.qc:74
void MG3_DemoGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoGrenadeTouch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return; // don't explode on owner
		return;
	}
	// if(other.takedamage == DAMAGE_AIM)
	if (E (G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// MG3_DemoGrenadeExplode();
		qc::MG3_DemoGrenadeExplode ();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "weapons/bounce.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::weapons_bounce_wav, 1.0f, G->TRUE_);
	// if(self.velocity == '0 0 0')
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// vr_mg3_demodog.qc:95
void MG3_DemoDog_Grenade (Ent self, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_Grenade);
	float fuse, t3;
	int g_;
	glm::vec3 v;
	// v_x = 100 * crandom();
	v.x = 100.0f * qc::crandom ();
	// v_y = 100 * crandom();
	v.y = 100.0f * qc::crandom ();
	// v_z = 200 + 100 * random();
	t3 = 100.0f * qbi::random ();
	v.z = 200.0f + t3;
	// v = v * 1.5;
	v = v * 1.5f;
	// if(xUp)
	if (xUp != 0.0f)
	{
		// v_x = 0;
		v.x = 0.0f;
		// v_y = 0;
		v.y = 0.0f;
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// v = v + v_forward * 100;
	v = v + (G->v_forward * 100.0f);
	// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// g.owner = self;
	Ent (g_).set (&qfields::owner, self);
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_BBOX;
	Ent (g_).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// g.classname = "grenade";
	Ent (g_).set (&qfields::classname, qstr::grenade);
	// g.dmg = 60;
	Ent (g_).set (&qfields::dmg, 60.0f);
	// g.velocity = v;
	Ent (g_).set (&qfields::velocity, v);
	// g.avelocity = '300 300 300';
	Ent (g_).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// g.angles = vectoangles(g.velocity);
	Ent (g_).set (&qfields::angles, bi::vectoangles (E (g_)->velocity));
	// g.touch = MG3_DemoGrenadeTouch;
	Ent (g_).set (&qfields::touch, G->MG3_DemoGrenadeTouch);
	// float fuse = 2.5 + 0.25 * crandom();
	t3 = 0.25f * qc::crandom ();
	fuse = 2.5f + t3;
	// g.nextthink = time + fuse;
	Ent (g_).set (&qfields::nextthink, G->time + fuse);
	// g.think = MG3_DemoGrenadeExplode;
	Ent (g_).set (&qfields::think, G->MG3_DemoGrenadeExplode);
	// setmodel(g, "progs/grenade.mdl");
	bi::setmodel (Ent (g_), qstr::progs_grenade_mdl);
	// setsize(g, '0 0 0', '0 0 0');
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(g, self.origin);
	bi::setorigin (Ent (g_), self->origin);
	// VR_Grenade_Make(g, MG3_DemoGrenadeExplode, fuse, FALSE); // (a physics object you can catch: vr_grenade_catch)
	qc::VR_Grenade_Make (Ent (g_), G->MG3_DemoGrenadeExplode, fuse, G->cVR_OffHand);
	// vr_mg3_demo_grenades = vr_mg3_demo_grenades + 1;
	G->vr_mg3_demo_grenades = G->vr_mg3_demo_grenades + 1.0f;
	// };
}

// vr_mg3_demodog.qc:131
void MG3_DemoDog_Die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_Die);
	float t0;
	// MG3_DemoDog_Grenade(FALSE);
	qc::MG3_DemoDog_Grenade (self, G->cVR_OffHand);
	// MG3_DemoDog_Grenade(FALSE);
	qc::MG3_DemoDog_Grenade (self, G->cVR_OffHand);
	// MG3_DemoDog_Grenade(FALSE);
	qc::MG3_DemoDog_Grenade (self, G->cVR_OffHand);
	// if(skill > 2 && random() > 0.7)
	if (G->skill > 2.0f && qbi::random () > 0.699999988f)
	{
		// MG3_DemoDog_Grenade(TRUE);
		qc::MG3_DemoDog_Grenade (self, G->TRUE_);
	}
	// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
	// if(self.vr_headless || self.vr_limbcut)
	t0 = self->vr_headless;
	if (t0 || self->vr_limbcut)
	{
		// VR_Decap_ZombieDie(); // (its ragdoll, headless or a limb short: vr_decap.qc)
		qc::VR_Decap_ZombieDie (self);
		// return;
		return;
	}
	// self.health = min(self.health, -50); // (upstream: always gibbed, its pieces thrown as hard)
	self.set (&qfields::health, qbi::min_ (self->health, -50.0f));
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	// ThrowHead("progs/h_dog.mdl", self.health);
	qc::ThrowHead (self, qstr::progs_h_dog_mdl, self->health);
	// };
}

// vr_mg3_demodog.qc:155
float MG3_DemoDog_LeapHit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_DemoDog_LeapHit);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.vr_mg3_mon != MG3_MON_DEMODOG || !(other.flags & FL_CLIENT) || self.health <= 0)
	t0 = E (G->self)->vr_mg3_mon != G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
	}
	if ((t0 || t1) || E (G->self)->health <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// T_Damage(self, other, other, 200);
	qc::T_Damage (G->self, G->other, G->other, 200.0f);
	// return TRUE;
	return G->TRUE_;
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
	float t0;
	// if(!VR_Pack_RequireSpawn(MG3_DemoDog_Available(), "Dawn of the Machine"))
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_DemoDog_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// MG3_DemoDog_Precache();
	qc::MG3_DemoDog_Precache ();
	// self.vr_mg3_mon = MG3_MON_DEMODOG;
	self.set (&qfields::vr_mg3_mon, G->VR_ATT_DAGGER_);
	// self.classname = "monster_dog";
	self.set (&qfields::classname, qstr::monster_dog);
	// monster_dog();
	qc::monster_dog (self);
	// if(self.model != "")
	if (QI (QCPP_SNE (self->model, qstr::empty)))
	{
		// setmodel(self, MG3_DEMODOG_MDL);
		bi::setmodel (self, Str (G->MG3_DEMODOG_MDL_));
		// setsize(self, '-12 -12 -24', '12 12 16'); // (monster_dog's)
		bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 16.0f));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_DemoDog_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_DemoDog_Available ();
}
void MG3_DemoDog_Precache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DemoDog_Precache ();
	QCPP_DONEG ();
}
void MG3_DemoGrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DemoGrenadeExplode ();
	QCPP_DONEG ();
}
void MG3_DemoGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DemoGrenadeTouch ();
	QCPP_DONEG ();
}
void MG3_DemoDog_Grenade ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DemoDog_Grenade (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_DemoDog_Die ()
{
	float* const qg = qcvm->globals;
	qc::MG3_DemoDog_Die (game::self ());
	QCPP_DONEG ();
}
void MG3_DemoDog_LeapHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_DemoDog_LeapHit ();
}
void monster_demodog ()
{
	float* const qg = qcvm->globals;
	qc::monster_demodog (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
