// orig_mon_hknight.cpp -- the game code of QuakeC's orig_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_hknight.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_hknight.h"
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
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int precache_sound2 = 52;
constexpr int dprint = 22;
constexpr int vtos = 24;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int hknight_shot = 5326;
constexpr int CheckForCharge = 5327;
constexpr int CheckContinueCharge = 5328;
constexpr int hknight_stand1 = 5329;
constexpr int hknight_stand2 = 5330;
constexpr int hknight_stand3 = 5331;
constexpr int hknight_stand4 = 5332;
constexpr int hknight_stand5 = 5333;
constexpr int hknight_stand6 = 5334;
constexpr int hknight_stand7 = 5335;
constexpr int hknight_stand8 = 5336;
constexpr int hknight_stand9 = 5337;
constexpr int hknight_walk1 = 5338;
constexpr int hknight_walk2 = 5339;
constexpr int hknight_walk3 = 5340;
constexpr int hknight_walk4 = 5341;
constexpr int hknight_walk5 = 5342;
constexpr int hknight_walk6 = 5343;
constexpr int hknight_walk7 = 5344;
constexpr int hknight_walk8 = 5345;
constexpr int hknight_walk9 = 5346;
constexpr int hknight_walk10 = 5347;
constexpr int hknight_walk11 = 5348;
constexpr int hknight_walk12 = 5349;
constexpr int hknight_walk13 = 5350;
constexpr int hknight_walk14 = 5351;
constexpr int hknight_walk15 = 5352;
constexpr int hknight_walk16 = 5353;
constexpr int hknight_walk17 = 5354;
constexpr int hknight_walk18 = 5355;
constexpr int hknight_walk19 = 5356;
constexpr int hknight_walk20 = 5357;
constexpr int hknight_run1 = 5358;
constexpr int hknight_run2 = 5359;
constexpr int hknight_run3 = 5360;
constexpr int hknight_run4 = 5361;
constexpr int hknight_run5 = 5362;
constexpr int hknight_run6 = 5363;
constexpr int hknight_run7 = 5364;
constexpr int hknight_run8 = 5365;
constexpr int hknight_pain1 = 5366;
constexpr int hknight_pain2 = 5367;
constexpr int hknight_pain3 = 5368;
constexpr int hknight_pain4 = 5369;
constexpr int hknight_pain5 = 5370;
constexpr int hknight_die1 = 5371;
constexpr int hknight_die2 = 5372;
constexpr int hknight_die3 = 5373;
constexpr int hknight_die4 = 5374;
constexpr int hknight_die5 = 5375;
constexpr int hknight_die6 = 5376;
constexpr int hknight_die7 = 5377;
constexpr int hknight_die8 = 5378;
constexpr int hknight_die9 = 5379;
constexpr int hknight_die10 = 5380;
constexpr int hknight_die11 = 5381;
constexpr int hknight_die12 = 5382;
constexpr int hknight_dieb1 = 5383;
constexpr int hknight_dieb2 = 5384;
constexpr int hknight_dieb3 = 5385;
constexpr int hknight_dieb4 = 5386;
constexpr int hknight_dieb5 = 5387;
constexpr int hknight_dieb6 = 5388;
constexpr int hknight_dieb7 = 5389;
constexpr int hknight_dieb8 = 5390;
constexpr int hknight_dieb9 = 5391;
constexpr int hknight_die = 5392;
constexpr int hknight_magica1 = 5393;
constexpr int hknight_magica2 = 5394;
constexpr int hknight_magica3 = 5395;
constexpr int hknight_magica4 = 5396;
constexpr int hknight_magica5 = 5397;
constexpr int hknight_magica6 = 5398;
constexpr int hknight_magica7 = 5399;
constexpr int hknight_magica8 = 5400;
constexpr int hknight_magica9 = 5401;
constexpr int hknight_magica10 = 5402;
constexpr int hknight_magica11 = 5403;
constexpr int hknight_magica12 = 5404;
constexpr int hknight_magica13 = 5405;
constexpr int hknight_magica14 = 5406;
constexpr int hknight_magicb1 = 5407;
constexpr int hknight_magicb2 = 5408;
constexpr int hknight_magicb3 = 5409;
constexpr int hknight_magicb4 = 5410;
constexpr int hknight_magicb5 = 5411;
constexpr int hknight_magicb6 = 5412;
constexpr int hknight_magicb7 = 5413;
constexpr int hknight_magicb8 = 5414;
constexpr int hknight_magicb9 = 5415;
constexpr int hknight_magicb10 = 5416;
constexpr int hknight_magicb11 = 5417;
constexpr int hknight_magicb12 = 5418;
constexpr int hknight_magicb13 = 5419;
constexpr int hknight_magicc1 = 5420;
constexpr int hknight_magicc2 = 5421;
constexpr int hknight_magicc3 = 5422;
constexpr int hknight_magicc4 = 5423;
constexpr int hknight_magicc5 = 5424;
constexpr int hknight_magicc6 = 5425;
constexpr int hknight_magicc7 = 5426;
constexpr int hknight_magicc8 = 5427;
constexpr int hknight_magicc9 = 5428;
constexpr int hknight_magicc10 = 5429;
constexpr int hknight_magicc11 = 5430;
constexpr int hknight_char_a1 = 5431;
constexpr int hknight_char_a2 = 5432;
constexpr int hknight_char_a3 = 5433;
constexpr int hknight_char_a4 = 5434;
constexpr int hknight_char_a5 = 5435;
constexpr int hknight_char_a6 = 5436;
constexpr int hknight_char_a7 = 5437;
constexpr int hknight_char_a8 = 5438;
constexpr int hknight_char_a9 = 5439;
constexpr int hknight_char_a10 = 5440;
constexpr int hknight_char_a11 = 5441;
constexpr int hknight_char_a12 = 5442;
constexpr int hknight_char_a13 = 5443;
constexpr int hknight_char_a14 = 5444;
constexpr int hknight_char_a15 = 5445;
constexpr int hknight_char_a16 = 5446;
constexpr int hknight_char_b1 = 5447;
constexpr int hknight_char_b2 = 5448;
constexpr int hknight_char_b3 = 5449;
constexpr int hknight_char_b4 = 5450;
constexpr int hknight_char_b5 = 5451;
constexpr int hknight_char_b6 = 5452;
constexpr int hknight_slice1 = 5453;
constexpr int hknight_slice2 = 5454;
constexpr int hknight_slice3 = 5455;
constexpr int hknight_slice4 = 5456;
constexpr int hknight_slice5 = 5457;
constexpr int hknight_slice6 = 5458;
constexpr int hknight_slice7 = 5459;
constexpr int hknight_slice8 = 5460;
constexpr int hknight_slice9 = 5461;
constexpr int hknight_slice10 = 5462;
constexpr int hknight_smash1 = 5463;
constexpr int hknight_smash2 = 5464;
constexpr int hknight_smash3 = 5465;
constexpr int hknight_smash4 = 5466;
constexpr int hknight_smash5 = 5467;
constexpr int hknight_smash6 = 5468;
constexpr int hknight_smash7 = 5469;
constexpr int hknight_smash8 = 5470;
constexpr int hknight_smash9 = 5471;
constexpr int hknight_smash10 = 5472;
constexpr int hknight_smash11 = 5473;
constexpr int hknight_watk1 = 5474;
constexpr int hknight_watk2 = 5475;
constexpr int hknight_watk3 = 5476;
constexpr int hknight_watk4 = 5477;
constexpr int hknight_watk5 = 5478;
constexpr int hknight_watk6 = 5479;
constexpr int hknight_watk7 = 5480;
constexpr int hknight_watk8 = 5481;
constexpr int hknight_watk9 = 5482;
constexpr int hknight_watk10 = 5483;
constexpr int hknight_watk11 = 5484;
constexpr int hknight_watk12 = 5485;
constexpr int hknight_watk13 = 5486;
constexpr int hknight_watk14 = 5487;
constexpr int hknight_watk15 = 5488;
constexpr int hknight_watk16 = 5489;
constexpr int hknight_watk17 = 5490;
constexpr int hknight_watk18 = 5491;
constexpr int hknight_watk19 = 5492;
constexpr int hknight_watk20 = 5493;
constexpr int hknight_watk21 = 5494;
constexpr int hknight_watk22 = 5495;
constexpr int hk_idle_sound = 5496;
constexpr int hknight_pain = 5497;
constexpr int hknight_melee = 5498;
constexpr int hknight_pause = 5499;
constexpr int hknight_pause1 = 5500;
constexpr int monster_hell_knight = 5501;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_hknight.qc:61
void hknight_shot (float offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_shot, 2);
	const Ent self = game::self ();
	float t2, t3;
	int newmis;
	glm::vec3 offang, org, vec, ternary, ternary_77513, v0;
	// offang = vectoangles (VR_AI_Origin(self.enemy) - (vr_hk_shot_from ? vr_hk_shot_org : self.origin));
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	v0 = QV(OFS_RETURN);
	if (G->vr_hk_shot_from != 0.0f)
	{
		ternary = G->vr_hk_shot_org;
	}
	else
	{
		ternary = self->origin;
	}
	offang = QBUILTINV(qb::vectoangles, v0 - ternary);
	// offang_y = offang_y + offset * 6;
	offang.y = offang.y + (offset * 6.0f);
	// makevectors(offang);
	QBUILTIN(qb::makevectors, offang);
	// org = vr_hk_shot_from ? vr_hk_shot_org : self.origin + self.mins + self.size*0.5 + v_forward * 20;
	if (G->vr_hk_shot_from != 0.0f)
	{
		ternary_77513 = G->vr_hk_shot_org;
	}
	else
	{
		v0 = self->origin + self->mins;
		v0 = v0 + (self->size * 0.5f);
		ternary_77513 = v0 + (G->v_forward * 20.0f);
	}
	org = ternary_77513;
	// if(!VR_AI_ShotReady(org)) { return; }
	t2 = qc::VR_AI_ShotReady(org);
	if (!QI(t2))
	{
		return;
	}
	// vec = normalize(v_forward);
	vec = qbi::normalize(G->v_forward);
	// vec_z = 0 - vec_z + (random() - 0.5)*0.1;
	t2 = 0.0f - vec.z;
	t3 = qbi::random() - 0.5f;
	vec.z = t2 + (t3 * 0.100000001f);
	// vec = VR_AimCone_Bend(vec, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend(vec, G->VR_ATT_DAGGER_);
	// newmis = launch_spike (org, vec);
	newmis = qc::launch_spike(org, vec);
	// newmis.classname = "knightspike";
	Ent (newmis).set (&qfields::classname, game::Str (QSTR(55222, "knightspike")));
	// setmodel(newmis, "progs/k_spike.mdl");
	QBUILTIN(qb::setmodel, newmis, QSTR(55560, "progs/k_spike.mdl"));
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// newmis.velocity = vec * AD_MonsterSpeed(MG3_HknightSpikeSpeed(), AD_PROJ_HKNIGHT); // QVR: 300; Dawn of the Machine's Bloody Nightmare 500; AD support: AD's for
	F(OFS_PARM0) = qc::MG3_HknightSpikeSpeed();
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(357228, 2, qct::AD_MonsterSpeed);
	Ent (newmis).set (&qfields::velocity, vec * F(OFS_RETURN));
	// sound(self, CHAN_WEAPON, "hknight/attack1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// };
}

// orig_mon_hknight.qc:88
void CheckForCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckForCharge, 1);
	const Ent self = game::self ();
	float t0;
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return;
		return;
	}
	// if(self.vr_ai_gate > 0)
	if (self->vr_ai_gate > 0.0f)
	{
		// return;        // seen only through a teleporter: a charge would run the long way to it
		return;
	}
	// if(time < self.attack_finished)
	if (G->time < self->attack_finished)
	{
		// return;
		return;
	}
	// if(self.vr_ag)
	if (self->vr_ag != 0.0f)
	{
		// return;        // VR: an armed one's melee is its layer's (vr_agdknight)
		return;
	}
	// if(fabs(self.origin_z - self.enemy.origin_z) > 20)
	t0 = qbi::fabs(self->origin.z - E(self->enemy)->origin.z) > 20.0f;
	if (QI(t0))
	{
		// return;        // too much height change
		return;
	}
	// if(vlen(self.origin - self.enemy.origin) < 80)
	t0 = qbi::vlen(self->origin - E(self->enemy)->origin) < 80.0f;
	if (QI(t0))
	{
		// return;        // use regular attack
		return;
	}
	// SUB_AttackFinished (2);
	qc::SUB_AttackFinished(2.0f);
	// hknight_char_a1();
	qc::hknight_char_a1();
	// };
}

// orig_mon_hknight.qc:110
void CheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckContinueCharge, 3);
	float t0;
	// if(time > self.attack_finished)
	if (G->time > E(G->self)->attack_finished)
	{
		// SUB_AttackFinished (3);
		qc::SUB_AttackFinished(3.0f);
		// hknight_run1();
		qc::hknight_run1();
		// return;        // done charging
		return;
	}
	// if(random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried(G->self.ofs (), G->TRUE_, QSTR(54237, "knight/sword2.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), G->TRUE_, QSTR(54513, "knight/sword1.wav"), 1.0f, G->TRUE_);
	// };
}

// orig_mon_hknight.qc:125
void hknight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand1, 2);
	// void()    hknight_stand1    =[    $stand1,    hknight_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->hknight_stand2);
	QCPP_CALL(357298, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:126
void hknight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand2, 2);
	// void()    hknight_stand2    =[    $stand2,    hknight_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->hknight_stand3);
	QCPP_CALL(357301, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:127
void hknight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand3, 2);
	// void()    hknight_stand3    =[    $stand3,    hknight_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->hknight_stand4);
	QCPP_CALL(357304, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:128
void hknight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand4, 2);
	// void()    hknight_stand4    =[    $stand4,    hknight_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->hknight_stand5);
	QCPP_CALL(357307, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:129
void hknight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand5, 2);
	// void()    hknight_stand5    =[    $stand5,    hknight_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->hknight_stand6);
	QCPP_CALL(357310, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:130
void hknight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand6, 2);
	// void()    hknight_stand6    =[    $stand6,    hknight_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->hknight_stand7);
	QCPP_CALL(357313, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:131
void hknight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand7, 2);
	// void()    hknight_stand7    =[    $stand7,    hknight_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->hknight_stand8);
	QCPP_CALL(357316, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:132
void hknight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand8, 2);
	// void()    hknight_stand8    =[    $stand8,    hknight_stand9    ] {ai_stand();};
	QCPP_STATE(7.0f, G->hknight_stand9);
	QCPP_CALL(357319, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:133
void hknight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_stand9, 2);
	// void()    hknight_stand9    =[    $stand9,    hknight_stand1    ] {ai_stand();};
	QCPP_STATE(8.0f, G->hknight_stand1);
	QCPP_CALL(357322, 0, qct::ai_stand);
}

// orig_mon_hknight.qc:137
void hknight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk1, 2);
	// void()    hknight_walk1    =[    $walk1,        hknight_walk2    ] {
	QCPP_STATE(9.0f, G->hknight_walk2);
	// hk_idle_sound();
	QCPP_CALL(357325, 0, qct::hk_idle_sound);
	// ai_walk(2);};
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357327, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:140
void hknight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk2, 3);
	// void()    hknight_walk2    =[    $walk2,        hknight_walk3    ] {ai_walk(5);};
	QCPP_STATE(10.0f, G->hknight_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(357331, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:141
void hknight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk3, 3);
	// void()    hknight_walk3    =[    $walk3,        hknight_walk4    ] {ai_walk(5);};
	QCPP_STATE(11.0f, G->hknight_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(357335, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:142
void hknight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk4, 3);
	// void()    hknight_walk4    =[    $walk4,        hknight_walk5    ] {ai_walk(4);};
	QCPP_STATE(12.0f, G->hknight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357339, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:143
void hknight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk5, 3);
	// void()    hknight_walk5    =[    $walk5,        hknight_walk6    ] {ai_walk(4);};
	QCPP_STATE(13.0f, G->hknight_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357343, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:144
void hknight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk6, 3);
	// void()    hknight_walk6    =[    $walk6,        hknight_walk7    ] {ai_walk(2);};
	QCPP_STATE(14.0f, G->hknight_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357347, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:145
void hknight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk7, 3);
	// void()    hknight_walk7    =[    $walk7,        hknight_walk8    ] {ai_walk(2);};
	QCPP_STATE(15.0f, G->hknight_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357351, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:146
void hknight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk8, 3);
	// void()    hknight_walk8    =[    $walk8,        hknight_walk9    ] {ai_walk(3);};
	QCPP_STATE(16.0f, G->hknight_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357355, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:147
void hknight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk9, 3);
	// void()    hknight_walk9    =[    $walk9,        hknight_walk10    ] {ai_walk(3);};
	QCPP_STATE(17.0f, G->hknight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357359, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:148
void hknight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk10, 3);
	// void()    hknight_walk10    =[    $walk10,    hknight_walk11    ] {ai_walk(4);};
	QCPP_STATE(18.0f, G->hknight_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357363, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:149
void hknight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk11, 3);
	// void()    hknight_walk11    =[    $walk11,    hknight_walk12    ] {ai_walk(3);};
	QCPP_STATE(19.0f, G->hknight_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357367, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:150
void hknight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk12, 3);
	// void()    hknight_walk12    =[    $walk12,    hknight_walk13    ] {ai_walk(4);};
	QCPP_STATE(20.0f, G->hknight_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357371, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:151
void hknight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk13, 3);
	// void()    hknight_walk13    =[    $walk13,    hknight_walk14    ] {ai_walk(6);};
	QCPP_STATE(21.0f, G->hknight_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357375, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:152
void hknight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk14, 3);
	// void()    hknight_walk14    =[    $walk14,    hknight_walk15    ] {ai_walk(2);};
	QCPP_STATE(22.0f, G->hknight_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357379, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:153
void hknight_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk15, 3);
	// void()    hknight_walk15    =[    $walk15,    hknight_walk16    ] {ai_walk(2);};
	QCPP_STATE(23.0f, G->hknight_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357383, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:154
void hknight_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk16, 3);
	// void()    hknight_walk16    =[    $walk16,    hknight_walk17    ] {ai_walk(4);};
	QCPP_STATE(24.0f, G->hknight_walk17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357387, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:155
void hknight_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk17, 3);
	// void()    hknight_walk17    =[    $walk17,    hknight_walk18    ] {ai_walk(3);};
	QCPP_STATE(25.0f, G->hknight_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357391, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:156
void hknight_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk18, 3);
	// void()    hknight_walk18    =[    $walk18,    hknight_walk19    ] {ai_walk(3);};
	QCPP_STATE(26.0f, G->hknight_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357395, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:157
void hknight_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk19, 3);
	// void()    hknight_walk19    =[    $walk19,    hknight_walk20    ] {ai_walk(3);};
	QCPP_STATE(27.0f, G->hknight_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357399, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:158
void hknight_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_walk20, 3);
	// void()    hknight_walk20    =[    $walk20,    hknight_walk1    ] {ai_walk(2);};
	QCPP_STATE(28.0f, G->hknight_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357403, 1, qct::ai_walk);
}

// orig_mon_hknight.qc:162
void hknight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run1, 4);
	// void()    hknight_run1    =[    $run1,        hknight_run2    ] {
	QCPP_STATE(29.0f, G->hknight_run2);
	// if(self.vr_ag) { self.th_run(); return; } // VR: an armed one's run is its layer's (after its spell, its pains: vr_agdknight)
	if (E(G->self)->vr_ag != 0.0f)
	{
		QCALLD(E(G->self)->th_run);
		return;
	}
	// hk_idle_sound();
	qc::hk_idle_sound();
	// ai_run (20); CheckForCharge(); };
	qc::ai_run(20.0f);
	qc::CheckForCharge();
}

// orig_mon_hknight.qc:166
void hknight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run2, 3);
	// void()    hknight_run2    =[    $run2,        hknight_run3    ] {ai_run(25);};
	QCPP_STATE(30.0f, G->hknight_run3);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(357419, 1, qct::ai_run);
}

// orig_mon_hknight.qc:167
void hknight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run3, 3);
	// void()    hknight_run3    =[    $run3,        hknight_run4    ] {ai_run(18);};
	QCPP_STATE(31.0f, G->hknight_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(357423, 1, qct::ai_run);
}

// orig_mon_hknight.qc:168
void hknight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run4, 3);
	// void()    hknight_run4    =[    $run4,        hknight_run5    ] {ai_run(16);};
	QCPP_STATE(32.0f, G->hknight_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(357427, 1, qct::ai_run);
}

// orig_mon_hknight.qc:169
void hknight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run5, 3);
	// void()    hknight_run5    =[    $run5,        hknight_run6    ] {ai_run(14);};
	QCPP_STATE(33.0f, G->hknight_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(357431, 1, qct::ai_run);
}

// orig_mon_hknight.qc:170
void hknight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run6, 3);
	// void()    hknight_run6    =[    $run6,        hknight_run7    ] {ai_run(25);};
	QCPP_STATE(34.0f, G->hknight_run7);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(357435, 1, qct::ai_run);
}

// orig_mon_hknight.qc:171
void hknight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run7, 3);
	// void()    hknight_run7    =[    $run7,        hknight_run8    ] {ai_run(21);};
	QCPP_STATE(35.0f, G->hknight_run8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(357439, 1, qct::ai_run);
}

// orig_mon_hknight.qc:172
void hknight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_run8, 3);
	// void()    hknight_run8    =[    $run8,        hknight_run1    ] {ai_run(13);};
	QCPP_STATE(36.0f, G->hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(357443, 1, qct::ai_run);
}

// orig_mon_hknight.qc:176
void hknight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain1, 2);
	const Ent self = game::self ();
	// void()    hknight_pain1    =[    $pain1,        hknight_pain2    ]
	QCPP_STATE(37.0f, G->hknight_pain2);
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "hknight/pain1.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61968, "statue/pain.wav"), QSTR(55563, "hknight/pain1.wav"));
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// };
		return;
	}
	// sound(self, CHAN_VOICE, "hknight/pain1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55563, "hknight/pain1.wav"), 1.0f, G->TRUE_);
	// };
}

// orig_mon_hknight.qc:183
void hknight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain2, 2);
	// void()    hknight_pain2    =[    $pain2,        hknight_pain3    ] {};
	QCPP_STATE(38.0f, G->hknight_pain3);
}

// orig_mon_hknight.qc:184
void hknight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain3, 2);
	// void()    hknight_pain3    =[    $pain3,        hknight_pain4    ] {};
	QCPP_STATE(39.0f, G->hknight_pain4);
}

// orig_mon_hknight.qc:185
void hknight_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain4, 2);
	// void()    hknight_pain4    =[    $pain4,        hknight_pain5    ] {};
	QCPP_STATE(40.0f, G->hknight_pain5);
}

// orig_mon_hknight.qc:186
void hknight_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain5, 2);
	// void()    hknight_pain5    =[    $pain5,        hknight_run1    ] {};
	QCPP_STATE(41.0f, G->hknight_run1);
}

// orig_mon_hknight.qc:190
void hknight_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die1, 3);
	// void()    hknight_die1    =[    $death1,    hknight_die2    ] {ai_forward(10);};
	QCPP_STATE(42.0f, G->hknight_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(357480, 1, qct::ai_forward);
}

// orig_mon_hknight.qc:191
void hknight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die2, 3);
	// void()    hknight_die2    =[    $death2,    hknight_die3    ] {ai_forward(8);};
	QCPP_STATE(43.0f, G->hknight_die3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(357484, 1, qct::ai_forward);
}

// orig_mon_hknight.qc:192
void hknight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die3, 5);
	const Ent self = game::self ();
	// void()    hknight_die3    =[    $death3,    hknight_die4    ]
	QCPP_STATE(44.0f, G->hknight_die4);
	// {self.solid = SOLID_NOT; ai_forward(7);};
	self.set (&qfields::solid, 0.0f);
	qc::ai_forward(7.0f);
}

// orig_mon_hknight.qc:194
void hknight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die4, 2);
	// void()    hknight_die4    =[    $death4,    hknight_die5    ] {};
	QCPP_STATE(45.0f, G->hknight_die5);
}

// orig_mon_hknight.qc:195
void hknight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die5, 2);
	// void()    hknight_die5    =[    $death5,    hknight_die6    ] {};
	QCPP_STATE(46.0f, G->hknight_die6);
}

// orig_mon_hknight.qc:196
void hknight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die6, 2);
	// void()    hknight_die6    =[    $death6,    hknight_die7    ] {};
	QCPP_STATE(47.0f, G->hknight_die7);
}

// orig_mon_hknight.qc:197
void hknight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die7, 2);
	// void()    hknight_die7    =[    $death7,    hknight_die8    ] {};
	QCPP_STATE(48.0f, G->hknight_die8);
}

// orig_mon_hknight.qc:198
void hknight_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die8, 3);
	// void()    hknight_die8    =[    $death8,    hknight_die9    ] {ai_forward(10);};
	QCPP_STATE(49.0f, G->hknight_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(357502, 1, qct::ai_forward);
}

// orig_mon_hknight.qc:199
void hknight_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die9, 3);
	// void()    hknight_die9    =[    $death9,    hknight_die10    ] {ai_forward(11);};
	QCPP_STATE(50.0f, G->hknight_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(357506, 1, qct::ai_forward);
}

// orig_mon_hknight.qc:200
void hknight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die10, 2);
	// void()    hknight_die10    =[    $death10,    hknight_die11    ] {};
	QCPP_STATE(51.0f, G->hknight_die11);
}

// orig_mon_hknight.qc:201
void hknight_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die11, 2);
	// void()    hknight_die11    =[    $death11,    hknight_die12    ] {};
	QCPP_STATE(52.0f, G->hknight_die12);
}

// orig_mon_hknight.qc:202
void hknight_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die12, 2);
	// void()    hknight_die12    =[    $death12,    hknight_die12    ] {monster_check_remove_corpse();};
	QCPP_STATE(53.0f, G->hknight_die12);
	QCPP_CALL(357513, 0, qct::monster_check_remove_corpse);
}

// orig_mon_hknight.qc:204
void hknight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb1, 2);
	// void()    hknight_dieb1    =[    $deathb1,    hknight_dieb2    ] {};
	QCPP_STATE(54.0f, G->hknight_dieb2);
}

// orig_mon_hknight.qc:205
void hknight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb2, 2);
	// void()    hknight_dieb2    =[    $deathb2,    hknight_dieb3    ] {};
	QCPP_STATE(55.0f, G->hknight_dieb3);
}

// orig_mon_hknight.qc:206
void hknight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb3, 4);
	const Ent self = game::self ();
	// void()    hknight_dieb3    =[    $deathb3,    hknight_dieb4    ]
	QCPP_STATE(56.0f, G->hknight_dieb4);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// orig_mon_hknight.qc:208
void hknight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb4, 2);
	// void()    hknight_dieb4    =[    $deathb4,    hknight_dieb5    ] {};
	QCPP_STATE(57.0f, G->hknight_dieb5);
}

// orig_mon_hknight.qc:209
void hknight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb5, 2);
	// void()    hknight_dieb5    =[    $deathb5,    hknight_dieb6    ] {};
	QCPP_STATE(58.0f, G->hknight_dieb6);
}

// orig_mon_hknight.qc:210
void hknight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb6, 2);
	// void()    hknight_dieb6    =[    $deathb6,    hknight_dieb7    ] {};
	QCPP_STATE(59.0f, G->hknight_dieb7);
}

// orig_mon_hknight.qc:211
void hknight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb7, 2);
	// void()    hknight_dieb7    =[    $deathb7,    hknight_dieb8    ] {};
	QCPP_STATE(60.0f, G->hknight_dieb8);
}

// orig_mon_hknight.qc:212
void hknight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb8, 2);
	// void()    hknight_dieb8    =[    $deathb8,    hknight_dieb9    ] {};
	QCPP_STATE(61.0f, G->hknight_dieb9);
}

// orig_mon_hknight.qc:213
void hknight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_dieb9, 2);
	// void()    hknight_dieb9    =[    $deathb9,    hknight_dieb9    ] {monster_check_remove_corpse();};
	QCPP_STATE(62.0f, G->hknight_dieb9);
	QCPP_CALL(357534, 0, qct::monster_check_remove_corpse);
}

// orig_mon_hknight.qc:216
void hknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die, 1);
	const Ent self = game::self ();
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t2 = F(86275); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AG_Dying() && !(!VR_OtherFlags() && (self.spawnflags & 2)))
	t0 = !qc::VR_AG_Dying();
	if (QI(t0))
	{
		t1 = !qc::VR_OtherFlags();
		if (QI(t1))
		{
			t2 = (float)((int)self->spawnflags & (int)2.0f);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// VR_DropKnightSword(TRUE);
		qc::VR_DropKnightSword(G->TRUE_);
	}
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead("progs/h_hellkn.mdl", self.health);
		qc::ThrowHead(QSTR(53710, "progs/h_hellkn.mdl"), self->health);
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)2.0f))
		{
			// ThrowGib(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"), self.health);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(53452, "progs/statgib1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"));
			qc::ThrowGib(QI(F(OFS_RETURN)), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"), self.health);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(53453, "progs/statgib2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"));
			qc::ThrowGib(QI(F(OFS_RETURN)), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"), self.health);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(53454, "progs/statgib3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"));
			qc::ThrowGib(QI(F(OFS_RETURN)), self->health);
			// return;
			return;
		}
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/death.wav", "hknight/death1.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61969, "statue/death.wav"), QSTR(55562, "hknight/death1.wav"));
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "hknight/death1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55562, "hknight/death1.wav"), 1.0f, G->TRUE_);
		// if(random() > 0.5)
	}
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// hknight_die1();
		qc::hknight_die1();
		// };
		return;
	}
	// hknight_dieb1();
	qc::hknight_dieb1();
	// };
}

// orig_mon_hknight.qc:261
void hknight_magica1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica1, 2);
	// void()    hknight_magica1 =[    $magica1,    hknight_magica2    ] {ai_face();};
	QCPP_STATE(79.0f, G->hknight_magica2);
	QCPP_CALL(357629, 0, qct::ai_face);
}

// orig_mon_hknight.qc:262
void hknight_magica2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica2, 2);
	// void()    hknight_magica2 =[    $magica2,    hknight_magica3    ] {ai_face();};
	QCPP_STATE(80.0f, G->hknight_magica3);
	QCPP_CALL(357632, 0, qct::ai_face);
}

// orig_mon_hknight.qc:263
void hknight_magica3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica3, 2);
	// void()    hknight_magica3 =[    $magica3,    hknight_magica4    ] {ai_face();};
	QCPP_STATE(81.0f, G->hknight_magica4);
	QCPP_CALL(357635, 0, qct::ai_face);
}

// orig_mon_hknight.qc:264
void hknight_magica4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica4, 2);
	// void()    hknight_magica4 =[    $magica4,    hknight_magica5    ] {ai_face();};
	QCPP_STATE(82.0f, G->hknight_magica5);
	QCPP_CALL(357638, 0, qct::ai_face);
}

// orig_mon_hknight.qc:265
void hknight_magica5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica5, 2);
	// void()    hknight_magica5 =[    $magica5,    hknight_magica6    ] {ai_face();};
	QCPP_STATE(83.0f, G->hknight_magica6);
	QCPP_CALL(357641, 0, qct::ai_face);
}

// orig_mon_hknight.qc:266
void hknight_magica6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica6, 2);
	// void()    hknight_magica6 =[    $magica6,    hknight_magica7    ] {ai_face();};
	QCPP_STATE(84.0f, G->hknight_magica7);
	QCPP_CALL(357644, 0, qct::ai_face);
}

// orig_mon_hknight.qc:267
void hknight_magica7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica7, 3);
	// void()    hknight_magica7 =[    $magica7,    hknight_magica8    ] {hknight_shot(-2);};
	QCPP_STATE(85.0f, G->hknight_magica8);
	F(OFS_PARM0) = -2.0f;
	QCPP_CALL(357648, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:268
void hknight_magica8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica8, 3);
	// void()    hknight_magica8 =[    $magica8,    hknight_magica9    ] {hknight_shot(-1);};
	QCPP_STATE(86.0f, G->hknight_magica9);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(357652, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:269
void hknight_magica9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica9, 3);
	// void()    hknight_magica9 =[    $magica9,    hknight_magica10] {hknight_shot(0);};
	QCPP_STATE(87.0f, G->hknight_magica10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357656, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:270
void hknight_magica10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica10, 3);
	// void()    hknight_magica10 =[    $magica10,    hknight_magica11] {hknight_shot(1);};
	QCPP_STATE(88.0f, G->hknight_magica11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(357660, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:271
void hknight_magica11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica11, 3);
	// void()    hknight_magica11 =[    $magica11,    hknight_magica12] {hknight_shot(2);};
	QCPP_STATE(89.0f, G->hknight_magica12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357664, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:272
void hknight_magica12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica12, 3);
	// void()    hknight_magica12 =[    $magica12,    hknight_magica13] {hknight_shot(3);};
	QCPP_STATE(90.0f, G->hknight_magica13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357668, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:273
void hknight_magica13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica13, 2);
	// void()    hknight_magica13 =[    $magica13,    hknight_magica14] {ai_face();};
	QCPP_STATE(91.0f, G->hknight_magica14);
	QCPP_CALL(357671, 0, qct::ai_face);
}

// orig_mon_hknight.qc:274
void hknight_magica14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magica14, 2);
	// void()    hknight_magica14 =[    $magica14,    hknight_run1    ] {ai_face();};
	QCPP_STATE(92.0f, G->hknight_run1);
	QCPP_CALL(357674, 0, qct::ai_face);
}

// orig_mon_hknight.qc:278
void hknight_magicb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb1, 2);
	// void()    hknight_magicb1 =[    $magicb1,    hknight_magicb2    ] {ai_face();};
	QCPP_STATE(93.0f, G->hknight_magicb2);
	QCPP_CALL(357677, 0, qct::ai_face);
}

// orig_mon_hknight.qc:279
void hknight_magicb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb2, 2);
	// void()    hknight_magicb2 =[    $magicb2,    hknight_magicb3    ] {ai_face();};
	QCPP_STATE(94.0f, G->hknight_magicb3);
	QCPP_CALL(357680, 0, qct::ai_face);
}

// orig_mon_hknight.qc:280
void hknight_magicb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb3, 2);
	// void()    hknight_magicb3 =[    $magicb3,    hknight_magicb4    ] {ai_face();};
	QCPP_STATE(95.0f, G->hknight_magicb4);
	QCPP_CALL(357683, 0, qct::ai_face);
}

// orig_mon_hknight.qc:281
void hknight_magicb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb4, 2);
	// void()    hknight_magicb4 =[    $magicb4,    hknight_magicb5    ] {ai_face();};
	QCPP_STATE(96.0f, G->hknight_magicb5);
	QCPP_CALL(357686, 0, qct::ai_face);
}

// orig_mon_hknight.qc:282
void hknight_magicb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb5, 2);
	// void()    hknight_magicb5 =[    $magicb5,    hknight_magicb6    ] {ai_face();};
	QCPP_STATE(97.0f, G->hknight_magicb6);
	QCPP_CALL(357689, 0, qct::ai_face);
}

// orig_mon_hknight.qc:283
void hknight_magicb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb6, 2);
	// void()    hknight_magicb6 =[    $magicb6,    hknight_magicb7    ] {ai_face();};
	QCPP_STATE(98.0f, G->hknight_magicb7);
	QCPP_CALL(357692, 0, qct::ai_face);
}

// orig_mon_hknight.qc:284
void hknight_magicb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb7, 3);
	// void()    hknight_magicb7 =[    $magicb7,    hknight_magicb8    ] {hknight_shot(-2);};
	QCPP_STATE(99.0f, G->hknight_magicb8);
	F(OFS_PARM0) = -2.0f;
	QCPP_CALL(357696, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:285
void hknight_magicb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb8, 3);
	// void()    hknight_magicb8 =[    $magicb8,    hknight_magicb9    ] {hknight_shot(-1);};
	QCPP_STATE(100.0f, G->hknight_magicb9);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(357700, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:286
void hknight_magicb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb9, 3);
	// void()    hknight_magicb9 =[    $magicb9,    hknight_magicb10] {hknight_shot(0);};
	QCPP_STATE(101.0f, G->hknight_magicb10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357704, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:287
void hknight_magicb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb10, 3);
	// void()    hknight_magicb10 =[    $magicb10,    hknight_magicb11] {hknight_shot(1);};
	QCPP_STATE(102.0f, G->hknight_magicb11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(357708, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:288
void hknight_magicb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb11, 3);
	// void()    hknight_magicb11 =[    $magicb11,    hknight_magicb12] {hknight_shot(2);};
	QCPP_STATE(103.0f, G->hknight_magicb12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357712, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:289
void hknight_magicb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb12, 3);
	// void()    hknight_magicb12 =[    $magicb12,    hknight_magicb13] {hknight_shot(3);};
	QCPP_STATE(104.0f, G->hknight_magicb13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357716, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:290
void hknight_magicb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicb13, 2);
	// void()    hknight_magicb13 =[    $magicb13,    hknight_run1] {ai_face();};
	QCPP_STATE(105.0f, G->hknight_run1);
	QCPP_CALL(357719, 0, qct::ai_face);
}

// orig_mon_hknight.qc:294
void hknight_magicc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc1, 2);
	// void()    hknight_magicc1 =[    $magicc1,    hknight_magicc2    ] {ai_face();};
	QCPP_STATE(155.0f, G->hknight_magicc2);
	QCPP_CALL(357722, 0, qct::ai_face);
}

// orig_mon_hknight.qc:295
void hknight_magicc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc2, 2);
	// void()    hknight_magicc2 =[    $magicc2,    hknight_magicc3    ] {ai_face();};
	QCPP_STATE(156.0f, G->hknight_magicc3);
	QCPP_CALL(357725, 0, qct::ai_face);
}

// orig_mon_hknight.qc:296
void hknight_magicc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc3, 2);
	// void()    hknight_magicc3 =[    $magicc3,    hknight_magicc4    ] {ai_face();};
	QCPP_STATE(157.0f, G->hknight_magicc4);
	QCPP_CALL(357728, 0, qct::ai_face);
}

// orig_mon_hknight.qc:297
void hknight_magicc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc4, 2);
	// void()    hknight_magicc4 =[    $magicc4,    hknight_magicc5    ] {ai_face();};
	QCPP_STATE(158.0f, G->hknight_magicc5);
	QCPP_CALL(357731, 0, qct::ai_face);
}

// orig_mon_hknight.qc:298
void hknight_magicc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc5, 2);
	// void()    hknight_magicc5 =[    $magicc5,    hknight_magicc6    ] {ai_face();};
	QCPP_STATE(159.0f, G->hknight_magicc6);
	QCPP_CALL(357734, 0, qct::ai_face);
}

// orig_mon_hknight.qc:299
void hknight_magicc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc6, 4);
	bool t0;
	// void()    hknight_magicc6 =[    $magicc6,    hknight_magicc7    ] {
	QCPP_STATE(160.0f, G->hknight_magicc7);
	// if(VR_AimCone_Wait(hknight_magicc6, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->hknight_magicc6.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// hknight_shot(-2);};
	qc::hknight_shot(-2.0f);
}

// orig_mon_hknight.qc:302
void hknight_magicc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc7, 3);
	// void()    hknight_magicc7 =[    $magicc7,    hknight_magicc8    ] {hknight_shot(-1);};
	QCPP_STATE(161.0f, G->hknight_magicc8);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(357748, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:303
void hknight_magicc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc8, 3);
	// void()    hknight_magicc8 =[    $magicc8,    hknight_magicc9    ] {hknight_shot(0);};
	QCPP_STATE(162.0f, G->hknight_magicc9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357752, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:304
void hknight_magicc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc9, 3);
	// void()    hknight_magicc9 =[    $magicc9,    hknight_magicc10] {hknight_shot(1);};
	QCPP_STATE(163.0f, G->hknight_magicc10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(357756, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:305
void hknight_magicc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc10, 3);
	// void()    hknight_magicc10 =[    $magicc10,    hknight_magicc11] {hknight_shot(2);};
	QCPP_STATE(164.0f, G->hknight_magicc11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357760, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:306
void hknight_magicc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_magicc11, 3);
	// void()    hknight_magicc11 =[    $magicc11,    hknight_run1] {hknight_shot(3);};
	QCPP_STATE(165.0f, G->hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357764, 1, qct::hknight_shot);
}

// orig_mon_hknight.qc:310
void hknight_char_a1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a1, 3);
	// void()    hknight_char_a1    =[    $char_a1,    hknight_char_a2    ] {ai_charge(20);};
	QCPP_STATE(63.0f, G->hknight_char_a2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(357768, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:311
void hknight_char_a2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a2, 3);
	// void()    hknight_char_a2    =[    $char_a2,    hknight_char_a3    ] {ai_charge(25);};
	QCPP_STATE(64.0f, G->hknight_char_a3);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(357772, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:312
void hknight_char_a3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a3, 3);
	// void()    hknight_char_a3    =[    $char_a3,    hknight_char_a4    ] {ai_charge(18);};
	QCPP_STATE(65.0f, G->hknight_char_a4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(357776, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:313
void hknight_char_a4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a4, 3);
	// void()    hknight_char_a4    =[    $char_a4,    hknight_char_a5    ] {ai_charge(16);};
	QCPP_STATE(66.0f, G->hknight_char_a5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(357780, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:314
void hknight_char_a5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a5, 3);
	// void()    hknight_char_a5    =[    $char_a5,    hknight_char_a6    ] {ai_charge(14);};
	QCPP_STATE(67.0f, G->hknight_char_a6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(357784, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:315
void hknight_char_a6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a6, 3);
	// void()    hknight_char_a6    =[    $char_a6,    hknight_char_a7    ] {ai_charge(20); ai_melee();};
	QCPP_STATE(68.0f, G->hknight_char_a7);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(357788, 1, qct::ai_charge);
	QCPP_CALL(357789, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:316
void hknight_char_a7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a7, 3);
	// void()    hknight_char_a7    =[    $char_a7,    hknight_char_a8    ] {ai_charge(21); ai_melee();};
	QCPP_STATE(69.0f, G->hknight_char_a8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(357793, 1, qct::ai_charge);
	QCPP_CALL(357794, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:317
void hknight_char_a8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a8, 3);
	// void()    hknight_char_a8    =[    $char_a8,    hknight_char_a9    ] {ai_charge(13); ai_melee();};
	QCPP_STATE(70.0f, G->hknight_char_a9);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(357798, 1, qct::ai_charge);
	QCPP_CALL(357799, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:318
void hknight_char_a9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a9, 3);
	// void()    hknight_char_a9    =[    $char_a9,    hknight_char_a10    ] {ai_charge(20); ai_melee();};
	QCPP_STATE(71.0f, G->hknight_char_a10);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(357803, 1, qct::ai_charge);
	QCPP_CALL(357804, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:319
void hknight_char_a10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a10, 3);
	// void()    hknight_char_a10=[    $char_a10,    hknight_char_a11    ] {ai_charge(20); ai_melee();};
	QCPP_STATE(72.0f, G->hknight_char_a11);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(357808, 1, qct::ai_charge);
	QCPP_CALL(357809, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:320
void hknight_char_a11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a11, 3);
	// void()    hknight_char_a11=[    $char_a11,    hknight_char_a12    ] {ai_charge(18); ai_melee();};
	QCPP_STATE(73.0f, G->hknight_char_a12);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(357813, 1, qct::ai_charge);
	QCPP_CALL(357814, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:321
void hknight_char_a12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a12, 3);
	// void()    hknight_char_a12=[    $char_a12,    hknight_char_a13    ] {ai_charge(16);};
	QCPP_STATE(74.0f, G->hknight_char_a13);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(357818, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:322
void hknight_char_a13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a13, 3);
	// void()    hknight_char_a13=[    $char_a13,    hknight_char_a14    ] {ai_charge(14);};
	QCPP_STATE(75.0f, G->hknight_char_a14);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(357822, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:323
void hknight_char_a14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a14, 3);
	// void()    hknight_char_a14=[    $char_a14,    hknight_char_a15    ] {ai_charge(25);};
	QCPP_STATE(76.0f, G->hknight_char_a15);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(357826, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:324
void hknight_char_a15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a15, 3);
	// void()    hknight_char_a15=[    $char_a15,    hknight_char_a16    ] {ai_charge(21);};
	QCPP_STATE(77.0f, G->hknight_char_a16);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(357830, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:325
void hknight_char_a16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_a16, 3);
	// void()    hknight_char_a16=[    $char_a16,    hknight_run1    ] {ai_charge(13);};
	QCPP_STATE(78.0f, G->hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(357834, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:329
void hknight_char_b1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_b1, 2);
	// void()    hknight_char_b1    =[    $char_b1,    hknight_char_b2    ]
	QCPP_STATE(106.0f, G->hknight_char_b2);
	// {CheckContinueCharge(); ai_charge(23); ai_melee();};
	QCPP_CALL(357837, 0, qct::CheckContinueCharge);
	F(OFS_PARM0) = 23.0f;
	QCPP_CALL(357839, 1, qct::ai_charge);
	QCPP_CALL(357840, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:331
void hknight_char_b2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_b2, 3);
	// void()    hknight_char_b2    =[    $char_b2,    hknight_char_b3    ] {ai_charge(17); ai_melee();};
	QCPP_STATE(107.0f, G->hknight_char_b3);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(357844, 1, qct::ai_charge);
	QCPP_CALL(357845, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:332
void hknight_char_b3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_b3, 3);
	// void()    hknight_char_b3    =[    $char_b3,    hknight_char_b4    ] {ai_charge(12); ai_melee();};
	QCPP_STATE(108.0f, G->hknight_char_b4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(357849, 1, qct::ai_charge);
	QCPP_CALL(357850, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:333
void hknight_char_b4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_b4, 3);
	// void()    hknight_char_b4    =[    $char_b4,    hknight_char_b5    ] {ai_charge(22); ai_melee();};
	QCPP_STATE(109.0f, G->hknight_char_b5);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(357854, 1, qct::ai_charge);
	QCPP_CALL(357855, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:334
void hknight_char_b5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_b5, 3);
	// void()    hknight_char_b5    =[    $char_b5,    hknight_char_b6    ] {ai_charge(18); ai_melee();};
	QCPP_STATE(110.0f, G->hknight_char_b6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(357859, 1, qct::ai_charge);
	QCPP_CALL(357860, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:335
void hknight_char_b6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_char_b6, 3);
	// void()    hknight_char_b6    =[    $char_b6,    hknight_char_b1    ] {ai_charge(8); ai_melee();};
	QCPP_STATE(111.0f, G->hknight_char_b1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(357864, 1, qct::ai_charge);
	QCPP_CALL(357865, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:339
void hknight_slice1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice1, 3);
	// void()    hknight_slice1    =[    $slice1,    hknight_slice2    ] {ai_charge(9);};
	QCPP_STATE(112.0f, G->hknight_slice2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(357869, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:340
void hknight_slice2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice2, 3);
	// void()    hknight_slice2    =[    $slice2,    hknight_slice3    ] {ai_charge(6);};
	QCPP_STATE(113.0f, G->hknight_slice3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357873, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:341
void hknight_slice3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice3, 3);
	// void()    hknight_slice3    =[    $slice3,    hknight_slice4    ] {ai_charge(13);};
	QCPP_STATE(114.0f, G->hknight_slice4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(357877, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:342
void hknight_slice4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice4, 3);
	// void()    hknight_slice4    =[    $slice4,    hknight_slice5    ] {ai_charge(4);};
	QCPP_STATE(115.0f, G->hknight_slice5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357881, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:343
void hknight_slice5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice5, 3);
	// void()    hknight_slice5    =[    $slice5,    hknight_slice6    ] {ai_charge(7); ai_melee();};
	QCPP_STATE(116.0f, G->hknight_slice6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(357885, 1, qct::ai_charge);
	QCPP_CALL(357886, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:344
void hknight_slice6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice6, 3);
	// void()    hknight_slice6    =[    $slice6,    hknight_slice7    ] {ai_charge(15); ai_melee();};
	QCPP_STATE(117.0f, G->hknight_slice7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(357890, 1, qct::ai_charge);
	QCPP_CALL(357891, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:345
void hknight_slice7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice7, 3);
	// void()    hknight_slice7    =[    $slice7,    hknight_slice8    ] {ai_charge(8); ai_melee();};
	QCPP_STATE(118.0f, G->hknight_slice8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(357895, 1, qct::ai_charge);
	QCPP_CALL(357896, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:346
void hknight_slice8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice8, 3);
	// void()    hknight_slice8    =[    $slice8,    hknight_slice9    ] {ai_charge(2); ai_melee();};
	QCPP_STATE(119.0f, G->hknight_slice9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357900, 1, qct::ai_charge);
	QCPP_CALL(357901, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:347
void hknight_slice9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice9, 2);
	// void()    hknight_slice9    =[    $slice9,    hknight_slice10    ] {ai_melee();};
	QCPP_STATE(120.0f, G->hknight_slice10);
	QCPP_CALL(357904, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:348
void hknight_slice10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_slice10, 3);
	// void()    hknight_slice10    =[    $slice10,    hknight_run1    ] {ai_charge(3);};
	QCPP_STATE(121.0f, G->hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357908, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:352
void hknight_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash1, 3);
	// void()    hknight_smash1    =[    $smash1,    hknight_smash2    ] {ai_charge(1);};
	QCPP_STATE(122.0f, G->hknight_smash2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(357912, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:353
void hknight_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash2, 3);
	// void()    hknight_smash2    =[    $smash2,    hknight_smash3    ] {ai_charge(13);};
	QCPP_STATE(123.0f, G->hknight_smash3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(357916, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:354
void hknight_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash3, 3);
	// void()    hknight_smash3    =[    $smash3,    hknight_smash4    ] {ai_charge(9);};
	QCPP_STATE(124.0f, G->hknight_smash4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(357920, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:355
void hknight_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash4, 3);
	// void()    hknight_smash4    =[    $smash4,    hknight_smash5    ] {ai_charge(11);};
	QCPP_STATE(125.0f, G->hknight_smash5);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(357924, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:356
void hknight_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash5, 3);
	// void()    hknight_smash5    =[    $smash5,    hknight_smash6    ] {ai_charge(10); ai_melee();};
	QCPP_STATE(126.0f, G->hknight_smash6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(357928, 1, qct::ai_charge);
	QCPP_CALL(357929, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:357
void hknight_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash6, 3);
	// void()    hknight_smash6    =[    $smash6,    hknight_smash7    ] {ai_charge(7); ai_melee();};
	QCPP_STATE(127.0f, G->hknight_smash7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(357933, 1, qct::ai_charge);
	QCPP_CALL(357934, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:358
void hknight_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash7, 3);
	// void()    hknight_smash7    =[    $smash7,    hknight_smash8    ] {ai_charge(12); ai_melee();};
	QCPP_STATE(128.0f, G->hknight_smash8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(357938, 1, qct::ai_charge);
	QCPP_CALL(357939, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:359
void hknight_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash8, 3);
	// void()    hknight_smash8    =[    $smash8,    hknight_smash9    ] {ai_charge(2); ai_melee();};
	QCPP_STATE(129.0f, G->hknight_smash9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357943, 1, qct::ai_charge);
	QCPP_CALL(357944, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:360
void hknight_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash9, 3);
	// void()    hknight_smash9    =[    $smash9,    hknight_smash10    ] {ai_charge(3); ai_melee();};
	QCPP_STATE(130.0f, G->hknight_smash10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357948, 1, qct::ai_charge);
	QCPP_CALL(357949, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:361
void hknight_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash10, 3);
	// void()    hknight_smash10    =[    $smash10,    hknight_smash11    ] {ai_charge(0);};
	QCPP_STATE(131.0f, G->hknight_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357953, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:362
void hknight_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_smash11, 3);
	// void()    hknight_smash11    =[    $smash11,    hknight_run1    ] {ai_charge(0);};
	QCPP_STATE(132.0f, G->hknight_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357957, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:366
void hknight_watk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk1, 3);
	// void()    hknight_watk1    =[    $w_attack1,    hknight_watk2    ] {ai_charge(2);};
	QCPP_STATE(133.0f, G->hknight_watk2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357961, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:367
void hknight_watk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk2, 3);
	// void()    hknight_watk2    =[    $w_attack2,    hknight_watk3    ] {ai_charge(0);};
	QCPP_STATE(134.0f, G->hknight_watk3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357965, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:368
void hknight_watk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk3, 3);
	// void()    hknight_watk3    =[    $w_attack3,    hknight_watk4    ] {ai_charge(0);};
	QCPP_STATE(135.0f, G->hknight_watk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(357969, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:369
void hknight_watk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk4, 2);
	// void()    hknight_watk4    =[    $w_attack4,    hknight_watk5    ] {ai_melee();};
	QCPP_STATE(136.0f, G->hknight_watk5);
	QCPP_CALL(357972, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:370
void hknight_watk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk5, 2);
	// void()    hknight_watk5    =[    $w_attack5,    hknight_watk6    ] {ai_melee();};
	QCPP_STATE(137.0f, G->hknight_watk6);
	QCPP_CALL(357975, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:371
void hknight_watk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk6, 2);
	// void()    hknight_watk6    =[    $w_attack6,    hknight_watk7    ] {ai_melee();};
	QCPP_STATE(138.0f, G->hknight_watk7);
	QCPP_CALL(357978, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:372
void hknight_watk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk7, 3);
	// void()    hknight_watk7    =[    $w_attack7,    hknight_watk8    ] {ai_charge(1);};
	QCPP_STATE(139.0f, G->hknight_watk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(357982, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:373
void hknight_watk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk8, 3);
	// void()    hknight_watk8    =[    $w_attack8,    hknight_watk9    ] {ai_charge(4);};
	QCPP_STATE(140.0f, G->hknight_watk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(357986, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:374
void hknight_watk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk9, 3);
	// void()    hknight_watk9    =[    $w_attack9,    hknight_watk10    ] {ai_charge(5);};
	QCPP_STATE(141.0f, G->hknight_watk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(357990, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:375
void hknight_watk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk10, 3);
	// void()    hknight_watk10    =[    $w_attack10,    hknight_watk11    ] {ai_charge(3); ai_melee();};
	QCPP_STATE(142.0f, G->hknight_watk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(357994, 1, qct::ai_charge);
	QCPP_CALL(357995, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:376
void hknight_watk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk11, 3);
	// void()    hknight_watk11    =[    $w_attack11,    hknight_watk12    ] {ai_charge(2); ai_melee();};
	QCPP_STATE(143.0f, G->hknight_watk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(357999, 1, qct::ai_charge);
	QCPP_CALL(358000, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:377
void hknight_watk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk12, 3);
	// void()    hknight_watk12    =[    $w_attack12,    hknight_watk13    ] {ai_charge(2); ai_melee();};
	QCPP_STATE(144.0f, G->hknight_watk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(358004, 1, qct::ai_charge);
	QCPP_CALL(358005, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:378
void hknight_watk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk13, 3);
	// void()    hknight_watk13    =[    $w_attack13,    hknight_watk14    ] {ai_charge(0);};
	QCPP_STATE(145.0f, G->hknight_watk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358009, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:379
void hknight_watk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk14, 3);
	// void()    hknight_watk14    =[    $w_attack14,    hknight_watk15    ] {ai_charge(0);};
	QCPP_STATE(146.0f, G->hknight_watk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358013, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:380
void hknight_watk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk15, 3);
	// void()    hknight_watk15    =[    $w_attack15,    hknight_watk16    ] {ai_charge(0);};
	QCPP_STATE(147.0f, G->hknight_watk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358017, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:381
void hknight_watk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk16, 3);
	// void()    hknight_watk16    =[    $w_attack16,    hknight_watk17    ] {ai_charge(1);};
	QCPP_STATE(148.0f, G->hknight_watk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(358021, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:382
void hknight_watk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk17, 3);
	// void()    hknight_watk17    =[    $w_attack17,    hknight_watk18    ] {ai_charge(1); ai_melee();};
	QCPP_STATE(149.0f, G->hknight_watk18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(358025, 1, qct::ai_charge);
	QCPP_CALL(358026, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:383
void hknight_watk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk18, 3);
	// void()    hknight_watk18    =[    $w_attack18,    hknight_watk19    ] {ai_charge(3); ai_melee();};
	QCPP_STATE(150.0f, G->hknight_watk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358030, 1, qct::ai_charge);
	QCPP_CALL(358031, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:384
void hknight_watk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk19, 3);
	// void()    hknight_watk19    =[    $w_attack19,    hknight_watk20    ] {ai_charge(4); ai_melee();};
	QCPP_STATE(151.0f, G->hknight_watk20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358035, 1, qct::ai_charge);
	QCPP_CALL(358036, 0, qct::ai_melee);
}

// orig_mon_hknight.qc:385
void hknight_watk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk20, 3);
	// void()    hknight_watk20    =[    $w_attack20,    hknight_watk21    ] {ai_charge(6);};
	QCPP_STATE(152.0f, G->hknight_watk21);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(358040, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:386
void hknight_watk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk21, 3);
	// void()    hknight_watk21    =[    $w_attack21,    hknight_watk22    ] {ai_charge(7);};
	QCPP_STATE(153.0f, G->hknight_watk22);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(358044, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:387
void hknight_watk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_watk22, 3);
	// void()    hknight_watk22    =[    $w_attack22,    hknight_run1    ] {ai_charge(3);};
	QCPP_STATE(154.0f, G->hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358048, 1, qct::ai_charge);
}

// orig_mon_hknight.qc:392
void hk_idle_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hk_idle_sound, 1);
	const Ent self = game::self ();
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)2.0f))
		{
			// sound(self, CHAN_VOICE, VR_StatueFile("statue/idle.wav", "hknight/idle.wav"), 1, ATTN_IDLE);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61984, "statue/idle.wav"), QSTR(55566, "hknight/idle.wav"));
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->VR_ATT_DAGGER_);
			// };
			return;
		}
		// sound(self, CHAN_VOICE, "hknight/idle.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55566, "hknight/idle.wav"), 1.0f, G->TRUE_);
	}
	// };
}

// orig_mon_hknight.qc:403
void hknight_pain (int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain, 3);
	const Ent self = game::self ();
	float t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "hknight/pain1.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61968, "statue/pain.wav"), QSTR(55563, "hknight/pain1.wav"));
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "hknight/pain1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55563, "hknight/pain1.wav"), 1.0f, G->TRUE_);
		// if(time - self.pain_finished > 5)
	}
	if ((G->time - self->pain_finished) > 5.0f)
	{
		// hknight_pain1();
		qc::hknight_pain1();
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// return;
		return;
	}
	// if((random()*30 > damage))
	t0 = qbi::random() * 30.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// hknight_pain1();
	qc::hknight_pain1();
	// };
}

// orig_mon_hknight.qc:429
void hknight_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_melee, 7);
	// hknight_type = hknight_type + 1;
	G->hknight_type = G->hknight_type + 1.0f;
	// sound(self, CHAN_WEAPON, "hknight/slash1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55565, "hknight/slash1.wav"), 1.0f, G->TRUE_);
	// if(hknight_type == 1)
	if (G->hknight_type == 1.0f)
	{
		// hknight_slice1();
		qc::hknight_slice1();
		// };
		return;
	}
	// else if(hknight_type == 2)
	if (G->hknight_type == 2.0f)
	{
		// hknight_smash1();
		qc::hknight_smash1();
		// };
		return;
	}
	// else if(hknight_type == 3)
	if (G->hknight_type == 3.0f)
	{
		// hknight_watk1();
		qc::hknight_watk1();
		// hknight_type = 0;
		G->hknight_type = 0.0f;
	}
	// };
}

// orig_mon_hknight.qc:445
void hknight_pause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pause, 3);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, VR_StatueFile("statue/see.wav", "hknight/sight1.wav"), 1, ATTN_NORM);
	I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61985, "statue/see.wav"), QSTR(53639, "hknight/sight1.wav"));
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.th_stand = hknight_stand1;
	self.set (&qfields::th_stand, G->hknight_stand1);
	// self.th_walk = hknight_walk1;
	self.set (&qfields::th_walk, G->hknight_walk1);
	// self.th_run = hknight_run1;
	self.set (&qfields::th_run, G->hknight_run1);
	// self.th_melee = hknight_melee;
	self.set (&qfields::th_melee, G->hknight_melee);
	// self.th_missile = hknight_magicc1;
	self.set (&qfields::th_missile, G->hknight_magicc1);
	// self.th_pain = hknight_pain;
	self.set (&qfields::th_pain, G->hknight_pain);
	// self.th_die = hknight_die;
	self.set (&qfields::th_die, G->hknight_die);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = FoundTarget;
	self.set (&qfields::think, G->FoundTarget);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// };
}

// orig_mon_hknight.qc:466
void hknight_pause1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pause1, 10);
	const Ent self = game::self ();
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.use = hknight_pause;
	self.set (&qfields::use, G->hknight_pause);
	// self.think = hknight_pause1;
	self.set (&qfields::think, G->hknight_pause1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED monster_hell_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Statue

Statue - select this to use the stone skin and have him frozen in place.

delay: time from sight to attack (default 5)
frame: frame to be frozen in. (default 73)
*/
// orig_mon_hknight.qc:481
void monster_hell_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_hell_knight, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AKN_Replace()) return; // VR: its armed version, his sword in his hand (vr_agdknight: vr_armedrepl.qc)
	t0 = qc::VR_AKN_Replace() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_hknight, $death12, $death1, $deathb9, $deathb1); // VR: knocked down (vr_knockdown.qc): no get-up of its own
	qc::VR_Knockdown_SetupReverse(G->cvarh_vr_knockdown_chance_hknight, 53.0f, 42.0f, 62.0f, 54.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model2("progs/hknight.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55472, "progs/hknight.mdl"));
	// precache_model2("progs/k_spike.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55560, "progs/k_spike.mdl"));
	// precache_model2("progs/h_hellkn.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53710, "progs/h_hellkn.mdl"));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
	}
	if (t0 && t1)
	{
		// precache_model(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_StatueFile(QSTR(53452, "progs/statgib1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
		// precache_model(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_StatueFile(QSTR(53453, "progs/statgib2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"))));
		// precache_model(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_StatueFile(QSTR(53454, "progs/statgib3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"))));
		// precache_sound(VR_StatueFile("statue/see.wav", "hknight/sight1.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61985, "statue/see.wav"), QSTR(53639, "hknight/sight1.wav"))));
		// precache_sound(VR_StatueFile("statue/idle.wav", "hknight/idle.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61984, "statue/idle.wav"), QSTR(55566, "hknight/idle.wav"))));
		// precache_sound(VR_StatueFile("statue/pain.wav", "hknight/pain1.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61968, "statue/pain.wav"), QSTR(55563, "hknight/pain1.wav"))));
		// precache_sound(VR_StatueFile("statue/death.wav", "hknight/death1.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61969, "statue/death.wav"), QSTR(55562, "hknight/death1.wav"))));
		// else
		// precache_sound2("hknight/death1.wav");
	}
	else
	{
		QBUILTIN(qb::precache_sound2, QSTR(55562, "hknight/death1.wav"));
		// precache_sound2("hknight/pain1.wav");
		QBUILTIN(qb::precache_sound2, QSTR(55563, "hknight/pain1.wav"));
		// precache_sound2("hknight/sight1.wav");
		QBUILTIN(qb::precache_sound2, QSTR(53639, "hknight/sight1.wav"));
		// precache_sound2("hknight/idle.wav");
		QBUILTIN(qb::precache_sound2, QSTR(55566, "hknight/idle.wav"));
		// precache_sound2("hknight/attack1.wav");
	}
	QBUILTIN(qb::precache_sound2, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound("hknight/hit.wav");        // used by C code, so don't sound2
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// precache_sound2("hknight/slash1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55565, "hknight/slash1.wav"));
	// precache_sound2("hknight/grunt.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55567, "hknight/grunt.wav"));
	// precache_sound("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 250;
	game::self ().set (&qfields::health, 250.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = hell_knight_start;
		game::self ().set (&qfields::use, G->hell_knight_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/hknight.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55472, "progs/hknight.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 36');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 36.0f));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)2.0f))
	{
		// if(self.frame == 0)
		if (E(G->self)->frame == 0.0f)
		{
			// self.frame = 73;
			game::self ().set (&qfields::frame, 73.0f);
		}
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
		// if(!self.targetname)
		if (QCPP_SNOT(E(G->self)->targetname))
		{
			// dprint("statue not targeted\n");
			QBUILTIN(qb::dprint, QSTR(61989, "statue not targeted\n"));
			// dprint(self.classname);
			QBUILTIN(qb::dprint, E(G->self)->classname.bits ());
			// dprint(" at ");
			QBUILTIN(qb::dprint, QSTR(53810, " at "));
			// dprint(vtos(self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// return;
			return;
		}
		// self.use = hknight_pause;
		game::self ().set (&qfields::use, G->hknight_pause);
		// self.th_stand = hknight_pause1;
		game::self ().set (&qfields::th_stand, G->hknight_pause1);
		// self.th_walk = hknight_pause1;
		game::self ().set (&qfields::th_walk, G->hknight_pause1);
		// self.th_run = hknight_pause1;
		game::self ().set (&qfields::th_run, G->hknight_pause1);
		// walkmonster_start();
		qc::walkmonster_start();
		// };
		return;
	}
	// self.th_stand = hknight_stand1;
	game::self ().set (&qfields::th_stand, G->hknight_stand1);
	// self.th_walk = hknight_walk1;
	game::self ().set (&qfields::th_walk, G->hknight_walk1);
	// self.th_run = hknight_run1;
	game::self ().set (&qfields::th_run, G->hknight_run1);
	// self.th_melee = hknight_melee;
	game::self ().set (&qfields::th_melee, G->hknight_melee);
	// self.th_missile = hknight_magicc1;
	game::self ().set (&qfields::th_missile, G->hknight_magicc1);
	// self.th_pain = hknight_pain;
	game::self ().set (&qfields::th_pain, G->hknight_pain);
	// self.th_die = hknight_die;
	game::self ().set (&qfields::th_die, G->hknight_die);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void hknight_shot ()
{
	float *const qg = qcvm->globals;
	qc::hknight_shot (F(OFS_PARM0));
	QCPP_DONEG();
}
void CheckForCharge ()
{
	float *const qg = qcvm->globals;
	qc::CheckForCharge ();
	QCPP_DONEG();
}
void CheckContinueCharge ()
{
	float *const qg = qcvm->globals;
	qc::CheckContinueCharge ();
	QCPP_DONEG();
}
void hknight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand1 ();
	QCPP_DONEG();
}
void hknight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand2 ();
	QCPP_DONEG();
}
void hknight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand3 ();
	QCPP_DONEG();
}
void hknight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand4 ();
	QCPP_DONEG();
}
void hknight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand5 ();
	QCPP_DONEG();
}
void hknight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand6 ();
	QCPP_DONEG();
}
void hknight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand7 ();
	QCPP_DONEG();
}
void hknight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand8 ();
	QCPP_DONEG();
}
void hknight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_stand9 ();
	QCPP_DONEG();
}
void hknight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk1 ();
	QCPP_DONEG();
}
void hknight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk2 ();
	QCPP_DONEG();
}
void hknight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk3 ();
	QCPP_DONEG();
}
void hknight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk4 ();
	QCPP_DONEG();
}
void hknight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk5 ();
	QCPP_DONEG();
}
void hknight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk6 ();
	QCPP_DONEG();
}
void hknight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk7 ();
	QCPP_DONEG();
}
void hknight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk8 ();
	QCPP_DONEG();
}
void hknight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk9 ();
	QCPP_DONEG();
}
void hknight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk10 ();
	QCPP_DONEG();
}
void hknight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk11 ();
	QCPP_DONEG();
}
void hknight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk12 ();
	QCPP_DONEG();
}
void hknight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk13 ();
	QCPP_DONEG();
}
void hknight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk14 ();
	QCPP_DONEG();
}
void hknight_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk15 ();
	QCPP_DONEG();
}
void hknight_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk16 ();
	QCPP_DONEG();
}
void hknight_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk17 ();
	QCPP_DONEG();
}
void hknight_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk18 ();
	QCPP_DONEG();
}
void hknight_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk19 ();
	QCPP_DONEG();
}
void hknight_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_walk20 ();
	QCPP_DONEG();
}
void hknight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run1 ();
	QCPP_DONEG();
}
void hknight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run2 ();
	QCPP_DONEG();
}
void hknight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run3 ();
	QCPP_DONEG();
}
void hknight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run4 ();
	QCPP_DONEG();
}
void hknight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run5 ();
	QCPP_DONEG();
}
void hknight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run6 ();
	QCPP_DONEG();
}
void hknight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run7 ();
	QCPP_DONEG();
}
void hknight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_run8 ();
	QCPP_DONEG();
}
void hknight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pain1 ();
	QCPP_DONEG();
}
void hknight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pain2 ();
	QCPP_DONEG();
}
void hknight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pain3 ();
	QCPP_DONEG();
}
void hknight_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pain4 ();
	QCPP_DONEG();
}
void hknight_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pain5 ();
	QCPP_DONEG();
}
void hknight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die1 ();
	QCPP_DONEG();
}
void hknight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die2 ();
	QCPP_DONEG();
}
void hknight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die3 ();
	QCPP_DONEG();
}
void hknight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die4 ();
	QCPP_DONEG();
}
void hknight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die5 ();
	QCPP_DONEG();
}
void hknight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die6 ();
	QCPP_DONEG();
}
void hknight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die7 ();
	QCPP_DONEG();
}
void hknight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die8 ();
	QCPP_DONEG();
}
void hknight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die9 ();
	QCPP_DONEG();
}
void hknight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die10 ();
	QCPP_DONEG();
}
void hknight_die11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die11 ();
	QCPP_DONEG();
}
void hknight_die12 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die12 ();
	QCPP_DONEG();
}
void hknight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb1 ();
	QCPP_DONEG();
}
void hknight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb2 ();
	QCPP_DONEG();
}
void hknight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb3 ();
	QCPP_DONEG();
}
void hknight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb4 ();
	QCPP_DONEG();
}
void hknight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb5 ();
	QCPP_DONEG();
}
void hknight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb6 ();
	QCPP_DONEG();
}
void hknight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb7 ();
	QCPP_DONEG();
}
void hknight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb8 ();
	QCPP_DONEG();
}
void hknight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_dieb9 ();
	QCPP_DONEG();
}
void hknight_die ()
{
	float *const qg = qcvm->globals;
	qc::hknight_die ();
	QCPP_DONEG();
}
void hknight_magica1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica1 ();
	QCPP_DONEG();
}
void hknight_magica2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica2 ();
	QCPP_DONEG();
}
void hknight_magica3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica3 ();
	QCPP_DONEG();
}
void hknight_magica4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica4 ();
	QCPP_DONEG();
}
void hknight_magica5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica5 ();
	QCPP_DONEG();
}
void hknight_magica6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica6 ();
	QCPP_DONEG();
}
void hknight_magica7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica7 ();
	QCPP_DONEG();
}
void hknight_magica8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica8 ();
	QCPP_DONEG();
}
void hknight_magica9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica9 ();
	QCPP_DONEG();
}
void hknight_magica10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica10 ();
	QCPP_DONEG();
}
void hknight_magica11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica11 ();
	QCPP_DONEG();
}
void hknight_magica12 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica12 ();
	QCPP_DONEG();
}
void hknight_magica13 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica13 ();
	QCPP_DONEG();
}
void hknight_magica14 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magica14 ();
	QCPP_DONEG();
}
void hknight_magicb1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb1 ();
	QCPP_DONEG();
}
void hknight_magicb2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb2 ();
	QCPP_DONEG();
}
void hknight_magicb3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb3 ();
	QCPP_DONEG();
}
void hknight_magicb4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb4 ();
	QCPP_DONEG();
}
void hknight_magicb5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb5 ();
	QCPP_DONEG();
}
void hknight_magicb6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb6 ();
	QCPP_DONEG();
}
void hknight_magicb7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb7 ();
	QCPP_DONEG();
}
void hknight_magicb8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb8 ();
	QCPP_DONEG();
}
void hknight_magicb9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb9 ();
	QCPP_DONEG();
}
void hknight_magicb10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb10 ();
	QCPP_DONEG();
}
void hknight_magicb11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb11 ();
	QCPP_DONEG();
}
void hknight_magicb12 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb12 ();
	QCPP_DONEG();
}
void hknight_magicb13 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicb13 ();
	QCPP_DONEG();
}
void hknight_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc1 ();
	QCPP_DONEG();
}
void hknight_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc2 ();
	QCPP_DONEG();
}
void hknight_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc3 ();
	QCPP_DONEG();
}
void hknight_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc4 ();
	QCPP_DONEG();
}
void hknight_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc5 ();
	QCPP_DONEG();
}
void hknight_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc6 ();
	QCPP_DONEG();
}
void hknight_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc7 ();
	QCPP_DONEG();
}
void hknight_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc8 ();
	QCPP_DONEG();
}
void hknight_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc9 ();
	QCPP_DONEG();
}
void hknight_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc10 ();
	QCPP_DONEG();
}
void hknight_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_magicc11 ();
	QCPP_DONEG();
}
void hknight_char_a1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a1 ();
	QCPP_DONEG();
}
void hknight_char_a2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a2 ();
	QCPP_DONEG();
}
void hknight_char_a3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a3 ();
	QCPP_DONEG();
}
void hknight_char_a4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a4 ();
	QCPP_DONEG();
}
void hknight_char_a5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a5 ();
	QCPP_DONEG();
}
void hknight_char_a6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a6 ();
	QCPP_DONEG();
}
void hknight_char_a7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a7 ();
	QCPP_DONEG();
}
void hknight_char_a8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a8 ();
	QCPP_DONEG();
}
void hknight_char_a9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a9 ();
	QCPP_DONEG();
}
void hknight_char_a10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a10 ();
	QCPP_DONEG();
}
void hknight_char_a11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a11 ();
	QCPP_DONEG();
}
void hknight_char_a12 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a12 ();
	QCPP_DONEG();
}
void hknight_char_a13 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a13 ();
	QCPP_DONEG();
}
void hknight_char_a14 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a14 ();
	QCPP_DONEG();
}
void hknight_char_a15 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a15 ();
	QCPP_DONEG();
}
void hknight_char_a16 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_a16 ();
	QCPP_DONEG();
}
void hknight_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_b1 ();
	QCPP_DONEG();
}
void hknight_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_b2 ();
	QCPP_DONEG();
}
void hknight_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_b3 ();
	QCPP_DONEG();
}
void hknight_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_b4 ();
	QCPP_DONEG();
}
void hknight_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_b5 ();
	QCPP_DONEG();
}
void hknight_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_char_b6 ();
	QCPP_DONEG();
}
void hknight_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice1 ();
	QCPP_DONEG();
}
void hknight_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice2 ();
	QCPP_DONEG();
}
void hknight_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice3 ();
	QCPP_DONEG();
}
void hknight_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice4 ();
	QCPP_DONEG();
}
void hknight_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice5 ();
	QCPP_DONEG();
}
void hknight_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice6 ();
	QCPP_DONEG();
}
void hknight_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice7 ();
	QCPP_DONEG();
}
void hknight_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice8 ();
	QCPP_DONEG();
}
void hknight_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice9 ();
	QCPP_DONEG();
}
void hknight_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_slice10 ();
	QCPP_DONEG();
}
void hknight_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash1 ();
	QCPP_DONEG();
}
void hknight_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash2 ();
	QCPP_DONEG();
}
void hknight_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash3 ();
	QCPP_DONEG();
}
void hknight_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash4 ();
	QCPP_DONEG();
}
void hknight_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash5 ();
	QCPP_DONEG();
}
void hknight_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash6 ();
	QCPP_DONEG();
}
void hknight_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash7 ();
	QCPP_DONEG();
}
void hknight_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash8 ();
	QCPP_DONEG();
}
void hknight_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash9 ();
	QCPP_DONEG();
}
void hknight_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash10 ();
	QCPP_DONEG();
}
void hknight_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_smash11 ();
	QCPP_DONEG();
}
void hknight_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk1 ();
	QCPP_DONEG();
}
void hknight_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk2 ();
	QCPP_DONEG();
}
void hknight_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk3 ();
	QCPP_DONEG();
}
void hknight_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk4 ();
	QCPP_DONEG();
}
void hknight_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk5 ();
	QCPP_DONEG();
}
void hknight_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk6 ();
	QCPP_DONEG();
}
void hknight_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk7 ();
	QCPP_DONEG();
}
void hknight_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk8 ();
	QCPP_DONEG();
}
void hknight_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk9 ();
	QCPP_DONEG();
}
void hknight_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk10 ();
	QCPP_DONEG();
}
void hknight_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk11 ();
	QCPP_DONEG();
}
void hknight_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk12 ();
	QCPP_DONEG();
}
void hknight_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk13 ();
	QCPP_DONEG();
}
void hknight_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk14 ();
	QCPP_DONEG();
}
void hknight_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk15 ();
	QCPP_DONEG();
}
void hknight_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk16 ();
	QCPP_DONEG();
}
void hknight_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk17 ();
	QCPP_DONEG();
}
void hknight_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk18 ();
	QCPP_DONEG();
}
void hknight_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk19 ();
	QCPP_DONEG();
}
void hknight_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk20 ();
	QCPP_DONEG();
}
void hknight_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk21 ();
	QCPP_DONEG();
}
void hknight_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_watk22 ();
	QCPP_DONEG();
}
void hk_idle_sound ()
{
	float *const qg = qcvm->globals;
	qc::hk_idle_sound ();
	QCPP_DONEG();
}
void hknight_pain ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void hknight_melee ()
{
	float *const qg = qcvm->globals;
	qc::hknight_melee ();
	QCPP_DONEG();
}
void hknight_pause ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pause ();
	QCPP_DONEG();
}
void hknight_pause1 ()
{
	float *const qg = qcvm->globals;
	qc::hknight_pause1 ();
	QCPP_DONEG();
}
void monster_hell_knight ()
{
	float *const qg = qcvm->globals;
	qc::monster_hell_knight ();
	QCPP_DONEG();
}
} // namespace qct
