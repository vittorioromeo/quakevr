// ad_mon_bossnour.cpp -- the game code of QuakeC's ad/ad_mon_bossnour.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossnour.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossnour.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int enemy = 75;
constexpr int angles = 19;
constexpr int pos2 = 533;
constexpr int ad_pos3 = 3075;
constexpr int pos2_z = 535;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int t_width = 501;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_nour_WaveSetupHP = 19248;
constexpr int ad_nour_WaveCheck = 19249;
constexpr int ad_nour_CheckTether = 19250;
constexpr int ad_NourCheckAttack = 19251;
constexpr int ad_nour_stand1 = 19252;
constexpr int ad_nour_stand2 = 19253;
constexpr int ad_nour_stand3 = 19254;
constexpr int ad_nour_stand4 = 19255;
constexpr int ad_nour_stand5 = 19256;
constexpr int ad_nour_stand6 = 19257;
constexpr int ad_nour_stand7 = 19258;
constexpr int ad_nour_stand8 = 19259;
constexpr int ad_nour_stand9 = 19260;
constexpr int ad_nour_stand10 = 19261;
constexpr int ad_nour_stand11 = 19262;
constexpr int ad_nour_walk1 = 19263;
constexpr int ad_nour_walk2 = 19264;
constexpr int ad_nour_walk3 = 19265;
constexpr int ad_nour_walk4 = 19266;
constexpr int ad_nour_walk5 = 19267;
constexpr int ad_nour_walk6 = 19268;
constexpr int ad_nour_walk7 = 19269;
constexpr int ad_nour_walk8 = 19270;
constexpr int ad_nour_walk9 = 19271;
constexpr int ad_nour_walk10 = 19272;
constexpr int ad_nour_walk11 = 19273;
constexpr int ad_nour_slideframe = 19274;
constexpr int ad_nour_slide1 = 19275;
constexpr int ad_nour_runframe = 19276;
constexpr int ad_nour_run1 = 19277;
constexpr int ad_nour_create_attachment = 19278;
constexpr int ad_nour_finish_attachment = 19279;
constexpr int ad_nour_remove_attachment = 19280;
constexpr int ad_nour_spike = 19281;
constexpr int ad_nour_atta1 = 19282;
constexpr int ad_nour_atta2 = 19283;
constexpr int ad_nour_atta3 = 19284;
constexpr int ad_nour_atta4 = 19285;
constexpr int ad_nour_atta5 = 19286;
constexpr int ad_nour_atta6 = 19287;
constexpr int ad_nour_atta7 = 19288;
constexpr int ad_nour_atta8 = 19289;
constexpr int ad_nour_atta9 = 19290;
constexpr int ad_nour_atta10 = 19291;
constexpr int ad_nour_atta11 = 19292;
constexpr int ad_Fire_NourBomb = 19293;
constexpr int ad_Setup_NourBomb = 19294;
constexpr int ad_nour_attb1 = 19295;
constexpr int ad_nour_attb2 = 19296;
constexpr int ad_nour_attb3 = 19297;
constexpr int ad_nour_attb4 = 19298;
constexpr int ad_nour_attb5 = 19299;
constexpr int ad_nour_attb6 = 19300;
constexpr int ad_nour_attb7 = 19301;
constexpr int ad_nour_attb8 = 19302;
constexpr int ad_nour_attb9 = 19303;
constexpr int ad_nour_attb10 = 19304;
constexpr int ad_nour_attb11 = 19305;
constexpr int ad_nour_attb12 = 19306;
constexpr int ad_nour_attb13 = 19307;
constexpr int ad_nour_attb14 = 19308;
constexpr int ad_nour_attb15 = 19309;
constexpr int ad_nour_attb16 = 19310;
constexpr int ad_nour_attb17 = 19311;
constexpr int ad_Spawn_NourFog = 19312;
constexpr int ad_Fire_NourPlasma = 19313;
constexpr int ad_Spawn_NourMin = 19314;
constexpr int ad_Setup_NourMin = 19315;
constexpr int ad_nour_attc1 = 19316;
constexpr int ad_nour_attc2 = 19317;
constexpr int ad_nour_attc3 = 19318;
constexpr int ad_nour_attc4 = 19319;
constexpr int ad_nour_attc5 = 19320;
constexpr int ad_nour_attc6 = 19321;
constexpr int ad_nour_attc7 = 19322;
constexpr int ad_nour_attc8 = 19323;
constexpr int ad_nour_attc9 = 19324;
constexpr int ad_nour_attc10 = 19325;
constexpr int ad_nour_attc11 = 19326;
constexpr int ad_nour_attc12 = 19327;
constexpr int ad_nour_attc13 = 19328;
constexpr int ad_nour_attc14 = 19329;
constexpr int ad_nour_attc15 = 19330;
constexpr int ad_nour_attc16 = 19331;
constexpr int ad_nour_attc17 = 19332;
constexpr int ad_nour_attc18 = 19333;
constexpr int ad_nour_attc19 = 19334;
constexpr int ad_nour_attc20 = 19335;
constexpr int ad_nour_attc21 = 19336;
constexpr int ad_nour_attc22 = 19337;
constexpr int ad_nour_attc23 = 19338;
constexpr int ad_nour_paina1 = 19339;
constexpr int ad_nour_paina2 = 19340;
constexpr int ad_nour_paina3 = 19341;
constexpr int ad_nour_paina4 = 19342;
constexpr int ad_nour_paina5 = 19343;
constexpr int ad_nour_paina6 = 19344;
constexpr int ad_nour_painb1 = 19345;
constexpr int ad_nour_painb2 = 19346;
constexpr int ad_nour_painb3 = 19347;
constexpr int ad_nour_painb4 = 19348;
constexpr int ad_nour_painb5 = 19349;
constexpr int ad_nour_painb6 = 19350;
constexpr int ad_nour_painb7 = 19351;
constexpr int ad_nour_painb8 = 19352;
constexpr int ad_nour_painb9 = 19353;
constexpr int ad_nour_pain = 19354;
constexpr int ad_nour_explode = 19355;
constexpr int ad_nour_die1 = 19356;
constexpr int ad_nour_die2 = 19357;
constexpr int ad_nour_die3 = 19358;
constexpr int ad_nour_die4 = 19359;
constexpr int ad_nour_die5 = 19360;
constexpr int ad_nour_die6 = 19361;
constexpr int ad_nour_die7 = 19362;
constexpr int ad_nour_die8 = 19363;
constexpr int ad_nour_die9 = 19364;
constexpr int ad_nour_die = 19365;
constexpr int ad_nour_minionsetup = 19366;
constexpr int ad_nour_spawntether = 19367;
constexpr int ad_nour_readyframe = 19368;
constexpr int ad_nour_revealframe = 19369;
constexpr int ad_nour_awake = 19370;
constexpr int ad_monster_nour = 19371;
constexpr int ad_monster_vermis = 19372;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_bossnour.qc:97
void ad_nour_WaveSetupHP ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_WaveSetupHP, 4);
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

// ad/ad_mon_bossnour.qc:123
float ad_nour_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_WaveCheck, 3);
	const Ent self = game::self ();
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		// self.noise = "";
		self.set (&qfields::noise, game::Str (QSTR(53425, "")));
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case(self->ad_bosswave))
		{
		case 1:
			self.set (&qfields::noise, self->noise1);
			// else if(self.ad_bosswave == 2) self.noise = self.noise2;
			break;
		case 2:
			self.set (&qfields::noise, self->noise2);
			// else if(self.ad_bosswave == 3) self.noise = self.noise3;
			break;
		case 3:
			self.set (&qfields::noise, self->noise3);
			// else if(self.ad_bosswave == 4) self.noise = self.noise4;
			break;
		case 4:
			self.set (&qfields::noise, self->noise4);
			break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(self->noise.bits ()), G->self.ofs ());
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		// ad_nour_WaveSetupHP();
		qc::ad_nour_WaveSetupHP();
		// self.style = ad_NOUR_PHASE3; // Summon mode
		self.set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossnour.qc:149
float ad_nour_CheckTether ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_CheckTether, 3);
	const Ent self = game::self ();
	float ad_currentdist, t0;
	// if (!(self.spawnflags & ad_MON_NOUR_BOSS)) return ad_FALSE;
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		return 0.0f;
	}
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen(self->origin - E(self->ad_movelast)->origin);
	// if (ad_currentdist < self.ad_tetherrange) return ad_FALSE;
	if (ad_currentdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(ad_SUB_entEnemyTarget()) )
	t0 = qc::ad_infront(QI(self->ad_movelast.bits ()));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(qc::ad_SUB_entEnemyTarget())));
	}
	if (t0 && F(OFS_RETURN))
	{
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossnour.qc:171
void ad_NourCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NourCheckAttack, 4);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy.ad_classtype != ad_CT_ENEMYTARGET) {
	if (E(self->enemy)->ad_classtype != G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (ad_SUB_setupEnemyTarget(self.enemy, self.height, ad_MONAI_ABOVETIMER)) {
		t0 = QI(qc::ad_SUB_setupEnemyTarget(QI(self->enemy.bits ()), self->height, G->VR_ATT_DAGGER_) != 0.0f);
		if (t0)
		{
			// self.enemy = self.ad_enemytarget;
			t1 = QCPP_ADDRESS(G->self, fld::enemy, 613784);
			QCPP_STOREP(t1, self->ad_enemytarget);
		}
		// if (self.ad_enemydist < ad_MONAI_MELEENOUR) {
	}
	if (self->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > self->ad_attack_finished)
	{
		// if (self.ad_enemydist < ad_MONAI_CLOSENOUR || self.ad_attack_chance > random()) {
		t0 = QI(self->ad_enemydist < G->GH_HOLD_SPEED_);
		if (!t0)
		{
			t1 = QI(self->ad_attack_chance);
			t1 = QI(QF(t1) > qbi::random());
		}
		if (QF(t0) || QF(t1))
		{
			// self.ad_attack_speed = (4 - ad_skill) * 0.75;
			self.set (&qfields::ad_attack_speed, (4.0f - G->ad_skill) * 0.75f);
			// self.ad_attack_finished = time + self.ad_attack_speed + random();
			t0 = QI(G->time + self->ad_attack_speed);
			t0 = QI(QF(t0) + qbi::random());
			self.set (&qfields::ad_attack_finished, QF(t0));
			// self.ad_attack_state = ad_AS_MELEE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// self.ad_attack_speed = (4 - ad_skill) * 1;
		self.set (&qfields::ad_attack_speed, 4.0f - G->ad_skill);
		// self.ad_attack_finished = time + self.ad_attack_speed + random();
		t0 = QI(G->time + self->ad_attack_speed);
		t0 = QI(QF(t0) + qbi::random());
		self.set (&qfields::ad_attack_finished, QF(t0));
		// self.ad_attack_state = ad_AS_MISSILE;
		self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (ad_enemy_range >= ad_RANGE_MID || !ad_enemy_vis) {
	if ((G->ad_enemy_range >= G->VR_ATT_DAGGER_) || (!G->ad_enemy_vis))
	{
		// if (self.ad_attack_state != ad_AS_STRAIGHT) self.ad_attack_state = ad_AS_STRAIGHT;
		if (!(self->ad_attack_state != G->TRUE_)) goto s613840;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_SLIDING;
	self.set (&qfields::ad_attack_state, G->VR_ATT_DAGGER_);
	// };
s613840:
}

// ad/ad_mon_bossnour.qc:225
void ad_nour_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand1, 2);
	// void() ad_nour_stand1 =[ $idle1, ad_nour_stand2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_nour_stand2);
	QCPP_CALL(613842, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(613843, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:226
void ad_nour_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand2, 2);
	// void() ad_nour_stand2 =[ $idle2, ad_nour_stand3] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_nour_stand3);
	QCPP_CALL(613846, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:227
void ad_nour_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand3, 2);
	// void() ad_nour_stand3 =[ $idle3, ad_nour_stand4] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_nour_stand4);
	QCPP_CALL(613849, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:228
void ad_nour_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand4, 2);
	// void() ad_nour_stand4 =[ $idle4, ad_nour_stand5] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_nour_stand5);
	QCPP_CALL(613852, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:229
void ad_nour_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand5, 2);
	// void() ad_nour_stand5 =[ $idle5, ad_nour_stand6] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_nour_stand6);
	QCPP_CALL(613855, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:230
void ad_nour_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand6, 2);
	// void() ad_nour_stand6 =[ $idle6, ad_nour_stand7] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_nour_stand7);
	QCPP_CALL(613858, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:231
void ad_nour_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand7, 2);
	// void() ad_nour_stand7 =[ $idle7, ad_nour_stand8] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_nour_stand8);
	QCPP_CALL(613861, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:232
void ad_nour_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand8, 2);
	// void() ad_nour_stand8 =[ $idle8, ad_nour_stand9] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_nour_stand9);
	QCPP_CALL(613864, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:233
void ad_nour_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand9, 2);
	// void() ad_nour_stand9 =[ $idle9, ad_nour_stand10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_nour_stand10);
	QCPP_CALL(613867, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:234
void ad_nour_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand10, 2);
	// void() ad_nour_stand10 =[ $idle10, ad_nour_stand11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_nour_stand11);
	QCPP_CALL(613870, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:235
void ad_nour_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_stand11, 2);
	// void() ad_nour_stand11 =[ $idle11, ad_nour_stand1] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_nour_stand1);
	QCPP_CALL(613873, 0, qct::ad_ai_stand);
}

// ad/ad_mon_bossnour.qc:238
void ad_nour_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk1, 2);
	// void() ad_nour_walk1 =[ $idle1, ad_nour_walk2] {ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(0.0f, G->ad_nour_walk2);
	QCPP_CALL(613876, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613878, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:239
void ad_nour_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk2, 3);
	// void() ad_nour_walk2 =[ $idle2, ad_nour_walk3] {ad_ai_walk(8);};
	QCPP_STATE(1.0f, G->ad_nour_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613882, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:240
void ad_nour_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk3, 3);
	// void() ad_nour_walk3 =[ $idle3, ad_nour_walk4] {ad_ai_walk(8);};
	QCPP_STATE(2.0f, G->ad_nour_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613886, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:241
void ad_nour_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk4, 3);
	// void() ad_nour_walk4 =[ $idle4, ad_nour_walk5] {ad_ai_walk(8);};
	QCPP_STATE(3.0f, G->ad_nour_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613890, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:242
void ad_nour_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk5, 3);
	// void() ad_nour_walk5 =[ $idle5, ad_nour_walk6] {ad_ai_walk(8);};
	QCPP_STATE(4.0f, G->ad_nour_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613894, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:243
void ad_nour_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk6, 3);
	// void() ad_nour_walk6 =[ $idle6, ad_nour_walk7] {ad_ai_walk(8);};
	QCPP_STATE(5.0f, G->ad_nour_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613898, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:244
void ad_nour_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk7, 3);
	// void() ad_nour_walk7 =[ $idle7, ad_nour_walk8] {ad_ai_walk(8);};
	QCPP_STATE(6.0f, G->ad_nour_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613902, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:245
void ad_nour_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk8, 3);
	// void() ad_nour_walk8 =[ $idle8, ad_nour_walk9] {ad_ai_walk(8);};
	QCPP_STATE(7.0f, G->ad_nour_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613906, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:246
void ad_nour_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk9, 3);
	// void() ad_nour_walk9 =[ $idle9, ad_nour_walk10] {ad_ai_walk(8);};
	QCPP_STATE(8.0f, G->ad_nour_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613910, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:247
void ad_nour_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk10, 3);
	// void() ad_nour_walk10 =[ $idle10, ad_nour_walk11] {ad_ai_walk(8);};
	QCPP_STATE(9.0f, G->ad_nour_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613914, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:248
void ad_nour_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_walk11, 3);
	// void() ad_nour_walk11 =[ $idle11, ad_nour_walk1] {ad_ai_walk(8);};
	QCPP_STATE(10.0f, G->ad_nour_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(613918, 1, qct::ad_ai_walk);
}

// ad/ad_mon_bossnour.qc:252
void ad_nour_slideframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_slideframe, 4);
	float t0;
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.style != ad_NOUR_PHASE2) return;
		if (E(G->self)->style != G->VR_ATT_DAGGER_)
		{
			return;
		}
		// if (ad_nour_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_nour_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			return;
		}
		// if (self.health < 1) return;
	}
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 10) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 10.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_nour_slideframe;
	game::self ().set (&qfields::think, G->ad_nour_slideframe);
	// self.frame = $idle1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, E(G->self)->ad_walkframe);
	// self.ideal_yaw = vectoyaw(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	game::self ().set (&qfields::ideal_yaw, F(OFS_RETURN));
	// if (ad_nour_CheckTether()) ad_ai_run(0);
	t0 = qc::ad_nour_CheckTether() != 0.0f;
	if (QI(t0))
	{
		qc::ad_ai_run(0.0f);
		// };
		return;
	}
	// else ad_ai_run(8);
	qc::ad_ai_run(8.0f);
	// };
}

// ad/ad_mon_bossnour.qc:281
void ad_nour_slide1 ()
{
	const FnFrame frame (fnum::ad_nour_slide1, 3);
	// void() ad_nour_slide1 = {self.ad_walkframe = 0; ad_nour_slideframe();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_nour_slideframe();
}

// ad/ad_mon_bossnour.qc:287
void ad_nour_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_runframe, 4);
	float t0;
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.style != ad_NOUR_PHASE2) return;
		if (E(G->self)->style != G->VR_ATT_DAGGER_)
		{
			return;
		}
		// if (ad_nour_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_nour_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			return;
		}
		// if (self.health < 1) return;
	}
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E(G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 12) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 12.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_nour_runframe;
	game::self ().set (&qfields::think, G->ad_nour_runframe);
	// self.frame = $fly1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 11.0f + E(G->self)->ad_walkframe);
	// self.ideal_yaw = vectoyaw(ad_SUB_orgEnemyTarget() - self.origin);
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	QBUILTIN(qb::vectoyaw, QV(OFS_RETURN) - E(G->self)->origin);
	game::self ().set (&qfields::ideal_yaw, F(OFS_RETURN));
	// if (ad_nour_CheckTether()) ad_ai_run(0);
	t0 = qc::ad_nour_CheckTether() != 0.0f;
	if (QI(t0))
	{
		qc::ad_ai_run(0.0f);
		// };
		return;
	}
	// else ad_ai_run(16);
	qc::ad_ai_run(16.0f);
	// };
}

// ad/ad_mon_bossnour.qc:315
void ad_nour_run1 ()
{
	const FnFrame frame (fnum::ad_nour_run1, 3);
	// void() ad_nour_run1 = {self.ad_walkframe = 0; ad_nour_runframe();};
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	qc::ad_nour_runframe();
}

// ad/ad_mon_bossnour.qc:321
void ad_nour_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_create_attachment, 2);
	const Ent self = game::self ();
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
		// self.ad_attachment.owner = self;
		Ent (self->ad_attachment).set (&qfields::owner, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_NOUR2B;
		Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_NOUR2B));
		// self.ad_attachment.alpha = 0.85;
		Ent (self->ad_attachment).set (&qfields::alpha, 0.850000024f);
	}
	// };
}

// ad/ad_mon_bossnour.qc:334
void ad_nour_finish_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_finish_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		Ent (self->ad_attachment).set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_bossnour.qc:343
void ad_nour_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_remove_attachment, 2);
	const Ent self = game::self ();
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		Ent (self->ad_attachment).set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		Ent (self->ad_attachment).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_mon_bossnour.qc:355
void ad_nour_spike (glm::vec3 ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_spike, 2);
	const Ent self = game::self ();
	glm::vec3 ad_dtarget, ad_starget, ad_ftarget, ad_sorg, ad_forg, ad_dir, v0;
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_NOURSPIKE + (ad_skill * ad_SPEED_NOURSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_));
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_dtarget = ad_SUB_orgEnemyTarget() - self.origin;
	QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
	ad_dtarget = QV(OFS_RETURN) - self->origin;
	// ad_dtarget = vectoangles(ad_dtarget);
	ad_dtarget = QBUILTINV(qb::vectoangles, ad_dtarget);
	// makevectors (ad_dtarget);
	QBUILTIN(qb::makevectors, ad_dtarget);
	// ad_starget = self.origin + v_forward * 16 + v_up * ad_offset_z;
	v0 = self->origin + (G->v_forward * 16.0f);
	ad_starget = v0 + (G->v_up * ad_offset.z);
	// ad_ftarget = ad_SUB_orgEnemyTarget() + '0 0 16';
	ad_ftarget = qc::ad_SUB_orgEnemyTarget() + glm::vec3(0.0f, 0.0f, 16.0f);
	// ad_sorg = ad_starget + v_right * ad_offset_x;
	ad_sorg = ad_starget + (G->v_right * ad_offset.x);
	// ad_forg = ad_ftarget + v_right * ad_offset_x;
	ad_forg = ad_ftarget + (G->v_right * ad_offset.x);
	// ad_dir = normalize(ad_forg - ad_sorg);
	ad_dir = qbi::normalize(ad_forg - ad_sorg);
	// ad_launch_projectile (ad_sorg, ad_dir, ad_CT_PROJ_NOUR1, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_sorg, ad_dir, G->ad_CT_PROJ_NOUR1, self->ad_attack_speed);
	// ad_sorg = ad_starget - v_right * ad_offset_x;
	ad_sorg = ad_starget - (G->v_right * ad_offset.x);
	// ad_forg = ad_ftarget - v_right * ad_offset_x;
	ad_forg = ad_ftarget - (G->v_right * ad_offset.x);
	// ad_dir = normalize(ad_forg - ad_sorg);
	ad_dir = qbi::normalize(ad_forg - ad_sorg);
	// ad_launch_projectile (ad_sorg, ad_dir, ad_CT_PROJ_NOUR1, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_sorg, ad_dir, G->ad_CT_PROJ_NOUR1, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossnour.qc:387
void ad_nour_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta1, 2);
	const Ent self = game::self ();
	// void() ad_nour_atta1 =[ $shota1, ad_nour_atta2] {ad_ai_face();
	QCPP_STATE(48.0f, G->ad_nour_atta2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "nour/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(70310, "nour/attack1.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossnour.qc:391
void ad_nour_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta2, 2);
	// void() ad_nour_atta2 =[ $shota2, ad_nour_atta3] {ad_ai_face();};
	QCPP_STATE(49.0f, G->ad_nour_atta3);
	QCPP_CALL(614143, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:392
void ad_nour_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta3, 2);
	// void() ad_nour_atta3 =[ $shota3, ad_nour_atta4] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_nour_atta4);
	QCPP_CALL(614146, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:393
void ad_nour_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta4, 3);
	// void() ad_nour_atta4 =[ $shota4, ad_nour_atta5] {ad_nour_spike('24,0,16');};
	QCPP_STATE(51.0f, G->ad_nour_atta5);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	QCPP_CALL(614150, 1, qct::ad_nour_spike);
}

// ad/ad_mon_bossnour.qc:394
void ad_nour_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta5, 3);
	// void() ad_nour_atta5 =[ $shota5, ad_nour_atta6] {ad_nour_spike('20 0 8');};
	QCPP_STATE(52.0f, G->ad_nour_atta6);
	QSETV(OFS_PARM0, glm::vec3(20.0f, 0.0f, 8.0f));
	QCPP_CALL(614154, 1, qct::ad_nour_spike);
}

// ad/ad_mon_bossnour.qc:395
void ad_nour_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta6, 3);
	// void() ad_nour_atta6 =[ $shota6, ad_nour_atta7] {ad_nour_spike('16 0 0');};
	QCPP_STATE(53.0f, G->ad_nour_atta7);
	QSETV(OFS_PARM0, glm::vec3(16.0f, 0.0f, 0.0f));
	QCPP_CALL(614158, 1, qct::ad_nour_spike);
}

// ad/ad_mon_bossnour.qc:396
void ad_nour_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta7, 3);
	// void() ad_nour_atta7 =[ $shota7, ad_nour_atta8] {ad_nour_spike('12 0 -8');};
	QCPP_STATE(54.0f, G->ad_nour_atta8);
	QSETV(OFS_PARM0, glm::vec3(12.0f, 0.0f, -8.0f));
	QCPP_CALL(614162, 1, qct::ad_nour_spike);
}

// ad/ad_mon_bossnour.qc:397
void ad_nour_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta8, 3);
	// void() ad_nour_atta8 =[ $shota8, ad_nour_atta9] {ad_nour_spike('8 0 -16');};
	QCPP_STATE(55.0f, G->ad_nour_atta9);
	QSETV(OFS_PARM0, glm::vec3(8.0f, 0.0f, -16.0f));
	QCPP_CALL(614166, 1, qct::ad_nour_spike);
}

// ad/ad_mon_bossnour.qc:398
void ad_nour_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta9, 2);
	// void() ad_nour_atta9 =[ $shota9, ad_nour_atta10] {};
	QCPP_STATE(56.0f, G->ad_nour_atta10);
}

// ad/ad_mon_bossnour.qc:399
void ad_nour_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta10, 2);
	// void() ad_nour_atta10 =[ $shota10, ad_nour_atta11] {};
	QCPP_STATE(57.0f, G->ad_nour_atta11);
}

// ad/ad_mon_bossnour.qc:400
void ad_nour_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_atta11, 2);
	// void() ad_nour_atta11 =[ $shota11, ad_nour_run1] {};
	QCPP_STATE(58.0f, G->ad_nour_run1);
}

// ad/ad_mon_bossnour.qc:406
void ad_Fire_NourBomb (glm::vec3 ad_bombofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_NourBomb, 1);
	const Ent self = game::self ();
	glm::vec3 ad_org, ad_torg, ad_ang, ad_dir, ad_avel, v0;
	// ad_nour_finish_attachment();
	qc::ad_nour_finish_attachment();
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "nour/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(70310, "nour/attack1.wav"), 1.0f, G->TRUE_);
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_bombofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_bombofs);
	// ad_torg = ad_SUB_orgEnemyTarget();
	ad_torg = qc::ad_SUB_orgEnemyTarget();
	// self.ad_attack_speed = ad_SPEED_NOURBOMB;
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, ad_org, ad_torg, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, ad_org, ad_torg, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, ad_torg - ad_org);
	// ad_ang_x = -self.ad_attack_elev;
	ad_ang.x = 0.0f - self->ad_attack_elev;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = v_forward * self.ad_attack_speed;
	ad_dir = G->v_forward * self->ad_attack_speed;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_NOUR2);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_NOUR2);
	// };
}

// ad/ad_mon_bossnour.qc:436
void ad_Setup_NourBomb (glm::vec3 ad_bombofs, float ad_bombframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_NourBomb, 3);
	const Ent self = game::self ();
	float t0;
	int t1, t2;
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_nour_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_nour_create_attachment();
	}
	// if (ad_bombframe == 0) {
	if (ad_bombframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = 0;
		Ent (self->ad_attachment).set (&qfields::skin, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "nour/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70317, "nour/attack2.wav"), 1.0f, G->TRUE_);
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_bombofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_bombofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.angles_x = random()*360;
	t0 = self->ad_attachment.bits ();
	t1 = QI(qbi::random() * 360.0f);
	QSETF(QI(t0), fld::angles, 614285, QF(t1));
	// self.ad_attachment.frame = ad_bombframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_bombframe);
	// ad_particle_explode(self.ad_attachment.origin, 10+random()*10, 0.5+random(), ad_PARTICLE_BURST_YELLOW, 0);
	t0 = self->ad_attachment.bits ();
	t1 = QI(qbi::random() * 10.0f);
	t1 = QI(10.0f + QF(t1));
	t2 = QI(0.5f + qbi::random());
	qc::ad_particle_explode(E(QI(t0))->origin, QF(t1), QF(t2), G->TRUE_, 0.0f);
	// };
}

// ad/ad_mon_bossnour.qc:471
void ad_nour_attb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb1, 2);
	const Ent self = game::self ();
	// void() ad_nour_attb1 =[ $shotb1, ad_nour_attb2] {ad_ai_face();
	QCPP_STATE(59.0f, G->ad_nour_attb2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1.5;
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// };
}

// ad/ad_mon_bossnour.qc:474
void ad_nour_attb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb2, 2);
	// void() ad_nour_attb2 =[ $shotb2, ad_nour_attb3] {ad_ai_face();};
	QCPP_STATE(60.0f, G->ad_nour_attb3);
	QCPP_CALL(614310, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:475
void ad_nour_attb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb3, 2);
	// void() ad_nour_attb3 =[ $shotb3, ad_nour_attb4] {ad_ai_face();};
	QCPP_STATE(61.0f, G->ad_nour_attb4);
	QCPP_CALL(614313, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:476
void ad_nour_attb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb4, 2);
	// void() ad_nour_attb4 =[ $shotb4, ad_nour_attb5] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_nour_attb5);
	QCPP_CALL(614316, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:477
void ad_nour_attb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb5, 4);
	// void() ad_nour_attb5 =[ $shotb5, ad_nour_attb6] {ad_Setup_NourBomb('24 0 0',0);};
	QCPP_STATE(63.0f, G->ad_nour_attb6);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(614321, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:478
void ad_nour_attb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb6, 4);
	// void() ad_nour_attb6 =[ $shotb6, ad_nour_attb7] {ad_Setup_NourBomb('24 0 -2',1);};
	QCPP_STATE(64.0f, G->ad_nour_attb7);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -2.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(614326, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:479
void ad_nour_attb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb7, 4);
	// void() ad_nour_attb7 =[ $shotb7, ad_nour_attb8] {ad_Setup_NourBomb('24 0 -4',2);};
	QCPP_STATE(65.0f, G->ad_nour_attb8);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -4.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(614331, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:480
void ad_nour_attb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb8, 4);
	// void() ad_nour_attb8 =[ $shotb8, ad_nour_attb9] {ad_Setup_NourBomb('24 0 -8',3);};
	QCPP_STATE(66.0f, G->ad_nour_attb9);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -8.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(614336, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:481
void ad_nour_attb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb9, 4);
	// void() ad_nour_attb9 =[ $shotb9, ad_nour_attb10] {ad_Setup_NourBomb('24 0 -12',4);};
	QCPP_STATE(67.0f, G->ad_nour_attb10);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(614341, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:482
void ad_nour_attb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb10, 4);
	// void() ad_nour_attb10 =[ $shotb10, ad_nour_attb11] {ad_Setup_NourBomb('24 0 -16',5);};
	QCPP_STATE(68.0f, G->ad_nour_attb11);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -16.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(614346, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:483
void ad_nour_attb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb11, 4);
	// void() ad_nour_attb11 =[ $shotb11, ad_nour_attb12] {ad_Setup_NourBomb('24 0 -12',6);};
	QCPP_STATE(69.0f, G->ad_nour_attb12);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(614351, 2, qct::ad_Setup_NourBomb);
}

// ad/ad_mon_bossnour.qc:484
void ad_nour_attb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb12, 3);
	// void() ad_nour_attb12 =[ $shotb12, ad_nour_attb13] {ad_Fire_NourBomb('24 0 -12');};
	QCPP_STATE(70.0f, G->ad_nour_attb13);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	QCPP_CALL(614355, 1, qct::ad_Fire_NourBomb);
}

// ad/ad_mon_bossnour.qc:485
void ad_nour_attb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb13, 2);
	// void() ad_nour_attb13 =[ $shotb13, ad_nour_attb14] {};
	QCPP_STATE(71.0f, G->ad_nour_attb14);
}

// ad/ad_mon_bossnour.qc:486
void ad_nour_attb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb14, 2);
	// void() ad_nour_attb14 =[ $shotb14, ad_nour_attb15] {};
	QCPP_STATE(72.0f, G->ad_nour_attb15);
}

// ad/ad_mon_bossnour.qc:487
void ad_nour_attb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb15, 2);
	// void() ad_nour_attb15 =[ $shotb15, ad_nour_attb16] {};
	QCPP_STATE(73.0f, G->ad_nour_attb16);
}

// ad/ad_mon_bossnour.qc:488
void ad_nour_attb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb16, 2);
	// void() ad_nour_attb16 =[ $shotb16, ad_nour_attb17] {ad_ai_face();};
	QCPP_STATE(74.0f, G->ad_nour_attb17);
	QCPP_CALL(614364, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:489
void ad_nour_attb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attb17, 2);
	// void() ad_nour_attb17 =[ $shotb17, ad_nour_run1] {ad_ai_face();};
	QCPP_STATE(75.0f, G->ad_nour_run1);
	QCPP_CALL(614367, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:495
void ad_Spawn_NourFog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spawn_NourFog, 1);
	const Ent self = game::self ();
	float t0;
	// self.lip = random() * 5;
	t0 = qbi::random() * 5.0f;
	self.set (&qfields::lip, t0);
	// if (self.lip < 1) self.noise = "misc/r_tele1.wav";
	if (self->lip < 1.0f)
	{
		self.set (&qfields::noise, game::Str (QSTR(56854, "misc/r_tele1.wav")));
		// else if (self.lip < 2) self.noise = "misc/r_tele2.wav";
	}
	else if (self->lip < 2.0f)
	{
		self.set (&qfields::noise, game::Str (QSTR(56855, "misc/r_tele2.wav")));
		// else if (self.lip < 3) self.noise = "misc/r_tele3.wav";
	}
	else if (self->lip < 3.0f)
	{
		self.set (&qfields::noise, game::Str (QSTR(56856, "misc/r_tele3.wav")));
		// else if (self.lip < 4) self.noise = "misc/r_tele4.wav";
	}
	else if (self->lip < 4.0f)
	{
		self.set (&qfields::noise, game::Str (QSTR(53948, "misc/r_tele4.wav")));
		// else self.noise = "misc/r_tele5.wav";
	}
	else
	{
		self.set (&qfields::noise, game::Str (QSTR(56857, "misc/r_tele5.wav")));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, self->origin.z);
	// };
}

// ad/ad_mon_bossnour.qc:517
void ad_Fire_NourPlasma (glm::vec3 ad_minofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_NourPlasma, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_minofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_minofs);
	// self.pos2 = ad_vecrand(0,50,ad_TRUE);
	QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
	self.set (&qfields::pos2, QV(OFS_RETURN));
	// self.ad_pos3 = normalize(self.pos2);
	QSETV(OFS_RETURN, qbi::normalize(self->pos2));
	self.set (&qfields::ad_pos3, QV(OFS_RETURN));
	// ad_launch_plasma(ad_org, self.ad_pos3, ad_CT_SUMMONLIGHT, ad_SPEED_REFLECTION);
	qc::ad_launch_plasma(ad_org, self->ad_pos3, G->ad_CT_SUMMONLIGHT, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_bossnour.qc:529
void ad_Spawn_NourMin (glm::vec3 ad_minofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spawn_NourMin, 1);
	const Ent self = game::self ();
	float t0, t2;
	int t1;
	glm::vec3 v0;
	// ad_nour_finish_attachment();
	qc::ad_nour_finish_attachment();
	// ad_Fire_NourPlasma(ad_minofs);
	qc::ad_Fire_NourPlasma(ad_minofs);
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		frame.loop (3);
		if (!(self->lip > 0.0f)) break;
		// self.ad_bossminchain.think = ad_Spawn_NourFog;
		Ent (self->ad_bossminchain).set (&qfields::think, G->ad_Spawn_NourFog);
		// self.ad_bossminchain.nextthink = time + 0.01 + random()*0.3;
		t0 = self->ad_bossminchain.bits ();
		t1 = QI(G->time + 0.00999999978f);
		t2 = qbi::random() * 0.300000012f;
		t1 = QI(QF(t1) + t2);
		Ent (QI(t0)).set (&qfields::nextthink, QF(t1));
		// self.pos1 = self.ad_bossminchain.origin;
		v0 = E(self->ad_bossminchain)->origin;
		self.set (&qfields::pos1, v0);
		// self.aflag = ad_find_minionspace(self.pos1);
		F(OFS_RETURN) = qc::ad_find_minionspace(self->pos1);
		self.set (&qfields::aflag, F(OFS_RETURN));
		// if (self.aflag == ad_TRUE) {
		if (self->aflag == G->TRUE_)
		{
			// if (random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// ad_minion_wizard(self.pos1, self.enemy, ad_MON_WIZARD_ABOVE);
				qc::ad_minion_wizard(self->pos1, QI(self->enemy.bits ()), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// else ad_minion_wizard(self.pos1, self.enemy, 0);
			}
			else
			{
				qc::ad_minion_wizard(self->pos1, QI(self->enemy.bits ()), 0.0f);
				// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
			}
		}
		self.set (&qfields::ad_bossminchain, E(self->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// };
}

// ad/ad_mon_bossnour.qc:558
void ad_Setup_NourMin (glm::vec3 ad_minofs, float ad_minframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_NourMin, 2);
	const Ent self = game::self ();
	int t3, t4;
	glm::vec3 ad_org, v0;
	// if (!self.ad_attachment) ad_nour_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_nour_create_attachment();
	}
	// if (ad_minframe == 0) {
	if (ad_minframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = 1;
		Ent (self->ad_attachment).set (&qfields::skin, 1.0f);
		// sound (self, ad_CHAN_WEAPON, "nour/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70317, "nour/attack2.wav"), 1.0f, G->TRUE_);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_minofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_minofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.angles_x = random()*360;
	t3 = self->ad_attachment.ofs ();
	t4 = QI(qbi::random() * 360.0f);
	QSETF(t3, fld::angles, 614545, QF(t4));
	// self.ad_attachment.frame = ad_minframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_minframe);
	// ad_particle_implode(ad_org, 20+random()*20, 75, 75, ad_PARTICLE_BURST_BLUE);
	t3 = QI(qbi::random() * 20.0f);
	qc::ad_particle_implode(ad_org, 20.0f + QF(t3), 75.0f, 75.0f, G->FL_CLIENT_);
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		frame.loop (3);
		if (!(self->lip > 0.0f)) break;
		// self.pos1 = self.ad_bossminchain.origin - ad_org;
		v0 = E(self->ad_bossminchain)->origin - ad_org;
		self.set (&qfields::pos1, v0);
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		self.set (&qfields::pos2, QV(OFS_RETURN));
		// self.ad_pos3 = normalize(self.pos1 + self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(self->pos1 + self->pos2));
		self.set (&qfields::ad_pos3, QV(OFS_RETURN));
		// traceline(ad_org, ad_org + self.ad_pos3 * 600, ad_FALSE, self);
		QBUILTIN(qb::traceline, ad_org, ad_org + (self->ad_pos3 * 600.0f), G->cVR_OffHand, G->self);
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (ad_MSG_BROADCAST, self.ad_bossminchain); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, QI(self->ad_bossminchain.bits ()));
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
		qc::WriteCoord(G->cVR_OffHand, ad_org.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
		qc::WriteCoord(G->cVR_OffHand, ad_org.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
		qc::WriteCoord(G->cVR_OffHand, ad_org.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
		// if (random() < 0.5) {
		t3 = QI(qbi::random() < 0.5f);
		if (t3)
		{
			// if (random() < 0.5) sound (self.ad_bossminchain, ad_CHAN_BODY, "nour/elec_arch1.wav", 1, ad_ATTN_NORM);
			t3 = QI(qbi::random() < 0.5f);
			if (t3)
			{
				qc::sound(QI(self->ad_bossminchain.bits ()), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70330, "nour/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self.ad_bossminchain, ad_CHAN_BODY, "nour/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(QI(self->ad_bossminchain.bits ()), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70331, "nour/elec_arch2.wav"), 1.0f, G->TRUE_);
				// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
			}
		}
		self.set (&qfields::ad_bossminchain, E(self->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// ad_Fire_NourPlasma(ad_minofs);
	qc::ad_Fire_NourPlasma(ad_minofs);
	// };
}

// ad/ad_mon_bossnour.qc:624
void ad_nour_attc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc1, 2);
	const Ent self = game::self ();
	// void() ad_nour_attc1 =[ $shotc1, ad_nour_attc2] {ad_ai_face();
	QCPP_STATE(76.0f, G->ad_nour_attc2);
	qc::ad_ai_face();
	// if (!(self.spawnflags & ad_MON_NOUR_BOSS)) { self.think = self.ad_th_run; return; }
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		self.set (&qfields::think, self->ad_th_run);
		return;
	}
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self.ofs (), G->TRUE_);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	self.set (&qfields::ad_attack_state, G->TRUE_);
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// while (self.lip > 0) {
	for (;;)
	{
		frame.loop (3);
		if (!(self->lip > 0.0f)) break;
		// self.cnt = 4; // Try 4 times, no infinite loops
		self.set (&qfields::cnt, 4.0f);
		// while (self.cnt > 0) {
		for (;;)
		{
			frame.loop (3);
			if (!(self->cnt > 0.0f)) break;
			// self.pos2 = ad_vecrand(self.ad_bossminbase, self.ad_bossminrnd, ad_TRUE);
			QSETV(OFS_RETURN, qc::ad_vecrand(self->ad_bossminbase, self->ad_bossminrnd, G->TRUE_));
			self.set (&qfields::pos2, QV(OFS_RETURN));
			// if (self.pos2_z < self.maxs_z) self.pos2_z = self.maxs_z;
			if (self->pos2.z < self->maxs.z)
			{
				QSETF(G->self, fld::pos2_z, 614687, self->maxs.z);
			}
			// self.pos1 = self.origin + self.pos2;
			self.set (&qfields::pos1, self->origin + self->pos2);
			// self.aflag = ad_find_minionspace(self.pos1);
			F(OFS_RETURN) = qc::ad_find_minionspace(self->pos1);
			self.set (&qfields::aflag, F(OFS_RETURN));
			// self.cnt = self.cnt - 1;
			self.set (&qfields::cnt, self->cnt - 1.0f);
			// if (self.aflag == ad_TRUE) self.cnt = -10;
			if (!(self->aflag == G->TRUE_)) continue;
			self.set (&qfields::cnt, -10.0f);
		}
		// }
		// if (self.cnt == -10) self.ad_bossminchain.origin = self.pos1;
		if (self->cnt == -10.0f)
		{
			Ent (self->ad_bossminchain).set (&qfields::origin, self->pos1);
			// else self.ad_bossminchain.origin = self.origin;
		}
		else
		{
			Ent (self->ad_bossminchain).set (&qfields::origin, self->origin);
			// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
		}
		self.set (&qfields::ad_bossminchain, E(self->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// };
}

// ad/ad_mon_bossnour.qc:657
void ad_nour_attc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc2, 2);
	// void() ad_nour_attc2 =[ $shotc2, ad_nour_attc3] {ad_ai_face();};
	QCPP_STATE(77.0f, G->ad_nour_attc3);
	QCPP_CALL(614731, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:658
void ad_nour_attc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc3, 2);
	// void() ad_nour_attc3 =[ $shotc3, ad_nour_attc4] {ad_ai_face();};
	QCPP_STATE(78.0f, G->ad_nour_attc4);
	QCPP_CALL(614734, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:659
void ad_nour_attc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc4, 4);
	// void() ad_nour_attc4 =[ $shotc4, ad_nour_attc5] {ad_Setup_NourMin('24 0 -24',0);};
	QCPP_STATE(79.0f, G->ad_nour_attc5);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -24.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(614739, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:660
void ad_nour_attc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc5, 4);
	// void() ad_nour_attc5 =[ $shotc5, ad_nour_attc6] {ad_Setup_NourMin('24 0 -24',1);};
	QCPP_STATE(80.0f, G->ad_nour_attc6);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -24.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(614744, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:661
void ad_nour_attc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc6, 4);
	// void() ad_nour_attc6 =[ $shotc6, ad_nour_attc7] {ad_Setup_NourMin('24 0 -22',2);};
	QCPP_STATE(81.0f, G->ad_nour_attc7);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -22.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(614749, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:662
void ad_nour_attc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc7, 4);
	// void() ad_nour_attc7 =[ $shotc7, ad_nour_attc8] {ad_Setup_NourMin('24 0 -20',3);};
	QCPP_STATE(82.0f, G->ad_nour_attc8);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -20.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(614754, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:663
void ad_nour_attc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc8, 4);
	// void() ad_nour_attc8 =[ $shotc8, ad_nour_attc9] {ad_Setup_NourMin('24 0 -16',4);};
	QCPP_STATE(83.0f, G->ad_nour_attc9);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -16.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(614759, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:664
void ad_nour_attc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc9, 4);
	// void() ad_nour_attc9 =[ $shotc9, ad_nour_attc10] {ad_Setup_NourMin('24 0 -16',5);};
	QCPP_STATE(84.0f, G->ad_nour_attc10);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -16.0f));
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(614764, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:665
void ad_nour_attc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc10, 4);
	// void() ad_nour_attc10 =[ $shotc10, ad_nour_attc11] {ad_Setup_NourMin('24 0 -12',6);};
	QCPP_STATE(85.0f, G->ad_nour_attc11);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -12.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(614769, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:666
void ad_nour_attc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc11, 4);
	// void() ad_nour_attc11 =[ $shotc11, ad_nour_attc12] {ad_Setup_NourMin('24 0 -8',6);};
	QCPP_STATE(86.0f, G->ad_nour_attc12);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -8.0f));
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(614774, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:667
void ad_nour_attc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc12, 4);
	// void() ad_nour_attc12 =[ $shotc12, ad_nour_attc13] {ad_Setup_NourMin('24 0 -4',7);};
	QCPP_STATE(87.0f, G->ad_nour_attc13);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -4.0f));
	F(OFS_PARM1) = 7.0f;
	QCPP_CALL(614779, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:668
void ad_nour_attc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc13, 4);
	// void() ad_nour_attc13 =[ $shotc13, ad_nour_attc14] {ad_Setup_NourMin('24 0 -2',7);};
	QCPP_STATE(88.0f, G->ad_nour_attc14);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, -2.0f));
	F(OFS_PARM1) = 7.0f;
	QCPP_CALL(614784, 2, qct::ad_Setup_NourMin);
}

// ad/ad_mon_bossnour.qc:669
void ad_nour_attc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc14, 3);
	// void() ad_nour_attc14 =[ $shotc14, ad_nour_attc15] {ad_Spawn_NourMin('24 0 0');};
	QCPP_STATE(89.0f, G->ad_nour_attc15);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	QCPP_CALL(614788, 1, qct::ad_Spawn_NourMin);
}

// ad/ad_mon_bossnour.qc:670
void ad_nour_attc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc15, 3);
	// void() ad_nour_attc15 =[ $shotc15, ad_nour_attc16] {ad_Fire_NourPlasma('24 0 0');};
	QCPP_STATE(90.0f, G->ad_nour_attc16);
	QSETV(OFS_PARM0, glm::vec3(24.0f, 0.0f, 0.0f));
	QCPP_CALL(614792, 1, qct::ad_Fire_NourPlasma);
}

// ad/ad_mon_bossnour.qc:671
void ad_nour_attc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc16, 2);
	// void() ad_nour_attc16 =[ $shotc16, ad_nour_attc17] {};
	QCPP_STATE(91.0f, G->ad_nour_attc17);
}

// ad/ad_mon_bossnour.qc:672
void ad_nour_attc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc17, 2);
	// void() ad_nour_attc17 =[ $shotc17, ad_nour_attc18] {};
	QCPP_STATE(92.0f, G->ad_nour_attc18);
}

// ad/ad_mon_bossnour.qc:673
void ad_nour_attc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc18, 2);
	// void() ad_nour_attc18 =[ $shotc18, ad_nour_attc19] {};
	QCPP_STATE(93.0f, G->ad_nour_attc19);
}

// ad/ad_mon_bossnour.qc:674
void ad_nour_attc19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc19, 2);
	// void() ad_nour_attc19 =[ $shotc19, ad_nour_attc20] {};
	QCPP_STATE(94.0f, G->ad_nour_attc20);
}

// ad/ad_mon_bossnour.qc:675
void ad_nour_attc20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc20, 2);
	// void() ad_nour_attc20 =[ $shotc20, ad_nour_attc21] {};
	QCPP_STATE(95.0f, G->ad_nour_attc21);
}

// ad/ad_mon_bossnour.qc:676
void ad_nour_attc21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc21, 2);
	// void() ad_nour_attc21 =[ $shotc21, ad_nour_attc22] {};
	QCPP_STATE(96.0f, G->ad_nour_attc22);
}

// ad/ad_mon_bossnour.qc:677
void ad_nour_attc22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc22, 2);
	// void() ad_nour_attc22 =[ $shotc22, ad_nour_attc23] {ad_ai_face();};
	QCPP_STATE(97.0f, G->ad_nour_attc23);
	QCPP_CALL(614807, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossnour.qc:678
void ad_nour_attc23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_attc23, 2);
	const Ent self = game::self ();
	// void() ad_nour_attc23 =[ $shotc23, ad_nour_run1] {ad_ai_face();
	QCPP_STATE(98.0f, G->ad_nour_run1);
	qc::ad_ai_face();
	// ad_Resist_ChangeType(self, ad_FALSE);
	qc::ad_Resist_ChangeType(G->self.ofs (), G->cVR_OffHand);
	// self.style = ad_NOUR_PHASE2; // Fight mode
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_bossnour.qc:687
void ad_nour_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_paina1, 2);
	// void() ad_nour_paina1 = [ $paina1, ad_nour_paina2 ] {};
	QCPP_STATE(24.0f, G->ad_nour_paina2);
}

// ad/ad_mon_bossnour.qc:688
void ad_nour_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_paina2, 2);
	// void() ad_nour_paina2 = [ $paina2, ad_nour_paina3 ] {};
	QCPP_STATE(25.0f, G->ad_nour_paina3);
}

// ad/ad_mon_bossnour.qc:689
void ad_nour_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_paina3, 2);
	// void() ad_nour_paina3 = [ $paina3, ad_nour_paina4 ] {};
	QCPP_STATE(26.0f, G->ad_nour_paina4);
}

// ad/ad_mon_bossnour.qc:690
void ad_nour_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_paina4, 2);
	// void() ad_nour_paina4 = [ $paina4, ad_nour_paina5 ] {};
	QCPP_STATE(27.0f, G->ad_nour_paina5);
}

// ad/ad_mon_bossnour.qc:691
void ad_nour_paina5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_paina5, 2);
	// void() ad_nour_paina5 = [ $paina5, ad_nour_paina6 ] {};
	QCPP_STATE(28.0f, G->ad_nour_paina6);
}

// ad/ad_mon_bossnour.qc:692
void ad_nour_paina6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_paina6, 2);
	// void() ad_nour_paina6 = [ $paina6, ad_nour_run1 ] {};
	QCPP_STATE(29.0f, G->ad_nour_run1);
}

// ad/ad_mon_bossnour.qc:695
void ad_nour_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb1, 2);
	// void() ad_nour_painb1 = [ $painb1, ad_nour_painb2 ] {};
	QCPP_STATE(30.0f, G->ad_nour_painb2);
}

// ad/ad_mon_bossnour.qc:696
void ad_nour_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb2, 2);
	// void() ad_nour_painb2 = [ $painb2, ad_nour_painb3 ] {};
	QCPP_STATE(31.0f, G->ad_nour_painb3);
}

// ad/ad_mon_bossnour.qc:697
void ad_nour_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb3, 2);
	// void() ad_nour_painb3 = [ $painb3, ad_nour_painb4 ] {};
	QCPP_STATE(32.0f, G->ad_nour_painb4);
}

// ad/ad_mon_bossnour.qc:698
void ad_nour_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb4, 2);
	// void() ad_nour_painb4 = [ $painb4, ad_nour_painb5 ] {};
	QCPP_STATE(33.0f, G->ad_nour_painb5);
}

// ad/ad_mon_bossnour.qc:699
void ad_nour_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb5, 2);
	// void() ad_nour_painb5 = [ $painb5, ad_nour_painb6 ] {};
	QCPP_STATE(34.0f, G->ad_nour_painb6);
}

// ad/ad_mon_bossnour.qc:700
void ad_nour_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb6, 2);
	// void() ad_nour_painb6 = [ $painb6, ad_nour_painb7 ] {};
	QCPP_STATE(35.0f, G->ad_nour_painb7);
}

// ad/ad_mon_bossnour.qc:701
void ad_nour_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb7, 2);
	// void() ad_nour_painb7 = [ $painb7, ad_nour_painb8 ] {};
	QCPP_STATE(36.0f, G->ad_nour_painb8);
}

// ad/ad_mon_bossnour.qc:702
void ad_nour_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb8, 2);
	// void() ad_nour_painb8 = [ $painb8, ad_nour_painb9 ] {};
	QCPP_STATE(37.0f, G->ad_nour_painb9);
}

// ad/ad_mon_bossnour.qc:703
void ad_nour_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_painb9, 2);
	// void() ad_nour_painb9 = [ $painb9, ad_nour_run1 ] {};
	QCPP_STATE(38.0f, G->ad_nour_run1);
}

// ad/ad_mon_bossnour.qc:707
void ad_nour_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_pain, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_nour_finish_attachment();
	qc::ad_nour_finish_attachment();
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (ad_nour_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F(OFS_RETURN) = qc::ad_nour_WaveCheck();
		if (F(OFS_RETURN) == G->TRUE_)
		{
			QCALLD(E(G->self)->ad_th_summon);
			return;
		}
		// ad_monster_pain_check(ad_attacker, ad_damage);
	}
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.8) ad_nour_paina1 ();  // Short recoil right
			t0 = qbi::random() < 0.800000012f;
			if (QI(t0))
			{
				qc::ad_nour_paina1();
				// };
				return;
			}
			// ad_nour_painb1 ();      // Long recoil left
			qc::ad_nour_painb1();
			// self.ad_pain_finished = time + 2;  // long animation
			game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_bossnour.qc:737
void ad_nour_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_explode, 3);
	int t0;
	// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
	if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(E(G->self)->ad_message2.bits ()), G->self.ofs ());
	}
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self.ofs ());
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// WriteByte (ad_MSG_BROADCAST, 35);
	qc::WriteByte(G->cVR_OffHand, 35.0f);
	// WriteByte (ad_MSG_BROADCAST, 8);
	qc::WriteByte(G->cVR_OffHand, 8.0f);
	// if (self.ad_death_dmg > 0)
	if (E(G->self)->ad_death_dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self.ofs (), G->self.ofs (), E(G->self)->ad_death_dmg, G->world.ofs (), G->FL_CLIENT_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_PLASMA_BIG, self.origin, "nour/explode_death.wav");
	qc::ad_SpawnExplosion(G->IID_HORN_OF_CONJURING_, E(G->self)->origin, QSTR(70341, "nour/explode_death.wav"));
	// self.max_health = ad_MON_GIBEXPLOSION;
	game::self ().set (&qfields::max_health, G->CONTENT_SLIME_);
	// ad_ThrowGib(11, 2); // Left Arm
	qc::ad_ThrowGib(11.0f, 2.0f);
	// ad_ThrowGib(12, 2); // Right Arm
	qc::ad_ThrowGib(12.0f, 2.0f);
	// ad_ThrowGib(13, 1); // Tail
	qc::ad_ThrowGib(13.0f, 1.0f);
	// ad_ThrowGib(4, 10 + rint(random()*3));
	t0 = QI(10.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(4.0f, QF(t0));
	// ad_ThrowGib(5, 10 + rint(random()*3));
	t0 = QI(10.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(5.0f, QF(t0));
	// };
}

// ad/ad_mon_bossnour.qc:769
void ad_nour_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die1, 2);
	// void() ad_nour_die1 = [ $death1, ad_nour_die2 ] {};
	QCPP_STATE(39.0f, G->ad_nour_die2);
}

// ad/ad_mon_bossnour.qc:770
void ad_nour_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die2, 2);
	// void() ad_nour_die2 = [ $death2, ad_nour_die3 ] {};
	QCPP_STATE(40.0f, G->ad_nour_die3);
}

// ad/ad_mon_bossnour.qc:771
void ad_nour_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die3, 4);
	const Ent self = game::self ();
	// void() ad_nour_die3 = [ $death3, ad_nour_die4 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(41.0f, G->ad_nour_die4);
	self.set (&qfields::solid, 0.0f);
}

// ad/ad_mon_bossnour.qc:772
void ad_nour_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die4, 2);
	// void() ad_nour_die4 = [ $death4, ad_nour_die5 ] {};
	QCPP_STATE(42.0f, G->ad_nour_die5);
}

// ad/ad_mon_bossnour.qc:773
void ad_nour_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die5, 2);
	// void() ad_nour_die5 = [ $death5, ad_nour_die6 ] {};
	QCPP_STATE(43.0f, G->ad_nour_die6);
}

// ad/ad_mon_bossnour.qc:774
void ad_nour_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die6, 2);
	// void() ad_nour_die6 = [ $death6, ad_nour_die7 ] {};
	QCPP_STATE(44.0f, G->ad_nour_die7);
}

// ad/ad_mon_bossnour.qc:775
void ad_nour_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die7, 2);
	// void() ad_nour_die7 = [ $death7, ad_nour_die8 ] {};
	QCPP_STATE(45.0f, G->ad_nour_die8);
}

// ad/ad_mon_bossnour.qc:776
void ad_nour_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die8, 4);
	const Ent self = game::self ();
	// void() ad_nour_die8 = [ $death8, ad_nour_die9 ] {self.lip = 0;};
	QCPP_STATE(46.0f, G->ad_nour_die9);
	self.set (&qfields::lip, 0.0f);
}

// ad/ad_mon_bossnour.qc:777
void ad_nour_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die9, 2);
	float t0;
	// void() ad_nour_die9 = [ $death9, ad_nour_die9 ] {
	QCPP_STATE(47.0f, G->ad_nour_die9);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// ad_particle_implode(self.origin, 20+random()*20, 100, 100, ad_PARTICLE_BURST_BLUE);
		t0 = qbi::random() * 20.0f;
		qc::ad_particle_implode(E(G->self)->origin, 20.0f + t0, 100.0f, 100.0f, G->FL_CLIENT_);
		// else {
		// ad_SpawnProjectileSmoke(self.origin, 150, 100, 300);
	}
	else
	{
		qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 150.0f, 100.0f, 300.0f);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_BLUE);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(E(G->self)->origin, 10.0f + t0, 16.0f, G->FL_CLIENT_);
		// if (random() < 0.5) {
	}
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.pos1 = self.origin - '0 0 16';
		game::self ().set (&qfields::pos1, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f));
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		QSETV3(G->self, fld::pos2, 615013, QV(OFS_RETURN));
		// self.pos2_z = 25 + random()*25; // Always up!
		t0 = qbi::random() * 25.0f;
		QSETF(G->self, fld::pos2_z, 615018, 25.0f + t0);
		// self.ad_pos3 = normalize(self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->pos2));
		QSETV3(G->self, fld::ad_pos3, 615022, QV(OFS_RETURN));
		// traceline(self.pos1, self.pos1 + self.ad_pos3 * 600, ad_FALSE, self);
		QBUILTIN(qb::traceline, E(G->self)->pos1, E(G->self)->pos1 + (E(G->self)->ad_pos3 * 600.0f), G->cVR_OffHand, G->self);
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord(G->cVR_OffHand, G->trace_endpos.z);
		// if (random() < 0.5) {
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// if (random() < 0.5) sound (self, ad_CHAN_BODY, "nour/elec_arch1.wav", 1, ad_ATTN_NORM);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70330, "nour/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, "nour/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70331, "nour/elec_arch2.wav"), 1.0f, G->TRUE_);
				// if (random() < 0.2) ad_Fire_NourPlasma('0 0 -16');
			}
		}
	}
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		qc::ad_Fire_NourPlasma(glm::vec3(0.0f, 0.0f, -16.0f));
	}
	// self.lip = self.lip + 1;
	game::self ().set (&qfields::lip, E(G->self)->lip + 1.0f);
	// if (self.lip == 26) sound (self, ad_CHAN_AUTO, "nour/implode_death.wav", 1, ad_ATTN_NONE);
	if (E(G->self)->lip == 26.0f)
	{
		qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(70342, "nour/implode_death.wav"), 1.0f, G->cVR_OffHand);
	}
	// if (self.lip == 40) ad_nour_explode();
	if (E(G->self)->lip == 40.0f)
	{
		qc::ad_nour_explode();
	}
	// };
}

// ad/ad_mon_bossnour.qc:823
void ad_nour_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_die, 2);
	const Ent self = game::self ();
	int t0;
	// dprint("[NOUR] Dying State ("); dprint(ftos(self.style));
	QBUILTIN(qb::dprint, QSTR(70343, "[NOUR] Dying State ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->style));
	// dprint(") HP ("); dprint(ftos(self.health));
	QBUILTIN(qb::dprint, QSTR(67610, ") HP ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->health));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// self.deadflag = ad_DEAD_DEAD; // Nour bites the dust
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// ad_nour_finish_attachment(); // Remove any attachments
	qc::ad_nour_finish_attachment();
	// ad_nour_remove_attachment();
	qc::ad_nour_remove_attachment();
	// sound (self, ad_CHAN_VOICE, "nour/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(70344, "nour/death.wav"), 1.0f, G->TRUE_);
	// self.velocity_x = -200 + 400*random();
	t0 = QI(400.0f * qbi::random());
	QSETF(G->self, fld::velocity_x, 615134, -200.0f + QF(t0));
	// self.velocity_y = -200 + 400*random();
	t0 = QI(400.0f * qbi::random());
	QSETF(G->self, fld::velocity_y, 615139, -200.0f + QF(t0));
	// self.velocity_z = 100 + 100*random();
	t0 = QI(100.0f * qbi::random());
	QSETF(G->self, fld::velocity_z, 615144, 100.0f + QF(t0));
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF(t0));
	// ad_nour_die1 ();
	qc::ad_nour_die1();
	// };
}

// ad/ad_mon_bossnour.qc:846
float ad_nour_minionsetup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_minionsetup, 5);
	const Ent self = game::self ();
	int ad_min_prev, ad_min_first;
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// ad_min_prev = ad_min_first = world;
	ad_min_first = G->world.ofs ();
	ad_min_prev = G->world.ofs ();
	// while(self.lip > 0) {
	for (;;)
	{
		frame.loop (3);
		if (!(self->lip > 0.0f)) break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (QBUILTINI(qb::spawn));
		// ad_newmis.origin = self.origin;
		Ent (G->ad_newmis).set (&qfields::origin, self->origin);
		// ad_newmis.owner = self;
		Ent (G->ad_newmis).set (&qfields::owner, G->self);
		// if (!ad_min_first) ad_min_first = ad_newmis;
		if (!ad_min_first)
		{
			ad_min_first = G->ad_newmis.ofs ();
		}
		// if (!ad_min_prev) ad_min_prev = ad_newmis;
		if (!ad_min_prev)
		{
			ad_min_prev = G->ad_newmis.ofs ();
			// else {
			// ad_min_prev.ad_entchain = ad_newmis;
		}
		else
		{
			Ent (ad_min_prev).set (&qfields::ad_entchain, G->ad_newmis);
			// ad_min_prev = ad_newmis;
			ad_min_prev = G->ad_newmis.ofs ();
			// self.lip = self.lip - 1;
		}
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// if (ad_min_first) {
	if (ad_min_first)
	{
		// ad_newmis.ad_entchain = ad_min_first;
		Ent (G->ad_newmis).set (&qfields::ad_entchain, Ent (ad_min_first));
		// self.ad_bossminchain = ad_min_first;
		self.set (&qfields::ad_bossminchain, Ent (ad_min_first));
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossnour.qc:881
void ad_nour_spawntether ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_spawntether, 1);
	const Ent self = game::self ();
	// self.ad_movelast = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::ad_movelast, Ent (I(OFS_RETURN)));
	// self.ad_movelast.owner = self;
	Ent (self->ad_movelast).set (&qfields::owner, G->self);
	// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
	Ent (self->ad_movelast).set (&qfields::ad_classtype, G->ad_CT_TETHERENT);
	// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_movelast).set (&qfields::movetype, 0.0f);
	// self.ad_movelast.solid = ad_SOLID_NOT;
	Ent (self->ad_movelast).set (&qfields::solid, 0.0f);
	// self.ad_movelast.origin = self.origin;
	Ent (self->ad_movelast).set (&qfields::origin, self->origin);
	// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, self->ad_movelast.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
}

// ad/ad_mon_bossnour.qc:896
void ad_nour_readyframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_readyframe, 13);
	// self.ad_walkframe = 0;    // Reset just in case
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.height = ad_MONAI_ABOVEDIST; // Enemytarget distance above
	game::self ().set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	// self.movetype = ad_MOVETYPE_STEP; // back to regular movement
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_AIM; // Can take damage
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.style = ad_NOUR_PHASE2;  // Time to fight!
	game::self ().set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self,ad_FALSE); // restore resistance
	qc::ad_Resist_ChangeType(G->self.ofs (), G->cVR_OffHand);
	// if (self.enemy) self.ad_th_run(); // Hunt the player
	if (E(G->self)->enemy)
	{
		QCALLD(E(G->self)->ad_th_run);
		// };
		return;
	}
	// else self.ad_th_stand();   // Wait for the player
	QCALLD(E(G->self)->ad_th_stand);
	// };
}

// ad/ad_mon_bossnour.qc:909
void ad_nour_revealframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_revealframe, 3);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.ad_walkframe == 3)
	if (E(G->self)->ad_walkframe == 3.0f)
	{
		// sound (self, ad_CHAN_BODY, "nour/reveal.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70345, "nour/reveal.wav"), 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 23)
	}
	else if (E(G->self)->ad_walkframe == 23.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_idle_sound.bits ()), 1.0f, G->TRUE_);
	}
	// if (self.ad_movetarget2 != world) {
	if (E(G->self)->ad_movetarget2 != G->world)
	{
		// self.movedir = self.ad_movetarget2.origin - self.origin;
		v0 = E(E(G->self)->ad_movetarget2)->origin - E(G->self)->origin;
		game::self ().set (&qfields::movedir, v0);
		// self.t_length = vlen(self.movedir);
		F(OFS_RETURN) = qbi::vlen(E(G->self)->movedir);
		game::self ().set (&qfields::t_length, F(OFS_RETURN));
		// self.lip = (self.ad_pausetime - time) / 3.6;
		game::self ().set (&qfields::lip, (E(G->self)->ad_pausetime - G->time) / 3.5999999f);
		// self.t_width = 1 + (self.lip/2);
		t1 = QCPP_ADDRESS(G->self, fld::t_width, 615274);
		QCPP_STOREP(t1, QI(1.0f + (E(G->self)->lip / 2.0f)));
		// if (self.lip < 0.1 || self.t_length < 2) {
		t0 = E(G->self)->lip < 0.100000001f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->t_length < 2.0f);
		}
		if (t0 || QF(t1))
		{
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity_x, 615283, glm::vec3(0.0f, 0.0f, 0.0f));
			// else self.velocity = self.movedir * self.t_width;
		}
		else
		{
			v0 = E(G->self)->movedir * E(G->self)->t_width;
			QSETV3(G->self, fld::velocity_x, 615289, v0);
			// if (self.enemy) ad_ai_face();
		}
	}
	if (E(G->self)->enemy)
	{
		qc::ad_ai_face();
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_walkframe > 35) ad_nour_readyframe();
	if (E(G->self)->ad_walkframe > 35.0f)
	{
		qc::ad_nour_readyframe();
		// };
		return;
	}
	// self.think = ad_nour_revealframe;
	game::self ().set (&qfields::think, G->ad_nour_revealframe);
	// self.frame = $reveal1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 117.0f + E(G->self)->ad_walkframe);
	// };
}

// ad/ad_mon_bossnour.qc:951
void ad_nour_awake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nour_awake, 3);
	float t0;
	// if (!(self.spawnflags & ad_MON_NOUR_BOSS)) return;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		return;
	}
	// self.use = ad_SUB_Null;   // No more triggers
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_NOUR_PHASE1;  // Bursting intro sequence
	game::self ().set (&qfields::style, G->TRUE_);
	// self.flags = ad_FL_MONSTER | ad_FL_FLY; // Reset flag (no user settings)
	game::self ().set (&qfields::flags, 33.0f);
	// self.frame = $idle1; self.skin = self.ad_exactskin;
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, E(G->self)->ad_exactskin);
	// ad_monster_bbox();     // Setup bounding box
	qc::ad_monster_bbox();
	// self.ad_noinfighting = ad_TRUE;  // No infighting
	game::self ().set (&qfields::ad_noinfighting, G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO; // Still immune to damage
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.yaw_speed = 20;   // Average Speed
	game::self ().set (&qfields::yaw_speed, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity_x, 615335, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_walkframe = 0;    // reset for animation
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// self.ad_attack_summon = ad_skill + 1; // Total amount of minions
	game::self ().set (&qfields::ad_attack_summon, G->ad_skill + 1.0f);
	// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_MONAI_MAXNOUR;
	if (E(G->self)->ad_tetherrange < 32.0f)
	{
		game::self ().set (&qfields::ad_tetherrange, G->ad_MONAI_MAXNOUR);
	}
	// if (self.ad_bossminbase <= 64) self.ad_bossminbase = ad_MONAI_BOSS_SUMDIST;
	if (E(G->self)->ad_bossminbase <= 64.0f)
	{
		game::self ().set (&qfields::ad_bossminbase, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_bossminrnd <= 64) self.ad_bossminrnd = ad_MONAI_BOSS_SUMRND;
	if (E(G->self)->ad_bossminrnd <= 64.0f)
	{
		game::self ().set (&qfields::ad_bossminrnd, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_attack_summon > 3) self.ad_attack_summon = 3;
	if (E(G->self)->ad_attack_summon > 3.0f)
	{
		game::self ().set (&qfields::ad_attack_summon, 3.0f);
	}
	// if (ad_nour_minionsetup()) {
	t0 = qc::ad_nour_minionsetup() != 0.0f;
	if (QI(t0))
	{
		// dprint("\b[NOUR]\b Cannot create minion chain!\n");
		QBUILTIN(qb::dprint, QSTR(70346, "...... Cannot create minion chain!\n"));
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f), G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// if (self.ad_tethertarget == "") {
	if (QCPP_SEQ(E(G->self)->ad_tethertarget, QSTR(53425, "")))
	{
		// dprint("\b[NOUR]\b Generated tetherpoint!\n");
		QBUILTIN(qb::dprint, QSTR(70347, "...... Generated tetherpoint!\n"));
		// ad_nour_spawntether();
		qc::ad_nour_spawntether();
		// else self.ad_movelast = find(world,targetname,self.ad_tethertarget);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->ad_tethertarget.bits ());
		game::self ().set (&qfields::ad_movelast, Ent (I(OFS_RETURN)));
		// if (!self.ad_movelast) {
	}
	if (!E(G->self)->ad_movelast)
	{
		// dprint("\b[NOUR]\b Tether target not found!\n");
		QBUILTIN(qb::dprint, QSTR(70348, "...... Tether target not found!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// ad_spawn_marker(self.ad_movelast.origin+'0 0 8', ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(E(G->self)->ad_movelast)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_message2 == "") {
	if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(53425, "")))
	{
		// self.ad_movetarget2 = world;
		game::self ().set (&qfields::ad_movetarget2, G->world);
		// self.ad_walkframe = 35;
		game::self ().set (&qfields::ad_walkframe, 35.0f);
		// self.enemy = self.goalentity = self.ad_movetarget = world;
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::enemy, G->world);
		// if (self.ad_nospawndamage == 0)
		if (E(G->self)->ad_nospawndamage == 0.0f)
		{
			// ad_spawn_tdeath(self.origin, self);
			qc::ad_spawn_tdeath(E(G->self)->origin, G->self.ofs ());
		}
		// if (!(self.spawnflags & ad_MON_SPAWN_NOGFX))
		if (!QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)))
		{
			// ad_spawn_tfog(self.origin);
			qc::ad_spawn_tfog(E(G->self)->origin);
		}
		// else {
		// self.ad_movetarget2 = find(world,targetname,self.ad_message2);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->ad_message2.bits ());
		game::self ().set (&qfields::ad_movetarget2, Ent (I(OFS_RETURN)));
		// if (!self.ad_movetarget2) {
		if (!E(G->self)->ad_movetarget2)
		{
			// dprint("\b[NOUR]\b Missing spawn destination!\n");
			QBUILTIN(qb::dprint, QSTR(70349, "...... Missing spawn destination!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self.ofs ());
			// return;
			return;
		}
		// if (ad_activator.flags & ad_FL_CLIENT) {
		if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.goalentity = self.enemy = ad_activator; }
			game::self ().set (&qfields::enemy, G->ad_activator);
			game::self ().set (&qfields::goalentity, G->ad_activator);
			// else self.enemy = world;
		}
		else
		{
			game::self ().set (&qfields::enemy, G->world);
			// self.solid = ad_SOLID_SLIDEBOX;
		}
	}
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_FLY;    // Alway fly
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.ad_delaymonstercount) {
	if (E(G->self)->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		game::self ().set (&qfields::ad_delaymonstercount, 0.0f);
		game::self ().set (&qfields::ad_nomonstercount, 0.0f);
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save(G->self.ofs ());
	// ad_Resist_ChangeType(self,ad_TRUE); // resist everything
	qc::ad_Resist_ChangeType(G->self.ofs (), G->TRUE_);
	// self.deadflag = ad_DEAD_NO;
	game::self ().set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;
	game::self ().set (&qfields::ad_liquidcheck, 0.0f);
	game::self ().set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0;
	game::self ().set (&qfields::ad_dmgtimeframe, 0.0f);
	game::self ().set (&qfields::ad_dmgcombined, 0.0f);
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 4;
	if (E(G->self)->ad_bosswave < 1.0f)
	{
		game::self ().set (&qfields::ad_bosswavetotal, 4.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		game::self ().set (&qfields::ad_bosswavetotal, E(G->self)->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	game::self ().set (&qfields::ad_bosswave, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (E(G->self)->ad_bosswaveqty < 1.0f)
	{
		game::self ().set (&qfields::ad_bosswaveqty, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = E(G->self)->ad_bosswavetotal * E(G->self)->ad_bosswaveqty;
	game::self ().set (&qfields::max_health, t0);
	// ad_nour_WaveSetupHP();
	qc::ad_nour_WaveSetupHP();
	// self.ad_pain_finished = time + 3;  // Make pain go away
	game::self ().set (&qfields::ad_pain_finished, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	game::self ().set (&qfields::ad_attack_finished, G->time + 2.0f);
	// if (self.message != "") {
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.message, self);
		qc::ad_trigger_strs(QI(E(G->self)->message.bits ()), G->self.ofs ());
		// self.message = "";
		game::self ().set (&qfields::message, game::Str (QSTR(53425, "")));
	}
	// self.ad_message2 = self.target;
	game::self ().set (&qfields::ad_message2, E(G->self)->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	game::self ().set (&qfields::ad_deathtarget, game::Str (QSTR(53425, "")));
	game::self ().set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
	game::self ().set (&qfields::target, game::Str (QSTR(53425, "")));
	// self.ad_pausetime = time + 3.6;
	game::self ().set (&qfields::ad_pausetime, G->time + 3.5999999f);
	// ad_nour_revealframe();
	qc::ad_nour_revealframe();
	// };
}

// ad/ad_mon_bossnour.qc:1090
void ad_monster_nour ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_nour, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bossnour.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(70350, "progs/mon_bossnour.mdl")));
	// self.ad_headmdl = "progs/h_wizard.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(53717, "progs/h_wizard.mdl")));
	// self.ad_gib1mdl = "progs/gib_wzarm1.mdl"; // Left arm/stump
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(68852, "progs/gib_wzarm1.mdl")));
	// self.ad_gib2mdl = "progs/gib_wzarm2.mdl"; // Right arm/stump
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(68853, "progs/gib_wzarm2.mdl")));
	// self.ad_gib3mdl = "progs/gib_wztail.mdl"; // Tail section
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(68854, "progs/gib_wztail.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_WIZ); // Originally progs/w_spike.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_WIZ);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// precache_model (ad_MODEL_PROJ_NOUR1); // Spit
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR1);
	// precache_model (ad_MODEL_PROJ_NOUR2B); // Growing ball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR2B);
	// precache_model (ad_MODEL_PROJ_NOUR2P); // Warping projectile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR2P);
	// precache_model (ad_MODEL_PROJ_NOUR2S); // Explosive pieces
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_NOUR2S);
	// precache_model (ad_SBURST_POISON);  // Poison Burst
	QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
	// self.ad_idle_sound = "nour/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(70351, "nour/idle1.wav")));
	// self.ad_pain_sound = "nour/pain.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(70352, "nour/pain.wav")));
	// self.ad_sight_sound = "nour/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(70353, "nour/sight.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound ("nour/reveal.wav");
	QBUILTIN(qb::precache_sound, QSTR(70345, "nour/reveal.wav"));
	// precache_sound ("nour/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70344, "nour/death.wav"));
	// precache_sound ("nour/explode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70341, "nour/explode_death.wav"));
	// precache_sound ("nour/elec_arch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70330, "nour/elec_arch1.wav"));
	// precache_sound ("nour/elec_arch2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70331, "nour/elec_arch2.wav"));
	// precache_sound ("nour/implode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70342, "nour/implode_death.wav"));
	// precache_sound ("nour/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70310, "nour/attack1.wav"));
	// precache_sound ("nour/attack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70317, "nour/attack2.wav"));
	// precache_sound ("nour/explode2.wav");
	QBUILTIN(qb::precache_sound, QSTR(67661, "nour/explode2.wav"));
	// precache_sound ("nour/bounce.wav");
	QBUILTIN(qb::precache_sound, QSTR(67665, "nour/bounce.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bboxtype = ad_BBOX_WIDE;  // Wraith Body
	self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	// if (self.health < 1) self.health = 1200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 1200.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;   // Strong Wizard level
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 8;
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 8.0f);
	}
	// self.ad_steptype = ad_FS_FLYING;  // No foot sound
	self.set (&qfields::ad_steptype, G->MOVETYPE_BOUNCE_);
	// self.ad_blockudeath = ad_TRUE;  // No player gib sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_NOUR;
	if (self->ad_death_dmg < 1.0f)
	{
		self.set (&qfields::ad_death_dmg, G->MG3_BASE_HEALTH_);
	}
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.style = ad_NOUR_PHASE0;  // No waves setup
	self.set (&qfields::style, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_deathstring = " was picked apart by the Scragmother\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(70354, " was picked apart by the Scragmother\n")));
	// if (self.ad_attack_chance <= 0) self.ad_attack_chance = 0;
	if (self->ad_attack_chance <= 0.0f)
	{
		self.set (&qfields::ad_attack_chance, 0.0f);
	}
	// if (self.ad_attack_chance >= 1) self.ad_attack_chance = 1;
	if (self->ad_attack_chance >= 1.0f)
	{
		self.set (&qfields::ad_attack_chance, 1.0f);
	}
	// if (self.classname == "monster_vermis") {
	if (QCPP_SEQ(self->classname, QSTR(57129, "monster_vermis")))
	{
		// self.ad_resist_shells = self.ad_resist_nails = 0;
		self.set (&qfields::ad_resist_nails, 0.0f);
		self.set (&qfields::ad_resist_shells, 0.0f);
		// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
		self.set (&qfields::ad_resist_rockets, 0.5f);
		self.set (&qfields::ad_resist_cells, 0.0f);
		// else {
		// if (self.spawnflags & ad_MON_NOUR_BOSS) self.ad_resist_cells = 1;
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			self.set (&qfields::ad_resist_cells, 1.0f);
			// else self.ad_resist_cells = 0.75;
		}
		else
		{
			self.set (&qfields::ad_resist_cells, 0.75f);
			// self.ad_resist_shells = self.ad_resist_nails = 0;
		}
		self.set (&qfields::ad_resist_nails, 0.0f);
		self.set (&qfields::ad_resist_shells, 0.0f);
		// self.ad_resist_rockets = 0;
		self.set (&qfields::ad_resist_rockets, 0.0f);
		// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
		self.set (&qfields::ad_reflectlightning, G->TRUE_);
		// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
		self.set (&qfields::ad_reflectplasma, G->TRUE_);
		// self.ad_th_checkattack = ad_NourCheckAttack;
	}
	self.set (&qfields::ad_th_checkattack, G->ad_NourCheckAttack);
	// self.ad_th_stand = ad_nour_stand1;
	self.set (&qfields::ad_th_stand, G->ad_nour_stand1);
	// self.ad_th_walk = ad_nour_walk1;
	self.set (&qfields::ad_th_walk, G->ad_nour_walk1);
	// self.ad_th_run = ad_nour_run1;
	self.set (&qfields::ad_th_run, G->ad_nour_run1);
	// self.ad_th_slide = ad_nour_slide1;
	self.set (&qfields::ad_th_slide, G->ad_nour_slide1);
	// self.ad_th_melee = ad_nour_atta1;
	self.set (&qfields::ad_th_melee, G->ad_nour_atta1);
	// self.ad_th_missile = ad_nour_attb1;
	self.set (&qfields::ad_th_missile, G->ad_nour_attb1);
	// self.ad_th_summon = ad_nour_attc1;
	self.set (&qfields::ad_th_summon, G->ad_nour_attc1);
	// self.ad_th_pain = ad_nour_pain;
	self.set (&qfields::ad_th_pain, G->ad_nour_pain);
	// self.ad_th_die = ad_nour_die;
	self.set (&qfields::ad_th_die, G->ad_nour_die);
	// self.ad_classtype = ad_CT_MONNOUR;
	self.set (&qfields::ad_classtype, G->ad_CT_MONNOUR);
	// self.ad_classgroup = ad_CG_WIZARD;
	self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_NOUR_BOSS) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.health = self.max_health = ad_MEGADEATH;
		self.set (&qfields::max_health, G->ad_MEGADEATH);
		self.set (&qfields::health, G->ad_MEGADEATH);
		// self.ad_pain_finished = ad_LARGE_TIMER;
		self.set (&qfields::ad_pain_finished, G->ad_LARGE_TIMER);
		// self.takedamage = ad_DAMAGE_NO; // Immune to damage
		self.set (&qfields::takedamage, 0.0f);
		// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
		self.set (&qfields::flags, G->FL_MONSTER_);
		// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
		self.set (&qfields::ad_bossflag, G->TRUE_);
		// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
		self.set (&qfields::ad_reflectaxe, G->TRUE_);
		// ad_setup_passivestate_boss(self);
		qc::ad_setup_passivestate_boss(G->self.ofs ());
		// if (self.targetname == "") {
		if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
		{
			// dprint("\b[NOUR]\b Missing targetname name!\n");
			QBUILTIN(qb::dprint, QSTR(70355, "...... Missing targetname name!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
			// return;
			return;
		}
		// if (self.ad_tethertarget == "") {
		if (QCPP_SEQ(self->ad_tethertarget, QSTR(53425, "")))
		{
			// dprint("\b[NOUR]\b Missing tether target!\n");
			QBUILTIN(qb::dprint, QSTR(70356, "...... Missing tether target!\n"));
		}
		// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0) {
		if (self->ad_nomonstercount > 0.0f || self->ad_delaymonstercount > 0.0f)
		{
			// if (world.ad_no_moncountdevmsg <= 0) {
			if (E(G->world)->ad_no_moncountdevmsg <= 0.0f)
			{
				// dprint("\b[NOUR]\b ("); dprint(self.targetname);
				QBUILTIN(qb::dprint, QSTR(70357, "...... ("));
				QBUILTIN(qb::dprint, self->targetname.bits ());
				// dprint(") - no monster count\n");
				QBUILTIN(qb::dprint, QSTR(68090, ") - no monster count\n"));
			}
			// else total_monsters = total_monsters + 1;
		}
		else
		{
			G->total_monsters = G->total_monsters + 1.0f;
			// self.frame = 0; self.ad_exactskin = self.skin;
		}
		self.set (&qfields::frame, 0.0f);
		self.set (&qfields::ad_exactskin, self->skin);
		// ad_monster_devmarker(self);
		qc::ad_monster_devmarker(G->self.ofs ());
		// self.use = ad_nour_awake;
		self.set (&qfields::use, G->ad_nour_awake);
		// };
		return;
	}
	// else ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_bossnour.qc:1237
void ad_monster_vermis ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_vermis, 17);
	const Ent self = game::self ();
	// self.spawnflags = self.spawnflags | ad_MON_NOUR_BOSS;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
	// self.message = ""; self.ad_message2 = "";
	self.set (&qfields::message, game::Str (QSTR(53425, "")));
	self.set (&qfields::ad_message2, game::Str (QSTR(53425, "")));
	// self.ad_bosswave = 3; self.ad_bosswaveqty = 1000;
	self.set (&qfields::ad_bosswave, 3.0f);
	self.set (&qfields::ad_bosswaveqty, 1000.0f);
	// self.skin = self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, 0.0f);
	// ad_monster_nour();
	qc::ad_monster_nour();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_nour_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_nour_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_WaveCheck ();
}
void ad_nour_CheckTether ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_CheckTether ();
}
void ad_NourCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_NourCheckAttack ();
	QCPP_DONEG();
}
void ad_nour_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand1 ();
	QCPP_DONEG();
}
void ad_nour_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand2 ();
	QCPP_DONEG();
}
void ad_nour_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand3 ();
	QCPP_DONEG();
}
void ad_nour_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand4 ();
	QCPP_DONEG();
}
void ad_nour_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand5 ();
	QCPP_DONEG();
}
void ad_nour_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand6 ();
	QCPP_DONEG();
}
void ad_nour_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand7 ();
	QCPP_DONEG();
}
void ad_nour_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand8 ();
	QCPP_DONEG();
}
void ad_nour_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand9 ();
	QCPP_DONEG();
}
void ad_nour_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand10 ();
	QCPP_DONEG();
}
void ad_nour_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_stand11 ();
	QCPP_DONEG();
}
void ad_nour_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk1 ();
	QCPP_DONEG();
}
void ad_nour_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk2 ();
	QCPP_DONEG();
}
void ad_nour_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk3 ();
	QCPP_DONEG();
}
void ad_nour_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk4 ();
	QCPP_DONEG();
}
void ad_nour_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk5 ();
	QCPP_DONEG();
}
void ad_nour_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk6 ();
	QCPP_DONEG();
}
void ad_nour_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk7 ();
	QCPP_DONEG();
}
void ad_nour_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk8 ();
	QCPP_DONEG();
}
void ad_nour_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk9 ();
	QCPP_DONEG();
}
void ad_nour_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk10 ();
	QCPP_DONEG();
}
void ad_nour_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_walk11 ();
	QCPP_DONEG();
}
void ad_nour_slideframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_slideframe ();
	QCPP_DONEG();
}
void ad_nour_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_slide1 ();
	QCPP_DONEG();
}
void ad_nour_runframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_runframe ();
	QCPP_DONEG();
}
void ad_nour_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_run1 ();
	QCPP_DONEG();
}
void ad_nour_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_create_attachment ();
	QCPP_DONEG();
}
void ad_nour_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_finish_attachment ();
	QCPP_DONEG();
}
void ad_nour_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_remove_attachment ();
	QCPP_DONEG();
}
void ad_nour_spike ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_spike (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_nour_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta1 ();
	QCPP_DONEG();
}
void ad_nour_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta2 ();
	QCPP_DONEG();
}
void ad_nour_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta3 ();
	QCPP_DONEG();
}
void ad_nour_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta4 ();
	QCPP_DONEG();
}
void ad_nour_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta5 ();
	QCPP_DONEG();
}
void ad_nour_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta6 ();
	QCPP_DONEG();
}
void ad_nour_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta7 ();
	QCPP_DONEG();
}
void ad_nour_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta8 ();
	QCPP_DONEG();
}
void ad_nour_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta9 ();
	QCPP_DONEG();
}
void ad_nour_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta10 ();
	QCPP_DONEG();
}
void ad_nour_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_atta11 ();
	QCPP_DONEG();
}
void ad_Fire_NourBomb ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_NourBomb (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Setup_NourBomb ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_NourBomb (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_nour_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb1 ();
	QCPP_DONEG();
}
void ad_nour_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb2 ();
	QCPP_DONEG();
}
void ad_nour_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb3 ();
	QCPP_DONEG();
}
void ad_nour_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb4 ();
	QCPP_DONEG();
}
void ad_nour_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb5 ();
	QCPP_DONEG();
}
void ad_nour_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb6 ();
	QCPP_DONEG();
}
void ad_nour_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb7 ();
	QCPP_DONEG();
}
void ad_nour_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb8 ();
	QCPP_DONEG();
}
void ad_nour_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb9 ();
	QCPP_DONEG();
}
void ad_nour_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb10 ();
	QCPP_DONEG();
}
void ad_nour_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb11 ();
	QCPP_DONEG();
}
void ad_nour_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb12 ();
	QCPP_DONEG();
}
void ad_nour_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb13 ();
	QCPP_DONEG();
}
void ad_nour_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb14 ();
	QCPP_DONEG();
}
void ad_nour_attb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb15 ();
	QCPP_DONEG();
}
void ad_nour_attb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb16 ();
	QCPP_DONEG();
}
void ad_nour_attb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attb17 ();
	QCPP_DONEG();
}
void ad_Spawn_NourFog ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spawn_NourFog ();
	QCPP_DONEG();
}
void ad_Fire_NourPlasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_NourPlasma (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Spawn_NourMin ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spawn_NourMin (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Setup_NourMin ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_NourMin (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_nour_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc1 ();
	QCPP_DONEG();
}
void ad_nour_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc2 ();
	QCPP_DONEG();
}
void ad_nour_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc3 ();
	QCPP_DONEG();
}
void ad_nour_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc4 ();
	QCPP_DONEG();
}
void ad_nour_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc5 ();
	QCPP_DONEG();
}
void ad_nour_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc6 ();
	QCPP_DONEG();
}
void ad_nour_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc7 ();
	QCPP_DONEG();
}
void ad_nour_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc8 ();
	QCPP_DONEG();
}
void ad_nour_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc9 ();
	QCPP_DONEG();
}
void ad_nour_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc10 ();
	QCPP_DONEG();
}
void ad_nour_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc11 ();
	QCPP_DONEG();
}
void ad_nour_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc12 ();
	QCPP_DONEG();
}
void ad_nour_attc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc13 ();
	QCPP_DONEG();
}
void ad_nour_attc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc14 ();
	QCPP_DONEG();
}
void ad_nour_attc15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc15 ();
	QCPP_DONEG();
}
void ad_nour_attc16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc16 ();
	QCPP_DONEG();
}
void ad_nour_attc17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc17 ();
	QCPP_DONEG();
}
void ad_nour_attc18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc18 ();
	QCPP_DONEG();
}
void ad_nour_attc19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc19 ();
	QCPP_DONEG();
}
void ad_nour_attc20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc20 ();
	QCPP_DONEG();
}
void ad_nour_attc21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc21 ();
	QCPP_DONEG();
}
void ad_nour_attc22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc22 ();
	QCPP_DONEG();
}
void ad_nour_attc23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_attc23 ();
	QCPP_DONEG();
}
void ad_nour_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina1 ();
	QCPP_DONEG();
}
void ad_nour_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina2 ();
	QCPP_DONEG();
}
void ad_nour_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina3 ();
	QCPP_DONEG();
}
void ad_nour_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina4 ();
	QCPP_DONEG();
}
void ad_nour_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina5 ();
	QCPP_DONEG();
}
void ad_nour_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_paina6 ();
	QCPP_DONEG();
}
void ad_nour_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb1 ();
	QCPP_DONEG();
}
void ad_nour_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb2 ();
	QCPP_DONEG();
}
void ad_nour_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb3 ();
	QCPP_DONEG();
}
void ad_nour_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb4 ();
	QCPP_DONEG();
}
void ad_nour_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb5 ();
	QCPP_DONEG();
}
void ad_nour_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb6 ();
	QCPP_DONEG();
}
void ad_nour_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb7 ();
	QCPP_DONEG();
}
void ad_nour_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb8 ();
	QCPP_DONEG();
}
void ad_nour_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_painb9 ();
	QCPP_DONEG();
}
void ad_nour_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_nour_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_explode ();
	QCPP_DONEG();
}
void ad_nour_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die1 ();
	QCPP_DONEG();
}
void ad_nour_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die2 ();
	QCPP_DONEG();
}
void ad_nour_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die3 ();
	QCPP_DONEG();
}
void ad_nour_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die4 ();
	QCPP_DONEG();
}
void ad_nour_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die5 ();
	QCPP_DONEG();
}
void ad_nour_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die6 ();
	QCPP_DONEG();
}
void ad_nour_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die7 ();
	QCPP_DONEG();
}
void ad_nour_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die8 ();
	QCPP_DONEG();
}
void ad_nour_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die9 ();
	QCPP_DONEG();
}
void ad_nour_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_die ();
	QCPP_DONEG();
}
void ad_nour_minionsetup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_nour_minionsetup ();
}
void ad_nour_spawntether ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_spawntether ();
	QCPP_DONEG();
}
void ad_nour_readyframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_readyframe ();
	QCPP_DONEG();
}
void ad_nour_revealframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_revealframe ();
	QCPP_DONEG();
}
void ad_nour_awake ()
{
	float *const qg = qcvm->globals;
	qc::ad_nour_awake ();
	QCPP_DONEG();
}
void ad_monster_nour ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_nour ();
	QCPP_DONEG();
}
void ad_monster_vermis ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_vermis ();
	QCPP_DONEG();
}
} // namespace qct
