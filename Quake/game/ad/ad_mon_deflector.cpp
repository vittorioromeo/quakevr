// ad_mon_deflector.cpp -- the game code of QuakeC's ad/ad_mon_deflector.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_deflector.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_deflector.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1_z = 532;
constexpr int ad_proj_attqty_z = 3868;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_deflect_shieldon = 13490;
constexpr int ad_deflect_shieldoff = 13491;
constexpr int ad_deflect_shieldsound_on = 13492;
constexpr int ad_deflect_shieldsound_off = 13493;
constexpr int ad_deflect_shieldparticle = 13494;
constexpr int ad_deflect_stand1 = 13495;
constexpr int ad_deflect_stands7 = 13496;
constexpr int ad_deflect_stands6 = 13497;
constexpr int ad_deflect_stands5 = 13498;
constexpr int ad_deflect_stand2 = 13499;
constexpr int ad_deflect_stand3 = 13500;
constexpr int ad_deflect_stand4 = 13501;
constexpr int ad_deflect_stand5 = 13502;
constexpr int ad_deflect_stand6 = 13503;
constexpr int ad_deflect_stand7 = 13504;
constexpr int ad_deflect_walk1 = 13505;
constexpr int ad_deflect_walks5 = 13506;
constexpr int ad_deflect_walks6 = 13507;
constexpr int ad_deflect_walks7 = 13508;
constexpr int ad_deflect_walk2 = 13509;
constexpr int ad_deflect_walk3 = 13510;
constexpr int ad_deflect_walk4 = 13511;
constexpr int ad_deflect_walk5 = 13512;
constexpr int ad_deflect_walk6 = 13513;
constexpr int ad_deflect_walk7 = 13514;
constexpr int ad_deflect_walk8 = 13515;
constexpr int ad_deflect_walk9 = 13516;
constexpr int ad_deflect_walk10 = 13517;
constexpr int ad_deflect_walk11 = 13518;
constexpr int ad_deflect_walk12 = 13519;
constexpr int ad_deflect_walk13 = 13520;
constexpr int ad_deflect_walk14 = 13521;
constexpr int ad_deflect_walk15 = 13522;
constexpr int ad_deflect_walk16 = 13523;
constexpr int ad_deflect_run = 13524;
constexpr int ad_deflect_slow1 = 13525;
constexpr int ad_deflect_slow2 = 13526;
constexpr int ad_deflect_slow3 = 13527;
constexpr int ad_deflect_slow4 = 13528;
constexpr int ad_deflect_slow5 = 13529;
constexpr int ad_deflect_slow6 = 13530;
constexpr int ad_deflect_slow7 = 13531;
constexpr int ad_deflect_slow8 = 13532;
constexpr int ad_deflect_slow9 = 13533;
constexpr int ad_deflect_slow10 = 13534;
constexpr int ad_deflect_slow11 = 13535;
constexpr int ad_deflect_slow12 = 13536;
constexpr int ad_deflect_slow13 = 13537;
constexpr int ad_deflect_slow14 = 13538;
constexpr int ad_deflect_slow15 = 13539;
constexpr int ad_deflect_slow16 = 13540;
constexpr int ad_deflect_fast1 = 13541;
constexpr int ad_deflect_fast2 = 13542;
constexpr int ad_deflect_fast3 = 13543;
constexpr int ad_deflect_fast4 = 13544;
constexpr int ad_deflect_fast5 = 13545;
constexpr int ad_deflect_fast6 = 13546;
constexpr int ad_deflect_fast7 = 13547;
constexpr int ad_deflect_fast8 = 13548;
constexpr int ad_deflect_fireflame = 13549;
constexpr int ad_deflect_flameframe = 13550;
constexpr int ad_deflect_fireplasma = 13551;
constexpr int ad_deflect_plasmaframe = 13552;
constexpr int ad_deflect_melee = 13553;
constexpr int ad_deflect_fire_rocket = 13554;
constexpr int ad_deflect_rocketframe = 13555;
constexpr int ad_deflector_range = 13556;
constexpr int ad_deflect_paina1 = 13557;
constexpr int ad_deflect_paina2 = 13558;
constexpr int ad_deflect_paina3 = 13559;
constexpr int ad_deflect_paina4 = 13560;
constexpr int ad_deflect_painb1 = 13561;
constexpr int ad_deflect_painb2 = 13562;
constexpr int ad_deflect_painb3 = 13563;
constexpr int ad_deflect_painb4 = 13564;
constexpr int ad_deflect_painb5 = 13565;
constexpr int ad_deflect_painc1 = 13566;
constexpr int ad_deflect_painc2 = 13567;
constexpr int ad_deflect_painc3 = 13568;
constexpr int ad_deflect_painc4 = 13569;
constexpr int ad_deflect_painc5 = 13570;
constexpr int ad_deflect_painc6 = 13571;
constexpr int ad_deflect_painc7 = 13572;
constexpr int ad_deflect_painc8 = 13573;
constexpr int ad_deflect_paind1 = 13574;
constexpr int ad_deflect_paind2 = 13575;
constexpr int ad_deflect_paind3 = 13576;
constexpr int ad_deflect_paind4 = 13577;
constexpr int ad_deflect_paind5 = 13578;
constexpr int ad_deflect_paind6 = 13579;
constexpr int ad_deflect_paind7 = 13580;
constexpr int ad_deflect_paind8 = 13581;
constexpr int ad_deflect_paind9 = 13582;
constexpr int ad_deflect_paind10 = 13583;
constexpr int ad_deflect_paind11 = 13584;
constexpr int ad_deflect_paind12 = 13585;
constexpr int ad_deflect_paind13 = 13586;
constexpr int ad_deflect_paind14 = 13587;
constexpr int ad_deflect_paind15 = 13588;
constexpr int ad_deflect_paind16 = 13589;
constexpr int ad_deflect_paind17 = 13590;
constexpr int ad_deflect_paind18 = 13591;
constexpr int ad_deflect_paind19 = 13592;
constexpr int ad_deflect_pain = 13593;
constexpr int ad_deflect_die1 = 13594;
constexpr int ad_deflect_die2 = 13595;
constexpr int ad_deflect_die3 = 13596;
constexpr int ad_deflect_die4 = 13597;
constexpr int ad_deflect_die5 = 13598;
constexpr int ad_deflect_die6 = 13599;
constexpr int ad_deflect_die7 = 13600;
constexpr int ad_deflect_die8 = 13601;
constexpr int ad_deflect_die9 = 13602;
constexpr int ad_deflect_die10 = 13603;
constexpr int ad_deflect_die11 = 13604;
constexpr int ad_deflect_die12 = 13605;
constexpr int ad_deflect_die13 = 13606;
constexpr int ad_deflect_die14 = 13607;
constexpr int ad_deflect_fdie1 = 13608;
constexpr int ad_deflect_fdie2 = 13609;
constexpr int ad_deflect_fdie3 = 13610;
constexpr int ad_deflect_fdie4 = 13611;
constexpr int ad_deflect_fdie5 = 13612;
constexpr int ad_deflect_fdie6 = 13613;
constexpr int ad_deflect_fdie7 = 13614;
constexpr int ad_deflect_fdie8 = 13615;
constexpr int ad_deflect_fdie9 = 13616;
constexpr int ad_deflect_fdie10 = 13617;
constexpr int ad_deflect_fdie11 = 13618;
constexpr int ad_deflect_die = 13619;
constexpr int ad_monster_deflector = 13620;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_deflector.qc:63
void ad_deflect_shieldon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_shieldon, 21);
	const Ent self = game::self ();
	// self.takedamage = ad_DAMAGE_YES; // Grenades bounce off
	self.set (&qfields::takedamage, G->TRUE_);
	// self.ad_bouncegrenade = ad_TRUE;  // Warning to other monsters
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// self.ad_resist_shells = self.ad_resist_nails = 0.25;
	self.set (&qfields::ad_resist_nails, 0.25f);
	self.set (&qfields::ad_resist_shells, 0.25f);
	// self.ad_resist_rockets = 0.25; self.ad_resist_cells = 0.75;
	self.set (&qfields::ad_resist_rockets, 0.25f);
	self.set (&qfields::ad_resist_cells, 0.75f);
	// };
}

// ad/ad_mon_deflector.qc:77
void ad_deflect_shieldoff ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_shieldoff, 21);
	const Ent self = game::self ();
	// self.takedamage = ad_DAMAGE_AIM; // Grenades can make contact
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.ad_bouncegrenade = ad_FALSE;  // Reset to default
	self.set (&qfields::ad_bouncegrenade, 0.0f);
	// self.ad_reflectnails = ad_FALSE;  // Allow nail projectiles
	self.set (&qfields::ad_reflectnails, 0.0f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_reflectaxe = ad_FALSE;  // Allow axe damage
	self.set (&qfields::ad_reflectaxe, 0.0f);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = 0; self.ad_resist_cells = 0.5;
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.5f);
	// };
}

// ad/ad_mon_deflector.qc:89
void ad_deflect_shieldsound_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_shieldsound_on, 6);
	// sound (self, ad_CHAN_ITEM, "deflector/shield_on.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(68903, "deflector/shield_on.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(553182, 5, qct::sound);
	// };
}

// ad/ad_mon_deflector.qc:94
void ad_deflect_shieldsound_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_shieldsound_off, 6);
	// sound (self, ad_CHAN_ITEM, "deflector/shield_off.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(68904, "deflector/shield_off.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(553189, 5, qct::sound);
	// };
}

// ad/ad_mon_deflector.qc:99
void ad_deflect_shieldparticle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_shieldparticle, 5);
	const Ent self = game::self ();
	float t1;
	int t0;
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.pos1_z = self.pos1_z - (random()*20);
	t0 = QI(self->pos1.z);
	t1 = qbi::random() * 20.0f;
	t0 = QI(QF(t0) - t1);
	QSETF(G->self, fld::pos1_z, 553198, QF(t0));
	// self.cnt = rint(5 + random()*10);
	t0 = QI(qbi::random() * 10.0f);
	F(OFS_RETURN) = qbi::rint(5.0f + QF(t0));
	self.set (&qfields::cnt, F(OFS_RETURN));
	// if (self.spawnflags & ad_MON_DEFLECTOR_PLASMA)
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_particle_explode(self.pos1, self.cnt, 1, ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_UPWARD);
		qc::ad_particle_explode(self->pos1, self->cnt, 1.0f, G->FL_CLIENT_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		// };
		return;
	}
	// ad_particle_explode(self.pos1, self.cnt, 1, ad_PARTICLE_BURST_YELLOW, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode(self->pos1, self->cnt, 1.0f, G->TRUE_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// };
}

// ad/ad_mon_deflector.qc:112
void ad_deflect_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand1, 2);
	// void() ad_deflect_stand1=[ $stand1, ad_deflect_stand2] {ad_ai_stand();
	QCPP_STATE(0.0f, G->ad_deflect_stand2);
	qc::ad_ai_stand();
	// if (self.ad_weaponstate == ad_DEFLECT_WALK && self.health > 0) {
	if (E(G->self)->ad_weaponstate == G->TRUE_ && E(G->self)->health > 0.0f)
	{
		// self.ad_weaponstate = ad_DEFLECT_IDLE;
		game::self ().set (&qfields::ad_weaponstate, 0.0f);
		// ad_deflect_stands7();
		qc::ad_deflect_stands7();
		// };
		return;
	}
	// else ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// };
}

// ad/ad_mon_deflector.qc:123
void ad_deflect_stands7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stands7, 2);
	// void() ad_deflect_stands7=[ $fieldon7, ad_deflect_stands6] {ad_ai_stand();
	QCPP_STATE(125.0f, G->ad_deflect_stands6);
	QCPP_CALL(553240, 0, qct::ad_ai_stand);
	// ad_deflect_shieldoff();ad_deflect_shieldsound_off();};
	QCPP_CALL(553241, 0, qct::ad_deflect_shieldoff);
	QCPP_CALL(553242, 0, qct::ad_deflect_shieldsound_off);
}

// ad/ad_mon_deflector.qc:125
void ad_deflect_stands6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stands6, 2);
	// void() ad_deflect_stands6=[ $fieldon6, ad_deflect_stands5] {ad_ai_stand();};
	QCPP_STATE(124.0f, G->ad_deflect_stands5);
	QCPP_CALL(553245, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:126
void ad_deflect_stands5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stands5, 2);
	// void() ad_deflect_stands5=[ $fieldon5, ad_deflect_stand2] {ad_ai_stand();};
	QCPP_STATE(123.0f, G->ad_deflect_stand2);
	QCPP_CALL(553248, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:129
void ad_deflect_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand2, 2);
	// void() ad_deflect_stand2=[ $stand2, ad_deflect_stand3] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_deflect_stand3);
	QCPP_CALL(553251, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:130
void ad_deflect_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand3, 2);
	// void() ad_deflect_stand3=[ $stand3, ad_deflect_stand4] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_deflect_stand4);
	QCPP_CALL(553254, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:131
void ad_deflect_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand4, 2);
	// void() ad_deflect_stand4=[ $stand4, ad_deflect_stand5] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_deflect_stand5);
	QCPP_CALL(553257, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:132
void ad_deflect_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand5, 2);
	// void() ad_deflect_stand5=[ $stand5, ad_deflect_stand6] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_deflect_stand6);
	QCPP_CALL(553260, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:133
void ad_deflect_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand6, 2);
	// void() ad_deflect_stand6=[ $stand6, ad_deflect_stand7] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_deflect_stand7);
	QCPP_CALL(553263, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:134
void ad_deflect_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_stand7, 2);
	// void() ad_deflect_stand7=[ $stand7, ad_deflect_stand1] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_deflect_stand1);
	QCPP_CALL(553266, 0, qct::ad_ai_stand);
}

// ad/ad_mon_deflector.qc:138
void ad_deflect_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk1, 3);
	// void() ad_deflect_walk1=[ $walk1, ad_deflect_walk2] {ad_ai_walk(2);
	QCPP_STATE(7.0f, G->ad_deflect_walk2);
	qc::ad_ai_walk(2.0f);
	// if (self.ad_weaponstate == ad_DEFLECT_IDLE && self.health > 0) {
	if (E(G->self)->ad_weaponstate == G->cVR_OffHand && E(G->self)->health > 0.0f)
	{
		// self.ad_weaponstate = ad_DEFLECT_WALK;
		game::self ().set (&qfields::ad_weaponstate, G->TRUE_);
		// ad_deflect_walks5();
		qc::ad_deflect_walks5();
		// };
		return;
	}
	// else ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// };
}

// ad/ad_mon_deflector.qc:148
void ad_deflect_walks5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walks5, 3);
	// void() ad_deflect_walks5=[ $fieldon5, ad_deflect_walks6] {ad_ai_walk(0);
	QCPP_STATE(123.0f, G->ad_deflect_walks6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(553286, 1, qct::ad_ai_walk);
	// ad_deflect_shieldon();ad_deflect_shieldsound_on();};
	QCPP_CALL(553287, 0, qct::ad_deflect_shieldon);
	QCPP_CALL(553288, 0, qct::ad_deflect_shieldsound_on);
}

// ad/ad_mon_deflector.qc:150
void ad_deflect_walks6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walks6, 3);
	// void() ad_deflect_walks6=[ $fieldon6, ad_deflect_walks7] {ad_ai_walk(0);};
	QCPP_STATE(124.0f, G->ad_deflect_walks7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(553292, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:151
void ad_deflect_walks7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walks7, 3);
	// void() ad_deflect_walks7=[ $fieldon7, ad_deflect_walk2] {ad_ai_walk(0);};
	QCPP_STATE(125.0f, G->ad_deflect_walk2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(553296, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:154
void ad_deflect_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk2, 2);
	// void() ad_deflect_walk2=[ $walk2, ad_deflect_walk3] {
	QCPP_STATE(8.0f, G->ad_deflect_walk3);
	// ad_deflect_shieldparticle(); ad_monster_footstep(ad_FALSE);ad_ai_walk(4);};
	QCPP_CALL(553299, 0, qct::ad_deflect_shieldparticle);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(553301, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(553303, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:156
void ad_deflect_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk3, 3);
	// void() ad_deflect_walk3=[ $walk3, ad_deflect_walk4] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_deflect_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(553307, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:157
void ad_deflect_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk4, 3);
	// void() ad_deflect_walk4=[ $walk4, ad_deflect_walk5] {ad_ai_walk(3);};
	QCPP_STATE(10.0f, G->ad_deflect_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553311, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:158
void ad_deflect_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk5, 3);
	// void() ad_deflect_walk5=[ $walk5, ad_deflect_walk6] {ad_ai_walk(1);};
	QCPP_STATE(11.0f, G->ad_deflect_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(553315, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:159
void ad_deflect_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk6, 3);
	// void() ad_deflect_walk6=[ $walk6, ad_deflect_walk7] {ad_ai_walk(2);};
	QCPP_STATE(12.0f, G->ad_deflect_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(553319, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:160
void ad_deflect_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk7, 3);
	// void() ad_deflect_walk7=[ $walk7, ad_deflect_walk8] {ad_ai_walk(2);};
	QCPP_STATE(13.0f, G->ad_deflect_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(553323, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:161
void ad_deflect_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk8, 3);
	// void() ad_deflect_walk8=[ $walk8, ad_deflect_walk9] {ad_ai_walk(1);};
	QCPP_STATE(14.0f, G->ad_deflect_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(553327, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:162
void ad_deflect_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk9, 3);
	// void() ad_deflect_walk9=[ $walk9, ad_deflect_walk10] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_deflect_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(553331, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:163
void ad_deflect_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk10, 2);
	// void() ad_deflect_walk10=[ $walk10, ad_deflect_walk11] {
	QCPP_STATE(16.0f, G->ad_deflect_walk11);
	// ad_deflect_shieldparticle(); ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_CALL(553334, 0, qct::ad_deflect_shieldparticle);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(553336, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(553338, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:165
void ad_deflect_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk11, 3);
	// void() ad_deflect_walk11=[ $walk11, ad_deflect_walk12] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_deflect_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(553342, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:166
void ad_deflect_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk12, 3);
	// void() ad_deflect_walk12=[ $walk12, ad_deflect_walk13] {ad_ai_walk(1);};
	QCPP_STATE(18.0f, G->ad_deflect_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(553346, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:167
void ad_deflect_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk13, 3);
	// void() ad_deflect_walk13=[ $walk13, ad_deflect_walk14] {ad_ai_walk(2);};
	QCPP_STATE(19.0f, G->ad_deflect_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(553350, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:168
void ad_deflect_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk14, 3);
	// void() ad_deflect_walk14=[ $walk14, ad_deflect_walk15] {ad_ai_walk(3);};
	QCPP_STATE(20.0f, G->ad_deflect_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553354, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:169
void ad_deflect_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk15, 3);
	// void() ad_deflect_walk15=[ $walk15, ad_deflect_walk16] {ad_ai_walk(4);};
	QCPP_STATE(21.0f, G->ad_deflect_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(553358, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:170
void ad_deflect_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_walk16, 3);
	// void() ad_deflect_walk16=[ $walk16, ad_deflect_walk1] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_deflect_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(553362, 1, qct::ad_ai_walk);
}

// ad/ad_mon_deflector.qc:180
void ad_deflect_run (float ad_movespd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_run, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.ad_weaponstate == ad_DEFLECT_IDLE) {
	if (E(G->self)->ad_weaponstate == G->cVR_OffHand)
	{
		// self.ad_weaponstate = ad_DEFLECT_RUN;
		game::self ().set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
		// ad_deflect_shieldsound_on();
		qc::ad_deflect_shieldsound_on();
	}
	// ad_deflect_shieldon();
	qc::ad_deflect_shieldon();
	// if (self.enemy) {
	if (E(G->self)->enemy)
	{
		// if (self.ad_walkframe > 0 && self.ad_attack_switch < time) {
		t0 = E(G->self)->ad_walkframe > 0.0f;
		if (QI(t0))
		{
			t1 = E(G->self)->ad_attack_switch < G->time;
		}
		if (t0 && t1)
		{
			// self.ad_attack_switch = time + 1 + random();
			t0 = G->time + 1.0f;
			t0 = t0 + qbi::random();
			game::self ().set (&qfields::ad_attack_switch, t0);
			// ad_enemy_vis = ad_visible(self.enemy);
			G->ad_enemy_vis = qc::ad_visible(QI(E(G->self)->enemy.bits ()));
			// if (!ad_enemy_vis) self.think = ad_deflect_fast1;
			if (!QI(G->ad_enemy_vis))
			{
				game::self ().set (&qfields::think, G->ad_deflect_fast1);
				// else self.think = ad_deflect_slow1;
			}
			else
			{
				game::self ().set (&qfields::think, G->ad_deflect_slow1);
				// ad_ai_run(ad_movespd);
			}
		}
	}
	qc::ad_ai_run(ad_movespd);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_deflector.qc:215
void ad_deflect_slow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow1, 5);
	// void() ad_deflect_slow1=[ $walk1, ad_deflect_slow2 ] {self.ad_walkframe=0;ad_deflect_run(3);};
	QCPP_STATE(7.0f, G->ad_deflect_slow2);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_deflect_run(3.0f);
}

// ad/ad_mon_deflector.qc:216
void ad_deflect_slow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow2, 2);
	// void() ad_deflect_slow2=[ $walk2, ad_deflect_slow3 ] {
	QCPP_STATE(8.0f, G->ad_deflect_slow3);
	// ad_deflect_shieldparticle(); ad_monster_footstep(ad_FALSE); ad_deflect_run(6);
	QCPP_CALL(553416, 0, qct::ad_deflect_shieldparticle);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(553418, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(553420, 1, qct::ad_deflect_run);
	// };
}

// ad/ad_mon_deflector.qc:219
void ad_deflect_slow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow3, 3);
	// void() ad_deflect_slow3=[ $walk3, ad_deflect_slow4 ] {ad_deflect_run(6);};
	QCPP_STATE(9.0f, G->ad_deflect_slow4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(553424, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:220
void ad_deflect_slow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow4, 3);
	// void() ad_deflect_slow4=[ $walk4, ad_deflect_slow5 ] {ad_deflect_run(4.5);};
	QCPP_STATE(10.0f, G->ad_deflect_slow5);
	F(OFS_PARM0) = 4.5f;
	QCPP_CALL(553428, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:221
void ad_deflect_slow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow5, 3);
	// void() ad_deflect_slow5=[ $walk5, ad_deflect_slow6 ] {ad_deflect_run(1.5);};
	QCPP_STATE(11.0f, G->ad_deflect_slow6);
	F(OFS_PARM0) = 1.5f;
	QCPP_CALL(553432, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:222
void ad_deflect_slow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow6, 3);
	// void() ad_deflect_slow6=[ $walk6, ad_deflect_slow7 ] {ad_deflect_run(3);};
	QCPP_STATE(12.0f, G->ad_deflect_slow7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553436, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:223
void ad_deflect_slow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow7, 3);
	// void() ad_deflect_slow7=[ $walk7, ad_deflect_slow8 ] {ad_deflect_run(3);};
	QCPP_STATE(13.0f, G->ad_deflect_slow8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553440, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:224
void ad_deflect_slow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow8, 3);
	// void() ad_deflect_slow8=[ $walk8, ad_deflect_slow9 ] {ad_deflect_run(1.5);};
	QCPP_STATE(14.0f, G->ad_deflect_slow9);
	F(OFS_PARM0) = 1.5f;
	QCPP_CALL(553444, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:225
void ad_deflect_slow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow9, 3);
	// void() ad_deflect_slow9=[ $walk9, ad_deflect_slow10] {ad_deflect_run(3);};
	QCPP_STATE(15.0f, G->ad_deflect_slow10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553448, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:226
void ad_deflect_slow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow10, 2);
	// void() ad_deflect_slow10=[ $walk10, ad_deflect_slow11] {
	QCPP_STATE(16.0f, G->ad_deflect_slow11);
	// ad_deflect_shieldparticle(); ad_monster_footstep(ad_FALSE); ad_deflect_run(6);
	QCPP_CALL(553451, 0, qct::ad_deflect_shieldparticle);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(553453, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(553455, 1, qct::ad_deflect_run);
	// };
}

// ad/ad_mon_deflector.qc:229
void ad_deflect_slow11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow11, 3);
	// void() ad_deflect_slow11=[ $walk11, ad_deflect_slow12] {ad_deflect_run(6);};
	QCPP_STATE(17.0f, G->ad_deflect_slow12);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(553459, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:230
void ad_deflect_slow12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow12, 3);
	// void() ad_deflect_slow12=[ $walk12, ad_deflect_slow13] {ad_deflect_run(1.5);};
	QCPP_STATE(18.0f, G->ad_deflect_slow13);
	F(OFS_PARM0) = 1.5f;
	QCPP_CALL(553463, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:231
void ad_deflect_slow13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow13, 3);
	// void() ad_deflect_slow13=[ $walk13, ad_deflect_slow14] {ad_deflect_run(3);};
	QCPP_STATE(19.0f, G->ad_deflect_slow14);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553467, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:232
void ad_deflect_slow14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow14, 3);
	// void() ad_deflect_slow14=[ $walk14, ad_deflect_slow15] {ad_deflect_run(4.5);};
	QCPP_STATE(20.0f, G->ad_deflect_slow15);
	F(OFS_PARM0) = 4.5f;
	QCPP_CALL(553471, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:233
void ad_deflect_slow15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow15, 3);
	// void() ad_deflect_slow15=[ $walk15, ad_deflect_slow16] {ad_deflect_run(6);};
	QCPP_STATE(21.0f, G->ad_deflect_slow16);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(553475, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:234
void ad_deflect_slow16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_slow16, 3);
	// void() ad_deflect_slow16=[ $walk16, ad_deflect_slow1] {ad_deflect_run(3);};
	QCPP_STATE(22.0f, G->ad_deflect_slow1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(553479, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:238
void ad_deflect_fast1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast1, 5);
	// void() ad_deflect_fast1=[ $run1, ad_deflect_fast2] {self.ad_walkframe=0;ad_deflect_run(18); };
	QCPP_STATE(23.0f, G->ad_deflect_fast2);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_deflect_run(18.0f);
}

// ad/ad_mon_deflector.qc:239
void ad_deflect_fast2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast2, 3);
	// void() ad_deflect_fast2=[ $run2, ad_deflect_fast3] {ad_deflect_run(14);};
	QCPP_STATE(24.0f, G->ad_deflect_fast3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(553489, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:240
void ad_deflect_fast3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast3, 2);
	// void() ad_deflect_fast3=[ $run3, ad_deflect_fast4] {
	QCPP_STATE(25.0f, G->ad_deflect_fast4);
	// ad_deflect_shieldparticle(); ad_monster_footstep(ad_FALSE); ad_deflect_run(7);
	QCPP_CALL(553492, 0, qct::ad_deflect_shieldparticle);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(553494, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(553496, 1, qct::ad_deflect_run);
	// };
}

// ad/ad_mon_deflector.qc:243
void ad_deflect_fast4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast4, 3);
	// void() ad_deflect_fast4=[ $run4, ad_deflect_fast5] {ad_deflect_run(12);};
	QCPP_STATE(26.0f, G->ad_deflect_fast5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(553500, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:244
void ad_deflect_fast5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast5, 3);
	// void() ad_deflect_fast5=[ $run5, ad_deflect_fast6] {ad_deflect_run(14);};
	QCPP_STATE(27.0f, G->ad_deflect_fast6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(553504, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:245
void ad_deflect_fast6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast6, 3);
	// void() ad_deflect_fast6=[ $run6, ad_deflect_fast7] {ad_deflect_run(14);};
	QCPP_STATE(28.0f, G->ad_deflect_fast7);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(553508, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:246
void ad_deflect_fast7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast7, 2);
	// void() ad_deflect_fast7=[ $run7, ad_deflect_fast8] {
	QCPP_STATE(29.0f, G->ad_deflect_fast8);
	// ad_deflect_shieldparticle(); ad_monster_footstep(ad_FALSE); ad_deflect_run(7);
	QCPP_CALL(553511, 0, qct::ad_deflect_shieldparticle);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(553513, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(553515, 1, qct::ad_deflect_run);
	// };
}

// ad/ad_mon_deflector.qc:249
void ad_deflect_fast8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fast8, 3);
	// void() ad_deflect_fast8=[ $run8, ad_deflect_fast1] {ad_deflect_run(11);};
	QCPP_STATE(30.0f, G->ad_deflect_fast1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(553519, 1, qct::ad_deflect_run);
}

// ad/ad_mon_deflector.qc:255
void ad_deflect_fireflame (float ad_fire_explode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fireflame, 2);
	const Ent self = game::self ();
	float ad_expl_type, ad_targetang;
	int t1;
	glm::vec3 ad_org, ad_eorg, ad_torg, ad_dir, ad_ang, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "deflector/flame_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68905, "deflector/flame_fire.wav"), 1.0f, G->TRUE_);
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_eorg = ad_org + ad_attack_vector('16 0 16');
	ad_eorg = ad_org + qc::ad_attack_vector(glm::vec3(16.0f, 0.0f, 16.0f));
	// if (ad_fire_explode == ad_TRUE) {
	if (ad_fire_explode == G->TRUE_)
	{
		// self.ad_proj_attarc = 1 + ad_skill;
		self.set (&qfields::ad_proj_attarc, 1.0f + G->ad_skill);
		// if (self.ad_proj_attarc > 3) self.ad_proj_attarc = 3;
		if (self->ad_proj_attarc > 3.0f)
		{
			self.set (&qfields::ad_proj_attarc, 3.0f);
		}
		// self.ad_proj_attarc = -self.ad_proj_attarc;
		self.set (&qfields::ad_proj_attarc, 0.0f - self->ad_proj_attarc);
		// if (random() < 0.5) ad_expl_type = ad_EXPLODE_MED;
		t1 = QI(qbi::random() < 0.5f);
		if (t1)
		{
			ad_expl_type = G->VR_ATT_DAGGER_;
			// else ad_expl_type = ad_EXPLODE_SMALL;
		}
		else
		{
			ad_expl_type = G->TRUE_;
			// ad_SpawnExplosion(ad_expl_type, ad_eorg, "deflector/flame_explode.wav");
		}
		qc::ad_SpawnExplosion(ad_expl_type, ad_eorg, QSTR(68909, "deflector/flame_explode.wav"));
		// else {
		// if (random() > 0.5) ad_SpawnProjectileSmoke(ad_eorg, 200, 50, 250);
	}
	else
	{
		t1 = QI(qbi::random() > 0.5f);
		if (t1)
		{
			qc::ad_SpawnProjectileSmoke(ad_eorg, 200.0f, 50.0f, 250.0f);
		}
		// makevectors (self.angles);
	}
	QBUILTIN(qb::makevectors, self->angles);
	// ad_torg = self.enemy.origin + (v_right * (self.ad_proj_attarc*24));
	v0 = E(self->enemy)->origin;
	ad_torg = v0 + (G->v_right * (self->ad_proj_attarc * 24.0f));
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_FLAME);
	ad_targetang = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = (v_forward + (v_up * (random()*0.1)) ) * ad_SPEED_FLAME;
	t1 = QI(qbi::random() * 0.100000001f);
	ad_dir = (G->v_forward + (G->v_up * QF(t1))) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_Launch_Flame (self, ad_org, ad_dir, ad_FLAME_RED, -1, -1, ad_SPEED_FLAME);
	qc::ad_Launch_Flame(G->self.ofs (), ad_org, ad_dir, G->cVR_OffHand, -1.0f, -1.0f, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_proj_attarc = self.ad_proj_attarc + 1;
	self.set (&qfields::ad_proj_attarc, self->ad_proj_attarc + 1.0f);
	// };
}

// ad/ad_mon_deflector.qc:311
void ad_deflect_flameframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_flameframe, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_deflect_flameframe;
	self.set (&qfields::think, G->ad_deflect_flameframe);
	// if (self.ad_walkframe < 0) {
	if (self->ad_walkframe < 0.0f)
	{
		// self.frame = $attack20;
		self.set (&qfields::frame, 50.0f);
		// ad_deflect_shieldon(); ad_deflect_shieldsound_on();
		qc::ad_deflect_shieldon();
		qc::ad_deflect_shieldsound_on();
		// self.ad_attack_timer = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random();
		self.set (&qfields::ad_attack_timer, t0);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
		// else if (self.ad_walkframe == 0) { self.frame = $attack1;
	}
	else if (self->ad_walkframe == 0.0f)
	{
		self.set (&qfields::frame, 31.0f);
		// self.ad_attack_switch = self.ad_attack_timer = 0;
		self.set (&qfields::ad_attack_timer, 0.0f);
		self.set (&qfields::ad_attack_switch, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "deflector/melee_attack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68910, "deflector/melee_attack.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 1) { self.frame = $attack2;ad_ai_face();
	}
	else if (self->ad_walkframe == 1.0f)
	{
		self.set (&qfields::frame, 32.0f);
		qc::ad_ai_face();
		// ad_deflect_shieldoff(); ad_deflect_shieldsound_off();
		qc::ad_deflect_shieldoff();
		qc::ad_deflect_shieldsound_off();
		// else if (self.ad_walkframe == 2) { self.frame = $attack3; ad_ai_face();}
	}
	else if (self->ad_walkframe == 2.0f)
	{
		self.set (&qfields::frame, 33.0f);
		qc::ad_ai_face();
		// else if (self.ad_walkframe == 3) { self.frame = $attack14; ad_ai_face();
	}
	else if (self->ad_walkframe == 3.0f)
	{
		self.set (&qfields::frame, 44.0f);
		qc::ad_ai_face();
		// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
		F(OFS_RETURN) = qc::ad_SpriteCount_Flame(self->ad_proj_attqty);
		self.set (&qfields::ad_attack_count, F(OFS_RETURN));
		// else if (self.ad_walkframe == 4) { self.frame = $attack15; ad_ai_face();}
	}
	else if (self->ad_walkframe == 4.0f)
	{
		self.set (&qfields::frame, 45.0f);
		qc::ad_ai_face();
		// else if (self.ad_walkframe == 5) { self.frame = $attack16; ad_deflect_fireflame(ad_TRUE);}
	}
	else if (self->ad_walkframe == 5.0f)
	{
		self.set (&qfields::frame, 46.0f);
		qc::ad_deflect_fireflame(G->TRUE_);
		// else if (self.ad_walkframe >= 6) {
	}
	else if (self->ad_walkframe >= 6.0f)
	{
		// self.ad_attack_count = self.ad_attack_count - 1;
		self.set (&qfields::ad_attack_count, self->ad_attack_count - 1.0f);
		// if (self.ad_attack_count > 0) {
		if (self->ad_attack_count > 0.0f)
		{
			// self.frame = $attack17;
			self.set (&qfields::frame, 47.0f);
			// ad_deflect_fireflame(ad_FALSE);
			qc::ad_deflect_fireflame(G->cVR_OffHand);
			// self.nextthink = time + 0.05;
			self.set (&qfields::nextthink, G->time + 0.0500000007f);
			// else {
			// self.frame = $attack19;
		}
		else
		{
			self.set (&qfields::frame, 49.0f);
			// self.ad_walkframe = -10;
			self.set (&qfields::ad_walkframe, -10.0f);
			// if (self.ad_attack_rage == ad_TRUE) {
			if (self->ad_attack_rage == G->TRUE_)
			{
				// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
				F(OFS_RETURN) = qc::ad_SpriteCount_Flame(self->ad_proj_attqty);
				self.set (&qfields::ad_attack_count, F(OFS_RETURN));
				// if (ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) {
				t0 = qc::ad_HazardProjectile_CheckLimit(G->self.ofs (), self->ad_attack_count) != 0.0f;
				if (QI(t0))
				{
					// if (ad_ai_checkmelee(ad_MONAI_RANGEDEFLECT,ad_FALSE) &&
					t0 = qc::ad_ai_checkmelee(G->VR_BUZZ_FLING_, G->cVR_OffHand);
					if (t0 != 0.0f)
					{
						// ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE)) {
						F(OFS_RETURN) = qc::ad_visxray(QI(self->enemy.bits ()), self->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
					}
					if (t0 && F(OFS_RETURN))
					{
						// self.frame = $attack3;
						self.set (&qfields::frame, 33.0f);
						// self.ad_walkframe = 1;
						self.set (&qfields::ad_walkframe, 1.0f);
					}
					// self.ad_walkframe = self.ad_walkframe + 1;
				}
			}
		}
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_deflector.qc:382
void ad_deflect_fireplasma (float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fireplasma, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, ad_targ_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// self.ad_attack_count = self.ad_attack_count + 1;
	self.set (&qfields::ad_attack_count, self->ad_attack_count + 1.0f);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_DEFLECTBOLT + (ad_skill * ad_SPEED_DEFLECTBSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_BAT_MIN_SPEED_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_targ_org = self.ad_attack_track + '0 0 -16' + (v_right * (ad_sideang * 24));
	ad_targ_org = (self->ad_attack_track + glm::vec3(0.0f, 0.0f, -16.0f)) + (G->v_right * (ad_sideang * 24.0f));
	// ad_dir = normalize(ad_targ_org - self.origin);
	ad_dir = qbi::normalize(ad_targ_org - self->origin);
	// ad_launch_plasma(ad_org, ad_dir, ad_CT_MONDEFLECTOR, self.ad_attack_speed);
	qc::ad_launch_plasma(ad_org, ad_dir, G->ad_CT_MONDEFLECTOR, self->ad_attack_speed);
	// };
}

// ad/ad_mon_deflector.qc:405
void ad_deflect_plasmaframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_plasmaframe, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_deflect_plasmaframe;
	self.set (&qfields::think, G->ad_deflect_plasmaframe);
	// if (self.ad_walkframe == 0) { self.frame = $attack1; ad_ai_face();
	switch (qcpp_case(self->ad_walkframe))
	{
	case 0:
		self.set (&qfields::frame, 31.0f);
		qc::ad_ai_face();
		// self.ad_attack_count = self.ad_attack_switch = self.ad_attack_timer = 0;
		self.set (&qfields::ad_attack_timer, 0.0f);
		self.set (&qfields::ad_attack_switch, 0.0f);
		self.set (&qfields::ad_attack_count, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "deflector/melee_attack.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68910, "deflector/melee_attack.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 1) { self.frame = $attack2; ad_ai_face();
		break;
	case 1:
		self.set (&qfields::frame, 32.0f);
		qc::ad_ai_face();
		// self.ad_attack_track = ad_SUB_orgEnemyTarget();
		QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
		self.set (&qfields::ad_attack_track, QV(OFS_RETURN));
		// ad_deflect_shieldoff(); ad_deflect_shieldsound_off();
		qc::ad_deflect_shieldoff();
		qc::ad_deflect_shieldsound_off();
		// else if (self.ad_walkframe == 2) { self.frame = $attack3; ad_ai_trackenemy();}
		break;
	case 2:
		self.set (&qfields::frame, 33.0f);
		qc::ad_ai_trackenemy();
		// else if (self.ad_walkframe == 3) { self.frame = $attack14; ad_ai_trackenemy();}
		break;
	case 3:
		self.set (&qfields::frame, 44.0f);
		qc::ad_ai_trackenemy();
		// else if (self.ad_walkframe == 4) { self.frame = $attack15; ad_deflect_fireplasma(0);}
		break;
	case 4:
		self.set (&qfields::frame, 45.0f);
		qc::ad_deflect_fireplasma(0.0f);
		// else if (self.ad_walkframe == 5) { self.frame = $attack16; ad_ai_trackenemy();}
		break;
	case 5:
		self.set (&qfields::frame, 46.0f);
		qc::ad_ai_trackenemy();
		// else if (self.ad_walkframe == 6) { self.frame = $attack17; ad_deflect_fireplasma(-1);}
		break;
	case 6:
		self.set (&qfields::frame, 47.0f);
		qc::ad_deflect_fireplasma(-1.0f);
		// else if (self.ad_walkframe == 7) { self.frame = $attack18; ad_ai_trackenemy();}
		break;
	case 7:
		self.set (&qfields::frame, 48.0f);
		qc::ad_ai_trackenemy();
		// else if (self.ad_walkframe == 8) { self.frame = $attack19; ad_deflect_fireplasma(1);}
		break;
	case 8:
		self.set (&qfields::frame, 49.0f);
		qc::ad_deflect_fireplasma(1.0f);
		// else if (self.ad_walkframe >= 9) {
		break;
	default:
		if (self->ad_walkframe >= 9.0f)
		{
			// if (self.ad_attack_rage == ad_FALSE) self.ad_attack_count = self.ad_proj_attqty_z+1;
			if (self->ad_attack_rage == G->cVR_OffHand)
			{
				self.set (&qfields::ad_attack_count, self->ad_proj_attqty.z + 1.0f);
			}
			// if (self.ad_attack_count <= self.ad_proj_attqty_z &&
			t0 = self->ad_attack_count <= self->ad_proj_attqty.z;
			if (QI(t0))
			{
				// ad_visxray(self.enemy, self.ad_attack_offset, '0 0 0', ad_FALSE) ) {
				F(OFS_RETURN) = qc::ad_visxray(QI(self->enemy.bits ()), self->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand);
			}
			if (t0 && F(OFS_RETURN))
			{
				// self.ad_walkframe = 3; self.frame = $attack14; ad_ai_trackenemy();
				self.set (&qfields::ad_walkframe, 3.0f);
				self.set (&qfields::frame, 44.0f);
				qc::ad_ai_trackenemy();
				// else {
				// self.frame = $attack20;
			}
			else
			{
				self.set (&qfields::frame, 50.0f);
				// ad_deflect_shieldon(); ad_deflect_shieldsound_on();
				qc::ad_deflect_shieldon();
				qc::ad_deflect_shieldsound_on();
				// self.ad_attack_timer = time + 1 + random();
				t0 = G->time + 1.0f;
				t0 = t0 + qbi::random();
				self.set (&qfields::ad_attack_timer, t0);
				// self.ad_attack_state = ad_AS_STRAIGHT;
				self.set (&qfields::ad_attack_state, G->TRUE_);
				// self.think = self.ad_th_run;
				self.set (&qfields::think, self->ad_th_run);
				// self.ad_walkframe = self.ad_walkframe + 1;
			}
		}
		break;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_deflector.qc:456
void ad_deflect_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_melee, 10);
	const Ent self = game::self ();
	// self.ad_walkframe = 0;  // Frame counter
	self.set (&qfields::ad_walkframe, 0.0f);
	// self.ad_attack_count = 0; // Plasma/Flame counter
	self.set (&qfields::ad_attack_count, 0.0f);
	// self.ad_attack_switch = 0; // switching run modes
	self.set (&qfields::ad_attack_switch, 0.0f);
	// if (self.spawnflags & ad_MON_DEFLECTOR_PLASMA) ad_deflect_plasmaframe();
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_deflect_plasmaframe();
		// };
		return;
	}
	// else ad_deflect_flameframe();
	qc::ad_deflect_flameframe();
	// };
}

// ad/ad_mon_deflector.qc:469
void ad_deflect_fire_rocket (float ad_sideang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fire_rocket, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, ad_torg, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "deflector/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68911, "deflector/rocket_fire.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_DEFLECTROCKET + (ad_skill * ad_SPEED_DEFLECTRSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_DEFLECTROCKET + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_meleeoffset);
	// ad_torg = self.ad_attack_track + (v_right * (ad_sideang * 24));
	ad_torg = self->ad_attack_track + (G->v_right * (ad_sideang * 24.0f));
	// ad_dir = normalize(ad_torg - ad_org);
	ad_dir = qbi::normalize(ad_torg - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_DEFLECT1, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_DEFLECT1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_deflector.qc:494
void ad_deflect_rocketframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_rocketframe, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_deflect_rocketframe;
	self.set (&qfields::think, G->ad_deflect_rocketframe);
	// if (self.ad_walkframe == 0) { ad_ai_face();
	switch (qcpp_case(self->ad_walkframe))
	{
	case 0:
		qc::ad_ai_face();
		// self.frame = $attackp1;
		self.set (&qfields::frame, 112.0f);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// self.ad_attack_track = ad_SUB_orgEnemyTarget();
		QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
		self.set (&qfields::ad_attack_track, QV(OFS_RETURN));
		// sound (self, ad_CHAN_WEAPON, "deflector/rocket_load.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68912, "deflector/rocket_load.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 1) {
		break;
	case 1:
		// ad_ai_trackenemy(); self.frame = $attackp2;
		qc::ad_ai_trackenemy();
		self.set (&qfields::frame, 113.0f);
		// ad_deflect_shieldoff(); ad_deflect_shieldsound_off();
		qc::ad_deflect_shieldoff();
		qc::ad_deflect_shieldsound_off();
		// else if (self.ad_walkframe == 2) { ad_ai_trackenemy(); self.frame = $attackp3; }
		break;
	case 2:
		qc::ad_ai_trackenemy();
		self.set (&qfields::frame, 114.0f);
		// else if (self.ad_walkframe == 3) { ad_ai_trackenemy(); self.frame = $attackp4; }
		break;
	case 3:
		qc::ad_ai_trackenemy();
		self.set (&qfields::frame, 115.0f);
		// else if (self.ad_walkframe == 4) { self.frame = $attackp5; ad_deflect_fire_rocket(0); }
		break;
	case 4:
		self.set (&qfields::frame, 116.0f);
		qc::ad_deflect_fire_rocket(0.0f);
		// else if (self.ad_walkframe == 5) { self.frame = $attackp4;
		break;
	case 5:
		self.set (&qfields::frame, 115.0f);
		// if (ad_skill >= ad_SKILL_NORMAL) ad_deflect_fire_rocket(-1); }
		if (G->ad_skill >= G->TRUE_)
		{
			qc::ad_deflect_fire_rocket(-1.0f);
		}
		// else if (self.ad_walkframe == 6) { self.frame = $attackp5;
		break;
	case 6:
		self.set (&qfields::frame, 116.0f);
		// if (ad_skill >= ad_SKILL_HARD) ad_deflect_fire_rocket(1); }
		if (G->ad_skill >= G->VR_ATT_DAGGER_)
		{
			qc::ad_deflect_fire_rocket(1.0f);
		}
		// else if (self.ad_walkframe == 7) { self.frame = $attackp4; }
		break;
	case 7:
		self.set (&qfields::frame, 115.0f);
		// else if (self.ad_walkframe == 8) { self.frame = $attackp3; }
		break;
	case 8:
		self.set (&qfields::frame, 114.0f);
		// else if (self.ad_walkframe == 9) { self.frame = $attackp2; }
		break;
	case 9:
		self.set (&qfields::frame, 113.0f);
		// else if (self.ad_walkframe >= 10) {
		break;
	default:
		if (self->ad_walkframe >= 10.0f)
		{
			// self.frame = $attackp1;
			self.set (&qfields::frame, 112.0f);
			// ad_deflect_shieldon(); ad_deflect_shieldsound_on();
			qc::ad_deflect_shieldon();
			qc::ad_deflect_shieldsound_on();
			// self.ad_attack_state = ad_AS_STRAIGHT;
			self.set (&qfields::ad_attack_state, G->TRUE_);
			// self.think = self.ad_th_run;
			self.set (&qfields::think, self->ad_th_run);
		}
		break;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_deflector.qc:535
void ad_deflector_range ()
{
	const FnFrame frame (fnum::ad_deflector_range, 3);
	const Ent self = game::self ();
	// void() ad_deflector_range = { self.ad_walkframe = 0; ad_deflect_rocketframe(); };
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_deflect_rocketframe();
}

// ad/ad_mon_deflector.qc:540
void ad_deflect_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paina1, 2);
	// void() ad_deflect_paina1=[ $paina1, ad_deflect_paina2] {};
	QCPP_STATE(76.0f, G->ad_deflect_paina2);
}

// ad/ad_mon_deflector.qc:541
void ad_deflect_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paina2, 2);
	// void() ad_deflect_paina2=[ $paina2, ad_deflect_paina3] {};
	QCPP_STATE(77.0f, G->ad_deflect_paina3);
}

// ad/ad_mon_deflector.qc:542
void ad_deflect_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paina3, 2);
	// void() ad_deflect_paina3=[ $paina3, ad_deflect_paina4] {};
	QCPP_STATE(78.0f, G->ad_deflect_paina4);
}

// ad/ad_mon_deflector.qc:543
void ad_deflect_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paina4, 2);
	// void() ad_deflect_paina4=[ $paina4, ad_deflect_slow1] {
	QCPP_STATE(79.0f, G->ad_deflect_slow1);
	// ad_deflect_shieldon();ad_deflect_shieldsound_on();};
	QCPP_CALL(554114, 0, qct::ad_deflect_shieldon);
	QCPP_CALL(554115, 0, qct::ad_deflect_shieldsound_on);
}

// ad/ad_mon_deflector.qc:548
void ad_deflect_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painb1, 2);
	// void() ad_deflect_painb1=[ $painb1, ad_deflect_painb2] {};
	QCPP_STATE(80.0f, G->ad_deflect_painb2);
}

// ad/ad_mon_deflector.qc:549
void ad_deflect_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painb2, 2);
	// void() ad_deflect_painb2=[ $painb2, ad_deflect_painb3] {};
	QCPP_STATE(81.0f, G->ad_deflect_painb3);
}

// ad/ad_mon_deflector.qc:550
void ad_deflect_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painb3, 2);
	// void() ad_deflect_painb3=[ $painb3, ad_deflect_painb4] {};
	QCPP_STATE(82.0f, G->ad_deflect_painb4);
}

// ad/ad_mon_deflector.qc:551
void ad_deflect_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painb4, 2);
	// void() ad_deflect_painb4=[ $painb4, ad_deflect_painb5] {};
	QCPP_STATE(83.0f, G->ad_deflect_painb5);
}

// ad/ad_mon_deflector.qc:552
void ad_deflect_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painb5, 2);
	// void() ad_deflect_painb5=[ $painb5, ad_deflect_slow1] {
	QCPP_STATE(84.0f, G->ad_deflect_slow1);
	// ad_deflect_shieldon();ad_deflect_shieldsound_on();};
	QCPP_CALL(554126, 0, qct::ad_deflect_shieldon);
	QCPP_CALL(554127, 0, qct::ad_deflect_shieldsound_on);
}

// ad/ad_mon_deflector.qc:557
void ad_deflect_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc1, 2);
	// void() ad_deflect_painc1=[ $painc1, ad_deflect_painc2] {};
	QCPP_STATE(85.0f, G->ad_deflect_painc2);
}

// ad/ad_mon_deflector.qc:558
void ad_deflect_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc2, 3);
	// void() ad_deflect_painc2=[ $painc2, ad_deflect_painc3] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(86.0f, G->ad_deflect_painc3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554133, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_deflector.qc:559
void ad_deflect_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc3, 2);
	// void() ad_deflect_painc3=[ $painc3, ad_deflect_painc4] {};
	QCPP_STATE(87.0f, G->ad_deflect_painc4);
}

// ad/ad_mon_deflector.qc:560
void ad_deflect_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc4, 2);
	// void() ad_deflect_painc4=[ $painc4, ad_deflect_painc5] {};
	QCPP_STATE(88.0f, G->ad_deflect_painc5);
}

// ad/ad_mon_deflector.qc:561
void ad_deflect_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc5, 2);
	// void() ad_deflect_painc5=[ $painc5, ad_deflect_painc6] {};
	QCPP_STATE(89.0f, G->ad_deflect_painc6);
}

// ad/ad_mon_deflector.qc:562
void ad_deflect_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc6, 2);
	// void() ad_deflect_painc6=[ $painc6, ad_deflect_painc7] {};
	QCPP_STATE(90.0f, G->ad_deflect_painc7);
}

// ad/ad_mon_deflector.qc:563
void ad_deflect_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc7, 2);
	// void() ad_deflect_painc7=[ $painc7, ad_deflect_painc8] {};
	QCPP_STATE(91.0f, G->ad_deflect_painc8);
}

// ad/ad_mon_deflector.qc:564
void ad_deflect_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_painc8, 2);
	// void() ad_deflect_painc8=[ $painc8, ad_deflect_slow1] {
	QCPP_STATE(92.0f, G->ad_deflect_slow1);
	// ad_deflect_shieldon();ad_deflect_shieldsound_on();};
	QCPP_CALL(554146, 0, qct::ad_deflect_shieldon);
	QCPP_CALL(554147, 0, qct::ad_deflect_shieldsound_on);
}

// ad/ad_mon_deflector.qc:569
void ad_deflect_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind1, 2);
	// void() ad_deflect_paind1=[ $paind1, ad_deflect_paind2] {};
	QCPP_STATE(93.0f, G->ad_deflect_paind2);
}

// ad/ad_mon_deflector.qc:570
void ad_deflect_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind2, 2);
	// void() ad_deflect_paind2=[ $paind2, ad_deflect_paind3] {};
	QCPP_STATE(94.0f, G->ad_deflect_paind3);
}

// ad/ad_mon_deflector.qc:571
void ad_deflect_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind3, 3);
	// void() ad_deflect_paind3=[ $paind3, ad_deflect_paind4] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(95.0f, G->ad_deflect_paind4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(554155, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_deflector.qc:572
void ad_deflect_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind4, 3);
	// void() ad_deflect_paind4=[ $paind4, ad_deflect_paind5] {ad_ai_painforward(2);};
	QCPP_STATE(96.0f, G->ad_deflect_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(554159, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_deflector.qc:573
void ad_deflect_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind5, 3);
	// void() ad_deflect_paind5=[ $paind5, ad_deflect_paind6] {ad_ai_painforward(1);};
	QCPP_STATE(97.0f, G->ad_deflect_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(554163, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_deflector.qc:574
void ad_deflect_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind6, 2);
	// void() ad_deflect_paind6=[ $paind6, ad_deflect_paind7] {};
	QCPP_STATE(98.0f, G->ad_deflect_paind7);
}

// ad/ad_mon_deflector.qc:575
void ad_deflect_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind7, 2);
	// void() ad_deflect_paind7=[ $paind7, ad_deflect_paind8] {};
	QCPP_STATE(99.0f, G->ad_deflect_paind8);
}

// ad/ad_mon_deflector.qc:576
void ad_deflect_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind8, 2);
	// void() ad_deflect_paind8=[ $paind8, ad_deflect_paind9] {};
	QCPP_STATE(100.0f, G->ad_deflect_paind9);
}

// ad/ad_mon_deflector.qc:577
void ad_deflect_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind9, 2);
	// void() ad_deflect_paind9=[ $paind9, ad_deflect_paind10] {};
	QCPP_STATE(101.0f, G->ad_deflect_paind10);
}

// ad/ad_mon_deflector.qc:578
void ad_deflect_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind10, 2);
	// void() ad_deflect_paind10=[ $paind10, ad_deflect_paind11] {};
	QCPP_STATE(102.0f, G->ad_deflect_paind11);
}

// ad/ad_mon_deflector.qc:579
void ad_deflect_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind11, 3);
	// void() ad_deflect_paind11=[ $paind11, ad_deflect_paind12] {ad_ai_painforward(1);};
	QCPP_STATE(103.0f, G->ad_deflect_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(554177, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_deflector.qc:580
void ad_deflect_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind12, 3);
	// void() ad_deflect_paind12=[ $paind12, ad_deflect_paind13] {ad_ai_painforward(1);};
	QCPP_STATE(104.0f, G->ad_deflect_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(554181, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_deflector.qc:581
void ad_deflect_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind13, 3);
	// void() ad_deflect_paind13=[ $paind13, ad_deflect_paind14] {ad_ai_painforward(1);};
	QCPP_STATE(105.0f, G->ad_deflect_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(554185, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_deflector.qc:582
void ad_deflect_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind14, 2);
	// void() ad_deflect_paind14=[ $paind14, ad_deflect_paind15] {};
	QCPP_STATE(106.0f, G->ad_deflect_paind15);
}

// ad/ad_mon_deflector.qc:583
void ad_deflect_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind15, 2);
	// void() ad_deflect_paind15=[ $paind15, ad_deflect_paind16] {};
	QCPP_STATE(107.0f, G->ad_deflect_paind16);
}

// ad/ad_mon_deflector.qc:584
void ad_deflect_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind16, 3);
	// void() ad_deflect_paind16=[ $paind16, ad_deflect_paind17] {ad_ai_pain(1);};
	QCPP_STATE(108.0f, G->ad_deflect_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(554193, 1, qct::ad_ai_pain);
}

// ad/ad_mon_deflector.qc:585
void ad_deflect_paind17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind17, 3);
	// void() ad_deflect_paind17=[ $paind17, ad_deflect_paind18] {ad_ai_pain(1);};
	QCPP_STATE(109.0f, G->ad_deflect_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(554197, 1, qct::ad_ai_pain);
}

// ad/ad_mon_deflector.qc:586
void ad_deflect_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind18, 2);
	// void() ad_deflect_paind18=[ $paind18, ad_deflect_paind19] {};
	QCPP_STATE(110.0f, G->ad_deflect_paind19);
}

// ad/ad_mon_deflector.qc:587
void ad_deflect_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_paind19, 2);
	// void() ad_deflect_paind19=[ $paind19, ad_deflect_slow1] {
	QCPP_STATE(111.0f, G->ad_deflect_slow1);
	// ad_deflect_shieldon();ad_deflect_shieldsound_on();};
	QCPP_CALL(554202, 0, qct::ad_deflect_shieldon);
	QCPP_CALL(554203, 0, qct::ad_deflect_shieldsound_on);
}

// ad/ad_mon_deflector.qc:593
void ad_deflect_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// ad_deflect_shieldoff();
		}
		qc::ad_deflect_shieldoff();
		// ad_deflect_shieldsound_off();
		qc::ad_deflect_shieldsound_off();
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.2) ad_deflect_paina1 ();
			if (self->lip < 0.200000003f)
			{
				qc::ad_deflect_paina1();
				// else if (self.lip < 0.4) ad_deflect_painb1 ();
				goto s554264;
			}
			if (self->lip < 0.400000006f)
			{
				qc::ad_deflect_painb1();
				// else if (self.lip < 0.7) ad_deflect_painc1 ();
				goto s554264;
			}
			if (self->lip < 0.699999988f)
			{
				qc::ad_deflect_painc1();
				// else {
				goto s554264;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_deflect_paind1 ();
			qc::ad_deflect_paind1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.9;
			self.set (&qfields::ad_pain_finished, G->time + 1.89999998f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_deflect_paind1 ();
			qc::ad_deflect_paind1();
		}
		// };
	}
s554264:
}

// ad/ad_mon_deflector.qc:628
void ad_deflect_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die1, 2);
	// void() ad_deflect_die1=[ $death1, ad_deflect_die2] {};
	QCPP_STATE(51.0f, G->ad_deflect_die2);
}

// ad/ad_mon_deflector.qc:629
void ad_deflect_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die2, 2);
	// void() ad_deflect_die2=[ $death2, ad_deflect_die3] {ad_monster_check_gib();};
	QCPP_STATE(52.0f, G->ad_deflect_die3);
	QCPP_CALL(554268, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_deflector.qc:630
void ad_deflect_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die3, 2);
	// void() ad_deflect_die3=[ $death3, ad_deflect_die4] {ad_monster_check_gib();
	QCPP_STATE(53.0f, G->ad_deflect_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_deflector.qc:632
void ad_deflect_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die4, 3);
	// void() ad_deflect_die4=[ $death4, ad_deflect_die5] {ad_ai_forward(14);};
	QCPP_STATE(54.0f, G->ad_deflect_die5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(554280, 1, qct::ad_ai_forward);
}

// ad/ad_mon_deflector.qc:633
void ad_deflect_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die5, 3);
	// void() ad_deflect_die5=[ $death5, ad_deflect_die6] {ad_ai_forward(2);};
	QCPP_STATE(55.0f, G->ad_deflect_die6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(554284, 1, qct::ad_ai_forward);
}

// ad/ad_mon_deflector.qc:634
void ad_deflect_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die6, 2);
	// void() ad_deflect_die6=[ $death6, ad_deflect_die7] {};
	QCPP_STATE(56.0f, G->ad_deflect_die7);
}

// ad/ad_mon_deflector.qc:635
void ad_deflect_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die7, 2);
	// void() ad_deflect_die7=[ $death7, ad_deflect_die8] {};
	QCPP_STATE(57.0f, G->ad_deflect_die8);
}

// ad/ad_mon_deflector.qc:636
void ad_deflect_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die8, 2);
	// void() ad_deflect_die8=[ $death8, ad_deflect_die9] {};
	QCPP_STATE(58.0f, G->ad_deflect_die9);
}

// ad/ad_mon_deflector.qc:637
void ad_deflect_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die9, 3);
	// void() ad_deflect_die9=[ $death9, ad_deflect_die10] {ad_ai_forward(3);};
	QCPP_STATE(59.0f, G->ad_deflect_die10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(554294, 1, qct::ad_ai_forward);
}

// ad/ad_mon_deflector.qc:638
void ad_deflect_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die10, 3);
	// void() ad_deflect_die10=[ $death10, ad_deflect_die11] {ad_ai_forward(5);};
	QCPP_STATE(60.0f, G->ad_deflect_die11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(554298, 1, qct::ad_ai_forward);
}

// ad/ad_mon_deflector.qc:639
void ad_deflect_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die11, 3);
	// void() ad_deflect_die11=[ $death11, ad_deflect_die12] {ad_ai_forward(5);};
	QCPP_STATE(61.0f, G->ad_deflect_die12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(554302, 1, qct::ad_ai_forward);
}

// ad/ad_mon_deflector.qc:640
void ad_deflect_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die12, 3);
	// void() ad_deflect_die12=[ $death12, ad_deflect_die13] {ad_ai_forward(5);};
	QCPP_STATE(62.0f, G->ad_deflect_die13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(554306, 1, qct::ad_ai_forward);
}

// ad/ad_mon_deflector.qc:641
void ad_deflect_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die13, 2);
	// void() ad_deflect_die13=[ $death13, ad_deflect_die14] {ad_monster_death_postcheck();};
	QCPP_STATE(63.0f, G->ad_deflect_die14);
	QCPP_CALL(554309, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_deflector.qc:642
void ad_deflect_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die14, 2);
	// void() ad_deflect_die14=[ $death14, ad_deflect_die14] {ad_monster_deadbody_check();};
	QCPP_STATE(64.0f, G->ad_deflect_die14);
	QCPP_CALL(554312, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_deflector.qc:645
void ad_deflect_fdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie1, 2);
	// void() ad_deflect_fdie1=[ $fdeath1, ad_deflect_fdie2] {};
	QCPP_STATE(65.0f, G->ad_deflect_fdie2);
}

// ad/ad_mon_deflector.qc:646
void ad_deflect_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie2, 2);
	// void() ad_deflect_fdie2=[ $fdeath2, ad_deflect_fdie3] {ad_monster_check_gib();};
	QCPP_STATE(66.0f, G->ad_deflect_fdie3);
	QCPP_CALL(554317, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_deflector.qc:647
void ad_deflect_fdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie3, 2);
	// void() ad_deflect_fdie3=[ $fdeath3, ad_deflect_fdie4] {ad_monster_check_gib();
	QCPP_STATE(67.0f, G->ad_deflect_fdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_deflector.qc:649
void ad_deflect_fdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie4, 2);
	// void() ad_deflect_fdie4=[ $fdeath4, ad_deflect_fdie5] {};
	QCPP_STATE(68.0f, G->ad_deflect_fdie5);
}

// ad/ad_mon_deflector.qc:650
void ad_deflect_fdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie5, 2);
	// void() ad_deflect_fdie5=[ $fdeath5, ad_deflect_fdie6] {};
	QCPP_STATE(69.0f, G->ad_deflect_fdie6);
}

// ad/ad_mon_deflector.qc:651
void ad_deflect_fdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie6, 2);
	// void() ad_deflect_fdie6=[ $fdeath6, ad_deflect_fdie7] {};
	QCPP_STATE(70.0f, G->ad_deflect_fdie7);
}

// ad/ad_mon_deflector.qc:652
void ad_deflect_fdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie7, 2);
	// void() ad_deflect_fdie7=[ $fdeath7, ad_deflect_fdie8] {};
	QCPP_STATE(71.0f, G->ad_deflect_fdie8);
}

// ad/ad_mon_deflector.qc:653
void ad_deflect_fdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie8, 2);
	// void() ad_deflect_fdie8=[ $fdeath8, ad_deflect_fdie9] {};
	QCPP_STATE(72.0f, G->ad_deflect_fdie9);
}

// ad/ad_mon_deflector.qc:654
void ad_deflect_fdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie9, 2);
	// void() ad_deflect_fdie9=[ $fdeath9, ad_deflect_fdie10] {};
	QCPP_STATE(73.0f, G->ad_deflect_fdie10);
}

// ad/ad_mon_deflector.qc:655
void ad_deflect_fdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie10, 2);
	// void() ad_deflect_fdie10=[ $fdeath10, ad_deflect_fdie11] {ad_monster_death_postcheck();};
	QCPP_STATE(74.0f, G->ad_deflect_fdie11);
	QCPP_CALL(554340, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_deflector.qc:656
void ad_deflect_fdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_fdie11, 2);
	// void() ad_deflect_fdie11=[ $fdeath11, ad_deflect_fdie11] {ad_monster_deadbody_check();};
	QCPP_STATE(75.0f, G->ad_deflect_fdie11);
	QCPP_CALL(554343, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_deflector.qc:660
void ad_deflect_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deflect_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// ad_deflect_shieldsound_off();
		qc::ad_deflect_shieldsound_off();
		// if (random() > 0.5) {
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			// ad_deflect_die1 ();
			qc::ad_deflect_die1();
			// sound (self, ad_CHAN_VOICE, self.ad_death_sound2, 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound2.bits ()), 1.0f, G->TRUE_);
			// };
			return;
		}
		// ad_deflect_fdie1 ();
		qc::ad_deflect_fdie1();
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_deflector.qc:685
void ad_monster_deflector ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_deflector, 1);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_deflector.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(68913, "progs/mon_deflector.mdl")));
	// self.ad_headmdl = "progs/h_deflector.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(68914, "progs/h_deflector.mdl")));
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(68763, "progs/w_enforcergun.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD; // Gib sound for gun
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// precache_sound ("deflector/melee_attack.wav");
	QBUILTIN(qb::precache_sound, QSTR(68910, "deflector/melee_attack.wav"));
	// if (self.spawnflags & ad_MON_DEFLECTOR_PLASMA) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_exactskin = 1;  // Blue armour
		self.set (&qfields::ad_exactskin, 1.0f);
		// self.ad_gib1skin = 3;  // Blue weapon
		self.set (&qfields::ad_gib1skin, 3.0f);
		// self.ad_part_trstyle = ad_PARTICLE_TRAIL_BLUE;
		self.set (&qfields::ad_part_trstyle, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_dpp_name = ad_DPP_TRAILPARTB;   // Projectile particles
		self.set (&qfields::ad_dpp_name, game::Str (G->ad_DPP_TRAILPARTB));
		// precache_model (ad_MODEL_PROJ_LASERBLUE);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASERBLUE);
		// precache_sound (ad_SOUND_LASER_FIRE);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
		// precache_sound (ad_SOUND_LASER_HIT);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
		// precache_sound (ad_SOUND_LASER_RIC);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_RIC);
		// else {
		// ad_PreCache_Flame();
	}
	else
	{
		qc::ad_PreCache_Flame();
		// precache_sound ("deflector/flame_fire.wav");
		QBUILTIN(qb::precache_sound, QSTR(68905, "deflector/flame_fire.wav"));
		// precache_sound ("deflector/flame_explode.wav");
		QBUILTIN(qb::precache_sound, QSTR(68909, "deflector/flame_explode.wav"));
		// precache_model (ad_MODEL_PROJ_ROCKET);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKET);
		// self.ad_idle_sound = "deflector/idle1.wav";
	}
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(68915, "deflector/idle1.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// self.ad_sight_count = 3;
	self.set (&qfields::ad_sight_count, 3.0f);
	// self.ad_sight_sound = "deflector/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(68916, "deflector/sight1.wav")));
	// self.ad_sight_sound2 = "deflector/sight2.wav";
	self.set (&qfields::ad_sight_sound2, game::Str (QSTR(68917, "deflector/sight2.wav")));
	// self.ad_sight_sound3 = "deflector/sight3.wav";
	self.set (&qfields::ad_sight_sound3, game::Str (QSTR(68918, "deflector/sight3.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound (self.ad_sight_sound2);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound2.bits ());
	// precache_sound (self.ad_sight_sound3);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound3.bits ());
	// precache_sound ("deflector/shield_off.wav");
	QBUILTIN(qb::precache_sound, QSTR(68904, "deflector/shield_off.wav"));
	// precache_sound ("deflector/shield_on.wav");
	QBUILTIN(qb::precache_sound, QSTR(68903, "deflector/shield_on.wav"));
	// precache_sound ("deflector/rocket_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68912, "deflector/rocket_load.wav"));
	// precache_sound ("deflector/rocket_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68911, "deflector/rocket_fire.wav"));
	// precache_sound ("deflector/rocket_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67656, "deflector/rocket_hit.wav"));
	// precache_sound (ad_SOUND_PLASMA_LOAD);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_LOAD);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_pain_sound = "deflector/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(68919, "deflector/pain1.wav")));
	// self.ad_pain_sound2 = "deflector/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(68920, "deflector/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// self.ad_death_sound = "deflector/death1.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(68921, "deflector/death1.wav")));
	// self.ad_death_sound2 = "deflector/death2.wav";
	self.set (&qfields::ad_death_sound2, game::Str (QSTR(68922, "deflector/death2.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, self->ad_death_sound2.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 250;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 250.0f);
	}
	// self.ad_gibhealth = -50;
	self.set (&qfields::ad_gibhealth, -50.0f);
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // High pain threshold
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_infightextra = 4;    // High infighting damage
	self.set (&qfields::ad_infightextra, 4.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy player
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_weaponstate = ad_DEFLECT_IDLE; // No Shield active
	self.set (&qfields::ad_weaponstate, 0.0f);
	// self.ad_meleeoffset = '8 8 28';  // Shoulder gun
	self.set (&qfields::ad_meleeoffset, glm::vec3(8.0f, 8.0f, 28.0f));
	// self.ad_attack_offset = '28 8.5 16'; // End of Gun
	self.set (&qfields::ad_attack_offset, glm::vec3(28.0f, 8.5f, 16.0f));
	// self.ad_deathstring = " was crushed by the Deflector\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(68926, " was crushed by the Deflector\n")));
	// self.ad_attack_count = self.ad_attack_timer = 0;
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_count, 0.0f);
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	self.set (&qfields::ad_part_exitsound, G->TRUE_);
	self.set (&qfields::ad_part_exitpuff, G->TRUE_);
	// if (self.ad_attack_rage < 0) self.ad_attack_rage = ad_FALSE;
	if (self->ad_attack_rage < 0.0f)
	{
		self.set (&qfields::ad_attack_rage, 0.0f);
		// else if (self.ad_attack_rage >= 0) self.ad_attack_rage = ad_TRUE;
	}
	else if (self->ad_attack_rage >= 0.0f)
	{
		self.set (&qfields::ad_attack_rage, G->TRUE_);
	}
	// if (self.ad_attack_rage == ad_TRUE && self.ad_proj_limit == 0)
	t0 = self->ad_attack_rage == G->TRUE_;
	if (QI(t0))
	{
		t1 = self->ad_proj_limit == 0.0f;
	}
	if (t0 && t1)
	{
		// self.ad_proj_limit = ad_PROJ_MAXLIMIT * 0.5;
		self.set (&qfields::ad_proj_limit, 16.0f);
	}
	// if (self.spawnflags & ad_MON_DEFLECTOR_PLASMA) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.ad_proj_attqty_z <= 0) self.ad_proj_attqty_z = ad_MONAI_DEFLECTMAX; }
		if (self->ad_proj_attqty.z <= 0.0f)
		{
			QSETF(G->self, fld::ad_proj_attqty_z, 554541, G->IID_LAVA_NAILGUN_);
		}
		// else {
		// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '3 2 7'; }
	}
	else
	{
		t0 = qc::ad_CheckZeroVector(self->ad_proj_attqty) != 0.0f;
		if (QI(t0))
		{
			self.set (&qfields::ad_proj_attqty, glm::vec3(3.0f, 2.0f, 7.0f));
		}
		// ad_deflect_shieldoff();
	}
	qc::ad_deflect_shieldoff();
	// self.ad_th_checkattack = ad_DeflectorCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DeflectorCheckAttack);
	// self.ad_th_stand = ad_deflect_stand1;
	self.set (&qfields::ad_th_stand, G->ad_deflect_stand1);
	// self.ad_th_walk = ad_deflect_walk1;
	self.set (&qfields::ad_th_walk, G->ad_deflect_walk1);
	// self.ad_th_run = ad_deflect_slow1;
	self.set (&qfields::ad_th_run, G->ad_deflect_slow1);
	// self.ad_th_melee = ad_deflect_melee;
	self.set (&qfields::ad_th_melee, G->ad_deflect_melee);
	// self.ad_th_missile = ad_deflector_range;
	self.set (&qfields::ad_th_missile, G->ad_deflector_range);
	// self.ad_th_pain = ad_deflect_pain;
	self.set (&qfields::ad_th_pain, G->ad_deflect_pain);
	// self.ad_th_die = ad_deflect_die;
	self.set (&qfields::ad_th_die, G->ad_deflect_die);
	// self.ad_classtype = ad_CT_MONDEFLECTOR;
	self.set (&qfields::ad_classtype, G->ad_CT_MONDEFLECTOR);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_deflect_shieldon ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_shieldon ();
	QCPP_DONEG();
}
void ad_deflect_shieldoff ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_shieldoff ();
	QCPP_DONEG();
}
void ad_deflect_shieldsound_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_shieldsound_on ();
	QCPP_DONEG();
}
void ad_deflect_shieldsound_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_shieldsound_off ();
	QCPP_DONEG();
}
void ad_deflect_shieldparticle ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_shieldparticle ();
	QCPP_DONEG();
}
void ad_deflect_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand1 ();
	QCPP_DONEG();
}
void ad_deflect_stands7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stands7 ();
	QCPP_DONEG();
}
void ad_deflect_stands6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stands6 ();
	QCPP_DONEG();
}
void ad_deflect_stands5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stands5 ();
	QCPP_DONEG();
}
void ad_deflect_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand2 ();
	QCPP_DONEG();
}
void ad_deflect_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand3 ();
	QCPP_DONEG();
}
void ad_deflect_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand4 ();
	QCPP_DONEG();
}
void ad_deflect_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand5 ();
	QCPP_DONEG();
}
void ad_deflect_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand6 ();
	QCPP_DONEG();
}
void ad_deflect_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_stand7 ();
	QCPP_DONEG();
}
void ad_deflect_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk1 ();
	QCPP_DONEG();
}
void ad_deflect_walks5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walks5 ();
	QCPP_DONEG();
}
void ad_deflect_walks6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walks6 ();
	QCPP_DONEG();
}
void ad_deflect_walks7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walks7 ();
	QCPP_DONEG();
}
void ad_deflect_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk2 ();
	QCPP_DONEG();
}
void ad_deflect_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk3 ();
	QCPP_DONEG();
}
void ad_deflect_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk4 ();
	QCPP_DONEG();
}
void ad_deflect_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk5 ();
	QCPP_DONEG();
}
void ad_deflect_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk6 ();
	QCPP_DONEG();
}
void ad_deflect_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk7 ();
	QCPP_DONEG();
}
void ad_deflect_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk8 ();
	QCPP_DONEG();
}
void ad_deflect_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk9 ();
	QCPP_DONEG();
}
void ad_deflect_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk10 ();
	QCPP_DONEG();
}
void ad_deflect_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk11 ();
	QCPP_DONEG();
}
void ad_deflect_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk12 ();
	QCPP_DONEG();
}
void ad_deflect_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk13 ();
	QCPP_DONEG();
}
void ad_deflect_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk14 ();
	QCPP_DONEG();
}
void ad_deflect_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk15 ();
	QCPP_DONEG();
}
void ad_deflect_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_walk16 ();
	QCPP_DONEG();
}
void ad_deflect_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_run (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_deflect_slow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow1 ();
	QCPP_DONEG();
}
void ad_deflect_slow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow2 ();
	QCPP_DONEG();
}
void ad_deflect_slow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow3 ();
	QCPP_DONEG();
}
void ad_deflect_slow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow4 ();
	QCPP_DONEG();
}
void ad_deflect_slow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow5 ();
	QCPP_DONEG();
}
void ad_deflect_slow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow6 ();
	QCPP_DONEG();
}
void ad_deflect_slow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow7 ();
	QCPP_DONEG();
}
void ad_deflect_slow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow8 ();
	QCPP_DONEG();
}
void ad_deflect_slow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow9 ();
	QCPP_DONEG();
}
void ad_deflect_slow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow10 ();
	QCPP_DONEG();
}
void ad_deflect_slow11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow11 ();
	QCPP_DONEG();
}
void ad_deflect_slow12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow12 ();
	QCPP_DONEG();
}
void ad_deflect_slow13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow13 ();
	QCPP_DONEG();
}
void ad_deflect_slow14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow14 ();
	QCPP_DONEG();
}
void ad_deflect_slow15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow15 ();
	QCPP_DONEG();
}
void ad_deflect_slow16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_slow16 ();
	QCPP_DONEG();
}
void ad_deflect_fast1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast1 ();
	QCPP_DONEG();
}
void ad_deflect_fast2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast2 ();
	QCPP_DONEG();
}
void ad_deflect_fast3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast3 ();
	QCPP_DONEG();
}
void ad_deflect_fast4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast4 ();
	QCPP_DONEG();
}
void ad_deflect_fast5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast5 ();
	QCPP_DONEG();
}
void ad_deflect_fast6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast6 ();
	QCPP_DONEG();
}
void ad_deflect_fast7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast7 ();
	QCPP_DONEG();
}
void ad_deflect_fast8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fast8 ();
	QCPP_DONEG();
}
void ad_deflect_fireflame ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fireflame (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_deflect_flameframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_flameframe ();
	QCPP_DONEG();
}
void ad_deflect_fireplasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fireplasma (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_deflect_plasmaframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_plasmaframe ();
	QCPP_DONEG();
}
void ad_deflect_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_melee ();
	QCPP_DONEG();
}
void ad_deflect_fire_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fire_rocket (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_deflect_rocketframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_rocketframe ();
	QCPP_DONEG();
}
void ad_deflector_range ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflector_range ();
	QCPP_DONEG();
}
void ad_deflect_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paina1 ();
	QCPP_DONEG();
}
void ad_deflect_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paina2 ();
	QCPP_DONEG();
}
void ad_deflect_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paina3 ();
	QCPP_DONEG();
}
void ad_deflect_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paina4 ();
	QCPP_DONEG();
}
void ad_deflect_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painb1 ();
	QCPP_DONEG();
}
void ad_deflect_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painb2 ();
	QCPP_DONEG();
}
void ad_deflect_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painb3 ();
	QCPP_DONEG();
}
void ad_deflect_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painb4 ();
	QCPP_DONEG();
}
void ad_deflect_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painb5 ();
	QCPP_DONEG();
}
void ad_deflect_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc1 ();
	QCPP_DONEG();
}
void ad_deflect_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc2 ();
	QCPP_DONEG();
}
void ad_deflect_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc3 ();
	QCPP_DONEG();
}
void ad_deflect_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc4 ();
	QCPP_DONEG();
}
void ad_deflect_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc5 ();
	QCPP_DONEG();
}
void ad_deflect_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc6 ();
	QCPP_DONEG();
}
void ad_deflect_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc7 ();
	QCPP_DONEG();
}
void ad_deflect_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_painc8 ();
	QCPP_DONEG();
}
void ad_deflect_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind1 ();
	QCPP_DONEG();
}
void ad_deflect_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind2 ();
	QCPP_DONEG();
}
void ad_deflect_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind3 ();
	QCPP_DONEG();
}
void ad_deflect_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind4 ();
	QCPP_DONEG();
}
void ad_deflect_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind5 ();
	QCPP_DONEG();
}
void ad_deflect_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind6 ();
	QCPP_DONEG();
}
void ad_deflect_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind7 ();
	QCPP_DONEG();
}
void ad_deflect_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind8 ();
	QCPP_DONEG();
}
void ad_deflect_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind9 ();
	QCPP_DONEG();
}
void ad_deflect_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind10 ();
	QCPP_DONEG();
}
void ad_deflect_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind11 ();
	QCPP_DONEG();
}
void ad_deflect_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind12 ();
	QCPP_DONEG();
}
void ad_deflect_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind13 ();
	QCPP_DONEG();
}
void ad_deflect_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind14 ();
	QCPP_DONEG();
}
void ad_deflect_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind15 ();
	QCPP_DONEG();
}
void ad_deflect_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind16 ();
	QCPP_DONEG();
}
void ad_deflect_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind17 ();
	QCPP_DONEG();
}
void ad_deflect_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind18 ();
	QCPP_DONEG();
}
void ad_deflect_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_paind19 ();
	QCPP_DONEG();
}
void ad_deflect_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_deflect_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die1 ();
	QCPP_DONEG();
}
void ad_deflect_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die2 ();
	QCPP_DONEG();
}
void ad_deflect_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die3 ();
	QCPP_DONEG();
}
void ad_deflect_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die4 ();
	QCPP_DONEG();
}
void ad_deflect_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die5 ();
	QCPP_DONEG();
}
void ad_deflect_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die6 ();
	QCPP_DONEG();
}
void ad_deflect_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die7 ();
	QCPP_DONEG();
}
void ad_deflect_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die8 ();
	QCPP_DONEG();
}
void ad_deflect_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die9 ();
	QCPP_DONEG();
}
void ad_deflect_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die10 ();
	QCPP_DONEG();
}
void ad_deflect_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die11 ();
	QCPP_DONEG();
}
void ad_deflect_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die12 ();
	QCPP_DONEG();
}
void ad_deflect_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die13 ();
	QCPP_DONEG();
}
void ad_deflect_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die14 ();
	QCPP_DONEG();
}
void ad_deflect_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie1 ();
	QCPP_DONEG();
}
void ad_deflect_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie2 ();
	QCPP_DONEG();
}
void ad_deflect_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie3 ();
	QCPP_DONEG();
}
void ad_deflect_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie4 ();
	QCPP_DONEG();
}
void ad_deflect_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie5 ();
	QCPP_DONEG();
}
void ad_deflect_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie6 ();
	QCPP_DONEG();
}
void ad_deflect_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie7 ();
	QCPP_DONEG();
}
void ad_deflect_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie8 ();
	QCPP_DONEG();
}
void ad_deflect_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie9 ();
	QCPP_DONEG();
}
void ad_deflect_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie10 ();
	QCPP_DONEG();
}
void ad_deflect_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_fdie11 ();
	QCPP_DONEG();
}
void ad_deflect_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_deflect_die ();
	QCPP_DONEG();
}
void ad_monster_deflector ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_deflector ();
	QCPP_DONEG();
}
} // namespace qct
