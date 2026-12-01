// vr_mg3_rknight.cpp -- the game code of QuakeC's vr_mg3_rknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
	vec = qc::VR_AimCone_Bend (self, vec, G->VR_ATT_DAGGER_);
	// entity newmis = launch_spike(org, vec);
	newmis = qc::launch_spike (org, vec).ofs ();
	// newmis.classname = "knightspike";
	Ent (newmis).set (&qfields::classname, qstr::knightspike);
	// setmodel(newmis, MG3_DIAMOND_MDL);
	bi::setmodel (Ent (newmis), Str (G->MG3_DIAMOND_MDL_));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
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
	qc::sound (G->self, G->TRUE_, qstr::hknight_attack1_wav, 1.0f, G->TRUE_);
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
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_rknight_idle_02_wav, 1.0f, G->TRUE_);
			// };
			return;
		}
		// else if(r < 0.6) { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_03.wav", 1, ATTN_NORM); }
		if (r < 0.600000024f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_rknight_idle_03_wav, 1.0f, G->TRUE_);
			// };
			return;
		}
		// else { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_05.wav", 1, ATTN_NORM); }
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_rknight_idle_05_wav, 1.0f, G->TRUE_);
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

// vr_mg3_rknight.qc:175
void rknight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand1);
	// void() rknight_stand1 =[ $stand1, rknight_stand2 ] {ai_stand();};
	game::self ().state (0.0f, G->rknight_stand2);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:176
void rknight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand2);
	// void() rknight_stand2 =[ $stand2, rknight_stand3 ] {ai_stand();};
	game::self ().state (1.0f, G->rknight_stand3);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:177
void rknight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand3);
	// void() rknight_stand3 =[ $stand3, rknight_stand4 ] {ai_stand();};
	game::self ().state (2.0f, G->rknight_stand4);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:178
void rknight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand4);
	// void() rknight_stand4 =[ $stand4, rknight_stand5 ] {ai_stand();};
	game::self ().state (3.0f, G->rknight_stand5);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:179
void rknight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand5);
	// void() rknight_stand5 =[ $stand5, rknight_stand6 ] {ai_stand();};
	game::self ().state (4.0f, G->rknight_stand6);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:180
void rknight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand6);
	// void() rknight_stand6 =[ $stand6, rknight_stand7 ] {ai_stand();};
	game::self ().state (5.0f, G->rknight_stand7);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:181
void rknight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand7);
	// void() rknight_stand7 =[ $stand7, rknight_stand8 ] {ai_stand();};
	game::self ().state (6.0f, G->rknight_stand8);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:182
void rknight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand8);
	// void() rknight_stand8 =[ $stand8, rknight_stand9 ] {ai_stand();};
	game::self ().state (7.0f, G->rknight_stand9);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:183
void rknight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand9);
	// void() rknight_stand9 =[ $stand9, rknight_stand1 ] {ai_stand();};
	game::self ().state (8.0f, G->rknight_stand1);
	qc::ai_stand ();
}

// vr_mg3_rknight.qc:185
void rknight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk1);
	// void() rknight_walk1 =[ $walk1, rknight_walk2 ] {rk_idle_sound(); ai_walk(2);};
	game::self ().state (9.0f, G->rknight_walk2);
	qc::rk_idle_sound (game::self ());
	qc::ai_walk (2.0f);
}

// vr_mg3_rknight.qc:186
void rknight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk2);
	// void() rknight_walk2 =[ $walk2, rknight_walk3 ] {ai_walk(5);};
	game::self ().state (10.0f, G->rknight_walk3);
	qc::ai_walk (5.0f);
}

// vr_mg3_rknight.qc:187
void rknight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk3);
	// void() rknight_walk3 =[ $walk3, rknight_walk4 ] {ai_walk(5);};
	game::self ().state (11.0f, G->rknight_walk4);
	qc::ai_walk (5.0f);
}

// vr_mg3_rknight.qc:188
void rknight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk4);
	// void() rknight_walk4 =[ $walk4, rknight_walk5 ] {ai_walk(4);};
	game::self ().state (12.0f, G->rknight_walk5);
	qc::ai_walk (4.0f);
}

// vr_mg3_rknight.qc:189
void rknight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk5);
	// void() rknight_walk5 =[ $walk5, rknight_walk6 ] {ai_walk(4);};
	game::self ().state (13.0f, G->rknight_walk6);
	qc::ai_walk (4.0f);
}

// vr_mg3_rknight.qc:190
void rknight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk6);
	// void() rknight_walk6 =[ $walk6, rknight_walk7 ] {ai_walk(2);};
	game::self ().state (14.0f, G->rknight_walk7);
	qc::ai_walk (2.0f);
}

// vr_mg3_rknight.qc:191
void rknight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk7);
	// void() rknight_walk7 =[ $walk7, rknight_walk8 ] {ai_walk(2);};
	game::self ().state (15.0f, G->rknight_walk8);
	qc::ai_walk (2.0f);
}

// vr_mg3_rknight.qc:192
void rknight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk8);
	// void() rknight_walk8 =[ $walk8, rknight_walk9 ] {ai_walk(3);};
	game::self ().state (16.0f, G->rknight_walk9);
	qc::ai_walk (3.0f);
}

// vr_mg3_rknight.qc:193
void rknight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk9);
	// void() rknight_walk9 =[ $walk9, rknight_walk10 ] {ai_walk(3);};
	game::self ().state (17.0f, G->rknight_walk10);
	qc::ai_walk (3.0f);
}

// vr_mg3_rknight.qc:194
void rknight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk10);
	// void() rknight_walk10 =[ $walk10, rknight_walk11 ] {ai_walk(4);};
	game::self ().state (18.0f, G->rknight_walk11);
	qc::ai_walk (4.0f);
}

// vr_mg3_rknight.qc:195
void rknight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk11);
	// void() rknight_walk11 =[ $walk11, rknight_walk12 ] {ai_walk(3);};
	game::self ().state (19.0f, G->rknight_walk12);
	qc::ai_walk (3.0f);
}

// vr_mg3_rknight.qc:196
void rknight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk12);
	// void() rknight_walk12 =[ $walk12, rknight_walk13 ] {ai_walk(4);};
	game::self ().state (20.0f, G->rknight_walk13);
	qc::ai_walk (4.0f);
}

// vr_mg3_rknight.qc:197
void rknight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk13);
	// void() rknight_walk13 =[ $walk13, rknight_walk14 ] {ai_walk(6);};
	game::self ().state (21.0f, G->rknight_walk14);
	qc::ai_walk (6.0f);
}

// vr_mg3_rknight.qc:198
void rknight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk14);
	// void() rknight_walk14 =[ $walk14, rknight_walk15 ] {ai_walk(2);};
	game::self ().state (22.0f, G->rknight_walk15);
	qc::ai_walk (2.0f);
}

// vr_mg3_rknight.qc:199
void rknight_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk15);
	// void() rknight_walk15 =[ $walk15, rknight_walk16 ] {ai_walk(2);};
	game::self ().state (23.0f, G->rknight_walk16);
	qc::ai_walk (2.0f);
}

// vr_mg3_rknight.qc:200
void rknight_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk16);
	// void() rknight_walk16 =[ $walk16, rknight_walk17 ] {ai_walk(4);};
	game::self ().state (24.0f, G->rknight_walk17);
	qc::ai_walk (4.0f);
}

// vr_mg3_rknight.qc:201
void rknight_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk17);
	// void() rknight_walk17 =[ $walk17, rknight_walk18 ] {ai_walk(3);};
	game::self ().state (25.0f, G->rknight_walk18);
	qc::ai_walk (3.0f);
}

// vr_mg3_rknight.qc:202
void rknight_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk18);
	// void() rknight_walk18 =[ $walk18, rknight_walk19 ] {ai_walk(3);};
	game::self ().state (26.0f, G->rknight_walk19);
	qc::ai_walk (3.0f);
}

// vr_mg3_rknight.qc:203
void rknight_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk19);
	// void() rknight_walk19 =[ $walk19, rknight_walk20 ] {ai_walk(3);};
	game::self ().state (27.0f, G->rknight_walk20);
	qc::ai_walk (3.0f);
}

// vr_mg3_rknight.qc:204
void rknight_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk20);
	// void() rknight_walk20 =[ $walk20, rknight_walk1 ] {ai_walk(2);};
	game::self ().state (28.0f, G->rknight_walk1);
	qc::ai_walk (2.0f);
}

// vr_mg3_rknight.qc:207
void rknight_runb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb1);
	// void() rknight_runb1 =[ $walk1, rknight_runb2 ] {rk_idle_sound(); ai_run(2);};
	game::self ().state (9.0f, G->rknight_runb2);
	qc::rk_idle_sound (game::self ());
	qc::ai_run (2.0f);
}

// vr_mg3_rknight.qc:208
void rknight_runb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb2);
	// void() rknight_runb2 =[ $walk2, rknight_runb3 ] {ai_run(5);};
	game::self ().state (10.0f, G->rknight_runb3);
	qc::ai_run (5.0f);
}

// vr_mg3_rknight.qc:209
void rknight_runb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb3);
	// void() rknight_runb3 =[ $walk3, rknight_runb4 ] {ai_run(5);};
	game::self ().state (11.0f, G->rknight_runb4);
	qc::ai_run (5.0f);
}

// vr_mg3_rknight.qc:210
void rknight_runb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb4);
	// void() rknight_runb4 =[ $walk4, rknight_runb5 ] {ai_run(4);};
	game::self ().state (12.0f, G->rknight_runb5);
	qc::ai_run (4.0f);
}

// vr_mg3_rknight.qc:211
void rknight_runb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb5);
	// void() rknight_runb5 =[ $walk5, rknight_runb6 ] {ai_run(4);};
	game::self ().state (13.0f, G->rknight_runb6);
	qc::ai_run (4.0f);
}

// vr_mg3_rknight.qc:212
void rknight_runb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb6);
	// void() rknight_runb6 =[ $walk6, rknight_runb7 ] {ai_run(2);};
	game::self ().state (14.0f, G->rknight_runb7);
	qc::ai_run (2.0f);
}

// vr_mg3_rknight.qc:213
void rknight_runb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb7);
	// void() rknight_runb7 =[ $walk7, rknight_runb8 ] {ai_run(2);};
	game::self ().state (15.0f, G->rknight_runb8);
	qc::ai_run (2.0f);
}

// vr_mg3_rknight.qc:214
void rknight_runb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb8);
	// void() rknight_runb8 =[ $walk8, rknight_runb9 ] {ai_run(3);};
	game::self ().state (16.0f, G->rknight_runb9);
	qc::ai_run (3.0f);
}

// vr_mg3_rknight.qc:215
void rknight_runb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb9);
	// void() rknight_runb9 =[ $walk9, rknight_runb10 ] {ai_run(3);};
	game::self ().state (17.0f, G->rknight_runb10);
	qc::ai_run (3.0f);
}

// vr_mg3_rknight.qc:216
void rknight_runb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb10);
	// void() rknight_runb10 =[ $walk10, rknight_runb11 ] {ai_run(4);};
	game::self ().state (18.0f, G->rknight_runb11);
	qc::ai_run (4.0f);
}

// vr_mg3_rknight.qc:217
void rknight_runb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb11);
	// void() rknight_runb11 =[ $walk11, rknight_runb12 ] {ai_run(3);};
	game::self ().state (19.0f, G->rknight_runb12);
	qc::ai_run (3.0f);
}

// vr_mg3_rknight.qc:218
void rknight_runb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb12);
	// void() rknight_runb12 =[ $walk12, rknight_runb13 ] {ai_run(4);};
	game::self ().state (20.0f, G->rknight_runb13);
	qc::ai_run (4.0f);
}

// vr_mg3_rknight.qc:219
void rknight_runb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb13);
	// void() rknight_runb13 =[ $walk13, rknight_runb14 ] {ai_run(6);};
	game::self ().state (21.0f, G->rknight_runb14);
	qc::ai_run (6.0f);
}

// vr_mg3_rknight.qc:220
void rknight_runb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb14);
	// void() rknight_runb14 =[ $walk14, rknight_runb15 ] {ai_run(2);};
	game::self ().state (22.0f, G->rknight_runb15);
	qc::ai_run (2.0f);
}

// vr_mg3_rknight.qc:221
void rknight_runb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb15);
	// void() rknight_runb15 =[ $walk15, rknight_runb16 ] {ai_run(2);};
	game::self ().state (23.0f, G->rknight_runb16);
	qc::ai_run (2.0f);
}

// vr_mg3_rknight.qc:222
void rknight_runb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb16);
	// void() rknight_runb16 =[ $walk16, rknight_runb17 ] {ai_run(4);};
	game::self ().state (24.0f, G->rknight_runb17);
	qc::ai_run (4.0f);
}

// vr_mg3_rknight.qc:223
void rknight_runb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb17);
	// void() rknight_runb17 =[ $walk17, rknight_runb18 ] {ai_run(3);};
	game::self ().state (25.0f, G->rknight_runb18);
	qc::ai_run (3.0f);
}

// vr_mg3_rknight.qc:224
void rknight_runb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb18);
	// void() rknight_runb18 =[ $walk18, rknight_runb19 ] {ai_run(3);};
	game::self ().state (26.0f, G->rknight_runb19);
	qc::ai_run (3.0f);
}

// vr_mg3_rknight.qc:225
void rknight_runb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb19);
	// void() rknight_runb19 =[ $walk19, rknight_runb20 ] {ai_run(3);};
	game::self ().state (27.0f, G->rknight_runb20);
	qc::ai_run (3.0f);
}

// vr_mg3_rknight.qc:226
void rknight_runb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb20);
	// void() rknight_runb20 =[ $walk20, rknight_runb1 ] {ai_run(2);};
	game::self ().state (28.0f, G->rknight_runb1);
	qc::ai_run (2.0f);
}

// vr_mg3_rknight.qc:228
void rknight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run1);
	// void() rknight_run1 =[ $run1, rknight_run2 ] {rk_idle_sound(); ai_run(20);};
	game::self ().state (29.0f, G->rknight_run2);
	qc::rk_idle_sound (game::self ());
	qc::ai_run (20.0f);
}

// vr_mg3_rknight.qc:229
void rknight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run2);
	// void() rknight_run2 =[ $run2, rknight_run3 ] {ai_run(25);};
	game::self ().state (30.0f, G->rknight_run3);
	qc::ai_run (25.0f);
}

// vr_mg3_rknight.qc:230
void rknight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run3);
	// void() rknight_run3 =[ $run3, rknight_run4 ] {ai_run(18);};
	game::self ().state (31.0f, G->rknight_run4);
	qc::ai_run (18.0f);
}

// vr_mg3_rknight.qc:231
void rknight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run4);
	// void() rknight_run4 =[ $run4, rknight_run5 ] {ai_run(16);};
	game::self ().state (32.0f, G->rknight_run5);
	qc::ai_run (16.0f);
}

// vr_mg3_rknight.qc:232
void rknight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run5);
	// void() rknight_run5 =[ $run5, rknight_run6 ] {ai_run(14);};
	game::self ().state (33.0f, G->rknight_run6);
	qc::ai_run (14.0f);
}

// vr_mg3_rknight.qc:233
void rknight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run6);
	// void() rknight_run6 =[ $run6, rknight_run7 ] {ai_run(25);};
	game::self ().state (34.0f, G->rknight_run7);
	qc::ai_run (25.0f);
}

// vr_mg3_rknight.qc:234
void rknight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run7);
	// void() rknight_run7 =[ $run7, rknight_run8 ] {ai_run(21);};
	game::self ().state (35.0f, G->rknight_run8);
	qc::ai_run (21.0f);
}

// vr_mg3_rknight.qc:235
void rknight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run8);
	// void() rknight_run8 =[ $run8, rknight_run1 ] {ai_run(13);};
	game::self ().state (36.0f, G->rknight_run1);
	qc::ai_run (13.0f);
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
		qc::rknight_runb1 ();
		// };
		return;
	}
	// rknight_run1();
	qc::rknight_run1 ();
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
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_rknight_pain_01_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(r < 0.6) { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_02.wav", 1, ATTN_NORM); }
	if (r < 0.600000024f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_rknight_pain_02_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_03.wav", 1, ATTN_NORM); }
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::owned_mg3_rknight_pain_03_wav, 1.0f, G->TRUE_);
	// };
}

// vr_mg3_rknight.qc:259
void rknight_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain1);
	// void() rknight_pain1 =[ $pain1, rknight_pain2 ] {rknight_pain_sound();};
	self.state (37.0f, G->rknight_pain2);
	qc::rknight_pain_sound (self);
}

// vr_mg3_rknight.qc:260
void rknight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain2);
	// void() rknight_pain2 =[ $pain2, rknight_pain3 ] {};
	game::self ().state (38.0f, G->rknight_pain3);
}

// vr_mg3_rknight.qc:261
void rknight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain3);
	// void() rknight_pain3 =[ $pain3, rknight_pain4 ] {};
	game::self ().state (39.0f, G->rknight_pain4);
}

// vr_mg3_rknight.qc:262
void rknight_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain4);
	// void() rknight_pain4 =[ $pain4, rknight_pain5 ] {};
	game::self ().state (40.0f, G->rknight_pain5);
}

// vr_mg3_rknight.qc:263
void rknight_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain5);
	// void() rknight_pain5 =[ $pain5, rknight_run ] {};
	game::self ().state (41.0f, G->rknight_run);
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
		qc::rknight_pain1 (self);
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
	qc::rknight_pain1 (self);
	// };
}

// vr_mg3_rknight.qc:287
void rknight_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die1);
	// void() rknight_die1 =[ $death1, rknight_die2 ] {ai_forward(10);};
	self.state (42.0f, G->rknight_die2);
	qc::ai_forward (self, 10.0f);
}

// vr_mg3_rknight.qc:288
void rknight_die2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die2);
	// void() rknight_die2 =[ $death2, rknight_die3 ] {ai_forward(8);};
	self.state (43.0f, G->rknight_die3);
	qc::ai_forward (self, 8.0f);
}

// vr_mg3_rknight.qc:289
void rknight_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die3);
	// void() rknight_die3 =[ $death3, rknight_die4 ] {self.solid = SOLID_NOT; ai_forward(7);};
	self.state (44.0f, G->rknight_die4);
	self.set (&qfields::solid, 0.0f);
	qc::ai_forward (self, 7.0f);
}

// vr_mg3_rknight.qc:290
void rknight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die4);
	// void() rknight_die4 =[ $death4, rknight_die5 ] {};
	game::self ().state (45.0f, G->rknight_die5);
}

// vr_mg3_rknight.qc:291
void rknight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die5);
	// void() rknight_die5 =[ $death5, rknight_die6 ] {};
	game::self ().state (46.0f, G->rknight_die6);
}

// vr_mg3_rknight.qc:292
void rknight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die6);
	// void() rknight_die6 =[ $death6, rknight_die7 ] {};
	game::self ().state (47.0f, G->rknight_die7);
}

// vr_mg3_rknight.qc:293
void rknight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die7);
	// void() rknight_die7 =[ $death7, rknight_die8 ] {};
	game::self ().state (48.0f, G->rknight_die8);
}

// vr_mg3_rknight.qc:294
void rknight_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die8);
	// void() rknight_die8 =[ $death8, rknight_die9 ] {ai_forward(10);};
	self.state (49.0f, G->rknight_die9);
	qc::ai_forward (self, 10.0f);
}

// vr_mg3_rknight.qc:295
void rknight_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die9);
	// void() rknight_die9 =[ $death9, rknight_die10 ] {ai_forward(11);};
	self.state (50.0f, G->rknight_die10);
	qc::ai_forward (self, 11.0f);
}

// vr_mg3_rknight.qc:296
void rknight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die10);
	// void() rknight_die10 =[ $death10, rknight_die11 ] {};
	game::self ().state (51.0f, G->rknight_die11);
}

// vr_mg3_rknight.qc:297
void rknight_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die11);
	// void() rknight_die11 =[ $death11, rknight_die12 ] {};
	game::self ().state (52.0f, G->rknight_die12);
}

// vr_mg3_rknight.qc:298
void rknight_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die12);
	// void() rknight_die12 =[ $death12, rknight_die12 ] {monster_check_remove_corpse();};
	game::self ().state (53.0f, G->rknight_die12);
	qc::monster_check_remove_corpse ();
}

// vr_mg3_rknight.qc:300
void rknight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb1);
	// void() rknight_dieb1 =[ $deathb1, rknight_dieb2 ] {};
	game::self ().state (54.0f, G->rknight_dieb2);
}

// vr_mg3_rknight.qc:301
void rknight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb2);
	// void() rknight_dieb2 =[ $deathb2, rknight_dieb3 ] {};
	game::self ().state (55.0f, G->rknight_dieb3);
}

// vr_mg3_rknight.qc:302
void rknight_dieb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb3);
	// void() rknight_dieb3 =[ $deathb3, rknight_dieb4 ] {self.solid = SOLID_NOT;};
	self.state (56.0f, G->rknight_dieb4);
	self.set (&qfields::solid, 0.0f);
}

// vr_mg3_rknight.qc:303
void rknight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb4);
	// void() rknight_dieb4 =[ $deathb4, rknight_dieb5 ] {};
	game::self ().state (57.0f, G->rknight_dieb5);
}

// vr_mg3_rknight.qc:304
void rknight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb5);
	// void() rknight_dieb5 =[ $deathb5, rknight_dieb6 ] {};
	game::self ().state (58.0f, G->rknight_dieb6);
}

// vr_mg3_rknight.qc:305
void rknight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb6);
	// void() rknight_dieb6 =[ $deathb6, rknight_dieb7 ] {};
	game::self ().state (59.0f, G->rknight_dieb7);
}

// vr_mg3_rknight.qc:306
void rknight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb7);
	// void() rknight_dieb7 =[ $deathb7, rknight_dieb8 ] {};
	game::self ().state (60.0f, G->rknight_dieb8);
}

// vr_mg3_rknight.qc:307
void rknight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb8);
	// void() rknight_dieb8 =[ $deathb8, rknight_dieb9 ] {};
	game::self ().state (61.0f, G->rknight_dieb9);
}

// vr_mg3_rknight.qc:308
void rknight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb9);
	// void() rknight_dieb9 =[ $deathb9, rknight_dieb9 ] {monster_check_remove_corpse();};
	game::self ().state (62.0f, G->rknight_dieb9);
	qc::monster_check_remove_corpse ();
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
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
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
	qc::sound (self, G->VR_ATT_DAGGER_, Str (ternary), 1.0f, G->TRUE_);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// rknight_die1();
		qc::rknight_die1 (self);
		// };
		return;
	}
	// rknight_dieb1();
	qc::rknight_dieb1 ();
	// };
}

// vr_mg3_rknight.qc:334
void rknight_magica1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica1);
	// void() rknight_magica1 =[ $magica1, rknight_magica2 ] {ai_face();};
	self.state (79.0f, G->rknight_magica2);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:335
void rknight_magica2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica2);
	// void() rknight_magica2 =[ $magica2, rknight_magica3 ] {ai_face();};
	self.state (80.0f, G->rknight_magica3);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:336
void rknight_magica3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica3);
	// void() rknight_magica3 =[ $magica3, rknight_magica4 ] {ai_face();};
	self.state (81.0f, G->rknight_magica4);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:337
void rknight_magica4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica4);
	// void() rknight_magica4 =[ $magica4, rknight_magica5 ] {ai_face();};
	self.state (82.0f, G->rknight_magica5);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:338
void rknight_magica5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica5);
	// void() rknight_magica5 =[ $magica5, rknight_magica6 ] {ai_face();};
	self.state (83.0f, G->rknight_magica6);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:339
void rknight_magica6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica6);
	// void() rknight_magica6 =[ $magica6, rknight_magica7 ] {ai_face();};
	self.state (84.0f, G->rknight_magica7);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:340
void rknight_magica7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica7);
	// void() rknight_magica7 =[ $magica7, rknight_magica8 ] {ai_face();};
	self.state (85.0f, G->rknight_magica8);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:341
void rknight_magica8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica8);
	bool t0;
	// void() rknight_magica8 =[ $magica8, rknight_magica9 ] {
	game::self ().state (86.0f, G->rknight_magica9);
	// if(VR_AimCone_Wait(rknight_magica8, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->rknight_magica8, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face(); rknight_shot(1.5, 1);};
	qc::ai_face (game::self ());
	qc::rknight_shot (1.5f, 1.0f);
}

// vr_mg3_rknight.qc:344
void rknight_magica9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica9);
	// void() rknight_magica9 =[ $magica9, rknight_magica10 ] {ai_face(); rknight_shot(0.5, 1);};
	game::self ().state (87.0f, G->rknight_magica10);
	qc::ai_face (game::self ());
	qc::rknight_shot (0.5f, 1.0f);
}

// vr_mg3_rknight.qc:345
void rknight_magica10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica10);
	// void() rknight_magica10 =[ $magica10, rknight_magica11 ] {ai_face(); rknight_shot(-0.5, 1);};
	game::self ().state (88.0f, G->rknight_magica11);
	qc::ai_face (game::self ());
	qc::rknight_shot (-0.5f, 1.0f);
}

// vr_mg3_rknight.qc:346
void rknight_magica11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica11);
	// void() rknight_magica11 =[ $magica11, rknight_magica12 ] {ai_face(); rknight_shot(-1.5, 1);};
	game::self ().state (89.0f, G->rknight_magica12);
	qc::ai_face (game::self ());
	qc::rknight_shot (-1.5f, 1.0f);
}

// vr_mg3_rknight.qc:347
void rknight_magica12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica12);
	// void() rknight_magica12 =[ $magica12, rknight_magica13 ] {ai_face(); rknight_shot(-2.5, 1);};
	game::self ().state (90.0f, G->rknight_magica13);
	qc::ai_face (game::self ());
	qc::rknight_shot (-2.5f, 1.0f);
}

// vr_mg3_rknight.qc:348
void rknight_magica13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica13);
	// void() rknight_magica13 =[ $magica13, rknight_magica14 ] {ai_face();};
	self.state (91.0f, G->rknight_magica14);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:349
void rknight_magica14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica14);
	// void() rknight_magica14 =[ $magica14, rknight_run ] {ai_face();};
	self.state (92.0f, G->rknight_run);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:351
void rknight_magicb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb1);
	// void() rknight_magicb1 =[ $magicb1, rknight_magicb2 ] {ai_face();};
	self.state (93.0f, G->rknight_magicb2);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:352
void rknight_magicb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb2);
	// void() rknight_magicb2 =[ $magicb2, rknight_magicb3 ] {ai_face();};
	self.state (94.0f, G->rknight_magicb3);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:353
void rknight_magicb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb3);
	// void() rknight_magicb3 =[ $magicb3, rknight_magicb4 ] {ai_face();};
	self.state (95.0f, G->rknight_magicb4);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:354
void rknight_magicb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb4);
	// void() rknight_magicb4 =[ $magicb4, rknight_magicb5 ] {ai_face();};
	self.state (96.0f, G->rknight_magicb5);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:355
void rknight_magicb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb5);
	// void() rknight_magicb5 =[ $magicb5, rknight_magicb6 ] {ai_face();};
	self.state (97.0f, G->rknight_magicb6);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:356
void rknight_magicb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb6);
	float t0;
	// void() rknight_magicb6 =[ $magicb6, rknight_magicb7 ] {ai_face(); self.ammo_nails = floor(random() * 8 + 0.5);};
	self.state (98.0f, G->rknight_magicb7);
	qc::ai_face (self);
	t0 = qbi::random () * 8.0f;
	self.set (&qfields::ammo_nails, qbi::floor (t0 + 0.5f));
}

// vr_mg3_rknight.qc:357
void rknight_magicb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb7);
	bool t0;
	// void() rknight_magicb7 =[ $magicb7, rknight_magicb8 ] {
	game::self ().state (99.0f, G->rknight_magicb8);
	// if(VR_AimCone_Wait(rknight_magicb7, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->rknight_magicb7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face(); rknight_shot(-2, 2);};
	qc::ai_face (game::self ());
	qc::rknight_shot (-2.0f, 2.0f);
}

// vr_mg3_rknight.qc:360
void rknight_magicb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb8);
	// void() rknight_magicb8 =[ $magicb8, rknight_magicb9 ] {ai_face(); rknight_shot(-1, 2);};
	game::self ().state (100.0f, G->rknight_magicb9);
	qc::ai_face (game::self ());
	qc::rknight_shot (-1.0f, 2.0f);
}

// vr_mg3_rknight.qc:361
void rknight_magicb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb9);
	// void() rknight_magicb9 =[ $magicb9, rknight_magicb10 ] {ai_face(); rknight_shot(0, 2);};
	game::self ().state (101.0f, G->rknight_magicb10);
	qc::ai_face (game::self ());
	qc::rknight_shot (0.0f, 2.0f);
}

// vr_mg3_rknight.qc:362
void rknight_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb10);
	// void() rknight_magicb10 =[ $magicb10, rknight_magicb11 ] {ai_face(); rknight_shot(1, 2);};
	game::self ().state (102.0f, G->rknight_magicb11);
	qc::ai_face (game::self ());
	qc::rknight_shot (1.0f, 2.0f);
}

// vr_mg3_rknight.qc:363
void rknight_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb11);
	// void() rknight_magicb11 =[ $magicb11, rknight_magicb12 ] {ai_face(); rknight_shot(2, 2);};
	game::self ().state (103.0f, G->rknight_magicb12);
	qc::ai_face (game::self ());
	qc::rknight_shot (2.0f, 2.0f);
}

// vr_mg3_rknight.qc:364
void rknight_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb12);
	const Ent self = game::self ();
	// void() rknight_magicb12 =[ $magicb12, rknight_magicb13 ]
	self.state (104.0f, G->rknight_magicb13);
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

// vr_mg3_rknight.qc:374
void rknight_magicb13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb13);
	// void() rknight_magicb13 =[ $magicb13, rknight_run ] {ai_face();};
	self.state (105.0f, G->rknight_run);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:376
void rknight_magicc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc1);
	// void() rknight_magicc1 =[ $magicc1, rknight_magicc2 ] {ai_face();};
	self.state (155.0f, G->rknight_magicc2);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:377
void rknight_magicc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc2);
	// void() rknight_magicc2 =[ $magicc2, rknight_magicc3 ] {ai_face();};
	self.state (156.0f, G->rknight_magicc3);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:378
void rknight_magicc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc3);
	// void() rknight_magicc3 =[ $magicc3, rknight_magicc4 ] {ai_face();};
	self.state (157.0f, G->rknight_magicc4);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:379
void rknight_magicc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc4);
	// void() rknight_magicc4 =[ $magicc4, rknight_magicc5 ] {ai_face();};
	self.state (158.0f, G->rknight_magicc5);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:380
void rknight_magicc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc5);
	// void() rknight_magicc5 =[ $magicc5, rknight_magicc6 ] {ai_face();};
	self.state (159.0f, G->rknight_magicc6);
	qc::ai_face (self);
}

// vr_mg3_rknight.qc:381
void rknight_magicc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc6);
	bool t0;
	// void() rknight_magicc6 =[ $magicc6, rknight_magicc7 ] {
	game::self ().state (160.0f, G->rknight_magicc7);
	// if(VR_AimCone_Wait(rknight_magicc6, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->rknight_magicc6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// rknight_shot(-2, 0);};
	qc::rknight_shot (-2.0f, 0.0f);
}

// vr_mg3_rknight.qc:384
void rknight_magicc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc7);
	// void() rknight_magicc7 =[ $magicc7, rknight_magicc8 ] {rknight_shot(-1, 0);};
	game::self ().state (161.0f, G->rknight_magicc8);
	qc::rknight_shot (-1.0f, 0.0f);
}

// vr_mg3_rknight.qc:385
void rknight_magicc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc8);
	// void() rknight_magicc8 =[ $magicc8, rknight_magicc9 ] {rknight_shot(0, 0);};
	game::self ().state (162.0f, G->rknight_magicc9);
	qc::rknight_shot (0.0f, 0.0f);
}

// vr_mg3_rknight.qc:386
void rknight_magicc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc9);
	// void() rknight_magicc9 =[ $magicc9, rknight_magicc10 ] {rknight_shot(1, 0);};
	game::self ().state (163.0f, G->rknight_magicc10);
	qc::rknight_shot (1.0f, 0.0f);
}

// vr_mg3_rknight.qc:387
void rknight_magicc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc10);
	// void() rknight_magicc10 =[ $magicc10, rknight_magicc11 ] {rknight_shot(2, 0);};
	game::self ().state (164.0f, G->rknight_magicc11);
	qc::rknight_shot (2.0f, 0.0f);
}

// vr_mg3_rknight.qc:388
void rknight_magicc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc11);
	// void() rknight_magicc11 =[ $magicc11, rknight_run ] {rknight_shot(3, 0);};
	game::self ().state (165.0f, G->rknight_run);
	qc::rknight_shot (3.0f, 0.0f);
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
		qc::rknight_magicb1 (self);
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
		qc::rknight_magica1 (self);
		// };
		return;
	}
	// rknight_magicc1();
	qc::rknight_magicc1 (self);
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
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, MG3_RKNIGHT_MDL);
	bi::setmodel (self, Str (G->MG3_RKNIGHT_MDL_));
	// setsize(self, '-12 -12 -24', '12 12 36'); // (the death knight's)
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 36.0f));
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}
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
void rknight_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand1 ();
	QCPP_DONEG ();
}
void rknight_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand2 ();
	QCPP_DONEG ();
}
void rknight_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand3 ();
	QCPP_DONEG ();
}
void rknight_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand4 ();
	QCPP_DONEG ();
}
void rknight_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand5 ();
	QCPP_DONEG ();
}
void rknight_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand6 ();
	QCPP_DONEG ();
}
void rknight_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand7 ();
	QCPP_DONEG ();
}
void rknight_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand8 ();
	QCPP_DONEG ();
}
void rknight_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_stand9 ();
	QCPP_DONEG ();
}
void rknight_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk1 ();
	QCPP_DONEG ();
}
void rknight_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk2 ();
	QCPP_DONEG ();
}
void rknight_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk3 ();
	QCPP_DONEG ();
}
void rknight_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk4 ();
	QCPP_DONEG ();
}
void rknight_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk5 ();
	QCPP_DONEG ();
}
void rknight_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk6 ();
	QCPP_DONEG ();
}
void rknight_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk7 ();
	QCPP_DONEG ();
}
void rknight_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk8 ();
	QCPP_DONEG ();
}
void rknight_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk9 ();
	QCPP_DONEG ();
}
void rknight_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk10 ();
	QCPP_DONEG ();
}
void rknight_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk11 ();
	QCPP_DONEG ();
}
void rknight_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk12 ();
	QCPP_DONEG ();
}
void rknight_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk13 ();
	QCPP_DONEG ();
}
void rknight_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk14 ();
	QCPP_DONEG ();
}
void rknight_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk15 ();
	QCPP_DONEG ();
}
void rknight_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk16 ();
	QCPP_DONEG ();
}
void rknight_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk17 ();
	QCPP_DONEG ();
}
void rknight_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk18 ();
	QCPP_DONEG ();
}
void rknight_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk19 ();
	QCPP_DONEG ();
}
void rknight_walk20 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_walk20 ();
	QCPP_DONEG ();
}
void rknight_runb1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb1 ();
	QCPP_DONEG ();
}
void rknight_runb2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb2 ();
	QCPP_DONEG ();
}
void rknight_runb3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb3 ();
	QCPP_DONEG ();
}
void rknight_runb4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb4 ();
	QCPP_DONEG ();
}
void rknight_runb5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb5 ();
	QCPP_DONEG ();
}
void rknight_runb6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb6 ();
	QCPP_DONEG ();
}
void rknight_runb7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb7 ();
	QCPP_DONEG ();
}
void rknight_runb8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb8 ();
	QCPP_DONEG ();
}
void rknight_runb9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb9 ();
	QCPP_DONEG ();
}
void rknight_runb10 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb10 ();
	QCPP_DONEG ();
}
void rknight_runb11 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb11 ();
	QCPP_DONEG ();
}
void rknight_runb12 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb12 ();
	QCPP_DONEG ();
}
void rknight_runb13 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb13 ();
	QCPP_DONEG ();
}
void rknight_runb14 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb14 ();
	QCPP_DONEG ();
}
void rknight_runb15 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb15 ();
	QCPP_DONEG ();
}
void rknight_runb16 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb16 ();
	QCPP_DONEG ();
}
void rknight_runb17 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb17 ();
	QCPP_DONEG ();
}
void rknight_runb18 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb18 ();
	QCPP_DONEG ();
}
void rknight_runb19 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb19 ();
	QCPP_DONEG ();
}
void rknight_runb20 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_runb20 ();
	QCPP_DONEG ();
}
void rknight_run1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run1 ();
	QCPP_DONEG ();
}
void rknight_run2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run2 ();
	QCPP_DONEG ();
}
void rknight_run3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run3 ();
	QCPP_DONEG ();
}
void rknight_run4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run4 ();
	QCPP_DONEG ();
}
void rknight_run5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run5 ();
	QCPP_DONEG ();
}
void rknight_run6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run6 ();
	QCPP_DONEG ();
}
void rknight_run7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run7 ();
	QCPP_DONEG ();
}
void rknight_run8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_run8 ();
	QCPP_DONEG ();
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
void rknight_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain1 (game::self ());
	QCPP_DONEG ();
}
void rknight_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain2 ();
	QCPP_DONEG ();
}
void rknight_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain3 ();
	QCPP_DONEG ();
}
void rknight_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain4 ();
	QCPP_DONEG ();
}
void rknight_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain5 ();
	QCPP_DONEG ();
}
void rknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::rknight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void rknight_die1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die1 (game::self ());
	QCPP_DONEG ();
}
void rknight_die2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die2 (game::self ());
	QCPP_DONEG ();
}
void rknight_die3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die3 (game::self ());
	QCPP_DONEG ();
}
void rknight_die4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die4 ();
	QCPP_DONEG ();
}
void rknight_die5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die5 ();
	QCPP_DONEG ();
}
void rknight_die6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die6 ();
	QCPP_DONEG ();
}
void rknight_die7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die7 ();
	QCPP_DONEG ();
}
void rknight_die8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die8 (game::self ());
	QCPP_DONEG ();
}
void rknight_die9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die9 (game::self ());
	QCPP_DONEG ();
}
void rknight_die10 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die10 ();
	QCPP_DONEG ();
}
void rknight_die11 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die11 ();
	QCPP_DONEG ();
}
void rknight_die12 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die12 ();
	QCPP_DONEG ();
}
void rknight_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb1 ();
	QCPP_DONEG ();
}
void rknight_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb2 ();
	QCPP_DONEG ();
}
void rknight_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb3 (game::self ());
	QCPP_DONEG ();
}
void rknight_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb4 ();
	QCPP_DONEG ();
}
void rknight_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb5 ();
	QCPP_DONEG ();
}
void rknight_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb6 ();
	QCPP_DONEG ();
}
void rknight_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb7 ();
	QCPP_DONEG ();
}
void rknight_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb8 ();
	QCPP_DONEG ();
}
void rknight_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_dieb9 ();
	QCPP_DONEG ();
}
void rknight_die ()
{
	float* const qg = qcvm->globals;
	qc::rknight_die (game::self ());
	QCPP_DONEG ();
}
void rknight_magica1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica1 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica2 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica3 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica4 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica5 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica6 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica7 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica8 ();
	QCPP_DONEG ();
}
void rknight_magica9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica9 ();
	QCPP_DONEG ();
}
void rknight_magica10 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica10 ();
	QCPP_DONEG ();
}
void rknight_magica11 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica11 ();
	QCPP_DONEG ();
}
void rknight_magica12 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica12 ();
	QCPP_DONEG ();
}
void rknight_magica13 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica13 (game::self ());
	QCPP_DONEG ();
}
void rknight_magica14 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magica14 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb1 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb2 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb3 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb4 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb5 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb6 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicb7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb7 ();
	QCPP_DONEG ();
}
void rknight_magicb8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb8 ();
	QCPP_DONEG ();
}
void rknight_magicb9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb9 ();
	QCPP_DONEG ();
}
void rknight_magicb10 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb10 ();
	QCPP_DONEG ();
}
void rknight_magicb11 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb11 ();
	QCPP_DONEG ();
}
void rknight_magicb12 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb12 ();
	QCPP_DONEG ();
}
void rknight_magicb13 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicb13 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicc1 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc1 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicc2 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc2 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicc3 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc3 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicc4 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc4 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicc5 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc5 (game::self ());
	QCPP_DONEG ();
}
void rknight_magicc6 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc6 ();
	QCPP_DONEG ();
}
void rknight_magicc7 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc7 ();
	QCPP_DONEG ();
}
void rknight_magicc8 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc8 ();
	QCPP_DONEG ();
}
void rknight_magicc9 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc9 ();
	QCPP_DONEG ();
}
void rknight_magicc10 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc10 ();
	QCPP_DONEG ();
}
void rknight_magicc11 ()
{
	float* const qg = qcvm->globals;
	qc::rknight_magicc11 ();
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
