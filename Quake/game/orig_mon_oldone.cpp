// orig_mon_oldone.cpp -- the game code of QuakeC's orig_mon_oldone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/orig_mon_oldone.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int old_idle1 = 5754;
constexpr int old_idle2 = 5755;
constexpr int old_idle3 = 5756;
constexpr int old_idle4 = 5757;
constexpr int old_idle5 = 5758;
constexpr int old_idle6 = 5759;
constexpr int old_idle7 = 5760;
constexpr int old_idle8 = 5761;
constexpr int old_idle9 = 5762;
constexpr int old_idle10 = 5763;
constexpr int old_idle11 = 5764;
constexpr int old_idle12 = 5765;
constexpr int old_idle13 = 5766;
constexpr int old_idle14 = 5767;
constexpr int old_idle15 = 5768;
constexpr int old_idle16 = 5769;
constexpr int old_idle17 = 5770;
constexpr int old_idle18 = 5771;
constexpr int old_idle19 = 5772;
constexpr int old_idle20 = 5773;
constexpr int old_idle21 = 5774;
constexpr int old_idle22 = 5775;
constexpr int old_idle23 = 5776;
constexpr int old_idle24 = 5777;
constexpr int old_idle25 = 5778;
constexpr int old_idle26 = 5779;
constexpr int old_idle27 = 5780;
constexpr int old_idle28 = 5781;
constexpr int old_idle29 = 5782;
constexpr int old_idle30 = 5783;
constexpr int old_idle31 = 5784;
constexpr int old_idle32 = 5785;
constexpr int old_idle33 = 5786;
constexpr int old_idle34 = 5787;
constexpr int old_idle35 = 5788;
constexpr int old_idle36 = 5789;
constexpr int old_idle37 = 5790;
constexpr int old_idle38 = 5791;
constexpr int old_idle39 = 5792;
constexpr int old_idle40 = 5793;
constexpr int old_idle41 = 5794;
constexpr int old_idle42 = 5795;
constexpr int old_idle43 = 5796;
constexpr int old_idle44 = 5797;
constexpr int old_idle45 = 5798;
constexpr int old_idle46 = 5799;
constexpr int old_thrash1 = 5800;
constexpr int old_thrash2 = 5801;
constexpr int old_thrash3 = 5802;
constexpr int old_thrash4 = 5803;
constexpr int old_thrash5 = 5804;
constexpr int old_thrash6 = 5805;
constexpr int old_thrash7 = 5806;
constexpr int old_thrash8 = 5807;
constexpr int old_thrash9 = 5808;
constexpr int old_thrash10 = 5809;
constexpr int old_thrash11 = 5810;
constexpr int old_thrash12 = 5811;
constexpr int old_thrash13 = 5812;
constexpr int old_thrash14 = 5813;
constexpr int old_thrash15 = 5814;
constexpr int old_thrash16 = 5815;
constexpr int old_thrash17 = 5816;
constexpr int old_thrash18 = 5817;
constexpr int old_thrash19 = 5818;
constexpr int old_thrash20 = 5819;
constexpr int finale_1 = 5820;
constexpr int finale_2 = 5821;
constexpr int finale_3 = 5822;
constexpr int finale_4 = 5823;
constexpr int nopain = 5824;
constexpr int monster_oldone = 5825;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm abcdefghijklmlkjihgfedcb {62009}; // "abcdefghijklmlkjihgfedcb"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm boss2_death_wav {62008}; // "boss2/death.wav"
constexpr game::StrImm boss2_idle_wav {62021}; // "boss2/idle.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm congratulations_and_well_done_you_have {
    62012}; // "Congratulations and well done! You have\nbeaten the hideo..."
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_teleporttrain {62003}; // "misc_teleporttrain"
constexpr game::StrImm no_info_intermission {62002}; // "no info_intermission"
constexpr game::StrImm no_teleporttrain {62004}; // "no teleporttrain"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_oldone.qc:90
static void old_thrash15_act (Ent self)
{
	QCPP_VM ();
	// void() old_thrash15       =[      $shake15, old_thrash16      ] {lightstyle(0, "m");
	bi::lightstyle (0.0f, qstr::m);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(self.cnt != 3)
	if (self->cnt != 3.0f)
	{
		// self.think = old_thrash1;
		self.set (&qfields::think, G->old_thrash1);
	}
	// };
}

// orig_mon_oldone.qc:104
void finale_1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_1);
	int pos, pl, timer;
	glm::vec3 v0;
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);    // FIXME: reliable broadcast
	qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// pos = find(world, classname, "info_intermission");
	pos = bi::find (G->world, fld::classname, qstr::info_intermission).ofs ();
	// if(!pos)
	if (!pos)
	{
		// error ("no info_intermission");
		bi::error (qstr::no_info_intermission);
	}
	// pl = find(world, classname, "misc_teleporttrain");
	pl = bi::find (G->world, fld::classname, qstr::misc_teleporttrain).ofs ();
	// if(!pl)
	if (!pl)
	{
		// error ("no teleporttrain");
		bi::error (qstr::no_teleporttrain);
	}
	// remove(pl);
	bi::remove (Ent (pl));
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString (to::everyone (), qstr::empty);
	// pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl != world)
	for (;;)
	{
		frame.loop ();
		if (!(pl != G->world.ofs ()))
			break;
		// pl.view_ofs = '0 0 0';
		Ent (pl).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// pl.angles = other.v_angle = pos.mangle;
		v0 = E (pos)->mangle;
		G->other.set (&qfields::v_angle, v0);
		Ent (pl).set (&qfields::angles, v0);
		// pl.fixangle = TRUE;        // turn this way immediately
		Ent (pl).set (&qfields::fixangle, G->TRUE_);
		// pl.map = self.map;
		Ent (pl).set (&qfields::map, self->map);
		// pl.nextthink = time + 0.5;
		Ent (pl).set (&qfields::nextthink, G->time + 0.5f);
		// pl.takedamage = DAMAGE_NO;
		Ent (pl).set (&qfields::takedamage, 0.0f);
		// pl.solid = SOLID_NOT;
		Ent (pl).set (&qfields::solid, 0.0f);
		// pl.movetype = MOVETYPE_NONE;
		Ent (pl).set (&qfields::movetype, 0.0f);
		// pl.modelindex = 0;
		Ent (pl).set (&qfields::modelindex, 0.0f);
		// setorigin(pl, pos.origin);
		bi::setorigin (Ent (pl), E (pos)->origin);
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// timer = spawn();
	timer = bi::spawn ().ofs ();
	// timer.nextthink = time + 1;
	Ent (timer).set (&qfields::nextthink, G->time + 1.0f);
	// timer.think = finale_2;
	Ent (timer).set (&qfields::think, G->finale_2);
	achieve::finale ("end", "ACH_DEFEAT_SHUB", "ACH_DEFEAT_SHUB_NIGHTMARE");
	// };
}

// orig_mon_oldone.qc:152
void finale_2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_2);
	glm::vec3 o;
	// o = shub.origin - '0 100 0';
	o = E (G->shub)->origin - glm::vec3 (0.0f, 100.0f, 0.0f);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteVec3(MSG_BROADCAST, o);
	qc::WriteVec3 (to::everyoneLossy (), o);
	// sound(shub, CHAN_VOICE, "misc/r_tele1.wav", 1, ATTN_NORM);
	qc::sound (G->shub, G->VR_ATT_DAGGER_, qstr::misc_r_tele1_wav, 1.0f, G->TRUE_);
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// self.think = finale_3;
	self.set (&qfields::think, G->finale_3);
	// };
}

// orig_mon_oldone.qc:169
void finale_3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_3);
	// shub.think = old_thrash1;
	G->shub.set (&qfields::think, G->old_thrash1);
	// sound(shub, CHAN_VOICE, "boss2/death.wav", 1, ATTN_NORM);
	qc::sound (G->shub, G->VR_ATT_DAGGER_, qstr::boss2_death_wav, 1.0f, G->TRUE_);
	// lightstyle(0, "abcdefghijklmlkjihgfedcb");
	bi::lightstyle (0.0f, qstr::abcdefghijklmlkjihgfedcb);
	// };
}

// orig_mon_oldone.qc:177
void finale_4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_4);
	float x, y, z, r;
	int n;
	glm::vec3 oldo;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss2_pop2_wav, 1.0f, G->TRUE_);
	// oldo = self.origin;
	oldo = self->origin;
	// z = 16;
	z = 16.0f;
	// while(z <= 144)
	for (;;)
	{
		frame.loop ();
		if (!(z <= 144.0f))
			break;
		// x = -64;
		x = -64.0f;
		// while(x <= 64)
		for (;;)
		{
			frame.loop ();
			if (!(x <= 64.0f))
				break;
			// y = -64;
			y = -64.0f;
			// while(y <= 64)
			for (;;)
			{
				frame.loop ();
				if (!(y <= 64.0f))
					break;
				// self.origin_x = oldo_x + x;
				QSETF (self, fld::origin_x, 360637, oldo.x + x);
				// self.origin_y = oldo_y + y;
				QSETF (self, fld::origin_y, 360640, oldo.y + y);
				// self.origin_z = oldo_z + z;
				QSETF (self, fld::origin_z, 360643, oldo.z + z);
				// r = random();
				r = qbi::random ();
				// if(r < 0.3)
				if (r < 0.300000012f)
				{
					// ThrowGib("progs/gib1.mdl", -999);
					qc::ThrowGib (self, qstr::progs_gib1_mdl, -999.0f);
					// else if(r < 0.6)
				}
				else if (r < 0.600000024f)
				{
					// ThrowGib("progs/gib2.mdl", -999);
					qc::ThrowGib (self, qstr::progs_gib2_mdl, -999.0f);
					// else
					// ThrowGib("progs/gib3.mdl", -999);
				}
				else
				{
					qc::ThrowGib (self, qstr::progs_gib3_mdl, -999.0f);
					// y = y + 32;
				}
				y = y + 32.0f;
			}
			// }
			// x = x + 32;
			x = x + 32.0f;
		}
		// }
		// z = z + 96;
		z = z + 96.0f;
	}
	// }
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You have
	qc::WriteString (to::everyone (), qstr::congratulations_and_well_done_you_have);
	// n = spawn();
	n = bi::spawn ().ofs ();
	// setmodel(n, "progs/player.mdl");
	bi::setmodel (Ent (n), qstr::progs_player_mdl);
	// oldo = oldo - '32 264 0';
	oldo = oldo - glm::vec3 (32.0f, 264.0f, 0.0f);
	// setorigin(n, oldo);
	bi::setorigin (Ent (n), oldo);
	// n.angles = '0 290 0';
	Ent (n).set (&qfields::angles, glm::vec3 (0.0f, 290.0f, 0.0f));
	// n.frame = 1;
	Ent (n).set (&qfields::frame, 1.0f);
	// remove(self);
	bi::remove (self);
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte (to::everyone (), G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte (to::everyone (), 3.0f);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte (to::everyone (), 3.0f);
	// lightstyle(0, "m");
	bi::lightstyle (0.0f, qstr::m);
	// };
}

// orig_mon_oldone.qc:238
void nopain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::nopain);
	// self.health = 40000;
	self.set (&qfields::health, 40000.0f);
	// };
}

/*QUAKED monster_oldone (1 0 0) (-16 -16 -24) (16 16 32)
*/
// orig_mon_oldone.qc:248
void monster_oldone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone);
	float t0;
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
	// precache_model2("progs/oldone.mdl");
	bi::precache_model2 (qstr::progs_oldone_mdl);
	// precache_sound2("boss2/death.wav");
	bi::precache_sound2 (qstr::boss2_death_wav);
	// precache_sound2("boss2/idle.wav");
	bi::precache_sound2 (qstr::boss2_idle_wav);
	// precache_sound2("boss2/sight.wav");
	bi::precache_sound2 (qstr::boss2_sight_wav);
	// precache_sound2("boss2/pop2.wav");
	bi::precache_sound2 (qstr::boss2_pop2_wav);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/oldone.mdl");
	bi::setmodel (self, qstr::progs_oldone_mdl);
	// setsize(self, '-160 -128 -24', '160 128 256');
	bi::setsize (self, glm::vec3 (-160.0f, -128.0f, -24.0f), glm::vec3 (160.0f, 128.0f, 256.0f));
	// self.health = 40000;        // kill by telefrag
	self.set (&qfields::health, 40000.0f);
	// self.think = old_idle1;
	self.set (&qfields::think, G->old_idle1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.th_pain = nopain;
	self.set (&qfields::th_pain, G->nopain);
	// self.th_die = finale_1;
	self.set (&qfields::th_die, G->finale_1);
	// shub = self;
	G->shub = self;
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_oldone[] = {
	// orig_mon_oldone.qc:28
	{fnum::old_idle1, 0, fnum::old_idle2}, // $old1
	{fnum::old_idle2, 1, fnum::old_idle3}, // $old2
	{fnum::old_idle3, 2, fnum::old_idle4}, // $old3
	{fnum::old_idle4, 3, fnum::old_idle5}, // $old4
	{fnum::old_idle5, 4, fnum::old_idle6}, // $old5
	{fnum::old_idle6, 5, fnum::old_idle7}, // $old6
	{fnum::old_idle7, 6, fnum::old_idle8}, // $old7
	{fnum::old_idle8, 7, fnum::old_idle9}, // $old8
	{fnum::old_idle9, 8, fnum::old_idle10}, // $old9
	{fnum::old_idle10, 9, fnum::old_idle11}, // $old10
	{fnum::old_idle11, 10, fnum::old_idle12}, // $old11
	{fnum::old_idle12, 11, fnum::old_idle13}, // $old12
	{fnum::old_idle13, 12, fnum::old_idle14}, // $old13
	{fnum::old_idle14, 13, fnum::old_idle15}, // $old14
	{fnum::old_idle15, 14, fnum::old_idle16}, // $old15
	{fnum::old_idle16, 15, fnum::old_idle17}, // $old16
	{fnum::old_idle17, 16, fnum::old_idle18}, // $old17
	{fnum::old_idle18, 17, fnum::old_idle19}, // $old18
	{fnum::old_idle19, 18, fnum::old_idle20}, // $old19
	{fnum::old_idle20, 19, fnum::old_idle21}, // $old20
	{fnum::old_idle21, 20, fnum::old_idle22}, // $old21
	{fnum::old_idle22, 21, fnum::old_idle23}, // $old22
	{fnum::old_idle23, 22, fnum::old_idle24}, // $old23
	{fnum::old_idle24, 23, fnum::old_idle25}, // $old24
	{fnum::old_idle25, 24, fnum::old_idle26}, // $old25
	{fnum::old_idle26, 25, fnum::old_idle27}, // $old26
	{fnum::old_idle27, 26, fnum::old_idle28}, // $old27
	{fnum::old_idle28, 27, fnum::old_idle29}, // $old28
	{fnum::old_idle29, 28, fnum::old_idle30}, // $old29
	{fnum::old_idle30, 29, fnum::old_idle31}, // $old30
	{fnum::old_idle31, 30, fnum::old_idle32}, // $old31
	{fnum::old_idle32, 31, fnum::old_idle33}, // $old32
	{fnum::old_idle33, 32, fnum::old_idle34}, // $old33
	{fnum::old_idle34, 33, fnum::old_idle35}, // $old34
	{fnum::old_idle35, 34, fnum::old_idle36}, // $old35
	{fnum::old_idle36, 35, fnum::old_idle37}, // $old36
	{fnum::old_idle37, 36, fnum::old_idle38}, // $old37
	{fnum::old_idle38, 37, fnum::old_idle39}, // $old38
	{fnum::old_idle39, 38, fnum::old_idle40}, // $old39
	{fnum::old_idle40, 39, fnum::old_idle41}, // $old40
	{fnum::old_idle41, 40, fnum::old_idle42}, // $old41
	{fnum::old_idle42, 41, fnum::old_idle43}, // $old42
	{fnum::old_idle43, 42, fnum::old_idle44}, // $old43
	{fnum::old_idle44, 43, fnum::old_idle45}, // $old44
	{fnum::old_idle45, 44, fnum::old_idle46}, // $old45
	{fnum::old_idle46, 45, fnum::old_idle1}, // $old46

	// orig_mon_oldone.qc:76
	{fnum::old_thrash1, 46, fnum::old_thrash2, [] (Ent) { bi::lightstyle (0.0f, qstr::m); }}, // $shake1
	{fnum::old_thrash2, 47, fnum::old_thrash3, [] (Ent) { bi::lightstyle (0.0f, qstr::k); }}, // $shake2
	{fnum::old_thrash3, 48, fnum::old_thrash4, [] (Ent) { bi::lightstyle (0.0f, qstr::k); }}, // $shake3
	{fnum::old_thrash4, 49, fnum::old_thrash5, [] (Ent) { bi::lightstyle (0.0f, qstr::i); }}, // $shake4
	{fnum::old_thrash5, 50, fnum::old_thrash6, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake5
	{fnum::old_thrash6, 51, fnum::old_thrash7, [] (Ent) { bi::lightstyle (0.0f, qstr::e); }}, // $shake6
	{fnum::old_thrash7, 52, fnum::old_thrash8, [] (Ent) { bi::lightstyle (0.0f, qstr::c); }}, // $shake7
	{fnum::old_thrash8, 53, fnum::old_thrash9, [] (Ent) { bi::lightstyle (0.0f, qstr::a); }}, // $shake8
	{fnum::old_thrash9, 54, fnum::old_thrash10, [] (Ent) { bi::lightstyle (0.0f, qstr::c); }}, // $shake9
	{fnum::old_thrash10, 55, fnum::old_thrash11, [] (Ent) { bi::lightstyle (0.0f, qstr::e); }}, // $shake10
	{fnum::old_thrash11, 56, fnum::old_thrash12, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake11
	{fnum::old_thrash12, 57, fnum::old_thrash13, [] (Ent) { bi::lightstyle (0.0f, qstr::i); }}, // $shake12
	{fnum::old_thrash13, 58, fnum::old_thrash14, [] (Ent) { bi::lightstyle (0.0f, qstr::k); }}, // $shake13
	{fnum::old_thrash14, 59, fnum::old_thrash15, [] (Ent) { bi::lightstyle (0.0f, qstr::m); }}, // $shake14
	{fnum::old_thrash15, 60, fnum::old_thrash16, old_thrash15_act}, // $shake15
	{fnum::old_thrash16, 61, fnum::old_thrash17, [] (Ent) { bi::lightstyle (0.0f, qstr::g); }}, // $shake16
	{fnum::old_thrash17, 62, fnum::old_thrash18, [] (Ent) { bi::lightstyle (0.0f, qstr::c); }}, // $shake17
	{fnum::old_thrash18, 63, fnum::old_thrash19, [] (Ent) { bi::lightstyle (0.0f, qstr::b); }}, // $shake18
	{fnum::old_thrash19, 64, fnum::old_thrash20, [] (Ent) { bi::lightstyle (0.0f, qstr::a); }}, // $shake19
	{fnum::old_thrash20, 65, fnum::old_thrash20, [] (Ent self) { qc::finale_4 (self); }}, // $shake20
};
// clang-format on
extern const game::FrameTable orig_mon_oldone_frames {frames_orig_mon_oldone, (int)Q_COUNTOF (frames_orig_mon_oldone)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void finale_1 ()
{
	float* const qg = qcvm->globals;
	qc::finale_1 (game::self ());
	QCPP_DONEG ();
}
void finale_2 ()
{
	float* const qg = qcvm->globals;
	qc::finale_2 (game::self ());
	QCPP_DONEG ();
}
void finale_3 ()
{
	float* const qg = qcvm->globals;
	qc::finale_3 ();
	QCPP_DONEG ();
}
void finale_4 ()
{
	float* const qg = qcvm->globals;
	qc::finale_4 (game::self ());
	QCPP_DONEG ();
}
void nopain ()
{
	float* const qg = qcvm->globals;
	qc::nopain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_oldone ()
{
	float* const qg = qcvm->globals;
	qc::monster_oldone (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
