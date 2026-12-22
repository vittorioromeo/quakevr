// ad_mon_freddie.cpp -- the game code of QuakeC's ad/ad_mon_freddie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_freddie.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_freddie.h"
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
constexpr int ad_fred_stand1 = 15400;
constexpr int ad_fred_stand2 = 15401;
constexpr int ad_fred_stand3 = 15402;
constexpr int ad_fred_stand4 = 15403;
constexpr int ad_fred_stand5 = 15404;
constexpr int ad_fred_stand6 = 15405;
constexpr int ad_fred_stand7 = 15406;
constexpr int ad_fred_stand8 = 15407;
constexpr int ad_fred_walk1 = 15408;
constexpr int ad_fred_walk2 = 15409;
constexpr int ad_fred_walk3 = 15410;
constexpr int ad_fred_walk4 = 15411;
constexpr int ad_fred_walk5 = 15412;
constexpr int ad_fred_walk6 = 15413;
constexpr int ad_fred_walk7 = 15414;
constexpr int ad_fred_walk8 = 15415;
constexpr int ad_fred_walk9 = 15416;
constexpr int ad_fred_walk10 = 15417;
constexpr int ad_fred_walk11 = 15418;
constexpr int ad_fred_walk12 = 15419;
constexpr int ad_fred_walk13 = 15420;
constexpr int ad_fred_walk14 = 15421;
constexpr int ad_fred_walk15 = 15422;
constexpr int ad_fred_walk16 = 15423;
constexpr int ad_fred_fireweapon = 15424;
constexpr int ad_fred_sfire1 = 15425;
constexpr int ad_fred_sfire2 = 15426;
constexpr int ad_fred_sfire3 = 15427;
constexpr int ad_fred_sfire4 = 15428;
constexpr int ad_fred_sfire5 = 15429;
constexpr int ad_fred_sfire6 = 15430;
constexpr int ad_fred_sfire7 = 15431;
constexpr int ad_fred_sfire8 = 15432;
constexpr int ad_fred_standfire = 15433;
constexpr int ad_fred_sfire9 = 15434;
constexpr int ad_fred_sfire10 = 15435;
constexpr int ad_fred_sfire11 = 15436;
constexpr int ad_fred_sfire12 = 15437;
constexpr int ad_fred_sfire13 = 15438;
constexpr int ad_fred_sfire14 = 15439;
constexpr int ad_fred_sfire15 = 15440;
constexpr int ad_fred_sfire16 = 15441;
constexpr int ad_fred_sfire17 = 15442;
constexpr int ad_fred_sfire18 = 15443;
constexpr int ad_fred_sfire19 = 15444;
constexpr int ad_fred_sfire20 = 15445;
constexpr int ad_fred_sfire21 = 15446;
constexpr int ad_fred_sfire22 = 15447;
constexpr int ad_fred_sfire23 = 15448;
constexpr int ad_fred_sfire24 = 15449;
constexpr int ad_fred_sfire25 = 15450;
constexpr int ad_fred_sfire26 = 15451;
constexpr int ad_fred_sfire27 = 15452;
constexpr int ad_fred_runframe = 15453;
constexpr int ad_fred_run = 15454;
constexpr int ad_fred_blade = 15455;
constexpr int ad_fred_bswing1 = 15456;
constexpr int ad_fred_bswing2 = 15457;
constexpr int ad_fred_bswing3 = 15458;
constexpr int ad_fred_bswing4 = 15459;
constexpr int ad_fred_bswing5 = 15460;
constexpr int ad_fred_bswing6 = 15461;
constexpr int ad_fred_bswing7 = 15462;
constexpr int ad_fred_bswing8 = 15463;
constexpr int ad_fred_bswing9 = 15464;
constexpr int ad_fred_bswing10 = 15465;
constexpr int ad_fred_bswing11 = 15466;
constexpr int ad_fred_bswing12 = 15467;
constexpr int ad_fred_bswing13 = 15468;
constexpr int ad_fred_bswing14 = 15469;
constexpr int ad_fred_fswing1 = 15470;
constexpr int ad_fred_fswing2 = 15471;
constexpr int ad_fred_fswing3 = 15472;
constexpr int ad_fred_fswing4 = 15473;
constexpr int ad_fred_fswing5 = 15474;
constexpr int ad_fred_fswing6 = 15475;
constexpr int ad_fred_fswing7 = 15476;
constexpr int ad_fred_fswing8 = 15477;
constexpr int ad_fred_fswing9 = 15478;
constexpr int ad_fred_fswing10 = 15479;
constexpr int ad_fred_fswing11 = 15480;
constexpr int ad_fred_fswinge1 = 15481;
constexpr int ad_fred_fswinge2 = 15482;
constexpr int ad_fred_fswinge3 = 15483;
constexpr int ad_fred_fswinge4 = 15484;
constexpr int ad_fred_fswinge5 = 15485;
constexpr int ad_fred_fswinge6 = 15486;
constexpr int ad_fred_fswinge7 = 15487;
constexpr int ad_fred_fswinge8 = 15488;
constexpr int ad_fred_fswinge9 = 15489;
constexpr int ad_fred_fswinge10 = 15490;
constexpr int ad_fred_pain1 = 15491;
constexpr int ad_fred_pain2 = 15492;
constexpr int ad_fred_pain3 = 15493;
constexpr int ad_fred_pain4 = 15494;
constexpr int ad_fred_pain5 = 15495;
constexpr int ad_fred_pain6 = 15496;
constexpr int ad_fred_pain7 = 15497;
constexpr int ad_fred_pain8 = 15498;
constexpr int ad_fred_pain9 = 15499;
constexpr int ad_fred_pain10 = 15500;
constexpr int ad_fred_pain11 = 15501;
constexpr int ad_fred_pain12 = 15502;
constexpr int ad_fred_painb1 = 15503;
constexpr int ad_fred_painb2 = 15504;
constexpr int ad_fred_painb3 = 15505;
constexpr int ad_fred_painb4 = 15506;
constexpr int ad_fred_painb5 = 15507;
constexpr int ad_fred_pain = 15508;
constexpr int ad_fred_death1 = 15509;
constexpr int ad_fred_death2 = 15510;
constexpr int ad_fred_death3 = 15511;
constexpr int ad_fred_death4 = 15512;
constexpr int ad_fred_death5 = 15513;
constexpr int ad_fred_death6 = 15514;
constexpr int ad_fred_death7 = 15515;
constexpr int ad_fred_death8 = 15516;
constexpr int ad_fred_death9 = 15517;
constexpr int ad_fred_death10 = 15518;
constexpr int ad_fred_death11 = 15519;
constexpr int ad_fred_death12 = 15520;
constexpr int ad_fred_death13 = 15521;
constexpr int ad_fred_death14 = 15522;
constexpr int ad_fred_death15 = 15523;
constexpr int ad_fred_death16 = 15524;
constexpr int ad_fred_death17 = 15525;
constexpr int ad_fred_death18 = 15526;
constexpr int ad_fred_death19 = 15527;
constexpr int ad_fred_death20 = 15528;
constexpr int ad_fred_death21 = 15529;
constexpr int ad_fred_death22 = 15530;
constexpr int ad_fred_death23 = 15531;
constexpr int ad_fred_death24 = 15532;
constexpr int ad_fred_death25 = 15533;
constexpr int ad_fred_death26 = 15534;
constexpr int ad_fred_death27 = 15535;
constexpr int ad_fred_death28 = 15536;
constexpr int ad_fred_death29 = 15537;
constexpr int ad_fred_death30 = 15538;
constexpr int ad_fred_death31 = 15539;
constexpr int ad_fred_death32 = 15540;
constexpr int ad_fred_death33 = 15541;
constexpr int ad_fred_death34 = 15542;
constexpr int ad_fred_death35 = 15543;
constexpr int ad_fred_explode = 15544;
constexpr int ad_fred_die = 15545;
constexpr int ad_monster_freddie = 15546;
constexpr int ad_monster_edie = 15547;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm freddie_death_wav {69138}; // "freddie/death.wav"
constexpr game::StrImm freddie_explode_major_wav {69139}; // "freddie/explode_major.wav"
constexpr game::StrImm freddie_idle1_wav {69137}; // "freddie/idle1.wav"
constexpr game::StrImm freddie_mangle_wav {69133}; // "freddie/mangle.wav"
constexpr game::StrImm freddie_pain_wav {69140}; // "freddie/pain.wav"
constexpr game::StrImm freddie_painshrt_wav {69141}; // "freddie/painshrt.wav"
constexpr game::StrImm freddie_sawstart_wav {69134}; // "freddie/sawstart.wav"
constexpr game::StrImm freddie_sight_wav {69142}; // "freddie/sight.wav"
constexpr game::StrImm freddie_step2_wav {69145}; // "freddie/step2.wav"
constexpr game::StrImm freddie_step3_wav {69146}; // "freddie/step3.wav"
constexpr game::StrImm freddie_step_wav {69144}; // "freddie/step.wav"
constexpr game::StrImm freddie_stfire_wav {69048}; // "freddie/stfire.wav"
constexpr game::StrImm progs_gib_freddiejunk_mdl {69136}; // "progs/gib_freddiejunk.mdl"
constexpr game::StrImm progs_gib_metal1_mdl {69037}; // "progs/gib_metal1.mdl"
constexpr game::StrImm progs_gib_metal3_mdl {69038}; // "progs/gib_metal3.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_mon_freddie_mdl {69135}; // "progs/mon_freddie.mdl"
constexpr game::StrImm was_exterminated_by_freddie_nl {69143}; // " was exterminated by Freddie\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_freddie.qc:55
void ad_fred_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand1);
	// void() ad_fred_stand1 =[ $stand1, ad_fred_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (149.0f, G->ad_fred_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:56
void ad_fred_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand2);
	// void() ad_fred_stand2 =[ $stand2, ad_fred_stand3 ] {ad_ai_stand();};
	game::self ().state (150.0f, G->ad_fred_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:57
void ad_fred_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand3);
	// void() ad_fred_stand3 =[ $stand3, ad_fred_stand4 ] {ad_ai_stand();};
	game::self ().state (151.0f, G->ad_fred_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:58
void ad_fred_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand4);
	// void() ad_fred_stand4 =[ $stand4, ad_fred_stand5 ] {ad_ai_stand();};
	game::self ().state (152.0f, G->ad_fred_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:59
void ad_fred_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand5);
	// void() ad_fred_stand5 =[ $stand5, ad_fred_stand6 ] {ad_ai_stand();};
	game::self ().state (153.0f, G->ad_fred_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:60
void ad_fred_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand6);
	// void() ad_fred_stand6 =[ $stand6, ad_fred_stand7 ] {ad_ai_stand();};
	game::self ().state (154.0f, G->ad_fred_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:61
void ad_fred_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand7);
	// void() ad_fred_stand7 =[ $stand7, ad_fred_stand8 ] {ad_ai_stand();};
	game::self ().state (155.0f, G->ad_fred_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:62
void ad_fred_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_stand8);
	// void() ad_fred_stand8 =[ $stand8, ad_fred_stand1 ] {ad_ai_stand();};
	game::self ().state (156.0f, G->ad_fred_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_freddie.qc:65
void ad_fred_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk1);
	// void() ad_fred_walk1 = [ $run1, ad_fred_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(20);};
	game::self ().state (0.0f, G->ad_fred_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (20.0f);
}

// ad/ad_mon_freddie.qc:66
void ad_fred_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk2);
	// void() ad_fred_walk2 = [ $run2, ad_fred_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(16);};
	game::self ().state (1.0f, G->ad_fred_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (16.0f);
}

// ad/ad_mon_freddie.qc:67
void ad_fred_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk3);
	// void() ad_fred_walk3 = [ $run3, ad_fred_walk4 ] {ad_ai_walk(1);};
	game::self ().state (2.0f, G->ad_fred_walk4);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_freddie.qc:68
void ad_fred_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk4);
	// void() ad_fred_walk4 = [ $run4, ad_fred_walk5 ] {ad_ai_walk(2);};
	game::self ().state (3.0f, G->ad_fred_walk5);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_freddie.qc:69
void ad_fred_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk5);
	// void() ad_fred_walk5 = [ $run5, ad_fred_walk6 ] {ad_ai_walk(4);};
	game::self ().state (4.0f, G->ad_fred_walk6);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_freddie.qc:70
void ad_fred_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk6);
	// void() ad_fred_walk6 = [ $run6, ad_fred_walk7 ] {ad_ai_walk(8);};
	game::self ().state (5.0f, G->ad_fred_walk7);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_freddie.qc:71
void ad_fred_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk7);
	// void() ad_fred_walk7 = [ $run7, ad_fred_walk8 ] {ad_ai_walk(4);};
	game::self ().state (6.0f, G->ad_fred_walk8);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_freddie.qc:72
void ad_fred_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk8);
	// void() ad_fred_walk8 = [ $run8, ad_fred_walk9 ] {ad_ai_walk(16);};
	game::self ().state (7.0f, G->ad_fred_walk9);
	qc::ad_ai_walk (16.0f);
}

// ad/ad_mon_freddie.qc:73
void ad_fred_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk9);
	// void() ad_fred_walk9 = [ $run9, ad_fred_walk10 ] {ad_ai_walk(20);};
	game::self ().state (8.0f, G->ad_fred_walk10);
	qc::ad_ai_walk (20.0f);
}

// ad/ad_mon_freddie.qc:74
void ad_fred_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk10);
	// void() ad_fred_walk10 = [ $run10, ad_fred_walk11 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(16);};
	game::self ().state (9.0f, G->ad_fred_walk11);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (16.0f);
}

// ad/ad_mon_freddie.qc:75
void ad_fred_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk11);
	// void() ad_fred_walk11 = [ $run11, ad_fred_walk12 ] {ad_ai_walk(1);};
	game::self ().state (10.0f, G->ad_fred_walk12);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_freddie.qc:76
void ad_fred_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk12);
	// void() ad_fred_walk12 = [ $run12, ad_fred_walk13 ] {ad_ai_walk(2);};
	game::self ().state (11.0f, G->ad_fred_walk13);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_freddie.qc:77
void ad_fred_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk13);
	// void() ad_fred_walk13 = [ $run13, ad_fred_walk14 ] {ad_ai_walk(4);};
	game::self ().state (12.0f, G->ad_fred_walk14);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_freddie.qc:78
void ad_fred_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk14);
	// void() ad_fred_walk14 = [ $run14, ad_fred_walk15 ] {ad_ai_walk(8);};
	game::self ().state (13.0f, G->ad_fred_walk15);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_freddie.qc:79
void ad_fred_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk15);
	// void() ad_fred_walk15 = [ $run15, ad_fred_walk16 ] {ad_ai_walk(4);};
	game::self ().state (14.0f, G->ad_fred_walk16);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_freddie.qc:80
void ad_fred_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_walk16);
	// void() ad_fred_walk16 = [ $run16, ad_fred_walk1 ] {ad_ai_walk(16);};
	game::self ().state (15.0f, G->ad_fred_walk1);
	qc::ad_ai_walk (16.0f);
}

// ad/ad_mon_freddie.qc:86
void ad_fred_fireweapon (Ent self, glm::vec3 ad_weapofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fireweapon);
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_FREDDIEPROJ + (ad_skill * ad_SPEED_FREDDIESKILL);
	const bool laser = ((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0;
	const float baseSpeed = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_);
	self.set (&qfields::ad_attack_speed, baseSpeed * (laser ? 1.0f : projectile::nailScale));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_weapofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_weapofs);
	// if (self.ad_attack_timer && ad_skill > ad_SKILL_NORMAL) {
	t0 = self->ad_attack_timer;
	if (t0 && (G->ad_skill > G->TRUE_))
	{
		// if (self.cnt == 1)
		if (self->cnt == 1.0f)
		{
			// self.ad_attack_track = ad_SUB_Tracking(self.enemy.origin, ad_weapofs, self.enemy, self.ad_attack_speed);
			self.set (&qfields::ad_attack_track,
			          qc::ad_SUB_Tracking (self, E (self->enemy)->origin, ad_weapofs, self->enemy, self->ad_attack_speed));
			// else self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, ad_weapofs, self.enemy, self.ad_attack_speed);
		}
		else
		{
			self.set (&qfields::ad_attack_track,
			          qc::ad_SUB_Tracking (self, self->ad_attack_track, ad_weapofs, self->enemy, self->ad_attack_speed));
			// ad_dir = normalize(self.ad_attack_track - ad_org);
		}
		ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
		// else {
		// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	}
	else
	{
		t0 = qc::ad_crandom ();
		t1 = QI (qbi::random () * 50.0f);
		ad_vec = G->v_right * (t0 * (20.0f + QF (t1)));
		// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
		ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
		// if (self.spawnflags & ad_MON_FREDDIE_LASER) {
	}
	if (laser)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, Str (G->ad_SOUND_LASER_FIRE), 1.0f, G->TRUE_);
		// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_LASER, self.ad_attack_speed);
		qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_LASER, self->ad_attack_speed);
		// };
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "weapons/rocket1i.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_rocket1i_wav, 1.0f, G->TRUE_);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_MONNG, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_MONNG, self->ad_attack_speed);
	// };
}

// ad/ad_mon_freddie.qc:128
void ad_fred_sfire1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire1);
	float t0;
	// void() ad_fred_sfire1 = [ $sfire1, ad_fred_sfire2 ] {ad_ai_face();
	self.state (32.0f, G->ad_fred_sfire2);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 0.5 + (ad_skill*0.5);
	t0 = (G->time + 0.5f) + (G->ad_skill * 0.5f);
	self.set (&qfields::ad_pain_finished, t0);
	// sound (self, ad_CHAN_WEAPON, "freddie/stfire.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::freddie_stfire_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_freddie.qc:131
void ad_fred_sfire2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire2);
	// void() ad_fred_sfire2 = [ $sfire2, ad_fred_sfire3 ] {ad_ai_face();};
	self.state (33.0f, G->ad_fred_sfire3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_freddie.qc:132
void ad_fred_sfire3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire3);
	// void() ad_fred_sfire3 = [ $sfire3, ad_fred_sfire4 ] {ad_ai_face();};
	self.state (34.0f, G->ad_fred_sfire4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_freddie.qc:133
void ad_fred_sfire4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire4);
	// void() ad_fred_sfire4 = [ $sfire4, ad_fred_sfire5 ] {ad_ai_face();};
	self.state (35.0f, G->ad_fred_sfire5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_freddie.qc:134
void ad_fred_sfire5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire5);
	// void() ad_fred_sfire5 = [ $sfire5, ad_fred_sfire6 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	self.state (36.0f, G->ad_fred_sfire6);
	qc::ad_ai_face (self);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:135
void ad_fred_sfire6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire6);
	// void() ad_fred_sfire6 = [ $sfire6, ad_fred_sfire7 ] {ad_ai_face();};
	self.state (37.0f, G->ad_fred_sfire7);
	qc::ad_ai_face (self);
}

// ad/ad_mon_freddie.qc:136
void ad_fred_sfire7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire7);
	// void() ad_fred_sfire7 = [ $sfire7, ad_fred_sfire8 ] {ad_ai_face();};
	self.state (38.0f, G->ad_fred_sfire8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_freddie.qc:137
void ad_fred_sfire8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire8);
	// void() ad_fred_sfire8 = [ $sfire8, ad_fred_sfire9 ] {ad_ai_face();
	self.state (39.0f, G->ad_fred_sfire9);
	qc::ad_ai_face (self);
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// self.ad_attack_chance = 4 + ad_skill*2;
	self.set (&qfields::ad_attack_chance, 4.0f + (G->ad_skill * 2.0f));
	// };
}

// ad/ad_mon_freddie.qc:146
void ad_fred_standfire (Ent self, glm::vec3 ad_weapofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_standfire);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// if (!self.enemy || self.enemy.health < 1) self.cnt = 10;
	t0 = QCPP_ENOT (self->enemy);
	if (!QI (t0))
	{
		t1 = QI (E (self->enemy)->health < 1.0f);
	}
	if (t0 || QF (t1))
	{
		self.set (&qfields::cnt, 10.0f);
		// else if (ad_visxray(self.enemy, ad_weapofs, '0 0 0', ad_FALSE))
	}
	else
	{
		t0 = qc::ad_visxray (self, self->enemy, ad_weapofs, glm::vec3 (0.0f, 0.0f, 0.0f), G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// self.cnt = self.cnt + 1;
			self.set (&qfields::cnt, self->cnt + 1.0f);
			// else self.cnt = 0;
		}
		else
		{
			self.set (&qfields::cnt, 0.0f);
			// if (self.cnt > self.ad_attack_chance) self.think = self.ad_th_charge;
		}
	}
	if (self->cnt > self->ad_attack_chance)
	{
		self.set (&qfields::think, self->ad_th_charge);
		// };
		return;
	}
	// else ad_fred_fireweapon(ad_weapofs);
	qc::ad_fred_fireweapon (self, ad_weapofs);
	// };
}

// ad/ad_mon_freddie.qc:169
void ad_fred_sfire9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire9);
	// void() ad_fred_sfire9 = [ $sfire9, ad_fred_sfire10 ] {ad_fred_standfire('45 -10 20');};
	self.state (40.0f, G->ad_fred_sfire10);
	qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 20.0f));
}

// ad/ad_mon_freddie.qc:170
void ad_fred_sfire10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire10);
	// void() ad_fred_sfire10 = [ $sfire10, ad_fred_sfire11 ] {ad_fred_standfire('45 -10 20');};
	self.state (41.0f, G->ad_fred_sfire11);
	qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 20.0f));
}

// ad/ad_mon_freddie.qc:171
void ad_fred_sfire11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire11);
	// void() ad_fred_sfire11 = [ $sfire11, ad_fred_sfire12 ] {ad_fred_standfire('45 -10 22');};
	self.state (42.0f, G->ad_fred_sfire12);
	qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 22.0f));
}

// ad/ad_mon_freddie.qc:172
void ad_fred_sfire12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire12);
	// void() ad_fred_sfire12 = [ $sfire12, ad_fred_sfire13 ] {ad_fred_standfire('45 -10 22');};
	self.state (43.0f, G->ad_fred_sfire13);
	qc::ad_fred_standfire (self, glm::vec3 (45.0f, -10.0f, 22.0f));
}

// ad/ad_mon_freddie.qc:173
void ad_fred_sfire13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire13);
	// void() ad_fred_sfire13 = [ $sfire13, ad_fred_sfire14 ] {ad_fred_standfire('45 -12 23');};
	self.state (44.0f, G->ad_fred_sfire14);
	qc::ad_fred_standfire (self, glm::vec3 (45.0f, -12.0f, 23.0f));
}

// ad/ad_mon_freddie.qc:174
void ad_fred_sfire14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire14);
	// void() ad_fred_sfire14 = [ $sfire14, ad_fred_sfire15 ] {ad_fred_standfire('42 -12 25');};
	self.state (45.0f, G->ad_fred_sfire15);
	qc::ad_fred_standfire (self, glm::vec3 (42.0f, -12.0f, 25.0f));
}

// ad/ad_mon_freddie.qc:175
void ad_fred_sfire15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire15);
	// void() ad_fred_sfire15 = [ $sfire15, ad_fred_sfire16 ] {ad_fred_standfire('42 -14 23');
	self.state (46.0f, G->ad_fred_sfire16);
	qc::ad_fred_standfire (self, glm::vec3 (42.0f, -14.0f, 23.0f));
	// if (self.health > 0 && ad_skill == ad_SKILL_EASY) self.think = self.ad_th_charge;};
	if ((self->health > 0.0f) && (G->ad_skill == G->cVR_OffHand))
	{
		self.set (&qfields::think, self->ad_th_charge);
	}
}

// ad/ad_mon_freddie.qc:178
void ad_fred_sfire16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire16);
	// void() ad_fred_sfire16 = [ $sfire16, ad_fred_sfire17 ] {ad_fred_standfire('38 -14 27');};
	self.state (47.0f, G->ad_fred_sfire17);
	qc::ad_fred_standfire (self, glm::vec3 (38.0f, -14.0f, 27.0f));
}

// ad/ad_mon_freddie.qc:179
void ad_fred_sfire17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire17);
	// void() ad_fred_sfire17 = [ $sfire17, ad_fred_sfire18 ] {ad_fred_standfire('38 -17 26');};
	self.state (48.0f, G->ad_fred_sfire18);
	qc::ad_fred_standfire (self, glm::vec3 (38.0f, -17.0f, 26.0f));
}

// ad/ad_mon_freddie.qc:180
void ad_fred_sfire18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire18);
	// void() ad_fred_sfire18 = [ $sfire18, ad_fred_sfire19 ] {ad_fred_standfire('36 -17 28');};
	self.state (49.0f, G->ad_fred_sfire19);
	qc::ad_fred_standfire (self, glm::vec3 (36.0f, -17.0f, 28.0f));
}

// ad/ad_mon_freddie.qc:181
void ad_fred_sfire19 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire19);
	// void() ad_fred_sfire19 = [ $sfire19, ad_fred_sfire20 ] {ad_fred_standfire('36 -17 26');
	self.state (50.0f, G->ad_fred_sfire20);
	qc::ad_fred_standfire (self, glm::vec3 (36.0f, -17.0f, 26.0f));
	// if (self.health > 0 && ad_skill == ad_SKILL_NORMAL) self.think = self.ad_th_charge;};
	if ((self->health > 0.0f) && (G->ad_skill == G->TRUE_))
	{
		self.set (&qfields::think, self->ad_th_charge);
	}
}

// ad/ad_mon_freddie.qc:184
void ad_fred_sfire20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire20);
	// void() ad_fred_sfire20 = [ $sfire20, ad_fred_sfire21 ] {ad_fred_standfire('30 -17 28');};
	self.state (51.0f, G->ad_fred_sfire21);
	qc::ad_fred_standfire (self, glm::vec3 (30.0f, -17.0f, 28.0f));
}

// ad/ad_mon_freddie.qc:185
void ad_fred_sfire21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire21);
	// void() ad_fred_sfire21 = [ $sfire21, ad_fred_sfire22 ] {ad_fred_standfire('30 -18 25');};
	self.state (52.0f, G->ad_fred_sfire22);
	qc::ad_fred_standfire (self, glm::vec3 (30.0f, -18.0f, 25.0f));
}

// ad/ad_mon_freddie.qc:186
void ad_fred_sfire22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire22);
	// void() ad_fred_sfire22 = [ $sfire22, ad_fred_sfire23 ] {ad_fred_standfire('25 -18 27');};
	self.state (53.0f, G->ad_fred_sfire23);
	qc::ad_fred_standfire (self, glm::vec3 (25.0f, -18.0f, 27.0f));
}

// ad/ad_mon_freddie.qc:187
void ad_fred_sfire23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire23);
	// void() ad_fred_sfire23 = [ $sfire23, ad_fred_sfire24 ] {ad_fred_standfire('25 -18 27');};
	self.state (54.0f, G->ad_fred_sfire24);
	qc::ad_fred_standfire (self, glm::vec3 (25.0f, -18.0f, 27.0f));
}

// ad/ad_mon_freddie.qc:190
void ad_fred_sfire24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire24);
	// void() ad_fred_sfire24 = [ $sfire24, ad_fred_sfire25 ] {};
	game::self ().state (55.0f, G->ad_fred_sfire25);
}

// ad/ad_mon_freddie.qc:191
void ad_fred_sfire25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire25);
	// void() ad_fred_sfire25 = [ $sfire25, ad_fred_sfire26 ] {};
	game::self ().state (56.0f, G->ad_fred_sfire26);
}

// ad/ad_mon_freddie.qc:192
void ad_fred_sfire26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire26);
	// void() ad_fred_sfire26 = [ $sfire26, ad_fred_sfire27 ] {};
	game::self ().state (57.0f, G->ad_fred_sfire27);
}

// ad/ad_mon_freddie.qc:193
void ad_fred_sfire27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_sfire27);
	// void() ad_fred_sfire27 = [ $sfire27, ad_fred_run ] {};
	game::self ().state (58.0f, G->ad_fred_run);
}

// ad/ad_mon_freddie.qc:200
void ad_fred_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_runframe);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy || self.enemy.health < 1) self.ad_attack_timer = ad_FALSE;
	t0 = QCPP_ENOT (E (G->self)->enemy);
	if (!QI (t0))
	{
		t1 = QI (E (E (G->self)->enemy)->health < 1.0f);
	}
	if (t0 || QF (t1))
	{
		game::self ().set (&qfields::ad_attack_timer, 0.0f);
	}
	// if (self.ad_attack_timer) self.frame = $rfire1 + self.ad_walkframe;
	if (E (G->self)->ad_attack_timer != 0.0f)
	{
		game::self ().set (&qfields::frame, 16.0f + E (G->self)->ad_walkframe);
		// else self.frame = $run1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	}
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			qc::ad_monster_idle_sound (game::self ());
			// else if (self.ad_walkframe == 1) ad_monster_footstep(ad_FALSE);
			break;
		case 1:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			// else if (self.ad_walkframe == 10) ad_monster_footstep(ad_FALSE);
			break;
		case 10:
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
			break;
	}
	// if (self.ad_walkframe == 0) {self.distance = 24;self.ad_attack_offset = '50 -20 32';}
	switch (qcpp_case (E (G->self)->ad_walkframe))
	{
		case 0:
			game::self ().set (&qfields::distance, 24.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (50.0f, -20.0f, 32.0f));
			// else if (self.ad_walkframe == 1) {self.distance = 19;self.ad_attack_offset = '43 -18 33';}
			break;
		case 1:
			game::self ().set (&qfields::distance, 19.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (43.0f, -18.0f, 33.0f));
			// else if (self.ad_walkframe == 2) {self.distance = 1;self.ad_attack_offset = '53 -20 27';}
			break;
		case 2:
			game::self ().set (&qfields::distance, 1.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (53.0f, -20.0f, 27.0f));
			// else if (self.ad_walkframe == 3) {self.distance = 2;self.ad_attack_offset = '47 -19 31';}
			break;
		case 3:
			game::self ().set (&qfields::distance, 2.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -19.0f, 31.0f));
			// else if (self.ad_walkframe == 4) {self.distance = 5;self.ad_attack_offset = '54 -17 29';}
			break;
		case 4:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (54.0f, -17.0f, 29.0f));
			// else if (self.ad_walkframe == 5) {self.distance = 10;self.ad_attack_offset = '47 -17 35';}
			break;
		case 5:
			game::self ().set (&qfields::distance, 10.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -17.0f, 35.0f));
			// else if (self.ad_walkframe == 6) {self.distance = 5;self.ad_attack_offset = '53 -15 32';}
			break;
		case 6:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (53.0f, -15.0f, 32.0f));
			// else if (self.ad_walkframe == 7) {self.distance = 5;self.ad_attack_offset = '47 -15 36';}
			break;
		case 7:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -15.0f, 36.0f));
			// else if (self.ad_walkframe == 8) {self.distance = 24;self.ad_attack_offset = '50 -13 32';}
			break;
		case 8:
			game::self ().set (&qfields::distance, 24.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (50.0f, -13.0f, 32.0f));
			// else if (self.ad_walkframe == 9) {self.distance = 19;self.ad_attack_offset = '46 -15 33';}
			break;
		case 9:
			game::self ().set (&qfields::distance, 19.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (46.0f, -15.0f, 33.0f));
			// else if (self.ad_walkframe == 10) {self.distance = 1;self.ad_attack_offset = '51 -14 33';}
			break;
		case 10:
			game::self ().set (&qfields::distance, 1.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (51.0f, -14.0f, 33.0f));
			// else if (self.ad_walkframe == 11) {self.distance = 2;self.ad_attack_offset = '47 -14 32';}
			break;
		case 11:
			game::self ().set (&qfields::distance, 2.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -14.0f, 32.0f));
			// else if (self.ad_walkframe == 12) {self.distance = 5;self.ad_attack_offset = '52 -14 33';}
			break;
		case 12:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (52.0f, -14.0f, 33.0f));
			// else if (self.ad_walkframe == 13) {self.distance = 10;self.ad_attack_offset = '47 -14 36';}
			break;
		case 13:
			game::self ().set (&qfields::distance, 10.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (47.0f, -14.0f, 36.0f));
			// else if (self.ad_walkframe == 14) {self.distance = 5;self.ad_attack_offset = '49 -14 35';}
			break;
		case 14:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (49.0f, -14.0f, 35.0f));
			// else if (self.ad_walkframe == 15) {self.distance = 5;self.ad_attack_offset = '45 -15 34';}
			break;
		case 15:
			game::self ().set (&qfields::distance, 5.0f);
			game::self ().set (&qfields::ad_attack_offset, glm::vec3 (45.0f, -15.0f, 34.0f));
			break;
	}
	// if (self.ad_attack_timer) {
	if (E (G->self)->ad_attack_timer != 0.0f)
	{
		// ad_ai_face();
		qc::ad_ai_face (game::self ());
		// self.cnt = self.cnt + 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt + 1.0f);
		// if (self.cnt > 2) self.ad_attack_timer = ad_FALSE;
		if (E (G->self)->cnt > 2.0f)
		{
			game::self ().set (&qfields::ad_attack_timer, 0.0f);
			// else ad_fred_fireweapon(self.ad_attack_offset);
		}
		else
		{
			qc::ad_fred_fireweapon (game::self (), E (G->self)->ad_attack_offset);
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 15) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 15.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_fred_runframe;
	game::self ().set (&qfields::think, G->ad_fred_runframe);
	// ad_ai_run(self.distance);
	qc::ad_ai_run (E (G->self)->distance);
	// };
}

// ad/ad_mon_freddie.qc:251
void ad_fred_run ()
{
	const FnFrame frame (fnum::ad_fred_run);
	// void() ad_fred_run = { self.ad_walkframe = 0; ad_fred_runframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_fred_runframe ();
}

// ad/ad_mon_freddie.qc:257
void ad_fred_blade (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_blade);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_damagebreakable(20);       // Damage any breakables
	qc::ad_ai_damagebreakable (20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL), ad_side != 0, ad_FALSE)) return; // Too far away // AD support: reach and melee arc
	F (OFS_RETURN) = qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t0 = QI (qc::VR_MeleeBlow (game::self (), F (OFS_RETURN), float (ad_side != 0.0f), G->cVR_OffHand));
	if (!t0)
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		return;
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// sound (self, ad_CHAN_WEAPON, "freddie/mangle.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::freddie_mangle_wav, 1.0f, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 15;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 15.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_freddie.qc:283
void ad_fred_bswing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing1);
	// void() ad_fred_bswing1 = [ $bswing1, ad_fred_bswing2 ] {ad_ai_faceforward(20);
	self.state (98.0f, G->ad_fred_bswing2);
	qc::ad_ai_faceforward (self, 20.0f);
	// sound (self, ad_CHAN_WEAPON, "freddie/sawstart.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::freddie_sawstart_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_freddie.qc:285
void ad_fred_bswing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing2);
	// void() ad_fred_bswing2 = [ $bswing2, ad_fred_bswing3 ] {ad_ai_faceforward(12);};
	self.state (99.0f, G->ad_fred_bswing3);
	qc::ad_ai_faceforward (self, 12.0f);
}

// ad/ad_mon_freddie.qc:286
void ad_fred_bswing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing3);
	// void() ad_fred_bswing3 = [ $bswing3, ad_fred_bswing4 ] {ad_ai_faceforward(4);};
	self.state (100.0f, G->ad_fred_bswing4);
	qc::ad_ai_faceforward (self, 4.0f);
}

// ad/ad_mon_freddie.qc:287
void ad_fred_bswing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing4);
	// void() ad_fred_bswing4 = [ $bswing4, ad_fred_bswing5 ] {ad_ai_faceforward(2);ad_monster_footstep(ad_FALSE);};
	self.state (101.0f, G->ad_fred_bswing5);
	qc::ad_ai_faceforward (self, 2.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:288
void ad_fred_bswing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing5);
	// void() ad_fred_bswing5 = [ $bswing5, ad_fred_bswing6 ] {ad_ai_faceforward(6);ad_fred_blade(200);};
	game::self ().state (102.0f, G->ad_fred_bswing6);
	qc::ad_ai_faceforward (game::self (), 6.0f);
	qc::ad_fred_blade (200.0f);
}

// ad/ad_mon_freddie.qc:289
void ad_fred_bswing6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing6);
	// void() ad_fred_bswing6 = [ $bswing6, ad_fred_bswing7 ] {ad_ai_faceforward(4);};
	self.state (103.0f, G->ad_fred_bswing7);
	qc::ad_ai_faceforward (self, 4.0f);
}

// ad/ad_mon_freddie.qc:290
void ad_fred_bswing7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing7);
	// void() ad_fred_bswing7 = [ $bswing7, ad_fred_bswing8 ] {ad_ai_faceforward(4);};
	self.state (104.0f, G->ad_fred_bswing8);
	qc::ad_ai_faceforward (self, 4.0f);
}

// ad/ad_mon_freddie.qc:291
void ad_fred_bswing8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing8);
	// void() ad_fred_bswing8 = [ $bswing8, ad_fred_bswing9 ] {ad_ai_faceforward(8);};
	self.state (105.0f, G->ad_fred_bswing9);
	qc::ad_ai_faceforward (self, 8.0f);
}

// ad/ad_mon_freddie.qc:292
void ad_fred_bswing9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing9);
	// void() ad_fred_bswing9 = [ $bswing9, ad_fred_bswing10 ] {ad_ai_faceforward(8);ad_monster_footstep(ad_FALSE);};
	self.state (106.0f, G->ad_fred_bswing10);
	qc::ad_ai_faceforward (self, 8.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:293
void ad_fred_bswing10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing10);
	// void() ad_fred_bswing10 = [ $bswing10, ad_fred_bswing11 ] {ad_ai_faceforward(8);};
	self.state (107.0f, G->ad_fred_bswing11);
	qc::ad_ai_faceforward (self, 8.0f);
}

// ad/ad_mon_freddie.qc:294
void ad_fred_bswing11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing11);
	// void() ad_fred_bswing11 = [ $bswing11, ad_fred_bswing12 ] {ad_ai_faceforward(8);};
	self.state (108.0f, G->ad_fred_bswing12);
	qc::ad_ai_faceforward (self, 8.0f);
}

// ad/ad_mon_freddie.qc:295
void ad_fred_bswing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing12);
	// void() ad_fred_bswing12 = [ $bswing12, ad_fred_bswing13 ] {ad_ai_faceforward(12);};
	self.state (109.0f, G->ad_fred_bswing13);
	qc::ad_ai_faceforward (self, 12.0f);
}

// ad/ad_mon_freddie.qc:296
void ad_fred_bswing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing13);
	// void() ad_fred_bswing13 = [ $bswing13, ad_fred_bswing14 ] {ad_ai_faceforward(10);};
	self.state (110.0f, G->ad_fred_bswing14);
	qc::ad_ai_faceforward (self, 10.0f);
}

// ad/ad_mon_freddie.qc:297
void ad_fred_bswing14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_bswing14);
	// void() ad_fred_bswing14 = [ $bswing14, ad_fred_run ] {ad_ai_faceforward(10);};
	self.state (111.0f, G->ad_fred_run);
	qc::ad_ai_faceforward (self, 10.0f);
}

// ad/ad_mon_freddie.qc:301
void ad_fred_fswing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing1);
	// void() ad_fred_fswing1 = [ $fswing1, ad_fred_fswing2 ] {ad_ai_faceforward(8);
	self.state (77.0f, G->ad_fred_fswing2);
	qc::ad_ai_faceforward (self, 8.0f);
	// sound (self, ad_CHAN_WEAPON, "freddie/sawstart.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::freddie_sawstart_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_freddie.qc:303
void ad_fred_fswing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing2);
	// void() ad_fred_fswing2 = [ $fswing2, ad_fred_fswing3 ] {ad_ai_faceforward(16); ad_monster_footstep(ad_FALSE);};
	self.state (78.0f, G->ad_fred_fswing3);
	qc::ad_ai_faceforward (self, 16.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:304
void ad_fred_fswing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing3);
	// void() ad_fred_fswing3 = [ $fswing3, ad_fred_fswing4 ] {ad_ai_faceforward(10);
	self.state (79.0f, G->ad_fred_fswing4);
	qc::ad_ai_faceforward (self, 10.0f);
	// self.nextthink = time + 0.09;};
	self.set (&qfields::nextthink, G->time + 0.0900000036f);
}

// ad/ad_mon_freddie.qc:306
void ad_fred_fswing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing4);
	// void() ad_fred_fswing4 = [ $fswing4, ad_fred_fswing5 ] {ad_ai_faceforward(4);
	self.state (80.0f, G->ad_fred_fswing5);
	qc::ad_ai_faceforward (self, 4.0f);
	// self.nextthink = time + 0.08; ad_monster_footstep(ad_FALSE);};
	self.set (&qfields::nextthink, G->time + 0.0799999982f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:308
void ad_fred_fswing5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing5);
	// void() ad_fred_fswing5 = [ $fswing5, ad_fred_fswing6 ] {ad_ai_faceforward(2);
	self.state (81.0f, G->ad_fred_fswing6);
	qc::ad_ai_faceforward (self, 2.0f);
	// self.nextthink = time + 0.07;};
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
}

// ad/ad_mon_freddie.qc:310
void ad_fred_fswing6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing6);
	// void() ad_fred_fswing6 = [ $fswing6, ad_fred_fswing7 ] {ad_ai_faceforward(1);
	self.state (82.0f, G->ad_fred_fswing7);
	qc::ad_ai_faceforward (self, 1.0f);
	// self.nextthink = time + 0.07;};
	self.set (&qfields::nextthink, G->time + 0.0700000003f);
}

// ad/ad_mon_freddie.qc:312
void ad_fred_fswing7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing7);
	// void() ad_fred_fswing7 = [ $fswing7, ad_fred_fswing8 ] {ad_ai_faceforward(1);
	self.state (83.0f, G->ad_fred_fswing8);
	qc::ad_ai_faceforward (self, 1.0f);
	// self.nextthink = time + 0.06;};
	self.set (&qfields::nextthink, G->time + 0.0599999987f);
}

// ad/ad_mon_freddie.qc:314
void ad_fred_fswing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing8);
	// void() ad_fred_fswing8 = [ $fswing8, ad_fred_fswing9 ] {ad_ai_faceforward(2);ad_fred_blade(-200);
	game::self ().state (84.0f, G->ad_fred_fswing9);
	qc::ad_ai_faceforward (game::self (), 2.0f);
	qc::ad_fred_blade (-200.0f);
	// self.nextthink = time + 0.05;};
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_mon_freddie.qc:316
void ad_fred_fswing9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing9);
	// void() ad_fred_fswing9 = [ $fswing9, ad_fred_fswing10 ] {ad_ai_faceforward(2);};
	self.state (85.0f, G->ad_fred_fswing10);
	qc::ad_ai_faceforward (self, 2.0f);
}

// ad/ad_mon_freddie.qc:317
void ad_fred_fswing10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing10);
	// void() ad_fred_fswing10 = [ $fswing10, ad_fred_fswing11 ] {ad_ai_faceforward(2);};
	self.state (86.0f, G->ad_fred_fswing11);
	qc::ad_ai_faceforward (self, 2.0f);
}

// ad/ad_mon_freddie.qc:318
void ad_fred_fswing11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswing11);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_fred_fswing11 = [ $fswing11, ad_fred_fswinge1 ] {
	game::self ().state (87.0f, G->ad_fred_fswinge1);
	// if (self.enemy && self.enemy.health > 1 && self.health > 0) {
	t0 = self->enemy.ofs ();
	if (t0)
	{
		t1 = QI (E (self->enemy)->health > 1.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (self->health > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// if (ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL)) self.think = ad_fred_bswing1;
		t0 = QI (qc::ad_ai_checkmelee (self, self->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f);
		if (t0)
		{
			self.set (&qfields::think, G->ad_fred_bswing1);
		}
		// };
	}
}

// ad/ad_mon_freddie.qc:328
void ad_fred_fswinge1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge1);
	// void() ad_fred_fswinge1 = [ $fswinge1, ad_fred_fswinge2 ] {ad_ai_faceforward(2);};
	self.state (88.0f, G->ad_fred_fswinge2);
	qc::ad_ai_faceforward (self, 2.0f);
}

// ad/ad_mon_freddie.qc:329
void ad_fred_fswinge2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge2);
	// void() ad_fred_fswinge2 = [ $fswinge2, ad_fred_fswinge3 ] {ad_ai_faceforward(2);};
	self.state (89.0f, G->ad_fred_fswinge3);
	qc::ad_ai_faceforward (self, 2.0f);
}

// ad/ad_mon_freddie.qc:330
void ad_fred_fswinge3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge3);
	// void() ad_fred_fswinge3 = [ $fswinge3, ad_fred_fswinge4 ] {ad_ai_faceforward(3);};
	self.state (90.0f, G->ad_fred_fswinge4);
	qc::ad_ai_faceforward (self, 3.0f);
}

// ad/ad_mon_freddie.qc:331
void ad_fred_fswinge4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge4);
	// void() ad_fred_fswinge4 = [ $fswinge4, ad_fred_fswinge5 ] {ad_ai_faceforward(4);};
	self.state (91.0f, G->ad_fred_fswinge5);
	qc::ad_ai_faceforward (self, 4.0f);
}

// ad/ad_mon_freddie.qc:332
void ad_fred_fswinge5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge5);
	// void() ad_fred_fswinge5 = [ $fswinge5, ad_fred_fswinge6 ] {ad_ai_faceforward(8);};
	self.state (92.0f, G->ad_fred_fswinge6);
	qc::ad_ai_faceforward (self, 8.0f);
}

// ad/ad_mon_freddie.qc:333
void ad_fred_fswinge6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge6);
	// void() ad_fred_fswinge6 = [ $fswinge6, ad_fred_fswinge7 ] {ad_ai_faceforward(12);};
	self.state (93.0f, G->ad_fred_fswinge7);
	qc::ad_ai_faceforward (self, 12.0f);
}

// ad/ad_mon_freddie.qc:334
void ad_fred_fswinge7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge7);
	// void() ad_fred_fswinge7 = [ $fswinge7, ad_fred_fswinge8 ] {ad_ai_faceforward(16);};
	self.state (94.0f, G->ad_fred_fswinge8);
	qc::ad_ai_faceforward (self, 16.0f);
}

// ad/ad_mon_freddie.qc:335
void ad_fred_fswinge8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge8);
	// void() ad_fred_fswinge8 = [ $fswinge8, ad_fred_fswinge9 ] {ad_ai_faceforward(12);};
	self.state (95.0f, G->ad_fred_fswinge9);
	qc::ad_ai_faceforward (self, 12.0f);
}

// ad/ad_mon_freddie.qc:336
void ad_fred_fswinge9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge9);
	// void() ad_fred_fswinge9 = [ $fswinge9, ad_fred_fswinge10 ] {ad_ai_faceforward(16);};
	self.state (96.0f, G->ad_fred_fswinge10);
	qc::ad_ai_faceforward (self, 16.0f);
}

// ad/ad_mon_freddie.qc:337
void ad_fred_fswinge10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_fswinge10);
	// void() ad_fred_fswinge10 = [ $fswinge10, ad_fred_run ] {
	self.state (97.0f, G->ad_fred_run);
	// ad_ai_faceforward(16);ad_monster_footstep(ad_FALSE);};
	qc::ad_ai_faceforward (self, 16.0f);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_freddie.qc:341
void ad_fred_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain1);
	// void() ad_fred_pain1 = [ $pain1, ad_fred_pain2 ] {};
	game::self ().state (60.0f, G->ad_fred_pain2);
}

// ad/ad_mon_freddie.qc:342
void ad_fred_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain2);
	// void() ad_fred_pain2 = [ $pain2, ad_fred_pain3 ] {ad_ai_pain(10);};
	game::self ().state (61.0f, G->ad_fred_pain3);
	qc::ad_ai_pain (game::self (), 10.0f);
}

// ad/ad_mon_freddie.qc:343
void ad_fred_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain3);
	// void() ad_fred_pain3 = [ $pain3, ad_fred_pain4 ] {ad_ai_pain(9);};
	game::self ().state (62.0f, G->ad_fred_pain4);
	qc::ad_ai_pain (game::self (), 9.0f);
}

// ad/ad_mon_freddie.qc:344
void ad_fred_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain4);
	// void() ad_fred_pain4 = [ $pain4, ad_fred_pain5 ] {ad_ai_pain(4);};
	game::self ().state (63.0f, G->ad_fred_pain5);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_freddie.qc:345
void ad_fred_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain5);
	// void() ad_fred_pain5 = [ $pain5, ad_fred_pain6 ] {};
	game::self ().state (64.0f, G->ad_fred_pain6);
}

// ad/ad_mon_freddie.qc:346
void ad_fred_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain6);
	// void() ad_fred_pain6 = [ $pain6, ad_fred_pain7 ] {};
	game::self ().state (65.0f, G->ad_fred_pain7);
}

// ad/ad_mon_freddie.qc:347
void ad_fred_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain7);
	// void() ad_fred_pain7 = [ $pain7, ad_fred_pain8 ] {};
	game::self ().state (66.0f, G->ad_fred_pain8);
}

// ad/ad_mon_freddie.qc:348
void ad_fred_pain8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain8);
	// void() ad_fred_pain8 = [ $pain8, ad_fred_pain9 ] {};
	game::self ().state (67.0f, G->ad_fred_pain9);
}

// ad/ad_mon_freddie.qc:349
void ad_fred_pain9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain9);
	// void() ad_fred_pain9 = [ $pain9, ad_fred_pain10 ] {};
	game::self ().state (68.0f, G->ad_fred_pain10);
}

// ad/ad_mon_freddie.qc:350
void ad_fred_pain10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain10);
	// void() ad_fred_pain10 = [ $pain10, ad_fred_pain11 ] {};
	game::self ().state (69.0f, G->ad_fred_pain11);
}

// ad/ad_mon_freddie.qc:351
void ad_fred_pain11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain11);
	// void() ad_fred_pain11 = [ $pain11, ad_fred_pain12 ] {};
	game::self ().state (70.0f, G->ad_fred_pain12);
}

// ad/ad_mon_freddie.qc:352
void ad_fred_pain12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain12);
	// void() ad_fred_pain12 = [ $pain12, ad_fred_run ] {};
	game::self ().state (71.0f, G->ad_fred_run);
}

// ad/ad_mon_freddie.qc:355
void ad_fred_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_painb1);
	// void() ad_fred_painb1 = [ $painb1, ad_fred_painb2 ] {};
	game::self ().state (72.0f, G->ad_fred_painb2);
}

// ad/ad_mon_freddie.qc:356
void ad_fred_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_painb2);
	// void() ad_fred_painb2 = [ $painb2, ad_fred_painb3 ] {};
	game::self ().state (73.0f, G->ad_fred_painb3);
}

// ad/ad_mon_freddie.qc:357
void ad_fred_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_painb3);
	// void() ad_fred_painb3 = [ $painb3, ad_fred_painb4 ] {};
	game::self ().state (74.0f, G->ad_fred_painb4);
}

// ad/ad_mon_freddie.qc:358
void ad_fred_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_painb4);
	// void() ad_fred_painb4 = [ $painb4, ad_fred_painb5 ] {};
	game::self ().state (75.0f, G->ad_fred_painb5);
}

// ad/ad_mon_freddie.qc:359
void ad_fred_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_painb5);
	// void() ad_fred_painb5 = [ $painb5, ad_fred_run ] {};
	game::self ().state (76.0f, G->ad_fred_run);
}

// ad/ad_mon_freddie.qc:363
void ad_fred_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_pain);
	float t0, t1;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// self.ad_pain_finished = time + 2 + random()*2;
			t0 = G->time + 2.0f;
			t1 = qbi::random () * 2.0f;
			t0 = t0 + t1;
			self.set (&qfields::ad_pain_finished, t0);
			// ad_fred_painb1();
			qc::ad_fred_painb1 ();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 3 + random()*2;
			t0 = G->time + 3.0f;
			t1 = qbi::random () * 2.0f;
			t0 = t0 + t1;
			self.set (&qfields::ad_pain_finished, t0);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_fred_pain1();
			qc::ad_fred_pain1 ();
		}
		// };
	}
}

// ad/ad_mon_freddie.qc:387
void ad_fred_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death1);
	// void() ad_fred_death1 = [ $death1, ad_fred_death2 ] {};
	game::self ().state (112.0f, G->ad_fred_death2);
}

// ad/ad_mon_freddie.qc:388
void ad_fred_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death2);
	// void() ad_fred_death2 = [ $death2, ad_fred_death3 ] {ad_monster_check_gib();};
	game::self ().state (113.0f, G->ad_fred_death3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_freddie.qc:389
void ad_fred_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death3);
	// void() ad_fred_death3 = [ $death3, ad_fred_death4 ] {ad_monster_check_gib();
	game::self ().state (114.0f, G->ad_fred_death4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_freddie.qc:391
void ad_fred_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death4);
	// void() ad_fred_death4 = [ $death4, ad_fred_death5 ] {};
	game::self ().state (115.0f, G->ad_fred_death5);
}

// ad/ad_mon_freddie.qc:392
void ad_fred_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death5);
	// void() ad_fred_death5 = [ $death5, ad_fred_death6 ] {};
	game::self ().state (116.0f, G->ad_fred_death6);
}

// ad/ad_mon_freddie.qc:393
void ad_fred_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death6);
	// void() ad_fred_death6 = [ $death6, ad_fred_death7 ] {};
	game::self ().state (117.0f, G->ad_fred_death7);
}

// ad/ad_mon_freddie.qc:394
void ad_fred_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death7);
	// void() ad_fred_death7 = [ $death7, ad_fred_death8 ] {};
	game::self ().state (118.0f, G->ad_fred_death8);
}

// ad/ad_mon_freddie.qc:395
void ad_fred_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death8);
	// void() ad_fred_death8 = [ $death8, ad_fred_death9 ] {};
	game::self ().state (119.0f, G->ad_fred_death9);
}

// ad/ad_mon_freddie.qc:396
void ad_fred_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death9);
	// void() ad_fred_death9 = [ $death9, ad_fred_death10 ] {};
	game::self ().state (120.0f, G->ad_fred_death10);
}

// ad/ad_mon_freddie.qc:397
void ad_fred_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death10);
	// void() ad_fred_death10 = [ $death10, ad_fred_death11 ] {};
	game::self ().state (121.0f, G->ad_fred_death11);
}

// ad/ad_mon_freddie.qc:398
void ad_fred_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death11);
	// void() ad_fred_death11 = [ $death11, ad_fred_death12 ] {};
	game::self ().state (122.0f, G->ad_fred_death12);
}

// ad/ad_mon_freddie.qc:399
void ad_fred_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death12);
	// void() ad_fred_death12 = [ $death12, ad_fred_death13 ] {};
	game::self ().state (123.0f, G->ad_fred_death13);
}

// ad/ad_mon_freddie.qc:400
void ad_fred_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death13);
	// void() ad_fred_death13 = [ $death13, ad_fred_death14 ] {};
	game::self ().state (124.0f, G->ad_fred_death14);
}

// ad/ad_mon_freddie.qc:401
void ad_fred_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death14);
	// void() ad_fred_death14 = [ $death14, ad_fred_death15 ] {};
	game::self ().state (125.0f, G->ad_fred_death15);
}

// ad/ad_mon_freddie.qc:402
void ad_fred_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death15);
	// void() ad_fred_death15 = [ $death15, ad_fred_death16 ] {};
	game::self ().state (126.0f, G->ad_fred_death16);
}

// ad/ad_mon_freddie.qc:403
void ad_fred_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death16);
	// void() ad_fred_death16 = [ $death16, ad_fred_death17 ] {};
	game::self ().state (127.0f, G->ad_fred_death17);
}

// ad/ad_mon_freddie.qc:404
void ad_fred_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death17);
	// void() ad_fred_death17 = [ $death17, ad_fred_death18 ] {};
	game::self ().state (128.0f, G->ad_fred_death18);
}

// ad/ad_mon_freddie.qc:405
void ad_fred_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death18);
	// void() ad_fred_death18 = [ $death18, ad_fred_death19 ] {};
	game::self ().state (129.0f, G->ad_fred_death19);
}

// ad/ad_mon_freddie.qc:406
void ad_fred_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death19);
	// void() ad_fred_death19 = [ $death19, ad_fred_death20 ] {};
	game::self ().state (130.0f, G->ad_fred_death20);
}

// ad/ad_mon_freddie.qc:407
void ad_fred_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death20);
	// void() ad_fred_death20 = [ $death20, ad_fred_death21 ] {};
	game::self ().state (131.0f, G->ad_fred_death21);
}

// ad/ad_mon_freddie.qc:408
void ad_fred_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death21);
	// void() ad_fred_death21 = [ $death21, ad_fred_death22 ] {};
	game::self ().state (132.0f, G->ad_fred_death22);
}

// ad/ad_mon_freddie.qc:409
void ad_fred_death22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death22);
	// void() ad_fred_death22 = [ $death22, ad_fred_death23 ] {};
	game::self ().state (133.0f, G->ad_fred_death23);
}

// ad/ad_mon_freddie.qc:410
void ad_fred_death23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death23);
	// void() ad_fred_death23 = [ $death23, ad_fred_death24 ] {};
	game::self ().state (134.0f, G->ad_fred_death24);
}

// ad/ad_mon_freddie.qc:411
void ad_fred_death24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death24);
	// void() ad_fred_death24 = [ $death24, ad_fred_death25 ] {};
	game::self ().state (135.0f, G->ad_fred_death25);
}

// ad/ad_mon_freddie.qc:412
void ad_fred_death25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death25);
	// void() ad_fred_death25 = [ $death25, ad_fred_death26 ] {};
	game::self ().state (136.0f, G->ad_fred_death26);
}

// ad/ad_mon_freddie.qc:413
void ad_fred_death26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death26);
	// void() ad_fred_death26 = [ $death26, ad_fred_death27 ] {};
	game::self ().state (137.0f, G->ad_fred_death27);
}

// ad/ad_mon_freddie.qc:414
void ad_fred_death27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death27);
	// void() ad_fred_death27 = [ $death27, ad_fred_death28 ] {};
	game::self ().state (138.0f, G->ad_fred_death28);
}

// ad/ad_mon_freddie.qc:415
void ad_fred_death28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death28);
	// void() ad_fred_death28 = [ $death28, ad_fred_death29 ] {};
	game::self ().state (139.0f, G->ad_fred_death29);
}

// ad/ad_mon_freddie.qc:416
void ad_fred_death29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death29);
	// void() ad_fred_death29 = [ $death29, ad_fred_death30 ] {};
	game::self ().state (140.0f, G->ad_fred_death30);
}

// ad/ad_mon_freddie.qc:417
void ad_fred_death30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death30);
	// void() ad_fred_death30 = [ $death30, ad_fred_death31 ] {};
	game::self ().state (141.0f, G->ad_fred_death31);
}

// ad/ad_mon_freddie.qc:418
void ad_fred_death31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death31);
	// void() ad_fred_death31 = [ $death31, ad_fred_death32 ] {};
	game::self ().state (142.0f, G->ad_fred_death32);
}

// ad/ad_mon_freddie.qc:419
void ad_fred_death32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death32);
	// void() ad_fred_death32 = [ $death32, ad_fred_death33 ] {};
	game::self ().state (143.0f, G->ad_fred_death33);
}

// ad/ad_mon_freddie.qc:420
void ad_fred_death33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death33);
	// void() ad_fred_death33 = [ $death33, ad_fred_death34 ] {};
	game::self ().state (144.0f, G->ad_fred_death34);
}

// ad/ad_mon_freddie.qc:421
void ad_fred_death34 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death34);
	// void() ad_fred_death34 = [ $death34, ad_fred_death35 ] {ad_monster_death_postcheck();};
	self.state (145.0f, G->ad_fred_death35);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_freddie.qc:422
void ad_fred_death35 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_death35);
	// void() ad_fred_death35 = [ $death35, ad_fred_death35 ] {ad_monster_deadbody_check();};
	self.state (146.0f, G->ad_fred_death35);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_freddie.qc:426
void ad_fred_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_explode);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide (G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	game::self ().set (&qfields::max_health, G->CONTENT_WATER_);
	// self.health = -100;
	game::self ().set (&qfields::health, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound2);
	qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
	                       E (G->self)->origin,
	                       Str (QI (E (G->self)->ad_death_sound2.bits ())));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke (E (G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 4.0f, QF (t0));
	// ad_ThrowGib(5, 2 + rint(random()*4));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 4.0f));
	qc::ad_ThrowGib (game::self (), 5.0f, QF (t0));
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib (game::self (), 25.0f, 1.0f);
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	game::self ().set (&qfields::ad_gibtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(11, 1 + rint(random()*2));
	t0 = QI (1.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 11.0f, QF (t0));
	// ad_ThrowGib(12, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 12.0f, QF (t0));
	// ad_ThrowGib(13, 2 + rint(random()*2));
	t0 = QI (2.0f + qbi::rint (qbi::random () * 2.0f));
	qc::ad_ThrowGib (game::self (), 13.0f, QF (t0));
	// };
}

// ad/ad_mon_freddie.qc:459
void ad_fred_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fred_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// ad_fred_death1 ();
		qc::ad_fred_death1 ();
	}
	// };
}

// ad/ad_mon_freddie.qc:474
void ad_monster_freddie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_freddie);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_freddie.mdl";   // was edie.mdl
	self.set (&qfields::mdl, qstr::progs_mon_freddie_mdl);
	// self.ad_headmdl = "progs/h_ogre.mdl";   // ID ogre
	self.set (&qfields::ad_headmdl, qstr::progs_h_ogre_mdl);
	// self.ad_gib1mdl = "progs/gib_freddiejunk.mdl"; // wreckage.mdl
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_freddiejunk_mdl);
	// self.ad_gib2mdl = "progs/gib_metal1.mdl";  // Breakable metal
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_metal1_mdl);
	// self.ad_gib3mdl = "progs/gib_metal3.mdl";  // Breakable metal
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_metal3_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);  // ID Ogre head
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);  // Multiple chunks of junk
	bi::precache_model (self->ad_gib1mdl);
	// self.ad_gib1frame = 3;     // 4 frames choose from
	self.set (&qfields::ad_gib1frame, 3.0f);
	// precache_model (self.ad_gib2mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);  // Generic metal1_2
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_idle_sound = "freddie/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::freddie_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound("freddie/sawstart.wav");
	bi::precache_sound (qstr::freddie_sawstart_wav);
	// precache_sound("freddie/mangle.wav");
	bi::precache_sound (qstr::freddie_mangle_wav);
	// precache_model (ad_MODEL_PROJ_NGRED);
	bi::precache_model (Str (G->ad_MODEL_PROJ_NGRED));
	// precache_sound("freddie/stfire.wav");
	bi::precache_sound (qstr::freddie_stfire_wav);
	// if (self.spawnflags & ad_MON_FREDDIE_LASER) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model (ad_MODEL_PROJ_LASER);
		bi::precache_model (Str (G->ad_MODEL_PROJ_LASER));
		// precache_sound (ad_SOUND_LASER_FIRE);
		bi::precache_sound (Str (G->ad_SOUND_LASER_FIRE));
		// precache_sound (ad_SOUND_LASER_HIT);
		bi::precache_sound (Str (G->ad_SOUND_LASER_HIT));
	}
	// self.ad_death_sound = "freddie/death.wav";
	self.set (&qfields::ad_death_sound, qstr::freddie_death_wav);
	// self.ad_death_sound2 = "freddie/explode_major.wav";
	self.set (&qfields::ad_death_sound2, qstr::freddie_explode_major_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// self.ad_pain_sound = "freddie/pain.wav";
	self.set (&qfields::ad_pain_sound, qstr::freddie_pain_wav);
	// self.ad_pain_sound2 = "freddie/painshrt.wav";
	self.set (&qfields::ad_pain_sound2, qstr::freddie_painshrt_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_sight_sound = "freddie/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::freddie_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_GIANT;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->FL_CLIENT_);
	}
	// if (self.health < 1) self.health = 500;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 500.0f);
	}
	// self.ad_gibhealth = -80;    // Hard to gib
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;    // takes alot to pain
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_longanim = ad_FALSE;   // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// if (!self.ad_infightextra) self.ad_infightextra = 2; // 2x infighting dmg
	if (!QI (self->ad_infightextra))
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_meleerange = ad_MONAI_MELEEFREDDIE; // Blade range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_FREDDIE;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->IID_ANTIGRAV_);
	}
	// self.ad_pain_timeout = 2;    // High pain threshold
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_offset = '0 0 0';  // Run + Gun vector
	self.set (&qfields::ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_poisonous = ad_FALSE;    // Robots are not poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was exterminated by Freddie\n";
	self.set (&qfields::ad_deathstring, qstr::was_exterminated_by_freddie_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_stepc1 = "freddie/step.wav";
	self.set (&qfields::ad_stepc1, qstr::freddie_step_wav);
	// self.ad_stepc2 = "freddie/step2.wav";
	self.set (&qfields::ad_stepc2, qstr::freddie_step2_wav);
	// self.ad_stepc3 = "freddie/step.wav";
	self.set (&qfields::ad_stepc3, qstr::freddie_step_wav);
	// self.ad_stepc4 = "freddie/step2.wav";
	self.set (&qfields::ad_stepc4, qstr::freddie_step2_wav);
	// self.ad_stepc5 = "freddie/step3.wav";
	self.set (&qfields::ad_stepc5, qstr::freddie_step3_wav);
	// precache_sound (self.ad_stepc1);
	bi::precache_sound (self->ad_stepc1);
	// precache_sound (self.ad_stepc2);
	bi::precache_sound (self->ad_stepc2);
	// precache_sound (self.ad_stepc5);
	bi::precache_sound (self->ad_stepc5);
	// self.ad_steptype = ad_FS_TYPECUSTOM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_th_checkattack = ad_FreddieCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_FreddieCheckAttack);
	// self.ad_th_stand = ad_fred_stand1;
	self.set (&qfields::ad_th_stand, G->ad_fred_stand1);
	// self.ad_th_walk = ad_fred_walk1;
	self.set (&qfields::ad_th_walk, G->ad_fred_walk1);
	// self.ad_th_run = ad_fred_run;
	self.set (&qfields::ad_th_run, G->ad_fred_run);
	// self.ad_th_melee = ad_fred_fswing1;  // Blade arm
	self.set (&qfields::ad_th_melee, G->ad_fred_fswing1);
	// self.ad_th_missile = ad_fred_sfire1;  // Spike/Laser bolts
	self.set (&qfields::ad_th_missile, G->ad_fred_sfire1);
	// self.ad_th_charge = ad_fred_sfire24;  // End of barrel weapon
	self.set (&qfields::ad_th_charge, G->ad_fred_sfire24);
	// self.ad_th_pain = ad_fred_pain;
	self.set (&qfields::ad_th_pain, G->ad_fred_pain);
	// self.ad_th_die = ad_fred_die;
	self.set (&qfields::ad_th_die, G->ad_fred_die);
	// self.ad_th_gibdie = ad_fred_explode;
	self.set (&qfields::ad_th_gibdie, G->ad_fred_explode);
	// self.ad_classtype = ad_CT_MONFREDDIE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONFREDDIE);
	// self.ad_classgroup = ad_CG_OGRE;
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_freddie.qc:573
void ad_monster_edie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_edie);
	// void() ad_monster_edie = { ad_monster_freddie(); }
	qc::ad_monster_freddie ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_fred_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand1 ();
	QCPP_DONEG ();
}
void ad_fred_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand2 ();
	QCPP_DONEG ();
}
void ad_fred_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand3 ();
	QCPP_DONEG ();
}
void ad_fred_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand4 ();
	QCPP_DONEG ();
}
void ad_fred_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand5 ();
	QCPP_DONEG ();
}
void ad_fred_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand6 ();
	QCPP_DONEG ();
}
void ad_fred_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand7 ();
	QCPP_DONEG ();
}
void ad_fred_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_stand8 ();
	QCPP_DONEG ();
}
void ad_fred_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk1 ();
	QCPP_DONEG ();
}
void ad_fred_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk2 ();
	QCPP_DONEG ();
}
void ad_fred_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk3 ();
	QCPP_DONEG ();
}
void ad_fred_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk4 ();
	QCPP_DONEG ();
}
void ad_fred_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk5 ();
	QCPP_DONEG ();
}
void ad_fred_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk6 ();
	QCPP_DONEG ();
}
void ad_fred_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk7 ();
	QCPP_DONEG ();
}
void ad_fred_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk8 ();
	QCPP_DONEG ();
}
void ad_fred_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk9 ();
	QCPP_DONEG ();
}
void ad_fred_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk10 ();
	QCPP_DONEG ();
}
void ad_fred_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk11 ();
	QCPP_DONEG ();
}
void ad_fred_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk12 ();
	QCPP_DONEG ();
}
void ad_fred_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk13 ();
	QCPP_DONEG ();
}
void ad_fred_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk14 ();
	QCPP_DONEG ();
}
void ad_fred_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk15 ();
	QCPP_DONEG ();
}
void ad_fred_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_walk16 ();
	QCPP_DONEG ();
}
void ad_fred_fireweapon ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fireweapon (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_fred_sfire1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire1 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire2 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire3 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire4 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire5 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire6 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire7 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire8 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_standfire ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_standfire (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_fred_sfire9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire9 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire10 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire11 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire12 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire13 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire14 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire15 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire16 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire17 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire18 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire19 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire20 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire21 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire22 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire23 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_sfire24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire24 ();
	QCPP_DONEG ();
}
void ad_fred_sfire25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire25 ();
	QCPP_DONEG ();
}
void ad_fred_sfire26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire26 ();
	QCPP_DONEG ();
}
void ad_fred_sfire27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_sfire27 ();
	QCPP_DONEG ();
}
void ad_fred_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_runframe ();
	QCPP_DONEG ();
}
void ad_fred_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_run ();
	QCPP_DONEG ();
}
void ad_fred_blade ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_blade (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_fred_bswing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing1 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing2 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing3 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing4 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing5 ();
	QCPP_DONEG ();
}
void ad_fred_bswing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing6 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing7 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing8 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing9 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing10 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing11 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing12 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing13 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_bswing14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_bswing14 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing1 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing2 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing3 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing4 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing5 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing6 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing7 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing8 ();
	QCPP_DONEG ();
}
void ad_fred_fswing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing9 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing10 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswing11 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge1 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge2 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge3 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge4 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge5 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge6 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge7 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge8 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge9 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_fswinge10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_fswinge10 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain1 ();
	QCPP_DONEG ();
}
void ad_fred_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain2 ();
	QCPP_DONEG ();
}
void ad_fred_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain3 ();
	QCPP_DONEG ();
}
void ad_fred_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain4 ();
	QCPP_DONEG ();
}
void ad_fred_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain5 ();
	QCPP_DONEG ();
}
void ad_fred_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain6 ();
	QCPP_DONEG ();
}
void ad_fred_pain7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain7 ();
	QCPP_DONEG ();
}
void ad_fred_pain8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain8 ();
	QCPP_DONEG ();
}
void ad_fred_pain9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain9 ();
	QCPP_DONEG ();
}
void ad_fred_pain10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain10 ();
	QCPP_DONEG ();
}
void ad_fred_pain11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain11 ();
	QCPP_DONEG ();
}
void ad_fred_pain12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain12 ();
	QCPP_DONEG ();
}
void ad_fred_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_painb1 ();
	QCPP_DONEG ();
}
void ad_fred_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_painb2 ();
	QCPP_DONEG ();
}
void ad_fred_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_painb3 ();
	QCPP_DONEG ();
}
void ad_fred_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_painb4 ();
	QCPP_DONEG ();
}
void ad_fred_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_painb5 ();
	QCPP_DONEG ();
}
void ad_fred_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_fred_death1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death1 ();
	QCPP_DONEG ();
}
void ad_fred_death2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death2 ();
	QCPP_DONEG ();
}
void ad_fred_death3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death3 ();
	QCPP_DONEG ();
}
void ad_fred_death4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death4 ();
	QCPP_DONEG ();
}
void ad_fred_death5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death5 ();
	QCPP_DONEG ();
}
void ad_fred_death6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death6 ();
	QCPP_DONEG ();
}
void ad_fred_death7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death7 ();
	QCPP_DONEG ();
}
void ad_fred_death8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death8 ();
	QCPP_DONEG ();
}
void ad_fred_death9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death9 ();
	QCPP_DONEG ();
}
void ad_fred_death10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death10 ();
	QCPP_DONEG ();
}
void ad_fred_death11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death11 ();
	QCPP_DONEG ();
}
void ad_fred_death12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death12 ();
	QCPP_DONEG ();
}
void ad_fred_death13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death13 ();
	QCPP_DONEG ();
}
void ad_fred_death14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death14 ();
	QCPP_DONEG ();
}
void ad_fred_death15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death15 ();
	QCPP_DONEG ();
}
void ad_fred_death16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death16 ();
	QCPP_DONEG ();
}
void ad_fred_death17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death17 ();
	QCPP_DONEG ();
}
void ad_fred_death18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death18 ();
	QCPP_DONEG ();
}
void ad_fred_death19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death19 ();
	QCPP_DONEG ();
}
void ad_fred_death20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death20 ();
	QCPP_DONEG ();
}
void ad_fred_death21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death21 ();
	QCPP_DONEG ();
}
void ad_fred_death22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death22 ();
	QCPP_DONEG ();
}
void ad_fred_death23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death23 ();
	QCPP_DONEG ();
}
void ad_fred_death24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death24 ();
	QCPP_DONEG ();
}
void ad_fred_death25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death25 ();
	QCPP_DONEG ();
}
void ad_fred_death26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death26 ();
	QCPP_DONEG ();
}
void ad_fred_death27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death27 ();
	QCPP_DONEG ();
}
void ad_fred_death28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death28 ();
	QCPP_DONEG ();
}
void ad_fred_death29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death29 ();
	QCPP_DONEG ();
}
void ad_fred_death30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death30 ();
	QCPP_DONEG ();
}
void ad_fred_death31 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death31 ();
	QCPP_DONEG ();
}
void ad_fred_death32 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death32 ();
	QCPP_DONEG ();
}
void ad_fred_death33 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death33 ();
	QCPP_DONEG ();
}
void ad_fred_death34 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death34 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_death35 ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_death35 (game::self ());
	QCPP_DONEG ();
}
void ad_fred_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_explode ();
	QCPP_DONEG ();
}
void ad_fred_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_fred_die ();
	QCPP_DONEG ();
}
void ad_monster_freddie ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_freddie ();
	QCPP_DONEG ();
}
void ad_monster_edie ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_edie ();
	QCPP_DONEG ();
}
} // namespace qct
