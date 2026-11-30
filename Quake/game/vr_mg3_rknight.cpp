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
constexpr int fileexists = 301;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_rknight.qc:83
float MG3_RKnight_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RKnight_Available, 2);
	float t0;
	// float() MG3_RKnight_Available = { return fileexists(MG3_RKNIGHT_MDL) && fileexists(MG3_DIAMOND_MDL); };
	t0 = QBUILTINF(qb::fileexists, G->MG3_RKNIGHT_MDL_);
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, G->MG3_DIAMOND_MDL_);
	}
	return t0 && F(OFS_RETURN);
}

// vr_mg3_rknight.qc:86
void MG3_RKnight_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RKnight_Precache, 2);
	// precache_model(MG3_RKNIGHT_MDL);
	I(OFS_PARM0) = G->MG3_RKNIGHT_MDL_;
	QCPP_BUILTIN(401750, 1, 19); // precache_model
	// precache_model(MG3_DIAMOND_MDL);
	I(OFS_PARM0) = G->MG3_DIAMOND_MDL_;
	QCPP_BUILTIN(401752, 1, 19); // precache_model
	// precache_model("progs/h_hellkn.mdl");
	I(OFS_PARM0) = QSTR(53710, "progs/h_hellkn.mdl");
	QCPP_BUILTIN(401754, 1, 19); // precache_model
	// precache_sound("hknight/attack1.wav");
	I(OFS_PARM0) = QSTR(55561, "hknight/attack1.wav");
	QCPP_BUILTIN(401756, 1, 18); // precache_sound
	// precache_sound("hknight/hit.wav");
	I(OFS_PARM0) = QSTR(55564, "hknight/hit.wav");
	QCPP_BUILTIN(401758, 1, 18); // precache_sound
	// precache_sound("player/udeath.wav");
	I(OFS_PARM0) = QSTR(53745, "player/udeath.wav");
	QCPP_BUILTIN(401760, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/idle_02.wav");
	I(OFS_PARM0) = QSTR(63001, "owned/mg3/rknight/idle_02.wav");
	QCPP_BUILTIN(401762, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/idle_03.wav");
	I(OFS_PARM0) = QSTR(63002, "owned/mg3/rknight/idle_03.wav");
	QCPP_BUILTIN(401764, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/idle_05.wav");
	I(OFS_PARM0) = QSTR(63003, "owned/mg3/rknight/idle_05.wav");
	QCPP_BUILTIN(401766, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/death_01.wav");
	I(OFS_PARM0) = QSTR(63004, "owned/mg3/rknight/death_01.wav");
	QCPP_BUILTIN(401768, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/death_02.wav");
	I(OFS_PARM0) = QSTR(63005, "owned/mg3/rknight/death_02.wav");
	QCPP_BUILTIN(401770, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/sight_01.wav");
	I(OFS_PARM0) = QSTR(63006, "owned/mg3/rknight/sight_01.wav");
	QCPP_BUILTIN(401772, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/sight_03.wav");
	I(OFS_PARM0) = QSTR(63007, "owned/mg3/rknight/sight_03.wav");
	QCPP_BUILTIN(401774, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/pain_01.wav");
	I(OFS_PARM0) = QSTR(63008, "owned/mg3/rknight/pain_01.wav");
	QCPP_BUILTIN(401776, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/pain_02.wav");
	I(OFS_PARM0) = QSTR(63009, "owned/mg3/rknight/pain_02.wav");
	QCPP_BUILTIN(401778, 1, 18); // precache_sound
	// precache_sound("owned/mg3/rknight/pain_03.wav");
	I(OFS_PARM0) = QSTR(63010, "owned/mg3/rknight/pain_03.wav");
	QCPP_BUILTIN(401780, 1, 18); // precache_sound
	// };
}

// vr_mg3_rknight.qc:111
void rknight_shot (float xOffset, float xVariant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_shot, 1);
	const Ent self = game::self ();
	float nudge, ternary, t4, t5;
	int newmis;
	glm::vec3 org, vec, offang, v0;
	// if(!xVariant)
	if (!QI(xVariant))
	{
		// vector offang = vectoangles(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
		offang = QBUILTINV(qb::vectoangles, QV(OFS_RETURN) - self->origin);
		// offang_y = offang_y + xOffset * 6;
		offang.y = offang.y + (xOffset * 6.0f);
		// makevectors(offang);
		QBUILTIN(qb::makevectors, offang);
		// org = self.origin + self.mins + self.size * 0.5 + v_forward * 20;
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		org = v0 + (G->v_forward * 20.0f);
		// vec = normalize(v_forward);
		vec = qbi::normalize(G->v_forward);
		// vec_z = 0 - vec_z + (random() - 0.5) * 0.1;
		t4 = 0.0f - vec.z;
		t5 = qbi::random() - 0.5f;
		vec.z = t4 + (t5 * 0.100000001f);
		// else
		// makevectors(self.angles);
	}
	else
	{
		QBUILTIN(qb::makevectors, self->angles);
		// org = self.origin + self.mins + self.size * 0.5 + v_forward * 10;
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		org = v0 + (G->v_forward * 10.0f);
		// vec = normalize(VR_AI_Origin(self.enemy) - self.origin);
		QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
		vec = qbi::normalize(QV(OFS_RETURN) - self->origin);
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
			t4 = qbi::random() - 0.5f;
			vec.y = vec.y + (t4 * 0.200000003f);
			// else
			// org_z = org_z + 14;
		}
		else
		{
			org.z = org.z + 14.0f;
			// vec_y = vec_y + (random() - 0.5) * 0.1 * (xOffset + 2);
			t4 = qbi::random() - 0.5f;
			vec.y = vec.y + ((t4 * 0.100000001f) * (xOffset + 2.0f));
			// vec_z = vec_z + (random() - 0.5) * 0.1 * (xOffset + 2);
			t4 = qbi::random() - 0.5f;
			vec.z = vec.z + ((t4 * 0.100000001f) * (xOffset + 2.0f));
			// vec = normalize(vec);
		}
		vec = qbi::normalize(vec);
		// if(!VR_AI_ShotReady(org))
	}
	t4 = qc::VR_AI_ShotReady(org);
	if (!QI(t4))
	{
		// return;
		return;
	}
	// vec = VR_AimCone_Bend(vec, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend(vec, G->VR_ATT_DAGGER_);
	// entity newmis = launch_spike(org, vec);
	newmis = qc::launch_spike(org, vec);
	// newmis.classname = "knightspike";
	Ent (newmis).set (&qfields::classname, game::Str (QSTR(55222, "knightspike")));
	// setmodel(newmis, MG3_DIAMOND_MDL);
	QBUILTIN(qb::setmodel, newmis, G->MG3_DIAMOND_MDL_);
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// newmis.velocity = vec * (MG3_BloodyNightmare() ? 600 : 400);
	t4 = qc::MG3_BloodyNightmare() != 0.0f;
	if (QI(t4))
	{
		ternary = 600.0f;
	}
	else
	{
		ternary = 400.0f;
	}
	Ent (newmis).set (&qfields::velocity, vec * ternary);
	// sound(self, CHAN_WEAPON, "hknight/attack1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// vr_mg3_diamonds = vr_mg3_diamonds + 1;
	G->vr_mg3_diamonds = G->vr_mg3_diamonds + 1.0f;
	// };
}

// vr_mg3_rknight.qc:157
void rk_idle_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rk_idle_sound, 1);
	float r;
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// float r = random();
		r = qbi::random();
		// if(r < 0.3) { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_02.wav", 1, ATTN_NORM); }
		if (r < 0.300000012f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63001, "owned/mg3/rknight/idle_02.wav"), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else if(r < 0.6) { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_03.wav", 1, ATTN_NORM); }
		if (r < 0.600000024f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63002, "owned/mg3/rknight/idle_03.wav"), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else { sound(self, CHAN_VOICE, "owned/mg3/rknight/idle_05.wav", 1, ATTN_NORM); }
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63003, "owned/mg3/rknight/idle_05.wav"), 1.0f, G->TRUE_);
	}
	// };
}

// vr_mg3_rknight.qc:169
int MG3_RKnight_SightSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RKnight_SightSound, 1);
	int ternary;
	bool t0;
	// return random() < 0.5 ? "owned/mg3/rknight/sight_01.wav" : "owned/mg3/rknight/sight_03.wav";
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		ternary = QSTR(63006, "owned/mg3/rknight/sight_01.wav");
		return ternary;
	}
	ternary = QSTR(63007, "owned/mg3/rknight/sight_03.wav");
	return ternary;
}

// vr_mg3_rknight.qc:175
void rknight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand1, 2);
	// void() rknight_stand1 =[ $stand1, rknight_stand2 ] {ai_stand();};
	QCPP_STATE(0.0f, G->rknight_stand2);
	QCPP_CALL(401930, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:176
void rknight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand2, 2);
	// void() rknight_stand2 =[ $stand2, rknight_stand3 ] {ai_stand();};
	QCPP_STATE(1.0f, G->rknight_stand3);
	QCPP_CALL(401933, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:177
void rknight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand3, 2);
	// void() rknight_stand3 =[ $stand3, rknight_stand4 ] {ai_stand();};
	QCPP_STATE(2.0f, G->rknight_stand4);
	QCPP_CALL(401936, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:178
void rknight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand4, 2);
	// void() rknight_stand4 =[ $stand4, rknight_stand5 ] {ai_stand();};
	QCPP_STATE(3.0f, G->rknight_stand5);
	QCPP_CALL(401939, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:179
void rknight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand5, 2);
	// void() rknight_stand5 =[ $stand5, rknight_stand6 ] {ai_stand();};
	QCPP_STATE(4.0f, G->rknight_stand6);
	QCPP_CALL(401942, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:180
void rknight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand6, 2);
	// void() rknight_stand6 =[ $stand6, rknight_stand7 ] {ai_stand();};
	QCPP_STATE(5.0f, G->rknight_stand7);
	QCPP_CALL(401945, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:181
void rknight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand7, 2);
	// void() rknight_stand7 =[ $stand7, rknight_stand8 ] {ai_stand();};
	QCPP_STATE(6.0f, G->rknight_stand8);
	QCPP_CALL(401948, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:182
void rknight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand8, 2);
	// void() rknight_stand8 =[ $stand8, rknight_stand9 ] {ai_stand();};
	QCPP_STATE(7.0f, G->rknight_stand9);
	QCPP_CALL(401951, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:183
void rknight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_stand9, 2);
	// void() rknight_stand9 =[ $stand9, rknight_stand1 ] {ai_stand();};
	QCPP_STATE(8.0f, G->rknight_stand1);
	QCPP_CALL(401954, 0, qct::ai_stand);
}

// vr_mg3_rknight.qc:185
void rknight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk1, 2);
	// void() rknight_walk1 =[ $walk1, rknight_walk2 ] {rk_idle_sound(); ai_walk(2);};
	QCPP_STATE(9.0f, G->rknight_walk2);
	QCPP_CALL(401957, 0, qct::rk_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(401959, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:186
void rknight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk2, 3);
	// void() rknight_walk2 =[ $walk2, rknight_walk3 ] {ai_walk(5);};
	QCPP_STATE(10.0f, G->rknight_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(401963, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:187
void rknight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk3, 3);
	// void() rknight_walk3 =[ $walk3, rknight_walk4 ] {ai_walk(5);};
	QCPP_STATE(11.0f, G->rknight_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(401967, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:188
void rknight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk4, 3);
	// void() rknight_walk4 =[ $walk4, rknight_walk5 ] {ai_walk(4);};
	QCPP_STATE(12.0f, G->rknight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(401971, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:189
void rknight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk5, 3);
	// void() rknight_walk5 =[ $walk5, rknight_walk6 ] {ai_walk(4);};
	QCPP_STATE(13.0f, G->rknight_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(401975, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:190
void rknight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk6, 3);
	// void() rknight_walk6 =[ $walk6, rknight_walk7 ] {ai_walk(2);};
	QCPP_STATE(14.0f, G->rknight_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(401979, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:191
void rknight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk7, 3);
	// void() rknight_walk7 =[ $walk7, rknight_walk8 ] {ai_walk(2);};
	QCPP_STATE(15.0f, G->rknight_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(401983, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:192
void rknight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk8, 3);
	// void() rknight_walk8 =[ $walk8, rknight_walk9 ] {ai_walk(3);};
	QCPP_STATE(16.0f, G->rknight_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(401987, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:193
void rknight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk9, 3);
	// void() rknight_walk9 =[ $walk9, rknight_walk10 ] {ai_walk(3);};
	QCPP_STATE(17.0f, G->rknight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(401991, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:194
void rknight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk10, 3);
	// void() rknight_walk10 =[ $walk10, rknight_walk11 ] {ai_walk(4);};
	QCPP_STATE(18.0f, G->rknight_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(401995, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:195
void rknight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk11, 3);
	// void() rknight_walk11 =[ $walk11, rknight_walk12 ] {ai_walk(3);};
	QCPP_STATE(19.0f, G->rknight_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(401999, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:196
void rknight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk12, 3);
	// void() rknight_walk12 =[ $walk12, rknight_walk13 ] {ai_walk(4);};
	QCPP_STATE(20.0f, G->rknight_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402003, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:197
void rknight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk13, 3);
	// void() rknight_walk13 =[ $walk13, rknight_walk14 ] {ai_walk(6);};
	QCPP_STATE(21.0f, G->rknight_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(402007, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:198
void rknight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk14, 3);
	// void() rknight_walk14 =[ $walk14, rknight_walk15 ] {ai_walk(2);};
	QCPP_STATE(22.0f, G->rknight_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402011, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:199
void rknight_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk15, 3);
	// void() rknight_walk15 =[ $walk15, rknight_walk16 ] {ai_walk(2);};
	QCPP_STATE(23.0f, G->rknight_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402015, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:200
void rknight_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk16, 3);
	// void() rknight_walk16 =[ $walk16, rknight_walk17 ] {ai_walk(4);};
	QCPP_STATE(24.0f, G->rknight_walk17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402019, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:201
void rknight_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk17, 3);
	// void() rknight_walk17 =[ $walk17, rknight_walk18 ] {ai_walk(3);};
	QCPP_STATE(25.0f, G->rknight_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402023, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:202
void rknight_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk18, 3);
	// void() rknight_walk18 =[ $walk18, rknight_walk19 ] {ai_walk(3);};
	QCPP_STATE(26.0f, G->rknight_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402027, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:203
void rknight_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk19, 3);
	// void() rknight_walk19 =[ $walk19, rknight_walk20 ] {ai_walk(3);};
	QCPP_STATE(27.0f, G->rknight_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402031, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:204
void rknight_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_walk20, 3);
	// void() rknight_walk20 =[ $walk20, rknight_walk1 ] {ai_walk(2);};
	QCPP_STATE(28.0f, G->rknight_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402035, 1, qct::ai_walk);
}

// vr_mg3_rknight.qc:207
void rknight_runb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb1, 2);
	// void() rknight_runb1 =[ $walk1, rknight_runb2 ] {rk_idle_sound(); ai_run(2);};
	QCPP_STATE(9.0f, G->rknight_runb2);
	QCPP_CALL(402038, 0, qct::rk_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402040, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:208
void rknight_runb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb2, 3);
	// void() rknight_runb2 =[ $walk2, rknight_runb3 ] {ai_run(5);};
	QCPP_STATE(10.0f, G->rknight_runb3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(402044, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:209
void rknight_runb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb3, 3);
	// void() rknight_runb3 =[ $walk3, rknight_runb4 ] {ai_run(5);};
	QCPP_STATE(11.0f, G->rknight_runb4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(402048, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:210
void rknight_runb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb4, 3);
	// void() rknight_runb4 =[ $walk4, rknight_runb5 ] {ai_run(4);};
	QCPP_STATE(12.0f, G->rknight_runb5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402052, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:211
void rknight_runb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb5, 3);
	// void() rknight_runb5 =[ $walk5, rknight_runb6 ] {ai_run(4);};
	QCPP_STATE(13.0f, G->rknight_runb6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402056, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:212
void rknight_runb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb6, 3);
	// void() rknight_runb6 =[ $walk6, rknight_runb7 ] {ai_run(2);};
	QCPP_STATE(14.0f, G->rknight_runb7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402060, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:213
void rknight_runb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb7, 3);
	// void() rknight_runb7 =[ $walk7, rknight_runb8 ] {ai_run(2);};
	QCPP_STATE(15.0f, G->rknight_runb8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402064, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:214
void rknight_runb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb8, 3);
	// void() rknight_runb8 =[ $walk8, rknight_runb9 ] {ai_run(3);};
	QCPP_STATE(16.0f, G->rknight_runb9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402068, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:215
void rknight_runb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb9, 3);
	// void() rknight_runb9 =[ $walk9, rknight_runb10 ] {ai_run(3);};
	QCPP_STATE(17.0f, G->rknight_runb10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402072, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:216
void rknight_runb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb10, 3);
	// void() rknight_runb10 =[ $walk10, rknight_runb11 ] {ai_run(4);};
	QCPP_STATE(18.0f, G->rknight_runb11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402076, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:217
void rknight_runb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb11, 3);
	// void() rknight_runb11 =[ $walk11, rknight_runb12 ] {ai_run(3);};
	QCPP_STATE(19.0f, G->rknight_runb12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402080, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:218
void rknight_runb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb12, 3);
	// void() rknight_runb12 =[ $walk12, rknight_runb13 ] {ai_run(4);};
	QCPP_STATE(20.0f, G->rknight_runb13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402084, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:219
void rknight_runb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb13, 3);
	// void() rknight_runb13 =[ $walk13, rknight_runb14 ] {ai_run(6);};
	QCPP_STATE(21.0f, G->rknight_runb14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(402088, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:220
void rknight_runb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb14, 3);
	// void() rknight_runb14 =[ $walk14, rknight_runb15 ] {ai_run(2);};
	QCPP_STATE(22.0f, G->rknight_runb15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402092, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:221
void rknight_runb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb15, 3);
	// void() rknight_runb15 =[ $walk15, rknight_runb16 ] {ai_run(2);};
	QCPP_STATE(23.0f, G->rknight_runb16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402096, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:222
void rknight_runb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb16, 3);
	// void() rknight_runb16 =[ $walk16, rknight_runb17 ] {ai_run(4);};
	QCPP_STATE(24.0f, G->rknight_runb17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(402100, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:223
void rknight_runb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb17, 3);
	// void() rknight_runb17 =[ $walk17, rknight_runb18 ] {ai_run(3);};
	QCPP_STATE(25.0f, G->rknight_runb18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402104, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:224
void rknight_runb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb18, 3);
	// void() rknight_runb18 =[ $walk18, rknight_runb19 ] {ai_run(3);};
	QCPP_STATE(26.0f, G->rknight_runb19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402108, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:225
void rknight_runb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb19, 3);
	// void() rknight_runb19 =[ $walk19, rknight_runb20 ] {ai_run(3);};
	QCPP_STATE(27.0f, G->rknight_runb20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(402112, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:226
void rknight_runb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_runb20, 3);
	// void() rknight_runb20 =[ $walk20, rknight_runb1 ] {ai_run(2);};
	QCPP_STATE(28.0f, G->rknight_runb1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(402116, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:228
void rknight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run1, 2);
	// void() rknight_run1 =[ $run1, rknight_run2 ] {rk_idle_sound(); ai_run(20);};
	QCPP_STATE(29.0f, G->rknight_run2);
	QCPP_CALL(402119, 0, qct::rk_idle_sound);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(402121, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:229
void rknight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run2, 3);
	// void() rknight_run2 =[ $run2, rknight_run3 ] {ai_run(25);};
	QCPP_STATE(30.0f, G->rknight_run3);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(402125, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:230
void rknight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run3, 3);
	// void() rknight_run3 =[ $run3, rknight_run4 ] {ai_run(18);};
	QCPP_STATE(31.0f, G->rknight_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(402129, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:231
void rknight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run4, 3);
	// void() rknight_run4 =[ $run4, rknight_run5 ] {ai_run(16);};
	QCPP_STATE(32.0f, G->rknight_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(402133, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:232
void rknight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run5, 3);
	// void() rknight_run5 =[ $run5, rknight_run6 ] {ai_run(14);};
	QCPP_STATE(33.0f, G->rknight_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(402137, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:233
void rknight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run6, 3);
	// void() rknight_run6 =[ $run6, rknight_run7 ] {ai_run(25);};
	QCPP_STATE(34.0f, G->rknight_run7);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(402141, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:234
void rknight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run7, 3);
	// void() rknight_run7 =[ $run7, rknight_run8 ] {ai_run(21);};
	QCPP_STATE(35.0f, G->rknight_run8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(402145, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:235
void rknight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run8, 3);
	// void() rknight_run8 =[ $run8, rknight_run1 ] {ai_run(13);};
	QCPP_STATE(36.0f, G->rknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(402149, 1, qct::ai_run);
}

// vr_mg3_rknight.qc:238
void rknight_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_run, 4);
	// if(self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// rknight_runb1();
		qc::rknight_runb1();
		// };
		return;
	}
	// rknight_run1();
	qc::rknight_run1();
	// };
}

// vr_mg3_rknight.qc:252
void rknight_pain_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain_sound, 1);
	float r;
	// float r = random();
	r = qbi::random();
	// if(r < 0.3) { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_01.wav", 1, ATTN_NORM); }
	if (r < 0.300000012f)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63008, "owned/mg3/rknight/pain_01.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(r < 0.6) { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_02.wav", 1, ATTN_NORM); }
	if (r < 0.600000024f)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63009, "owned/mg3/rknight/pain_02.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else { sound(self, CHAN_VOICE, "owned/mg3/rknight/pain_03.wav", 1, ATTN_NORM); }
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(63010, "owned/mg3/rknight/pain_03.wav"), 1.0f, G->TRUE_);
	// };
}

// vr_mg3_rknight.qc:259
void rknight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain1, 2);
	// void() rknight_pain1 =[ $pain1, rknight_pain2 ] {rknight_pain_sound();};
	QCPP_STATE(37.0f, G->rknight_pain2);
	QCPP_CALL(402187, 0, qct::rknight_pain_sound);
}

// vr_mg3_rknight.qc:260
void rknight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain2, 2);
	// void() rknight_pain2 =[ $pain2, rknight_pain3 ] {};
	QCPP_STATE(38.0f, G->rknight_pain3);
}

// vr_mg3_rknight.qc:261
void rknight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain3, 2);
	// void() rknight_pain3 =[ $pain3, rknight_pain4 ] {};
	QCPP_STATE(39.0f, G->rknight_pain4);
}

// vr_mg3_rknight.qc:262
void rknight_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain4, 2);
	// void() rknight_pain4 =[ $pain4, rknight_pain5 ] {};
	QCPP_STATE(40.0f, G->rknight_pain5);
}

// vr_mg3_rknight.qc:263
void rknight_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain5, 2);
	// void() rknight_pain5 =[ $pain5, rknight_run ] {};
	QCPP_STATE(41.0f, G->rknight_run);
}

// vr_mg3_rknight.qc:266
void rknight_pain (int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_pain, 3);
	const Ent self = game::self ();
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
		qc::rknight_pain1();
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// return;
		return;
	}
	// if(random() * 30 > damage)
	t0 = qbi::random() * 30.0f;
	if (t0 > damage)
	{
		// return; // didn't flinch
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// rknight_pain1();
	qc::rknight_pain1();
	// };
}

// vr_mg3_rknight.qc:287
void rknight_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die1, 3);
	// void() rknight_die1 =[ $death1, rknight_die2 ] {ai_forward(10);};
	QCPP_STATE(42.0f, G->rknight_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(402222, 1, qct::ai_forward);
}

// vr_mg3_rknight.qc:288
void rknight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die2, 3);
	// void() rknight_die2 =[ $death2, rknight_die3 ] {ai_forward(8);};
	QCPP_STATE(43.0f, G->rknight_die3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(402226, 1, qct::ai_forward);
}

// vr_mg3_rknight.qc:289
void rknight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die3, 5);
	const Ent self = game::self ();
	// void() rknight_die3 =[ $death3, rknight_die4 ] {self.solid = SOLID_NOT; ai_forward(7);};
	QCPP_STATE(44.0f, G->rknight_die4);
	self.set (&qfields::solid, 0.0f);
	qc::ai_forward(7.0f);
}

// vr_mg3_rknight.qc:290
void rknight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die4, 2);
	// void() rknight_die4 =[ $death4, rknight_die5 ] {};
	QCPP_STATE(45.0f, G->rknight_die5);
}

// vr_mg3_rknight.qc:291
void rknight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die5, 2);
	// void() rknight_die5 =[ $death5, rknight_die6 ] {};
	QCPP_STATE(46.0f, G->rknight_die6);
}

// vr_mg3_rknight.qc:292
void rknight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die6, 2);
	// void() rknight_die6 =[ $death6, rknight_die7 ] {};
	QCPP_STATE(47.0f, G->rknight_die7);
}

// vr_mg3_rknight.qc:293
void rknight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die7, 2);
	// void() rknight_die7 =[ $death7, rknight_die8 ] {};
	QCPP_STATE(48.0f, G->rknight_die8);
}

// vr_mg3_rknight.qc:294
void rknight_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die8, 3);
	// void() rknight_die8 =[ $death8, rknight_die9 ] {ai_forward(10);};
	QCPP_STATE(49.0f, G->rknight_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(402244, 1, qct::ai_forward);
}

// vr_mg3_rknight.qc:295
void rknight_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die9, 3);
	// void() rknight_die9 =[ $death9, rknight_die10 ] {ai_forward(11);};
	QCPP_STATE(50.0f, G->rknight_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(402248, 1, qct::ai_forward);
}

// vr_mg3_rknight.qc:296
void rknight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die10, 2);
	// void() rknight_die10 =[ $death10, rknight_die11 ] {};
	QCPP_STATE(51.0f, G->rknight_die11);
}

// vr_mg3_rknight.qc:297
void rknight_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die11, 2);
	// void() rknight_die11 =[ $death11, rknight_die12 ] {};
	QCPP_STATE(52.0f, G->rknight_die12);
}

// vr_mg3_rknight.qc:298
void rknight_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die12, 2);
	// void() rknight_die12 =[ $death12, rknight_die12 ] {monster_check_remove_corpse();};
	QCPP_STATE(53.0f, G->rknight_die12);
	QCPP_CALL(402255, 0, qct::monster_check_remove_corpse);
}

// vr_mg3_rknight.qc:300
void rknight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb1, 2);
	// void() rknight_dieb1 =[ $deathb1, rknight_dieb2 ] {};
	QCPP_STATE(54.0f, G->rknight_dieb2);
}

// vr_mg3_rknight.qc:301
void rknight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb2, 2);
	// void() rknight_dieb2 =[ $deathb2, rknight_dieb3 ] {};
	QCPP_STATE(55.0f, G->rknight_dieb3);
}

// vr_mg3_rknight.qc:302
void rknight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb3, 4);
	const Ent self = game::self ();
	// void() rknight_dieb3 =[ $deathb3, rknight_dieb4 ] {self.solid = SOLID_NOT;};
	QCPP_STATE(56.0f, G->rknight_dieb4);
	self.set (&qfields::solid, 0.0f);
}

// vr_mg3_rknight.qc:303
void rknight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb4, 2);
	// void() rknight_dieb4 =[ $deathb4, rknight_dieb5 ] {};
	QCPP_STATE(57.0f, G->rknight_dieb5);
}

// vr_mg3_rknight.qc:304
void rknight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb5, 2);
	// void() rknight_dieb5 =[ $deathb5, rknight_dieb6 ] {};
	QCPP_STATE(58.0f, G->rknight_dieb6);
}

// vr_mg3_rknight.qc:305
void rknight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb6, 2);
	// void() rknight_dieb6 =[ $deathb6, rknight_dieb7 ] {};
	QCPP_STATE(59.0f, G->rknight_dieb7);
}

// vr_mg3_rknight.qc:306
void rknight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb7, 2);
	// void() rknight_dieb7 =[ $deathb7, rknight_dieb8 ] {};
	QCPP_STATE(60.0f, G->rknight_dieb8);
}

// vr_mg3_rknight.qc:307
void rknight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb8, 2);
	// void() rknight_dieb8 =[ $deathb8, rknight_dieb9 ] {};
	QCPP_STATE(61.0f, G->rknight_dieb9);
}

// vr_mg3_rknight.qc:308
void rknight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_dieb9, 2);
	// void() rknight_dieb9 =[ $deathb9, rknight_dieb9 ] {monster_check_remove_corpse();};
	QCPP_STATE(62.0f, G->rknight_dieb9);
	QCPP_CALL(402276, 0, qct::monster_check_remove_corpse);
}

// vr_mg3_rknight.qc:311
void rknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_die, 3);
	const Ent self = game::self ();
	float t0;
	int ternary;
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
		// ThrowHead("progs/h_hellkn.mdl", self.health);
		qc::ThrowHead(QSTR(53710, "progs/h_hellkn.mdl"), self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, random() < 0.5 ? "owned/mg3/rknight/death_01.wav" : "owned/mg3/rknight/death_02.wav", 1, ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		ternary = QSTR(63004, "owned/mg3/rknight/death_01.wav");
	}
	else
	{
		ternary = QSTR(63005, "owned/mg3/rknight/death_02.wav");
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, ternary, 1.0f, G->TRUE_);
	// if(random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// rknight_die1();
		qc::rknight_die1();
		// };
		return;
	}
	// rknight_dieb1();
	qc::rknight_dieb1();
	// };
}

// vr_mg3_rknight.qc:334
void rknight_magica1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica1, 2);
	// void() rknight_magica1 =[ $magica1, rknight_magica2 ] {ai_face();};
	QCPP_STATE(79.0f, G->rknight_magica2);
	QCPP_CALL(402320, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:335
void rknight_magica2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica2, 2);
	// void() rknight_magica2 =[ $magica2, rknight_magica3 ] {ai_face();};
	QCPP_STATE(80.0f, G->rknight_magica3);
	QCPP_CALL(402323, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:336
void rknight_magica3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica3, 2);
	// void() rknight_magica3 =[ $magica3, rknight_magica4 ] {ai_face();};
	QCPP_STATE(81.0f, G->rknight_magica4);
	QCPP_CALL(402326, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:337
void rknight_magica4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica4, 2);
	// void() rknight_magica4 =[ $magica4, rknight_magica5 ] {ai_face();};
	QCPP_STATE(82.0f, G->rknight_magica5);
	QCPP_CALL(402329, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:338
void rknight_magica5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica5, 2);
	// void() rknight_magica5 =[ $magica5, rknight_magica6 ] {ai_face();};
	QCPP_STATE(83.0f, G->rknight_magica6);
	QCPP_CALL(402332, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:339
void rknight_magica6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica6, 2);
	// void() rknight_magica6 =[ $magica6, rknight_magica7 ] {ai_face();};
	QCPP_STATE(84.0f, G->rknight_magica7);
	QCPP_CALL(402335, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:340
void rknight_magica7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica7, 2);
	// void() rknight_magica7 =[ $magica7, rknight_magica8 ] {ai_face();};
	QCPP_STATE(85.0f, G->rknight_magica8);
	QCPP_CALL(402338, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:341
void rknight_magica8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica8, 4);
	bool t0;
	// void() rknight_magica8 =[ $magica8, rknight_magica9 ] {
	QCPP_STATE(86.0f, G->rknight_magica9);
	// if(VR_AimCone_Wait(rknight_magica8, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->rknight_magica8.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face(); rknight_shot(1.5, 1);};
	qc::ai_face();
	qc::rknight_shot(1.5f, 1.0f);
}

// vr_mg3_rknight.qc:344
void rknight_magica9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica9, 2);
	// void() rknight_magica9 =[ $magica9, rknight_magica10 ] {ai_face(); rknight_shot(0.5, 1);};
	QCPP_STATE(87.0f, G->rknight_magica10);
	QCPP_CALL(402353, 0, qct::ai_face);
	F(OFS_PARM0) = 0.5f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(402356, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:345
void rknight_magica10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica10, 2);
	// void() rknight_magica10 =[ $magica10, rknight_magica11 ] {ai_face(); rknight_shot(-0.5, 1);};
	QCPP_STATE(88.0f, G->rknight_magica11);
	QCPP_CALL(402359, 0, qct::ai_face);
	F(OFS_PARM0) = -0.5f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(402362, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:346
void rknight_magica11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica11, 2);
	// void() rknight_magica11 =[ $magica11, rknight_magica12 ] {ai_face(); rknight_shot(-1.5, 1);};
	QCPP_STATE(89.0f, G->rknight_magica12);
	QCPP_CALL(402365, 0, qct::ai_face);
	F(OFS_PARM0) = -1.5f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(402368, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:347
void rknight_magica12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica12, 2);
	// void() rknight_magica12 =[ $magica12, rknight_magica13 ] {ai_face(); rknight_shot(-2.5, 1);};
	QCPP_STATE(90.0f, G->rknight_magica13);
	QCPP_CALL(402371, 0, qct::ai_face);
	F(OFS_PARM0) = -2.5f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(402374, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:348
void rknight_magica13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica13, 2);
	// void() rknight_magica13 =[ $magica13, rknight_magica14 ] {ai_face();};
	QCPP_STATE(91.0f, G->rknight_magica14);
	QCPP_CALL(402377, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:349
void rknight_magica14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magica14, 2);
	// void() rknight_magica14 =[ $magica14, rknight_run ] {ai_face();};
	QCPP_STATE(92.0f, G->rknight_run);
	QCPP_CALL(402380, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:351
void rknight_magicb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb1, 2);
	// void() rknight_magicb1 =[ $magicb1, rknight_magicb2 ] {ai_face();};
	QCPP_STATE(93.0f, G->rknight_magicb2);
	QCPP_CALL(402383, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:352
void rknight_magicb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb2, 2);
	// void() rknight_magicb2 =[ $magicb2, rknight_magicb3 ] {ai_face();};
	QCPP_STATE(94.0f, G->rknight_magicb3);
	QCPP_CALL(402386, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:353
void rknight_magicb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb3, 2);
	// void() rknight_magicb3 =[ $magicb3, rknight_magicb4 ] {ai_face();};
	QCPP_STATE(95.0f, G->rknight_magicb4);
	QCPP_CALL(402389, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:354
void rknight_magicb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb4, 2);
	// void() rknight_magicb4 =[ $magicb4, rknight_magicb5 ] {ai_face();};
	QCPP_STATE(96.0f, G->rknight_magicb5);
	QCPP_CALL(402392, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:355
void rknight_magicb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb5, 2);
	// void() rknight_magicb5 =[ $magicb5, rknight_magicb6 ] {ai_face();};
	QCPP_STATE(97.0f, G->rknight_magicb6);
	QCPP_CALL(402395, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:356
void rknight_magicb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb6, 2);
	const Ent self = game::self ();
	float t0;
	// void() rknight_magicb6 =[ $magicb6, rknight_magicb7 ] {ai_face(); self.ammo_nails = floor(random() * 8 + 0.5);};
	QCPP_STATE(98.0f, G->rknight_magicb7);
	qc::ai_face();
	t0 = qbi::random() * 8.0f;
	F(OFS_RETURN) = qbi::floor(t0 + 0.5f);
	self.set (&qfields::ammo_nails, F(OFS_RETURN));
}

// vr_mg3_rknight.qc:357
void rknight_magicb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb7, 4);
	bool t0;
	// void() rknight_magicb7 =[ $magicb7, rknight_magicb8 ] {
	QCPP_STATE(99.0f, G->rknight_magicb8);
	// if(VR_AimCone_Wait(rknight_magicb7, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->rknight_magicb7.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face(); rknight_shot(-2, 2);};
	qc::ai_face();
	qc::rknight_shot(-2.0f, 2.0f);
}

// vr_mg3_rknight.qc:360
void rknight_magicb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb8, 2);
	// void() rknight_magicb8 =[ $magicb8, rknight_magicb9 ] {ai_face(); rknight_shot(-1, 2);};
	QCPP_STATE(100.0f, G->rknight_magicb9);
	QCPP_CALL(402419, 0, qct::ai_face);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(402422, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:361
void rknight_magicb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb9, 2);
	// void() rknight_magicb9 =[ $magicb9, rknight_magicb10 ] {ai_face(); rknight_shot(0, 2);};
	QCPP_STATE(101.0f, G->rknight_magicb10);
	QCPP_CALL(402425, 0, qct::ai_face);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(402428, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:362
void rknight_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb10, 2);
	// void() rknight_magicb10 =[ $magicb10, rknight_magicb11 ] {ai_face(); rknight_shot(1, 2);};
	QCPP_STATE(102.0f, G->rknight_magicb11);
	QCPP_CALL(402431, 0, qct::ai_face);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(402434, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:363
void rknight_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb11, 2);
	// void() rknight_magicb11 =[ $magicb11, rknight_magicb12 ] {ai_face(); rknight_shot(2, 2);};
	QCPP_STATE(103.0f, G->rknight_magicb12);
	QCPP_CALL(402437, 0, qct::ai_face);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(402440, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:364
void rknight_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb12, 2);
	const Ent self = game::self ();
	// void() rknight_magicb12 =[ $magicb12, rknight_magicb13 ]
	QCPP_STATE(104.0f, G->rknight_magicb13);
	// ai_face();
	qc::ai_face();
	// rknight_shot(3, 2);
	qc::rknight_shot(3.0f, 2.0f);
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
void rknight_magicb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicb13, 2);
	// void() rknight_magicb13 =[ $magicb13, rknight_run ] {ai_face();};
	QCPP_STATE(105.0f, G->rknight_run);
	QCPP_CALL(402458, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:376
void rknight_magicc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc1, 2);
	// void() rknight_magicc1 =[ $magicc1, rknight_magicc2 ] {ai_face();};
	QCPP_STATE(155.0f, G->rknight_magicc2);
	QCPP_CALL(402461, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:377
void rknight_magicc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc2, 2);
	// void() rknight_magicc2 =[ $magicc2, rknight_magicc3 ] {ai_face();};
	QCPP_STATE(156.0f, G->rknight_magicc3);
	QCPP_CALL(402464, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:378
void rknight_magicc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc3, 2);
	// void() rknight_magicc3 =[ $magicc3, rknight_magicc4 ] {ai_face();};
	QCPP_STATE(157.0f, G->rknight_magicc4);
	QCPP_CALL(402467, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:379
void rknight_magicc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc4, 2);
	// void() rknight_magicc4 =[ $magicc4, rknight_magicc5 ] {ai_face();};
	QCPP_STATE(158.0f, G->rknight_magicc5);
	QCPP_CALL(402470, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:380
void rknight_magicc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc5, 2);
	// void() rknight_magicc5 =[ $magicc5, rknight_magicc6 ] {ai_face();};
	QCPP_STATE(159.0f, G->rknight_magicc6);
	QCPP_CALL(402473, 0, qct::ai_face);
}

// vr_mg3_rknight.qc:381
void rknight_magicc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc6, 4);
	bool t0;
	// void() rknight_magicc6 =[ $magicc6, rknight_magicc7 ] {
	QCPP_STATE(160.0f, G->rknight_magicc7);
	// if(VR_AimCone_Wait(rknight_magicc6, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->rknight_magicc6.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// rknight_shot(-2, 0);};
	qc::rknight_shot(-2.0f, 0.0f);
}

// vr_mg3_rknight.qc:384
void rknight_magicc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc7, 4);
	// void() rknight_magicc7 =[ $magicc7, rknight_magicc8 ] {rknight_shot(-1, 0);};
	QCPP_STATE(161.0f, G->rknight_magicc8);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(402489, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:385
void rknight_magicc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc8, 4);
	// void() rknight_magicc8 =[ $magicc8, rknight_magicc9 ] {rknight_shot(0, 0);};
	QCPP_STATE(162.0f, G->rknight_magicc9);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(402494, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:386
void rknight_magicc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc9, 4);
	// void() rknight_magicc9 =[ $magicc9, rknight_magicc10 ] {rknight_shot(1, 0);};
	QCPP_STATE(163.0f, G->rknight_magicc10);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(402499, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:387
void rknight_magicc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc10, 4);
	// void() rknight_magicc10 =[ $magicc10, rknight_magicc11 ] {rknight_shot(2, 0);};
	QCPP_STATE(164.0f, G->rknight_magicc11);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(402504, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:388
void rknight_magicc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magicc11, 4);
	// void() rknight_magicc11 =[ $magicc11, rknight_run ] {rknight_shot(3, 0);};
	QCPP_STATE(165.0f, G->rknight_run);
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(402509, 2, qct::rknight_shot);
}

// vr_mg3_rknight.qc:393
void rknight_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rknight_magic, 2);
	const Ent self = game::self ();
	float r, ternary, ternary_77504;
	glm::vec3 vec;
	bool t1;
	// vector vec = VR_AI_Origin(self.enemy) - self.origin;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	vec = QV(OFS_RETURN) - self->origin;
	// float r = vlen(vec) > 300 ? 0.6 : 0.2;
	t1 = qbi::vlen(vec) > 300.0f;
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
	t1 = qbi::random() < r;
	if (t1)
	{
		// rknight_magicb1();
		qc::rknight_magicb1();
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
	t1 = qbi::random() > r;
	if (t1)
	{
		// rknight_magica1();
		qc::rknight_magica1();
		// };
		return;
	}
	// rknight_magicc1();
	qc::rknight_magicc1();
	// };
}

/*QUAKED monster_ranged_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Walks
Dawn of the Machine: the ranged knight. 250 health, no melee: fans of glowing diamonds at range. Walks: it walks to
fight. Needs the Dawn of the Machine data (its model is read from it in place), else it is not there.
*/
// vr_mg3_rknight.qc:417
void monster_ranged_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ranged_knight, 1);
	const Ent self = game::self ();
	float t0;
	int ternary;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_RKnight_Available(), "Dawn of the Machine"))
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_RKnight_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		// return;
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_hknight, $death12, $death1, $deathb9, $deathb1); // (the death knight's)
	qc::VR_Knockdown_SetupReverse(G->cvarh_vr_knockdown_chance_hknight, 53.0f, 42.0f, 62.0f, 54.0f);
	// MG3_RKnight_Precache();
	qc::MG3_RKnight_Precache();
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
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, MG3_RKNIGHT_MDL);
	QBUILTIN(qb::setmodel, G->self, G->MG3_RKNIGHT_MDL_);
	// setsize(self, '-12 -12 -24', '12 12 36'); // (the death knight's)
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 36.0f));
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_RKnight_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_RKnight_Available ();
}
void MG3_RKnight_Precache ()
{
	float *const qg = qcvm->globals;
	qc::MG3_RKnight_Precache ();
	QCPP_DONEG();
}
void rknight_shot ()
{
	float *const qg = qcvm->globals;
	qc::rknight_shot (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void rk_idle_sound ()
{
	float *const qg = qcvm->globals;
	qc::rk_idle_sound ();
	QCPP_DONEG();
}
void MG3_RKnight_SightSound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_RKnight_SightSound ();
}
void rknight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand1 ();
	QCPP_DONEG();
}
void rknight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand2 ();
	QCPP_DONEG();
}
void rknight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand3 ();
	QCPP_DONEG();
}
void rknight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand4 ();
	QCPP_DONEG();
}
void rknight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand5 ();
	QCPP_DONEG();
}
void rknight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand6 ();
	QCPP_DONEG();
}
void rknight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand7 ();
	QCPP_DONEG();
}
void rknight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand8 ();
	QCPP_DONEG();
}
void rknight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_stand9 ();
	QCPP_DONEG();
}
void rknight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk1 ();
	QCPP_DONEG();
}
void rknight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk2 ();
	QCPP_DONEG();
}
void rknight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk3 ();
	QCPP_DONEG();
}
void rknight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk4 ();
	QCPP_DONEG();
}
void rknight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk5 ();
	QCPP_DONEG();
}
void rknight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk6 ();
	QCPP_DONEG();
}
void rknight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk7 ();
	QCPP_DONEG();
}
void rknight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk8 ();
	QCPP_DONEG();
}
void rknight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk9 ();
	QCPP_DONEG();
}
void rknight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk10 ();
	QCPP_DONEG();
}
void rknight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk11 ();
	QCPP_DONEG();
}
void rknight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk12 ();
	QCPP_DONEG();
}
void rknight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk13 ();
	QCPP_DONEG();
}
void rknight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk14 ();
	QCPP_DONEG();
}
void rknight_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk15 ();
	QCPP_DONEG();
}
void rknight_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk16 ();
	QCPP_DONEG();
}
void rknight_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk17 ();
	QCPP_DONEG();
}
void rknight_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk18 ();
	QCPP_DONEG();
}
void rknight_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk19 ();
	QCPP_DONEG();
}
void rknight_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_walk20 ();
	QCPP_DONEG();
}
void rknight_runb1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb1 ();
	QCPP_DONEG();
}
void rknight_runb2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb2 ();
	QCPP_DONEG();
}
void rknight_runb3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb3 ();
	QCPP_DONEG();
}
void rknight_runb4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb4 ();
	QCPP_DONEG();
}
void rknight_runb5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb5 ();
	QCPP_DONEG();
}
void rknight_runb6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb6 ();
	QCPP_DONEG();
}
void rknight_runb7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb7 ();
	QCPP_DONEG();
}
void rknight_runb8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb8 ();
	QCPP_DONEG();
}
void rknight_runb9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb9 ();
	QCPP_DONEG();
}
void rknight_runb10 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb10 ();
	QCPP_DONEG();
}
void rknight_runb11 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb11 ();
	QCPP_DONEG();
}
void rknight_runb12 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb12 ();
	QCPP_DONEG();
}
void rknight_runb13 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb13 ();
	QCPP_DONEG();
}
void rknight_runb14 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb14 ();
	QCPP_DONEG();
}
void rknight_runb15 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb15 ();
	QCPP_DONEG();
}
void rknight_runb16 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb16 ();
	QCPP_DONEG();
}
void rknight_runb17 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb17 ();
	QCPP_DONEG();
}
void rknight_runb18 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb18 ();
	QCPP_DONEG();
}
void rknight_runb19 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb19 ();
	QCPP_DONEG();
}
void rknight_runb20 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_runb20 ();
	QCPP_DONEG();
}
void rknight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run1 ();
	QCPP_DONEG();
}
void rknight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run2 ();
	QCPP_DONEG();
}
void rknight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run3 ();
	QCPP_DONEG();
}
void rknight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run4 ();
	QCPP_DONEG();
}
void rknight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run5 ();
	QCPP_DONEG();
}
void rknight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run6 ();
	QCPP_DONEG();
}
void rknight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run7 ();
	QCPP_DONEG();
}
void rknight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run8 ();
	QCPP_DONEG();
}
void rknight_run ()
{
	float *const qg = qcvm->globals;
	qc::rknight_run ();
	QCPP_DONEG();
}
void rknight_pain_sound ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain_sound ();
	QCPP_DONEG();
}
void rknight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain1 ();
	QCPP_DONEG();
}
void rknight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain2 ();
	QCPP_DONEG();
}
void rknight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain3 ();
	QCPP_DONEG();
}
void rknight_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain4 ();
	QCPP_DONEG();
}
void rknight_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain5 ();
	QCPP_DONEG();
}
void rknight_pain ()
{
	float *const qg = qcvm->globals;
	qc::rknight_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void rknight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die1 ();
	QCPP_DONEG();
}
void rknight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die2 ();
	QCPP_DONEG();
}
void rknight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die3 ();
	QCPP_DONEG();
}
void rknight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die4 ();
	QCPP_DONEG();
}
void rknight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die5 ();
	QCPP_DONEG();
}
void rknight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die6 ();
	QCPP_DONEG();
}
void rknight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die7 ();
	QCPP_DONEG();
}
void rknight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die8 ();
	QCPP_DONEG();
}
void rknight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die9 ();
	QCPP_DONEG();
}
void rknight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die10 ();
	QCPP_DONEG();
}
void rknight_die11 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die11 ();
	QCPP_DONEG();
}
void rknight_die12 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die12 ();
	QCPP_DONEG();
}
void rknight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb1 ();
	QCPP_DONEG();
}
void rknight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb2 ();
	QCPP_DONEG();
}
void rknight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb3 ();
	QCPP_DONEG();
}
void rknight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb4 ();
	QCPP_DONEG();
}
void rknight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb5 ();
	QCPP_DONEG();
}
void rknight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb6 ();
	QCPP_DONEG();
}
void rknight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb7 ();
	QCPP_DONEG();
}
void rknight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb8 ();
	QCPP_DONEG();
}
void rknight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_dieb9 ();
	QCPP_DONEG();
}
void rknight_die ()
{
	float *const qg = qcvm->globals;
	qc::rknight_die ();
	QCPP_DONEG();
}
void rknight_magica1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica1 ();
	QCPP_DONEG();
}
void rknight_magica2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica2 ();
	QCPP_DONEG();
}
void rknight_magica3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica3 ();
	QCPP_DONEG();
}
void rknight_magica4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica4 ();
	QCPP_DONEG();
}
void rknight_magica5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica5 ();
	QCPP_DONEG();
}
void rknight_magica6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica6 ();
	QCPP_DONEG();
}
void rknight_magica7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica7 ();
	QCPP_DONEG();
}
void rknight_magica8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica8 ();
	QCPP_DONEG();
}
void rknight_magica9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica9 ();
	QCPP_DONEG();
}
void rknight_magica10 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica10 ();
	QCPP_DONEG();
}
void rknight_magica11 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica11 ();
	QCPP_DONEG();
}
void rknight_magica12 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica12 ();
	QCPP_DONEG();
}
void rknight_magica13 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica13 ();
	QCPP_DONEG();
}
void rknight_magica14 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magica14 ();
	QCPP_DONEG();
}
void rknight_magicb1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb1 ();
	QCPP_DONEG();
}
void rknight_magicb2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb2 ();
	QCPP_DONEG();
}
void rknight_magicb3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb3 ();
	QCPP_DONEG();
}
void rknight_magicb4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb4 ();
	QCPP_DONEG();
}
void rknight_magicb5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb5 ();
	QCPP_DONEG();
}
void rknight_magicb6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb6 ();
	QCPP_DONEG();
}
void rknight_magicb7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb7 ();
	QCPP_DONEG();
}
void rknight_magicb8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb8 ();
	QCPP_DONEG();
}
void rknight_magicb9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb9 ();
	QCPP_DONEG();
}
void rknight_magicb10 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb10 ();
	QCPP_DONEG();
}
void rknight_magicb11 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb11 ();
	QCPP_DONEG();
}
void rknight_magicb12 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb12 ();
	QCPP_DONEG();
}
void rknight_magicb13 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicb13 ();
	QCPP_DONEG();
}
void rknight_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc1 ();
	QCPP_DONEG();
}
void rknight_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc2 ();
	QCPP_DONEG();
}
void rknight_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc3 ();
	QCPP_DONEG();
}
void rknight_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc4 ();
	QCPP_DONEG();
}
void rknight_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc5 ();
	QCPP_DONEG();
}
void rknight_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc6 ();
	QCPP_DONEG();
}
void rknight_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc7 ();
	QCPP_DONEG();
}
void rknight_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc8 ();
	QCPP_DONEG();
}
void rknight_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc9 ();
	QCPP_DONEG();
}
void rknight_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc10 ();
	QCPP_DONEG();
}
void rknight_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magicc11 ();
	QCPP_DONEG();
}
void rknight_magic ()
{
	float *const qg = qcvm->globals;
	qc::rknight_magic ();
	QCPP_DONEG();
}
void monster_ranged_knight ()
{
	float *const qg = qcvm->globals;
	qc::monster_ranged_knight ();
	QCPP_DONEG();
}
} // namespace qct
