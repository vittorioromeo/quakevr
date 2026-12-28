// orig_mon_hknight.cpp -- the game code of QuakeC's orig_mon_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_grunt_wav {55567}; // "hknight/grunt.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm hknight_slash1_wav {55565}; // "hknight/slash1.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm progs_statgib1_mdl {53452}; // "progs/statgib1.mdl"
constexpr game::StrImm progs_statgib2_mdl {53453}; // "progs/statgib2.mdl"
constexpr game::StrImm progs_statgib3_mdl {53454}; // "progs/statgib3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm statue_death_wav {61969}; // "statue/death.wav"
constexpr game::StrImm statue_idle_wav {61984}; // "statue/idle.wav"
constexpr game::StrImm statue_not_targeted_nl {61989}; // "statue not targeted\n"
constexpr game::StrImm statue_pain_wav {61968}; // "statue/pain.wav"
constexpr game::StrImm statue_see_wav {61985}; // "statue/see.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// orig_mon_hknight.qc:61
void hknight_shot (float offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_shot);
	const Ent self = game::self ();
	float t2, t3;
	int newmis;
	glm::vec3 offang, org, vec, ternary, ternary_77513, v0;
	// offang = vectoangles (VR_AI_Origin(self.enemy) - (vr_hk_shot_from ? vr_hk_shot_org : self.origin));
	v0 = qc::VR_AI_Origin (self, self->enemy);
	if (G->vr_hk_shot_from != 0.0f)
	{
		ternary = G->vr_hk_shot_org;
	}
	else
	{
		ternary = self->origin;
	}
	offang = bi::vectoangles (v0 - ternary);
	// offang_y = offang_y + offset * 6;
	offang.y = offang.y + (offset * 6.0f);
	// makevectors(offang);
	bi::makevectors (offang);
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
	t2 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t2))
	{
		return;
	}
	// vec = normalize(v_forward);
	vec = qbi::normalize (G->v_forward);
	// vec_z = 0 - vec_z + (random() - 0.5)*0.1;
	t2 = 0.0f - vec.z;
	t3 = qbi::random () - 0.5f;
	vec.z = t2 + (t3 * 0.100000001f);
	// vec = VR_AimCone_Bend(vec, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, vec, qk::VR_AIM_WIDE);
	// newmis = launch_spike (org, vec);
	newmis = qc::launch_spike (org, vec).ofs ();
	// newmis.classname = "knightspike";
	Ent (newmis).set (&qfields::classname, qstr::knightspike);
	// setmodel(newmis, "progs/k_spike.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_k_spike_mdl);
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// newmis.velocity = vec * AD_MonsterSpeed(MG3_HknightSpikeSpeed(), AD_PROJ_HKNIGHT); // QVR: 300; Dawn of the Machine's Bloody Nightmare 500; AD support: AD's for
	F (OFS_PARM0) = qc::MG3_HknightSpikeSpeed ();
	F (OFS_PARM1) = qk::AD_PROJ_HKNIGHT;
	QCPP_CALL (357228, 2, qct::AD_MonsterSpeed);
	Ent (newmis).set (&qfields::velocity, vec * F (OFS_RETURN));
	// sound(self, CHAN_WEAPON, "hknight/attack1.wav", 1, ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::hknight_attack1_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// orig_mon_hknight.qc:88
void CheckForCharge (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckForCharge);
	float t0;
	// if(!enemy_vis)
	if (!QI (G->enemy_vis))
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
	t0 = qbi::fabs (self->origin.z - E (self->enemy)->origin.z) > 20.0f;
	if (QI (t0))
	{
		// return;        // too much height change
		return;
	}
	// if(vlen(self.origin - self.enemy.origin) < 80)
	t0 = qbi::vlen (self->origin - E (self->enemy)->origin) < 80.0f;
	if (QI (t0))
	{
		// return;        // use regular attack
		return;
	}
	// SUB_AttackFinished (2);
	qc::SUB_AttackFinished (self, 2.0f);
	// hknight_char_a1();
	game::playFrame (G->hknight_char_a1, self);
	// };
}

// orig_mon_hknight.qc:110
void CheckContinueCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckContinueCharge);
	float t0;
	// if(time > self.attack_finished)
	if (G->time > E (G->self)->attack_finished)
	{
		// SUB_AttackFinished (3);
		qc::SUB_AttackFinished (game::self (), 3.0f);
		// hknight_run1();
		game::playFrame (G->hknight_run1);
		// return;        // done charging
		return;
	}
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, qstr::knight_sword2_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// orig_mon_hknight.qc:162
static void hknight_run1_act (Ent)
{
	QCPP_VM ();
	// void()    hknight_run1    =[    $run1,        hknight_run2    ] {
	// if(self.vr_ag) { self.th_run(); return; } // VR: an armed one's run is its layer's (after its spell, its pains: vr_agdknight)
	if (E (G->self)->vr_ag != 0.0f)
	{
		QCALLD (E (G->self)->th_run);
		return;
	}
	// hk_idle_sound();
	qc::hk_idle_sound (game::self ());
	// ai_run (20); CheckForCharge(); };
	qc::ai_run (20.0f);
	qc::CheckForCharge (game::self ());
}

// orig_mon_hknight.qc:176
static void hknight_pain1_act (Ent self)
{
	QCPP_VM ();
	// void()    hknight_pain1    =[    $pain1,        hknight_pain2    ]
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "hknight/pain1.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_pain_wav, qstr::hknight_pain1_wav).id ();
		qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// sound(self, CHAN_VOICE, "hknight/pain1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::hknight_pain1_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// orig_mon_hknight.qc:216
void hknight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_die);
	const Ent self = game::self ();
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t2 = F (86275); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AG_Dying() && !(!VR_OtherFlags() && (self.spawnflags & 2)))
	t0 = !qc::VR_AG_Dying ();
	if (QI (t0))
	{
		t1 = !qc::VR_OtherFlags ();
		if (QI (t1))
		{
			t2 = (float)((int)self->spawnflags & (int)2.0f);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// VR_DropKnightSword(TRUE);
		qc::VR_DropKnightSword (self, 1.0f);
	}
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
		// ThrowHead("progs/h_hellkn.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_hellkn_mdl, self->health);
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			// ThrowGib(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// ThrowGib(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"), self.health);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl).id ();
			qc::ThrowGib (self, Str (QI (F (OFS_RETURN))), self->health);
			// return;
			return;
		}
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/death.wav", "hknight/death1.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_death_wav, qstr::hknight_death1_wav).id ();
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		// else
		// sound(self, CHAN_VOICE, "hknight/death1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::hknight_death1_wav, 1.0f, qk::ATTN_NORM);
		// if(random() > 0.5)
	}
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// hknight_die1();
		game::playFrame (G->hknight_die1, self);
		// };
		return;
	}
	// hknight_dieb1();
	game::playFrame (G->hknight_dieb1);
	// };
}

// orig_mon_hknight.qc:299
static void hknight_magicc6_act (Ent)
{
	QCPP_VM ();
	// void()    hknight_magicc6 =[    $magicc6,    hknight_magicc7    ] {
	bool t0;
	// if(VR_AimCone_Wait(hknight_magicc6, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->hknight_magicc6, qk::VR_AIM_WIDE) != 0.0f;
	if (t0)
	{
		return;
	}
	// hknight_shot(-2);};
	qc::hknight_shot (-2.0f);
}

// orig_mon_hknight.qc:392
void hk_idle_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hk_idle_sound);
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			// sound(self, CHAN_VOICE, VR_StatueFile("statue/idle.wav", "hknight/idle.wav"), 1, ATTN_IDLE);
			I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_idle_wav, qstr::hknight_idle_wav).id ();
			qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_IDLE);
			// };
			return;
		}
		// sound(self, CHAN_VOICE, "hknight/idle.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::hknight_idle_wav, 1.0f, qk::ATTN_NORM);
	}
	// };
}

// orig_mon_hknight.qc:403
void hknight_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pain);
	float t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "hknight/pain1.wav"), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_pain_wav, qstr::hknight_pain1_wav).id ();
		qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		// else
		// sound(self, CHAN_VOICE, "hknight/pain1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::hknight_pain1_wav, 1.0f, qk::ATTN_NORM);
		// if(time - self.pain_finished > 5)
	}
	if ((G->time - self->pain_finished) > 5.0f)
	{
		// hknight_pain1();
		game::playFrame (G->hknight_pain1, self);
		// self.pain_finished = time + 1;
		self.set (&qfields::pain_finished, G->time + 1.0f);
		// return;
		return;
	}
	// if((random()*30 > damage))
	t0 = qbi::random () * 30.0f;
	if (t0 > damage)
	{
		// return;        // didn't flinch
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// hknight_pain1();
	game::playFrame (G->hknight_pain1, self);
	// };
}

// orig_mon_hknight.qc:429
void hknight_melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_melee);
	// hknight_type = hknight_type + 1;
	G->hknight_type = G->hknight_type + 1.0f;
	// sound(self, CHAN_WEAPON, "hknight/slash1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::hknight_slash1_wav, 1.0f, qk::ATTN_NORM);
	// if(hknight_type == 1)
	if (G->hknight_type == 1.0f)
	{
		// hknight_slice1();
		game::playFrame (G->hknight_slice1, self);
		// };
		return;
	}
	// else if(hknight_type == 2)
	if (G->hknight_type == 2.0f)
	{
		// hknight_smash1();
		game::playFrame (G->hknight_smash1, self);
		// };
		return;
	}
	// else if(hknight_type == 3)
	if (G->hknight_type == 3.0f)
	{
		// hknight_watk1();
		game::playFrame (G->hknight_watk1, self);
		// hknight_type = 0;
		G->hknight_type = 0.0f;
	}
	// };
}

// orig_mon_hknight.qc:445
void hknight_pause (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pause);
	// sound(self, CHAN_VOICE, VR_StatueFile("statue/see.wav", "hknight/sight1.wav"), 1, ATTN_NORM);
	I (OFS_RETURN) = qc::VR_StatueFile (qstr::statue_see_wav, qstr::hknight_sight1_wav).id ();
	qc::sound (self, qk::CHAN_VOICE, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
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
void hknight_pause1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hknight_pause1);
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
	const FnFrame frame (fnum::monster_hell_knight);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AKN_Replace()) return; // VR: its armed version, his sword in his hand (vr_agdknight: vr_armedrepl.qc)
	t0 = qc::VR_AKN_Replace () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_hknight, $death12, $death1, $deathb9, $deathb1); // VR: knocked down (vr_knockdown.qc): no get-up of its own
	qc::VR_Knockdown_SetupReverse (game::self (), G->cvarh_vr_knockdown_chance_hknight, 53.0f, 42.0f, 62.0f, 54.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model2("progs/hknight.mdl");
	bi::precache_model2 (qstr::progs_hknight_mdl);
	// precache_model2("progs/k_spike.mdl");
	bi::precache_model2 (qstr::progs_k_spike_mdl);
	// precache_model2("progs/h_hellkn.mdl");
	bi::precache_model2 (qstr::progs_h_hellkn_mdl);
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)2.0f);
	}
	if (t0 && t1)
	{
		// precache_model(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl).bits ())));
		// precache_model(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl).bits ())));
		// precache_model(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"));
		bi::precache_model (Str (QI (qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl).bits ())));
		// precache_sound(VR_StatueFile("statue/see.wav", "hknight/sight1.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_see_wav, qstr::hknight_sight1_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/idle.wav", "hknight/idle.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_idle_wav, qstr::hknight_idle_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/pain.wav", "hknight/pain1.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_pain_wav, qstr::hknight_pain1_wav).bits ())));
		// precache_sound(VR_StatueFile("statue/death.wav", "hknight/death1.wav"));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (qstr::statue_death_wav, qstr::hknight_death1_wav).bits ())));
		// else
		// precache_sound2("hknight/death1.wav");
	}
	else
	{
		bi::precache_sound2 (qstr::hknight_death1_wav);
		// precache_sound2("hknight/pain1.wav");
		bi::precache_sound2 (qstr::hknight_pain1_wav);
		// precache_sound2("hknight/sight1.wav");
		bi::precache_sound2 (qstr::hknight_sight1_wav);
		// precache_sound2("hknight/idle.wav");
		bi::precache_sound2 (qstr::hknight_idle_wav);
		// precache_sound2("hknight/attack1.wav");
	}
	bi::precache_sound2 (qstr::hknight_attack1_wav);
	// precache_sound("hknight/hit.wav");        // used by C code, so don't sound2
	bi::precache_sound (qstr::hknight_hit_wav);
	// precache_sound2("hknight/slash1.wav");
	bi::precache_sound2 (qstr::hknight_slash1_wav);
	// precache_sound2("hknight/grunt.wav");
	bi::precache_sound2 (qstr::hknight_grunt_wav);
	// precache_sound("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 250;
	game::self ().set (&qfields::health, 250.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = hell_knight_start;
		game::self ().set (&qfields::use, G->hell_knight_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	// setmodel(self, "progs/hknight.mdl");
	bi::setmodel (G->self, qstr::progs_hknight_mdl);
	// setsize(self, '-12 -12 -24', '12 12 36');
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 36.0f));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)2.0f))
	{
		// if(self.frame == 0)
		if (E (G->self)->frame == 0.0f)
		{
			// self.frame = 73;
			game::self ().set (&qfields::frame, 73.0f);
		}
		// self.skin = 1;
		game::self ().set (&qfields::skin, 1.0f);
		// if(!self.targetname)
		if (QCPP_SNOT (E (G->self)->targetname))
		{
			// dprint("statue not targeted\n");
			bi::dprint (qstr::statue_not_targeted_nl);
			// dprint(self.classname);
			bi::dprint (E (G->self)->classname);
			// dprint(" at ");
			bi::dprint (qstr::at);
			// dprint(vtos(self.origin));
			bi::dprint (bi::vtos (E (G->self)->origin));
			// dprint("\n");
			bi::dprint (qstr::nl);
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
		qc::walkmonster_start (game::self ());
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
	qc::walkmonster_start (game::self ());
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_hknight[] = {
	// orig_mon_hknight.qc:125
	{fnum::hknight_stand1, 0, fnum::hknight_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::hknight_stand2, 1, fnum::hknight_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::hknight_stand3, 2, fnum::hknight_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::hknight_stand4, 3, fnum::hknight_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::hknight_stand5, 4, fnum::hknight_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::hknight_stand6, 5, fnum::hknight_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::hknight_stand7, 6, fnum::hknight_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::hknight_stand8, 7, fnum::hknight_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::hknight_stand9, 8, fnum::hknight_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand9

	// orig_mon_hknight.qc:137
	{fnum::hknight_walk1, 9, fnum::hknight_walk2, [] (Ent self) { qc::hk_idle_sound (self); qc::ai_walk (2.0f); }}, // $walk1
	{fnum::hknight_walk2, 10, fnum::hknight_walk3, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk2
	{fnum::hknight_walk3, 11, fnum::hknight_walk4, [] (Ent) { qc::ai_walk (5.0f); }}, // $walk3
	{fnum::hknight_walk4, 12, fnum::hknight_walk5, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk4
	{fnum::hknight_walk5, 13, fnum::hknight_walk6, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk5
	{fnum::hknight_walk6, 14, fnum::hknight_walk7, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk6
	{fnum::hknight_walk7, 15, fnum::hknight_walk8, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk7
	{fnum::hknight_walk8, 16, fnum::hknight_walk9, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk8
	{fnum::hknight_walk9, 17, fnum::hknight_walk10, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk9
	{fnum::hknight_walk10, 18, fnum::hknight_walk11, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk10
	{fnum::hknight_walk11, 19, fnum::hknight_walk12, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk11
	{fnum::hknight_walk12, 20, fnum::hknight_walk13, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk12
	{fnum::hknight_walk13, 21, fnum::hknight_walk14, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk13
	{fnum::hknight_walk14, 22, fnum::hknight_walk15, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk14
	{fnum::hknight_walk15, 23, fnum::hknight_walk16, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk15
	{fnum::hknight_walk16, 24, fnum::hknight_walk17, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk16
	{fnum::hknight_walk17, 25, fnum::hknight_walk18, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk17
	{fnum::hknight_walk18, 26, fnum::hknight_walk19, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk18
	{fnum::hknight_walk19, 27, fnum::hknight_walk20, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk19
	{fnum::hknight_walk20, 28, fnum::hknight_walk1, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk20

	// orig_mon_hknight.qc:162
	{fnum::hknight_run1, 29, fnum::hknight_run2, hknight_run1_act}, // $run1
	{fnum::hknight_run2, 30, fnum::hknight_run3, [] (Ent) { qc::ai_run (25.0f); }}, // $run2
	{fnum::hknight_run3, 31, fnum::hknight_run4, [] (Ent) { qc::ai_run (18.0f); }}, // $run3
	{fnum::hknight_run4, 32, fnum::hknight_run5, [] (Ent) { qc::ai_run (16.0f); }}, // $run4
	{fnum::hknight_run5, 33, fnum::hknight_run6, [] (Ent) { qc::ai_run (14.0f); }}, // $run5
	{fnum::hknight_run6, 34, fnum::hknight_run7, [] (Ent) { qc::ai_run (25.0f); }}, // $run6
	{fnum::hknight_run7, 35, fnum::hknight_run8, [] (Ent) { qc::ai_run (21.0f); }}, // $run7
	{fnum::hknight_run8, 36, fnum::hknight_run1, [] (Ent) { qc::ai_run (13.0f); }}, // $run8

	// orig_mon_hknight.qc:176
	{fnum::hknight_pain1, 37, fnum::hknight_pain2, hknight_pain1_act}, // $pain1
	{fnum::hknight_pain2, 38, fnum::hknight_pain3}, // $pain2
	{fnum::hknight_pain3, 39, fnum::hknight_pain4}, // $pain3
	{fnum::hknight_pain4, 40, fnum::hknight_pain5}, // $pain4
	{fnum::hknight_pain5, 41, fnum::hknight_run1}, // $pain5

	// orig_mon_hknight.qc:190
	{fnum::hknight_die1, 42, fnum::hknight_die2, [] (Ent self) { qc::ai_forward (self, 10.0f); }}, // $death1
	{fnum::hknight_die2, 43, fnum::hknight_die3, [] (Ent self) { qc::ai_forward (self, 8.0f); }}, // $death2
	{fnum::hknight_die3, 44, fnum::hknight_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); qc::ai_forward (self, 7.0f); }}, // $death3
	{fnum::hknight_die4, 45, fnum::hknight_die5}, // $death4
	{fnum::hknight_die5, 46, fnum::hknight_die6}, // $death5
	{fnum::hknight_die6, 47, fnum::hknight_die7}, // $death6
	{fnum::hknight_die7, 48, fnum::hknight_die8}, // $death7
	{fnum::hknight_die8, 49, fnum::hknight_die9, [] (Ent self) { qc::ai_forward (self, 10.0f); }}, // $death8
	{fnum::hknight_die9, 50, fnum::hknight_die10, [] (Ent self) { qc::ai_forward (self, 11.0f); }}, // $death9
	{fnum::hknight_die10, 51, fnum::hknight_die11}, // $death10
	{fnum::hknight_die11, 52, fnum::hknight_die12}, // $death11
	{fnum::hknight_die12, 53, fnum::hknight_die12, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death12

	// orig_mon_hknight.qc:204
	{fnum::hknight_dieb1, 54, fnum::hknight_dieb2}, // $deathb1
	{fnum::hknight_dieb2, 55, fnum::hknight_dieb3}, // $deathb2
	{fnum::hknight_dieb3, 56, fnum::hknight_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::hknight_dieb4, 57, fnum::hknight_dieb5}, // $deathb4
	{fnum::hknight_dieb5, 58, fnum::hknight_dieb6}, // $deathb5
	{fnum::hknight_dieb6, 59, fnum::hknight_dieb7}, // $deathb6
	{fnum::hknight_dieb7, 60, fnum::hknight_dieb8}, // $deathb7
	{fnum::hknight_dieb8, 61, fnum::hknight_dieb9}, // $deathb8
	{fnum::hknight_dieb9, 62, fnum::hknight_dieb9, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $deathb9

	// orig_mon_hknight.qc:261
	{fnum::hknight_magica1, 79, fnum::hknight_magica2, [] (Ent self) { qc::ai_face (self); }}, // $magica1
	{fnum::hknight_magica2, 80, fnum::hknight_magica3, [] (Ent self) { qc::ai_face (self); }}, // $magica2
	{fnum::hknight_magica3, 81, fnum::hknight_magica4, [] (Ent self) { qc::ai_face (self); }}, // $magica3
	{fnum::hknight_magica4, 82, fnum::hknight_magica5, [] (Ent self) { qc::ai_face (self); }}, // $magica4
	{fnum::hknight_magica5, 83, fnum::hknight_magica6, [] (Ent self) { qc::ai_face (self); }}, // $magica5
	{fnum::hknight_magica6, 84, fnum::hknight_magica7, [] (Ent self) { qc::ai_face (self); }}, // $magica6
	{fnum::hknight_magica7, 85, fnum::hknight_magica8, [] (Ent) { qc::hknight_shot (-2.0f); }}, // $magica7
	{fnum::hknight_magica8, 86, fnum::hknight_magica9, [] (Ent) { qc::hknight_shot (-1.0f); }}, // $magica8
	{fnum::hknight_magica9, 87, fnum::hknight_magica10, [] (Ent) { qc::hknight_shot (0.0f); }}, // $magica9
	{fnum::hknight_magica10, 88, fnum::hknight_magica11, [] (Ent) { qc::hknight_shot (1.0f); }}, // $magica10
	{fnum::hknight_magica11, 89, fnum::hknight_magica12, [] (Ent) { qc::hknight_shot (2.0f); }}, // $magica11
	{fnum::hknight_magica12, 90, fnum::hknight_magica13, [] (Ent) { qc::hknight_shot (3.0f); }}, // $magica12
	{fnum::hknight_magica13, 91, fnum::hknight_magica14, [] (Ent self) { qc::ai_face (self); }}, // $magica13
	{fnum::hknight_magica14, 92, fnum::hknight_run1, [] (Ent self) { qc::ai_face (self); }}, // $magica14

	// orig_mon_hknight.qc:278
	{fnum::hknight_magicb1, 93, fnum::hknight_magicb2, [] (Ent self) { qc::ai_face (self); }}, // $magicb1
	{fnum::hknight_magicb2, 94, fnum::hknight_magicb3, [] (Ent self) { qc::ai_face (self); }}, // $magicb2
	{fnum::hknight_magicb3, 95, fnum::hknight_magicb4, [] (Ent self) { qc::ai_face (self); }}, // $magicb3
	{fnum::hknight_magicb4, 96, fnum::hknight_magicb5, [] (Ent self) { qc::ai_face (self); }}, // $magicb4
	{fnum::hknight_magicb5, 97, fnum::hknight_magicb6, [] (Ent self) { qc::ai_face (self); }}, // $magicb5
	{fnum::hknight_magicb6, 98, fnum::hknight_magicb7, [] (Ent self) { qc::ai_face (self); }}, // $magicb6
	{fnum::hknight_magicb7, 99, fnum::hknight_magicb8, [] (Ent) { qc::hknight_shot (-2.0f); }}, // $magicb7
	{fnum::hknight_magicb8, 100, fnum::hknight_magicb9, [] (Ent) { qc::hknight_shot (-1.0f); }}, // $magicb8
	{fnum::hknight_magicb9, 101, fnum::hknight_magicb10, [] (Ent) { qc::hknight_shot (0.0f); }}, // $magicb9
	{fnum::hknight_magicb10, 102, fnum::hknight_magicb11, [] (Ent) { qc::hknight_shot (1.0f); }}, // $magicb10
	{fnum::hknight_magicb11, 103, fnum::hknight_magicb12, [] (Ent) { qc::hknight_shot (2.0f); }}, // $magicb11
	{fnum::hknight_magicb12, 104, fnum::hknight_magicb13, [] (Ent) { qc::hknight_shot (3.0f); }}, // $magicb12
	{fnum::hknight_magicb13, 105, fnum::hknight_run1, [] (Ent self) { qc::ai_face (self); }}, // $magicb13

	// orig_mon_hknight.qc:294
	{fnum::hknight_magicc1, 155, fnum::hknight_magicc2, [] (Ent self) { qc::ai_face (self); }}, // $magicc1
	{fnum::hknight_magicc2, 156, fnum::hknight_magicc3, [] (Ent self) { qc::ai_face (self); }}, // $magicc2
	{fnum::hknight_magicc3, 157, fnum::hknight_magicc4, [] (Ent self) { qc::ai_face (self); }}, // $magicc3
	{fnum::hknight_magicc4, 158, fnum::hknight_magicc5, [] (Ent self) { qc::ai_face (self); }}, // $magicc4
	{fnum::hknight_magicc5, 159, fnum::hknight_magicc6, [] (Ent self) { qc::ai_face (self); }}, // $magicc5
	{fnum::hknight_magicc6, 160, fnum::hknight_magicc7, hknight_magicc6_act}, // $magicc6
	{fnum::hknight_magicc7, 161, fnum::hknight_magicc8, [] (Ent) { qc::hknight_shot (-1.0f); }}, // $magicc7
	{fnum::hknight_magicc8, 162, fnum::hknight_magicc9, [] (Ent) { qc::hknight_shot (0.0f); }}, // $magicc8
	{fnum::hknight_magicc9, 163, fnum::hknight_magicc10, [] (Ent) { qc::hknight_shot (1.0f); }}, // $magicc9
	{fnum::hknight_magicc10, 164, fnum::hknight_magicc11, [] (Ent) { qc::hknight_shot (2.0f); }}, // $magicc10
	{fnum::hknight_magicc11, 165, fnum::hknight_run1, [] (Ent) { qc::hknight_shot (3.0f); }}, // $magicc11

	// orig_mon_hknight.qc:310
	{fnum::hknight_char_a1, 63, fnum::hknight_char_a2, [] (Ent self) { qc::ai_charge (self, 20.0f); }}, // $char_a1
	{fnum::hknight_char_a2, 64, fnum::hknight_char_a3, [] (Ent self) { qc::ai_charge (self, 25.0f); }}, // $char_a2
	{fnum::hknight_char_a3, 65, fnum::hknight_char_a4, [] (Ent self) { qc::ai_charge (self, 18.0f); }}, // $char_a3
	{fnum::hknight_char_a4, 66, fnum::hknight_char_a5, [] (Ent self) { qc::ai_charge (self, 16.0f); }}, // $char_a4
	{fnum::hknight_char_a5, 67, fnum::hknight_char_a6, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $char_a5
	{fnum::hknight_char_a6, 68, fnum::hknight_char_a7, [] (Ent self) { qc::ai_charge (self, 20.0f); qc::ai_melee (); }}, // $char_a6
	{fnum::hknight_char_a7, 69, fnum::hknight_char_a8, [] (Ent self) { qc::ai_charge (self, 21.0f); qc::ai_melee (); }}, // $char_a7
	{fnum::hknight_char_a8, 70, fnum::hknight_char_a9, [] (Ent self) { qc::ai_charge (self, 13.0f); qc::ai_melee (); }}, // $char_a8
	{fnum::hknight_char_a9, 71, fnum::hknight_char_a10, [] (Ent self) { qc::ai_charge (self, 20.0f); qc::ai_melee (); }}, // $char_a9
	{fnum::hknight_char_a10, 72, fnum::hknight_char_a11, [] (Ent self) { qc::ai_charge (self, 20.0f); qc::ai_melee (); }}, // $char_a10
	{fnum::hknight_char_a11, 73, fnum::hknight_char_a12, [] (Ent self) { qc::ai_charge (self, 18.0f); qc::ai_melee (); }}, // $char_a11
	{fnum::hknight_char_a12, 74, fnum::hknight_char_a13, [] (Ent self) { qc::ai_charge (self, 16.0f); }}, // $char_a12
	{fnum::hknight_char_a13, 75, fnum::hknight_char_a14, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $char_a13
	{fnum::hknight_char_a14, 76, fnum::hknight_char_a15, [] (Ent self) { qc::ai_charge (self, 25.0f); }}, // $char_a14
	{fnum::hknight_char_a15, 77, fnum::hknight_char_a16, [] (Ent self) { qc::ai_charge (self, 21.0f); }}, // $char_a15
	{fnum::hknight_char_a16, 78, fnum::hknight_run1, [] (Ent self) { qc::ai_charge (self, 13.0f); }}, // $char_a16

	// orig_mon_hknight.qc:329
	{fnum::hknight_char_b1, 106, fnum::hknight_char_b2, [] (Ent) { qc::CheckContinueCharge (); qc::ai_charge (game::self (), 23.0f); qc::ai_melee (); }}, // $char_b1
	{fnum::hknight_char_b2, 107, fnum::hknight_char_b3, [] (Ent self) { qc::ai_charge (self, 17.0f); qc::ai_melee (); }}, // $char_b2
	{fnum::hknight_char_b3, 108, fnum::hknight_char_b4, [] (Ent self) { qc::ai_charge (self, 12.0f); qc::ai_melee (); }}, // $char_b3
	{fnum::hknight_char_b4, 109, fnum::hknight_char_b5, [] (Ent self) { qc::ai_charge (self, 22.0f); qc::ai_melee (); }}, // $char_b4
	{fnum::hknight_char_b5, 110, fnum::hknight_char_b6, [] (Ent self) { qc::ai_charge (self, 18.0f); qc::ai_melee (); }}, // $char_b5
	{fnum::hknight_char_b6, 111, fnum::hknight_char_b1, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::ai_melee (); }}, // $char_b6

	// orig_mon_hknight.qc:339
	{fnum::hknight_slice1, 112, fnum::hknight_slice2, [] (Ent self) { qc::ai_charge (self, 9.0f); }}, // $slice1
	{fnum::hknight_slice2, 113, fnum::hknight_slice3, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $slice2
	{fnum::hknight_slice3, 114, fnum::hknight_slice4, [] (Ent self) { qc::ai_charge (self, 13.0f); }}, // $slice3
	{fnum::hknight_slice4, 115, fnum::hknight_slice5, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $slice4
	{fnum::hknight_slice5, 116, fnum::hknight_slice6, [] (Ent self) { qc::ai_charge (self, 7.0f); qc::ai_melee (); }}, // $slice5
	{fnum::hknight_slice6, 117, fnum::hknight_slice7, [] (Ent self) { qc::ai_charge (self, 15.0f); qc::ai_melee (); }}, // $slice6
	{fnum::hknight_slice7, 118, fnum::hknight_slice8, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::ai_melee (); }}, // $slice7
	{fnum::hknight_slice8, 119, fnum::hknight_slice9, [] (Ent self) { qc::ai_charge (self, 2.0f); qc::ai_melee (); }}, // $slice8
	{fnum::hknight_slice9, 120, fnum::hknight_slice10, [] (Ent) { qc::ai_melee (); }}, // $slice9
	{fnum::hknight_slice10, 121, fnum::hknight_run1, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $slice10

	// orig_mon_hknight.qc:352
	{fnum::hknight_smash1, 122, fnum::hknight_smash2, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $smash1
	{fnum::hknight_smash2, 123, fnum::hknight_smash3, [] (Ent self) { qc::ai_charge (self, 13.0f); }}, // $smash2
	{fnum::hknight_smash3, 124, fnum::hknight_smash4, [] (Ent self) { qc::ai_charge (self, 9.0f); }}, // $smash3
	{fnum::hknight_smash4, 125, fnum::hknight_smash5, [] (Ent self) { qc::ai_charge (self, 11.0f); }}, // $smash4
	{fnum::hknight_smash5, 126, fnum::hknight_smash6, [] (Ent self) { qc::ai_charge (self, 10.0f); qc::ai_melee (); }}, // $smash5
	{fnum::hknight_smash6, 127, fnum::hknight_smash7, [] (Ent self) { qc::ai_charge (self, 7.0f); qc::ai_melee (); }}, // $smash6
	{fnum::hknight_smash7, 128, fnum::hknight_smash8, [] (Ent self) { qc::ai_charge (self, 12.0f); qc::ai_melee (); }}, // $smash7
	{fnum::hknight_smash8, 129, fnum::hknight_smash9, [] (Ent self) { qc::ai_charge (self, 2.0f); qc::ai_melee (); }}, // $smash8
	{fnum::hknight_smash9, 130, fnum::hknight_smash10, [] (Ent self) { qc::ai_charge (self, 3.0f); qc::ai_melee (); }}, // $smash9
	{fnum::hknight_smash10, 131, fnum::hknight_smash11, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash10
	{fnum::hknight_smash11, 132, fnum::hknight_run1, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $smash11

	// orig_mon_hknight.qc:366
	{fnum::hknight_watk1, 133, fnum::hknight_watk2, [] (Ent self) { qc::ai_charge (self, 2.0f); }}, // $w_attack1
	{fnum::hknight_watk2, 134, fnum::hknight_watk3, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $w_attack2
	{fnum::hknight_watk3, 135, fnum::hknight_watk4, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $w_attack3
	{fnum::hknight_watk4, 136, fnum::hknight_watk5, [] (Ent) { qc::ai_melee (); }}, // $w_attack4
	{fnum::hknight_watk5, 137, fnum::hknight_watk6, [] (Ent) { qc::ai_melee (); }}, // $w_attack5
	{fnum::hknight_watk6, 138, fnum::hknight_watk7, [] (Ent) { qc::ai_melee (); }}, // $w_attack6
	{fnum::hknight_watk7, 139, fnum::hknight_watk8, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $w_attack7
	{fnum::hknight_watk8, 140, fnum::hknight_watk9, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $w_attack8
	{fnum::hknight_watk9, 141, fnum::hknight_watk10, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $w_attack9
	{fnum::hknight_watk10, 142, fnum::hknight_watk11, [] (Ent self) { qc::ai_charge (self, 3.0f); qc::ai_melee (); }}, // $w_attack10
	{fnum::hknight_watk11, 143, fnum::hknight_watk12, [] (Ent self) { qc::ai_charge (self, 2.0f); qc::ai_melee (); }}, // $w_attack11
	{fnum::hknight_watk12, 144, fnum::hknight_watk13, [] (Ent self) { qc::ai_charge (self, 2.0f); qc::ai_melee (); }}, // $w_attack12
	{fnum::hknight_watk13, 145, fnum::hknight_watk14, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $w_attack13
	{fnum::hknight_watk14, 146, fnum::hknight_watk15, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $w_attack14
	{fnum::hknight_watk15, 147, fnum::hknight_watk16, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $w_attack15
	{fnum::hknight_watk16, 148, fnum::hknight_watk17, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $w_attack16
	{fnum::hknight_watk17, 149, fnum::hknight_watk18, [] (Ent self) { qc::ai_charge (self, 1.0f); qc::ai_melee (); }}, // $w_attack17
	{fnum::hknight_watk18, 150, fnum::hknight_watk19, [] (Ent self) { qc::ai_charge (self, 3.0f); qc::ai_melee (); }}, // $w_attack18
	{fnum::hknight_watk19, 151, fnum::hknight_watk20, [] (Ent self) { qc::ai_charge (self, 4.0f); qc::ai_melee (); }}, // $w_attack19
	{fnum::hknight_watk20, 152, fnum::hknight_watk21, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $w_attack20
	{fnum::hknight_watk21, 153, fnum::hknight_watk22, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $w_attack21
	{fnum::hknight_watk22, 154, fnum::hknight_run1, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $w_attack22
};
// clang-format on
extern const game::FrameTable orig_mon_hknight_frames {frames_orig_mon_hknight, (int)Q_COUNTOF (frames_orig_mon_hknight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void hknight_shot ()
{
	float* const qg = qcvm->globals;
	qc::hknight_shot (F (OFS_PARM0));
	QCPP_DONEG ();
}
void CheckForCharge ()
{
	float* const qg = qcvm->globals;
	qc::CheckForCharge (game::self ());
	QCPP_DONEG ();
}
void CheckContinueCharge ()
{
	float* const qg = qcvm->globals;
	qc::CheckContinueCharge ();
	QCPP_DONEG ();
}
void hknight_die ()
{
	float* const qg = qcvm->globals;
	qc::hknight_die ();
	QCPP_DONEG ();
}
void hk_idle_sound ()
{
	float* const qg = qcvm->globals;
	qc::hk_idle_sound (game::self ());
	QCPP_DONEG ();
}
void hknight_pain ()
{
	float* const qg = qcvm->globals;
	qc::hknight_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void hknight_melee ()
{
	float* const qg = qcvm->globals;
	qc::hknight_melee (game::self ());
	QCPP_DONEG ();
}
void hknight_pause ()
{
	float* const qg = qcvm->globals;
	qc::hknight_pause (game::self ());
	QCPP_DONEG ();
}
void hknight_pause1 ()
{
	float* const qg = qcvm->globals;
	qc::hknight_pause1 (game::self ());
	QCPP_DONEG ();
}
void monster_hell_knight ()
{
	float* const qg = qcvm->globals;
	qc::monster_hell_knight ();
	QCPP_DONEG ();
}
} // namespace qct
