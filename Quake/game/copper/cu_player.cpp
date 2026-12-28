// cu_player.cpp -- the game code of QuakeC's copper/cu_player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_player.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_player.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_player_stand1 = 22184;
constexpr int cu_player_run = 22185;
constexpr int cu_player_shot1 = 22186;
constexpr int cu_player_shot2 = 22187;
constexpr int cu_player_shot3 = 22188;
constexpr int cu_player_shot4 = 22189;
constexpr int cu_player_shot5 = 22190;
constexpr int cu_player_shot6 = 22191;
constexpr int cu_player_axecyc = 22192;
constexpr int cu_player_axe1 = 22193;
constexpr int cu_player_axe2 = 22194;
constexpr int cu_player_axe3 = 22195;
constexpr int cu_player_axe4 = 22196;
constexpr int cu_player_axe5 = 22197;
constexpr int cu_player_axe6 = 22198;
constexpr int cu_player_axeb1 = 22199;
constexpr int cu_player_axeb2 = 22200;
constexpr int cu_player_axeb3 = 22201;
constexpr int cu_player_axeb4 = 22202;
constexpr int cu_player_axeb5 = 22203;
constexpr int cu_player_axeb6 = 22204;
constexpr int cu_player_axec1 = 22205;
constexpr int cu_player_axec2 = 22206;
constexpr int cu_player_axec3 = 22207;
constexpr int cu_player_axec4 = 22208;
constexpr int cu_player_axec5 = 22209;
constexpr int cu_player_axec6 = 22210;
constexpr int cu_player_axed1 = 22211;
constexpr int cu_player_axed2 = 22212;
constexpr int cu_player_axed3 = 22213;
constexpr int cu_player_axed4 = 22214;
constexpr int cu_player_axed5 = 22215;
constexpr int cu_player_axed6 = 22216;
constexpr int cu_player_axee1 = 22217;
constexpr int cu_player_axee2 = 22218;
constexpr int cu_player_axee3 = 22219;
constexpr int cu_player_axee4 = 22220;
constexpr int cu_player_axee5 = 22221;
constexpr int cu_player_axee6 = 22222;
constexpr int cu_player_axee7 = 22223;
constexpr int cu_player_axee8 = 22224;
constexpr int cu_player_axe = 22225;
constexpr int cu_player_nail = 22226;
constexpr int cu_player_light1 = 22227;
constexpr int cu_player_light2 = 22228;
constexpr int cu_player_rocket1 = 22229;
constexpr int cu_player_rocket2 = 22230;
constexpr int cu_player_rocket3 = 22231;
constexpr int cu_player_rocket4 = 22232;
constexpr int cu_player_rocket5 = 22233;
constexpr int cu_player_rocket6 = 22234;
constexpr int cu_PainSound = 22235;
constexpr int cu_player_pain1 = 22236;
constexpr int cu_player_pain2 = 22237;
constexpr int cu_player_pain3 = 22238;
constexpr int cu_player_pain4 = 22239;
constexpr int cu_player_pain5 = 22240;
constexpr int cu_player_pain6 = 22241;
constexpr int cu_player_axpain1 = 22242;
constexpr int cu_player_axpain2 = 22243;
constexpr int cu_player_axpain3 = 22244;
constexpr int cu_player_axpain4 = 22245;
constexpr int cu_player_axpain5 = 22246;
constexpr int cu_player_axpain6 = 22247;
constexpr int cu_player_pain = 22248;
constexpr int cu_DeathBubblesSpawn = 22249;
constexpr int cu_DeathBubbles = 22250;
constexpr int cu_DeathSound = 22251;
constexpr int cu_PlayerDead = 22252;
constexpr int cu_GibPlayer = 22253;
constexpr int cu_PlayerDie = 22254;
constexpr int cu_set_suicide_frame = 22255;
constexpr int cu_player_diea1 = 22256;
constexpr int cu_player_diea2 = 22257;
constexpr int cu_player_diea3 = 22258;
constexpr int cu_player_diea4 = 22259;
constexpr int cu_player_diea5 = 22260;
constexpr int cu_player_diea6 = 22261;
constexpr int cu_player_diea7 = 22262;
constexpr int cu_player_diea8 = 22263;
constexpr int cu_player_diea9 = 22264;
constexpr int cu_player_diea10 = 22265;
constexpr int cu_player_diea11 = 22266;
constexpr int cu_player_dieb1 = 22267;
constexpr int cu_player_dieb2 = 22268;
constexpr int cu_player_dieb3 = 22269;
constexpr int cu_player_dieb4 = 22270;
constexpr int cu_player_dieb5 = 22271;
constexpr int cu_player_dieb6 = 22272;
constexpr int cu_player_dieb7 = 22273;
constexpr int cu_player_dieb8 = 22274;
constexpr int cu_player_dieb9 = 22275;
constexpr int cu_player_diec1 = 22276;
constexpr int cu_player_diec2 = 22277;
constexpr int cu_player_diec3 = 22278;
constexpr int cu_player_diec4 = 22279;
constexpr int cu_player_diec5 = 22280;
constexpr int cu_player_diec6 = 22281;
constexpr int cu_player_diec7 = 22282;
constexpr int cu_player_diec8 = 22283;
constexpr int cu_player_diec9 = 22284;
constexpr int cu_player_diec10 = 22285;
constexpr int cu_player_diec11 = 22286;
constexpr int cu_player_diec12 = 22287;
constexpr int cu_player_diec13 = 22288;
constexpr int cu_player_diec14 = 22289;
constexpr int cu_player_diec15 = 22290;
constexpr int cu_player_died1 = 22291;
constexpr int cu_player_died2 = 22292;
constexpr int cu_player_died3 = 22293;
constexpr int cu_player_died4 = 22294;
constexpr int cu_player_died5 = 22295;
constexpr int cu_player_died6 = 22296;
constexpr int cu_player_died7 = 22297;
constexpr int cu_player_died8 = 22298;
constexpr int cu_player_died9 = 22299;
constexpr int cu_player_diee1 = 22300;
constexpr int cu_player_diee2 = 22301;
constexpr int cu_player_diee3 = 22302;
constexpr int cu_player_diee4 = 22303;
constexpr int cu_player_diee5 = 22304;
constexpr int cu_player_diee6 = 22305;
constexpr int cu_player_diee7 = 22306;
constexpr int cu_player_diee8 = 22307;
constexpr int cu_player_diee9 = 22308;
constexpr int cu_player_die_ax1 = 22309;
constexpr int cu_player_die_ax2 = 22310;
constexpr int cu_player_die_ax3 = 22311;
constexpr int cu_player_die_ax4 = 22312;
constexpr int cu_player_die_ax5 = 22313;
constexpr int cu_player_die_ax6 = 22314;
constexpr int cu_player_die_ax7 = 22315;
constexpr int cu_player_die_ax8 = 22316;
constexpr int cu_player_die_ax9 = 22317;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm func_void {75708}; // "func_void"
constexpr game::StrImm player_axhit1_wav {61173}; // "player/axhit1.wav"
constexpr game::StrImm player_death1_wav {56815}; // "player/death1.wav"
constexpr game::StrImm player_death2_wav {56816}; // "player/death2.wav"
constexpr game::StrImm player_death3_wav {56817}; // "player/death3.wav"
constexpr game::StrImm player_death4_wav {56818}; // "player/death4.wav"
constexpr game::StrImm player_death5_wav {56819}; // "player/death5.wav"
constexpr game::StrImm player_drown1_wav {56801}; // "player/drown1.wav"
constexpr game::StrImm player_drown2_wav {56802}; // "player/drown2.wav"
constexpr game::StrImm player_gib_wav {56829}; // "player/gib.wav"
constexpr game::StrImm player_h2odeath_wav {56814}; // "player/h2odeath.wav"
constexpr game::StrImm player_lburn1_wav {56803}; // "player/lburn1.wav"
constexpr game::StrImm player_lburn2_wav {56804}; // "player/lburn2.wav"
constexpr game::StrImm player_pain1_wav {56805}; // "player/pain1.wav"
constexpr game::StrImm player_pain2_wav {56806}; // "player/pain2.wav"
constexpr game::StrImm player_pain3_wav {56807}; // "player/pain3.wav"
constexpr game::StrImm player_pain4_wav {56808}; // "player/pain4.wav"
constexpr game::StrImm player_pain5_wav {56809}; // "player/pain5.wav"
constexpr game::StrImm player_pain6_wav {56810}; // "player/pain6.wav"
constexpr game::StrImm player_teledth1_wav {56800}; // "player/teledth1.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm trigger_void {75903}; // "trigger_void"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_player.qc:58
static void cu_player_stand1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_player_stand1 =[ $axstnd1, cu_player_stand1 ]
	float t0;
	// cu_W_SetIdleWeaponFrame();
	qc::cu_W_SetIdleWeaponFrame (self);
	// if (self.velocity_x || self.velocity_y)
	t0 = self->velocity.x;
	if (t0 || self->velocity.y)
	{
		// self.cu_walkframe=0;
		self.set (&qfields::cu_walkframe, 0.0f);
		// cu_player_run();
		game::playFrame (G->cu_player_run, self);
		// return;
		return;
	}
	// if (self.weapon == cu_IT_AXE )
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.cu_walkframe >= 12)
		if (self->cu_walkframe >= 12.0f)
		{
			// self.cu_walkframe = 0;
			self.set (&qfields::cu_walkframe, 0.0f);
		}
		// self.frame = $axstnd1 + self.cu_walkframe;
		self.set (&qfields::frame, 17.0f + self->cu_walkframe);
		// else
		// if (self.cu_walkframe >= 5)
	}
	else
	{
		if (self->cu_walkframe >= 5.0f)
		{
			// self.cu_walkframe = 0;
			self.set (&qfields::cu_walkframe, 0.0f);
		}
		// self.frame = $stand1 + self.cu_walkframe;
		self.set (&qfields::frame, 12.0f + self->cu_walkframe);
		// self.cu_walkframe = self.cu_walkframe + 1;
	}
	self.set (&qfields::cu_walkframe, self->cu_walkframe + 1.0f);
	// }
}

// copper/cu_player.qc:83
static void cu_player_run_act (Ent self)
{
	QCPP_VM ();
	// void() cu_player_run =[ $rockrun1, cu_player_run ]
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// cu_W_SetIdleWeaponFrame();
	qc::cu_W_SetIdleWeaponFrame (self);
	// if (!self.velocity_x && !self.velocity_y)
	t0 = !self->velocity.x;
	if (QI (t0))
	{
		t1 = !self->velocity.y;
	}
	if (t0 && t1)
	{
		// self.cu_walkframe=0;
		self.set (&qfields::cu_walkframe, 0.0f);
		// cu_player_stand1();
		game::playFrame (G->cu_player_stand1, self);
		// return;
		return;
	}
	// if (self.weapon == cu_IT_AXE )
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.cu_walkframe >= 6)
		if (self->cu_walkframe >= 6.0f)
		{
			// self.cu_walkframe = 0;
			self.set (&qfields::cu_walkframe, 0.0f);
		}
		// self.frame = $axrun1 + self.cu_walkframe;
		self.set (&qfields::frame, self->cu_walkframe);
		// else
		// if (self.cu_walkframe >= 6)
	}
	else
	{
		if (self->cu_walkframe >= 6.0f)
		{
			// self.cu_walkframe = 0;
			self.set (&qfields::cu_walkframe, 0.0f);
		}
		// self.frame = self.frame + self.cu_walkframe;
		t0 = self->frame + self->cu_walkframe;
		self.set (&qfields::frame, t0);
		// self.cu_walkframe = self.cu_walkframe + 1;
	}
	self.set (&qfields::cu_walkframe, self->cu_walkframe + 1.0f);
	// }
}

// copper/cu_player.qc:108
static void cu_player_shot1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_player_shot1 = [$shotatt1, cu_player_shot2 ] {self.weaponframe=1;
	self.set (&qfields::weaponframe, 1.0f);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;}
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// copper/cu_player.qc:132
void cu_player_axecyc (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axecyc);
	float t0;
	// self.frame += 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (cu_mod(cu_max(0,self.frame - $axatt1), 6) == 0) // conveniently all the same length
	t0 = qc::cu_mod (qc::cu_max (0.0f, self->frame - 119.0f), 6.0f) == 0.0f;
	if (QI (t0))
	{
		// self.frame = $axrun1;
		self.set (&qfields::frame, 0.0f);
	}
	// }
}

// copper/cu_player.qc:182
void cu_player_axe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe);
	float cu_r;
	// cu_r = random();
	cu_r = qbi::random ();
	// if (cu_r < 0.25)
	if (cu_r < 0.25f)
	{
		// self.frame = $axatt1;
		self.set (&qfields::frame, 119.0f);
		// else if (cu_r<0.5)
	}
	else if (cu_r < 0.5f)
	{
		// self.frame = $axattb1;
		self.set (&qfields::frame, 125.0f);
		// else if (cu_r<0.75)
	}
	else if (cu_r < 0.75f)
	{
		// self.frame = $axattc1;
		self.set (&qfields::frame, 131.0f);
		// else
		// self.frame = $axattd1;
	}
	else
	{
		self.set (&qfields::frame, 137.0f);
		// self.cu_think1 = cu_player_axecyc;
	}
	self.set (&qfields::cu_think1, G->cu_player_axecyc);
	// }
}

// copper/cu_player.qc:204
void cu_player_nail (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_nail);
	// if (!self.button0)
	if (!QI (self->button0))
	{
		// cu_player_run();
		game::playFrame (G->cu_player_run, self);
		// return;
		return;
	}
	// self.effects |= cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// if (self.frame != $nailatt1) self.frame = $nailatt1;
	if (self->frame != 103.0f)
	{
		self.set (&qfields::frame, 103.0f);
		// else self.frame += 1;
	}
	else
	{
		self.set (&qfields::frame, self->frame + 1.0f);
		// self.think = cu_player_nail;
	}
	self.set (&qfields::think, G->cu_player_nail);
	// self.nextthink = time + 0.125; // TODO: oh fuck it, it works, you're never touching this again
	self.set (&qfields::nextthink, G->time + 0.125f);
	// self.weaponframe = self.cu_cnt + 1;
	self.set (&qfields::weaponframe, self->cu_cnt + 1.0f);
	// }
}

// copper/cu_player.qc:223
static void cu_player_light1_act (Ent)
{
	QCPP_VM ();
	// void() cu_player_light1   =[$light1, cu_player_light2  ]
	// if (!self.button0 || (self.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	if (!E (G->self)->button0 || (float)((int)E (G->self)->cu_customflags & (int)2112.0f))
	{
		// cu_player_run();
		game::playFrame (G->cu_player_run);
		// return;
		return;
	}
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.weaponframe = self.weaponframe + 1;
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	// if (self.weaponframe == 5)
	if (E (G->self)->weaponframe == 5.0f)
	{
		// self.weaponframe = 1;
		game::self ().set (&qfields::weaponframe, 1.0f);
	}
	// cu_W_FireLightning();
	qc::cu_W_FireLightning ();
	// self.cu_attack_finished = time + 0.2;
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.200000003f);
	// }
}

// copper/cu_player.qc:239
static void cu_player_light2_act (Ent)
{
	QCPP_VM ();
	// void() cu_player_light2   =[$light2, cu_player_light1  ]
	// if (!self.button0 || (self.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	if (!E (G->self)->button0 || (float)((int)E (G->self)->cu_customflags & (int)2112.0f))
	{
		// cu_player_run();
		game::playFrame (G->cu_player_run);
		// return;
		return;
	}
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.weaponframe = self.weaponframe + 1;
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	// if (self.weaponframe == 5)
	if (E (G->self)->weaponframe == 5.0f)
	{
		// self.weaponframe = 1;
		game::self ().set (&qfields::weaponframe, 1.0f);
	}
	// cu_W_FireLightning();
	qc::cu_W_FireLightning ();
	// self.cu_attack_finished = time + 0.2;
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.200000003f);
	// }
}

// copper/cu_player.qc:259
static void cu_player_rocket1_act (Ent self)
{
	QCPP_VM ();
	// void() cu_player_rocket1   =[$rockatt1, cu_player_rocket2  ] {self.weaponframe=1;
	self.set (&qfields::weaponframe, 1.0f);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;}
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// copper/cu_player.qc:268
void cu_PainSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PainSound);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_rs, t0;
	// if (self.health < 0)
	if (self->health < 0.0f)
	{
		// return;
		return;
	}
	// if (cu_damage_attacker.classname == "teledeath")
	if (QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::teledeath))
	{
		// sound (self, cu_CHAN_VOICE, "player/teledth1.wav", 1, cu_ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_teledth1_wav, 1.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// if (self.watertype == cu_CONTENT_WATER && self.waterlevel >= 3 && !cu_has_biosuit(self))
	t0 = self->watertype == G->CONTENT_WATER_;
	if (QI (t0))
	{
		t1 = self->waterlevel >= 3.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::cu_has_biosuit (self);
	}
	if (t0 && t1)
	{
		// cu_DeathBubbles(1);
		qc::cu_DeathBubbles (self, 1.0f);
		// if (random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// sound (self, cu_CHAN_VOICE, "player/drown1.wav", 1, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_drown1_wav, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// sound (self, cu_CHAN_VOICE, "player/drown2.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_drown2_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// if (( (self.watertype == cu_CONTENT_SLIME || self.watertype == cu_CONTENT_LAVA) && cu_damage_attacker == world) ||
	t0 = self->watertype == G->CONTENT_SLIME_ || self->watertype == G->CONTENT_LAVA_;
	t1 = G->cu_damage_attacker == G->world;
	t0 = t0 && t1;
	if (!QI (t0))
	{
		// cu_damage_attacker.classname == "fireball")
		t1 = QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::fireball);
	}
	if (t0 || t1)
	{
		// if (random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// sound (self, cu_CHAN_VOICE, "player/lburn1.wav", 1, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_lburn1_wav, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// sound (self, cu_CHAN_VOICE, "player/lburn2.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_lburn2_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_AXEHITME );
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// return;
		return;
	}
	// self.cu_pain_finished = time + 0.5;
	self.set (&qfields::cu_pain_finished, G->time + 0.5f);
	// if (self.cu_customflags & cu_CFL_AXEHITME)
	if ((float)((int)self->cu_customflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_AXEHITME );
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// sound (self, cu_CHAN_VOICE, "player/axhit1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_axhit1_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// cu_rs = rint((random() * 5) + 1);
	t0 = qbi::random () * 5.0f;
	cu_rs = qbi::rint (t0 + 1.0f);
	// self.noise = cu_string_null;
	self.set (&qfields::noise, G->cu_string_null);
	// if (cu_rs == 1)
	switch (qcpp_case (cu_rs))
	{
		case 1:
			// self.noise = "player/pain1.wav";
			self.set (&qfields::noise, qstr::player_pain1_wav);
			// else if (cu_rs == 2)
			break;
		case 2:
			// self.noise = "player/pain2.wav";
			self.set (&qfields::noise, qstr::player_pain2_wav);
			// else if (cu_rs == 3)
			break;
		case 3:
			// self.noise = "player/pain3.wav";
			self.set (&qfields::noise, qstr::player_pain3_wav);
			// else if (cu_rs == 4)
			break;
		case 4:
			// self.noise = "player/pain4.wav";
			self.set (&qfields::noise, qstr::player_pain4_wav);
			// else if (cu_rs == 5)
			break;
		case 5:
			// self.noise = "player/pain5.wav";
			self.set (&qfields::noise, qstr::player_pain5_wav);
			// else
			// self.noise = "player/pain6.wav";
			break;
		default:
			self.set (&qfields::noise, qstr::player_pain6_wav);
			// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NORM);
			break;
	}
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// return;
}

// copper/cu_player.qc:354
void cu_player_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain);
	float t0;
	// if (self.weaponframe)
	if (self->weaponframe != 0.0f)
	{
		// return;
		return;
	}
	// if (cu_has_invis(self))
	t0 = qc::cu_has_invis (self) != 0.0f;
	if (QI (t0))
	{
		// return;  // eyes don't have pain frames
		return;
	}
	// if (self.weapon == cu_IT_AXE )
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// cu_player_axpain1 ();
		game::playFrame (G->cu_player_axpain1, self);
		// }
		return;
	}
	// cu_player_pain1 ();
	game::playFrame (G->cu_player_pain1, self);
	// }
}

// copper/cu_player.qc:368
void cu_DeathBubblesSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DeathBubblesSpawn);
	[[maybe_unused]] int cu_bubble;
	// if (self.owner.waterlevel < 3)
	if (E (self->owner)->waterlevel < 3.0f)
	{
		// remove(self); // remove bubble spawner
		bi::remove (self);
		// return;
		return;
	}
	// cu_bubble = cu_bubble_spawn(self.owner.origin + '0 0 24');
	cu_bubble = qc::cu_bubble_spawn (E (self->owner)->origin + glm::vec3 (0.0f, 0.0f, 24.0f)).ofs ();
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = cu_DeathBubblesSpawn;
	self.set (&qfields::think, G->cu_DeathBubblesSpawn);
	// self.cu_air_finished += 1;
	self.set (&qfields::cu_air_finished, self->cu_air_finished + 1.0f);
	// if (self.cu_air_finished >= self.cu_bubble_count)
	if (self->cu_air_finished >= self->cu_bubble_count)
	{
		// remove(self);
		bi::remove (self);
	}
	// }
}

// copper/cu_player.qc:385
void cu_DeathBubbles (Ent self, float cu_num_bubbles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DeathBubbles);
	int cu_bubble_spawner;
	// cu_bubble_spawner = spawn();
	cu_bubble_spawner = bi::spawn ().ofs ();
	// setorigin (cu_bubble_spawner, self.origin);
	bi::setorigin (Ent (cu_bubble_spawner), self->origin);
	// cu_bubble_spawner.movetype = cu_MOVETYPE_NONE;
	Ent (cu_bubble_spawner).set (&qfields::movetype, 0.0f);
	// cu_bubble_spawner.solid = cu_SOLID_NOT;
	Ent (cu_bubble_spawner).set (&qfields::solid, 0.0f);
	// cu_bubble_spawner.nextthink = time + 0.1;
	Ent (cu_bubble_spawner).set (&qfields::nextthink, G->time + 0.100000001f);
	// cu_bubble_spawner.think = cu_DeathBubblesSpawn;
	Ent (cu_bubble_spawner).set (&qfields::think, G->cu_DeathBubblesSpawn);
	// cu_bubble_spawner.cu_air_finished = 0;
	Ent (cu_bubble_spawner).set (&qfields::cu_air_finished, 0.0f);
	// cu_bubble_spawner.owner = self;
	Ent (cu_bubble_spawner).set (&qfields::owner, self);
	// cu_bubble_spawner.cu_bubble_count = cu_num_bubbles;
	Ent (cu_bubble_spawner).set (&qfields::cu_bubble_count, cu_num_bubbles);
	// return;
}

// copper/cu_player.qc:402
void cu_DeathSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DeathSound);
	float cu_rs, t0;
	// if (self.waterlevel >= 3 && !cu_has_biosuit(self))
	if (self->waterlevel >= 3.0f && !qc::cu_has_biosuit (self))
	{
		// if (self.watertype == cu_CONTENT_WATER || self.watertype == cu_CONTENT_SLIME)
		if (self->watertype == G->CONTENT_WATER_ || self->watertype == G->CONTENT_SLIME_)
		{
			// cu_DeathBubbles(20);
			qc::cu_DeathBubbles (self, 20.0f);
			// sound (self, cu_CHAN_VOICE, "player/h2odeath.wav", 1, cu_ATTN_NONE);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_h2odeath_wav, 1.0f, G->cVR_OffHand);
			// return;
			return;
		}
		// cu_rs = rint ((random() * 4) + 1);
	}
	t0 = qbi::random () * 4.0f;
	cu_rs = qbi::rint (t0 + 1.0f);
	// if (cu_rs == 1)
	if (cu_rs == 1.0f)
	{
		// self.noise = "player/death1.wav";
		self.set (&qfields::noise, qstr::player_death1_wav);
	}
	// if (cu_rs == 2)
	if (cu_rs == 2.0f)
	{
		// self.noise = "player/death2.wav";
		self.set (&qfields::noise, qstr::player_death2_wav);
	}
	// if (cu_rs == 3)
	if (cu_rs == 3.0f)
	{
		// self.noise = "player/death3.wav";
		self.set (&qfields::noise, qstr::player_death3_wav);
	}
	// if (cu_rs == 4)
	if (cu_rs == 4.0f)
	{
		// self.noise = "player/death4.wav";
		self.set (&qfields::noise, qstr::player_death4_wav);
	}
	// if (cu_rs == 5)
	if (cu_rs == 5.0f)
	{
		// self.noise = "player/death5.wav";
		self.set (&qfields::noise, qstr::player_death5_wav);
	}
	// sound (self, cu_CHAN_VOICE, self.noise, 1, cu_ATTN_NONE);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->cVR_OffHand);
	// return;
}

// copper/cu_player.qc:434
void cu_PlayerDead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PlayerDead);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.deadflag = cu_DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// }
}

// copper/cu_player.qc:441
void cu_GibPlayer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GibPlayer);
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_PlayerDead();
	qc::cu_PlayerDead (self);
	// if (cu_damage_attacker.classname == "trigger_void" || cu_damage_attacker.classname == "func_void" )
	t0 = QI (QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::trigger_void));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::func_void));
	}
	if (QF (t0) || QF (t1))
	{
		// sound (self, cu_CHAN_VOICE, cu_damage_attacker.noise2, 1, cu_ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->cu_damage_attacker)->noise2.bits ())), 1.0f, G->cVR_OffHand);
		// cu_TintScreenColor(self, 255, '32 0 0');
		qc::cu_TintScreenColor (self, 255.0f, glm::vec3 (32.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// if (cu_damage_attacker.classname == "teledeath")
	if (QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::teledeath))
	{
		// sound (self, cu_CHAN_VOICE, "player/teledth1.wav", 1, cu_ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_teledth1_wav, 1.0f, G->cVR_OffHand);
		// else if (cu_damage_attacker.classname == "teledeath2")
	}
	else if (QCPP_SEQ (E (G->cu_damage_attacker)->classname, qstr::teledeath2))
	{
		// sound (self, cu_CHAN_VOICE, "player/teledth1.wav", 1, cu_ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_teledth1_wav, 1.0f, G->cVR_OffHand);
		// else
		// if (random() < 0.5)
	}
	else
	{
		t0 = QI (qbi::random () < 0.5f);
		if (t0)
		{
			// sound (self, cu_CHAN_VOICE, "player/gib.wav", 1, cu_ATTN_NONE);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_gib_wav, 1.0f, G->cVR_OffHand);
			// else
			// sound (self, cu_CHAN_VOICE, "player/udeath.wav", 1, cu_ATTN_NONE);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->cVR_OffHand);
			// cu_GibSpray ("progs/h_player.mdl", self.health);
		}
	}
	qc::cu_GibSpray (self, qstr::progs_h_player_mdl, self->health);
	// }
}

// copper/cu_player.qc:472
void cu_PlayerDie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_PlayerDie);
	float cu_i, t0, t1;
	// self.items = self.items - (self.items & cu_IT_INVISIBILITY);
	t0 = self->items - (float)((int)self->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	self.set (&qfields::items, t0);
	// self.cu_invisible_finished = 0; // don't die as eyes
	self.set (&qfields::cu_invisible_finished, 0.0f);
	// self.cu_invincible_finished = 0;
	self.set (&qfields::cu_invincible_finished, 0.0f);
	// self.cu_super_damage_finished = 0;
	self.set (&qfields::cu_super_damage_finished, 0.0f);
	// self.cu_radsuit_finished = 0;
	self.set (&qfields::cu_radsuit_finished, 0.0f);
	// self.modelindex = cu_modelindex_player; // don't use eyes
	self.set (&qfields::modelindex, G->cu_modelindex_player);
	// self.items = cu_not(self.items, cu_IT_INVISIBILITY | cu_IT_INVULNERABILITY | cu_IT_SUIT | cu_IT_QUAD);
	self.set (&qfields::items, qc::cu_not (self->items, 7864320.0f));
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// cu_clientsAlive -= 1;
	G->cu_clientsAlive = G->cu_clientsAlive - 1.0f;
	// cu_set_respawn_delay(); // coop 1 respawn lockout
	qc::cu_set_respawn_delay (self);
	// if ((deathmatch || coop) && mapname != "start")
	if ((G->deathmatch || G->coop) && QCPP_SNE (G->mapname, qstr::start))
	{
		// cu_DropBackpack();
		qc::cu_DropBackpack (self);
	}
	// if (coop) // save the keys
	if (G->coop != 0.0f)
	{
		// cu_TransferKeys();
		qc::cu_TransferKeys (self);
	}
	// self.weaponmodel = cu_string_null;
	self.set (&qfields::weaponmodel, G->cu_string_null);
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.flags = self.flags - (self.flags & cu_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.movetype = cu_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if (self.velocity_z < 10)
	if (self->velocity.z < 10.0f)
	{
		// self.velocity_z = self.velocity_z + random()*300;
		t0 = self->velocity.z;
		t1 = qbi::random () * 300.0f;
		t0 = t0 + t1;
		QSETF (self, fld::velocity_z, 798681, t0);
	}
	// cu_player_spawn_void_monitor();
	qc::cu_player_spawn_void_monitor (self);
	// if (self.health < -40)
	if (self->health < -40.0f)
	{
		// cu_GibPlayer ();
		qc::cu_GibPlayer (self);
		// return;
		return;
	}
	// cu_DeathSound();
	qc::cu_DeathSound (self);
	// self.angles_x = 0;
	QSETF (self, fld::angles_x, 798690, 0.0f);
	// self.angles_z = 0;
	QSETF (self, fld::angles_z, 798692, 0.0f);
	// if (self.weapon == cu_IT_AXE )
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// cu_player_die_ax1 ();
		game::playFrame (G->cu_player_die_ax1);
		// return;
		return;
	}
	// cu_i = 1 + floor(random()*6);
	cu_i = 1.0f + qbi::floor (qbi::random () * 6.0f);
	// if (cu_i == 1)
	if (cu_i == 1.0f)
	{
		// cu_player_diea1();
		game::playFrame (G->cu_player_diea1);
		// }
		return;
	}
	// else if (cu_i == 2)
	if (cu_i == 2.0f)
	{
		// cu_player_dieb1();
		game::playFrame (G->cu_player_dieb1);
		// }
		return;
	}
	// else if (cu_i == 3)
	if (cu_i == 3.0f)
	{
		// cu_player_diec1();
		game::playFrame (G->cu_player_diec1);
		// }
		return;
	}
	// else if (cu_i == 4)
	if (cu_i == 4.0f)
	{
		// cu_player_died1();
		game::playFrame (G->cu_player_died1);
		// }
		return;
	}
	// cu_player_diee1();
	game::playFrame (G->cu_player_diee1);
	// }
}

// copper/cu_player.qc:539
void cu_set_suicide_frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_set_suicide_frame);
	// if (self.model != "progs/player.mdl")
	if (QI (QCPP_SNE (self->model, qstr::progs_player_mdl)))
	{
		// return; // already gibbed
		return;
	}
	// self.frame = $deatha11;
	self.set (&qfields::frame, 60.0f);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = cu_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.deadflag = cu_DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_player[] = {
	// copper/cu_player.qc:58
	{fnum::cu_player_stand1, 17, fnum::cu_player_stand1, cu_player_stand1_act}, // $axstnd1

	// copper/cu_player.qc:83
	{fnum::cu_player_run, 6, fnum::cu_player_run, cu_player_run_act}, // $rockrun1

	// copper/cu_player.qc:108
	{fnum::cu_player_shot1, 113, fnum::cu_player_shot2, cu_player_shot1_act}, // $shotatt1
	{fnum::cu_player_shot2, 114, fnum::cu_player_shot3, [] (Ent self) { self.set (&qfields::weaponframe, 2.0f); }}, // $shotatt2
	{fnum::cu_player_shot3, 115, fnum::cu_player_shot4, [] (Ent self) { self.set (&qfields::weaponframe, 3.0f); }}, // $shotatt3
	{fnum::cu_player_shot4, 116, fnum::cu_player_shot5, [] (Ent self) { self.set (&qfields::weaponframe, 4.0f); }}, // $shotatt4
	{fnum::cu_player_shot5, 117, fnum::cu_player_shot6, [] (Ent self) { self.set (&qfields::weaponframe, 5.0f); }}, // $shotatt5
	{fnum::cu_player_shot6, 118, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, 6.0f); }}, // $shotatt6

	// copper/cu_player.qc:141
	{fnum::cu_player_axe1, 119, fnum::cu_player_axe2, [] (Ent self) { qc::cu_W_AxeWhiffSound (self); }}, // $axatt1
	{fnum::cu_player_axe2, 120, fnum::cu_player_axe3, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axatt2
	{fnum::cu_player_axe3, 121, fnum::cu_player_axe4, [] (Ent self) { QCPP_VM (); self.set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f); qc::cu_W_FireAxe (); }}, // $axatt3
	{fnum::cu_player_axe4, 122, fnum::cu_player_axe5, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axatt4
	{fnum::cu_player_axe5, 123, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axatt5
	{fnum::cu_player_axe6, 124, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axatt6

	// copper/cu_player.qc:148
	{fnum::cu_player_axeb1, 125, fnum::cu_player_axeb2, [] (Ent self) { qc::cu_W_AxeWhiffSound (self); }}, // $axattb1
	{fnum::cu_player_axeb2, 126, fnum::cu_player_axeb3, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb2
	{fnum::cu_player_axeb3, 127, fnum::cu_player_axeb4, [] (Ent self) { QCPP_VM (); self.set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f); qc::cu_W_FireAxe (); }}, // $axattb3
	{fnum::cu_player_axeb4, 128, fnum::cu_player_axeb5, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb4
	{fnum::cu_player_axeb5, 129, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb5
	{fnum::cu_player_axeb6, 130, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb6

	// copper/cu_player.qc:155
	{fnum::cu_player_axec1, 131, fnum::cu_player_axec2, [] (Ent self) { qc::cu_W_AxeWhiffSound (self); }}, // $axattc1
	{fnum::cu_player_axec2, 132, fnum::cu_player_axec3, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattc2
	{fnum::cu_player_axec3, 133, fnum::cu_player_axec4, [] (Ent self) { QCPP_VM (); self.set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f); qc::cu_W_FireAxe (); }}, // $axattc3
	{fnum::cu_player_axec4, 134, fnum::cu_player_axec5, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattc4
	{fnum::cu_player_axec5, 135, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattc5
	{fnum::cu_player_axec6, 136, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattc6

	// copper/cu_player.qc:162
	{fnum::cu_player_axed1, 137, fnum::cu_player_axed2, [] (Ent self) { qc::cu_W_AxeWhiffSound (self); }}, // $axattd1
	{fnum::cu_player_axed2, 138, fnum::cu_player_axed3, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattd2
	{fnum::cu_player_axed3, 139, fnum::cu_player_axed4, [] (Ent self) { QCPP_VM (); self.set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f); qc::cu_W_FireAxe (); }}, // $axattd3
	{fnum::cu_player_axed4, 140, fnum::cu_player_axed5, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattd4
	{fnum::cu_player_axed5, 141, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattd5
	{fnum::cu_player_axed6, 142, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattd6

	// copper/cu_player.qc:169
	{fnum::cu_player_axee1, 131, fnum::cu_player_axee2}, // $axattc1
	{fnum::cu_player_axee2, 125, fnum::cu_player_axee3, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb1
	{fnum::cu_player_axee3, 126, fnum::cu_player_axee4, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); qc::cu_W_AxeWhiffSound (self); }}, // $axattb2
	{fnum::cu_player_axee4, 127, fnum::cu_player_axee5, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb3
	{fnum::cu_player_axee5, 128, fnum::cu_player_axee6, [] (Ent self) { QCPP_VM (); self.set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f); qc::cu_W_FireAxe (); }}, // $axattb4
	{fnum::cu_player_axee6, 129, fnum::cu_player_axee7, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb5
	{fnum::cu_player_axee7, 130, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb6
	{fnum::cu_player_axee8, 130, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, self->weaponframe + 1.0f); }}, // $axattb6

	// copper/cu_player.qc:223
	{fnum::cu_player_light1, 105, fnum::cu_player_light2, cu_player_light1_act}, // $light1
	{fnum::cu_player_light2, 106, fnum::cu_player_light1, cu_player_light2_act}, // $light2

	// copper/cu_player.qc:259
	{fnum::cu_player_rocket1, 107, fnum::cu_player_rocket2, cu_player_rocket1_act}, // $rockatt1
	{fnum::cu_player_rocket2, 108, fnum::cu_player_rocket3, [] (Ent self) { self.set (&qfields::weaponframe, 2.0f); }}, // $rockatt2
	{fnum::cu_player_rocket3, 109, fnum::cu_player_rocket4, [] (Ent self) { self.set (&qfields::weaponframe, 3.0f); }}, // $rockatt3
	{fnum::cu_player_rocket4, 110, fnum::cu_player_rocket5, [] (Ent self) { self.set (&qfields::weaponframe, 4.0f); }}, // $rockatt4
	{fnum::cu_player_rocket5, 111, fnum::cu_player_rocket6, [] (Ent self) { self.set (&qfields::weaponframe, 5.0f); }}, // $rockatt5
	{fnum::cu_player_rocket6, 112, fnum::cu_player_run, [] (Ent self) { self.set (&qfields::weaponframe, 6.0f); }}, // $rockatt6

	// copper/cu_player.qc:339
	{fnum::cu_player_pain1, 35, fnum::cu_player_pain2, [] (Ent self) { qc::cu_PainSound (self); self.set (&qfields::weaponframe, 0.0f); }}, // $pain1
	{fnum::cu_player_pain2, 36, fnum::cu_player_pain3}, // $pain2
	{fnum::cu_player_pain3, 37, fnum::cu_player_pain4}, // $pain3
	{fnum::cu_player_pain4, 38, fnum::cu_player_pain5}, // $pain4
	{fnum::cu_player_pain5, 39, fnum::cu_player_pain6}, // $pain5
	{fnum::cu_player_pain6, 40, fnum::cu_player_run}, // $pain6

	// copper/cu_player.qc:346
	{fnum::cu_player_axpain1, 29, fnum::cu_player_axpain2, [] (Ent self) { qc::cu_PainSound (self); self.set (&qfields::weaponframe, 0.0f); }}, // $axpain1
	{fnum::cu_player_axpain2, 30, fnum::cu_player_axpain3}, // $axpain2
	{fnum::cu_player_axpain3, 31, fnum::cu_player_axpain4}, // $axpain3
	{fnum::cu_player_axpain4, 32, fnum::cu_player_axpain5}, // $axpain4
	{fnum::cu_player_axpain5, 33, fnum::cu_player_axpain6}, // $axpain5
	{fnum::cu_player_axpain6, 34, fnum::cu_player_run}, // $axpain6

	// copper/cu_player.qc:550
	{fnum::cu_player_diea1, 50, fnum::cu_player_diea2}, // $deatha1
	{fnum::cu_player_diea2, 51, fnum::cu_player_diea3}, // $deatha2
	{fnum::cu_player_diea3, 52, fnum::cu_player_diea4}, // $deatha3
	{fnum::cu_player_diea4, 53, fnum::cu_player_diea5}, // $deatha4
	{fnum::cu_player_diea5, 54, fnum::cu_player_diea6}, // $deatha5
	{fnum::cu_player_diea6, 55, fnum::cu_player_diea7}, // $deatha6
	{fnum::cu_player_diea7, 56, fnum::cu_player_diea8}, // $deatha7
	{fnum::cu_player_diea8, 57, fnum::cu_player_diea9}, // $deatha8
	{fnum::cu_player_diea9, 58, fnum::cu_player_diea10}, // $deatha9
	{fnum::cu_player_diea10, 59, fnum::cu_player_diea11}, // $deatha10
	{fnum::cu_player_diea11, 60, fnum::cu_player_diea11, [] (Ent self) { qc::cu_PlayerDead (self); }}, // $deatha11

	// copper/cu_player.qc:562
	{fnum::cu_player_dieb1, 61, fnum::cu_player_dieb2}, // $deathb1
	{fnum::cu_player_dieb2, 62, fnum::cu_player_dieb3}, // $deathb2
	{fnum::cu_player_dieb3, 63, fnum::cu_player_dieb4}, // $deathb3
	{fnum::cu_player_dieb4, 64, fnum::cu_player_dieb5}, // $deathb4
	{fnum::cu_player_dieb5, 65, fnum::cu_player_dieb6}, // $deathb5
	{fnum::cu_player_dieb6, 66, fnum::cu_player_dieb7}, // $deathb6
	{fnum::cu_player_dieb7, 67, fnum::cu_player_dieb8}, // $deathb7
	{fnum::cu_player_dieb8, 68, fnum::cu_player_dieb9}, // $deathb8
	{fnum::cu_player_dieb9, 69, fnum::cu_player_dieb9, [] (Ent self) { qc::cu_PlayerDead (self); }}, // $deathb9

	// copper/cu_player.qc:572
	{fnum::cu_player_diec1, 70, fnum::cu_player_diec2}, // $deathc1
	{fnum::cu_player_diec2, 71, fnum::cu_player_diec3}, // $deathc2
	{fnum::cu_player_diec3, 72, fnum::cu_player_diec4}, // $deathc3
	{fnum::cu_player_diec4, 73, fnum::cu_player_diec5}, // $deathc4
	{fnum::cu_player_diec5, 74, fnum::cu_player_diec6}, // $deathc5
	{fnum::cu_player_diec6, 75, fnum::cu_player_diec7}, // $deathc6
	{fnum::cu_player_diec7, 76, fnum::cu_player_diec8}, // $deathc7
	{fnum::cu_player_diec8, 77, fnum::cu_player_diec9}, // $deathc8
	{fnum::cu_player_diec9, 78, fnum::cu_player_diec10}, // $deathc9
	{fnum::cu_player_diec10, 79, fnum::cu_player_diec11}, // $deathc10
	{fnum::cu_player_diec11, 80, fnum::cu_player_diec12}, // $deathc11
	{fnum::cu_player_diec12, 81, fnum::cu_player_diec13}, // $deathc12
	{fnum::cu_player_diec13, 82, fnum::cu_player_diec14}, // $deathc13
	{fnum::cu_player_diec14, 83, fnum::cu_player_diec15}, // $deathc14
	{fnum::cu_player_diec15, 84, fnum::cu_player_diec15, [] (Ent self) { qc::cu_PlayerDead (self); }}, // $deathc15

	// copper/cu_player.qc:588
	{fnum::cu_player_died1, 85, fnum::cu_player_died2}, // $deathd1
	{fnum::cu_player_died2, 86, fnum::cu_player_died3}, // $deathd2
	{fnum::cu_player_died3, 87, fnum::cu_player_died4}, // $deathd3
	{fnum::cu_player_died4, 88, fnum::cu_player_died5}, // $deathd4
	{fnum::cu_player_died5, 89, fnum::cu_player_died6}, // $deathd5
	{fnum::cu_player_died6, 90, fnum::cu_player_died7}, // $deathd6
	{fnum::cu_player_died7, 91, fnum::cu_player_died8}, // $deathd7
	{fnum::cu_player_died8, 92, fnum::cu_player_died9}, // $deathd8
	{fnum::cu_player_died9, 93, fnum::cu_player_died9, [] (Ent self) { qc::cu_PlayerDead (self); }}, // $deathd9

	// copper/cu_player.qc:598
	{fnum::cu_player_diee1, 94, fnum::cu_player_diee2}, // $deathe1
	{fnum::cu_player_diee2, 95, fnum::cu_player_diee3}, // $deathe2
	{fnum::cu_player_diee3, 96, fnum::cu_player_diee4}, // $deathe3
	{fnum::cu_player_diee4, 97, fnum::cu_player_diee5}, // $deathe4
	{fnum::cu_player_diee5, 98, fnum::cu_player_diee6}, // $deathe5
	{fnum::cu_player_diee6, 99, fnum::cu_player_diee7}, // $deathe6
	{fnum::cu_player_diee7, 100, fnum::cu_player_diee8}, // $deathe7
	{fnum::cu_player_diee8, 101, fnum::cu_player_diee9}, // $deathe8
	{fnum::cu_player_diee9, 102, fnum::cu_player_diee9, [] (Ent self) { qc::cu_PlayerDead (self); }}, // $deathe9

	// copper/cu_player.qc:608
	{fnum::cu_player_die_ax1, 41, fnum::cu_player_die_ax2}, // $axdeth1
	{fnum::cu_player_die_ax2, 42, fnum::cu_player_die_ax3}, // $axdeth2
	{fnum::cu_player_die_ax3, 43, fnum::cu_player_die_ax4}, // $axdeth3
	{fnum::cu_player_die_ax4, 44, fnum::cu_player_die_ax5}, // $axdeth4
	{fnum::cu_player_die_ax5, 45, fnum::cu_player_die_ax6}, // $axdeth5
	{fnum::cu_player_die_ax6, 46, fnum::cu_player_die_ax7}, // $axdeth6
	{fnum::cu_player_die_ax7, 47, fnum::cu_player_die_ax8}, // $axdeth7
	{fnum::cu_player_die_ax8, 48, fnum::cu_player_die_ax9}, // $axdeth8
	{fnum::cu_player_die_ax9, 49, fnum::cu_player_die_ax9, [] (Ent self) { qc::cu_PlayerDead (self); }}, // $axdeth9
};
// clang-format on
extern const game::FrameTable cu_player_frames {frames_cu_player, (int)Q_COUNTOF (frames_cu_player)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_player_axecyc ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axecyc (game::self ());
	QCPP_DONEG ();
}
void cu_player_axe ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe (game::self ());
	QCPP_DONEG ();
}
void cu_player_nail ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_nail (game::self ());
	QCPP_DONEG ();
}
void cu_PainSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_PainSound (game::self ());
	QCPP_DONEG ();
}
void cu_player_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_DeathBubblesSpawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_DeathBubblesSpawn (game::self ());
	QCPP_DONEG ();
}
void cu_DeathBubbles ()
{
	float* const qg = qcvm->globals;
	qc::cu_DeathBubbles (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_DeathSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_DeathSound (game::self ());
	QCPP_DONEG ();
}
void cu_PlayerDead ()
{
	float* const qg = qcvm->globals;
	qc::cu_PlayerDead (game::self ());
	QCPP_DONEG ();
}
void cu_GibPlayer ()
{
	float* const qg = qcvm->globals;
	qc::cu_GibPlayer (game::self ());
	QCPP_DONEG ();
}
void cu_PlayerDie ()
{
	float* const qg = qcvm->globals;
	qc::cu_PlayerDie (game::self ());
	QCPP_DONEG ();
}
void cu_set_suicide_frame ()
{
	float* const qg = qcvm->globals;
	qc::cu_set_suicide_frame (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
