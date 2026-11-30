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
constexpr int checkclient = 16;
constexpr int vectoyaw = 12;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int particleeffectnum = 9676;
constexpr int particle = 42;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int ChangeYaw = 43;
constexpr int droptofloor = 30;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_bossicegolem.qc:75
float ad_iceg_FindTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_FindTarget, 3);
	const Ent self = game::self ();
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
	ad_client = QBUILTINI(qb::checkclient);
	// if (!ad_client) return ad_FALSE;
	if (!ad_client)
	{
		return 0.0f;
	}
	// if (!(ad_client.flags & ad_FL_CLIENT)) return ad_FALSE;
	if (!QI((float)((int)E(ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		return 0.0f;
	}
	// if (ad_client.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E(ad_client)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_client.items & ad_IT_INVISIBILITY) return ad_FALSE;
	if ((float)((int)E(ad_client)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return 0.0f;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible(ad_client);
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI(G->ad_enemy_vis))
	{
		return 0.0f;
	}
	// if (!ad_infront(ad_client)) return ad_FALSE;
	t0 = qc::ad_infront(ad_client);
	if (!QI(t0))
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
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossicegolem.qc:112
void ad_iceg_WaveSetupHP ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_WaveSetupHP, 4);
	const Ent self = game::self ();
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
	QBUILTIN(qb::dprint, QSTR(69817, "...... Wave ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_bosswave));
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	QBUILTIN(qb::dprint, QSTR(66996, " / "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	QBUILTIN(qb::dprint, QSTR(67610, ") HP ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	QBUILTIN(qb::dprint, QSTR(67612, ") Trig ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_bosswavetrig));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// };
}

// ad/ad_mon_bossicegolem.qc:138
float ad_iceg_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_WaveCheck, 3);
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (E(G->self)->health > 1.0f && E(G->self)->health < E(G->self)->ad_bosswavetrig)
	{
		// self.noise = "";
		game::self ().set (&qfields::noise, game::Str (QSTR(53425, "")));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(E(G->self)->ad_bosswave))
		{
		case 1:
			game::self ().set (&qfields::noise, E(G->self)->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			game::self ().set (&qfields::noise, E(G->self)->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			game::self ().set (&qfields::noise, E(G->self)->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			game::self ().set (&qfields::noise, E(G->self)->noise4);
			break;
		}
		// if (self.noise != "") {
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			// self.ad_attachment2 = find(world, targetname, self.noise);
			QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->noise.bits ());
			game::self ().set (&qfields::ad_attachment2, Ent (I(OFS_RETURN)));
			// if (self.ad_attachment2.ad_classtype == ad_CT_MONICEGOLEMWAVE) {
			if (E(E(G->self)->ad_attachment2)->ad_classtype == G->ad_CT_MONICEGOLEMWAVE)
			{
				// if (self.ad_attachment2.target != "")
				if (QI(QCPP_SNE(E(E(G->self)->ad_attachment2)->target, QSTR(53425, ""))))
				{
					// ad_trigger_strs(self.ad_attachment2.target, self);
					qc::ad_trigger_strs(QI(E(E(G->self)->ad_attachment2)->target.bits ()), G->self.ofs ());
				}
				// self.ad_th_jump();
				QCALLD(E(G->self)->ad_th_jump);
			}
			// self.ad_bosswave = self.ad_bosswave + 1;
		}
		game::self ().set (&qfields::ad_bosswave, E(G->self)->ad_bosswave + 1.0f);
		// ad_iceg_WaveSetupHP();  // Reset trigger/hp
		qc::ad_iceg_WaveSetupHP();
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossicegolem.qc:173
float ad_iceg_CheckTether ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_CheckTether, 5);
	const Ent self = game::self ();
	int t0;
	// self.t_length = vlen(self.origin - self.ad_movelast.origin);
	F(OFS_RETURN) = qbi::vlen(self->origin - E(self->ad_movelast)->origin);
	self.set (&qfields::t_length, F(OFS_RETURN));
	// if (self.t_length < self.ad_tetherrange) return ad_FALSE;
	if (self->t_length < self->ad_tetherrange)
	{
		return 0.0f;
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(self.enemy) )
	t0 = QI(qc::ad_infront(QI(self->ad_movelast.bits ())));
	if (QF(t0) != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(self->enemy.bits ()));
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossicegolem.qc:190
void ad_iceg_CheckCombo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_CheckCombo, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E(self->enemy)->health < 1.0f)
	{
		return;
	}
	// if (ad_skill < ad_SKILL_NORMAL) return;
	if (G->ad_skill < G->TRUE_)
	{
		return;
	}
	// if (ad_visxray(self.enemy, self.ad_attack_offset, self.enemy.view_ofs, ad_TRUE)) {
	t0 = qc::ad_visxray(QI(self->enemy.bits ()), self->ad_attack_offset, E(self->enemy)->view_ofs, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_finished = time + ((4-ad_skill)*0.5) + random();
		t0 = G->time + ((4.0f - G->ad_skill) * 0.5f);
		t0 = t0 + qbi::random();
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
	const FnFrame frame (fnum::ad_IcegCheckAttack, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.ad_enemydist < ad_MONAI_MELEEICEG) {
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		// self.ad_attack_finished = time + 1;
		game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_STOMPICEG && random() < 0.5) {
	t0 = E(G->self)->ad_enemydist < G->GH_HOLD_SPEED_;
	if (QI(t0))
	{
		t1 = QI(qbi::random() < 0.5f);
	}
	if (t0 && QF(t1))
	{
		// self.ad_attack_finished = time + ((4-ad_skill)*0.5) + random() + random();
		t0 = G->time + ((4.0f - G->ad_skill) * 0.5f);
		t0 = t0 + qbi::random();
		t0 = t0 + qbi::random();
		game::self ().set (&qfields::ad_attack_finished, t0);
		// self.ad_th_slide ();
		QCALLD(E(G->self)->ad_th_slide);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI(G->ad_enemy_vis))
	{
		return;
	}
	// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, self.enemy.view_ofs)) {
	t0 = qc::ad_visblocked_wide(QI(E(G->self)->enemy.bits ()), E(G->self)->ad_attack_offset, E(E(G->self)->enemy)->view_ofs);
	if (!QI(t0))
	{
		// self.ad_attack_finished = time + ((4-ad_skill)*0.6) + random() + random();
		t0 = G->time + ((4.0f - G->ad_skill) * 0.600000024f);
		t0 = t0 + qbi::random();
		t0 = t0 + qbi::random();
		game::self ().set (&qfields::ad_attack_finished, t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:245
void ad_iceg_idleframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_idleframe, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (self->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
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
	qc::ad_iceg_FindTarget();
	// };
}

// ad/ad_mon_bossicegolem.qc:264
void ad_iceg_stand1 ()
{
	const FnFrame frame (fnum::ad_iceg_stand1, 3);
	const Ent self = game::self ();
	// void() ad_iceg_stand1 = {self.ad_walkframe = 0; ad_iceg_idleframe();};
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_iceg_idleframe();
}

// ad/ad_mon_bossicegolem.qc:268
void ad_iceg_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_walkframe, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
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
	if (!QI(t0))
	{
		t1 = self->ad_walkframe == 16.0f;
	}
	if (t0 || t1)
	{
		// self.lip = 0;
		self.set (&qfields::lip, 0.0f);
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.ad_walkframe == 1 || self.ad_walkframe == 17) self.lip = 4;
	}
	else
	{
		t0 = self->ad_walkframe == 1.0f;
		if (!QI(t0))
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
			if (!QI(t0))
			{
				t1 = self->ad_walkframe == 24.0f;
			}
			if (t0 || t1)
			{
				// ad_monster_idle_sound();
				qc::ad_monster_idle_sound();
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
	qc::ad_iceg_FindTarget();
	// if (self.lip > 0) {
	if (self->lip > 0.0f)
	{
		// if (self.ad_movelast) {
		if (self->ad_movelast)
		{
			// if (ad_iceg_CheckTether()) ad_movetogoal(self.lip);
			t0 = qc::ad_iceg_CheckTether() != 0.0f;
			if (!QI(t0)) goto s607950;
			qc::ad_movetogoal(self->lip);
			// };
			return;
		}
		// else ad_movetogoal(self.lip);
		qc::ad_movetogoal(self->lip);
	}
	// };
s607950:
}

// ad/ad_mon_bossicegolem.qc:306
void ad_iceg_walk1 ()
{
	const FnFrame frame (fnum::ad_iceg_walk1, 3);
	const Ent self = game::self ();
	// void() ad_iceg_walk1 = { self.ad_walkframe = 0; ad_iceg_walkframe(); };
	self.set (&qfields::ad_walkframe, 0.0f);
	qc::ad_iceg_walkframe();
}

// ad/ad_mon_bossicegolem.qc:310
void ad_iceg_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_runframe, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.style != ad_ICEG_PHASE2) return;
	if (E(G->self)->style != G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (ad_iceg_WaveCheck() == ad_TRUE) {self.ad_th_jump(); return;}
	F(OFS_RETURN) = qc::ad_iceg_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_jump);
		return;
	}
	// self.lip = 8;
	game::self ().set (&qfields::lip, 8.0f);
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 12) {
	t0 = E(G->self)->ad_walkframe == 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_walkframe == 12.0f;
	}
	if (t0 || t1)
	{
		// self.lip = 0;
		game::self ().set (&qfields::lip, 0.0f);
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep(G->cVR_OffHand);
		// else if (self.ad_walkframe == 1 || self.ad_walkframe == 13) self.lip = 6;
	}
	else
	{
		t0 = E(G->self)->ad_walkframe == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_walkframe == 13.0f;
		}
		if (t0 || t1)
		{
			game::self ().set (&qfields::lip, 6.0f);
			// else if (self.ad_walkframe == 6 || self.ad_walkframe == 17)
		}
		else
		{
			t0 = E(G->self)->ad_walkframe == 6.0f;
			if (!QI(t0))
			{
				t1 = E(G->self)->ad_walkframe == 17.0f;
			}
			if (t0 || t1)
			{
				// ad_monster_idle_sound();
				qc::ad_monster_idle_sound();
			}
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 23) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 23.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 85.0f + E(G->self)->ad_walkframe);
	// self.think = ad_iceg_runframe;
	game::self ().set (&qfields::think, G->ad_iceg_runframe);
	// self.ad_ticktimer = 0.05;
	game::self ().set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	game::self ().set (&qfields::nextthink, G->time + E(G->self)->ad_ticktimer);
	// if (self.ad_movelast) {
	if (E(G->self)->ad_movelast)
	{
		// if (ad_iceg_CheckTether()) ad_ai_run(0);
		t0 = qc::ad_iceg_CheckTether() != 0.0f;
		if (QI(t0))
		{
			qc::ad_ai_run(0.0f);
			// else ad_ai_run(self.lip);
			goto s608035;
		}
		qc::ad_ai_run(E(G->self)->lip);
		// };
		return;
	}
	// else ad_ai_run(self.lip);
	qc::ad_ai_run(E(G->self)->lip);
	// };
s608035:
}

// ad/ad_mon_bossicegolem.qc:346
void ad_iceg_run1 ()
{
	const FnFrame frame (fnum::ad_iceg_run1, 3);
	// void() ad_iceg_run1 = { self.ad_walkframe = 0; ad_iceg_runframe(); };
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_iceg_runframe();
}

// ad/ad_mon_bossicegolem.qc:351
void ad_iceg_mcharge (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_mcharge, 2);
	const Ent self = game::self ();
	// ad_ai_charge(ad_dist);
	qc::ad_ai_charge(ad_dist);
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// };
}

// ad/ad_mon_bossicegolem.qc:359
void ad_iceg_knock1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock1, 3);
	// void() ad_iceg_knock1 = [ $knock1, ad_iceg_knock2 ] {ad_iceg_mcharge(5);};
	QCPP_STATE(227.0f, G->ad_iceg_knock2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608051, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:360
void ad_iceg_knock2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock2, 3);
	// void() ad_iceg_knock2 = [ $knock2, ad_iceg_knock3 ] {ad_iceg_mcharge(6);};
	QCPP_STATE(228.0f, G->ad_iceg_knock3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(608055, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:361
void ad_iceg_knock3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock3, 3);
	// void() ad_iceg_knock3 = [ $knock3, ad_iceg_knock4 ] {ad_iceg_mcharge(7);};
	QCPP_STATE(229.0f, G->ad_iceg_knock4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(608059, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:362
void ad_iceg_knock4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock4, 3);
	// void() ad_iceg_knock4 = [ $knock4, ad_iceg_knock5 ] {ad_iceg_mcharge(8);};
	QCPP_STATE(230.0f, G->ad_iceg_knock5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(608063, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:363
void ad_iceg_knock5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock5, 3);
	// void() ad_iceg_knock5 = [ $knock5, ad_iceg_knock6 ] {ad_iceg_mcharge(9);};
	QCPP_STATE(231.0f, G->ad_iceg_knock6);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(608067, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:364
void ad_iceg_knock6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock6, 3);
	// void() ad_iceg_knock6 = [ $knock7, ad_iceg_knock7 ] {ad_iceg_mcharge(10);};
	QCPP_STATE(233.0f, G->ad_iceg_knock7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(608071, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:365
void ad_iceg_knock7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock7, 3);
	// void() ad_iceg_knock7 = [ $knock6, ad_iceg_knock8 ] {ad_iceg_mcharge(9);};
	QCPP_STATE(232.0f, G->ad_iceg_knock8);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(608075, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:366
void ad_iceg_knock8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock8, 3);
	// void() ad_iceg_knock8 = [ $knock8, ad_iceg_knock9 ] {ad_iceg_mcharge(8);};
	QCPP_STATE(234.0f, G->ad_iceg_knock9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(608079, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:367
void ad_iceg_knock9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock9, 3);
	// void() ad_iceg_knock9 = [ $knock9, ad_iceg_knock10 ] {ad_iceg_mcharge(7);};
	QCPP_STATE(235.0f, G->ad_iceg_knock10);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(608083, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:368
void ad_iceg_knock10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock10, 3);
	// void() ad_iceg_knock10 = [ $knock10, ad_iceg_knock11 ] {ad_iceg_mcharge(6);};
	QCPP_STATE(236.0f, G->ad_iceg_knock11);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(608087, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:369
void ad_iceg_knock11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock11, 3);
	// void() ad_iceg_knock11 = [ $knock11, ad_iceg_knock12 ] {ad_iceg_mcharge(5);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(237.0f, G->ad_iceg_knock12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608091, 1, qct::ad_iceg_mcharge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(608093, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_bossicegolem.qc:370
void ad_iceg_knock12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock12, 3);
	// void() ad_iceg_knock12 = [ $knock12, ad_iceg_knock13 ] {ad_iceg_mcharge(5);
	QCPP_STATE(238.0f, G->ad_iceg_knock13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608097, 1, qct::ad_iceg_mcharge);
	// sound (self, ad_CHAN_VOICE, "golem/melee_swipe.wav", 1, ad_ATTN_IDLE);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69201, "golem/melee_swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(608103, 5, qct::sound);
}

// ad/ad_mon_bossicegolem.qc:372
void ad_iceg_knock13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock13, 3);
	// void() ad_iceg_knock13 = [ $knock13, ad_iceg_knock14 ] {ad_iceg_mcharge(4);};
	QCPP_STATE(239.0f, G->ad_iceg_knock14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(608107, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:373
void ad_iceg_knock14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock14, 3);
	// void() ad_iceg_knock14 = [ $knock14, ad_iceg_knock15 ] {ad_iceg_mcharge(3);};
	QCPP_STATE(240.0f, G->ad_iceg_knock15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(608111, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:374
void ad_iceg_knock15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock15, 3);
	// void() ad_iceg_knock15 = [ $knock15, ad_iceg_knock16 ] {ad_iceg_mcharge(2);};
	QCPP_STATE(241.0f, G->ad_iceg_knock16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(608115, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:375
void ad_iceg_knock16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock16, 3);
	int t1;
	glm::vec3 v0;
	// void() ad_iceg_knock16 = [ $knock16, ad_iceg_knock17 ] {ad_iceg_mcharge(1);
	QCPP_STATE(242.0f, G->ad_iceg_knock17);
	qc::ad_iceg_mcharge(1.0f);
	// self.ad_meleehitsound = "golem/melee_punch.wav";
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69203, "golem/melee_punch.wav")));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	// if (self.ad_meleecontact == ad_FALSE) {
	if (E(G->self)->ad_meleecontact == G->cVR_OffHand)
	{
		// self.pos1 = self.enemy.origin - self.origin;
		v0 = E(E(G->self)->enemy)->origin - E(G->self)->origin;
		game::self ().set (&qfields::pos1, v0);
		// self.pos1_z = 0;
		QSETF(G->self, fld::pos1_z, 608135, 0.0f);
		// self.pos1 = normalize(self.pos1);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos1));
		QSETV3(G->self, fld::pos1, 608139, QV(OFS_RETURN));
		// self.enemy.velocity = self.enemy.velocity + self.pos1 * 400;
		v0 = E(E(G->self)->enemy)->velocity + (E(G->self)->pos1 * 400.0f);
		Ent (E(G->self)->enemy).set (&qfields::velocity, v0);
		// self.enemy.velocity_z = self.enemy.velocity_z + 250;
		QSETF(E(G->self)->enemy, fld::velocity_z, 608153, E(E(G->self)->enemy)->velocity.z + 250.0f);
		// self.enemy.flags = self.enemy.flags - (self.enemy.flags & ad_FL_ONGROUND);
		t1 = QI(E(E(G->self)->enemy)->flags - (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_ONGROUND_));
		Ent (E(G->self)->enemy).set (&qfields::flags, QF(t1));
	}
	// self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_bossicegolem.qc:389
void ad_iceg_knock17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock17, 3);
	// void() ad_iceg_knock17 = [ $knock17, ad_iceg_knock18 ] {ad_iceg_mcharge(1);};
	QCPP_STATE(243.0f, G->ad_iceg_knock18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(608169, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:390
void ad_iceg_knock18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock18, 3);
	// void() ad_iceg_knock18 = [ $knock18, ad_iceg_knock19 ] {ad_iceg_mcharge(2);};
	QCPP_STATE(244.0f, G->ad_iceg_knock19);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(608173, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:391
void ad_iceg_knock19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock19, 3);
	// void() ad_iceg_knock19 = [ $knock19, ad_iceg_knock20 ] {ad_iceg_mcharge(3);};
	QCPP_STATE(245.0f, G->ad_iceg_knock20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(608177, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:392
void ad_iceg_knock20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock20, 3);
	// void() ad_iceg_knock20 = [ $knock20, ad_iceg_knock21 ] {ad_iceg_mcharge(4);};
	QCPP_STATE(246.0f, G->ad_iceg_knock21);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(608181, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:393
void ad_iceg_knock21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock21, 3);
	// void() ad_iceg_knock21 = [ $knock21, ad_iceg_knock22 ] {ad_iceg_mcharge(5);};
	QCPP_STATE(247.0f, G->ad_iceg_knock22);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608185, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:394
void ad_iceg_knock22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock22, 3);
	// void() ad_iceg_knock22 = [ $knock22, ad_iceg_knock23 ] {ad_iceg_mcharge(5);};
	QCPP_STATE(248.0f, G->ad_iceg_knock23);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608189, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:395
void ad_iceg_knock23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock23, 3);
	// void() ad_iceg_knock23 = [ $knock23, ad_iceg_knock24 ] {ad_iceg_mcharge(5);};
	QCPP_STATE(249.0f, G->ad_iceg_knock24);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608193, 1, qct::ad_iceg_mcharge);
}

// ad/ad_mon_bossicegolem.qc:396
void ad_iceg_knock24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_knock24, 3);
	// void() ad_iceg_knock24 = [ $knock24, ad_iceg_run1 ] {ad_iceg_mcharge(5);
	QCPP_STATE(250.0f, G->ad_iceg_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(608197, 1, qct::ad_iceg_mcharge);
	// ad_iceg_CheckCombo();
	QCPP_CALL(608198, 0, qct::ad_iceg_CheckCombo);
	// };
}

// ad/ad_mon_bossicegolem.qc:407
void ad_iceg_shardanimate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_shardanimate, 19);
	const Ent self = game::self ();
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
		qc::ad_entity_remove(G->self.ofs (), 0.100000001f);
		// };
		return;
	}
	// else self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_bossicegolem.qc:421
void ad_iceg_shardtrail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_shardtrail, 1);
	const Ent self = game::self ();
	int ad_oring, t0, t1;
	glm::vec3 v0;
	// ad_oring = spawn();
	ad_oring = QBUILTINI(qb::spawn);
	// ad_oring.owner = self;
	Ent (ad_oring).set (&qfields::owner, G->self);
	// ad_oring.solid = ad_SOLID_NOT;   // No interaction with world
	Ent (ad_oring).set (&qfields::solid, 0.0f);
	// ad_oring.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	Ent (ad_oring).set (&qfields::movetype, 0.0f);
	// setmodel(ad_oring, ad_MODEL_PROJ_RINGBLAST);
	QBUILTIN(qb::setmodel, ad_oring, G->ad_MODEL_PROJ_RINGBLAST);
	// setsize(ad_oring, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_oring, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(ad_oring, self.origin);
	QBUILTIN(qb::setorigin, ad_oring, self->origin);
	// ad_oring.alpha = 0.5;
	Ent (ad_oring).set (&qfields::alpha, 0.5f);
	// ad_oring.skin = 3;
	Ent (ad_oring).set (&qfields::skin, 3.0f);
	// self.pos2 = normalize(self.velocity);
	QSETV(OFS_RETURN, qbi::normalize(self->velocity));
	self.set (&qfields::pos2, QV(OFS_RETURN));
	// ad_oring.angles = vectoangles(self.pos2);
	QBUILTIN(qb::vectoangles, self->pos2);
	Ent (ad_oring).set (&qfields::angles, QV(OFS_RETURN));
	// ad_oring.think = ad_iceg_shardanimate;
	Ent (ad_oring).set (&qfields::think, G->ad_iceg_shardanimate);
	// ad_oring.nextthink = time + 0.1;
	Ent (ad_oring).set (&qfields::nextthink, G->time + 0.100000001f);
	// if (!self.ad_pain_finished) {
	if (!QI(self->ad_pain_finished))
	{
		// self.ad_pain_finished = ad_TRUE;
		self.set (&qfields::ad_pain_finished, G->TRUE_);
		// if (ad_ext_dppart) {
		if (G->ad_ext_dppart != 0.0f)
		{
			// self.ad_traileffectnum = particleeffectnum(ad_DPP_TRPLASMA);
			QBUILTIN(qb::particleeffectnum, G->ad_DPP_TRPLASMA);
			self.set (&qfields::ad_traileffectnum, F(OFS_RETURN));
			// self.effects = 0;
			self.set (&qfields::effects, 0.0f);
		}
		// else {
		// if (!ad_ext_dppart) {
	}
	else if (!QI(G->ad_ext_dppart))
	{
		// self.oldorigin = ad_crandom() * '1 1 1';
		v0 = qc::ad_crandom() * glm::vec3(1.0f, 1.0f, 1.0f);
		self.set (&qfields::oldorigin, v0);
		// self.lip = 40 + rint(random()*8);
		t0 = QI(40.0f + qbi::rint(qbi::random() * 8.0f));
		self.set (&qfields::lip, QF(t0));
		// particle (self.origin, self.oldorigin, self.lip, 8 + rint(random()*8));
		t0 = QI(8.0f + qbi::rint(qbi::random() * 8.0f));
		QBUILTIN(qb::particle, self->origin, self->oldorigin, self->lip, t0);
		// self.lip = 198 + rint(random()*4);
		t0 = QI(198.0f + qbi::rint(qbi::random() * 4.0f));
		self.set (&qfields::lip, QF(t0));
		// particle (self.origin, self.oldorigin, self.lip, 4 + rint(random()*4));
		t0 = QI(4.0f + qbi::rint(qbi::random() * 4.0f));
		QBUILTIN(qb::particle, self->origin, self->oldorigin, self->lip, t0);
	}
	// self.think = ad_iceg_shardtrail;
	self.set (&qfields::think, G->ad_iceg_shardtrail);
	// self.nextthink = time + 0.05 + random()*0.05;
	t0 = QI(G->time + 0.0500000007f);
	t1 = QI(qbi::random() * 0.0500000007f);
	t0 = QI(QF(t0) + QF(t1));
	self.set (&qfields::nextthink, QF(t0));
	// };
}

// ad/ad_mon_bossicegolem.qc:473
void ad_iceg_icestorm (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_icestorm, 1);
	const Ent self = game::self ();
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
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.3)
	if (self->lip < 0.300000012f)
	{
		// sound (self, ad_CHAN_WEAPON, "golem/iceshard1.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70225, "golem/iceshard1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// else if (self.lip  < 0.6)
	}
	else if (self->lip < 0.600000024f)
	{
		// sound (self, ad_CHAN_WEAPON, "golem/iceshard2.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70226, "golem/iceshard2.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// else
		// sound (self, ad_CHAN_WEAPON, "golem/iceshard3.wav", 1, ad_ATTN_IDLE);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70227, "golem/iceshard3.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// ad_ai_face();
	}
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// if (ad_targ.ad_bsporigin) ad_targ_org = ad_bmodel_origin(ad_targ);
	if (E(ad_targ)->ad_bsporigin != 0.0f)
	{
		ad_targ_org = qc::ad_bmodel_origin(ad_targ);
		// else ad_targ_org = ad_targ.origin;
	}
	else
	{
		ad_targ_org = E(ad_targ)->origin;
		// ad_org = self.origin + ad_attack_vector('20 0 64');
	}
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(glm::vec3(20.0f, 0.0f, 64.0f));
	// ad_zpart = 20 + rint(random()*20);
	ad_zpart = 20.0f + qbi::rint(qbi::random() * 20.0f);
	// ad_particle_explode(ad_org, ad_zpart, 1+random(), ad_PARTICLE_BURST_BLUE, ad_PARTICLE_BURST_UPWARD);
	t0 = 1.0f + qbi::random();
	qc::ad_particle_explode(ad_org, ad_zpart, t0, G->FL_CLIENT_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// ad_yrand = (ad_crandom()*10)*v_right;
	t0 = qc::ad_crandom() * 10.0f;
	ad_yrand = t0 * G->v_right;
	// ad_zrand = (ad_crandom()*10)*v_up;
	t0 = qc::ad_crandom() * 10.0f;
	ad_zrand = t0 * G->v_up;
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset) + ad_yrand + ad_zrand;
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	ad_org = (v0 + ad_yrand) + ad_zrand;
	// ad_dir = (ad_targ_org - ad_org) + (v_right*(ad_crandom()*50));
	v0 = ad_targ_org - ad_org;
	t0 = qc::ad_crandom() * 50.0f;
	ad_dir = v0 + (G->v_right * t0);
	// ad_dir = normalize (ad_dir);
	ad_dir = qbi::normalize(ad_dir);
	// self.ad_attack_speed = ad_SPEED_ICEGSHARD + (ad_skill * ad_SPEED_ICEGSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ICEG1, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ICEG1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossicegolem.qc:518
void ad_iceg_magtime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magtime, 7);
	const Ent self = game::self ();
	// void() ad_iceg_magtime = {self.ad_ticktimer = 0.05; self.nextthink = time + self.ad_ticktimer;};
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
}

// ad/ad_mon_bossicegolem.qc:520
void ad_iceg_magic1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic1, 2);
	const Ent self = game::self ();
	// void() ad_iceg_magic1 = [ $magic1, ad_iceg_magic2 ] {ad_iceg_magtime();ad_ai_face();
	QCPP_STATE(179.0f, G->ad_iceg_magic2);
	qc::ad_iceg_magtime();
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1.5;
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// sound (self, ad_CHAN_WEAPON, "golem/icestorm.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(70231, "golem/icestorm.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossicegolem.qc:524
void ad_iceg_magic2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic2, 2);
	// void() ad_iceg_magic2 = [ $magic2, ad_iceg_magic3 ] {ad_iceg_magtime();};
	QCPP_STATE(180.0f, G->ad_iceg_magic3);
	QCPP_CALL(608433, 0, qct::ad_iceg_magtime);
}

// ad/ad_mon_bossicegolem.qc:525
void ad_iceg_magic3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic3, 2);
	// void() ad_iceg_magic3 = [ $magic3, ad_iceg_magic4 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(181.0f, G->ad_iceg_magic4);
	QCPP_CALL(608436, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608437, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:526
void ad_iceg_magic4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic4, 2);
	// void() ad_iceg_magic4 = [ $magic4, ad_iceg_magic5 ] {ad_iceg_magtime();};
	QCPP_STATE(182.0f, G->ad_iceg_magic5);
	QCPP_CALL(608440, 0, qct::ad_iceg_magtime);
}

// ad/ad_mon_bossicegolem.qc:527
void ad_iceg_magic5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic5, 2);
	// void() ad_iceg_magic5 = [ $magic5, ad_iceg_magic6 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(183.0f, G->ad_iceg_magic6);
	QCPP_CALL(608443, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608444, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:528
void ad_iceg_magic6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic6, 2);
	// void() ad_iceg_magic6 = [ $magic6, ad_iceg_magic7 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(184.0f, G->ad_iceg_magic7);
	QCPP_CALL(608447, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608448, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:529
void ad_iceg_magic7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic7, 2);
	// void() ad_iceg_magic7 = [ $magic7, ad_iceg_magic8 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(185.0f, G->ad_iceg_magic8);
	QCPP_CALL(608451, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608452, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:530
void ad_iceg_magic8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic8, 2);
	// void() ad_iceg_magic8 = [ $magic8, ad_iceg_magic9 ] {ad_iceg_magtime();};
	QCPP_STATE(186.0f, G->ad_iceg_magic9);
	QCPP_CALL(608455, 0, qct::ad_iceg_magtime);
}

// ad/ad_mon_bossicegolem.qc:531
void ad_iceg_magic9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic9, 2);
	// void() ad_iceg_magic9 = [ $magic9, ad_iceg_magic10 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(187.0f, G->ad_iceg_magic10);
	QCPP_CALL(608458, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608459, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:532
void ad_iceg_magic10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic10, 2);
	// void() ad_iceg_magic10 = [ $magic10, ad_iceg_magic11 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(188.0f, G->ad_iceg_magic11);
	QCPP_CALL(608462, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608463, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:533
void ad_iceg_magic11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic11, 2);
	// void() ad_iceg_magic11 = [ $magic11, ad_iceg_magic12 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(189.0f, G->ad_iceg_magic12);
	QCPP_CALL(608466, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608467, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:534
void ad_iceg_magic12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic12, 2);
	// void() ad_iceg_magic12 = [ $magic12, ad_iceg_magic13 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(190.0f, G->ad_iceg_magic13);
	QCPP_CALL(608470, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608471, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:535
void ad_iceg_magic13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic13, 2);
	const Ent self = game::self ();
	// void() ad_iceg_magic13 = [ $magic13, ad_iceg_magic14 ] {ad_iceg_magtime();ad_iceg_icestorm(self.enemy);};
	QCPP_STATE(191.0f, G->ad_iceg_magic14);
	QCPP_CALL(608474, 0, qct::ad_iceg_magtime);
	F(OFS_PARM0) = self->enemy.bits ();
	QCPP_CALL(608476, 1, qct::ad_iceg_icestorm);
}

// ad/ad_mon_bossicegolem.qc:536
void ad_iceg_magic14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic14, 2);
	// void() ad_iceg_magic14 = [ $magic14, ad_iceg_magic15 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(192.0f, G->ad_iceg_magic15);
	QCPP_CALL(608479, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608480, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:537
void ad_iceg_magic15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic15, 2);
	const Ent self = game::self ();
	// void() ad_iceg_magic15 = [ $magic15, ad_iceg_magic16 ] {ad_iceg_magtime();ad_iceg_icestorm(self.enemy);};
	QCPP_STATE(193.0f, G->ad_iceg_magic16);
	QCPP_CALL(608483, 0, qct::ad_iceg_magtime);
	F(OFS_PARM0) = self->enemy.bits ();
	QCPP_CALL(608485, 1, qct::ad_iceg_icestorm);
}

// ad/ad_mon_bossicegolem.qc:538
void ad_iceg_magic16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic16, 2);
	// void() ad_iceg_magic16 = [ $magic16, ad_iceg_magic17 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(194.0f, G->ad_iceg_magic17);
	QCPP_CALL(608488, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608489, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:539
void ad_iceg_magic17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic17, 2);
	const Ent self = game::self ();
	// void() ad_iceg_magic17 = [ $magic17, ad_iceg_magic18 ] {ad_iceg_magtime();ad_iceg_icestorm(self.enemy);};
	QCPP_STATE(195.0f, G->ad_iceg_magic18);
	QCPP_CALL(608492, 0, qct::ad_iceg_magtime);
	F(OFS_PARM0) = self->enemy.bits ();
	QCPP_CALL(608494, 1, qct::ad_iceg_icestorm);
}

// ad/ad_mon_bossicegolem.qc:540
void ad_iceg_magic18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic18, 2);
	// void() ad_iceg_magic18 = [ $magic18, ad_iceg_magic19 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(196.0f, G->ad_iceg_magic19);
	QCPP_CALL(608497, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608498, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:541
void ad_iceg_magic19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic19, 2);
	const Ent self = game::self ();
	// void() ad_iceg_magic19 = [ $magic19, ad_iceg_magic20 ] {ad_iceg_magtime();ad_ai_face();
	QCPP_STATE(197.0f, G->ad_iceg_magic20);
	qc::ad_iceg_magtime();
	qc::ad_ai_face();
	// if (ad_skill > ad_SKILL_NORMAL) ad_iceg_icestorm(self.enemy);
	if (G->ad_skill > G->TRUE_)
	{
		qc::ad_iceg_icestorm(QI(self->enemy.bits ()));
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:544
void ad_iceg_magic20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic20, 2);
	// void() ad_iceg_magic20 = [ $magic20, ad_iceg_magic21 ] {ad_iceg_magtime();ad_ai_face();};
	QCPP_STATE(198.0f, G->ad_iceg_magic21);
	QCPP_CALL(608509, 0, qct::ad_iceg_magtime);
	QCPP_CALL(608510, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossicegolem.qc:545
void ad_iceg_magic21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic21, 2);
	const Ent self = game::self ();
	// void() ad_iceg_magic21 = [ $magic21, ad_iceg_magic22 ] {ad_iceg_magtime();ad_ai_face();
	QCPP_STATE(199.0f, G->ad_iceg_magic22);
	qc::ad_iceg_magtime();
	qc::ad_ai_face();
	// if (ad_skill > ad_SKILL_HARD) ad_iceg_icestorm(self.enemy);
	if (G->ad_skill > G->VR_ATT_DAGGER_)
	{
		qc::ad_iceg_icestorm(QI(self->enemy.bits ()));
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:548
void ad_iceg_magic22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic22, 2);
	// void() ad_iceg_magic22 = [ $magic22, ad_iceg_magic23 ] {ad_iceg_magtime();};
	QCPP_STATE(200.0f, G->ad_iceg_magic23);
	QCPP_CALL(608521, 0, qct::ad_iceg_magtime);
}

// ad/ad_mon_bossicegolem.qc:549
void ad_iceg_magic23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic23, 2);
	// void() ad_iceg_magic23 = [ $magic23, ad_iceg_magic24 ] {ad_iceg_magtime();};
	QCPP_STATE(201.0f, G->ad_iceg_magic24);
	QCPP_CALL(608524, 0, qct::ad_iceg_magtime);
}

// ad/ad_mon_bossicegolem.qc:550
void ad_iceg_magic24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_magic24, 2);
	// void() ad_iceg_magic24 = [ $magic24, ad_iceg_run1 ] {ad_iceg_magtime();};
	QCPP_STATE(202.0f, G->ad_iceg_run1);
	QCPP_CALL(608527, 0, qct::ad_iceg_magtime);
}

// ad/ad_mon_bossicegolem.qc:556
void ad_iceg_ceilingrubble ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_ceilingrubble, 2);
	const Ent self = game::self ();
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
	QBUILTIN(qb::traceline, E(self->enemy)->origin, E(self->enemy)->origin + glm::vec3(0.0f, 0.0f, 1024.0f), G->TRUE_, self->enemy.bits ());
	// self.pos2 = trace_endpos;
	self.set (&qfields::pos2, G->trace_endpos);
	// if (vlen(self.enemy.origin - self.pos2) < 64) return;
	t0 = QI(qbi::vlen(E(self->enemy)->origin - self->pos2) < 64.0f);
	if (t0)
	{
		return;
	}
	// self.ad_attachment = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
	// self.ad_attachment.origin = trace_endpos - self.dest2;
	Ent (self->ad_attachment).set (&qfields::origin, G->trace_endpos - self->dest2);
	// self.ad_attachment.owner = self;
	Ent (self->ad_attachment).set (&qfields::owner, G->self);
	// self.ad_attachment.style = ad_BTYPE_ROCK;
	Ent (self->ad_attachment).set (&qfields::style, G->TRUE_);
	// self.ad_attachment.ad_brkimpsound = ad_BTYPE_ROCK;
	Ent (self->ad_attachment).set (&qfields::ad_brkimpsound, G->TRUE_);
	// self.ad_attachment.ad_brkobjects = ad_BTYPE_ROCK;
	Ent (self->ad_attachment).set (&qfields::ad_brkobjects, G->TRUE_);
	// self.ad_attachment.ad_brkvelbase = self.ad_brkvelbase;
	Ent (self->ad_attachment).set (&qfields::ad_brkvelbase, self->ad_brkvelbase);
	// self.ad_attachment.ad_brkveladd = self.ad_brkveladd;
	Ent (self->ad_attachment).set (&qfields::ad_brkveladd, self->ad_brkveladd);
	// self.ad_attachment.ad_brkavel = 200;
	Ent (self->ad_attachment).set (&qfields::ad_brkavel, 200.0f);
	// self.ad_attachment.ad_brkfade = self.ad_brkfade;
	Ent (self->ad_attachment).set (&qfields::ad_brkfade, self->ad_brkfade);
	// self.ad_attachment.noise = ad_SOUND_BRK_ROCK;
	Ent (self->ad_attachment).set (&qfields::noise, game::Str (G->ad_SOUND_BRK_ROCK));
	// self.ad_attachment.noise1 = ad_SOUND_IMP_ROCK1;
	Ent (self->ad_attachment).set (&qfields::noise1, game::Str (G->ad_SOUND_IMP_ROCK1));
	// self.ad_attachment.noise2 = ad_SOUND_IMP_ROCK2;
	Ent (self->ad_attachment).set (&qfields::noise2, game::Str (G->ad_SOUND_IMP_ROCK2));
	// self.ad_attachment.ad_brkimpqty = 2;
	Ent (self->ad_attachment).set (&qfields::ad_brkimpqty, 2.0f);
	// self.ad_attachment.ad_brkobj1 = self.ad_brkobj1;
	Ent (self->ad_attachment).set (&qfields::ad_brkobj1, self->ad_brkobj1);
	// self.ad_attachment.ad_brkobj2 = self.ad_brkobj2;
	Ent (self->ad_attachment).set (&qfields::ad_brkobj2, self->ad_brkobj2);
	// self.ad_attachment.ad_brkobjqty = 2;
	Ent (self->ad_attachment).set (&qfields::ad_brkobjqty, 2.0f);
	// self.ad_attachment.pos1 = self.dest1;
	Ent (self->ad_attachment).set (&qfields::pos1, self->dest1);
	// self.ad_attachment.cnt = 5 + random() * 5;
	t0 = self->ad_attachment.ofs ();
	t1 = QI(qbi::random() * 5.0f);
	Ent (t0).set (&qfields::cnt, 5.0f + QF(t1));
	// self.ad_attachment.count = 5 + random() * 5;
	t0 = self->ad_attachment.ofs ();
	t1 = QI(qbi::random() * 5.0f);
	Ent (t0).set (&qfields::count, 5.0f + QF(t1));
	// self.ad_attachment.movedir = '0 -2 0';
	Ent (self->ad_attachment).set (&qfields::movedir, glm::vec3(0.0f, -2.0f, 0.0f));
	// self.ad_attachment.angles = '0 0 0';
	Ent (self->ad_attachment).set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (self.dmg > 0) self.ad_attachment.spawnflags = ad_BREAK_MOVEDIR | ad_BREAK_DAMAGE;
	if (self->dmg > 0.0f)
	{
		Ent (self->ad_attachment).set (&qfields::spawnflags, 4112.0f);
		// else self.ad_attachment.spawnflags = ad_BREAK_MOVEDIR;
	}
	else
	{
		Ent (self->ad_attachment).set (&qfields::spawnflags, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// if (self.dmg > 0) self.ad_attachment.dmg = self.dmg;
	}
	if (self->dmg > 0.0f)
	{
		Ent (self->ad_attachment).set (&qfields::dmg, self->dmg);
		// else self.ad_attachment.dmg = 2;
	}
	else
	{
		Ent (self->ad_attachment).set (&qfields::dmg, 2.0f);
		// self.ad_attachment.ad_classtype = ad_CT_FUNCBREAKSPN;
	}
	Ent (self->ad_attachment).set (&qfields::ad_classtype, G->ad_CT_FUNCBREAKSPN);
	// self.ad_attachment.ad_classgroup = ad_CG_BREAKABLE;
	Ent (self->ad_attachment).set (&qfields::ad_classgroup, G->ad_CG_BREAKABLE);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
	// self.ad_attachment.ad_brkvol = self.ad_brkvol;
	Ent (self->ad_attachment).set (&qfields::ad_brkvol, self->ad_brkvol);
	// self.ad_attachment.think = ad_funcbreakable_use;
	Ent (self->ad_attachment).set (&qfields::think, G->ad_funcbreakable_use);
	// self.ad_attachment.nextthink = time + 0.05;
	Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_mon_bossicegolem.qc:614
void ad_iceg_footstomp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_footstomp, 7);
	const Ent self = game::self ();
	// void() ad_iceg_footstomp = {self.ad_ticktimer = 0.05;self.nextthink = time + self.ad_ticktimer;};
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
}

// ad/ad_mon_bossicegolem.qc:617
void ad_iceg_stomp1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp1, 2);
	const Ent self = game::self ();
	// void() ad_iceg_stomp1 = [ $stomp1, ad_iceg_stomp2 ] {ad_iceg_footstomp();
	QCPP_STATE(203.0f, G->ad_iceg_stomp2);
	qc::ad_iceg_footstomp();
	// self.ad_pain_finished = time + self.ad_pain_timeout;};
	self.set (&qfields::ad_pain_finished, G->time + self->ad_pain_timeout);
}

// ad/ad_mon_bossicegolem.qc:619
void ad_iceg_stomp2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp2, 2);
	const Ent self = game::self ();
	// void() ad_iceg_stomp2 = [ $stomp2, ad_iceg_stomp3 ] {ad_iceg_footstomp();
	QCPP_STATE(204.0f, G->ad_iceg_stomp3);
	QCPP_CALL(608695, 0, qct::ad_iceg_footstomp);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);};
	F(OFS_PARM2) = self->ad_sight_sound.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(608701, 5, qct::sound);
}

// ad/ad_mon_bossicegolem.qc:621
void ad_iceg_stomp3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp3, 2);
	// void() ad_iceg_stomp3 = [ $stomp3, ad_iceg_stomp4 ] {ad_iceg_footstomp();};
	QCPP_STATE(205.0f, G->ad_iceg_stomp4);
	QCPP_CALL(608704, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:622
void ad_iceg_stomp4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp4, 2);
	// void() ad_iceg_stomp4 = [ $stomp4, ad_iceg_stomp5 ] {ad_iceg_footstomp();};
	QCPP_STATE(206.0f, G->ad_iceg_stomp5);
	QCPP_CALL(608707, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:623
void ad_iceg_stomp5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp5, 2);
	// void() ad_iceg_stomp5 = [ $stomp5, ad_iceg_stomp6 ] {ad_iceg_footstomp();ad_monster_idle_sound();};
	QCPP_STATE(207.0f, G->ad_iceg_stomp6);
	QCPP_CALL(608710, 0, qct::ad_iceg_footstomp);
	QCPP_CALL(608711, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_bossicegolem.qc:624
void ad_iceg_stomp6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp6, 2);
	// void() ad_iceg_stomp6 = [ $stomp6, ad_iceg_stomp7 ] {ad_iceg_footstomp();};
	QCPP_STATE(208.0f, G->ad_iceg_stomp7);
	QCPP_CALL(608714, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:625
void ad_iceg_stomp7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp7, 2);
	// void() ad_iceg_stomp7 = [ $stomp7, ad_iceg_stomp8 ] {ad_iceg_footstomp();};
	QCPP_STATE(209.0f, G->ad_iceg_stomp8);
	QCPP_CALL(608717, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:626
void ad_iceg_stomp8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp8, 2);
	// void() ad_iceg_stomp8 = [ $stomp8, ad_iceg_stomp9 ] {ad_iceg_footstomp();};
	QCPP_STATE(210.0f, G->ad_iceg_stomp9);
	QCPP_CALL(608720, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:627
void ad_iceg_stomp9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp9, 2);
	// void() ad_iceg_stomp9 = [ $stomp9, ad_iceg_stomp10 ] {ad_iceg_footstomp();};
	QCPP_STATE(211.0f, G->ad_iceg_stomp10);
	QCPP_CALL(608723, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:628
void ad_iceg_stomp10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp10, 2);
	// void() ad_iceg_stomp10 = [ $stomp10, ad_iceg_stomp11 ] {ad_iceg_footstomp();};
	QCPP_STATE(212.0f, G->ad_iceg_stomp11);
	QCPP_CALL(608726, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:629
void ad_iceg_stomp11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp11, 2);
	// void() ad_iceg_stomp11 = [ $stomp11, ad_iceg_stomp12 ] {ad_iceg_footstomp();};
	QCPP_STATE(213.0f, G->ad_iceg_stomp12);
	QCPP_CALL(608729, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:630
void ad_iceg_stomp12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp12, 2);
	// void() ad_iceg_stomp12 = [ $stomp12, ad_iceg_stomp13 ] {ad_iceg_footstomp();};
	QCPP_STATE(214.0f, G->ad_iceg_stomp13);
	QCPP_CALL(608732, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:631
void ad_iceg_stomp13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp13, 2);
	// void() ad_iceg_stomp13 = [ $stomp13, ad_iceg_stomp14 ] {
	QCPP_STATE(215.0f, G->ad_iceg_stomp14);
	// ad_iceg_footstomp(); self.ad_meleehitsound = "golem/groundslam.wav";
	qc::ad_iceg_footstomp();
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69204, "golem/groundslam.wav")));
	// ad_ai_shockwave(ad_MONAI_STOMPIMPACT, ad_MONAI_STOMPDAMAGE, ad_MONAI_STOMPICERADIUS, ad_MONAI_STOMPFORWARD, ad_MONAI_STOMPUP);
	qc::ad_ai_shockwave(G->ad_MONAI_STOMPIMPACT, G->IID_LAVA_NAILGUN_, G->ad_CG_DCAPTAIN, G->VR_GRENSHOT_KNOCK_MIN_, G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_iceg_ceilingrubble();
	qc::ad_iceg_ceilingrubble();
	// };
}

// ad/ad_mon_bossicegolem.qc:637
void ad_iceg_stomp14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp14, 2);
	// void() ad_iceg_stomp14 = [ $stomp14, ad_iceg_stomp15 ] {ad_iceg_footstomp();};
	QCPP_STATE(216.0f, G->ad_iceg_stomp15);
	QCPP_CALL(608747, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:638
void ad_iceg_stomp15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp15, 2);
	// void() ad_iceg_stomp15 = [ $stomp15, ad_iceg_stomp16 ] {ad_iceg_footstomp();};
	QCPP_STATE(217.0f, G->ad_iceg_stomp16);
	QCPP_CALL(608750, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:639
void ad_iceg_stomp16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp16, 2);
	// void() ad_iceg_stomp16 = [ $stomp16, ad_iceg_stomp17 ] {ad_iceg_footstomp();ad_monster_idle_sound();};
	QCPP_STATE(218.0f, G->ad_iceg_stomp17);
	QCPP_CALL(608753, 0, qct::ad_iceg_footstomp);
	QCPP_CALL(608754, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_bossicegolem.qc:640
void ad_iceg_stomp17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp17, 2);
	// void() ad_iceg_stomp17 = [ $stomp17, ad_iceg_stomp18 ] {ad_iceg_footstomp();};
	QCPP_STATE(219.0f, G->ad_iceg_stomp18);
	QCPP_CALL(608757, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:641
void ad_iceg_stomp18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp18, 2);
	// void() ad_iceg_stomp18 = [ $stomp18, ad_iceg_stomp19 ] {ad_iceg_footstomp();};
	QCPP_STATE(220.0f, G->ad_iceg_stomp19);
	QCPP_CALL(608760, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:642
void ad_iceg_stomp19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp19, 2);
	// void() ad_iceg_stomp19 = [ $stomp19, ad_iceg_stomp20 ] {ad_iceg_footstomp();};
	QCPP_STATE(221.0f, G->ad_iceg_stomp20);
	QCPP_CALL(608763, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:643
void ad_iceg_stomp20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp20, 2);
	// void() ad_iceg_stomp20 = [ $stomp20, ad_iceg_stomp21 ] {ad_iceg_footstomp();};
	QCPP_STATE(222.0f, G->ad_iceg_stomp21);
	QCPP_CALL(608766, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:644
void ad_iceg_stomp21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp21, 2);
	// void() ad_iceg_stomp21 = [ $stomp21, ad_iceg_stomp22 ] {ad_iceg_footstomp();};
	QCPP_STATE(223.0f, G->ad_iceg_stomp22);
	QCPP_CALL(608769, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:645
void ad_iceg_stomp22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp22, 2);
	// void() ad_iceg_stomp22 = [ $stomp22, ad_iceg_stomp23 ] {ad_iceg_footstomp();};
	QCPP_STATE(224.0f, G->ad_iceg_stomp23);
	QCPP_CALL(608772, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:646
void ad_iceg_stomp23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp23, 2);
	// void() ad_iceg_stomp23 = [ $stomp23, ad_iceg_stomp24 ] {ad_iceg_footstomp();};
	QCPP_STATE(225.0f, G->ad_iceg_stomp24);
	QCPP_CALL(608775, 0, qct::ad_iceg_footstomp);
}

// ad/ad_mon_bossicegolem.qc:647
void ad_iceg_stomp24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_stomp24, 2);
	// void() ad_iceg_stomp24 = [ $stomp24, ad_iceg_run1 ] {ad_iceg_footstomp();
	QCPP_STATE(226.0f, G->ad_iceg_run1);
	QCPP_CALL(608778, 0, qct::ad_iceg_footstomp);
	// ad_monster_footstep(ad_FALSE);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(608780, 1, qct::ad_monster_footstep);
	// ad_iceg_CheckCombo();
	QCPP_CALL(608781, 0, qct::ad_iceg_CheckCombo);
	// };
}

// ad/ad_mon_bossicegolem.qc:657
void ad_iceg_aiturn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_aiturn, 2);
	const Ent self = game::self ();
	glm::vec3 v0;
	// if (self.ad_enemytarget) {
	if (self->ad_enemytarget)
	{
		// if (self.ad_enemytarget.ad_bsporigin)
		if (E(self->ad_enemytarget)->ad_bsporigin != 0.0f)
		{
			// self.pos1 = ad_bmodel_origin(self.ad_enemytarget);
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(self->ad_enemytarget.bits ())));
			self.set (&qfields::pos1, QV(OFS_RETURN));
			// else self.pos1 = self.ad_enemytarget.origin;
		}
		else
		{
			v0 = E(self->ad_enemytarget)->origin;
			self.set (&qfields::pos1, v0);
			// self.ideal_yaw = vectoyaw(self.pos1 - self.origin);
		}
		QBUILTIN(qb::vectoyaw, self->pos1 - self->origin);
		self.set (&qfields::ideal_yaw, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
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
void ad_iceg_waveface ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveface, 7);
	const Ent self = game::self ();
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// ad_iceg_aiturn();
	qc::ad_iceg_aiturn();
	// };
}

// ad/ad_mon_bossicegolem.qc:684
void ad_iceg_waveb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb1, 2);
	// void() ad_iceg_waveb1 = [ $magic1, ad_iceg_waveb2 ] {ad_iceg_waveface();};
	QCPP_STATE(179.0f, G->ad_iceg_waveb2);
	QCPP_CALL(608833, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:685
void ad_iceg_waveb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb2, 2);
	// void() ad_iceg_waveb2 = [ $magic2, ad_iceg_waveb3 ] {ad_iceg_waveface();};
	QCPP_STATE(180.0f, G->ad_iceg_waveb3);
	QCPP_CALL(608836, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:686
void ad_iceg_waveb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb3, 2);
	// void() ad_iceg_waveb3 = [ $magic3, ad_iceg_waveb4 ] {ad_iceg_waveface();};
	QCPP_STATE(181.0f, G->ad_iceg_waveb4);
	QCPP_CALL(608839, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:687
void ad_iceg_waveb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb4, 2);
	// void() ad_iceg_waveb4 = [ $magic4, ad_iceg_waveb5 ] {ad_iceg_waveface();};
	QCPP_STATE(182.0f, G->ad_iceg_waveb5);
	QCPP_CALL(608842, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:688
void ad_iceg_waveb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb5, 2);
	// void() ad_iceg_waveb5 = [ $magic5, ad_iceg_waveb6 ] {ad_iceg_waveface();};
	QCPP_STATE(183.0f, G->ad_iceg_waveb6);
	QCPP_CALL(608845, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:689
void ad_iceg_waveb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb6, 2);
	// void() ad_iceg_waveb6 = [ $magic6, ad_iceg_waveb7 ] {ad_iceg_waveface();};
	QCPP_STATE(184.0f, G->ad_iceg_waveb7);
	QCPP_CALL(608848, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:690
void ad_iceg_waveb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb7, 2);
	// void() ad_iceg_waveb7 = [ $magic7, ad_iceg_waveb8 ] {ad_iceg_waveface();};
	QCPP_STATE(185.0f, G->ad_iceg_waveb8);
	QCPP_CALL(608851, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:691
void ad_iceg_waveb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb8, 2);
	// void() ad_iceg_waveb8 = [ $magic8, ad_iceg_waveb9 ] {ad_iceg_waveface();};
	QCPP_STATE(186.0f, G->ad_iceg_waveb9);
	QCPP_CALL(608854, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:692
void ad_iceg_waveb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb9, 2);
	// void() ad_iceg_waveb9 = [ $magic9, ad_iceg_waveb10 ] {ad_iceg_waveface();};
	QCPP_STATE(187.0f, G->ad_iceg_waveb10);
	QCPP_CALL(608857, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:695
void ad_iceg_waveb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb10, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb10 = [ $magic10, ad_iceg_waveb11 ] {ad_iceg_waveface();
	QCPP_STATE(188.0f, G->ad_iceg_waveb11);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
	}
}

// ad/ad_mon_bossicegolem.qc:697
void ad_iceg_waveb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb11, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb11 = [ $magic11, ad_iceg_waveb12 ] {ad_iceg_waveface();
	QCPP_STATE(189.0f, G->ad_iceg_waveb12);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
	}
}

// ad/ad_mon_bossicegolem.qc:699
void ad_iceg_waveb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb12, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb12 = [ $magic12, ad_iceg_waveb13 ] {ad_iceg_waveface();
	QCPP_STATE(190.0f, G->ad_iceg_waveb13);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
	}
}

// ad/ad_mon_bossicegolem.qc:701
void ad_iceg_waveb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb13, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb13 = [ $magic13, ad_iceg_waveb14 ] {ad_iceg_waveface();
	QCPP_STATE(191.0f, G->ad_iceg_waveb14);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) {
	if (self->ad_enemytarget)
	{
		// ad_iceg_icestorm(self.ad_enemytarget);
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
		// ad_trigger_ent(self.ad_enemytarget, self);
		qc::ad_trigger_ent(QI(self->ad_enemytarget.bits ()), G->self.ofs ());
		// self.ad_enemytarget = find(world, targetname, self.ad_attachment2.noise2);
		QBUILTIN(qb::find, G->world, fld::targetname, E(self->ad_attachment2)->noise2.bits ());
		self.set (&qfields::ad_enemytarget, Ent (I(OFS_RETURN)));
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:712
void ad_iceg_waveb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb14, 2);
	// void() ad_iceg_waveb14 = [ $magic14, ad_iceg_waveb15 ] {ad_iceg_waveface();};
	QCPP_STATE(192.0f, G->ad_iceg_waveb15);
	QCPP_CALL(608898, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:713
void ad_iceg_waveb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb15, 2);
	// void() ad_iceg_waveb15 = [ $magic15, ad_iceg_waveb16 ] {ad_iceg_waveface();};
	QCPP_STATE(193.0f, G->ad_iceg_waveb16);
	QCPP_CALL(608901, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:714
void ad_iceg_waveb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb16, 2);
	// void() ad_iceg_waveb16 = [ $magic16, ad_iceg_waveb17 ] {ad_iceg_waveface();};
	QCPP_STATE(194.0f, G->ad_iceg_waveb17);
	QCPP_CALL(608904, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:717
void ad_iceg_waveb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb17, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb17 = [ $magic17, ad_iceg_waveb18 ] {ad_iceg_waveface();
	QCPP_STATE(195.0f, G->ad_iceg_waveb18);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
	}
}

// ad/ad_mon_bossicegolem.qc:719
void ad_iceg_waveb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb18, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb18 = [ $magic18, ad_iceg_waveb19 ] {ad_iceg_waveface();
	QCPP_STATE(196.0f, G->ad_iceg_waveb19);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
	}
}

// ad/ad_mon_bossicegolem.qc:721
void ad_iceg_waveb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb19, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb19 = [ $magic19, ad_iceg_waveb20 ] {ad_iceg_waveface();
	QCPP_STATE(197.0f, G->ad_iceg_waveb20);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) ad_iceg_icestorm(self.ad_enemytarget);};
	if (self->ad_enemytarget)
	{
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
	}
}

// ad/ad_mon_bossicegolem.qc:723
void ad_iceg_waveb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb20, 2);
	const Ent self = game::self ();
	// void() ad_iceg_waveb20 = [ $magic20, ad_iceg_waveb21 ] {ad_iceg_waveface();
	QCPP_STATE(198.0f, G->ad_iceg_waveb21);
	qc::ad_iceg_waveface();
	// if (self.ad_enemytarget) {
	if (self->ad_enemytarget)
	{
		// ad_iceg_icestorm(self.ad_enemytarget);
		qc::ad_iceg_icestorm(QI(self->ad_enemytarget.bits ()));
		// ad_trigger_ent(self.ad_enemytarget, self);
		qc::ad_trigger_ent(QI(self->ad_enemytarget.bits ()), G->self.ofs ());
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:732
void ad_iceg_waveb21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb21, 2);
	// void() ad_iceg_waveb21 = [ $magic21, ad_iceg_waveb22 ] {ad_iceg_waveface();};
	QCPP_STATE(199.0f, G->ad_iceg_waveb22);
	QCPP_CALL(608938, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:733
void ad_iceg_waveb22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb22, 2);
	// void() ad_iceg_waveb22 = [ $magic22, ad_iceg_waveb23 ] {ad_iceg_waveface();};
	QCPP_STATE(200.0f, G->ad_iceg_waveb23);
	QCPP_CALL(608941, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:734
void ad_iceg_waveb23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb23, 2);
	// void() ad_iceg_waveb23 = [ $magic23, ad_iceg_waveb24 ] {ad_iceg_waveface();};
	QCPP_STATE(201.0f, G->ad_iceg_waveb24);
	QCPP_CALL(608944, 0, qct::ad_iceg_waveface);
}

// ad/ad_mon_bossicegolem.qc:735
void ad_iceg_waveb24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveb24, 6);
	const Ent self = game::self ();
	int t0;
	// void() ad_iceg_waveb24 = [ $magic24, ad_iceg_run1 ] {
	QCPP_STATE(202.0f, G->ad_iceg_run1);
	// self.style = ad_ICEG_PHASE2;
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self, ad_FALSE);
	qc::ad_Resist_ChangeType(G->self.ofs (), G->cVR_OffHand);
	// ad_iceg_waveface();
	qc::ad_iceg_waveface();
	// self.ad_pain_finished = self.ad_attack_finished = time + 2;
	t0 = QI(G->time + 2.0f);
	self.set (&qfields::ad_attack_finished, QF(t0));
	self.set (&qfields::ad_pain_finished, QF(t0));
	// };
}

// ad/ad_mon_bossicegolem.qc:745
void ad_iceg_turnframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_turnframe, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 16) ad_monster_footstep(ad_FALSE);
	if (self->ad_walkframe == 0.0f || self->ad_walkframe == 16.0f)
	{
		qc::ad_monster_footstep(G->cVR_OffHand);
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
	qc::ad_iceg_aiturn();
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
void ad_iceg_waveboundary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_waveboundary, 5);
	const Ent self = game::self ();
	// self.ad_enemytarget = find(world, targetname, self.ad_attachment2.noise1);
	QBUILTIN(qb::find, G->world, fld::targetname, E(self->ad_attachment2)->noise1.bits ());
	self.set (&qfields::ad_enemytarget, Ent (I(OFS_RETURN)));
	// if (!self.ad_enemytarget) {
	if (!self->ad_enemytarget)
	{
		// self.ad_enemytarget = find(world, targetname, self.ad_attachment2.noise2);
		QBUILTIN(qb::find, G->world, fld::targetname, E(self->ad_attachment2)->noise2.bits ());
		self.set (&qfields::ad_enemytarget, Ent (I(OFS_RETURN)));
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
	qc::ad_Resist_ChangeType(G->self.ofs (), G->TRUE_);
	// sound (self, ad_CHAN_WEAPON, "golem/icestorm.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(70231, "golem/icestorm.wav"), 1.0f, G->TRUE_);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// ad_iceg_turnframe();
	qc::ad_iceg_turnframe();
	// };
}

// ad/ad_mon_bossicegolem.qc:800
void ad_iceg_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_pain, 1);
	float t0;
	// if (ad_iceg_WaveCheck() == ad_TRUE) {self.ad_th_jump(); return;}
	F(OFS_RETURN) = qc::ad_iceg_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_th_jump);
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:818
void ad_iceg_fadeout ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_fadeout, 10);
	const Ent self = game::self ();
	float t0;
	// self.origin_z = self.origin_z - 0.2; // Slowly sink into the ground (melting)
	QSETF(G->self, fld::origin_z, 609080, self->origin.z - 0.200000003f);
	// self.alpha = 1 - ((time - self.ltime) / 1);
	self.set (&qfields::alpha, 1.0f - (G->time - self->ltime));
	// if (random() < 0.1) ad_SpawnProjectileSmoke(self.origin, 200, 100, 100);
	t0 = qbi::random() < 0.100000001f;
	if (QI(t0))
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 200.0f, 100.0f, 100.0f);
	}
	// if (self.alpha <= 0) ad_entity_hide(self);
	if (self->alpha <= 0.0f)
	{
		qc::ad_entity_hide(G->self.ofs ());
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
	const FnFrame frame (fnum::ad_iceg_startfade, 3);
	const Ent self = game::self ();
	// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
	if (QI(QCPP_SNE(self->ad_message2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->ad_message2.bits ()), G->self.ofs ());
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
	qc::ad_iceg_fadeout();
	// };
}

// ad/ad_mon_bossicegolem.qc:842
void ad_iceg_brk (float ad_fdist)
{
	const FnFrame frame (fnum::ad_iceg_brk, 2);
	const Ent self = game::self ();
	bool t0;
	// if (ad_fdist > 0) ad_ai_forward(ad_fdist);
	if (ad_fdist > 0.0f)
	{
		qc::ad_ai_forward(ad_fdist);
	}
	// if (random() < 0.2) ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 200.0f, 50.0f, 150.0f);
	}
	// if (random() < 0.4) ad_SpawnProjectileSmoke(self.origin, 300, 50, 150);
	t0 = qbi::random() < 0.400000006f;
	if (t0)
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 300.0f, 50.0f, 150.0f);
	}
	// if (random() < 0.6) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	t0 = qbi::random() < 0.600000024f;
	if (t0)
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 200.0f, 50.0f, 250.0f);
	}
	// if (random() < 0.3) ad_ThrowGib(11, 1); // Small Golem rock
	t0 = qbi::random() < 0.300000012f;
	if (t0)
	{
		qc::ad_ThrowGib(11.0f, 1.0f);
	}
	// };
}

// ad/ad_mon_bossicegolem.qc:851
void ad_iceg_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death1, 3);
	// void() ad_iceg_death1 = [ $death1, ad_iceg_death2 ] {ad_iceg_brk(0);};
	QCPP_STATE(157.0f, G->ad_iceg_death2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609159, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:852
void ad_iceg_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death2, 3);
	// void() ad_iceg_death2 = [ $death2, ad_iceg_death3 ] {ad_iceg_brk(0);};
	QCPP_STATE(158.0f, G->ad_iceg_death3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609163, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:853
void ad_iceg_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death3, 3);
	// void() ad_iceg_death3 = [ $death3, ad_iceg_death4 ] {ad_iceg_brk(2);};
	QCPP_STATE(159.0f, G->ad_iceg_death4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(609167, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:854
void ad_iceg_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death4, 3);
	// void() ad_iceg_death4 = [ $death4, ad_iceg_death5 ] {ad_iceg_brk(5);};
	QCPP_STATE(160.0f, G->ad_iceg_death5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609171, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:855
void ad_iceg_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death5, 3);
	// void() ad_iceg_death5 = [ $death5, ad_iceg_death6 ] {ad_iceg_brk(5);};
	QCPP_STATE(161.0f, G->ad_iceg_death6);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609175, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:856
void ad_iceg_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death6, 3);
	// void() ad_iceg_death6 = [ $death6, ad_iceg_death7 ] {ad_iceg_brk(10);};
	QCPP_STATE(162.0f, G->ad_iceg_death7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(609179, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:857
void ad_iceg_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death7, 3);
	// void() ad_iceg_death7 = [ $death7, ad_iceg_death8 ] {ad_iceg_brk(12);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(163.0f, G->ad_iceg_death8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(609183, 1, qct::ad_iceg_brk);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(609185, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_bossicegolem.qc:858
void ad_iceg_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death8, 3);
	// void() ad_iceg_death8 = [ $death8, ad_iceg_death9 ] {ad_iceg_brk(10);};
	QCPP_STATE(164.0f, G->ad_iceg_death9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(609189, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:859
void ad_iceg_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death9, 3);
	// void() ad_iceg_death9 = [ $death9, ad_iceg_death10] {ad_iceg_brk(0);};
	QCPP_STATE(165.0f, G->ad_iceg_death10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609193, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:860
void ad_iceg_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death10, 3);
	// void() ad_iceg_death10 = [ $death10, ad_iceg_death11] {ad_iceg_brk(0);};
	QCPP_STATE(166.0f, G->ad_iceg_death11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609197, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:861
void ad_iceg_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death11, 3);
	// void() ad_iceg_death11 = [ $death11, ad_iceg_death12] {ad_iceg_brk(0);};
	QCPP_STATE(167.0f, G->ad_iceg_death12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609201, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:862
void ad_iceg_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death12, 3);
	// void() ad_iceg_death12 = [ $death12, ad_iceg_death13] {ad_iceg_brk(0);};
	QCPP_STATE(168.0f, G->ad_iceg_death13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609205, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:863
void ad_iceg_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death13, 3);
	// void() ad_iceg_death13 = [ $death13, ad_iceg_death14] {ad_iceg_brk(0);};
	QCPP_STATE(169.0f, G->ad_iceg_death14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609209, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:864
void ad_iceg_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death14, 3);
	// void() ad_iceg_death14 = [ $death14, ad_iceg_death15] {ad_iceg_brk(0);};
	QCPP_STATE(170.0f, G->ad_iceg_death15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(609213, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:865
void ad_iceg_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death15, 3);
	// void() ad_iceg_death15 = [ $death15, ad_iceg_death16] {ad_iceg_brk(4);};
	QCPP_STATE(171.0f, G->ad_iceg_death16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609217, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:866
void ad_iceg_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death16, 3);
	// void() ad_iceg_death16 = [ $death16, ad_iceg_death17] {ad_iceg_brk(4);};
	QCPP_STATE(172.0f, G->ad_iceg_death17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609221, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:867
void ad_iceg_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death17, 3);
	// void() ad_iceg_death17 = [ $death17, ad_iceg_death18] {ad_iceg_brk(4);};
	QCPP_STATE(173.0f, G->ad_iceg_death18);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609225, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:868
void ad_iceg_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death18, 3);
	// void() ad_iceg_death18 = [ $death18, ad_iceg_death19] {ad_iceg_brk(4);};
	QCPP_STATE(174.0f, G->ad_iceg_death19);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609229, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:869
void ad_iceg_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death19, 3);
	// void() ad_iceg_death19 = [ $death19, ad_iceg_death20] {ad_iceg_brk(4);};
	QCPP_STATE(175.0f, G->ad_iceg_death20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609233, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:870
void ad_iceg_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death20, 3);
	// void() ad_iceg_death20 = [ $death20, ad_iceg_death21] {ad_iceg_brk(4);};
	QCPP_STATE(176.0f, G->ad_iceg_death21);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609237, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:871
void ad_iceg_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death21, 3);
	// void() ad_iceg_death21 = [ $death21, ad_iceg_death22] {ad_iceg_brk(4);};
	QCPP_STATE(177.0f, G->ad_iceg_death22);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609241, 1, qct::ad_iceg_brk);
}

// ad/ad_mon_bossicegolem.qc:872
void ad_iceg_death22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_death22, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_iceg_death22 = [ $death22, ad_iceg_startfade] {
	QCPP_STATE(178.0f, G->ad_iceg_startfade);
	// self.nextthink = time + 4 + random()*4;
	t0 = G->time + 4.0f;
	t1 = qbi::random() * 4.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// };
}

// ad/ad_mon_bossicegolem.qc:880
void ad_iceg_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_die, 14);
	const Ent self = game::self ();
	// self.deadflag = ad_DEAD_DEAD; // Nour bites the dust
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// self.style = ad_ICEG_PHASE4; // Heavy Water
	self.set (&qfields::style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// sound (self, ad_CHAN_BODY, "golem/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69206, "golem/death.wav"), 1.0f, G->TRUE_);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// ad_iceg_death1 ();
	qc::ad_iceg_death1();
	// };
}

// ad/ad_mon_bossicegolem.qc:894
void ad_iceg_birth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_birth, 1);
	const Ent self = game::self ();
	float t0;
	// if (random() < 0.4) ad_SpawnProjectileSmoke(self.origin, 200, 100, 100);
	t0 = qbi::random() < 0.400000006f;
	if (QI(t0))
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 200.0f, 100.0f, 100.0f);
	}
	// if (random() < 0.8) ad_SpawnProjectileSmoke(self.origin, 200, 50, 250);
	t0 = qbi::random() < 0.800000012f;
	if (QI(t0))
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 200.0f, 50.0f, 250.0f);
	}
	// if (random() < 0.1) ad_ThrowGib(11, 1); // Small Golem rock
	t0 = qbi::random() < 0.100000001f;
	if (QI(t0))
	{
		qc::ad_ThrowGib(11.0f, 1.0f);
	}
	// self.ad_ticktimer = 0.05;
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// self.nextthink = time + self.ad_ticktimer;
	self.set (&qfields::nextthink, G->time + self->ad_ticktimer);
	// };
}

// ad/ad_mon_bossicegolem.qc:904
void ad_iceg_wake1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake1, 13);
	const Ent self = game::self ();
	// void() ad_iceg_wake1 =[ $birth1, ad_iceg_wake2 ] {
	QCPP_STATE(35.0f, G->ad_iceg_wake2);
	// self.use = ad_SUB_Null;    // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_ICEG_PHASE2;   // Free to fight
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// self.yaw_speed = 20 + (ad_skill * 4); // Really Fast Speed
	self.set (&qfields::yaw_speed, 20.0f + (G->ad_skill * 4.0f));
	// if (ad_activator.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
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
	qc::ad_iceg_birth();
	// sound (self, ad_CHAN_BODY, "golem/wakestatue.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(69207, "golem/wakestatue.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossicegolem.qc:934
void ad_iceg_wake2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake2, 2);
	// void() ad_iceg_wake2 =[ $birth2, ad_iceg_wake3 ] {ad_iceg_birth();ad_ai_forward(2);};
	QCPP_STATE(36.0f, G->ad_iceg_wake3);
	QCPP_CALL(609359, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(609361, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:935
void ad_iceg_wake3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake3, 2);
	// void() ad_iceg_wake3 =[ $birth3, ad_iceg_wake4 ] {ad_iceg_birth();ad_ai_forward(3);};
	QCPP_STATE(37.0f, G->ad_iceg_wake4);
	QCPP_CALL(609364, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(609366, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:936
void ad_iceg_wake4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake4, 2);
	// void() ad_iceg_wake4 =[ $birth4, ad_iceg_wake5 ] {ad_iceg_birth();ad_ai_forward(4);};
	QCPP_STATE(38.0f, G->ad_iceg_wake5);
	QCPP_CALL(609369, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(609371, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:937
void ad_iceg_wake5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake5, 2);
	// void() ad_iceg_wake5 =[ $birth5, ad_iceg_wake6 ] {ad_iceg_birth();ad_ai_forward(3);};
	QCPP_STATE(39.0f, G->ad_iceg_wake6);
	QCPP_CALL(609374, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(609376, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:938
void ad_iceg_wake6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake6, 2);
	// void() ad_iceg_wake6 =[ $birth6, ad_iceg_wake7 ] {ad_iceg_birth();ad_ai_forward(3);};
	QCPP_STATE(40.0f, G->ad_iceg_wake7);
	QCPP_CALL(609379, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(609381, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:939
void ad_iceg_wake7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake7, 2);
	// void() ad_iceg_wake7 =[ $birth7, ad_iceg_wake8 ] {ad_iceg_birth();ad_ai_forward(1);};
	QCPP_STATE(41.0f, G->ad_iceg_wake8);
	QCPP_CALL(609384, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(609386, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:940
void ad_iceg_wake8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake8, 2);
	// void() ad_iceg_wake8 =[ $birth8, ad_iceg_wake9 ] {ad_iceg_birth();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(42.0f, G->ad_iceg_wake9);
	QCPP_CALL(609389, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(609391, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_bossicegolem.qc:941
void ad_iceg_wake9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake9, 2);
	// void() ad_iceg_wake9 =[ $birth9, ad_iceg_wake10 ] {ad_iceg_birth();};
	QCPP_STATE(43.0f, G->ad_iceg_wake10);
	QCPP_CALL(609394, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:942
void ad_iceg_wake10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake10, 2);
	// void() ad_iceg_wake10 =[ $birth10, ad_iceg_wake11 ] {ad_iceg_birth();};
	QCPP_STATE(44.0f, G->ad_iceg_wake11);
	QCPP_CALL(609397, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:943
void ad_iceg_wake11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake11, 2);
	// void() ad_iceg_wake11 =[ $birth11, ad_iceg_wake12 ] {ad_iceg_birth();ad_monster_idle_sound();};
	QCPP_STATE(45.0f, G->ad_iceg_wake12);
	QCPP_CALL(609400, 0, qct::ad_iceg_birth);
	QCPP_CALL(609401, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_bossicegolem.qc:944
void ad_iceg_wake12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake12, 2);
	// void() ad_iceg_wake12 =[ $birth12, ad_iceg_wake13 ] {ad_iceg_birth();};
	QCPP_STATE(46.0f, G->ad_iceg_wake13);
	QCPP_CALL(609404, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:945
void ad_iceg_wake13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake13, 2);
	// void() ad_iceg_wake13 =[ $birth13, ad_iceg_wake14 ] {ad_iceg_birth();};
	QCPP_STATE(47.0f, G->ad_iceg_wake14);
	QCPP_CALL(609407, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:946
void ad_iceg_wake14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake14, 2);
	// void() ad_iceg_wake14 =[ $birth14, ad_iceg_wake15 ] {ad_iceg_birth();};
	QCPP_STATE(48.0f, G->ad_iceg_wake15);
	QCPP_CALL(609410, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:947
void ad_iceg_wake15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake15, 2);
	// void() ad_iceg_wake15 =[ $birth15, ad_iceg_wake16 ] {ad_iceg_birth();};
	QCPP_STATE(49.0f, G->ad_iceg_wake16);
	QCPP_CALL(609413, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:948
void ad_iceg_wake16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_wake16, 2);
	// void() ad_iceg_wake16 =[ $birth16, ad_iceg_tranB1 ] {ad_iceg_birth();};
	QCPP_STATE(50.0f, G->ad_iceg_tranB1);
	QCPP_CALL(609416, 0, qct::ad_iceg_birth);
}

// ad/ad_mon_bossicegolem.qc:950
void ad_iceg_tranB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB1, 7);
	const Ent self = game::self ();
	// void() ad_iceg_tranB1 = [ $tranB1, ad_iceg_tranB2 ] {
	QCPP_STATE(22.0f, G->ad_iceg_tranB2);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	F(OFS_PARM2) = self->ad_sight_sound.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(609424, 5, qct::sound);
	// ad_iceg_birth();
	QCPP_CALL(609425, 0, qct::ad_iceg_birth);
	// ad_ai_forward(8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(609427, 1, qct::ad_ai_forward);
	// };
}

// ad/ad_mon_bossicegolem.qc:955
void ad_iceg_tranB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB2, 2);
	// void() ad_iceg_tranB2 = [ $tranB2, ad_iceg_tranB3 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(23.0f, G->ad_iceg_tranB3);
	QCPP_CALL(609430, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609432, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:956
void ad_iceg_tranB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB3, 2);
	// void() ad_iceg_tranB3 = [ $tranB3, ad_iceg_tranB4 ] {ad_iceg_birth();ad_ai_forward(5);ad_monster_idle_sound();};
	QCPP_STATE(24.0f, G->ad_iceg_tranB4);
	QCPP_CALL(609435, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609437, 1, qct::ad_ai_forward);
	QCPP_CALL(609438, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_bossicegolem.qc:957
void ad_iceg_tranB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB4, 2);
	// void() ad_iceg_tranB4 = [ $tranB4, ad_iceg_tranB5 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(25.0f, G->ad_iceg_tranB5);
	QCPP_CALL(609441, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609443, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:958
void ad_iceg_tranB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB5, 2);
	// void() ad_iceg_tranB5 = [ $tranB5, ad_iceg_tranB6 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(26.0f, G->ad_iceg_tranB6);
	QCPP_CALL(609446, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609448, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:959
void ad_iceg_tranB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB6, 2);
	// void() ad_iceg_tranB6 = [ $tranB6, ad_iceg_tranB7 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(27.0f, G->ad_iceg_tranB7);
	QCPP_CALL(609451, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609453, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:960
void ad_iceg_tranB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB7, 2);
	// void() ad_iceg_tranB7 = [ $tranB7, ad_iceg_tranB8 ] {ad_iceg_birth();ad_ai_forward(5);ad_monster_idle_sound();};
	QCPP_STATE(28.0f, G->ad_iceg_tranB8);
	QCPP_CALL(609456, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609458, 1, qct::ad_ai_forward);
	QCPP_CALL(609459, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_bossicegolem.qc:961
void ad_iceg_tranB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB8, 2);
	// void() ad_iceg_tranB8 = [ $tranB8, ad_iceg_tranB9 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(29.0f, G->ad_iceg_tranB9);
	QCPP_CALL(609462, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609464, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:962
void ad_iceg_tranB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB9, 2);
	// void() ad_iceg_tranB9 = [ $tranB9, ad_iceg_tranB10 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(30.0f, G->ad_iceg_tranB10);
	QCPP_CALL(609467, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609469, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:963
void ad_iceg_tranB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB10, 2);
	// void() ad_iceg_tranB10 = [ $tranB10, ad_iceg_tranB11 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(31.0f, G->ad_iceg_tranB11);
	QCPP_CALL(609472, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609474, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:964
void ad_iceg_tranB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB11, 2);
	// void() ad_iceg_tranB11 = [ $tranB11, ad_iceg_tranB12 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(32.0f, G->ad_iceg_tranB12);
	QCPP_CALL(609477, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609479, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:965
void ad_iceg_tranB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB12, 2);
	// void() ad_iceg_tranB12 = [ $tranB12, ad_iceg_tranB13 ] {ad_iceg_birth();ad_ai_forward(5);};
	QCPP_STATE(33.0f, G->ad_iceg_tranB13);
	QCPP_CALL(609482, 0, qct::ad_iceg_birth);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(609484, 1, qct::ad_ai_forward);
}

// ad/ad_mon_bossicegolem.qc:966
void ad_iceg_tranB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_tranB13, 3);
	// void() ad_iceg_tranB13 = [ $tranB13, ad_iceg_run1 ] {
	QCPP_STATE(34.0f, G->ad_iceg_run1);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// self.takedamage = ad_DAMAGE_YES; // Can take damage
	game::self ().set (&qfields::takedamage, G->TRUE_);
	// self.style = ad_ICEG_PHASE2;  // Time to fight!
	game::self ().set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self,ad_FALSE); // restore resistance
	qc::ad_Resist_ChangeType(G->self.ofs (), G->cVR_OffHand);
	// self.ad_walkframe = 13;   // Mid way through set
	game::self ().set (&qfields::ad_walkframe, 13.0f);
	// ad_iceg_runframe();
	qc::ad_iceg_runframe();
	// };
}

// ad/ad_mon_bossicegolem.qc:979
void ad_iceg_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_iceg_setup, 1);
	const Ent self = game::self ();
	int t0;
	// VR_AD_MonsterSetup();
	qc::VR_AD_MonsterSetup();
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
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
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
	self.set (&qfields::ad_attack_offset, glm::vec3(10.0f, 0.0f, 112.0f));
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
	qc::ad_Resist_Save(G->self.ofs ());
	// ad_Resist_ChangeType(self,ad_TRUE); // resist everything
	qc::ad_Resist_ChangeType(G->self.ofs (), G->TRUE_);
	// self.ad_bosswave = 1;
	self.set (&qfields::ad_bosswave, 1.0f);
	// self.ad_bosswavetotal = 5;
	self.set (&qfields::ad_bosswavetotal, 5.0f);
	// self.ad_bosswaveqty = 500;
	self.set (&qfields::ad_bosswaveqty, 500.0f);
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = QI(self->ad_bosswavetotal * self->ad_bosswaveqty);
	self.set (&qfields::max_health, QF(t0));
	// ad_iceg_WaveSetupHP();
	qc::ad_iceg_WaveSetupHP();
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
	QSETF(G->self, fld::origin_z, 609601, self->origin.z + 1.0f);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// if (!ad_walkmove(0,0)) {
	t0 = QI(qc::ad_walkmove(0.0f, 0.0f));
	if (!t0)
	{
		// dprint ("\b[STUCK]\b "); dprint (self.classname);
		QBUILTIN(qb::dprint, QSTR(68037, "....... "));
		QBUILTIN(qb::dprint, self->classname.bits ());
		// dprint (" at "); dprint (vtos(self.origin));
		QBUILTIN(qb::dprint, QSTR(53810, " at "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, self->origin));
		// dprint ("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.ad_tethertarget != "") {
	if (QI(QCPP_SNE(self->ad_tethertarget, QSTR(53425, ""))))
	{
		// self.ad_movelast = find(world,targetname,self.ad_tethertarget);
		QBUILTIN(qb::find, G->world, fld::targetname, self->ad_tethertarget.bits ());
		self.set (&qfields::ad_movelast, Ent (I(OFS_RETURN)));
		// if (self.ad_movelast.ad_classtype != ad_CT_PATHCORNER) {
		if (E(self->ad_movelast)->ad_classtype != G->ad_PARTICLE_STYLE_BLASTBELT)
		{
			// dprint("\b[ICEG]\b Tether marker not path_corner!\n");
			QBUILTIN(qb::dprint, QSTR(70235, "...... Tether marker not path_corner!\n"));
			// ad_spawn_marker(self.ad_movelast.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(self->ad_movelast)->origin, G->cVR_OffHand);
			// self.ad_movelast = world;
			self.set (&qfields::ad_movelast, G->world);
			// else ad_spawn_marker(self.ad_movelast.origin, ad_SPNMARK_GREEN);
		}
		else
		{
			qc::ad_spawn_marker(E(self->ad_movelast)->origin, G->VR_ATT_DAGGER_);
			// if (!self.ad_tetherrange) self.ad_tetherrange = ad_MONAI_MAXICEG;
		}
		if (!QI(self->ad_tetherrange))
		{
			self.set (&qfields::ad_tetherrange, G->GH_HOLD_SPEED_);
		}
		// self.ad_tethertarget = "";
	}
	self.set (&qfields::ad_tethertarget, game::Str (QSTR(53425, "")));
	// self.ad_message2 = self.target;
	self.set (&qfields::ad_message2, self->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	self.set (&qfields::ad_deathtarget, game::Str (QSTR(53425, "")));
	self.set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
	self.set (&qfields::target, game::Str (QSTR(53425, "")));
	// self.use = ad_iceg_wake1;
	self.set (&qfields::use, G->ad_iceg_wake1);
	// };
}

// ad/ad_mon_bossicegolem.qc:1072
void ad_monster_icegolem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_icegolem, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bossicegolem.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(70236, "progs/mon_bossicegolem.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_PROJ_RINGSHOCK); // Ground shockwave
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RINGSHOCK);
	// precache_model (ad_MODEL_PROJ_RINGBLAST); // Ice ring shockwave
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RINGBLAST);
	// precache_model (ad_MODEL_PROJ_GROCK1);  // Golem rocks
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK1);
	// precache_model (ad_MODEL_PROJ_GROCK2);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK2);
	// precache_model (ad_MODEL_PROJ_GSHARD);  // Ice shards
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GSHARD);
	// self.ad_gib1mdl = ad_MODEL_PROJ_GROCK1; // small golem rock
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_GROCK1));
	// self.ad_gib2mdl = ad_MODEL_PROJ_GROCK2; // medium golem rock
	self.set (&qfields::ad_gib2mdl, game::Str (G->ad_MODEL_PROJ_GROCK2));
	// self.ad_gib1frame = self.ad_gib2frame = 9;
	self.set (&qfields::ad_gib2frame, 9.0f);
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "golem/idle1a.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69209, "golem/idle1a.wav")));
	// self.ad_idle_sound2 = "golem/idle1b.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69210, "golem/idle1b.wav")));
	// self.ad_idle_soundcom = "golem/idle2a.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69211, "golem/idle2a.wav")));
	// self.ad_idle_soundcom2 = "golem/idle2b.wav";
	self.set (&qfields::ad_idle_soundcom2, game::Str (QSTR(69212, "golem/idle2b.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound (self.ad_idle_soundcom2);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom2.bits ());
	// precache_sound ("golem/wakestatue.wav");
	QBUILTIN(qb::precache_sound, QSTR(69207, "golem/wakestatue.wav"));
	// precache_sound ("golem/melee_swipe.wav");
	QBUILTIN(qb::precache_sound, QSTR(69201, "golem/melee_swipe.wav"));
	// precache_sound ("golem/melee_punch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69203, "golem/melee_punch.wav"));
	// precache_sound ("golem/melee_pound.wav");
	QBUILTIN(qb::precache_sound, QSTR(69202, "golem/melee_pound.wav"));
	// precache_sound ("golem/groundslam.wav");
	QBUILTIN(qb::precache_sound, QSTR(69204, "golem/groundslam.wav"));
	// precache_sound (ad_SOUND_BRK_ROCK);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_BRK_ROCK);
	// precache_sound (ad_SOUND_IMP_ROCK1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK1);
	// precache_sound (ad_SOUND_IMP_ROCK2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK2);
	// if (self.ad_brkobj1 == "") self.ad_brkobj1 = ad_MODEL_BRK_ROCK1A;
	if (QCPP_SEQ(self->ad_brkobj1, QSTR(53425, "")))
	{
		self.set (&qfields::ad_brkobj1, game::Str (G->ad_MODEL_BRK_ROCK1A));
	}
	// precache_model (self.ad_brkobj1);
	QBUILTIN(qb::precache_model, self->ad_brkobj1.bits ());
	// if (self.ad_brkobj2 == "") self.ad_brkobj2 = ad_MODEL_BRK_ROCK1B;
	if (QCPP_SEQ(self->ad_brkobj2, QSTR(53425, "")))
	{
		self.set (&qfields::ad_brkobj2, game::Str (G->ad_MODEL_BRK_ROCK1B));
	}
	// precache_model (self.ad_brkobj2);
	QBUILTIN(qb::precache_model, self->ad_brkobj2.bits ());
	// if (ad_CheckZeroVector(self.dest1)) self.dest1 = '80 8 1';
	t0 = qc::ad_CheckZeroVector(self->dest1) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::dest1, glm::vec3(80.0f, 8.0f, 1.0f));
	}
	// if (ad_CheckZeroVector(self.dest2)) self.dest2 = '0 0 16';
	t0 = qc::ad_CheckZeroVector(self->dest2) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::dest2, glm::vec3(0.0f, 0.0f, 16.0f));
	}
	// if (ad_CheckZeroVector(self.ad_brkvol)) self.ad_brkvol = '160 160 8';
	t0 = qc::ad_CheckZeroVector(self->ad_brkvol) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_brkvol, glm::vec3(160.0f, 160.0f, 8.0f));
	}
	// if (ad_CheckZeroVector(self.ad_brkvelbase)) self.ad_brkvelbase = '0 0 50';
	t0 = qc::ad_CheckZeroVector(self->ad_brkvelbase) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_brkvelbase, glm::vec3(0.0f, 0.0f, 50.0f));
	}
	// if (ad_CheckZeroVector(self.ad_brkveladd)) self.ad_brkveladd = '100 100 100';
	t0 = qc::ad_CheckZeroVector(self->ad_brkveladd) != 0.0f;
	if (QI(t0))
	{
		self.set (&qfields::ad_brkveladd, glm::vec3(100.0f, 100.0f, 100.0f));
	}
	// if (self.ad_brkfade <= 0) self.ad_brkfade = 4;
	if (self->ad_brkfade <= 0.0f)
	{
		self.set (&qfields::ad_brkfade, 4.0f);
	}
	// precache_sound ("golem/icestorm.wav");
	QBUILTIN(qb::precache_sound, QSTR(70231, "golem/icestorm.wav"));
	// precache_sound ("golem/iceshard1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70225, "golem/iceshard1.wav"));
	// precache_sound ("golem/iceshard2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70226, "golem/iceshard2.wav"));
	// precache_sound ("golem/iceshard3.wav");
	QBUILTIN(qb::precache_sound, QSTR(70227, "golem/iceshard3.wav"));
	// precache_sound ("golem/iceshard_impact.wav");
	QBUILTIN(qb::precache_sound, QSTR(67654, "golem/iceshard_impact.wav"));
	// precache_model (ad_SEXP_ICE_BIG);  // Shard impact (ne_ruin)
	QBUILTIN(qb::precache_model, G->ad_SEXP_ICE_BIG);
	// self.ad_pain_sound = "golem/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69213, "golem/pain1.wav")));
	// self.ad_pain_sound2 = "golem/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69214, "golem/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// precache_sound ("golem/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69206, "golem/death.wav"));
	// self.ad_sight_sound = "golem/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69215, "golem/sight.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	self.set (&qfields::ad_bbmins, glm::vec3(-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 128';
	self.set (&qfields::ad_bbmaxs, glm::vec3(32.0f, 32.0f, 128.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was shattered by the Ice Golem\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(70240, " was shattered by the Ice Golem\n")));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// self.ad_ticktimer = 0.1;   // Model starts animations at 10fps
	self.set (&qfields::ad_ticktimer, 0.100000001f);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self.ofs ());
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
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[ICEGOLEM]\b Missing targetname name!\n");
		QBUILTIN(qb::dprint, QSTR(70241, ".......... Missing targetname name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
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
void ad_monster_icegolem_wavetrig ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_icegolem_wavetrig, 12);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_MONICEGOLEMWAVE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONICEGOLEMWAVE);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_iceg_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_iceg_FindTarget ();
}
void ad_iceg_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_iceg_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_iceg_WaveCheck ();
}
void ad_iceg_CheckTether ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_iceg_CheckTether ();
}
void ad_iceg_CheckCombo ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_CheckCombo ();
	QCPP_DONEG();
}
void ad_IcegCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_IcegCheckAttack ();
	QCPP_DONEG();
}
void ad_iceg_idleframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_idleframe ();
	QCPP_DONEG();
}
void ad_iceg_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stand1 ();
	QCPP_DONEG();
}
void ad_iceg_walkframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_walkframe ();
	QCPP_DONEG();
}
void ad_iceg_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_walk1 ();
	QCPP_DONEG();
}
void ad_iceg_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_runframe ();
	QCPP_DONEG();
}
void ad_iceg_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_run1 ();
	QCPP_DONEG();
}
void ad_iceg_mcharge ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_mcharge (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_iceg_knock1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock1 ();
	QCPP_DONEG();
}
void ad_iceg_knock2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock2 ();
	QCPP_DONEG();
}
void ad_iceg_knock3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock3 ();
	QCPP_DONEG();
}
void ad_iceg_knock4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock4 ();
	QCPP_DONEG();
}
void ad_iceg_knock5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock5 ();
	QCPP_DONEG();
}
void ad_iceg_knock6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock6 ();
	QCPP_DONEG();
}
void ad_iceg_knock7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock7 ();
	QCPP_DONEG();
}
void ad_iceg_knock8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock8 ();
	QCPP_DONEG();
}
void ad_iceg_knock9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock9 ();
	QCPP_DONEG();
}
void ad_iceg_knock10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock10 ();
	QCPP_DONEG();
}
void ad_iceg_knock11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock11 ();
	QCPP_DONEG();
}
void ad_iceg_knock12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock12 ();
	QCPP_DONEG();
}
void ad_iceg_knock13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock13 ();
	QCPP_DONEG();
}
void ad_iceg_knock14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock14 ();
	QCPP_DONEG();
}
void ad_iceg_knock15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock15 ();
	QCPP_DONEG();
}
void ad_iceg_knock16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock16 ();
	QCPP_DONEG();
}
void ad_iceg_knock17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock17 ();
	QCPP_DONEG();
}
void ad_iceg_knock18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock18 ();
	QCPP_DONEG();
}
void ad_iceg_knock19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock19 ();
	QCPP_DONEG();
}
void ad_iceg_knock20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock20 ();
	QCPP_DONEG();
}
void ad_iceg_knock21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock21 ();
	QCPP_DONEG();
}
void ad_iceg_knock22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock22 ();
	QCPP_DONEG();
}
void ad_iceg_knock23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock23 ();
	QCPP_DONEG();
}
void ad_iceg_knock24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_knock24 ();
	QCPP_DONEG();
}
void ad_iceg_shardanimate ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_shardanimate ();
	QCPP_DONEG();
}
void ad_iceg_shardtrail ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_shardtrail ();
	QCPP_DONEG();
}
void ad_iceg_icestorm ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_icestorm (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_iceg_magtime ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magtime ();
	QCPP_DONEG();
}
void ad_iceg_magic1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic1 ();
	QCPP_DONEG();
}
void ad_iceg_magic2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic2 ();
	QCPP_DONEG();
}
void ad_iceg_magic3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic3 ();
	QCPP_DONEG();
}
void ad_iceg_magic4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic4 ();
	QCPP_DONEG();
}
void ad_iceg_magic5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic5 ();
	QCPP_DONEG();
}
void ad_iceg_magic6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic6 ();
	QCPP_DONEG();
}
void ad_iceg_magic7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic7 ();
	QCPP_DONEG();
}
void ad_iceg_magic8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic8 ();
	QCPP_DONEG();
}
void ad_iceg_magic9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic9 ();
	QCPP_DONEG();
}
void ad_iceg_magic10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic10 ();
	QCPP_DONEG();
}
void ad_iceg_magic11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic11 ();
	QCPP_DONEG();
}
void ad_iceg_magic12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic12 ();
	QCPP_DONEG();
}
void ad_iceg_magic13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic13 ();
	QCPP_DONEG();
}
void ad_iceg_magic14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic14 ();
	QCPP_DONEG();
}
void ad_iceg_magic15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic15 ();
	QCPP_DONEG();
}
void ad_iceg_magic16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic16 ();
	QCPP_DONEG();
}
void ad_iceg_magic17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic17 ();
	QCPP_DONEG();
}
void ad_iceg_magic18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic18 ();
	QCPP_DONEG();
}
void ad_iceg_magic19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic19 ();
	QCPP_DONEG();
}
void ad_iceg_magic20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic20 ();
	QCPP_DONEG();
}
void ad_iceg_magic21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic21 ();
	QCPP_DONEG();
}
void ad_iceg_magic22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic22 ();
	QCPP_DONEG();
}
void ad_iceg_magic23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic23 ();
	QCPP_DONEG();
}
void ad_iceg_magic24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_magic24 ();
	QCPP_DONEG();
}
void ad_iceg_ceilingrubble ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_ceilingrubble ();
	QCPP_DONEG();
}
void ad_iceg_footstomp ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_footstomp ();
	QCPP_DONEG();
}
void ad_iceg_stomp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp1 ();
	QCPP_DONEG();
}
void ad_iceg_stomp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp2 ();
	QCPP_DONEG();
}
void ad_iceg_stomp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp3 ();
	QCPP_DONEG();
}
void ad_iceg_stomp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp4 ();
	QCPP_DONEG();
}
void ad_iceg_stomp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp5 ();
	QCPP_DONEG();
}
void ad_iceg_stomp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp6 ();
	QCPP_DONEG();
}
void ad_iceg_stomp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp7 ();
	QCPP_DONEG();
}
void ad_iceg_stomp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp8 ();
	QCPP_DONEG();
}
void ad_iceg_stomp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp9 ();
	QCPP_DONEG();
}
void ad_iceg_stomp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp10 ();
	QCPP_DONEG();
}
void ad_iceg_stomp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp11 ();
	QCPP_DONEG();
}
void ad_iceg_stomp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp12 ();
	QCPP_DONEG();
}
void ad_iceg_stomp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp13 ();
	QCPP_DONEG();
}
void ad_iceg_stomp14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp14 ();
	QCPP_DONEG();
}
void ad_iceg_stomp15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp15 ();
	QCPP_DONEG();
}
void ad_iceg_stomp16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp16 ();
	QCPP_DONEG();
}
void ad_iceg_stomp17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp17 ();
	QCPP_DONEG();
}
void ad_iceg_stomp18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp18 ();
	QCPP_DONEG();
}
void ad_iceg_stomp19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp19 ();
	QCPP_DONEG();
}
void ad_iceg_stomp20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp20 ();
	QCPP_DONEG();
}
void ad_iceg_stomp21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp21 ();
	QCPP_DONEG();
}
void ad_iceg_stomp22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp22 ();
	QCPP_DONEG();
}
void ad_iceg_stomp23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp23 ();
	QCPP_DONEG();
}
void ad_iceg_stomp24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_stomp24 ();
	QCPP_DONEG();
}
void ad_iceg_aiturn ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_aiturn ();
	QCPP_DONEG();
}
void ad_iceg_waveface ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveface ();
	QCPP_DONEG();
}
void ad_iceg_waveb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb1 ();
	QCPP_DONEG();
}
void ad_iceg_waveb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb2 ();
	QCPP_DONEG();
}
void ad_iceg_waveb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb3 ();
	QCPP_DONEG();
}
void ad_iceg_waveb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb4 ();
	QCPP_DONEG();
}
void ad_iceg_waveb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb5 ();
	QCPP_DONEG();
}
void ad_iceg_waveb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb6 ();
	QCPP_DONEG();
}
void ad_iceg_waveb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb7 ();
	QCPP_DONEG();
}
void ad_iceg_waveb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb8 ();
	QCPP_DONEG();
}
void ad_iceg_waveb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb9 ();
	QCPP_DONEG();
}
void ad_iceg_waveb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb10 ();
	QCPP_DONEG();
}
void ad_iceg_waveb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb11 ();
	QCPP_DONEG();
}
void ad_iceg_waveb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb12 ();
	QCPP_DONEG();
}
void ad_iceg_waveb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb13 ();
	QCPP_DONEG();
}
void ad_iceg_waveb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb14 ();
	QCPP_DONEG();
}
void ad_iceg_waveb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb15 ();
	QCPP_DONEG();
}
void ad_iceg_waveb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb16 ();
	QCPP_DONEG();
}
void ad_iceg_waveb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb17 ();
	QCPP_DONEG();
}
void ad_iceg_waveb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb18 ();
	QCPP_DONEG();
}
void ad_iceg_waveb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb19 ();
	QCPP_DONEG();
}
void ad_iceg_waveb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb20 ();
	QCPP_DONEG();
}
void ad_iceg_waveb21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb21 ();
	QCPP_DONEG();
}
void ad_iceg_waveb22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb22 ();
	QCPP_DONEG();
}
void ad_iceg_waveb23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb23 ();
	QCPP_DONEG();
}
void ad_iceg_waveb24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveb24 ();
	QCPP_DONEG();
}
void ad_iceg_turnframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_turnframe ();
	QCPP_DONEG();
}
void ad_iceg_waveboundary ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_waveboundary ();
	QCPP_DONEG();
}
void ad_iceg_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_iceg_fadeout ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_fadeout ();
	QCPP_DONEG();
}
void ad_iceg_startfade ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_startfade ();
	QCPP_DONEG();
}
void ad_iceg_brk ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_brk (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_iceg_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death1 ();
	QCPP_DONEG();
}
void ad_iceg_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death2 ();
	QCPP_DONEG();
}
void ad_iceg_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death3 ();
	QCPP_DONEG();
}
void ad_iceg_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death4 ();
	QCPP_DONEG();
}
void ad_iceg_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death5 ();
	QCPP_DONEG();
}
void ad_iceg_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death6 ();
	QCPP_DONEG();
}
void ad_iceg_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death7 ();
	QCPP_DONEG();
}
void ad_iceg_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death8 ();
	QCPP_DONEG();
}
void ad_iceg_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death9 ();
	QCPP_DONEG();
}
void ad_iceg_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death10 ();
	QCPP_DONEG();
}
void ad_iceg_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death11 ();
	QCPP_DONEG();
}
void ad_iceg_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death12 ();
	QCPP_DONEG();
}
void ad_iceg_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death13 ();
	QCPP_DONEG();
}
void ad_iceg_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death14 ();
	QCPP_DONEG();
}
void ad_iceg_death15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death15 ();
	QCPP_DONEG();
}
void ad_iceg_death16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death16 ();
	QCPP_DONEG();
}
void ad_iceg_death17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death17 ();
	QCPP_DONEG();
}
void ad_iceg_death18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death18 ();
	QCPP_DONEG();
}
void ad_iceg_death19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death19 ();
	QCPP_DONEG();
}
void ad_iceg_death20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death20 ();
	QCPP_DONEG();
}
void ad_iceg_death21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death21 ();
	QCPP_DONEG();
}
void ad_iceg_death22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_death22 ();
	QCPP_DONEG();
}
void ad_iceg_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_die ();
	QCPP_DONEG();
}
void ad_iceg_birth ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_birth ();
	QCPP_DONEG();
}
void ad_iceg_wake1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake1 ();
	QCPP_DONEG();
}
void ad_iceg_wake2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake2 ();
	QCPP_DONEG();
}
void ad_iceg_wake3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake3 ();
	QCPP_DONEG();
}
void ad_iceg_wake4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake4 ();
	QCPP_DONEG();
}
void ad_iceg_wake5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake5 ();
	QCPP_DONEG();
}
void ad_iceg_wake6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake6 ();
	QCPP_DONEG();
}
void ad_iceg_wake7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake7 ();
	QCPP_DONEG();
}
void ad_iceg_wake8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake8 ();
	QCPP_DONEG();
}
void ad_iceg_wake9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake9 ();
	QCPP_DONEG();
}
void ad_iceg_wake10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake10 ();
	QCPP_DONEG();
}
void ad_iceg_wake11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake11 ();
	QCPP_DONEG();
}
void ad_iceg_wake12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake12 ();
	QCPP_DONEG();
}
void ad_iceg_wake13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake13 ();
	QCPP_DONEG();
}
void ad_iceg_wake14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake14 ();
	QCPP_DONEG();
}
void ad_iceg_wake15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake15 ();
	QCPP_DONEG();
}
void ad_iceg_wake16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_wake16 ();
	QCPP_DONEG();
}
void ad_iceg_tranB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB1 ();
	QCPP_DONEG();
}
void ad_iceg_tranB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB2 ();
	QCPP_DONEG();
}
void ad_iceg_tranB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB3 ();
	QCPP_DONEG();
}
void ad_iceg_tranB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB4 ();
	QCPP_DONEG();
}
void ad_iceg_tranB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB5 ();
	QCPP_DONEG();
}
void ad_iceg_tranB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB6 ();
	QCPP_DONEG();
}
void ad_iceg_tranB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB7 ();
	QCPP_DONEG();
}
void ad_iceg_tranB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB8 ();
	QCPP_DONEG();
}
void ad_iceg_tranB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB9 ();
	QCPP_DONEG();
}
void ad_iceg_tranB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB10 ();
	QCPP_DONEG();
}
void ad_iceg_tranB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB11 ();
	QCPP_DONEG();
}
void ad_iceg_tranB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB12 ();
	QCPP_DONEG();
}
void ad_iceg_tranB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_tranB13 ();
	QCPP_DONEG();
}
void ad_iceg_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_iceg_setup ();
	QCPP_DONEG();
}
void ad_monster_icegolem ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_icegolem ();
	QCPP_DONEG();
}
void ad_monster_icegolem_wavetrig ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_icegolem_wavetrig ();
	QCPP_DONEG();
}
} // namespace qct
