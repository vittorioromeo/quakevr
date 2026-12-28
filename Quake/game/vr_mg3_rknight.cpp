// vr_mg3_rknight.cpp -- the game code of QuakeC's vr_mg3_rknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_rknight.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int MG3_RKnight_Available = 8535;
constexpr int MG3_RKnight_Precache = 8536;
constexpr int rknight_shot = 8537;
constexpr int rk_idle_sound = 8538;
constexpr int MG3_RKnight_SightSound = 8539;
constexpr int rknight_stand1 = 8540;
constexpr int rknight_stand2 = 8541;
constexpr int rknight_stand3 = 8542;
constexpr int rknight_stand4 = 8543;
constexpr int rknight_stand5 = 8544;
constexpr int rknight_stand6 = 8545;
constexpr int rknight_stand7 = 8546;
constexpr int rknight_stand8 = 8547;
constexpr int rknight_stand9 = 8548;
constexpr int rknight_walk1 = 8549;
constexpr int rknight_walk2 = 8550;
constexpr int rknight_walk3 = 8551;
constexpr int rknight_walk4 = 8552;
constexpr int rknight_walk5 = 8553;
constexpr int rknight_walk6 = 8554;
constexpr int rknight_walk7 = 8555;
constexpr int rknight_walk8 = 8556;
constexpr int rknight_walk9 = 8557;
constexpr int rknight_walk10 = 8558;
constexpr int rknight_walk11 = 8559;
constexpr int rknight_walk12 = 8560;
constexpr int rknight_walk13 = 8561;
constexpr int rknight_walk14 = 8562;
constexpr int rknight_walk15 = 8563;
constexpr int rknight_walk16 = 8564;
constexpr int rknight_walk17 = 8565;
constexpr int rknight_walk18 = 8566;
constexpr int rknight_walk19 = 8567;
constexpr int rknight_walk20 = 8568;
constexpr int rknight_runb1 = 8569;
constexpr int rknight_runb2 = 8570;
constexpr int rknight_runb3 = 8571;
constexpr int rknight_runb4 = 8572;
constexpr int rknight_runb5 = 8573;
constexpr int rknight_runb6 = 8574;
constexpr int rknight_runb7 = 8575;
constexpr int rknight_runb8 = 8576;
constexpr int rknight_runb9 = 8577;
constexpr int rknight_runb10 = 8578;
constexpr int rknight_runb11 = 8579;
constexpr int rknight_runb12 = 8580;
constexpr int rknight_runb13 = 8581;
constexpr int rknight_runb14 = 8582;
constexpr int rknight_runb15 = 8583;
constexpr int rknight_runb16 = 8584;
constexpr int rknight_runb17 = 8585;
constexpr int rknight_runb18 = 8586;
constexpr int rknight_runb19 = 8587;
constexpr int rknight_runb20 = 8588;
constexpr int rknight_run1 = 8589;
constexpr int rknight_run2 = 8590;
constexpr int rknight_run3 = 8591;
constexpr int rknight_run4 = 8592;
constexpr int rknight_run5 = 8593;
constexpr int rknight_run6 = 8594;
constexpr int rknight_run7 = 8595;
constexpr int rknight_run8 = 8596;
constexpr int rknight_run = 8597;
constexpr int rknight_pain_sound = 8598;
constexpr int rknight_pain1 = 8599;
constexpr int rknight_pain2 = 8600;
constexpr int rknight_pain3 = 8601;
constexpr int rknight_pain4 = 8602;
constexpr int rknight_pain5 = 8603;
constexpr int rknight_pain = 8604;
constexpr int rknight_die1 = 8605;
constexpr int rknight_die2 = 8606;
constexpr int rknight_die3 = 8607;
constexpr int rknight_die4 = 8608;
constexpr int rknight_die5 = 8609;
constexpr int rknight_die6 = 8610;
constexpr int rknight_die7 = 8611;
constexpr int rknight_die8 = 8612;
constexpr int rknight_die9 = 8613;
constexpr int rknight_die10 = 8614;
constexpr int rknight_die11 = 8615;
constexpr int rknight_die12 = 8616;
constexpr int rknight_dieb1 = 8617;
constexpr int rknight_dieb2 = 8618;
constexpr int rknight_dieb3 = 8619;
constexpr int rknight_dieb4 = 8620;
constexpr int rknight_dieb5 = 8621;
constexpr int rknight_dieb6 = 8622;
constexpr int rknight_dieb7 = 8623;
constexpr int rknight_dieb8 = 8624;
constexpr int rknight_dieb9 = 8625;
constexpr int rknight_die = 8626;
constexpr int rknight_magica1 = 8627;
constexpr int rknight_magica2 = 8628;
constexpr int rknight_magica3 = 8629;
constexpr int rknight_magica4 = 8630;
constexpr int rknight_magica5 = 8631;
constexpr int rknight_magica6 = 8632;
constexpr int rknight_magica7 = 8633;
constexpr int rknight_magica8 = 8634;
constexpr int rknight_magica9 = 8635;
constexpr int rknight_magica10 = 8636;
constexpr int rknight_magica11 = 8637;
constexpr int rknight_magica12 = 8638;
constexpr int rknight_magica13 = 8639;
constexpr int rknight_magica14 = 8640;
constexpr int rknight_magicb1 = 8641;
constexpr int rknight_magicb2 = 8642;
constexpr int rknight_magicb3 = 8643;
constexpr int rknight_magicb4 = 8644;
constexpr int rknight_magicb5 = 8645;
constexpr int rknight_magicb6 = 8646;
constexpr int rknight_magicb7 = 8647;
constexpr int rknight_magicb8 = 8648;
constexpr int rknight_magicb9 = 8649;
constexpr int rknight_magicb10 = 8650;
constexpr int rknight_magicb11 = 8651;
constexpr int rknight_magicb12 = 8652;
constexpr int rknight_magicb13 = 8653;
constexpr int rknight_magicc1 = 8654;
constexpr int rknight_magicc2 = 8655;
constexpr int rknight_magicc3 = 8656;
constexpr int rknight_magicc4 = 8657;
constexpr int rknight_magicc5 = 8658;
constexpr int rknight_magicc6 = 8659;
constexpr int rknight_magicc7 = 8660;
constexpr int rknight_magicc8 = 8661;
constexpr int rknight_magicc9 = 8662;
constexpr int rknight_magicc10 = 8663;
constexpr int rknight_magicc11 = 8664;
constexpr int rknight_magic = 8665;
constexpr int monster_ranged_knight = 8666;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm owned_mg3_rknight_death_01_wav {63004}; // "owned/mg3/rknight/death_01.wav"
constexpr game::StrImm owned_mg3_rknight_death_02_wav {63005}; // "owned/mg3/rknight/death_02.wav"
constexpr game::StrImm owned_mg3_rknight_idle_02_wav {63001}; // "owned/mg3/rknight/idle_02.wav"
constexpr game::StrImm owned_mg3_rknight_idle_03_wav {63002}; // "owned/mg3/rknight/idle_03.wav"
constexpr game::StrImm owned_mg3_rknight_idle_05_wav {63003}; // "owned/mg3/rknight/idle_05.wav"
constexpr game::StrImm owned_mg3_rknight_pain_01_wav {63008}; // "owned/mg3/rknight/pain_01.wav"
constexpr game::StrImm owned_mg3_rknight_pain_02_wav {63009}; // "owned/mg3/rknight/pain_02.wav"
constexpr game::StrImm owned_mg3_rknight_pain_03_wav {63010}; // "owned/mg3/rknight/pain_03.wav"
constexpr game::StrImm owned_mg3_rknight_sight_01_wav {63006}; // "owned/mg3/rknight/sight_01.wav"
constexpr game::StrImm owned_mg3_rknight_sight_03_wav {63007}; // "owned/mg3/rknight/sight_03.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_rknight.qc:83
float MG3_RKnight_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RKnight_Available);
	float t0;
	// float() MG3_RKnight_Available = { return fileexists(MG3_RKNIGHT_MDL) && fileexists(MG3_DIAMOND_MDL); };
	t0 = bi::fileexists (Str (G->MG3_RKNIGHT_MDL_));
	if (t0 != 0.0f)
	{
		bi::fileexists (Str (G->MG3_DIAMOND_MDL_));
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_rknight.qc:86
void MG3_RKnight_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RKnight_Precache);
	// precache_model(MG3_RKNIGHT_MDL);
	bi::precache_model (Str (G->MG3_RKNIGHT_MDL_));
	// precache_model(MG3_DIAMOND_MDL);
	bi::precache_model (Str (G->MG3_DIAMOND_MDL_));
	// precache_model("progs/h_hellkn.mdl");
	bi::precache_model (qstr::progs_h_hellkn_mdl);
	// precache_sound("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound("hknight/hit.wav");
	bi::precache_sound (qstr::hknight_hit_wav);
	// precache_sound("player/udeath.wav");
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_sound("owned/mg3/rknight/idle_02.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_idle_02_wav);
	// precache_sound("owned/mg3/rknight/idle_03.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_idle_03_wav);
	// precache_sound("owned/mg3/rknight/idle_05.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_idle_05_wav);
	// precache_sound("owned/mg3/rknight/death_01.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_death_01_wav);
	// precache_sound("owned/mg3/rknight/death_02.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_death_02_wav);
	// precache_sound("owned/mg3/rknight/sight_01.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_sight_01_wav);
	// precache_sound("owned/mg3/rknight/sight_03.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_sight_03_wav);
	// precache_sound("owned/mg3/rknight/pain_01.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_pain_01_wav);
	// precache_sound("owned/mg3/rknight/pain_02.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_pain_02_wav);
	// precache_sound("owned/mg3/rknight/pain_03.wav");
	bi::precache_sound (qstr::owned_mg3_rknight_pain_03_wav);
	// };
}

// vr_mg3_rknight.qc:111
void rknight_shot (float xOffset, float xVariant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_shot);
	const Ent self = game::self ();
	float nudge, ternary, t4, t5;
	int newmis;
	glm::vec3 org, vec, offang, v0;
	// if(!xVariant)
	if (!QI (xVariant))
	{
		// vector offang = vectoangles(VR_AI_Origin(self.enemy) - self.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		offang = bi::vectoangles (QV (OFS_RETURN) - self->origin);
		// offang_y = offang_y + xOffset * 6;
		offang.y = offang.y + (xOffset * 6.0f);
		// makevectors(offang);
		bi::makevectors (offang);
		// org = self.origin + self.mins + self.size * 0.5 + v_forward * 20;
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		org = v0 + (G->v_forward * 20.0f);
		// vec = normalize(v_forward);
		vec = qbi::normalize (G->v_forward);
		// vec_z = 0 - vec_z + (random() - 0.5) * 0.1;
		t4 = 0.0f - vec.z;
		t5 = qbi::random () - 0.5f;
		vec.z = t4 + (t5 * 0.100000001f);
		// else
		// makevectors(self.angles);
	}
	else
	{
		bi::makevectors (self->angles);
		// org = self.origin + self.mins + self.size * 0.5 + v_forward * 10;
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		org = v0 + (G->v_forward * 10.0f);
		// vec = normalize(VR_AI_Origin(self.enemy) - self.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		vec = qbi::normalize (QV (OFS_RETURN) - self->origin);
		// float nudge = 0.017 * xOffset * 6; // (0.017: a degree)
		nudge = (0.0170000009f * xOffset) * 6.0f;
		// if(xVariant == 1)
		if (xVariant == 1.0f)
		{
			// org_z = org_z + 10;
			org.z = org.z + 10.0f;
			// vec_z = vec_z + nudge;
			vec.z = vec.z + nudge;
			// vec_y = vec_y + (random() - 0.5) * 0.2;
			t4 = qbi::random () - 0.5f;
			vec.y = vec.y + (t4 * 0.200000003f);
			// else
			// org_z = org_z + 14;
		}
		else
		{
			org.z = org.z + 14.0f;
			// vec_y = vec_y + (random() - 0.5) * 0.1 * (xOffset + 2);
			t4 = qbi::random () - 0.5f;
			vec.y = vec.y + ((t4 * 0.100000001f) * (xOffset + 2.0f));
			// vec_z = vec_z + (random() - 0.5) * 0.1 * (xOffset + 2);
			t4 = qbi::random () - 0.5f;
			vec.z = vec.z + ((t4 * 0.100000001f) * (xOffset + 2.0f));
			// vec = normalize(vec);
		}
		vec = qbi::normalize (vec);
		// if(!VR_AI_ShotReady(org))
	}
	t4 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t4))
	{
		// return;
		return;
	}
	// vec = VR_AimCone_Bend(vec, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, vec, qk::VR_AIM_WIDE);
	// entity newmis = launch_spike(org, vec);
	newmis = qc::launch_spike (org, vec).ofs ();
	// newmis.classname = "knightspike";
	Ent (newmis).set (&qfields::classname, qstr::knightspike);
	// setmodel(newmis, MG3_DIAMOND_MDL);
	bi::setmodel (Ent (newmis), Str (G->MG3_DIAMOND_MDL_));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// newmis.velocity = vec * (MG3_BloodyNightmare() ? 600 : 400);
	t4 = qc::MG3_BloodyNightmare () != 0.0f;
	if (QI (t4))
	{
		ternary = 600.0f;
	}
	else
	{
		ternary = 400.0f;
	}
	Ent (newmis).set (&qfields::velocity, vec * ternary);
	// sound(self, CHAN_WEAPON, "hknight/attack1.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::hknight_attack1_wav, 1.0f, qk::ATTN_NORM);
	// vr_mg3_diamonds = vr_mg3_diamonds + 1;
	G->vr_mg3_diamonds = G->vr_mg3_diamonds + 1.0f;
	// };
}

// vr_mg3_rknight.qc:157
void rk_idle_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rk_idle_sound);
	float r;
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// float r = random();
		r = qbi::random ();
		// if(r < 0.3) { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_02.wav", 1, ATTN_NORM); }
		if (r < 0.300000012f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_rknight_idle_02_wav, 1.0f, qk::ATTN_NORM);
			// };
			return;
		}
		// else if(r < 0.6) { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_03.wav", 1, ATTN_NORM); }
		if (r < 0.600000024f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_rknight_idle_03_wav, 1.0f, qk::ATTN_NORM);
			// };
			return;
		}
		// else { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_05.wav", 1, ATTN_NORM); }
		qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_rknight_idle_05_wav, 1.0f, qk::ATTN_NORM);
	}
	// };
}

// vr_mg3_rknight.qc:169
Str MG3_RKnight_SightSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RKnight_SightSound);
	int ternary;
	bool t0;
	// return random() < 0.5 ? "owned/mg3/rknight/sight_01.wav" : "owned/mg3/rknight/sight_03.wav";
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		ternary = qstr::owned_mg3_rknight_sight_01_wav.id ();
		return Str (ternary);
	}
	ternary = qstr::owned_mg3_rknight_sight_03_wav.id ();
	return Str (ternary);
}

// vr_mg3_rknight.qc:238
void rknight_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run);
	// if(self.spawnflags & 2)
	if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// rknight_runb1();
		game::playFrame (G->rknight_runb1);
		// };
		return;
	}
	// rknight_run1();
	game::playFrame (G->rknight_run1);
	// };
}

// vr_mg3_rknight.qc:252
void rknight_pain_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain_sound);
	float r;
	// float r = random();
	r = qbi::random ();
	// if(r < 0.3) { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_01.wav", 1, ATTN_NORM); }
	if (r < 0.300000012f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_rknight_pain_01_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else if(r < 0.6) { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_02.wav", 1, ATTN_NORM); }
	if (r < 0.600000024f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_rknight_pain_02_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_03.wav", 1, ATTN_NORM); }
	qc::sound (self, qk::CHAN_VOICE, qstr::owned_mg3_rknight_pain_03_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// vr_mg3_rknight.qc:266
void rknight_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain);
	float t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(time - self.pain_finished > 5)
	if ((G->time - self->pain_finished) > 5.0f)
	{
		// rknight_pain1(); // (always, when it has been a while)
		game::playFrame (G->rknight_pain1, self);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// return;
		return;
	}
	// if(random() * 30 > damage)
	t0 = qbi::random () * 30.0f;
	if (t0 > damage)
	{
		// return; // didn't flinch
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// rknight_pain1();
	game::playFrame (G->rknight_pain1, self);
	// };
}

// vr_mg3_rknight.qc:311
void rknight_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die);
	float t0;
	int ternary;
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ThrowHead("progs/h_hellkn.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_hellkn_mdl, self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, random() < 0.5 ? "owned/mg3/rknight/death_01.wav" : "owned/mg3/rknight/death_02.wav", 1, ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		ternary = qstr::owned_mg3_rknight_death_01_wav.id ();
	}
	else
	{
		ternary = qstr::owned_mg3_rknight_death_02_wav.id ();
	}
	qc::sound (self, qk::CHAN_VOICE, Str (ternary), 1.0f, qk::ATTN_NORM);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// rknight_die1();
		game::playFrame (G->rknight_die1, self);
		// };
		return;
	}
	// rknight_dieb1();
	game::playFrame (G->rknight_dieb1);
	// };
}

// vr_mg3_rknight.qc:341
static void rknight_magica8_act (Ent)
{
	QCPP_VM ();
	// void() rknight_magica8 =[ $magica8, rknight_magica9 ] {
	bool t0;
	// if(VR_AimCone_Wait(rknight_magica8, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->rknight_magica8, qk::VR_AIM_WIDE) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face(); rknight_shot(1.5, 1);};
	qc::ai_face (game::self ());
	qc::rknight_shot (1.5f, 1.0f);
}

// vr_mg3_rknight.qc:356
static void rknight_magicb6_act (Ent self)
{
	// void() rknight_magicb6 =[ $magicb6, rknight_magicb7 ] {ai_face(); self.ammo_nails = floor(random() * 8 + 0.5);};
	float t0;
	qc::ai_face (self);
	t0 = qbi::random () * 8.0f;
	self.set (&qfields::ammo_nails, qbi::floor (t0 + 0.5f));
}

// vr_mg3_rknight.qc:357
static void rknight_magicb7_act (Ent)
{
	QCPP_VM ();
	// void() rknight_magicb7 =[ $magicb7, rknight_magicb8 ] {
	bool t0;
	// if(VR_AimCone_Wait(rknight_magicb7, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->rknight_magicb7, qk::VR_AIM_WIDE) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face(); rknight_shot(-2, 2);};
	qc::ai_face (game::self ());
	qc::rknight_shot (-2.0f, 2.0f);
}

// vr_mg3_rknight.qc:364
static void rknight_magicb12_act (Ent self)
{
	QCPP_VM ();
	// void() rknight_magicb12 =[ $magicb12, rknight_magicb13 ]
	// ai_face();
	qc::ai_face (self);
	// rknight_shot(3, 2);
	qc::rknight_shot (3.0f, 2.0f);
	// self.ammo_nails = self.ammo_nails - 1;
	self.set (&qfields::ammo_nails, self->ammo_nails - 1.0f);
	// if(self.ammo_nails > 0)
	if (self->ammo_nails > 0.0f)
	{
		// self.think = rknight_magicb12;
		self.set (&qfields::think, G->rknight_magicb12);
	}
	// };
}

// vr_mg3_rknight.qc:381
static void rknight_magicc6_act (Ent)
{
	QCPP_VM ();
	// void() rknight_magicc6 =[ $magicc6, rknight_magicc7 ] {
	bool t0;
	// if(VR_AimCone_Wait(rknight_magicc6, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->rknight_magicc6, qk::VR_AIM_WIDE) != 0.0f;
	if (t0)
	{
		return;
	}
	// rknight_shot(-2, 0);};
	qc::rknight_shot (-2.0f, 0.0f);
}

// vr_mg3_rknight.qc:393
void rknight_magic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magic);
	float r, ternary, ternary_77504;
	glm::vec3 vec;
	bool t1;
	// vector vec = VR_AI_Origin(self.enemy) - self.origin;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	vec = QV (OFS_RETURN) - self->origin;
	// float r = vlen(vec) > 300 ? 0.6 : 0.2;
	t1 = qbi::vlen (vec) > 300.0f;
	if (t1)
	{
		ternary = 0.600000024f;
	}
	else
	{
		ternary = 0.200000003f;
	}
	r = ternary;
	// if(random() < r)
	t1 = qbi::random () < r;
	if (t1)
	{
		// rknight_magicb1();
		game::playFrame (G->rknight_magicb1, self);
		// return;
		return;
	}
	// r = vec_z > 100 ? 0.7 : 0.5;
	if (vec.z > 100.0f)
	{
		ternary_77504 = 0.699999988f;
	}
	else
	{
		ternary_77504 = 0.5f;
	}
	r = ternary_77504;
	// if(random() > r)
	t1 = qbi::random () > r;
	if (t1)
	{
		// rknight_magica1();
		game::playFrame (G->rknight_magica1, self);
		// };
		return;
	}
	// rknight_magicc1();
	game::playFrame (G->rknight_magicc1, self);
	// };
}

/*QUAKED monster_ranged_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Walks
Dawn of the Machine: the ranged knight. 250 health, no melee: fans of glowing diamonds at range. Walks: it walks to
fight. Needs the Dawn of the Machine data (its model is read from it in place), else it is not there.
*/
// vr_mg3_rknight.qc:417
void monster_ranged_knight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ranged_knight);
	float t0;
	int ternary;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_RKnight_Available(), "Dawn of the Machine"))
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_RKnight_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_hknight, $death12, $death1, $deathb9, $deathb1); // (the death knight's)
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_hknight, 53.0f, 42.0f, 62.0f, 54.0f);
	// MG3_RKnight_Precache();
	qc::MG3_RKnight_Precache ();
	// self.vr_mg3_mon = MG3_MON_RANGED_KNIGHT;
	self.set (&qfields::vr_mg3_mon, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.health = 250;
	self.set (&qfields::health, 250.0f);
	// self.th_stand = rknight_stand1;
	self.set (&qfields::th_stand, G->rknight_stand1);
	// self.th_walk = rknight_walk1;
	self.set (&qfields::th_walk, G->rknight_walk1);
	// self.th_run = (self.spawnflags & 2) ? rknight_runb1 : rknight_run1;
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		ternary = G->rknight_runb1.num ();
	}
	else
	{
		ternary = G->rknight_run1.num ();
	}
	self.set (&qfields::th_run, game::Fn (ternary));
	// self.th_missile = rknight_magic;
	self.set (&qfields::th_missile, G->rknight_magic);
	// self.th_pain = rknight_pain;
	self.set (&qfields::th_pain, G->rknight_pain);
	// self.th_die = rknight_die;
	self.set (&qfields::th_die, G->rknight_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, MG3_RKNIGHT_MDL);
	bi::setmodel (self, Str (G->MG3_RKNIGHT_MDL_));
	// setsize(self, '-12 -12 -24', '12 12 36'); // (the death knight's)
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 36.0f));
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_rknight[] = {
	// vr_mg3_rknight.qc:175
	{fnum::rknight_stand1, 0, fnum::rknight_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::rknight_stand2, 1, fnum::rknight_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::rknight_stand3, 2, fnum::rknight_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::rknight_stand4, 3, fnum::rknight_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::rknight_stand5, 4, fnum::rknight_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::rknight_stand6, 5, fnum::rknight_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::rknight_stand7, 6, fnum::rknight_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::rknight_stand8, 7, fnum::rknight_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::rknight_stand9, 8, fnum::rknight_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand9

	// vr_mg3_rknight.qc:185
	{fnum::rknight_walk1, 9, fnum::rknight_walk2, [] (Ent self) { qc::rk_idle_sound (self); qc::ai_walk (2.0f); }}, // $walk1
	{fnum::rknight_walk2, 10, fnum::rknight_walk3, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk2
	{fnum::rknight_walk3, 11, fnum::rknight_walk4, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk3
	{fnum::rknight_walk4, 12, fnum::rknight_walk5, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk4
	{fnum::rknight_walk5, 13, fnum::rknight_walk6, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk5
	{fnum::rknight_walk6, 14, fnum::rknight_walk7, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk6
	{fnum::rknight_walk7, 15, fnum::rknight_walk8, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk7
	{fnum::rknight_walk8, 16, fnum::rknight_walk9, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk8
	{fnum::rknight_walk9, 17, fnum::rknight_walk10, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk9
	{fnum::rknight_walk10, 18, fnum::rknight_walk11, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk10
	{fnum::rknight_walk11, 19, fnum::rknight_walk12, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk11
	{fnum::rknight_walk12, 20, fnum::rknight_walk13, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk12
	{fnum::rknight_walk13, 21, fnum::rknight_walk14, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk13
	{fnum::rknight_walk14, 22, fnum::rknight_walk15, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk14
	{fnum::rknight_walk15, 23, fnum::rknight_walk16, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk15
	{fnum::rknight_walk16, 24, fnum::rknight_walk17, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk16
	{fnum::rknight_walk17, 25, fnum::rknight_walk18, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk17
	{fnum::rknight_walk18, 26, fnum::rknight_walk19, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk18
	{fnum::rknight_walk19, 27, fnum::rknight_walk20, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk19
	{fnum::rknight_walk20, 28, fnum::rknight_walk1, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk20

	// vr_mg3_rknight.qc:207
	{fnum::rknight_runb1, 9, fnum::rknight_runb2, [] (Ent self) { qc::rk_idle_sound (self); qc::ai_run (2.0f); }}, // $walk1
	{fnum::rknight_runb2, 10, fnum::rknight_runb3, [] (Ent) { qc::ai_run (5.0f); }}, // $walk2
	{fnum::rknight_runb3, 11, fnum::rknight_runb4, [] (Ent) { qc::ai_run (5.0f); }}, // $walk3
	{fnum::rknight_runb4, 12, fnum::rknight_runb5, [] (Ent) { qc::ai_run (4.0f); }}, // $walk4
	{fnum::rknight_runb5, 13, fnum::rknight_runb6, [] (Ent) { qc::ai_run (4.0f); }}, // $walk5
	{fnum::rknight_runb6, 14, fnum::rknight_runb7, [] (Ent) { qc::ai_run (2.0f); }}, // $walk6
	{fnum::rknight_runb7, 15, fnum::rknight_runb8, [] (Ent) { qc::ai_run (2.0f); }}, // $walk7
	{fnum::rknight_runb8, 16, fnum::rknight_runb9, [] (Ent) { qc::ai_run (3.0f); }}, // $walk8
	{fnum::rknight_runb9, 17, fnum::rknight_runb10, [] (Ent) { qc::ai_run (3.0f); }}, // $walk9
	{fnum::rknight_runb10, 18, fnum::rknight_runb11, [] (Ent) { qc::ai_run (4.0f); }}, // $walk10
	{fnum::rknight_runb11, 19, fnum::rknight_runb12, [] (Ent) { qc::ai_run (3.0f); }}, // $walk11
	{fnum::rknight_runb12, 20, fnum::rknight_runb13, [] (Ent) { qc::ai_run (4.0f); }}, // $walk12
	{fnum::rknight_runb13, 21, fnum::rknight_runb14, [] (Ent) { qc::ai_run (6.0f); }}, // $walk13
	{fnum::rknight_runb14, 22, fnum::rknight_runb15, [] (Ent) { qc::ai_run (2.0f); }}, // $walk14
	{fnum::rknight_runb15, 23, fnum::rknight_runb16, [] (Ent) { qc::ai_run (2.0f); }}, // $walk15
	{fnum::rknight_runb16, 24, fnum::rknight_runb17, [] (Ent) { qc::ai_run (4.0f); }}, // $walk16
	{fnum::rknight_runb17, 25, fnum::rknight_runb18, [] (Ent) { qc::ai_run (3.0f); }}, // $walk17
	{fnum::rknight_runb18, 26, fnum::rknight_runb19, [] (Ent) { qc::ai_run (3.0f); }}, // $walk18
	{fnum::rknight_runb19, 27, fnum::rknight_runb20, [] (Ent) { qc::ai_run (3.0f); }}, // $walk19
	{fnum::rknight_runb20, 28, fnum::rknight_runb1, [] (Ent) { qc::ai_run (2.0f); }}, // $walk20

	// vr_mg3_rknight.qc:228
	{fnum::rknight_run1, 29, fnum::rknight_run2, [] (Ent self) { qc::rk_idle_sound (self); qc::ai_run (20.0f); }}, // $run1
	{fnum::rknight_run2, 30, fnum::rknight_run3, [] (Ent) { qc::ai_run (25.0f); }}, // $run2
	{fnum::rknight_run3, 31, fnum::rknight_run4, [] (Ent) { qc::ai_run (18.0f); }}, // $run3
	{fnum::rknight_run4, 32, fnum::rknight_run5, [] (Ent) { qc::ai_run (16.0f); }}, // $run4
	{fnum::rknight_run5, 33, fnum::rknight_run6, [] (Ent) { qc::ai_run (14.0f); }}, // $run5
	{fnum::rknight_run6, 34, fnum::rknight_run7, [] (Ent) { qc::ai_run (25.0f); }}, // $run6
	{fnum::rknight_run7, 35, fnum::rknight_run8, [] (Ent) { qc::ai_run (21.0f); }}, // $run7
	{fnum::rknight_run8, 36, fnum::rknight_run1, [] (Ent) { qc::ai_run (13.0f); }}, // $run8

	// vr_mg3_rknight.qc:259
	{fnum::rknight_pain1, 37, fnum::rknight_pain2, [] (Ent self) { qc::rknight_pain_sound (self); }}, // $pain1
	{fnum::rknight_pain2, 38, fnum::rknight_pain3}, // $pain2
	{fnum::rknight_pain3, 39, fnum::rknight_pain4}, // $pain3
	{fnum::rknight_pain4, 40, fnum::rknight_pain5}, // $pain4
	{fnum::rknight_pain5, 41, fnum::rknight_run}, // $pain5

	// vr_mg3_rknight.qc:287
	{fnum::rknight_die1, 42, fnum::rknight_die2, [] (Ent self) { qc::ai_forward (self, 10.0f); }}, // $death1
	{fnum::rknight_die2, 43, fnum::rknight_die3, [] (Ent self) { qc::ai_forward (self, 8.0f); }}, // $death2
	{fnum::rknight_die3, 44, fnum::rknight_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); qc::ai_forward (self, 7.0f); }}, // $death3
	{fnum::rknight_die4, 45, fnum::rknight_die5}, // $death4
	{fnum::rknight_die5, 46, fnum::rknight_die6}, // $death5
	{fnum::rknight_die6, 47, fnum::rknight_die7}, // $death6
	{fnum::rknight_die7, 48, fnum::rknight_die8}, // $death7
	{fnum::rknight_die8, 49, fnum::rknight_die9, [] (Ent self) { qc::ai_forward (self, 10.0f); }}, // $death8
	{fnum::rknight_die9, 50, fnum::rknight_die10, [] (Ent self) { qc::ai_forward (self, 11.0f); }}, // $death9
	{fnum::rknight_die10, 51, fnum::rknight_die11}, // $death10
	{fnum::rknight_die11, 52, fnum::rknight_die12}, // $death11
	{fnum::rknight_die12, 53, fnum::rknight_die12, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death12

	// vr_mg3_rknight.qc:300
	{fnum::rknight_dieb1, 54, fnum::rknight_dieb2}, // $deathb1
	{fnum::rknight_dieb2, 55, fnum::rknight_dieb3}, // $deathb2
	{fnum::rknight_dieb3, 56, fnum::rknight_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::rknight_dieb4, 57, fnum::rknight_dieb5}, // $deathb4
	{fnum::rknight_dieb5, 58, fnum::rknight_dieb6}, // $deathb5
	{fnum::rknight_dieb6, 59, fnum::rknight_dieb7}, // $deathb6
	{fnum::rknight_dieb7, 60, fnum::rknight_dieb8}, // $deathb7
	{fnum::rknight_dieb8, 61, fnum::rknight_dieb9}, // $deathb8
	{fnum::rknight_dieb9, 62, fnum::rknight_dieb9, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $deathb9

	// vr_mg3_rknight.qc:334
	{fnum::rknight_magica1, 79, fnum::rknight_magica2, [] (Ent self) { qc::ai_face (self); }}, // $magica1
	{fnum::rknight_magica2, 80, fnum::rknight_magica3, [] (Ent self) { qc::ai_face (self); }}, // $magica2
	{fnum::rknight_magica3, 81, fnum::rknight_magica4, [] (Ent self) { qc::ai_face (self); }}, // $magica3
	{fnum::rknight_magica4, 82, fnum::rknight_magica5, [] (Ent self) { qc::ai_face (self); }}, // $magica4
	{fnum::rknight_magica5, 83, fnum::rknight_magica6, [] (Ent self) { qc::ai_face (self); }}, // $magica5
	{fnum::rknight_magica6, 84, fnum::rknight_magica7, [] (Ent self) { qc::ai_face (self); }}, // $magica6
	{fnum::rknight_magica7, 85, fnum::rknight_magica8, [] (Ent self) { qc::ai_face (self); }}, // $magica7
	{fnum::rknight_magica8, 86, fnum::rknight_magica9, rknight_magica8_act}, // $magica8
	{fnum::rknight_magica9, 87, fnum::rknight_magica10, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (0.5f, 1.0f); }}, // $magica9
	{fnum::rknight_magica10, 88, fnum::rknight_magica11, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (-0.5f, 1.0f); }}, // $magica10
	{fnum::rknight_magica11, 89, fnum::rknight_magica12, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (-1.5f, 1.0f); }}, // $magica11
	{fnum::rknight_magica12, 90, fnum::rknight_magica13, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (-2.5f, 1.0f); }}, // $magica12
	{fnum::rknight_magica13, 91, fnum::rknight_magica14, [] (Ent self) { qc::ai_face (self); }}, // $magica13
	{fnum::rknight_magica14, 92, fnum::rknight_run, [] (Ent self) { qc::ai_face (self); }}, // $magica14

	// vr_mg3_rknight.qc:351
	{fnum::rknight_magicb1, 93, fnum::rknight_magicb2, [] (Ent self) { qc::ai_face (self); }}, // $magicb1
	{fnum::rknight_magicb2, 94, fnum::rknight_magicb3, [] (Ent self) { qc::ai_face (self); }}, // $magicb2
	{fnum::rknight_magicb3, 95, fnum::rknight_magicb4, [] (Ent self) { qc::ai_face (self); }}, // $magicb3
	{fnum::rknight_magicb4, 96, fnum::rknight_magicb5, [] (Ent self) { qc::ai_face (self); }}, // $magicb4
	{fnum::rknight_magicb5, 97, fnum::rknight_magicb6, [] (Ent self) { qc::ai_face (self); }}, // $magicb5
	{fnum::rknight_magicb6, 98, fnum::rknight_magicb7, rknight_magicb6_act}, // $magicb6
	{fnum::rknight_magicb7, 99, fnum::rknight_magicb8, rknight_magicb7_act}, // $magicb7
	{fnum::rknight_magicb8, 100, fnum::rknight_magicb9, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (-1.0f, 2.0f); }}, // $magicb8
	{fnum::rknight_magicb9, 101, fnum::rknight_magicb10, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (0.0f, 2.0f); }}, // $magicb9
	{fnum::rknight_magicb10, 102, fnum::rknight_magicb11, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (1.0f, 2.0f); }}, // $magicb10
	{fnum::rknight_magicb11, 103, fnum::rknight_magicb12, [] (Ent self) { qc::ai_face (self); qc::rknight_shot (2.0f, 2.0f); }}, // $magicb11
	{fnum::rknight_magicb12, 104, fnum::rknight_magicb13, rknight_magicb12_act}, // $magicb12
	{fnum::rknight_magicb13, 105, fnum::rknight_run, [] (Ent self) { qc::ai_face (self); }}, // $magicb13

	// vr_mg3_rknight.qc:376
	{fnum::rknight_magicc1, 155, fnum::rknight_magicc2, [] (Ent self) { qc::ai_face (self); }}, // $magicc1
	{fnum::rknight_magicc2, 156, fnum::rknight_magicc3, [] (Ent self) { qc::ai_face (self); }}, // $magicc2
	{fnum::rknight_magicc3, 157, fnum::rknight_magicc4, [] (Ent self) { qc::ai_face (self); }}, // $magicc3
	{fnum::rknight_magicc4, 158, fnum::rknight_magicc5, [] (Ent self) { qc::ai_face (self); }}, // $magicc4
	{fnum::rknight_magicc5, 159, fnum::rknight_magicc6, [] (Ent self) { qc::ai_face (self); }}, // $magicc5
	{fnum::rknight_magicc6, 160, fnum::rknight_magicc7, rknight_magicc6_act}, // $magicc6
	{fnum::rknight_magicc7, 161, fnum::rknight_magicc8, [] (Ent) { qc::rknight_shot (-1.0f, 0.0f); }}, // $magicc7
	{fnum::rknight_magicc8, 162, fnum::rknight_magicc9, [] (Ent) { qc::rknight_shot (0.0f, 0.0f); }}, // $magicc8
	{fnum::rknight_magicc9, 163, fnum::rknight_magicc10, [] (Ent) { qc::rknight_shot (1.0f, 0.0f); }}, // $magicc9
	{fnum::rknight_magicc10, 164, fnum::rknight_magicc11, [] (Ent) { qc::rknight_shot (2.0f, 0.0f); }}, // $magicc10
	{fnum::rknight_magicc11, 165, fnum::rknight_run, [] (Ent) { qc::rknight_shot (3.0f, 0.0f); }}, // $magicc11
};
// clang-format on
extern const game::FrameTable vr_mg3_rknight_frames {frames_vr_mg3_rknight, (int)Q_COUNTOF (frames_vr_mg3_rknight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_RKnight_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_RKnight_Available ();
}
void MG3_RKnight_Precache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_RKnight_Precache ();
	QCPP_DONEG ();
}
void rknight_shot ()
{
	float* const qg = qcvm->globals;
	qc::rknight_shot (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void rk_idle_sound ()
{
	float* const qg = qcvm->globals;
	qc::rk_idle_sound (game::self ());
	QCPP_DONEG ();
}
void MG3_RKnight_SightSound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_RKnight_SightSound ().id ();
}
void rknight_run ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run ();
	QCPP_DONEG ();
}
void rknight_pain_sound ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain_sound (game::self ());
	QCPP_DONEG ();
}
void rknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void rknight_die ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die (game::self ());
	QCPP_DONEG ();
}
void rknight_magic ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magic (game::self ());
	QCPP_DONEG ();
}
void monster_ranged_knight ()
{
	float* const qg = qcvm->globals;
	qc::monster_ranged_knight (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
