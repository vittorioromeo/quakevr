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
void cu_player_stand1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_stand1);
	float t0;
	// void() cu_player_stand1 =[ $axstnd1, cu_player_stand1 ]
	self.state (17.0f, G->cu_player_stand1);
	// cu_W_SetIdleWeaponFrame();
	qc::cu_W_SetIdleWeaponFrame (self);
	// if (self.velocity_x || self.velocity_y)
	t0 = self->velocity.x;
	if (t0 || self->velocity.y)
	{
		// self.cu_walkframe=0;
		self.set (&qfields::cu_walkframe, 0.0f);
		// cu_player_run();
		qc::cu_player_run (self);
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
void cu_player_run (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_run);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// void() cu_player_run =[ $rockrun1, cu_player_run ]
	game::self ().state (6.0f, G->cu_player_run);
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
		qc::cu_player_stand1 (self);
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
void cu_player_shot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_shot1);
	// void() cu_player_shot1 = [$shotatt1, cu_player_shot2 ] {self.weaponframe=1;
	self.state (113.0f, G->cu_player_shot2);
	self.set (&qfields::weaponframe, 1.0f);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;}
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// copper/cu_player.qc:110
void cu_player_shot2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_shot2);
	// void() cu_player_shot2 = [$shotatt2, cu_player_shot3 ] {self.weaponframe=2;}
	self.state (114.0f, G->cu_player_shot3);
	self.set (&qfields::weaponframe, 2.0f);
}

// copper/cu_player.qc:111
void cu_player_shot3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_shot3);
	// void() cu_player_shot3 = [$shotatt3, cu_player_shot4 ] {self.weaponframe=3;}
	self.state (115.0f, G->cu_player_shot4);
	self.set (&qfields::weaponframe, 3.0f);
}

// copper/cu_player.qc:112
void cu_player_shot4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_shot4);
	// void() cu_player_shot4 = [$shotatt4, cu_player_shot5 ] {self.weaponframe=4;}
	self.state (116.0f, G->cu_player_shot5);
	self.set (&qfields::weaponframe, 4.0f);
}

// copper/cu_player.qc:113
void cu_player_shot5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_shot5);
	// void() cu_player_shot5 = [$shotatt5, cu_player_shot6 ] {self.weaponframe=5;}
	self.state (117.0f, G->cu_player_shot6);
	self.set (&qfields::weaponframe, 5.0f);
}

// copper/cu_player.qc:114
void cu_player_shot6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_shot6);
	// void() cu_player_shot6 = [$shotatt6, cu_player_run ] {self.weaponframe=6;}
	self.state (118.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, 6.0f);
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

// copper/cu_player.qc:141
void cu_player_axe1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe1);
	// void() cu_player_axe1 = [$axatt1, cu_player_axe2 ] {cu_W_AxeWhiffSound();}
	self.state (119.0f, G->cu_player_axe2);
	qc::cu_W_AxeWhiffSound (self);
}

// copper/cu_player.qc:142
void cu_player_axe2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe2);
	// void() cu_player_axe2 = [$axatt2, cu_player_axe3 ] {self.weaponframe += 1;}
	self.state (120.0f, G->cu_player_axe3);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:143
void cu_player_axe3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe3);
	// void() cu_player_axe3 = [$axatt3, cu_player_axe4 ] {self.weaponframe += 1; cu_W_FireAxe();}
	game::self ().state (121.0f, G->cu_player_axe4);
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	qc::cu_W_FireAxe ();
}

// copper/cu_player.qc:144
void cu_player_axe4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe4);
	// void() cu_player_axe4 = [$axatt4, cu_player_axe5 ] {self.weaponframe += 1;}
	self.state (122.0f, G->cu_player_axe5);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:145
void cu_player_axe5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe5);
	// void() cu_player_axe5 = [$axatt5, cu_player_run ] {self.weaponframe += 1;}
	self.state (123.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:146
void cu_player_axe6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axe6);
	// void() cu_player_axe6 = [$axatt6, cu_player_run ] {self.weaponframe += 1;}
	self.state (124.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:148
void cu_player_axeb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axeb1);
	// void() cu_player_axeb1 = [$axattb1, cu_player_axeb2 ] {cu_W_AxeWhiffSound();}
	self.state (125.0f, G->cu_player_axeb2);
	qc::cu_W_AxeWhiffSound (self);
}

// copper/cu_player.qc:149
void cu_player_axeb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axeb2);
	// void() cu_player_axeb2 = [$axattb2, cu_player_axeb3 ] {self.weaponframe += 1;}
	self.state (126.0f, G->cu_player_axeb3);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:150
void cu_player_axeb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axeb3);
	// void() cu_player_axeb3 = [$axattb3, cu_player_axeb4 ] {self.weaponframe += 1; cu_W_FireAxe();}
	game::self ().state (127.0f, G->cu_player_axeb4);
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	qc::cu_W_FireAxe ();
}

// copper/cu_player.qc:151
void cu_player_axeb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axeb4);
	// void() cu_player_axeb4 = [$axattb4, cu_player_axeb5 ] {self.weaponframe += 1;}
	self.state (128.0f, G->cu_player_axeb5);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:152
void cu_player_axeb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axeb5);
	// void() cu_player_axeb5 = [$axattb5, cu_player_run ] {self.weaponframe += 1;}
	self.state (129.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:153
void cu_player_axeb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axeb6);
	// void() cu_player_axeb6 = [$axattb6, cu_player_run ] {self.weaponframe += 1;}
	self.state (130.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:155
void cu_player_axec1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axec1);
	// void() cu_player_axec1 = [$axattc1, cu_player_axec2 ] {cu_W_AxeWhiffSound();}
	self.state (131.0f, G->cu_player_axec2);
	qc::cu_W_AxeWhiffSound (self);
}

// copper/cu_player.qc:156
void cu_player_axec2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axec2);
	// void() cu_player_axec2 = [$axattc2, cu_player_axec3 ] {self.weaponframe += 1;}
	self.state (132.0f, G->cu_player_axec3);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:157
void cu_player_axec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axec3);
	// void() cu_player_axec3 = [$axattc3, cu_player_axec4 ] {self.weaponframe += 1; cu_W_FireAxe();}
	game::self ().state (133.0f, G->cu_player_axec4);
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	qc::cu_W_FireAxe ();
}

// copper/cu_player.qc:158
void cu_player_axec4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axec4);
	// void() cu_player_axec4 = [$axattc4, cu_player_axec5 ] {self.weaponframe += 1;}
	self.state (134.0f, G->cu_player_axec5);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:159
void cu_player_axec5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axec5);
	// void() cu_player_axec5 = [$axattc5, cu_player_run ] {self.weaponframe += 1;}
	self.state (135.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:160
void cu_player_axec6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axec6);
	// void() cu_player_axec6 = [$axattc6, cu_player_run ] {self.weaponframe += 1;}
	self.state (136.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:162
void cu_player_axed1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axed1);
	// void() cu_player_axed1 = [$axattd1, cu_player_axed2 ] {cu_W_AxeWhiffSound();}
	self.state (137.0f, G->cu_player_axed2);
	qc::cu_W_AxeWhiffSound (self);
}

// copper/cu_player.qc:163
void cu_player_axed2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axed2);
	// void() cu_player_axed2 = [$axattd2, cu_player_axed3 ] {self.weaponframe += 1;}
	self.state (138.0f, G->cu_player_axed3);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:164
void cu_player_axed3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axed3);
	// void() cu_player_axed3 = [$axattd3, cu_player_axed4 ] {self.weaponframe += 1; cu_W_FireAxe();}
	game::self ().state (139.0f, G->cu_player_axed4);
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	qc::cu_W_FireAxe ();
}

// copper/cu_player.qc:165
void cu_player_axed4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axed4);
	// void() cu_player_axed4 = [$axattd4, cu_player_axed5 ] {self.weaponframe += 1;}
	self.state (140.0f, G->cu_player_axed5);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:166
void cu_player_axed5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axed5);
	// void() cu_player_axed5 = [$axattd5, cu_player_run ] {self.weaponframe += 1;}
	self.state (141.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:167
void cu_player_axed6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axed6);
	// void() cu_player_axed6 = [$axattd6, cu_player_run ] {self.weaponframe += 1;}
	self.state (142.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:169
void cu_player_axee1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee1);
	// void() cu_player_axee1 = [$axattc1, cu_player_axee2] {}
	game::self ().state (131.0f, G->cu_player_axee2);
}

// copper/cu_player.qc:170
void cu_player_axee2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee2);
	// void() cu_player_axee2 = [$axattb1, cu_player_axee3] {self.weaponframe += 1;}
	self.state (125.0f, G->cu_player_axee3);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:171
void cu_player_axee3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee3);
	// void() cu_player_axee3 = [$axattb2, cu_player_axee4] {
	self.state (126.0f, G->cu_player_axee4);
	// self.weaponframe += 1;
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
	// cu_W_AxeWhiffSound();
	qc::cu_W_AxeWhiffSound (self);
	// }
}

// copper/cu_player.qc:175
void cu_player_axee4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee4);
	// void() cu_player_axee4 = [$axattb3, cu_player_axee5] {self.weaponframe += 1;}
	self.state (127.0f, G->cu_player_axee5);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:176
void cu_player_axee5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee5);
	// void() cu_player_axee5 = [$axattb4, cu_player_axee6] {self.weaponframe += 1; cu_W_FireAxe();}
	game::self ().state (128.0f, G->cu_player_axee6);
	game::self ().set (&qfields::weaponframe, E (G->self)->weaponframe + 1.0f);
	qc::cu_W_FireAxe ();
}

// copper/cu_player.qc:177
void cu_player_axee6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee6);
	// void() cu_player_axee6 = [$axattb5, cu_player_axee7] {self.weaponframe += 1;}
	self.state (129.0f, G->cu_player_axee7);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:178
void cu_player_axee7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee7);
	// void() cu_player_axee7 = [$axattb6, cu_player_run] {self.weaponframe += 1;}
	self.state (130.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
}

// copper/cu_player.qc:179
void cu_player_axee8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axee8);
	// void() cu_player_axee8 = [$axattb6, cu_player_run] {self.weaponframe += 1;}
	self.state (130.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, self->weaponframe + 1.0f);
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
		qc::cu_player_run (self);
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
void cu_player_light1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_light1);
	// void() cu_player_light1   =[$light1, cu_player_light2  ]
	game::self ().state (105.0f, G->cu_player_light2);
	// if (!self.button0 || (self.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	if (!E (G->self)->button0 || (float)((int)E (G->self)->cu_customflags & (int)2112.0f))
	{
		// cu_player_run();
		qc::cu_player_run (game::self ());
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
void cu_player_light2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_light2);
	// void() cu_player_light2   =[$light2, cu_player_light1  ]
	game::self ().state (106.0f, G->cu_player_light1);
	// if (!self.button0 || (self.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	if (!E (G->self)->button0 || (float)((int)E (G->self)->cu_customflags & (int)2112.0f))
	{
		// cu_player_run();
		qc::cu_player_run (game::self ());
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
void cu_player_rocket1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_rocket1);
	// void() cu_player_rocket1   =[$rockatt1, cu_player_rocket2  ] {self.weaponframe=1;
	self.state (107.0f, G->cu_player_rocket2);
	self.set (&qfields::weaponframe, 1.0f);
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;}
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// copper/cu_player.qc:261
void cu_player_rocket2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_rocket2);
	// void() cu_player_rocket2   =[$rockatt2, cu_player_rocket3  ] {self.weaponframe=2;}
	self.state (108.0f, G->cu_player_rocket3);
	self.set (&qfields::weaponframe, 2.0f);
}

// copper/cu_player.qc:262
void cu_player_rocket3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_rocket3);
	// void() cu_player_rocket3   =[$rockatt3, cu_player_rocket4  ] {self.weaponframe=3;}
	self.state (109.0f, G->cu_player_rocket4);
	self.set (&qfields::weaponframe, 3.0f);
}

// copper/cu_player.qc:263
void cu_player_rocket4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_rocket4);
	// void() cu_player_rocket4   =[$rockatt4, cu_player_rocket5  ] {self.weaponframe=4;}
	self.state (110.0f, G->cu_player_rocket5);
	self.set (&qfields::weaponframe, 4.0f);
}

// copper/cu_player.qc:264
void cu_player_rocket5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_rocket5);
	// void() cu_player_rocket5   =[$rockatt5, cu_player_rocket6  ] {self.weaponframe=5;}
	self.state (111.0f, G->cu_player_rocket6);
	self.set (&qfields::weaponframe, 5.0f);
}

// copper/cu_player.qc:265
void cu_player_rocket6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_rocket6);
	// void() cu_player_rocket6   =[$rockatt6, cu_player_run  ] {self.weaponframe=6;}
	self.state (112.0f, G->cu_player_run);
	self.set (&qfields::weaponframe, 6.0f);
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

// copper/cu_player.qc:339
void cu_player_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain1);
	// void() cu_player_pain1 = [ $pain1, cu_player_pain2 ] {cu_PainSound();self.weaponframe=0;}
	self.state (35.0f, G->cu_player_pain2);
	qc::cu_PainSound (self);
	self.set (&qfields::weaponframe, 0.0f);
}

// copper/cu_player.qc:340
void cu_player_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain2);
	// void() cu_player_pain2 = [ $pain2, cu_player_pain3 ] {}
	game::self ().state (36.0f, G->cu_player_pain3);
}

// copper/cu_player.qc:341
void cu_player_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain3);
	// void() cu_player_pain3 = [ $pain3, cu_player_pain4 ] {}
	game::self ().state (37.0f, G->cu_player_pain4);
}

// copper/cu_player.qc:342
void cu_player_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain4);
	// void() cu_player_pain4 = [ $pain4, cu_player_pain5 ] {}
	game::self ().state (38.0f, G->cu_player_pain5);
}

// copper/cu_player.qc:343
void cu_player_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain5);
	// void() cu_player_pain5 = [ $pain5, cu_player_pain6 ] {}
	game::self ().state (39.0f, G->cu_player_pain6);
}

// copper/cu_player.qc:344
void cu_player_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_pain6);
	// void() cu_player_pain6 = [ $pain6, cu_player_run ] {}
	game::self ().state (40.0f, G->cu_player_run);
}

// copper/cu_player.qc:346
void cu_player_axpain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axpain1);
	// void() cu_player_axpain1 = [ $axpain1, cu_player_axpain2 ] {cu_PainSound();self.weaponframe=0;}
	self.state (29.0f, G->cu_player_axpain2);
	qc::cu_PainSound (self);
	self.set (&qfields::weaponframe, 0.0f);
}

// copper/cu_player.qc:347
void cu_player_axpain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axpain2);
	// void() cu_player_axpain2 = [ $axpain2, cu_player_axpain3 ] {}
	game::self ().state (30.0f, G->cu_player_axpain3);
}

// copper/cu_player.qc:348
void cu_player_axpain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axpain3);
	// void() cu_player_axpain3 = [ $axpain3, cu_player_axpain4 ] {}
	game::self ().state (31.0f, G->cu_player_axpain4);
}

// copper/cu_player.qc:349
void cu_player_axpain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axpain4);
	// void() cu_player_axpain4 = [ $axpain4, cu_player_axpain5 ] {}
	game::self ().state (32.0f, G->cu_player_axpain5);
}

// copper/cu_player.qc:350
void cu_player_axpain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axpain5);
	// void() cu_player_axpain5 = [ $axpain5, cu_player_axpain6 ] {}
	game::self ().state (33.0f, G->cu_player_axpain6);
}

// copper/cu_player.qc:351
void cu_player_axpain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_axpain6);
	// void() cu_player_axpain6 = [ $axpain6, cu_player_run ] {}
	game::self ().state (34.0f, G->cu_player_run);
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
		qc::cu_player_axpain1 (self);
		// }
		return;
	}
	// cu_player_pain1 ();
	qc::cu_player_pain1 (self);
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
		qc::cu_player_die_ax1 ();
		// return;
		return;
	}
	// cu_i = 1 + floor(random()*6);
	cu_i = 1.0f + qbi::floor (qbi::random () * 6.0f);
	// if (cu_i == 1)
	if (cu_i == 1.0f)
	{
		// cu_player_diea1();
		qc::cu_player_diea1 ();
		// }
		return;
	}
	// else if (cu_i == 2)
	if (cu_i == 2.0f)
	{
		// cu_player_dieb1();
		qc::cu_player_dieb1 ();
		// }
		return;
	}
	// else if (cu_i == 3)
	if (cu_i == 3.0f)
	{
		// cu_player_diec1();
		qc::cu_player_diec1 ();
		// }
		return;
	}
	// else if (cu_i == 4)
	if (cu_i == 4.0f)
	{
		// cu_player_died1();
		qc::cu_player_died1 ();
		// }
		return;
	}
	// cu_player_diee1();
	qc::cu_player_diee1 ();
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

// copper/cu_player.qc:550
void cu_player_diea1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea1);
	// void() cu_player_diea1 = [ $deatha1, cu_player_diea2 ] {}
	game::self ().state (50.0f, G->cu_player_diea2);
}

// copper/cu_player.qc:551
void cu_player_diea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea2);
	// void() cu_player_diea2 = [ $deatha2, cu_player_diea3 ] {}
	game::self ().state (51.0f, G->cu_player_diea3);
}

// copper/cu_player.qc:552
void cu_player_diea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea3);
	// void() cu_player_diea3 = [ $deatha3, cu_player_diea4 ] {}
	game::self ().state (52.0f, G->cu_player_diea4);
}

// copper/cu_player.qc:553
void cu_player_diea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea4);
	// void() cu_player_diea4 = [ $deatha4, cu_player_diea5 ] {}
	game::self ().state (53.0f, G->cu_player_diea5);
}

// copper/cu_player.qc:554
void cu_player_diea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea5);
	// void() cu_player_diea5 = [ $deatha5, cu_player_diea6 ] {}
	game::self ().state (54.0f, G->cu_player_diea6);
}

// copper/cu_player.qc:555
void cu_player_diea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea6);
	// void() cu_player_diea6 = [ $deatha6, cu_player_diea7 ] {}
	game::self ().state (55.0f, G->cu_player_diea7);
}

// copper/cu_player.qc:556
void cu_player_diea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea7);
	// void() cu_player_diea7 = [ $deatha7, cu_player_diea8 ] {}
	game::self ().state (56.0f, G->cu_player_diea8);
}

// copper/cu_player.qc:557
void cu_player_diea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea8);
	// void() cu_player_diea8 = [ $deatha8, cu_player_diea9 ] {}
	game::self ().state (57.0f, G->cu_player_diea9);
}

// copper/cu_player.qc:558
void cu_player_diea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea9);
	// void() cu_player_diea9 = [ $deatha9, cu_player_diea10 ] {}
	game::self ().state (58.0f, G->cu_player_diea10);
}

// copper/cu_player.qc:559
void cu_player_diea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea10);
	// void() cu_player_diea10 = [ $deatha10, cu_player_diea11 ] {}
	game::self ().state (59.0f, G->cu_player_diea11);
}

// copper/cu_player.qc:560
void cu_player_diea11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diea11);
	// void() cu_player_diea11 = [ $deatha11, cu_player_diea11 ] {cu_PlayerDead();}
	self.state (60.0f, G->cu_player_diea11);
	qc::cu_PlayerDead (self);
}

// copper/cu_player.qc:562
void cu_player_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb1);
	// void() cu_player_dieb1 = [ $deathb1, cu_player_dieb2 ] {}
	game::self ().state (61.0f, G->cu_player_dieb2);
}

// copper/cu_player.qc:563
void cu_player_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb2);
	// void() cu_player_dieb2 = [ $deathb2, cu_player_dieb3 ] {}
	game::self ().state (62.0f, G->cu_player_dieb3);
}

// copper/cu_player.qc:564
void cu_player_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb3);
	// void() cu_player_dieb3 = [ $deathb3, cu_player_dieb4 ] {}
	game::self ().state (63.0f, G->cu_player_dieb4);
}

// copper/cu_player.qc:565
void cu_player_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb4);
	// void() cu_player_dieb4 = [ $deathb4, cu_player_dieb5 ] {}
	game::self ().state (64.0f, G->cu_player_dieb5);
}

// copper/cu_player.qc:566
void cu_player_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb5);
	// void() cu_player_dieb5 = [ $deathb5, cu_player_dieb6 ] {}
	game::self ().state (65.0f, G->cu_player_dieb6);
}

// copper/cu_player.qc:567
void cu_player_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb6);
	// void() cu_player_dieb6 = [ $deathb6, cu_player_dieb7 ] {}
	game::self ().state (66.0f, G->cu_player_dieb7);
}

// copper/cu_player.qc:568
void cu_player_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb7);
	// void() cu_player_dieb7 = [ $deathb7, cu_player_dieb8 ] {}
	game::self ().state (67.0f, G->cu_player_dieb8);
}

// copper/cu_player.qc:569
void cu_player_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb8);
	// void() cu_player_dieb8 = [ $deathb8, cu_player_dieb9 ] {}
	game::self ().state (68.0f, G->cu_player_dieb9);
}

// copper/cu_player.qc:570
void cu_player_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_dieb9);
	// void() cu_player_dieb9 = [ $deathb9, cu_player_dieb9 ] {cu_PlayerDead();}
	self.state (69.0f, G->cu_player_dieb9);
	qc::cu_PlayerDead (self);
}

// copper/cu_player.qc:572
void cu_player_diec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec1);
	// void() cu_player_diec1 = [ $deathc1, cu_player_diec2 ] {}
	game::self ().state (70.0f, G->cu_player_diec2);
}

// copper/cu_player.qc:573
void cu_player_diec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec2);
	// void() cu_player_diec2 = [ $deathc2, cu_player_diec3 ] {}
	game::self ().state (71.0f, G->cu_player_diec3);
}

// copper/cu_player.qc:574
void cu_player_diec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec3);
	// void() cu_player_diec3 = [ $deathc3, cu_player_diec4 ] {}
	game::self ().state (72.0f, G->cu_player_diec4);
}

// copper/cu_player.qc:575
void cu_player_diec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec4);
	// void() cu_player_diec4 = [ $deathc4, cu_player_diec5 ] {}
	game::self ().state (73.0f, G->cu_player_diec5);
}

// copper/cu_player.qc:576
void cu_player_diec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec5);
	// void() cu_player_diec5 = [ $deathc5, cu_player_diec6 ] {}
	game::self ().state (74.0f, G->cu_player_diec6);
}

// copper/cu_player.qc:577
void cu_player_diec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec6);
	// void() cu_player_diec6 = [ $deathc6, cu_player_diec7 ] {}
	game::self ().state (75.0f, G->cu_player_diec7);
}

// copper/cu_player.qc:578
void cu_player_diec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec7);
	// void() cu_player_diec7 = [ $deathc7, cu_player_diec8 ] {}
	game::self ().state (76.0f, G->cu_player_diec8);
}

// copper/cu_player.qc:579
void cu_player_diec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec8);
	// void() cu_player_diec8 = [ $deathc8, cu_player_diec9 ] {}
	game::self ().state (77.0f, G->cu_player_diec9);
}

// copper/cu_player.qc:580
void cu_player_diec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec9);
	// void() cu_player_diec9 = [ $deathc9, cu_player_diec10 ] {}
	game::self ().state (78.0f, G->cu_player_diec10);
}

// copper/cu_player.qc:581
void cu_player_diec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec10);
	// void() cu_player_diec10 = [ $deathc10, cu_player_diec11 ] {}
	game::self ().state (79.0f, G->cu_player_diec11);
}

// copper/cu_player.qc:582
void cu_player_diec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec11);
	// void() cu_player_diec11 = [ $deathc11, cu_player_diec12 ] {}
	game::self ().state (80.0f, G->cu_player_diec12);
}

// copper/cu_player.qc:583
void cu_player_diec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec12);
	// void() cu_player_diec12 = [ $deathc12, cu_player_diec13 ] {}
	game::self ().state (81.0f, G->cu_player_diec13);
}

// copper/cu_player.qc:584
void cu_player_diec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec13);
	// void() cu_player_diec13 = [ $deathc13, cu_player_diec14 ] {}
	game::self ().state (82.0f, G->cu_player_diec14);
}

// copper/cu_player.qc:585
void cu_player_diec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec14);
	// void() cu_player_diec14 = [ $deathc14, cu_player_diec15 ] {}
	game::self ().state (83.0f, G->cu_player_diec15);
}

// copper/cu_player.qc:586
void cu_player_diec15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diec15);
	// void() cu_player_diec15 = [ $deathc15, cu_player_diec15 ] {cu_PlayerDead();}
	self.state (84.0f, G->cu_player_diec15);
	qc::cu_PlayerDead (self);
}

// copper/cu_player.qc:588
void cu_player_died1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died1);
	// void() cu_player_died1 = [ $deathd1, cu_player_died2 ] {}
	game::self ().state (85.0f, G->cu_player_died2);
}

// copper/cu_player.qc:589
void cu_player_died2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died2);
	// void() cu_player_died2 = [ $deathd2, cu_player_died3 ] {}
	game::self ().state (86.0f, G->cu_player_died3);
}

// copper/cu_player.qc:590
void cu_player_died3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died3);
	// void() cu_player_died3 = [ $deathd3, cu_player_died4 ] {}
	game::self ().state (87.0f, G->cu_player_died4);
}

// copper/cu_player.qc:591
void cu_player_died4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died4);
	// void() cu_player_died4 = [ $deathd4, cu_player_died5 ] {}
	game::self ().state (88.0f, G->cu_player_died5);
}

// copper/cu_player.qc:592
void cu_player_died5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died5);
	// void() cu_player_died5 = [ $deathd5, cu_player_died6 ] {}
	game::self ().state (89.0f, G->cu_player_died6);
}

// copper/cu_player.qc:593
void cu_player_died6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died6);
	// void() cu_player_died6 = [ $deathd6, cu_player_died7 ] {}
	game::self ().state (90.0f, G->cu_player_died7);
}

// copper/cu_player.qc:594
void cu_player_died7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died7);
	// void() cu_player_died7 = [ $deathd7, cu_player_died8 ] {}
	game::self ().state (91.0f, G->cu_player_died8);
}

// copper/cu_player.qc:595
void cu_player_died8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died8);
	// void() cu_player_died8 = [ $deathd8, cu_player_died9 ] {}
	game::self ().state (92.0f, G->cu_player_died9);
}

// copper/cu_player.qc:596
void cu_player_died9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_died9);
	// void() cu_player_died9 = [ $deathd9, cu_player_died9 ] {cu_PlayerDead();}
	self.state (93.0f, G->cu_player_died9);
	qc::cu_PlayerDead (self);
}

// copper/cu_player.qc:598
void cu_player_diee1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee1);
	// void() cu_player_diee1 = [ $deathe1, cu_player_diee2 ] {}
	game::self ().state (94.0f, G->cu_player_diee2);
}

// copper/cu_player.qc:599
void cu_player_diee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee2);
	// void() cu_player_diee2 = [ $deathe2, cu_player_diee3 ] {}
	game::self ().state (95.0f, G->cu_player_diee3);
}

// copper/cu_player.qc:600
void cu_player_diee3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee3);
	// void() cu_player_diee3 = [ $deathe3, cu_player_diee4 ] {}
	game::self ().state (96.0f, G->cu_player_diee4);
}

// copper/cu_player.qc:601
void cu_player_diee4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee4);
	// void() cu_player_diee4 = [ $deathe4, cu_player_diee5 ] {}
	game::self ().state (97.0f, G->cu_player_diee5);
}

// copper/cu_player.qc:602
void cu_player_diee5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee5);
	// void() cu_player_diee5 = [ $deathe5, cu_player_diee6 ] {}
	game::self ().state (98.0f, G->cu_player_diee6);
}

// copper/cu_player.qc:603
void cu_player_diee6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee6);
	// void() cu_player_diee6 = [ $deathe6, cu_player_diee7 ] {}
	game::self ().state (99.0f, G->cu_player_diee7);
}

// copper/cu_player.qc:604
void cu_player_diee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee7);
	// void() cu_player_diee7 = [ $deathe7, cu_player_diee8 ] {}
	game::self ().state (100.0f, G->cu_player_diee8);
}

// copper/cu_player.qc:605
void cu_player_diee8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee8);
	// void() cu_player_diee8 = [ $deathe8, cu_player_diee9 ] {}
	game::self ().state (101.0f, G->cu_player_diee9);
}

// copper/cu_player.qc:606
void cu_player_diee9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_diee9);
	// void() cu_player_diee9 = [ $deathe9, cu_player_diee9 ] {cu_PlayerDead();}
	self.state (102.0f, G->cu_player_diee9);
	qc::cu_PlayerDead (self);
}

// copper/cu_player.qc:608
void cu_player_die_ax1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax1);
	// void() cu_player_die_ax1 = [ $axdeth1, cu_player_die_ax2 ] {}
	game::self ().state (41.0f, G->cu_player_die_ax2);
}

// copper/cu_player.qc:609
void cu_player_die_ax2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax2);
	// void() cu_player_die_ax2 = [ $axdeth2, cu_player_die_ax3 ] {}
	game::self ().state (42.0f, G->cu_player_die_ax3);
}

// copper/cu_player.qc:610
void cu_player_die_ax3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax3);
	// void() cu_player_die_ax3 = [ $axdeth3, cu_player_die_ax4 ] {}
	game::self ().state (43.0f, G->cu_player_die_ax4);
}

// copper/cu_player.qc:611
void cu_player_die_ax4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax4);
	// void() cu_player_die_ax4 = [ $axdeth4, cu_player_die_ax5 ] {}
	game::self ().state (44.0f, G->cu_player_die_ax5);
}

// copper/cu_player.qc:612
void cu_player_die_ax5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax5);
	// void() cu_player_die_ax5 = [ $axdeth5, cu_player_die_ax6 ] {}
	game::self ().state (45.0f, G->cu_player_die_ax6);
}

// copper/cu_player.qc:613
void cu_player_die_ax6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax6);
	// void() cu_player_die_ax6 = [ $axdeth6, cu_player_die_ax7 ] {}
	game::self ().state (46.0f, G->cu_player_die_ax7);
}

// copper/cu_player.qc:614
void cu_player_die_ax7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax7);
	// void() cu_player_die_ax7 = [ $axdeth7, cu_player_die_ax8 ] {}
	game::self ().state (47.0f, G->cu_player_die_ax8);
}

// copper/cu_player.qc:615
void cu_player_die_ax8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax8);
	// void() cu_player_die_ax8 = [ $axdeth8, cu_player_die_ax9 ] {}
	game::self ().state (48.0f, G->cu_player_die_ax9);
}

// copper/cu_player.qc:616
void cu_player_die_ax9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_player_die_ax9);
	// void() cu_player_die_ax9 = [ $axdeth9, cu_player_die_ax9 ] {cu_PlayerDead();}
	self.state (49.0f, G->cu_player_die_ax9);
	qc::cu_PlayerDead (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_player_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_stand1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_run ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_run (game::self ());
	QCPP_DONEG ();
}
void cu_player_shot1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_shot1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_shot2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_shot2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_shot3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_shot3 (game::self ());
	QCPP_DONEG ();
}
void cu_player_shot4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_shot4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_shot5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_shot5 (game::self ());
	QCPP_DONEG ();
}
void cu_player_shot6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_shot6 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axecyc ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axecyc (game::self ());
	QCPP_DONEG ();
}
void cu_player_axe1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axe2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axe3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe3 ();
	QCPP_DONEG ();
}
void cu_player_axe4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axe5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe5 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axe6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axe6 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axeb1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axeb1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axeb2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axeb2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axeb3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axeb3 ();
	QCPP_DONEG ();
}
void cu_player_axeb4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axeb4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axeb5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axeb5 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axeb6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axeb6 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axec1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axec1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axec2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axec2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axec3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axec3 ();
	QCPP_DONEG ();
}
void cu_player_axec4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axec4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axec5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axec5 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axec6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axec6 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axed1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axed1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axed2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axed2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axed3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axed3 ();
	QCPP_DONEG ();
}
void cu_player_axed4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axed4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axed5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axed5 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axed6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axed6 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axee1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee1 ();
	QCPP_DONEG ();
}
void cu_player_axee2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axee3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee3 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axee4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axee5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee5 ();
	QCPP_DONEG ();
}
void cu_player_axee6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee6 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axee7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee7 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axee8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axee8 (game::self ());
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
void cu_player_light1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_light1 ();
	QCPP_DONEG ();
}
void cu_player_light2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_light2 ();
	QCPP_DONEG ();
}
void cu_player_rocket1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_rocket1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_rocket2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_rocket2 (game::self ());
	QCPP_DONEG ();
}
void cu_player_rocket3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_rocket3 (game::self ());
	QCPP_DONEG ();
}
void cu_player_rocket4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_rocket4 (game::self ());
	QCPP_DONEG ();
}
void cu_player_rocket5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_rocket5 (game::self ());
	QCPP_DONEG ();
}
void cu_player_rocket6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_rocket6 (game::self ());
	QCPP_DONEG ();
}
void cu_PainSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_PainSound (game::self ());
	QCPP_DONEG ();
}
void cu_player_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain2 ();
	QCPP_DONEG ();
}
void cu_player_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain3 ();
	QCPP_DONEG ();
}
void cu_player_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain4 ();
	QCPP_DONEG ();
}
void cu_player_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain5 ();
	QCPP_DONEG ();
}
void cu_player_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_pain6 ();
	QCPP_DONEG ();
}
void cu_player_axpain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axpain1 (game::self ());
	QCPP_DONEG ();
}
void cu_player_axpain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axpain2 ();
	QCPP_DONEG ();
}
void cu_player_axpain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axpain3 ();
	QCPP_DONEG ();
}
void cu_player_axpain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axpain4 ();
	QCPP_DONEG ();
}
void cu_player_axpain5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axpain5 ();
	QCPP_DONEG ();
}
void cu_player_axpain6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_axpain6 ();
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
void cu_player_diea1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea1 ();
	QCPP_DONEG ();
}
void cu_player_diea2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea2 ();
	QCPP_DONEG ();
}
void cu_player_diea3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea3 ();
	QCPP_DONEG ();
}
void cu_player_diea4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea4 ();
	QCPP_DONEG ();
}
void cu_player_diea5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea5 ();
	QCPP_DONEG ();
}
void cu_player_diea6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea6 ();
	QCPP_DONEG ();
}
void cu_player_diea7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea7 ();
	QCPP_DONEG ();
}
void cu_player_diea8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea8 ();
	QCPP_DONEG ();
}
void cu_player_diea9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea9 ();
	QCPP_DONEG ();
}
void cu_player_diea10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea10 ();
	QCPP_DONEG ();
}
void cu_player_diea11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diea11 (game::self ());
	QCPP_DONEG ();
}
void cu_player_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb1 ();
	QCPP_DONEG ();
}
void cu_player_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb2 ();
	QCPP_DONEG ();
}
void cu_player_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb3 ();
	QCPP_DONEG ();
}
void cu_player_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb4 ();
	QCPP_DONEG ();
}
void cu_player_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb5 ();
	QCPP_DONEG ();
}
void cu_player_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb6 ();
	QCPP_DONEG ();
}
void cu_player_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb7 ();
	QCPP_DONEG ();
}
void cu_player_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb8 ();
	QCPP_DONEG ();
}
void cu_player_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_dieb9 (game::self ());
	QCPP_DONEG ();
}
void cu_player_diec1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec1 ();
	QCPP_DONEG ();
}
void cu_player_diec2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec2 ();
	QCPP_DONEG ();
}
void cu_player_diec3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec3 ();
	QCPP_DONEG ();
}
void cu_player_diec4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec4 ();
	QCPP_DONEG ();
}
void cu_player_diec5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec5 ();
	QCPP_DONEG ();
}
void cu_player_diec6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec6 ();
	QCPP_DONEG ();
}
void cu_player_diec7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec7 ();
	QCPP_DONEG ();
}
void cu_player_diec8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec8 ();
	QCPP_DONEG ();
}
void cu_player_diec9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec9 ();
	QCPP_DONEG ();
}
void cu_player_diec10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec10 ();
	QCPP_DONEG ();
}
void cu_player_diec11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec11 ();
	QCPP_DONEG ();
}
void cu_player_diec12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec12 ();
	QCPP_DONEG ();
}
void cu_player_diec13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec13 ();
	QCPP_DONEG ();
}
void cu_player_diec14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec14 ();
	QCPP_DONEG ();
}
void cu_player_diec15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diec15 (game::self ());
	QCPP_DONEG ();
}
void cu_player_died1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died1 ();
	QCPP_DONEG ();
}
void cu_player_died2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died2 ();
	QCPP_DONEG ();
}
void cu_player_died3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died3 ();
	QCPP_DONEG ();
}
void cu_player_died4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died4 ();
	QCPP_DONEG ();
}
void cu_player_died5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died5 ();
	QCPP_DONEG ();
}
void cu_player_died6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died6 ();
	QCPP_DONEG ();
}
void cu_player_died7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died7 ();
	QCPP_DONEG ();
}
void cu_player_died8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died8 ();
	QCPP_DONEG ();
}
void cu_player_died9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_died9 (game::self ());
	QCPP_DONEG ();
}
void cu_player_diee1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee1 ();
	QCPP_DONEG ();
}
void cu_player_diee2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee2 ();
	QCPP_DONEG ();
}
void cu_player_diee3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee3 ();
	QCPP_DONEG ();
}
void cu_player_diee4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee4 ();
	QCPP_DONEG ();
}
void cu_player_diee5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee5 ();
	QCPP_DONEG ();
}
void cu_player_diee6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee6 ();
	QCPP_DONEG ();
}
void cu_player_diee7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee7 ();
	QCPP_DONEG ();
}
void cu_player_diee8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee8 ();
	QCPP_DONEG ();
}
void cu_player_diee9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_diee9 (game::self ());
	QCPP_DONEG ();
}
void cu_player_die_ax1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax1 ();
	QCPP_DONEG ();
}
void cu_player_die_ax2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax2 ();
	QCPP_DONEG ();
}
void cu_player_die_ax3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax3 ();
	QCPP_DONEG ();
}
void cu_player_die_ax4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax4 ();
	QCPP_DONEG ();
}
void cu_player_die_ax5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax5 ();
	QCPP_DONEG ();
}
void cu_player_die_ax6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax6 ();
	QCPP_DONEG ();
}
void cu_player_die_ax7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax7 ();
	QCPP_DONEG ();
}
void cu_player_die_ax8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax8 ();
	QCPP_DONEG ();
}
void cu_player_die_ax9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_player_die_ax9 (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
