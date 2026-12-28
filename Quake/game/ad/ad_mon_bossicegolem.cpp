// ad_mon_bossicegolem.cpp -- the game code of QuakeC's ad/ad_mon_bossicegolem.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossicegolem.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_mon_bossicegolem.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int velocity_z = 18;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_iceg_FindTarget = 18985;
constexpr int ad_iceg_WaveSetupHP = 18986;
constexpr int ad_iceg_WaveCheck = 18987;
constexpr int ad_iceg_CheckTether = 18988;
constexpr int ad_iceg_CheckCombo = 18989;
constexpr int ad_IcegCheckAttack = 18990;
constexpr int ad_iceg_idleframe = 18991;
constexpr int ad_iceg_stand1 = 18992;
constexpr int ad_iceg_walkframe = 18993;
constexpr int ad_iceg_walk1 = 18994;
constexpr int ad_iceg_runframe = 18995;
constexpr int ad_iceg_run1 = 18996;
constexpr int ad_iceg_mcharge = 18997;
constexpr int ad_iceg_knock1 = 18998;
constexpr int ad_iceg_knock2 = 18999;
constexpr int ad_iceg_knock3 = 19000;
constexpr int ad_iceg_knock4 = 19001;
constexpr int ad_iceg_knock5 = 19002;
constexpr int ad_iceg_knock6 = 19003;
constexpr int ad_iceg_knock7 = 19004;
constexpr int ad_iceg_knock8 = 19005;
constexpr int ad_iceg_knock9 = 19006;
constexpr int ad_iceg_knock10 = 19007;
constexpr int ad_iceg_knock11 = 19008;
constexpr int ad_iceg_knock12 = 19009;
constexpr int ad_iceg_knock13 = 19010;
constexpr int ad_iceg_knock14 = 19011;
constexpr int ad_iceg_knock15 = 19012;
constexpr int ad_iceg_knock16 = 19013;
constexpr int ad_iceg_knock17 = 19014;
constexpr int ad_iceg_knock18 = 19015;
constexpr int ad_iceg_knock19 = 19016;
constexpr int ad_iceg_knock20 = 19017;
constexpr int ad_iceg_knock21 = 19018;
constexpr int ad_iceg_knock22 = 19019;
constexpr int ad_iceg_knock23 = 19020;
constexpr int ad_iceg_knock24 = 19021;
constexpr int ad_iceg_shardanimate = 19022;
constexpr int ad_iceg_shardtrail = 19023;
constexpr int ad_iceg_icestorm = 19024;
constexpr int ad_iceg_magtime = 19025;
constexpr int ad_iceg_magic1 = 19026;
constexpr int ad_iceg_magic2 = 19027;
constexpr int ad_iceg_magic3 = 19028;
constexpr int ad_iceg_magic4 = 19029;
constexpr int ad_iceg_magic5 = 19030;
constexpr int ad_iceg_magic6 = 19031;
constexpr int ad_iceg_magic7 = 19032;
constexpr int ad_iceg_magic8 = 19033;
constexpr int ad_iceg_magic9 = 19034;
constexpr int ad_iceg_magic10 = 19035;
constexpr int ad_iceg_magic11 = 19036;
constexpr int ad_iceg_magic12 = 19037;
constexpr int ad_iceg_magic13 = 19038;
constexpr int ad_iceg_magic14 = 19039;
constexpr int ad_iceg_magic15 = 19040;
constexpr int ad_iceg_magic16 = 19041;
constexpr int ad_iceg_magic17 = 19042;
constexpr int ad_iceg_magic18 = 19043;
constexpr int ad_iceg_magic19 = 19044;
constexpr int ad_iceg_magic20 = 19045;
constexpr int ad_iceg_magic21 = 19046;
constexpr int ad_iceg_magic22 = 19047;
constexpr int ad_iceg_magic23 = 19048;
constexpr int ad_iceg_magic24 = 19049;
constexpr int ad_iceg_ceilingrubble = 19050;
constexpr int ad_iceg_footstomp = 19051;
constexpr int ad_iceg_stomp1 = 19052;
constexpr int ad_iceg_stomp2 = 19053;
constexpr int ad_iceg_stomp3 = 19054;
constexpr int ad_iceg_stomp4 = 19055;
constexpr int ad_iceg_stomp5 = 19056;
constexpr int ad_iceg_stomp6 = 19057;
constexpr int ad_iceg_stomp7 = 19058;
constexpr int ad_iceg_stomp8 = 19059;
constexpr int ad_iceg_stomp9 = 19060;
constexpr int ad_iceg_stomp10 = 19061;
constexpr int ad_iceg_stomp11 = 19062;
constexpr int ad_iceg_stomp12 = 19063;
constexpr int ad_iceg_stomp13 = 19064;
constexpr int ad_iceg_stomp14 = 19065;
constexpr int ad_iceg_stomp15 = 19066;
constexpr int ad_iceg_stomp16 = 19067;
constexpr int ad_iceg_stomp17 = 19068;
constexpr int ad_iceg_stomp18 = 19069;
constexpr int ad_iceg_stomp19 = 19070;
constexpr int ad_iceg_stomp20 = 19071;
constexpr int ad_iceg_stomp21 = 19072;
constexpr int ad_iceg_stomp22 = 19073;
constexpr int ad_iceg_stomp23 = 19074;
constexpr int ad_iceg_stomp24 = 19075;
constexpr int ad_iceg_aiturn = 19076;
constexpr int ad_iceg_waveface = 19077;
constexpr int ad_iceg_waveb1 = 19078;
constexpr int ad_iceg_waveb2 = 19079;
constexpr int ad_iceg_waveb3 = 19080;
constexpr int ad_iceg_waveb4 = 19081;
constexpr int ad_iceg_waveb5 = 19082;
constexpr int ad_iceg_waveb6 = 19083;
constexpr int ad_iceg_waveb7 = 19084;
constexpr int ad_iceg_waveb8 = 19085;
constexpr int ad_iceg_waveb9 = 19086;
constexpr int ad_iceg_waveb10 = 19087;
constexpr int ad_iceg_waveb11 = 19088;
constexpr int ad_iceg_waveb12 = 19089;
constexpr int ad_iceg_waveb13 = 19090;
constexpr int ad_iceg_waveb14 = 19091;
constexpr int ad_iceg_waveb15 = 19092;
constexpr int ad_iceg_waveb16 = 19093;
constexpr int ad_iceg_waveb17 = 19094;
constexpr int ad_iceg_waveb18 = 19095;
constexpr int ad_iceg_waveb19 = 19096;
constexpr int ad_iceg_waveb20 = 19097;
constexpr int ad_iceg_waveb21 = 19098;
constexpr int ad_iceg_waveb22 = 19099;
constexpr int ad_iceg_waveb23 = 19100;
constexpr int ad_iceg_waveb24 = 19101;
constexpr int ad_iceg_turnframe = 19102;
constexpr int ad_iceg_waveboundary = 19103;
constexpr int ad_iceg_pain = 19104;
constexpr int ad_iceg_fadeout = 19105;
constexpr int ad_iceg_startfade = 19106;
constexpr int ad_iceg_brk = 19107;
constexpr int ad_iceg_death1 = 19108;
constexpr int ad_iceg_death2 = 19109;
constexpr int ad_iceg_death3 = 19110;
constexpr int ad_iceg_death4 = 19111;
constexpr int ad_iceg_death5 = 19112;
constexpr int ad_iceg_death6 = 19113;
constexpr int ad_iceg_death7 = 19114;
constexpr int ad_iceg_death8 = 19115;
constexpr int ad_iceg_death9 = 19116;
constexpr int ad_iceg_death10 = 19117;
constexpr int ad_iceg_death11 = 19118;
constexpr int ad_iceg_death12 = 19119;
constexpr int ad_iceg_death13 = 19120;
constexpr int ad_iceg_death14 = 19121;
constexpr int ad_iceg_death15 = 19122;
constexpr int ad_iceg_death16 = 19123;
constexpr int ad_iceg_death17 = 19124;
constexpr int ad_iceg_death18 = 19125;
constexpr int ad_iceg_death19 = 19126;
constexpr int ad_iceg_death20 = 19127;
constexpr int ad_iceg_death21 = 19128;
constexpr int ad_iceg_death22 = 19129;
constexpr int ad_iceg_die = 19130;
constexpr int ad_iceg_birth = 19131;
constexpr int ad_iceg_wake1 = 19132;
constexpr int ad_iceg_wake2 = 19133;
constexpr int ad_iceg_wake3 = 19134;
constexpr int ad_iceg_wake4 = 19135;
constexpr int ad_iceg_wake5 = 19136;
constexpr int ad_iceg_wake6 = 19137;
constexpr int ad_iceg_wake7 = 19138;
constexpr int ad_iceg_wake8 = 19139;
constexpr int ad_iceg_wake9 = 19140;
constexpr int ad_iceg_wake10 = 19141;
constexpr int ad_iceg_wake11 = 19142;
constexpr int ad_iceg_wake12 = 19143;
constexpr int ad_iceg_wake13 = 19144;
constexpr int ad_iceg_wake14 = 19145;
constexpr int ad_iceg_wake15 = 19146;
constexpr int ad_iceg_wake16 = 19147;
constexpr int ad_iceg_tranB1 = 19148;
constexpr int ad_iceg_tranB2 = 19149;
constexpr int ad_iceg_tranB3 = 19150;
constexpr int ad_iceg_tranB4 = 19151;
constexpr int ad_iceg_tranB5 = 19152;
constexpr int ad_iceg_tranB6 = 19153;
constexpr int ad_iceg_tranB7 = 19154;
constexpr int ad_iceg_tranB8 = 19155;
constexpr int ad_iceg_tranB9 = 19156;
constexpr int ad_iceg_tranB10 = 19157;
constexpr int ad_iceg_tranB11 = 19158;
constexpr int ad_iceg_tranB12 = 19159;
constexpr int ad_iceg_tranB13 = 19160;
constexpr int ad_iceg_setup = 19161;
constexpr int ad_monster_icegolem = 19162;
constexpr int ad_monster_icegolem_wavetrig = 19163;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68037}; // "....... "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm golem_death_wav {69206}; // "golem/death.wav"
constexpr game::StrImm golem_groundslam_wav {69204}; // "golem/groundslam.wav"
constexpr game::StrImm golem_iceshard1_wav {70225}; // "golem/iceshard1.wav"
constexpr game::StrImm golem_iceshard2_wav {70226}; // "golem/iceshard2.wav"
constexpr game::StrImm golem_iceshard3_wav {70227}; // "golem/iceshard3.wav"
constexpr game::StrImm golem_iceshard_impact_wav {67654}; // "golem/iceshard_impact.wav"
constexpr game::StrImm golem_icestorm_wav {70231}; // "golem/icestorm.wav"
constexpr game::StrImm golem_idle1a_wav {69209}; // "golem/idle1a.wav"
constexpr game::StrImm golem_idle1b_wav {69210}; // "golem/idle1b.wav"
constexpr game::StrImm golem_idle2a_wav {69211}; // "golem/idle2a.wav"
constexpr game::StrImm golem_idle2b_wav {69212}; // "golem/idle2b.wav"
constexpr game::StrImm golem_melee_pound_wav {69202}; // "golem/melee_pound.wav"
constexpr game::StrImm golem_melee_punch_wav {69203}; // "golem/melee_punch.wav"
constexpr game::StrImm golem_melee_swipe_wav {69201}; // "golem/melee_swipe.wav"
constexpr game::StrImm golem_pain1_wav {69213}; // "golem/pain1.wav"
constexpr game::StrImm golem_pain2_wav {69214}; // "golem/pain2.wav"
constexpr game::StrImm golem_sight_wav {69215}; // "golem/sight.wav"
constexpr game::StrImm golem_wakestatue_wav {69207}; // "golem/wakestatue.wav"
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm missing_targetname_name_nl {70241}; // ".......... Missing targetname name!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm progs_mon_bossicegolem_mdl {70236}; // "progs/mon_bossicegolem.mdl"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm tether_marker_not_path_corner_nl {70235}; // "...... Tether marker not path_corner!\n"
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm was_shattered_by_the_ice_golem {70240}; // " was shattered by the Ice Golem\n"
constexpr game::StrImm wave {69817}; // "...... Wave ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossicegolem.qc:75
float ad_iceg_FindTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_FindTarget);
	float t0;
	int ad_client;
	// if (self.health < 1) return ad_FALSE;
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	// if (ad_intermission_running > 0) return ad_FALSE;
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_cinematic_running > 0) return ad_FALSE;
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	// ad_client = checkclient ();
	ad_client = bi::checkclient ().ofs ();
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		return 0.0f;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return ad_FALSE;
	if (!QI ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		return 0.0f;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E (ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return ad_FALSE;
	if ((float)((int)E (ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return 0.0f;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	// if (!ad_infront(ad_client)) return ad_FALSE;
	t0 = qc::ad_infront (self, Ent (ad_client));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// self.enemy = ad_client;
	self.set (&qfields::enemy, Ent (ad_client));
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossicegolem.qc:112
void ad_iceg_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_WaveSetupHP);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		self.set (&qfields::health, self->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (self->ad_bosswavetotal - self->ad_bosswave) + 1.0f;
		t0 = t0 * self->ad_bosswaveqty;
		self.set (&qfields::health, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = self->health - self->ad_bosswaveqty;
		self.set (&qfields::ad_bosswavetrig, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	// dprint(")\n");
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
	// };
}

// ad/ad_mon_bossicegolem.qc:138
float ad_iceg_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_WaveCheck);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E (G->self)->health > 1.0f && E (G->self)->health < E (G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		game::self ().set (&qfields::noise, qstr::empty);
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case (E (G->self)->ad_bosswave))
		{
			case 1:
				game::self ().set (&qfields::noise, E (G->self)->noise1);
				// else if(self.ad_bosswave == 2) self.noise = self.noise2;
				break;
			case 2:
				game::self ().set (&qfields::noise, E (G->self)->noise2);
				// else if(self.ad_bosswave == 3) self.noise = self.noise3;
				break;
			case 3:
				game::self ().set (&qfields::noise, E (G->self)->noise3);
				// else if(self.ad_bosswave == 4) self.noise = self.noise4;
				break;
			case 4:
				game::self ().set (&qfields::noise, E (G->self)->noise4);
				break;
		}
		// if (self.noise != "") {
		if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
		{
			// self.ad_attachment2 = find(world, targetname, self.noise);
			game::self ().set (&qfields::ad_attachment2, bi::find (G->world, fld::targetname, E (G->self)->noise));
			// if (self.ad_attachment2.ad_classtype == ad_CT_MONICEGOLEMWAVE) {
			if (E (E (G->self)->ad_attachment2)->ad_classtype == G->ad_CT_MONICEGOLEMWAVE)
			{
				// if (self.ad_attachment2.target != "")
				if (QI (QCPP_SNE (E (E (G->self)->ad_attachment2)->target, qstr::empty)))
				{
					// ad_trigger_strs(self.ad_attachment2.target, self);
					qc::ad_trigger_strs (Str (QI (E (E (G->self)->ad_attachment2)->target.bits ())), G->self);
				}
				// self.ad_th_jump();
				QCALLD (E (G->self)->ad_th_jump);
			}
			// self.ad_bosswave = self.ad_bosswave + 1;
		}
		game::self ().set (&qfields::ad_bosswave, E (G->self)->ad_bosswave + 1.0f);
		// ad_iceg_WaveSetupHP();  // Reset trigger/hp
		qc::ad_iceg_WaveSetupHP (game::self ());
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossicegolem.qc:173
float ad_iceg_CheckTether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_CheckTether);
	int t0;
	// self.t_length = vlen(self.origin - self.ad_movelast.origin);
	F (OFS_RETURN) = qbi::vlen (self->origin - E (self->ad_movelast)->origin);
	self.set (&qfields::t_length, F (OFS_RETURN));
	// if (self.t_length < self.ad_tetherrange) return ad_FALSE;
	if (self->t_length < self->ad_tetherrange)
	{
		return 0.0f;
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(self.enemy) )
	t0 = QI (qc::ad_infront (self, self->ad_movelast));
	if (QF (t0) != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (self, self->enemy);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossicegolem.qc:190
void ad_iceg_CheckCombo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_CheckCombo);
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E (self->enemy)->health < 1.0f)
	{
		return;
	}
	// if (ad_skill < ad_SKILL_NORMAL) return;
	if (G->ad_skill < G->TRUE_)
	{
		return;
	}
	// if (ad_visxray(self.enemy, self.ad_attack_offset, self.enemy.view_ofs, ad_TRUE)) {
	t0 = qc::ad_visxray (self, self->enemy, self->ad_attack_offset, E (self->enemy)->view_ofs, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		// self.ad_attack_finished = time + ((4-ad_skill)*0.5) + random();
		t0 = G->time + ((4.0f - G->ad_skill) * 0.5f);
		t0 = t0 + qbi::random ();
		self.set (&qfields::ad_attack_finished, t0);
		// self.think = self.ad_th_charge;
		self.set (&qfields::think, self->ad_th_charge);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:207
void ad_IcegCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_IcegCheckAttack);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (self.ad_enemydist < ad_MONAI_MELEEICEG) {
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		// self.ad_attack_finished = time + 1;
		game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_STOMPICEG && random() < 0.5) {
	t0 = E (G->self)->ad_enemydist < G->GH_HOLD_SPEED_;
	if (QI (t0))
	{
		t1 = QI (qbi::random () < 0.5f);
	}
	if (t0 && QF (t1))
	{
		// self.ad_attack_finished = time + ((4-ad_skill)*0.5) + random() + random();
		t0 = G->time + ((4.0f - G->ad_skill) * 0.5f);
		t0 = t0 + qbi::random ();
		t0 = t0 + qbi::random ();
		game::self ().set (&qfields::ad_attack_finished, t0);
		// self.ad_th_slide ();
		QCALLD (E (G->self)->ad_th_slide);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, self.enemy.view_ofs)) {
	t0 = qc::ad_visblocked_wide (game::self (),
	                             Ent (QI (E (G->self)->enemy.bits ())),
	                             E (G->self)->ad_attack_offset,
	                             E (E (G->self)->enemy)->view_ofs);
	if (!QI (t0))
	{
		// self.ad_attack_finished = time + ((4-ad_skill)*0.6) + random() + random();
		t0 = G->time + ((4.0f - G->ad_skill) * 0.600000024f);
		t0 = t0 + qbi::random ();
		t0 = t0 + qbi::random ();
		game::self ().set (&qfields::ad_attack_finished, t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:245
void ad_iceg_idleframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_idleframe);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (self->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (self);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 20) self.ad_walkframe = 0;
	if (self->ad_walkframe > 20.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $wait1 + self.ad_walkframe;
	self.set (&qfields::frame, self->ad_walkframe);
	// self.think = ad_iceg_idleframe;
	self.set (&qfields::think, G->ad_iceg_idleframe);
	// self.ad_ticktimer = 0.1;
	self.set (&qfields::ad_ticktimer, 0.100000001f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// ad_iceg_FindTarget ();
	qc::ad_iceg_FindTarget (self);
	// };
}

// ad/ad_mon_bossicegolem.qc:264
void ad_iceg_stand1 (Ent self)
{
	const FnFrame frame (fnum::ad_iceg_stand1);
	// void() ad_iceg_stand1 = {self.ad_walkframe = 0; ad_iceg_idleframe();};
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_iceg_idleframe (self);
}

// ad/ad_mon_bossicegolem.qc:268
void ad_iceg_walkframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_walkframe);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.lip = 5;
	self.set (&qfields::lip, 5.0f);
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 16) {
	t0 = self->ad_walkframe == 0.0f;
	if (!QI (t0))
	{
		t1 = self->ad_walkframe == 16.0f;
	}
	if (t0 || t1)
	{
		// self.lip = 0;
		self.set (&qfields::lip, 0.0f);
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep (self, G->cVR_OffHand);
		// else if (self.ad_walkframe == 1 || self.ad_walkframe == 17) self.lip = 4;
	}
	else
	{
		t0 = self->ad_walkframe == 1.0f;
		if (!QI (t0))
		{
			t1 = self->ad_walkframe == 17.0f;
		}
		if (t0 || t1)
		{
			self.set (&qfields::lip, 4.0f);
			// else if (self.ad_walkframe == 7 || self.ad_walkframe == 24)
		}
		else
		{
			t0 = self->ad_walkframe == 7.0f;
			if (!QI (t0))
			{
				t1 = self->ad_walkframe == 24.0f;
			}
			if (t0 || t1)
			{
				// ad_monster_idle_sound();
				qc::ad_monster_idle_sound (self);
			}
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 33) self.ad_walkframe = 0;
	if (self->ad_walkframe > 33.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	self.set (&qfields::frame, 51.0f + self->ad_walkframe);
	// self.think = ad_iceg_walkframe;
	self.set (&qfields::think, G->ad_iceg_walkframe);
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// ad_iceg_FindTarget ();
	qc::ad_iceg_FindTarget (self);
	// if (self.lip > 0) {
	if (self->lip > 0.0f)
	{
		// if (self.ad_movelast) {
		if (self->ad_movelast)
		{
			// if (ad_iceg_CheckTether()) ad_movetogoal(self.lip);
			t0 = qc::ad_iceg_CheckTether (self) != 0.0f;
			if (!QI (t0))
			{
				return;
			}
			qc::ad_movetogoal (self, self->lip);
			// };
			return;
		}
		// else ad_movetogoal(self.lip);
		qc::ad_movetogoal (self, self->lip);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:306
void ad_iceg_walk1 (Ent self)
{
	const FnFrame frame (fnum::ad_iceg_walk1);
	// void() ad_iceg_walk1 = { self.ad_walkframe = 0; ad_iceg_walkframe(); };
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_iceg_walkframe (self);
}

// ad/ad_mon_bossicegolem.qc:310
void ad_iceg_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_runframe);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.style != ad_ICEG_PHASE2) return;
	if (E (G->self)->style != G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (ad_iceg_WaveCheck() == ad_TRUE) {self.ad_th_jump(); return;}
	F (OFS_RETURN) = qc::ad_iceg_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_jump);
		return;
	}
	// self.lip = 8;
	game::self ().set (&qfields::lip, 8.0f);
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 12) {
	t0 = E (G->self)->ad_walkframe == 0.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->ad_walkframe == 12.0f;
	}
	if (t0 || t1)
	{
		// self.lip = 0;
		game::self ().set (&qfields::lip, 0.0f);
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
		// else if (self.ad_walkframe == 1 || self.ad_walkframe == 13) self.lip = 6;
	}
	else
	{
		t0 = E (G->self)->ad_walkframe == 1.0f;
		if (!QI (t0))
		{
			t1 = E (G->self)->ad_walkframe == 13.0f;
		}
		if (t0 || t1)
		{
			game::self ().set (&qfields::lip, 6.0f);
			// else if (self.ad_walkframe == 6 || self.ad_walkframe == 17)
		}
		else
		{
			t0 = E (G->self)->ad_walkframe == 6.0f;
			if (!QI (t0))
			{
				t1 = E (G->self)->ad_walkframe == 17.0f;
			}
			if (t0 || t1)
			{
				// ad_monster_idle_sound();
				qc::ad_monster_idle_sound (game::self ());
			}
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 23) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 23.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 85.0f + E (G->self)->ad_walkframe);
	// self.think = ad_iceg_runframe;
	game::self ().set (&qfields::think, G->ad_iceg_runframe);
	// self.ad_ticktimer = 0.05;
	game::self ().set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->ad_ticktimer);
	// if (self.ad_movelast) {
	if (E (G->self)->ad_movelast)
	{
		// if (ad_iceg_CheckTether()) ad_ai_run(0);
		t0 = qc::ad_iceg_CheckTether (game::self ()) != 0.0f;
		if (QI (t0))
		{
			qc::ad_ai_run (0.0f);
			// else ad_ai_run(self.lip);
			return;
		}
		qc::ad_ai_run (E (G->self)->lip);
		// };
		return;
	}
	// else ad_ai_run(self.lip);
	qc::ad_ai_run (E (G->self)->lip);
	// };
}

// ad/ad_mon_bossicegolem.qc:346
void ad_iceg_run1 ()
{
	const FnFrame frame (fnum::ad_iceg_run1);
	// void() ad_iceg_run1 = { self.ad_walkframe = 0; ad_iceg_runframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_iceg_runframe ();
}

// ad/ad_mon_bossicegolem.qc:351
void ad_iceg_mcharge (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_mcharge);
	// ad_ai_charge(ad_dist);
	qc::ad_ai_charge (self, ad_dist);
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// };
}

// ad/ad_mon_bossicegolem.qc:370
static void ad_iceg_knock12_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_knock12 = [ $knock12, ad_iceg_knock13 ] {ad_iceg_mcharge(5);
	qc::ad_iceg_mcharge (self, 5.0f);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::golem_melee_swipe_wav, 1.0f, G->VR_ATT_DAGGER_);
}

// ad/ad_mon_bossicegolem.qc:375
static void ad_iceg_knock16_act (Ent)
{
	QCPP_VM ();
	// void() ad_iceg_knock16 = [ $knock16, ad_iceg_knock17 ] {ad_iceg_mcharge(1);
	int t1;
	glm::vec3 v0;
	qc::ad_iceg_mcharge (game::self (), 1.0f);
	// self.ad_meleehitsound = "golem/melee_punch.wav";
	game::self ().set (&qfields::ad_meleehitsound, qstr::golem_melee_punch_wav);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash (30.0f);
	// if (self.ad_meleecontact == ad_FALSE) {
	if (E (G->self)->ad_meleecontact == G->cVR_OffHand)
	{
		// self.pos1 = self.enemy.origin - self.origin;
		v0 = E (E (G->self)->enemy)->origin - E (G->self)->origin;
		game::self ().set (&qfields::pos1, v0);
		// self.pos1_z = 0;
		QSETF (G->self, fld::pos1_z, 608135, 0.0f);
		// self.pos1 = normalize(self.pos1);
		QSETV (OFS_RETURN, qbi::normalize (E (G->self)->pos1));
		QSETV3 (G->self, fld::pos1, 608139, QV (OFS_RETURN));
		// self.enemy.velocity = self.enemy.velocity + self.pos1 * 400;
		v0 = E (E (G->self)->enemy)->velocity + (E (G->self)->pos1 * 400.0f);
		Ent (E (G->self)->enemy).set (&qfields::velocity, v0);
		// self.enemy.velocity_z = self.enemy.velocity_z + 250;
		QSETF (E (G->self)->enemy, fld::velocity_z, 608153, E (E (G->self)->enemy)->velocity.z + 250.0f);
		// self.enemy.flags = self.enemy.flags - (self.enemy.flags & ad_FL_ONGROUND);
		t1 = QI (E (E (G->self)->enemy)->flags - (float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_ONGROUND_));
		Ent (E (G->self)->enemy).set (&qfields::flags, QF (t1));
	}
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_bossicegolem.qc:407
void ad_iceg_shardanimate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_shardanimate);
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// self.lip = 1 - (self.frame / 11);
	self.set (&qfields::lip, 1.0f - (self->frame / 11.0f));
	// self.lip = self.lip * 0.5;
	self.set (&qfields::lip, self->lip * 0.5f);
	// self.alpha = self.lip;
	self.set (&qfields::alpha, self->lip);
	// if (self.frame > 10) ad_entity_remove(self, 0.1);
	if (self->frame > 10.0f)
	{
		qc::ad_entity_remove (self, 0.100000001f);
		// };
		return;
	}
	// else self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_bossicegolem.qc:421
void ad_iceg_shardtrail (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_shardtrail);
	int ad_oring, t0, t1;
	glm::vec3 v0;
	// ad_oring = spawn();
	ad_oring = bi::spawn ().ofs ();
	// ad_oring.owner = self;
	Ent (ad_oring).set (&qfields::owner, self);
	// ad_oring.solid = ad_SOLID_NOT;   // No interaction with world
	Ent (ad_oring).set (&qfields::solid, 0.0f);
	// ad_oring.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	Ent (ad_oring).set (&qfields::movetype, 0.0f);
	// setmodel(ad_oring, ad_MODEL_PROJ_RINGBLAST);
	bi::setmodel (Ent (ad_oring), Str (G->ad_MODEL_PROJ_RINGBLAST));
	// setsize(ad_oring, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (Ent (ad_oring), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(ad_oring, self.origin);
	bi::setorigin (Ent (ad_oring), self->origin);
	// ad_oring.alpha = 0.5;
	Ent (ad_oring).set (&qfields::alpha, 0.5f);
	// ad_oring.skin = 3;
	Ent (ad_oring).set (&qfields::skin, 3.0f);
	// self.pos2 = normalize(self.velocity);
	self.set (&qfields::pos2, qbi::normalize (self->velocity));
	// ad_oring.angles = vectoangles(self.pos2);
	Ent (ad_oring).set (&qfields::angles, bi::vectoangles (self->pos2));
	// ad_oring.think = ad_iceg_shardanimate;
	Ent (ad_oring).set (&qfields::think, G->ad_iceg_shardanimate);
	// ad_oring.nextthink = time + 0.1;
	Ent (ad_oring).set (&qfields::nextthink, G->time + 0.100000001f);
	// if (!self.ad_pain_finished) {
	if (!QI (self->ad_pain_finished))
	{
		// self.ad_pain_finished = ad_TRUE;
		self.set (&qfields::ad_pain_finished, G->TRUE_);
		// if (ad_ext_dppart) {
		if (G->ad_ext_dppart != 0.0f)
		{
			// self.ad_traileffectnum = particleeffectnum(ad_DPP_TRPLASMA);
			self.set (&qfields::ad_traileffectnum, bi::particleeffectnum (Str (G->ad_DPP_TRPLASMA)));
			// self.effects = 0;
			self.set (&qfields::effects, 0.0f);
		}
		// else {
		// if (!ad_ext_dppart) {
	}
	else if (!QI (G->ad_ext_dppart))
	{
		// self.oldorigin = ad_crandom() * '1 1 1';
		v0 = qc::ad_crandom () * glm::vec3 (1.0f, 1.0f, 1.0f);
		self.set (&qfields::oldorigin, v0);
		// self.lip = 40 + rint(random()*8);
		t0 = QI (40.0f + qbi::rint (qbi::random () * 8.0f));
		self.set (&qfields::lip, QF (t0));
		// particle (self.origin, self.oldorigin, self.lip, 8 + rint(random()*8));
		t0 = QI (8.0f + qbi::rint (qbi::random () * 8.0f));
		bi::particle (self->origin, self->oldorigin, self->lip, QF (t0));
		// self.lip = 198 + rint(random()*4);
		t0 = QI (198.0f + qbi::rint (qbi::random () * 4.0f));
		self.set (&qfields::lip, QF (t0));
		// particle (self.origin, self.oldorigin, self.lip, 4 + rint(random()*4));
		t0 = QI (4.0f + qbi::rint (qbi::random () * 4.0f));
		bi::particle (self->origin, self->oldorigin, self->lip, QF (t0));
	}
	// self.think = ad_iceg_shardtrail;
	self.set (&qfields::think, G->ad_iceg_shardtrail);
	// self.nextthink = time + 0.05 + random()*0.05;
	t0 = QI (G->time + 0.0500000007f);
	t1 = QI (qbi::random () * 0.0500000007f);
	t0 = QI (QF (t0) + QF (t1));
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// ad/ad_mon_bossicegolem.qc:473
void ad_iceg_icestorm (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_icestorm);
	float ad_zpart, t0;
	glm::vec3 ad_org, ad_targ_org, ad_dir, ad_yrand, ad_zrand, v0;
	// if (!ad_targ) return;
	if (!ad_targ)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.3)
	if (self->lip < 0.300000012f)
	{
		// sound (self, ad_CHAN_WEAPON, "golem/iceshard1.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->TRUE_, qstr::golem_iceshard1_wav, 1.0f, G->VR_ATT_DAGGER_);
		// else if (self.lip  < 0.6)
	}
	else if (self->lip < 0.600000024f)
	{
		// sound (self, ad_CHAN_WEAPON, "golem/iceshard2.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->TRUE_, qstr::golem_iceshard2_wav, 1.0f, G->VR_ATT_DAGGER_);
		// else
		// sound (self, ad_CHAN_WEAPON, "golem/iceshard3.wav", 1, ad_ATTN_IDLE);
	}
	else
	{
		qc::sound (self, G->TRUE_, qstr::golem_iceshard3_wav, 1.0f, G->VR_ATT_DAGGER_);
		// ad_ai_face();
	}
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if (ad_targ.ad_bsporigin) ad_targ_org = ad_bmodel_origin(ad_targ);
	if (E (ad_targ)->ad_bsporigin != 0.0f)
	{
		ad_targ_org = qc::ad_bmodel_origin (ad_targ);
		// else ad_targ_org = ad_targ.origin;
	}
	else
	{
		ad_targ_org = E (ad_targ)->origin;
		// ad_org = self.origin + ad_attack_vector('20 0 64');
	}
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (glm::vec3 (20.0f, 0.0f, 64.0f));
	// ad_zpart = 20 + rint(random()*20);
	ad_zpart = 20.0f + qbi::rint (qbi::random () * 20.0f);
	// ad_particle_explode(ad_org, ad_zpart, 1+random(), ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_UPWARD);
	t0 = 1.0f + qbi::random ();
	qc::ad_particle_explode (self, ad_org, ad_zpart, t0, G->FL_CLIENT_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// ad_yrand = (ad_crandom()*10)*v_right;
	t0 = qc::ad_crandom () * 10.0f;
	ad_yrand = t0 * G->v_right;
	// ad_zrand = (ad_crandom()*10)*v_up;
	t0 = qc::ad_crandom () * 10.0f;
	ad_zrand = t0 * G->v_up;
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset) + ad_yrand + ad_zrand;
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	ad_org = (v0 + ad_yrand) + ad_zrand;
	// ad_dir = (ad_targ_org - ad_org) + (v_right*(ad_crandom()*50));
	v0 = ad_targ_org - ad_org;
	t0 = qc::ad_crandom () * 50.0f;
	ad_dir = v0 + (G->v_right * t0);
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize (ad_dir);
	// self.ad_attack_speed = ad_SPEED_ICEGSHARD + (ad_skill * ad_SPEED_ICEGSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ICEG1, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ICEG1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossicegolem.qc:518
void ad_iceg_magtime (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magtime);
	// void() ad_iceg_magtime = {self.ad_ticktimer = 0.05; self.nextthink = time + self.ad_ticktimer;};
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
}

// ad/ad_mon_bossicegolem.qc:520
static void ad_iceg_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_magic1 = [ $magic1, ad_iceg_magic2 ] {ad_iceg_magtime();ad_ai_face();
	qc::ad_iceg_magtime (self);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1.5;
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// sound (self, ad_CHAN_WEAPON, "golem/icestorm.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::golem_icestorm_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossicegolem.qc:541
static void ad_iceg_magic19_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_magic19 = [ $magic19, ad_iceg_magic20 ] {ad_iceg_magtime();ad_ai_face();
	qc::ad_iceg_magtime (self);
	qc::ad_ai_face (self);
	// if (ad_skill > ad_SKILL_NORMAL) ad_iceg_icestorm(self.enemy);
	if (G->ad_skill > G->TRUE_)
	{
		qc::ad_iceg_icestorm (self, self->enemy);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:545
static void ad_iceg_magic21_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_magic21 = [ $magic21, ad_iceg_magic22 ] {ad_iceg_magtime();ad_ai_face();
	qc::ad_iceg_magtime (self);
	qc::ad_ai_face (self);
	// if (ad_skill > ad_SKILL_HARD) ad_iceg_icestorm(self.enemy);
	if (G->ad_skill > G->VR_ATT_DAGGER_)
	{
		qc::ad_iceg_icestorm (self, self->enemy);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:556
void ad_iceg_ceilingrubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_ceilingrubble);
	int t0, t1;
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
	// traceline(self.enemy.origin, self.enemy.origin+'0 0 1024', ad_TRUE, self.enemy);
	bi::traceline (E (self->enemy)->origin, E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, 1024.0f), G->TRUE_, self->enemy);
	// self.pos2 = trace_endpos;
	self.set (&qfields::pos2, G->trace_endpos);
	// if (vlen(self.enemy.origin - self.pos2) < 64) return;
	t0 = QI (qbi::vlen (E (self->enemy)->origin - self->pos2) < 64.0f);
	if (t0)
	{
		return;
	}
	// self.ad_attachment = spawn();
	self.set (&qfields::ad_attachment, bi::spawn ());
	// self.ad_attachment.origin = trace_endpos - self.dest2;
	self->ad_attachment.set (&qfields::origin, G->trace_endpos - self->dest2);
	// self.ad_attachment.owner = self;
	self->ad_attachment.set (&qfields::owner, self);
	// self.ad_attachment.style = ad_BTYPE_ROCK;
	self->ad_attachment.set (&qfields::style, G->TRUE_);
	// self.ad_attachment.ad_brkimpsound = ad_BTYPE_ROCK;
	self->ad_attachment.set (&qfields::ad_brkimpsound, G->TRUE_);
	// self.ad_attachment.ad_brkobjects = ad_BTYPE_ROCK;
	self->ad_attachment.set (&qfields::ad_brkobjects, G->TRUE_);
	// self.ad_attachment.ad_brkvelbase = self.ad_brkvelbase;
	self->ad_attachment.set (&qfields::ad_brkvelbase, self->ad_brkvelbase);
	// self.ad_attachment.ad_brkveladd = self.ad_brkveladd;
	self->ad_attachment.set (&qfields::ad_brkveladd, self->ad_brkveladd);
	// self.ad_attachment.ad_brkavel = 200;
	self->ad_attachment.set (&qfields::ad_brkavel, 200.0f);
	// self.ad_attachment.ad_brkfade = self.ad_brkfade;
	self->ad_attachment.set (&qfields::ad_brkfade, self->ad_brkfade);
	// self.ad_attachment.noise = ad_SOUND_BRK_ROCK;
	self->ad_attachment.set (&qfields::noise, game::Str (G->ad_SOUND_BRK_ROCK));
	// self.ad_attachment.noise1 = ad_SOUND_IMP_ROCK1;
	self->ad_attachment.set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_ROCK1));
	// self.ad_attachment.noise2 = ad_SOUND_IMP_ROCK2;
	self->ad_attachment.set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_ROCK2));
	// self.ad_attachment.ad_brkimpqty = 2;
	self->ad_attachment.set (&qfields::ad_brkimpqty, 2.0f);
	// self.ad_attachment.ad_brkobj1 = self.ad_brkobj1;
	self->ad_attachment.set (&qfields::ad_brkobj1, self->ad_brkobj1);
	// self.ad_attachment.ad_brkobj2 = self.ad_brkobj2;
	self->ad_attachment.set (&qfields::ad_brkobj2, self->ad_brkobj2);
	// self.ad_attachment.ad_brkobjqty = 2;
	self->ad_attachment.set (&qfields::ad_brkobjqty, 2.0f);
	// self.ad_attachment.pos1 = self.dest1;
	self->ad_attachment.set (&qfields::pos1, self->dest1);
	// self.ad_attachment.cnt = 5 + random() * 5;
	t0 = self->ad_attachment.ofs ();
	t1 = QI (qbi::random () * 5.0f);
	Ent (t0).set (&qfields::cnt, 5.0f + QF (t1));
	// self.ad_attachment.count = 5 + random() * 5;
	t0 = self->ad_attachment.ofs ();
	t1 = QI (qbi::random () * 5.0f);
	Ent (t0).set (&qfields::count, 5.0f + QF (t1));
	// self.ad_attachment.movedir = '0 -2 0';
	self->ad_attachment.set (&qfields::movedir, glm::vec3 (0.0f, -2.0f, 0.0f));
	// self.ad_attachment.angles = '0 0 0';
	self->ad_attachment.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (self.dmg > 0) self.ad_attachment.spawnflags = ad_BREAK_MOVEDIR | ad_BREAK_DAMAGE;
	if (self->dmg > 0.0f)
	{
		self->ad_attachment.set (&qfields::spawnflags, 4112.0f);
		// else self.ad_attachment.spawnflags = ad_BREAK_MOVEDIR;
	}
	else
	{
		self->ad_attachment.set (&qfields::spawnflags, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// if (self.dmg > 0) self.ad_attachment.dmg = self.dmg;
	}
	if (self->dmg > 0.0f)
	{
		self->ad_attachment.set (&qfields::dmg, self->dmg);
		// else self.ad_attachment.dmg = 2;
	}
	else
	{
		self->ad_attachment.set (&qfields::dmg, 2.0f);
		// self.ad_attachment.ad_classtype = ad_CT_FUNCBREAKSPN;
	}
	self->ad_attachment.set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKSPN);
	// self.ad_attachment.ad_classgroup = ad_CG_BREAKABLE;
	self->ad_attachment.set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	self->ad_attachment.set (&qfields::solid, 0.0f);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	self->ad_attachment.set (&qfields::movetype, 0.0f);
	// self.ad_attachment.ad_brkvol = self.ad_brkvol;
	self->ad_attachment.set (&qfields::ad_brkvol, self->ad_brkvol);
	// self.ad_attachment.think = ad_funcbreakable_use;
	self->ad_attachment.set (&qfields::think, G->ad_funcbreakable_use);
	// self.ad_attachment.nextthink = time + 0.05;
	self->ad_attachment.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_mon_bossicegolem.qc:614
void ad_iceg_footstomp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_footstomp);
	// void() ad_iceg_footstomp = {self.ad_ticktimer = 0.05;self.nextthink = time + self.ad_ticktimer;};
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
}

// ad/ad_mon_bossicegolem.qc:617
static void ad_iceg_stomp1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_stomp1 = [ $stomp1, ad_iceg_stomp2 ] {ad_iceg_footstomp();
	qc::ad_iceg_footstomp (self);
	// self.ad_pain_finished = time + self.ad_pain_timeout;};
	self.set (&qfields::ad_pain_finished, G->time + self->ad_pain_timeout);
}

// ad/ad_mon_bossicegolem.qc:619
static void ad_iceg_stomp2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_stomp2 = [ $stomp2, ad_iceg_stomp3 ] {ad_iceg_footstomp();
	qc::ad_iceg_footstomp (self);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL (608701, 5, qct::sound);
}

// ad/ad_mon_bossicegolem.qc:631
static void ad_iceg_stomp13_act (Ent)
{
	QCPP_VM ();
	// void() ad_iceg_stomp13 = [ $stomp13, ad_iceg_stomp14 ] {
	// ad_iceg_footstomp(); self.ad_meleehitsound = "golem/groundslam.wav";
	qc::ad_iceg_footstomp (game::self ());
	game::self ().set (&qfields::ad_meleehitsound, qstr::golem_groundslam_wav);
	// ad_ai_shockwave(ad_MONAI_STOMPIMPACT, ad_MONAI_STOMPDAMAGE, ad_MONAI_STOMPICERADIUS, ad_MONAI_STOMPFORWARD, ad_MONAI_STOMPUP);
	qc::ad_ai_shockwave (G->ad_MONAI_STOMPIMPACT,
	                     G->IID_LAVA_NAILGUN_,
	                     G->ad_CG_DCAPTAIN,
	                     G->VR_GRENSHOT_KNOCK_MIN_,
	                     G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_iceg_ceilingrubble();
	qc::ad_iceg_ceilingrubble (game::self ());
	// };
}

// ad/ad_mon_bossicegolem.qc:647
static void ad_iceg_stomp24_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_stomp24 = [ $stomp24, ad_iceg_run1 ] {ad_iceg_footstomp();
	qc::ad_iceg_footstomp (self);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// ad_iceg_CheckCombo();
	qc::ad_iceg_CheckCombo (self);
	// };
}

// ad/ad_mon_bossicegolem.qc:657
void ad_iceg_aiturn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_aiturn);
	glm::vec3 v0;
	// if (self.ad_enemytarget) {
	if (self->ad_enemytarget)
	{
		// if (self.ad_enemytarget.ad_bsporigin)
		if (E (self->ad_enemytarget)->ad_bsporigin != 0.0f)
		{
			// self.pos1 = ad_bmodel_origin(self.ad_enemytarget);
			self.set (&qfields::pos1, qc::ad_bmodel_origin (self->ad_enemytarget));
			// else self.pos1 = self.ad_enemytarget.origin;
		}
		else
		{
			v0 = E (self->ad_enemytarget)->origin;
			self.set (&qfields::pos1, v0);
			// self.ideal_yaw = vectoyaw(self.pos1 - self.origin);
		}
		self.set (&qfields::ideal_yaw, bi::vectoyaw (self->pos1 - self->origin));
		// ChangeYaw ();
		bi::ChangeYaw ();
		// if ((self.ideal_yaw - 10) > self.angles_y) self.ad_attack_elev = ad_TRUE;
		if ((self->ideal_yaw - 10.0f) > self->angles.y)
		{
			self.set (&qfields::ad_attack_elev, G->TRUE_);
			// };
			return;
		}
		// else if ((self.ideal_yaw + 10)<self.angles_y) self.ad_attack_elev = ad_TRUE;
		if ((self->ideal_yaw + 10.0f) < self->angles.y)
		{
			self.set (&qfields::ad_attack_elev, G->TRUE_);
			// };
			return;
		}
		// else self.ad_attack_elev = ad_FALSE;
		self.set (&qfields::ad_attack_elev, 0.0f);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:676
void ad_iceg_waveface (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveface);
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// ad_iceg_aiturn();
	qc::ad_iceg_aiturn (self);
	// };
}

// ad/ad_mon_bossicegolem.qc:695
static void ad_iceg_waveb10_act (Ent self)
{
	// void() ad_iceg_waveb10 = [ $magic10, ad_iceg_waveb11 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
	}
}

// ad/ad_mon_bossicegolem.qc:697
static void ad_iceg_waveb11_act (Ent self)
{
	// void() ad_iceg_waveb11 = [ $magic11, ad_iceg_waveb12 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
	}
}

// ad/ad_mon_bossicegolem.qc:699
static void ad_iceg_waveb12_act (Ent self)
{
	// void() ad_iceg_waveb12 = [ $magic12, ad_iceg_waveb13 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
	}
}

// ad/ad_mon_bossicegolem.qc:701
static void ad_iceg_waveb13_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_waveb13 = [ $magic13, ad_iceg_waveb14 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) {
	if (self->ad_enemytarget)
	{
		// ad_iceg_icestorm(self.ad_enemytarget);
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
		// ad_trigger_ent(self.ad_enemytarget, self);
		qc::ad_trigger_ent (self->ad_enemytarget, G->self);
		// self.ad_enemytarget = find(world, targetname, self.ad_attachment2.noise2);
		self.set (&qfields::ad_enemytarget, bi::find (G->world, fld::targetname, E (self->ad_attachment2)->noise2));
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:717
static void ad_iceg_waveb17_act (Ent self)
{
	// void() ad_iceg_waveb17 = [ $magic17, ad_iceg_waveb18 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
	}
}

// ad/ad_mon_bossicegolem.qc:719
static void ad_iceg_waveb18_act (Ent self)
{
	// void() ad_iceg_waveb18 = [ $magic18, ad_iceg_waveb19 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
	}
}

// ad/ad_mon_bossicegolem.qc:721
static void ad_iceg_waveb19_act (Ent self)
{
	// void() ad_iceg_waveb19 = [ $magic19, ad_iceg_waveb20 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
	}
}

// ad/ad_mon_bossicegolem.qc:723
static void ad_iceg_waveb20_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_waveb20 = [ $magic20, ad_iceg_waveb21 ] {ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// if (self.ad_enemytarget) {
	if (self->ad_enemytarget)
	{
		// ad_iceg_icestorm(self.ad_enemytarget);
		qc::ad_iceg_icestorm (self, self->ad_enemytarget);
		// ad_trigger_ent(self.ad_enemytarget, self);
		qc::ad_trigger_ent (self->ad_enemytarget, G->self);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:735
static void ad_iceg_waveb24_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_waveb24 = [ $magic24, ad_iceg_run1 ] {
	int t0;
	// self.style = ad_ICEG_PHASE2;
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self, ad_FALSE);
	qc::ad_Resist_ChangeType (self, G->cVR_OffHand);
	// ad_iceg_waveface();
	qc::ad_iceg_waveface (self);
	// self.ad_pain_finished = self.ad_attack_finished = time + 2;
	t0 = QI (G->time + 2.0f);
	self.set (&qfields::ad_attack_finished, QF (t0));
	self.set (&qfields::ad_pain_finished, QF (t0));
	// };
}

// ad/ad_mon_bossicegolem.qc:745
void ad_iceg_turnframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_turnframe);
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 16) ad_monster_footstep(ad_FALSE);
	if (self->ad_walkframe == 0.0f || self->ad_walkframe == 16.0f)
	{
		qc::ad_monster_footstep (self, G->cVR_OffHand);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 33) self.ad_walkframe = 0;
	if (self->ad_walkframe > 33.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	self.set (&qfields::frame, 51.0f + self->ad_walkframe);
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// ad_iceg_aiturn();
	qc::ad_iceg_aiturn (self);
	// if (self.ad_attack_elev == ad_FALSE) self.think = ad_iceg_waveb1;
	if (self->ad_attack_elev == G->cVR_OffHand)
	{
		self.set (&qfields::think, G->ad_iceg_waveb1);
		// };
		return;
	}
	// else self.think = ad_iceg_turnframe;
	self.set (&qfields::think, G->ad_iceg_turnframe);
	// };
}

// ad/ad_mon_bossicegolem.qc:768
void ad_iceg_waveboundary (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveboundary);
	// self.ad_enemytarget = find(world, targetname, self.ad_attachment2.noise1);
	self.set (&qfields::ad_enemytarget, bi::find (G->world, fld::targetname, E (self->ad_attachment2)->noise1));
	// if (!self.ad_enemytarget) {
	if (!self->ad_enemytarget)
	{
		// self.ad_enemytarget = find(world, targetname, self.ad_attachment2.noise2);
		self.set (&qfields::ad_enemytarget, bi::find (G->world, fld::targetname, E (self->ad_attachment2)->noise2));
		// if (!self.ad_enemytarget) self.ad_enemytarget = self.enemy;
		if (!self->ad_enemytarget)
		{
			self.set (&qfields::ad_enemytarget, self->enemy);
		}
		// if (!self.ad_enemytarget) {
	}
	if (!self->ad_enemytarget)
	{
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
		// self.ad_ticktimer = 0.05;
		self.set (&qfields::ad_ticktimer, 0.0500000007f);
		// self.nextthink = time + self.ad_ticktimer;
		self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
		// };
		return;
	}
	// self.style = ad_ICEG_PHASE3;
	self.set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType (self, G->TRUE_);
	// sound (self, ad_CHAN_WEAPON, "golem/icestorm.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::golem_icestorm_wav, 1.0f, G->TRUE_);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_iceg_turnframe();
	qc::ad_iceg_turnframe (self);
	// };
}

// ad/ad_mon_bossicegolem.qc:800
void ad_iceg_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_pain);
	float t0;
	// if (ad_iceg_WaveCheck() == ad_TRUE) {self.ad_th_jump(); return;}
	F (OFS_RETURN) = qc::ad_iceg_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_jump);
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound2.bits ())), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:818
void ad_iceg_fadeout (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_fadeout);
	float t0;
	// self.origin_z = self.origin_z - 0.2; // Slowly sink into the ground (melting)
	QSETF (self, fld::origin_z, 609080, self->origin.z - 0.200000003f);
	// self.alpha = 1 - ((time - self.ltime) / 1);
	self.set (&qfields::alpha, 1.0f - (G->time - self->ltime));
	// if (random() < 0.1) ad_SpawnProjectileSmoke(self.origin, 200, 100, 100);
	t0 = qbi::random () < 0.100000001f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 100.0f, 100.0f);
	}
	// if (self.alpha <= 0) ad_entity_hide(self);
	if (self->alpha <= 0.0f)
	{
		qc::ad_entity_hide (self);
		// };
		return;
	}
	// else self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
}

// ad/ad_mon_bossicegolem.qc:828
void ad_iceg_startfade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_startfade);
	const Ent self = game::self ();
	// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
	if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_message2, G->self);
	}
	// self.frame = $death22;
	self.set (&qfields::frame, 178.0f);
	// self.alpha = 0.99;
	self.set (&qfields::alpha, 0.99000001f);
	// self.ltime = time + 2;
	self.set (&qfields::ltime, G->time + 2.0f);
	// self.think = ad_iceg_fadeout;
	self.set (&qfields::think, G->ad_iceg_fadeout);
	// ad_iceg_fadeout();
	qc::ad_iceg_fadeout (self);
	// };
}

// ad/ad_mon_bossicegolem.qc:842
void ad_iceg_brk (Ent self, float ad_fdist)
{
	const FnFrame frame (fnum::ad_iceg_brk);
	bool t0;
	// if (ad_fdist > 0) ad_ai_forward(ad_fdist);
	if (ad_fdist > 0.0f)
	{
		qc::ad_ai_forward (self, ad_fdist);
	}
	// if (random() < 0.2) ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 50.0f, 150.0f);
	}
	// if (random() < 0.4) ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
	t0 = qbi::random () < 0.400000006f;
	if (t0)
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 300.0f, 50.0f, 150.0f);
	}
	// if (random() < 0.6) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	t0 = qbi::random () < 0.600000024f;
	if (t0)
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 50.0f, 250.0f);
	}
	// if (random() < 0.3) ad_ThrowGib(11, 1); // Small Golem rock
	t0 = qbi::random () < 0.300000012f;
	if (t0)
	{
		qc::ad_ThrowGib (self, 11.0f, 1.0f);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:872
static void ad_iceg_death22_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_death22 = [ $death22, ad_iceg_startfade] {
	float t0, t1;
	// self.nextthink = time + 4 + random()*4;
	t0 = G->time + 4.0f;
	t1 = qbi::random () * 4.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// };
}

// ad/ad_mon_bossicegolem.qc:880
void ad_iceg_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_die);
	// self.deadflag = ad_DEAD_DEAD; // Nour bites the dust
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// self.style = ad_ICEG_PHASE4; // Heavy Water
	self.set (&qfields::style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// sound (self, ad_CHAN_BODY, "golem/death.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::golem_death_wav, 1.0f, G->TRUE_);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// ad_iceg_death1 ();
	game::playFrame (G->ad_iceg_death1, self);
	// };
}

// ad/ad_mon_bossicegolem.qc:894
void ad_iceg_birth (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_birth);
	float t0;
	// if (random() < 0.4) ad_SpawnProjectileSmoke(self.origin, 200, 100, 100);
	t0 = qbi::random () < 0.400000006f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 100.0f, 100.0f);
	}
	// if (random() < 0.8) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	t0 = qbi::random () < 0.800000012f;
	if (QI (t0))
	{
		qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 50.0f, 250.0f);
	}
	// if (random() < 0.1) ad_ThrowGib(11, 1); // Small Golem rock
	t0 = qbi::random () < 0.100000001f;
	if (QI (t0))
	{
		qc::ad_ThrowGib (self, 11.0f, 1.0f);
	}
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// };
}

// ad/ad_mon_bossicegolem.qc:904
static void ad_iceg_wake1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_wake1 =[ $birth1, ad_iceg_wake2 ] {
	// self.use = ad_SUB_Null;    // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_ICEG_PHASE2;   // Free to fight
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// self.yaw_speed = 20 + (ad_skill * 4); // Really Fast Speed
	self.set (&qfields::yaw_speed, 20.0f + (G->ad_skill * 4.0f));
	// if (ad_activator.flags & ad_FL_CLIENT) {
	if ((float)((int)E (G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.goalentity = self.enemy = ad_activator;
		self.set (&qfields::enemy, G->ad_activator);
		self.set (&qfields::goalentity, G->ad_activator);
		// else self.enemy = world;
	}
	else
	{
		self.set (&qfields::enemy, G->world);
		// self.ad_th_stand = ad_iceg_stand1;
	}
	self.set (&qfields::ad_th_stand, G->ad_iceg_stand1);
	// self.ad_th_walk = ad_iceg_walk1;
	self.set (&qfields::ad_th_walk, G->ad_iceg_walk1);
	// self.ad_th_run = ad_iceg_run1;
	self.set (&qfields::ad_th_run, G->ad_iceg_run1);
	// self.ad_th_melee = ad_iceg_knock1;
	self.set (&qfields::ad_th_melee, G->ad_iceg_knock1);
	// self.ad_th_missile = ad_iceg_magic1;
	self.set (&qfields::ad_th_missile, G->ad_iceg_magic1);
	// self.ad_th_updmissile = ad_iceg_shardtrail;
	self.set (&qfields::ad_th_updmissile, G->ad_iceg_shardtrail);
	// self.ad_th_charge = ad_iceg_magic7;
	self.set (&qfields::ad_th_charge, G->ad_iceg_magic7);
	// self.ad_th_slide = ad_iceg_stomp1;
	self.set (&qfields::ad_th_slide, G->ad_iceg_stomp1);
	// self.ad_th_jump = ad_iceg_waveboundary;
	self.set (&qfields::ad_th_jump, G->ad_iceg_waveboundary);
	// self.ad_th_pain = ad_iceg_pain;
	self.set (&qfields::ad_th_pain, G->ad_iceg_pain);
	// self.ad_th_die = ad_iceg_die;
	self.set (&qfields::ad_th_die, G->ad_iceg_die);
	// self.ad_pain_finished = time + 3;  // Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// ad_iceg_birth();
	qc::ad_iceg_birth (self);
	// sound (self, ad_CHAN_BODY, "golem/wakestatue.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::golem_wakestatue_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossicegolem.qc:950
static void ad_iceg_tranB1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_iceg_tranB1 = [ $tranB1, ad_iceg_tranB2 ] {
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (609424, 5, qct::sound);
	// ad_iceg_birth();
	qc::ad_iceg_birth (self);
	// ad_ai_forward(8);
	qc::ad_ai_forward (self, 8.0f);
	// };
}

// ad/ad_mon_bossicegolem.qc:966
static void ad_iceg_tranB13_act (Ent)
{
	QCPP_VM ();
	// void() ad_iceg_tranB13 = [ $tranB13, ad_iceg_run1 ] {
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// self.takedamage = ad_DAMAGE_YES; // Can take damage
	game::self ().set (&qfields::takedamage, G->TRUE_);
	// self.style = ad_ICEG_PHASE2;  // Time to fight!
	game::self ().set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self,ad_FALSE); // restore resistance
	qc::ad_Resist_ChangeType (G->self, G->cVR_OffHand);
	// self.ad_walkframe = 13;   // Mid way through set
	game::self ().set (&qfields::ad_walkframe, 13.0f);
	// ad_iceg_runframe();
	qc::ad_iceg_runframe ();
	// };
}

// ad/ad_mon_bossicegolem.qc:979
void ad_iceg_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_setup);
	const Ent self = game::self ();
	int t0;
	// VR_AD_MonsterSetup();
	qc::VR_AD_MonsterSetup ();
	// self.use = ad_SUB_Null;  // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_ICEG_PHASE1; // Bursting intro sequence
	self.set (&qfields::style, G->TRUE_);
	// self.flags = ad_FL_MONSTER; // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (G->self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.takedamage = ad_DAMAGE_NO; // No damage, statue time
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	self.set (&qfields::ad_noinfighting, G->TRUE_);
	// self.skin = 1;     // Frozen skin
	self.set (&qfields::skin, 1.0f);
	// self.ad_blockudeath = ad_TRUE;  // No humanoid death
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_bleedcolour = 16;   // Brown dust/dirt
	self.set (&qfields::ad_bleedcolour, 16.0f);
	// self.ad_meleerange = ad_MONAI_MELEEGOLEM;
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_attack_offset = '10 0 112'; // Ice storm
	self.set (&qfields::ad_attack_offset, glm::vec3 (10.0f, 0.0f, 112.0f));
	// self.ad_gibhealth = -1000;   // Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_finished = self.ad_attack_finished = ad_LARGE_TIMER;
	self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	self.set (&qfields::ad_pain_finished, G->ad_LARGE_TIMER);
	// self.ad_resist_shells = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_nails = self.ad_resist_rockets = 0.75;
	self.set (&qfields::ad_resist_rockets, 0.75f);
	self.set (&qfields::ad_resist_nails, 0.75f);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	self.set (&qfields::ad_reflectnails, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save (G->self);
	// ad_Resist_ChangeType(self,ad_TRUE); // resist everything
	qc::ad_Resist_ChangeType (G->self, G->TRUE_);
	// self.ad_bosswave = 1;
	self.set (&qfields::ad_bosswave, 1.0f);
	// self.ad_bosswavetotal = 5;
	self.set (&qfields::ad_bosswavetotal, 5.0f);
	// self.ad_bosswaveqty = 500;
	self.set (&qfields::ad_bosswaveqty, 500.0f);
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI (self->ad_bosswavetotal * self->ad_bosswaveqty);
	self.set (&qfields::max_health, QF (t0));
	// ad_iceg_WaveSetupHP();
	qc::ad_iceg_WaveSetupHP (self);
	// self.ad_th_checkattack = ad_IcegCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_IcegCheckAttack);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// self.ad_th_missile = self.ad_th_die = ad_SUB_Null;
	self.set (&qfields::ad_th_die, G->ad_SUB_Null);
	self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
	// self.ad_th_pain = ad_SUB_Null_pain;
	self.set (&qfields::ad_th_pain, G->ad_SUB_Null_pain);
	// self.origin_z = self.origin_z + 1;
	QSETF (G->self, fld::origin_z, 609601, self->origin.z + 1.0f);
	// droptofloor();
	bi::droptofloor ();
	// if (!ad_walkmove(0,0)) {
	t0 = QI (qc::ad_walkmove (self, 0.0f, 0.0f));
	if (!t0)
	{
		// dprint ("\b[STUCK]\b "); dprint (self.classname);
		// dprint (" at "); dprint (vtos(self.origin));
		// dprint ("\n");
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->classname, qstr::at, self->origin, qstr::nl_2);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
	}
	// if (self.ad_tethertarget != "") {
	if (QI (QCPP_SNE (self->ad_tethertarget, qstr::empty)))
	{
		// self.ad_movelast = find(world,targetname,self.ad_tethertarget);
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_tethertarget));
		// if (self.ad_movelast.ad_classtype != ad_CT_PATHCORNER) {
		if (E (self->ad_movelast)->ad_classtype != G->ad_PARTICLE_STYLE_BLASTBELT)
		{
			// dprint("\b[ICEG]\b Tether marker not path_corner!\n");
			bi::dprint (qstr::tether_marker_not_path_corner_nl);
			// ad_spawn_marker(self.ad_movelast.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker (E (self->ad_movelast)->origin, G->cVR_OffHand);
			// self.ad_movelast = world;
			self.set (&qfields::ad_movelast, G->world);
			// else ad_spawn_marker(self.ad_movelast.origin, ad_SPNMARK_GREEN);
		}
		else
		{
			qc::ad_spawn_marker (E (self->ad_movelast)->origin, G->VR_ATT_DAGGER_);
			// if (!self.ad_tetherrange) self.ad_tetherrange = ad_MONAI_MAXICEG;
		}
		if (!QI (self->ad_tetherrange))
		{
			self.set (&qfields::ad_tetherrange, G->GH_HOLD_SPEED_);
		}
		// self.ad_tethertarget = "";
	}
	self.set (&qfields::ad_tethertarget, qstr::empty);
	// self.ad_message2 = self.target;
	self.set (&qfields::ad_message2, self->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	self.set (&qfields::ad_deathtarget, qstr::empty);
	self.set (&qfields::ad_target2, qstr::empty);
	self.set (&qfields::target, qstr::empty);
	// self.use = ad_iceg_wake1;
	self.set (&qfields::use, G->ad_iceg_wake1);
	// };
}

// ad/ad_mon_bossicegolem.qc:1072
void ad_monster_icegolem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_icegolem);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bossicegolem.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_bossicegolem_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_RINGSHOCK); // Ground shockwave
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGSHOCK));
	// precache_model (ad_MODEL_PROJ_RINGBLAST); // Ice ring shockwave
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGBLAST));
	// precache_model (ad_MODEL_PROJ_GROCK1);  // Golem rocks
	bi::precache_model (Str (G->ad_MODEL_PROJ_GROCK1));
	// precache_model (ad_MODEL_PROJ_GROCK2);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GROCK2));
	// precache_model (ad_MODEL_PROJ_GSHARD);  // Ice shards
	bi::precache_model (Str (G->ad_MODEL_PROJ_GSHARD));
	// self.ad_gib1mdl = ad_MODEL_PROJ_GROCK1; // small golem rock
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_GROCK1));
	// self.ad_gib2mdl = ad_MODEL_PROJ_GROCK2; // medium golem rock
	self.set (&qfields::ad_gib2mdl, game::Str (G->ad_MODEL_PROJ_GROCK2));
	// self.ad_gib1frame = self.ad_gib2frame = 9;
	self.set (&qfields::ad_gib2frame, 9.0f);
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "golem/idle1a.wav";
	self.set (&qfields::ad_idle_sound, qstr::golem_idle1a_wav);
	// self.ad_idle_sound2 = "golem/idle1b.wav";
	self.set (&qfields::ad_idle_sound2, qstr::golem_idle1b_wav);
	// self.ad_idle_soundcom = "golem/idle2a.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::golem_idle2a_wav);
	// self.ad_idle_soundcom2 = "golem/idle2b.wav";
	self.set (&qfields::ad_idle_soundcom2, qstr::golem_idle2b_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound (self.ad_idle_soundcom2);
	bi::precache_sound (self->ad_idle_soundcom2);
	// precache_sound ("golem/wakestatue.wav");
	bi::precache_sound (qstr::golem_wakestatue_wav);
	// precache_sound ("golem/melee_swipe.wav");
	bi::precache_sound (qstr::golem_melee_swipe_wav);
	// precache_sound ("golem/melee_punch.wav");
	bi::precache_sound (qstr::golem_melee_punch_wav);
	// precache_sound ("golem/melee_pound.wav");
	bi::precache_sound (qstr::golem_melee_pound_wav);
	// precache_sound ("golem/groundslam.wav");
	bi::precache_sound (qstr::golem_groundslam_wav);
	// precache_sound (ad_SOUND_BRK_ROCK);
	bi::precache_sound (Str (G->ad_SOUND_BRK_ROCK));
	// precache_sound (ad_SOUND_IMP_ROCK1);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK1));
	// precache_sound (ad_SOUND_IMP_ROCK2);
	bi::precache_sound (Str (G->ad_SOUND_IMP_ROCK2));
	// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK1A;
	if (QCPP_SEQ (self->ad_brkobj1, qstr::empty))
	{
		self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK1A));
	}
	// precache_model (self.ad_brkobj1);
	bi::precache_model (self->ad_brkobj1);
	// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK1B;
	if (QCPP_SEQ (self->ad_brkobj2, qstr::empty))
	{
		self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK1B));
	}
	// precache_model (self.ad_brkobj2);
	bi::precache_model (self->ad_brkobj2);
	// if (ad_CheckZeroVector(self.dest1)) self.dest1 = '80 8 1';
	t0 = qc::ad_CheckZeroVector (self->dest1) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::dest1, glm::vec3 (80.0f, 8.0f, 1.0f));
	}
	// if (ad_CheckZeroVector(self.dest2)) self.dest2 = '0 0 16';
	t0 = qc::ad_CheckZeroVector (self->dest2) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::dest2, glm::vec3 (0.0f, 0.0f, 16.0f));
	}
	// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '160 160 8';
	t0 = qc::ad_CheckZeroVector (self->ad_brkvol) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_brkvol, glm::vec3 (160.0f, 160.0f, 8.0f));
	}
	// if (ad_CheckZeroVector(self.ad_brkvelbase)) self.ad_brkvelbase = '0 0 50';
	t0 = qc::ad_CheckZeroVector (self->ad_brkvelbase) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_brkvelbase, glm::vec3 (0.0f, 0.0f, 50.0f));
	}
	// if (ad_CheckZeroVector(self.ad_brkveladd)) self.ad_brkveladd = '100 100 100';
	t0 = qc::ad_CheckZeroVector (self->ad_brkveladd) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_brkveladd, glm::vec3 (100.0f, 100.0f, 100.0f));
	}
	// if (self.ad_brkfade <= 0) self.ad_brkfade = 4;
	if (self->ad_brkfade <= 0.0f)
	{
		self.set (&qfields::ad_brkfade, 4.0f);
	}
	// precache_sound ("golem/icestorm.wav");
	bi::precache_sound (qstr::golem_icestorm_wav);
	// precache_sound ("golem/iceshard1.wav");
	bi::precache_sound (qstr::golem_iceshard1_wav);
	// precache_sound ("golem/iceshard2.wav");
	bi::precache_sound (qstr::golem_iceshard2_wav);
	// precache_sound ("golem/iceshard3.wav");
	bi::precache_sound (qstr::golem_iceshard3_wav);
	// precache_sound ("golem/iceshard_impact.wav");
	bi::precache_sound (qstr::golem_iceshard_impact_wav);
	// precache_model (ad_SEXP_ICE_BIG);  // Shard impact (ne_ruin)
	bi::precache_model (Str (G->ad_SEXP_ICE_BIG));
	// self.ad_pain_sound = "golem/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::golem_pain1_wav);
	// self.ad_pain_sound2 = "golem/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::golem_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("golem/death.wav");
	bi::precache_sound (qstr::golem_death_wav);
	// self.ad_sight_sound = "golem/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::golem_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 128';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 128.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was shattered by the Ice Golem\n";
	self.set (&qfields::ad_deathstring, qstr::was_shattered_by_the_ice_golem);
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// self.ad_ticktimer = 0.1;   // Model starts animations at 10fps
	self.set (&qfields::ad_ticktimer, 0.100000001f);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.ad_steptype = ad_FS_TYPEGIANT; // Giant sound
	self.set (&qfields::ad_steptype, G->AID_PLASMA_);
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.ad_classtype = ad_CT_MONICEGOLEM;
	self.set (&qfields::ad_classtype, G->ad_CT_MONICEGOLEM);
	// self.ad_classgroup = ad_CG_STONE;
	self.set (&qfields::ad_classgroup, G->ad_CG_STONE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.style = 0;
	self.set (&qfields::style, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[ICEGOLEM]\b Missing targetname name!\n");
		bi::dprint (qstr::missing_targetname_name_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_iceg_setup;
	self.set (&qfields::use, G->ad_iceg_setup);
	// };
}

// ad/ad_mon_bossicegolem.qc:1190
void ad_monster_icegolem_wavetrig (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_icegolem_wavetrig);
	// self.ad_classtype = ad_CT_MONICEGOLEMWAVE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONICEGOLEMWAVE);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossicegolem[] = {
	// ad/ad_mon_bossicegolem.qc:359
	{fnum::ad_iceg_knock1, 227, fnum::ad_iceg_knock2, [] (Ent self) { qc::ad_iceg_mcharge (self, 5.0f); }}, // $knock1
	{fnum::ad_iceg_knock2, 228, fnum::ad_iceg_knock3, [] (Ent self) { qc::ad_iceg_mcharge (self, 6.0f); }}, // $knock2
	{fnum::ad_iceg_knock3, 229, fnum::ad_iceg_knock4, [] (Ent self) { qc::ad_iceg_mcharge (self, 7.0f); }}, // $knock3
	{fnum::ad_iceg_knock4, 230, fnum::ad_iceg_knock5, [] (Ent self) { qc::ad_iceg_mcharge (self, 8.0f); }}, // $knock4
	{fnum::ad_iceg_knock5, 231, fnum::ad_iceg_knock6, [] (Ent self) { qc::ad_iceg_mcharge (self, 9.0f); }}, // $knock5
	{fnum::ad_iceg_knock6, 233, fnum::ad_iceg_knock7, [] (Ent self) { qc::ad_iceg_mcharge (self, 10.0f); }}, // $knock7
	{fnum::ad_iceg_knock7, 232, fnum::ad_iceg_knock8, [] (Ent self) { qc::ad_iceg_mcharge (self, 9.0f); }}, // $knock6
	{fnum::ad_iceg_knock8, 234, fnum::ad_iceg_knock9, [] (Ent self) { qc::ad_iceg_mcharge (self, 8.0f); }}, // $knock8
	{fnum::ad_iceg_knock9, 235, fnum::ad_iceg_knock10, [] (Ent self) { qc::ad_iceg_mcharge (self, 7.0f); }}, // $knock9
	{fnum::ad_iceg_knock10, 236, fnum::ad_iceg_knock11, [] (Ent self) { qc::ad_iceg_mcharge (self, 6.0f); }}, // $knock10
	{fnum::ad_iceg_knock11, 237, fnum::ad_iceg_knock12, [] (Ent self) { QCPP_VM (); qc::ad_iceg_mcharge (self, 5.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $knock11
	{fnum::ad_iceg_knock12, 238, fnum::ad_iceg_knock13, ad_iceg_knock12_act}, // $knock12
	{fnum::ad_iceg_knock13, 239, fnum::ad_iceg_knock14, [] (Ent self) { qc::ad_iceg_mcharge (self, 4.0f); }}, // $knock13
	{fnum::ad_iceg_knock14, 240, fnum::ad_iceg_knock15, [] (Ent self) { qc::ad_iceg_mcharge (self, 3.0f); }}, // $knock14
	{fnum::ad_iceg_knock15, 241, fnum::ad_iceg_knock16, [] (Ent self) { qc::ad_iceg_mcharge (self, 2.0f); }}, // $knock15
	{fnum::ad_iceg_knock16, 242, fnum::ad_iceg_knock17, ad_iceg_knock16_act}, // $knock16
	{fnum::ad_iceg_knock17, 243, fnum::ad_iceg_knock18, [] (Ent self) { qc::ad_iceg_mcharge (self, 1.0f); }}, // $knock17
	{fnum::ad_iceg_knock18, 244, fnum::ad_iceg_knock19, [] (Ent self) { qc::ad_iceg_mcharge (self, 2.0f); }}, // $knock18
	{fnum::ad_iceg_knock19, 245, fnum::ad_iceg_knock20, [] (Ent self) { qc::ad_iceg_mcharge (self, 3.0f); }}, // $knock19
	{fnum::ad_iceg_knock20, 246, fnum::ad_iceg_knock21, [] (Ent self) { qc::ad_iceg_mcharge (self, 4.0f); }}, // $knock20
	{fnum::ad_iceg_knock21, 247, fnum::ad_iceg_knock22, [] (Ent self) { qc::ad_iceg_mcharge (self, 5.0f); }}, // $knock21
	{fnum::ad_iceg_knock22, 248, fnum::ad_iceg_knock23, [] (Ent self) { qc::ad_iceg_mcharge (self, 5.0f); }}, // $knock22
	{fnum::ad_iceg_knock23, 249, fnum::ad_iceg_knock24, [] (Ent self) { qc::ad_iceg_mcharge (self, 5.0f); }}, // $knock23
	{fnum::ad_iceg_knock24, 250, fnum::ad_iceg_run1, [] (Ent self) { qc::ad_iceg_mcharge (self, 5.0f); qc::ad_iceg_CheckCombo (self); }}, // $knock24

	// ad/ad_mon_bossicegolem.qc:520
	{fnum::ad_iceg_magic1, 179, fnum::ad_iceg_magic2, ad_iceg_magic1_act}, // $magic1
	{fnum::ad_iceg_magic2, 180, fnum::ad_iceg_magic3, [] (Ent self) { qc::ad_iceg_magtime (self); }}, // $magic2
	{fnum::ad_iceg_magic3, 181, fnum::ad_iceg_magic4, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic3
	{fnum::ad_iceg_magic4, 182, fnum::ad_iceg_magic5, [] (Ent self) { qc::ad_iceg_magtime (self); }}, // $magic4
	{fnum::ad_iceg_magic5, 183, fnum::ad_iceg_magic6, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic5
	{fnum::ad_iceg_magic6, 184, fnum::ad_iceg_magic7, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic6
	{fnum::ad_iceg_magic7, 185, fnum::ad_iceg_magic8, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic7
	{fnum::ad_iceg_magic8, 186, fnum::ad_iceg_magic9, [] (Ent self) { qc::ad_iceg_magtime (self); }}, // $magic8
	{fnum::ad_iceg_magic9, 187, fnum::ad_iceg_magic10, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic9
	{fnum::ad_iceg_magic10, 188, fnum::ad_iceg_magic11, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic10
	{fnum::ad_iceg_magic11, 189, fnum::ad_iceg_magic12, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic11
	{fnum::ad_iceg_magic12, 190, fnum::ad_iceg_magic13, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic12
	{fnum::ad_iceg_magic13, 191, fnum::ad_iceg_magic14, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_iceg_icestorm (self, Ent (QI (self->enemy.bits ()))); }}, // $magic13
	{fnum::ad_iceg_magic14, 192, fnum::ad_iceg_magic15, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic14
	{fnum::ad_iceg_magic15, 193, fnum::ad_iceg_magic16, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_iceg_icestorm (self, Ent (QI (self->enemy.bits ()))); }}, // $magic15
	{fnum::ad_iceg_magic16, 194, fnum::ad_iceg_magic17, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic16
	{fnum::ad_iceg_magic17, 195, fnum::ad_iceg_magic18, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_iceg_icestorm (self, Ent (QI (self->enemy.bits ()))); }}, // $magic17
	{fnum::ad_iceg_magic18, 196, fnum::ad_iceg_magic19, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic18
	{fnum::ad_iceg_magic19, 197, fnum::ad_iceg_magic20, ad_iceg_magic19_act}, // $magic19
	{fnum::ad_iceg_magic20, 198, fnum::ad_iceg_magic21, [] (Ent self) { qc::ad_iceg_magtime (self); qc::ad_ai_face (self); }}, // $magic20
	{fnum::ad_iceg_magic21, 199, fnum::ad_iceg_magic22, ad_iceg_magic21_act}, // $magic21
	{fnum::ad_iceg_magic22, 200, fnum::ad_iceg_magic23, [] (Ent self) { qc::ad_iceg_magtime (self); }}, // $magic22
	{fnum::ad_iceg_magic23, 201, fnum::ad_iceg_magic24, [] (Ent self) { qc::ad_iceg_magtime (self); }}, // $magic23
	{fnum::ad_iceg_magic24, 202, fnum::ad_iceg_run1, [] (Ent self) { qc::ad_iceg_magtime (self); }}, // $magic24

	// ad/ad_mon_bossicegolem.qc:617
	{fnum::ad_iceg_stomp1, 203, fnum::ad_iceg_stomp2, ad_iceg_stomp1_act}, // $stomp1
	{fnum::ad_iceg_stomp2, 204, fnum::ad_iceg_stomp3, ad_iceg_stomp2_act}, // $stomp2
	{fnum::ad_iceg_stomp3, 205, fnum::ad_iceg_stomp4, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp3
	{fnum::ad_iceg_stomp4, 206, fnum::ad_iceg_stomp5, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp4
	{fnum::ad_iceg_stomp5, 207, fnum::ad_iceg_stomp6, [] (Ent self) { qc::ad_iceg_footstomp (self); qc::ad_monster_idle_sound (self); }}, // $stomp5
	{fnum::ad_iceg_stomp6, 208, fnum::ad_iceg_stomp7, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp6
	{fnum::ad_iceg_stomp7, 209, fnum::ad_iceg_stomp8, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp7
	{fnum::ad_iceg_stomp8, 210, fnum::ad_iceg_stomp9, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp8
	{fnum::ad_iceg_stomp9, 211, fnum::ad_iceg_stomp10, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp9
	{fnum::ad_iceg_stomp10, 212, fnum::ad_iceg_stomp11, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp10
	{fnum::ad_iceg_stomp11, 213, fnum::ad_iceg_stomp12, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp11
	{fnum::ad_iceg_stomp12, 214, fnum::ad_iceg_stomp13, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp12
	{fnum::ad_iceg_stomp13, 215, fnum::ad_iceg_stomp14, ad_iceg_stomp13_act}, // $stomp13
	{fnum::ad_iceg_stomp14, 216, fnum::ad_iceg_stomp15, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp14
	{fnum::ad_iceg_stomp15, 217, fnum::ad_iceg_stomp16, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp15
	{fnum::ad_iceg_stomp16, 218, fnum::ad_iceg_stomp17, [] (Ent self) { qc::ad_iceg_footstomp (self); qc::ad_monster_idle_sound (self); }}, // $stomp16
	{fnum::ad_iceg_stomp17, 219, fnum::ad_iceg_stomp18, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp17
	{fnum::ad_iceg_stomp18, 220, fnum::ad_iceg_stomp19, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp18
	{fnum::ad_iceg_stomp19, 221, fnum::ad_iceg_stomp20, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp19
	{fnum::ad_iceg_stomp20, 222, fnum::ad_iceg_stomp21, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp20
	{fnum::ad_iceg_stomp21, 223, fnum::ad_iceg_stomp22, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp21
	{fnum::ad_iceg_stomp22, 224, fnum::ad_iceg_stomp23, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp22
	{fnum::ad_iceg_stomp23, 225, fnum::ad_iceg_stomp24, [] (Ent self) { qc::ad_iceg_footstomp (self); }}, // $stomp23
	{fnum::ad_iceg_stomp24, 226, fnum::ad_iceg_run1, ad_iceg_stomp24_act}, // $stomp24

	// ad/ad_mon_bossicegolem.qc:684
	{fnum::ad_iceg_waveb1, 179, fnum::ad_iceg_waveb2, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic1
	{fnum::ad_iceg_waveb2, 180, fnum::ad_iceg_waveb3, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic2
	{fnum::ad_iceg_waveb3, 181, fnum::ad_iceg_waveb4, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic3
	{fnum::ad_iceg_waveb4, 182, fnum::ad_iceg_waveb5, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic4
	{fnum::ad_iceg_waveb5, 183, fnum::ad_iceg_waveb6, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic5
	{fnum::ad_iceg_waveb6, 184, fnum::ad_iceg_waveb7, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic6
	{fnum::ad_iceg_waveb7, 185, fnum::ad_iceg_waveb8, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic7
	{fnum::ad_iceg_waveb8, 186, fnum::ad_iceg_waveb9, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic8
	{fnum::ad_iceg_waveb9, 187, fnum::ad_iceg_waveb10, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic9
	{fnum::ad_iceg_waveb10, 188, fnum::ad_iceg_waveb11, ad_iceg_waveb10_act}, // $magic10
	{fnum::ad_iceg_waveb11, 189, fnum::ad_iceg_waveb12, ad_iceg_waveb11_act}, // $magic11
	{fnum::ad_iceg_waveb12, 190, fnum::ad_iceg_waveb13, ad_iceg_waveb12_act}, // $magic12
	{fnum::ad_iceg_waveb13, 191, fnum::ad_iceg_waveb14, ad_iceg_waveb13_act}, // $magic13
	{fnum::ad_iceg_waveb14, 192, fnum::ad_iceg_waveb15, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic14
	{fnum::ad_iceg_waveb15, 193, fnum::ad_iceg_waveb16, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic15
	{fnum::ad_iceg_waveb16, 194, fnum::ad_iceg_waveb17, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic16
	{fnum::ad_iceg_waveb17, 195, fnum::ad_iceg_waveb18, ad_iceg_waveb17_act}, // $magic17
	{fnum::ad_iceg_waveb18, 196, fnum::ad_iceg_waveb19, ad_iceg_waveb18_act}, // $magic18
	{fnum::ad_iceg_waveb19, 197, fnum::ad_iceg_waveb20, ad_iceg_waveb19_act}, // $magic19
	{fnum::ad_iceg_waveb20, 198, fnum::ad_iceg_waveb21, ad_iceg_waveb20_act}, // $magic20
	{fnum::ad_iceg_waveb21, 199, fnum::ad_iceg_waveb22, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic21
	{fnum::ad_iceg_waveb22, 200, fnum::ad_iceg_waveb23, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic22
	{fnum::ad_iceg_waveb23, 201, fnum::ad_iceg_waveb24, [] (Ent self) { qc::ad_iceg_waveface (self); }}, // $magic23
	{fnum::ad_iceg_waveb24, 202, fnum::ad_iceg_run1, ad_iceg_waveb24_act}, // $magic24

	// ad/ad_mon_bossicegolem.qc:851
	{fnum::ad_iceg_death1, 157, fnum::ad_iceg_death2, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death1
	{fnum::ad_iceg_death2, 158, fnum::ad_iceg_death3, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death2
	{fnum::ad_iceg_death3, 159, fnum::ad_iceg_death4, [] (Ent self) { qc::ad_iceg_brk (self, 2.0f); }}, // $death3
	{fnum::ad_iceg_death4, 160, fnum::ad_iceg_death5, [] (Ent self) { qc::ad_iceg_brk (self, 5.0f); }}, // $death4
	{fnum::ad_iceg_death5, 161, fnum::ad_iceg_death6, [] (Ent self) { qc::ad_iceg_brk (self, 5.0f); }}, // $death5
	{fnum::ad_iceg_death6, 162, fnum::ad_iceg_death7, [] (Ent self) { qc::ad_iceg_brk (self, 10.0f); }}, // $death6
	{fnum::ad_iceg_death7, 163, fnum::ad_iceg_death8, [] (Ent self) { QCPP_VM (); qc::ad_iceg_brk (self, 12.0f); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $death7
	{fnum::ad_iceg_death8, 164, fnum::ad_iceg_death9, [] (Ent self) { qc::ad_iceg_brk (self, 10.0f); }}, // $death8
	{fnum::ad_iceg_death9, 165, fnum::ad_iceg_death10, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death9
	{fnum::ad_iceg_death10, 166, fnum::ad_iceg_death11, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death10
	{fnum::ad_iceg_death11, 167, fnum::ad_iceg_death12, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death11
	{fnum::ad_iceg_death12, 168, fnum::ad_iceg_death13, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death12
	{fnum::ad_iceg_death13, 169, fnum::ad_iceg_death14, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death13
	{fnum::ad_iceg_death14, 170, fnum::ad_iceg_death15, [] (Ent self) { qc::ad_iceg_brk (self, 0.0f); }}, // $death14
	{fnum::ad_iceg_death15, 171, fnum::ad_iceg_death16, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death15
	{fnum::ad_iceg_death16, 172, fnum::ad_iceg_death17, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death16
	{fnum::ad_iceg_death17, 173, fnum::ad_iceg_death18, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death17
	{fnum::ad_iceg_death18, 174, fnum::ad_iceg_death19, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death18
	{fnum::ad_iceg_death19, 175, fnum::ad_iceg_death20, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death19
	{fnum::ad_iceg_death20, 176, fnum::ad_iceg_death21, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death20
	{fnum::ad_iceg_death21, 177, fnum::ad_iceg_death22, [] (Ent self) { qc::ad_iceg_brk (self, 4.0f); }}, // $death21
	{fnum::ad_iceg_death22, 178, fnum::ad_iceg_startfade, ad_iceg_death22_act}, // $death22

	// ad/ad_mon_bossicegolem.qc:904
	{fnum::ad_iceg_wake1, 35, fnum::ad_iceg_wake2, ad_iceg_wake1_act}, // $birth1
	{fnum::ad_iceg_wake2, 36, fnum::ad_iceg_wake3, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 2.0f); }}, // $birth2
	{fnum::ad_iceg_wake3, 37, fnum::ad_iceg_wake4, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 3.0f); }}, // $birth3
	{fnum::ad_iceg_wake4, 38, fnum::ad_iceg_wake5, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 4.0f); }}, // $birth4
	{fnum::ad_iceg_wake5, 39, fnum::ad_iceg_wake6, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 3.0f); }}, // $birth5
	{fnum::ad_iceg_wake6, 40, fnum::ad_iceg_wake7, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 3.0f); }}, // $birth6
	{fnum::ad_iceg_wake7, 41, fnum::ad_iceg_wake8, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 1.0f); }}, // $birth7
	{fnum::ad_iceg_wake8, 42, fnum::ad_iceg_wake9, [] (Ent self) { QCPP_VM (); qc::ad_iceg_birth (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $birth8
	{fnum::ad_iceg_wake9, 43, fnum::ad_iceg_wake10, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth9
	{fnum::ad_iceg_wake10, 44, fnum::ad_iceg_wake11, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth10
	{fnum::ad_iceg_wake11, 45, fnum::ad_iceg_wake12, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_monster_idle_sound (self); }}, // $birth11
	{fnum::ad_iceg_wake12, 46, fnum::ad_iceg_wake13, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth12
	{fnum::ad_iceg_wake13, 47, fnum::ad_iceg_wake14, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth13
	{fnum::ad_iceg_wake14, 48, fnum::ad_iceg_wake15, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth14
	{fnum::ad_iceg_wake15, 49, fnum::ad_iceg_wake16, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth15
	{fnum::ad_iceg_wake16, 50, fnum::ad_iceg_tranB1, [] (Ent self) { qc::ad_iceg_birth (self); }}, // $birth16

	// ad/ad_mon_bossicegolem.qc:950
	{fnum::ad_iceg_tranB1, 22, fnum::ad_iceg_tranB2, ad_iceg_tranB1_act}, // $tranB1
	{fnum::ad_iceg_tranB2, 23, fnum::ad_iceg_tranB3, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB2
	{fnum::ad_iceg_tranB3, 24, fnum::ad_iceg_tranB4, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); qc::ad_monster_idle_sound (self); }}, // $tranB3
	{fnum::ad_iceg_tranB4, 25, fnum::ad_iceg_tranB5, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB4
	{fnum::ad_iceg_tranB5, 26, fnum::ad_iceg_tranB6, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB5
	{fnum::ad_iceg_tranB6, 27, fnum::ad_iceg_tranB7, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB6
	{fnum::ad_iceg_tranB7, 28, fnum::ad_iceg_tranB8, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); qc::ad_monster_idle_sound (self); }}, // $tranB7
	{fnum::ad_iceg_tranB8, 29, fnum::ad_iceg_tranB9, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB8
	{fnum::ad_iceg_tranB9, 30, fnum::ad_iceg_tranB10, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB9
	{fnum::ad_iceg_tranB10, 31, fnum::ad_iceg_tranB11, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB10
	{fnum::ad_iceg_tranB11, 32, fnum::ad_iceg_tranB12, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB11
	{fnum::ad_iceg_tranB12, 33, fnum::ad_iceg_tranB13, [] (Ent self) { qc::ad_iceg_birth (self); qc::ad_ai_forward (self, 5.0f); }}, // $tranB12
	{fnum::ad_iceg_tranB13, 34, fnum::ad_iceg_run1, ad_iceg_tranB13_act}, // $tranB13
};
// clang-format on
extern const game::FrameTable ad_mon_bossicegolem_frames {frames_ad_mon_bossicegolem,
                                                          (int)Q_COUNTOF (frames_ad_mon_bossicegolem)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_iceg_FindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_iceg_FindTarget (game::self ());
}
void ad_iceg_WaveSetupHP ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_WaveSetupHP (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_WaveCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_iceg_WaveCheck ();
}
void ad_iceg_CheckTether ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_iceg_CheckTether (game::self ());
}
void ad_iceg_CheckCombo ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_CheckCombo (game::self ());
	QCPP_DONEG ();
}
void ad_IcegCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_IcegCheckAttack ();
	QCPP_DONEG ();
}
void ad_iceg_idleframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_idleframe (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_stand1 (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_walkframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_walkframe (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_walk1 (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_runframe ();
	QCPP_DONEG ();
}
void ad_iceg_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_run1 ();
	QCPP_DONEG ();
}
void ad_iceg_mcharge ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_mcharge (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_iceg_shardanimate ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_shardanimate (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_shardtrail ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_shardtrail (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_icestorm ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_icestorm (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_iceg_magtime ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_magtime (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_ceilingrubble ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_ceilingrubble (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_footstomp ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_footstomp (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_aiturn ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_aiturn (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_waveface ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_waveface (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_turnframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_turnframe (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_waveboundary ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_waveboundary (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_iceg_fadeout ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_fadeout (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_startfade ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_startfade ();
	QCPP_DONEG ();
}
void ad_iceg_brk ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_brk (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_iceg_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_die (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_birth ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_birth (game::self ());
	QCPP_DONEG ();
}
void ad_iceg_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_iceg_setup ();
	QCPP_DONEG ();
}
void ad_monster_icegolem ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_icegolem (game::self ());
	QCPP_DONEG ();
}
void ad_monster_icegolem_wavetrig ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_icegolem_wavetrig (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
