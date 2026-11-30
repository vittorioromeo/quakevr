// ad_mon_bosseidolon.cpp -- the game code of QuakeC's ad/ad_mon_bosseidolon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bosseidolon.h"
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
constexpr int frame = 30;
constexpr int angles = 19;
constexpr int pos2_z = 535;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int checkclient = 16;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int ChangeYaw = 43;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int traceline = 15;
constexpr int droptofloor = 30;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_eidolon_angcheck = 18875;
constexpr int ad_eidolon_FindTarget = 18876;
constexpr int ad_eidolon_WaveSetupHP = 18877;
constexpr int ad_eidolon_WaveCheck = 18878;
constexpr int ad_EidolonCheckAttack = 18879;
constexpr int ad_eidolon_idle = 18880;
constexpr int ad_eidolon_stand1 = 18881;
constexpr int ad_eidolon_move = 18882;
constexpr int ad_eidolon_walk1 = 18883;
constexpr int ad_eidolon_run1 = 18884;
constexpr int ad_eidolon_create_attachment = 18885;
constexpr int ad_eidolon_setup_attachment = 18886;
constexpr int ad_eidolon_finish_attachment = 18887;
constexpr int ad_eidolon_remove_attachment = 18888;
constexpr int ad_Fire_attackA = 18889;
constexpr int ad_Setup_attackA = 18890;
constexpr int ad_eidolon_attackA2 = 18891;
constexpr int ad_eidolon_attackA1 = 18892;
constexpr int ad_Fire_attackC = 18894;
constexpr int ad_eidolon_attackC2 = 18895;
constexpr int ad_eidolon_attackC1 = 18896;
constexpr int ad_Setup_attackE = 18898;
constexpr int ad_eidolon_attackE_firing = 18899;
constexpr int ad_eidolon_attackE2 = 18900;
constexpr int ad_eidolon_attackE_turning = 18901;
constexpr int ad_eidolon_attackE1 = 18902;
constexpr int ad_eidolon_painA2 = 18903;
constexpr int ad_eidolon_painB2 = 18904;
constexpr int ad_eidolon_painA1 = 18905;
constexpr int ad_eidolon_painB1 = 18906;
constexpr int ad_eidolon_pain = 18907;
constexpr int ad_eidolon_explode = 18908;
constexpr int ad_eidolon_die2 = 18909;
constexpr int ad_eidolon_die1 = 18910;
constexpr int ad_eidolon_die = 18911;
constexpr int ad_eidolon_free2 = 18912;
constexpr int ad_eidolon_free1 = 18913;
constexpr int ad_eidolon_wakeup = 18914;
constexpr int ad_eidolon_start = 18915;
constexpr int ad_monster_eidolon = 18916;
constexpr int ad_monster_eidolon_wavetrig = 18917;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_bosseidolon.qc:61
float ad_eidolon_angcheck (glm::vec3 ad_targorg, float ad_angdiff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_angcheck, 3);
	const Ent self = game::self ();
	// self.ideal_yaw = vectoyaw(ad_targorg - self.origin);
	QBUILTIN(qb::vectoyaw, ad_targorg - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// if ((self.ideal_yaw - ad_angdiff) > self.angles_y) return ad_TRUE;
	if ((self->ideal_yaw - ad_angdiff) > self->angles.y)
	{
		return G->TRUE_;
	}
	// else if ((self.ideal_yaw + ad_angdiff)<self.angles_y) return ad_TRUE;
	if ((self->ideal_yaw + ad_angdiff) < self->angles.y)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bosseidolon.qc:73
float ad_eidolon_FindTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_FindTarget, 3);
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
	// if (self.style == ad_EIDOLON_PHASE1) return ad_FALSE;
	if (self->style == G->TRUE_)
	{
		return 0.0f;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = self.ad_th_run;  // Start running
	self.set (&qfields::think, self->ad_th_run);
	// ad_SUB_AttackFinished (1);   // wait a while before first attack
	qc::ad_SUB_AttackFinished(1.0f);
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bosseidolon.qc:118
void ad_eidolon_WaveSetupHP ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_WaveSetupHP, 4);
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

// ad/ad_mon_bosseidolon.qc:144
float ad_eidolon_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_WaveCheck, 3);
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
			// if (self.ad_attachment2.ad_classtype == ad_CT_MONEIDOLONWAVE) {
			if (E(E(G->self)->ad_attachment2)->ad_classtype == G->ad_CT_MONEIDOLONWAVE)
			{
				// if (self.ad_attachment2.target != "")
				if (QI(QCPP_SNE(E(E(G->self)->ad_attachment2)->target, QSTR(53425, ""))))
				{
					// ad_trigger_strs(self.ad_attachment2.target, self);
					qc::ad_trigger_strs(QI(E(E(G->self)->ad_attachment2)->target.bits ()), G->self.ofs ());
				}
				// self.ad_th_summon();
				QCALLD(E(G->self)->ad_th_summon);
			}
			// self.ad_bosswave = self.ad_bosswave + 1;
		}
		game::self ().set (&qfields::ad_bosswave, E(G->self)->ad_bosswave + 1.0f);
		// ad_eidolon_WaveSetupHP();  // Reset trigger/hp
		qc::ad_eidolon_WaveSetupHP();
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bosseidolon.qc:179
void ad_EidolonCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EidolonCheckAttack, 1);
	float ad_currentdist, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (ad_eidolon_WaveCheck() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_eidolon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen(E(G->self)->origin - E(E(G->self)->ad_movelast)->origin);
	// if (ad_currentdist > self.ad_tetherrange) {
	if (ad_currentdist > E(G->self)->ad_tetherrange)
	{
		// if (ad_enemy_vis) self.ad_attack_state = ad_AS_MELEE;
		if (G->ad_enemy_vis != 0.0f)
		{
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// self.ad_enemytarget = self.enemy;
		game::self ().set (&qfields::ad_enemytarget, E(G->self)->enemy);
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		// self.goalentity = self.ad_movetarget = self.ad_movelast;
		t0 = E(G->self)->ad_movelast.bits ();
		game::self ().set (&qfields::ad_movetarget, Ent (QI(t0)));
		game::self ().set (&qfields::goalentity, Ent (QI(t0)));
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = self.ad_th_walk;
		game::self ().set (&qfields::think, E(G->self)->ad_th_walk);
		// return;
		return;
	}
	// if (self.ad_enemydist < ad_MONAI_CLOSEEIDO) {
	if (E(G->self)->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (time > self.ad_attack_finished) {
	if (G->time > E(G->self)->ad_attack_finished)
	{
		// if (self.ad_enemydist < ad_MONAI_MEDIUMEIDO && random() < 0.75) {
		t0 = E(G->self)->ad_enemydist < G->ad_MONAI_MEDIUMEIDO;
		if (QI(t0))
		{
			t1 = QI(qbi::random() < 0.75f);
		}
		if (t0 && QF(t1))
		{
			// self.ad_attack_speed = (4 - ad_skill) * 0.75;
			game::self ().set (&qfields::ad_attack_speed, (4.0f - G->ad_skill) * 0.75f);
			// self.ad_attack_finished = time + self.ad_attack_speed + random();
			t0 = G->time + E(G->self)->ad_attack_speed;
			t0 = t0 + qbi::random();
			game::self ().set (&qfields::ad_attack_finished, t0);
			// self.ad_attack_state = ad_AS_MELEE;
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// self.ad_attack_speed = (4 - ad_skill) * 1;
		game::self ().set (&qfields::ad_attack_speed, 4.0f - G->ad_skill);
		// self.ad_attack_finished = time + self.ad_attack_speed + random();
		t0 = G->time + E(G->self)->ad_attack_speed;
		t0 = t0 + qbi::random();
		game::self ().set (&qfields::ad_attack_finished, t0);
		// self.ad_attack_state = ad_AS_MISSILE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// };
}

// ad/ad_mon_bosseidolon.qc:241
void ad_eidolon_idle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_idle, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_walkframe == 1) ad_monster_idle_sound();
	if (self->ad_walkframe == 1.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 14) self.ad_walkframe = 0;
	if (self->ad_walkframe > 14.0f)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $stand1 + self.ad_walkframe;
	self.set (&qfields::frame, self->ad_walkframe);
	// ad_eidolon_FindTarget ();
	qc::ad_eidolon_FindTarget();
	// if (self.style == ad_EIDOLON_PHASE1) {
	if (self->style == G->TRUE_)
	{
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// if (self.enemy.flags & ad_FL_CLIENT) {
		if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// if (ad_eidolon_angcheck(self.enemy.origin, 60))
			t0 = qc::ad_eidolon_angcheck(E(self->enemy)->origin, 60.0f) != 0.0f;
			if (QI(t0))
			{
				// self.think = self.ad_th_walk;
				self.set (&qfields::think, self->ad_th_walk);
			}
			// };
		}
	}
}

// ad/ad_mon_bosseidolon.qc:267
void ad_eidolon_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_stand1, 4);
	const Ent self = game::self ();
	// void() ad_eidolon_stand1 = [ $stand1, ad_eidolon_idle ] {self.ad_walkframe = 0;};
	QCPP_STATE(0.0f, G->ad_eidolon_idle);
	self.set (&qfields::ad_walkframe, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:279
void ad_eidolon_move (float ad_fstate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_move, 3);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 23) self.ad_walkframe = 0;
	if (E(G->self)->ad_walkframe > 23.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 605374);
	QCPP_STOREP(t1, QI(15.0f + E(G->self)->ad_walkframe));
	// if (self.frame == $walk1) ad_monster_idle_sound();
	if (E(G->self)->frame == 15.0f)
	{
		qc::ad_monster_idle_sound();
	}
	// if (self.frame == $walk2 || self.frame == $walk14)
	t0 = E(G->self)->frame == 16.0f;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->frame == 28.0f);
	}
	if (t0 || QF(t1))
	{
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// if (self.style == ad_EIDOLON_PHASE1) {
	if (E(G->self)->style == G->TRUE_)
	{
		// if (ad_eidolon_angcheck(self.enemy.origin, 10)) ChangeYaw();
		t0 = qc::ad_eidolon_angcheck(E(E(G->self)->enemy)->origin, 10.0f) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::ChangeYaw);
			// else {
			goto s605461;
		}
		// if (self.ad_walkframe < 4 || self.ad_walkframe > 20)
		t0 = E(G->self)->ad_walkframe < 4.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_walkframe > 20.0f);
		}
		if (!(t0 || QF(t1))) goto s605461;
		// self.think = self.ad_th_stand;
		game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
		// };
		return;
	}
	// else if (self.style == ad_EIDOLON_PHASE2 && ad_fstate == ad_EIDOLON_WALK) {
	if ((E(G->self)->style == G->VR_ATT_DAGGER_) && (ad_fstate == G->VR_ATT_DAGGER_))
	{
		// if (ad_eidolon_FindTarget ()) return;
		t0 = qc::ad_eidolon_FindTarget() != 0.0f;
		if (QI(t0))
		{
			return;
		}
		// self.ad_enemydist = vlen(self.ad_movelast.origin - self.origin);
		F(OFS_RETURN) = qbi::vlen(E(E(G->self)->ad_movelast)->origin - E(G->self)->origin);
		game::self ().set (&qfields::ad_enemydist, F(OFS_RETURN));
		// if (self.ad_enemydist < ad_MONAI_SPAWNEIDO) {
		if (E(G->self)->ad_enemydist < G->VR_TD_FROM_)
		{
			// if (self.ad_enemytarget.flags & ad_FL_CLIENT) {
			if ((float)((int)E(E(G->self)->ad_enemytarget)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// self.enemy = self.ad_enemytarget;
				game::self ().set (&qfields::enemy, E(G->self)->ad_enemytarget);
				// self.ad_enemytarget = world;
				game::self ().set (&qfields::ad_enemytarget, G->world);
			}
			// if (ad_eidolon_angcheck(self.enemy.origin, 10)) ChangeYaw();
			t0 = qc::ad_eidolon_angcheck(E(E(G->self)->enemy)->origin, 10.0f) != 0.0f;
			if (QI(t0))
			{
				QBUILTIN(qb::ChangeYaw);
				// else self.think = self.ad_th_stand;
				goto s605461;
			}
			game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
			// else ad_movetogoal(6);
			goto s605461;
		}
		qc::ad_movetogoal(6.0f);
		// };
		return;
	}
	// else if (ad_fstate == ad_EIDOLON_RUN && self.enemy) ad_ai_run(6);
	if ((ad_fstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && E(G->self)->enemy.bits ())
	{
		qc::ad_ai_run(6.0f);
	}
	// };
s605461:
}

// ad/ad_mon_bosseidolon.qc:330
void ad_eidolon_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_walk1, 3);
	// void() ad_eidolon_walk1 = [ $walk1, ad_eidolon_walk1 ] {ad_eidolon_move(ad_EIDOLON_WALK);};
	QCPP_STATE(15.0f, G->ad_eidolon_walk1);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL(605464, 1, qct::ad_eidolon_move);
}

// ad/ad_mon_bosseidolon.qc:331
void ad_eidolon_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_run1, 3);
	// void() ad_eidolon_run1 = [ $walk1, ad_eidolon_run1 ] {ad_eidolon_move(ad_EIDOLON_RUN);};
	QCPP_STATE(15.0f, G->ad_eidolon_run1);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_CALL(605468, 1, qct::ad_eidolon_move);
}

// ad/ad_mon_bosseidolon.qc:337
void ad_eidolon_create_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_create_attachment, 2);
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
		// self.ad_attachment.mdl = ad_MODEL_PROJ_EIDO1;
		Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_EIDO1));
	}
	// };
}

// ad/ad_mon_bosseidolon.qc:349
void ad_eidolon_setup_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_setup_attachment, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_eidolon_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_eidolon_create_attachment();
	}
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
	// self.ad_attachment.solid = ad_SOLID_NOT;
	Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
	// setmodel(self.ad_attachment, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, self->ad_attachment.bits (), G->ad_MODEL_EMPTY);
	// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(self.ad_attachment, self.origin);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = self.ad_attachment.skin = 0;
	t0 = self->ad_attachment.bits ();
	Ent (self->ad_attachment).set (&qfields::skin, 0.0f);
	Ent (QI(t0)).set (&qfields::frame, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:369
void ad_eidolon_finish_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_finish_attachment, 2);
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

// ad/ad_mon_bosseidolon.qc:378
void ad_eidolon_remove_attachment ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_remove_attachment, 2);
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

// ad/ad_mon_bosseidolon.qc:390
void ad_Fire_attackA (glm::vec3 ad_rockofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_attackA, 1);
	const Ent self = game::self ();
	float ad_foffset, ad_offset, ad_shotcount;
	int t2, t3;
	glm::vec3 ad_org, ad_sorg, ad_dir, ad_offang, ad_avel, v0;
	// ad_eidolon_finish_attachment();
	qc::ad_eidolon_finish_attachment();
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
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rockofs);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// ad_foffset = 8;
	ad_foffset = 8.0f;
	// ad_offset = -ad_foffset; ad_shotcount = 3;
	ad_offset = 0.0f - ad_foffset;
	ad_shotcount = 3.0f;
	// while (ad_shotcount > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_shotcount > 0.0f)) break;
		// ad_offang = vectoangles ((self.enemy.origin-'0 0 24') - ad_org);
		ad_offang = QBUILTINV(qb::vectoangles, (E(self->enemy)->origin - glm::vec3(0.0f, 0.0f, 24.0f)) - ad_org);
		// ad_offang_y = ad_offang_y + ad_offset;
		ad_offang.y = ad_offang.y + ad_offset;
		// makevectors (ad_offang);
		QBUILTIN(qb::makevectors, ad_offang);
		// ad_sorg = ad_org + v_up * (5 + random() * 10);
		t2 = QI(qbi::random() * 10.0f);
		ad_sorg = ad_org + (G->v_up * (5.0f + QF(t2)));
		// ad_dir = normalize (v_forward);
		ad_dir = qbi::normalize(G->v_forward);
		// ad_dir_z = 0 - ad_dir_z + (random() - 0.5)*0.1; // Slight wiggle up/down
		t2 = QI(0.0f - ad_dir.z);
		t3 = QI(qbi::random() - 0.5f);
		ad_dir.z = QF(t2) + (QF(t3) * 0.100000001f);
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
		ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
		// self.ad_attack_speed = ad_SPEED_EIDOROCK + (ad_skill * ad_SPEED_EIDOSKILL) + random()*10;
		t2 = QI(G->GH_HOLD_SPEED_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
		t3 = QI(qbi::random() * 10.0f);
		t2 = QI(QF(t2) + QF(t3));
		self.set (&qfields::ad_attack_speed, QF(t2));
		// ad_Launch_Missile (ad_sorg, ad_dir, ad_avel, ad_CT_PROJ_EIDO1, self.ad_attack_speed );
		qc::ad_Launch_Missile(ad_sorg, ad_dir, ad_avel, G->ad_CT_PROJ_EIDO1, self->ad_attack_speed);
		// ad_offset = ad_offset + ad_foffset;
		ad_offset = ad_offset + ad_foffset;
		// ad_shotcount = ad_shotcount - 1;
		ad_shotcount = ad_shotcount - 1.0f;
	}
	// }
	// };
}

// ad/ad_mon_bosseidolon.qc:431
void ad_Setup_attackA (glm::vec3 ad_rockofs, float ad_rockframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_attackA, 2);
	const Ent self = game::self ();
	int t0, t1, t2;
	glm::vec3 ad_org, v0;
	// if (!self.ad_attachment) ad_eidolon_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_eidolon_create_attachment();
	}
	// if (ad_rockframe == 0) {
	if (ad_rockframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// sound (self, ad_CHAN_WEAPON, "eidolon/attacka.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70145, "eidolon/attacka.wav"), 1.0f, G->TRUE_);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rockofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.angles_x = random()*360;
	t0 = self->ad_attachment.ofs ();
	t1 = QI(qbi::random() * 360.0f);
	QSETF(t0, fld::angles, 605649, QF(t1));
	// self.ad_attachment.frame = ad_rockframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_rockframe);
	// ad_particle_explode(self.ad_attachment.origin, 10+random()*10, 0.5+random(), ad_PARTICLE_BURST_WHITE, 0);
	t0 = self->ad_attachment.ofs ();
	t1 = QI(qbi::random() * 10.0f);
	t1 = QI(10.0f + QF(t1));
	t2 = QI(0.5f + qbi::random());
	qc::ad_particle_explode(E(t0)->origin, QF(t1), QF(t2), G->QVR_VRBITS0_OFFHAND_RELOADING_, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:463
void ad_eidolon_attackA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackA2, 3);
	const Ent self = game::self ();
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 19) self.think = self.ad_th_run;
	if (self->ad_walkframe > 19.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.frame = $spell1 + self.ad_walkframe;
	self.set (&qfields::frame, 39.0f + self->ad_walkframe);
	// if (self.frame < $spell14) ad_ai_face();
	if (self->frame < 52.0f)
	{
		qc::ad_ai_face();
	}
	// if (self.frame == $spell3) ad_eidolon_setup_attachment();
	if (self->frame == 41.0f)
	{
		qc::ad_eidolon_setup_attachment();
		// };
		return;
	}
	// else if (self.frame == $spell4) ad_Setup_attackA('60 18 64',0);
	if (self->frame == 42.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(60.0f, 18.0f, 64.0f), 0.0f);
		// };
		return;
	}
	// else if (self.frame == $spell5) ad_Setup_attackA('62 18 68',1);
	if (self->frame == 43.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(62.0f, 18.0f, 68.0f), 1.0f);
		// };
		return;
	}
	// else if (self.frame == $spell6) ad_Setup_attackA('64 18 72',2);
	if (self->frame == 44.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(64.0f, 18.0f, 72.0f), 2.0f);
		// };
		return;
	}
	// else if (self.frame == $spell7) ad_Setup_attackA('68 18 78',3);
	if (self->frame == 45.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(68.0f, 18.0f, 78.0f), 3.0f);
		// };
		return;
	}
	// else if (self.frame == $spell8) ad_Setup_attackA('72 18 86',4);
	if (self->frame == 46.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(72.0f, 18.0f, 86.0f), 4.0f);
		// };
		return;
	}
	// else if (self.frame == $spell9) ad_Setup_attackA('74 18 96',5);
	if (self->frame == 47.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(74.0f, 18.0f, 96.0f), 5.0f);
		// };
		return;
	}
	// else if (self.frame == $spell10) ad_Setup_attackA('70 18 104',6);
	if (self->frame == 48.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(70.0f, 18.0f, 104.0f), 6.0f);
		// };
		return;
	}
	// else if (self.frame == $spell11) ad_Setup_attackA('72 18 112',7);
	if (self->frame == 49.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(72.0f, 18.0f, 112.0f), 7.0f);
		// };
		return;
	}
	// else if (self.frame == $spell12) ad_Setup_attackA('73 18 112',7);
	if (self->frame == 50.0f)
	{
		qc::ad_Setup_attackA(glm::vec3(73.0f, 18.0f, 112.0f), 7.0f);
		// };
		return;
	}
	// else if (self.frame == $spell13) ad_Fire_attackA('73 18 112');
	if (self->frame == 51.0f)
	{
		qc::ad_Fire_attackA(glm::vec3(73.0f, 18.0f, 112.0f));
	}
	// };
}

// ad/ad_mon_bosseidolon.qc:492
void ad_eidolon_attackA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackA1, 2);
	const Ent self = game::self ();
	// void() ad_eidolon_attackA1 = [ $spell1, ad_eidolon_attackA2 ] {ad_ai_face();
	QCPP_STATE(39.0f, G->ad_eidolon_attackA2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1.5;
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:510
void ad_Fire_attackC (glm::vec3 ad_rockofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_attackC, 2);
	const Ent self = game::self ();
	int t0;
	glm::vec3 ad_org, ad_dir, v0;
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
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs) + v_right*(ad_crandom()*8) + v_up*(ad_crandom()*16);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector(ad_rockofs);
	t0 = QI(qc::ad_crandom() * 8.0f);
	v0 = v0 + (G->v_right * QF(t0));
	t0 = QI(qc::ad_crandom() * 16.0f);
	ad_org = v0 + (G->v_up * QF(t0));
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize(E(self->enemy)->origin - ad_org);
	// ad_particle_explode(ad_org, 5 + rint(random()*5), 2, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_UPWARD);
	t0 = QI(5.0f + qbi::rint(qbi::random() * 5.0f));
	qc::ad_particle_explode(ad_org, QF(t0), 2.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_EIDOSPIKE + (ad_skill * ad_SPEED_EIDOSKILLSP);
	self.set (&qfields::ad_attack_speed, G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_GROCK, self.ad_attack_speed);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_GROCK, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bosseidolon.qc:530
void ad_eidolon_attackC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackC2, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 43) self.think = self.ad_th_run;
	if (self->ad_walkframe > 43.0f)
	{
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.frame = $breath1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 605845);
	QCPP_STOREP(t1, QI(156.0f + self->ad_walkframe));
	// if (self.frame == $breath4)
	if (self->frame == 159.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "eidolon/attackc.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(70173, "eidolon/attackc.wav"), 1.0f, G->TRUE_);
	}
	// if (self.frame > $breath17 && self.frame < $breath35)
	t0 = self->frame > 172.0f;
	if (QI(t0))
	{
		t1 = QI(self->frame < 190.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_Fire_attackC('56 0 44');
		qc::ad_Fire_attackC(glm::vec3(56.0f, 0.0f, 44.0f));
	}
	// };
}

// ad/ad_mon_bosseidolon.qc:553
void ad_eidolon_attackC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackC1, 2);
	const Ent self = game::self ();
	// void() ad_eidolon_attackC1 = [ $breath1, ad_eidolon_attackC2 ] {ad_ai_face();
	QCPP_STATE(156.0f, G->ad_eidolon_attackC2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:571
void ad_Setup_attackE (glm::vec3 ad_rockofs, float ad_rockframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_attackE, 2);
	const Ent self = game::self ();
	int t0, t1, t2;
	glm::vec3 ad_org, v0;
	// if (!self.ad_attachment) ad_eidolon_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_eidolon_create_attachment();
	}
	// if (ad_rockframe == 0) {
	if (ad_rockframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.skin = 1;
		Ent (self->ad_attachment).set (&qfields::skin, 1.0f);
		// sound (self, ad_CHAN_VOICE, "eidolon/attacke.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(70177, "eidolon/attacke.wav"), 1.0f, G->TRUE_);
		// sound (self, ad_CHAN_WEAPON, "weapons/lhit.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
	}
	// if (ad_rockframe == 7) {
	if (ad_rockframe == 7.0f)
	{
		// ad_eidolon_finish_attachment();
		qc::ad_eidolon_finish_attachment();
		// if (self.ad_attachment2.ad_target2 != "")
		if (!QI(QCPP_SNE(E(self->ad_attachment2)->ad_target2, QSTR(53425, "")))) goto s606000;
		// ad_trigger_strs(self.ad_attachment2.ad_target2, self);
		qc::ad_trigger_strs(QI(E(self->ad_attachment2)->ad_target2.bits ()), G->self.ofs ());
		// };
		return;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_rockofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_rockofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), ad_org);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.angles_x = random()*360;
	t0 = self->ad_attachment.ofs ();
	t1 = QI(qbi::random() * 360.0f);
	QSETF(t0, fld::angles, 605943, QF(t1));
	// self.ad_attachment.frame = ad_rockframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_rockframe);
	// ad_particle_explode(self.ad_attachment.origin, 10+random()*10, 0.5+random(), ad_PARTICLE_BURST_BLUE, 0);
	t0 = self->ad_attachment.ofs ();
	t1 = QI(qbi::random() * 10.0f);
	t1 = QI(10.0f + QF(t1));
	t2 = QI(0.5f + qbi::random());
	qc::ad_particle_explode(E(t0)->origin, QF(t1), QF(t2), G->FL_CLIENT_, 0.0f);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(self->ad_attachment)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(self->ad_attachment)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(self->ad_attachment)->origin.z);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment2.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(self->ad_attachment2)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment2.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(self->ad_attachment2)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_attachment2.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(self->ad_attachment2)->origin.z);
	// };
s606000:
}

// ad/ad_mon_bosseidolon.qc:626
void ad_eidolon_attackE_firing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackE_firing, 10);
	const Ent self = game::self ();
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 19) {
	if (self->ad_walkframe > 19.0f)
	{
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// ad_Resist_ChangeType(self, ad_FALSE);
		qc::ad_Resist_ChangeType(G->self.ofs (), G->cVR_OffHand);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.goalentity = self.enemy;
		self.set (&qfields::goalentity, self->enemy);
	}
	// self.frame = $power1 + self.ad_walkframe;
	self.set (&qfields::frame, 199.0f + self->ad_walkframe);
	// if (self.frame == $power7) ad_Setup_attackE('68 16 84',0);
	if (self->frame == 205.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(68.0f, 16.0f, 84.0f), 0.0f);
		// }
		return;
	}
	// else if (self.frame == $power8) ad_Setup_attackE('72 16 92',1);
	if (self->frame == 206.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(72.0f, 16.0f, 92.0f), 1.0f);
		// }
		return;
	}
	// else if (self.frame == $power9) ad_Setup_attackE('74 16 94',2);
	if (self->frame == 207.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(74.0f, 16.0f, 94.0f), 2.0f);
		// }
		return;
	}
	// else if (self.frame == $power10) ad_Setup_attackE('76 16 98',3);
	if (self->frame == 208.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(76.0f, 16.0f, 98.0f), 3.0f);
		// }
		return;
	}
	// else if (self.frame == $power11) ad_Setup_attackE('76 16 102',4);
	if (self->frame == 209.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(76.0f, 16.0f, 102.0f), 4.0f);
		// }
		return;
	}
	// else if (self.frame == $power12) ad_Setup_attackE('78 16 104',5);
	if (self->frame == 210.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(78.0f, 16.0f, 104.0f), 5.0f);
		// }
		return;
	}
	// else if (self.frame == $power13) ad_Setup_attackE('80 16 104',7);
	if (self->frame == 211.0f)
	{
		qc::ad_Setup_attackE(glm::vec3(80.0f, 16.0f, 104.0f), 7.0f);
	}
	// }
}

// ad/ad_mon_bosseidolon.qc:652
void ad_eidolon_attackE2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackE2, 4);
	const Ent self = game::self ();
	// void() ad_eidolon_attackE2 = [ $power1, ad_eidolon_attackE_firing ] {
	QCPP_STATE(199.0f, G->ad_eidolon_attackE_firing);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:657
void ad_eidolon_attackE_turning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackE_turning, 7);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// if (ad_eidolon_angcheck(self.ad_attachment2.origin,5)) ChangeYaw();
	t0 = qc::ad_eidolon_angcheck(E(self->ad_attachment2)->origin, 5.0f) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::ChangeYaw);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 23) {
	if (self->ad_walkframe > 23.0f)
	{
		// self.think = ad_eidolon_attackE2;
		self.set (&qfields::think, G->ad_eidolon_attackE2);
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	// self.frame = $walk1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 606104);
	QCPP_STOREP(t1, QI(15.0f + self->ad_walkframe));
	// if (self.frame == $walk2 || self.frame == $walk14)
	t0 = self->frame == 16.0f;
	if (!QI(t0))
	{
		t1 = QI(self->frame == 28.0f);
	}
	if (t0 || QF(t1))
	{
		// ad_monster_footstep(ad_FALSE);
		qc::ad_monster_footstep(G->cVR_OffHand);
	}
	// self.ad_enemydist = ad_range_distance(self.ad_attachment2, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(self->ad_attachment2.bits ()), G->cVR_OffHand);
	self.set (&qfields::ad_enemydist, F(OFS_RETURN));
	// if (self.ad_enemydist > ad_MONAI_CLOSEEIDO) ad_movetogoal(6);
	if (self->ad_enemydist > G->QVR_WPNFLAG_SSG_SPENT_)
	{
		qc::ad_movetogoal(6.0f);
		// };
		return;
	}
	// else ad_walkmove (self.ideal_yaw - 180, 3);
	qc::ad_walkmove(self->ideal_yaw - 180.0f, 3.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:682
void ad_eidolon_attackE1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_attackE1, 4);
	const Ent self = game::self ();
	int t0;
	// void() ad_eidolon_attackE1 = [ $walk1, ad_eidolon_attackE_turning ] {
	QCPP_STATE(15.0f, G->ad_eidolon_attackE_turning);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType(G->self.ofs (), G->TRUE_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.goalentity = self.ad_attachment2;
	self.set (&qfields::goalentity, self->ad_attachment2);
	// self.yaw_speed = 6;  // Turning slowly
	self.set (&qfields::yaw_speed, 6.0f);
	// self.ad_walkframe = 0;  // Reset animation counter
	self.set (&qfields::ad_walkframe, 0.0f);
	// if (!ad_eidolon_angcheck(self.ad_attachment2.origin,5))
	t0 = QI(qc::ad_eidolon_angcheck(E(self->ad_attachment2)->origin, 5.0f));
	if (!t0)
	{
		// self.think = ad_eidolon_attackE2;
		self.set (&qfields::think, G->ad_eidolon_attackE2);
	}
	// };
}

// ad/ad_mon_bosseidolon.qc:699
void ad_eidolon_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_painA2, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 8) {
	if (self->ad_walkframe > 8.0f)
	{
		// self.frame = $painA8;
		self.set (&qfields::frame, 226.0f);
		// self.think = ad_eidolon_run1;
		self.set (&qfields::think, G->ad_eidolon_run1);
		// };
		return;
	}
	// else self.frame = $painA1 + self.ad_walkframe;
	self.set (&qfields::frame, 219.0f + self->ad_walkframe);
	// };
}

// ad/ad_mon_bosseidolon.qc:715
void ad_eidolon_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_painB2, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 19) {
	if (self->ad_walkframe > 19.0f)
	{
		// self.frame = $painB20;
		self.set (&qfields::frame, 247.0f);
		// self.think = ad_eidolon_run1;
		self.set (&qfields::think, G->ad_eidolon_run1);
		// };
		return;
	}
	// else self.frame = $painB1 + self.ad_walkframe;
	self.set (&qfields::frame, 228.0f + self->ad_walkframe);
	// };
}

// ad/ad_mon_bosseidolon.qc:730
void ad_eidolon_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_painA1, 4);
	const Ent self = game::self ();
	// void() ad_eidolon_painA1 = [ $painA1, ad_eidolon_painA2 ] {self.ad_walkframe = 0;};
	QCPP_STATE(219.0f, G->ad_eidolon_painA2);
	self.set (&qfields::ad_walkframe, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:731
void ad_eidolon_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_painB1, 4);
	const Ent self = game::self ();
	// void() ad_eidolon_painB1 = [ $painB1, ad_eidolon_painB2 ] {self.ad_walkframe = 0;};
	QCPP_STATE(228.0f, G->ad_eidolon_painB2);
	self.set (&qfields::ad_walkframe, 0.0f);
}

// ad/ad_mon_bosseidolon.qc:735
void ad_eidolon_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_pain, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_eidolon_finish_attachment();
	qc::ad_eidolon_finish_attachment();
	// if (ad_eidolon_WaveCheck() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_eidolon_WaveCheck();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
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
			// if (random() < 0.7) ad_eidolon_painA1 (); // Short recoil
			t0 = qbi::random() < 0.699999988f;
			if (QI(t0))
			{
				qc::ad_eidolon_painA1();
				// };
				return;
			}
			// ad_eidolon_painB1 ();     // Long recoil
			qc::ad_eidolon_painB1();
			// self.ad_pain_finished = time + 2;  // long animation
			game::self ().set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_bosseidolon.qc:763
void ad_eidolon_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_explode, 3);
	const Ent self = game::self ();
	int t0;
	// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
	if (QI(QCPP_SNE(self->ad_message2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->ad_message2.bits ()), G->self.ofs ());
	}
	// ad_entity_hide(self);
	qc::ad_entity_hide(G->self.ofs ());
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
	qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, self->origin.z);
	// WriteByte (ad_MSG_BROADCAST, 35);
	qc::WriteByte(G->cVR_OffHand, 35.0f);
	// WriteByte (ad_MSG_BROADCAST, 8);
	qc::WriteByte(G->cVR_OffHand, 8.0f);
	// ad_SpawnExplosion(ad_EXPLODE_PLASMA_BIG, self.origin, "eidolon/explode_death.wav");
	qc::ad_SpawnExplosion(G->IID_HORN_OF_CONJURING_, self->origin, QSTR(70199, "eidolon/explode_death.wav"));
	// self.max_health = ad_MON_GIBEXPLOSION;
	self.set (&qfields::max_health, G->CONTENT_SLIME_);
	// ad_ThrowGib(11, 10 + rint(random()*10)); // Small Golem rock
	t0 = QI(10.0f + qbi::rint(qbi::random() * 10.0f));
	qc::ad_ThrowGib(11.0f, QF(t0));
	// ad_ThrowGib(12, 10 + rint(random()*10)); // Large Golem rock
	t0 = QI(10.0f + qbi::rint(qbi::random() * 10.0f));
	qc::ad_ThrowGib(12.0f, QF(t0));
	// ad_ThrowGib(4, 5 + rint(random()*3));  // Some flesh bits
	t0 = QI(5.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(4.0f, QF(t0));
	// ad_ThrowGib(5, 5 + rint(random()*3));
	t0 = QI(5.0f + qbi::rint(qbi::random() * 3.0f));
	qc::ad_ThrowGib(5.0f, QF(t0));
	// };
}

// ad/ad_mon_bosseidolon.qc:792
void ad_eidolon_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_die2, 6);
	const Ent self = game::self ();
	float t0;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.frame == $crouch3) self.solid = ad_SOLID_NOT;
	if (self->frame == 89.0f)
	{
		self.set (&qfields::solid, 0.0f);
	}
	// if (self.ad_walkframe < 30) {
	if (self->ad_walkframe < 30.0f)
	{
		// self.ad_walkframe = self.ad_walkframe + 1;
		self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
		// self.frame = $crouch1 + self.ad_walkframe;
		self.set (&qfields::frame, 87.0f + self->ad_walkframe);
		// };
		return;
	}
	// self.frame = $crouch30;
	self.set (&qfields::frame, 116.0f);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// ad_particle_implode(self.origin, 20+random()*20, 100, 100, ad_PARTICLE_BURST_WHITE);
		t0 = qbi::random() * 20.0f;
		qc::ad_particle_implode(self->origin, 20.0f + t0, 100.0f, 100.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// else {
		// ad_SpawnProjectileSmoke(self.origin, 150, 100, 300);
	}
	else
	{
		qc::ad_SpawnProjectileSmoke(self->origin, 150.0f, 100.0f, 300.0f);
		// ad_particle_dust(self.origin, 10+random()*10, 16, ad_PARTICLE_BURST_WHITE);
		t0 = qbi::random() * 10.0f;
		qc::ad_particle_dust(self->origin, 10.0f + t0, 16.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (random() < 0.5) {
	}
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// self.pos1 = self.origin - '0 0 16';
		self.set (&qfields::pos1, self->origin - glm::vec3(0.0f, 0.0f, 16.0f));
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 50.0f, G->TRUE_));
		self.set (&qfields::pos2, QV(OFS_RETURN));
		// self.pos2_z = 25 + random()*25; // Always up!
		t0 = qbi::random() * 25.0f;
		QSETF(G->self, fld::pos2_z, 606371, 25.0f + t0);
		// self.ad_pos3 = normalize(self.pos2);
		QSETV(OFS_RETURN, qbi::normalize(self->pos2));
		self.set (&qfields::ad_pos3, QV(OFS_RETURN));
		// traceline(self.pos1, self.pos1 + self.ad_pos3 * 600, ad_FALSE, self);
		QBUILTIN(qb::traceline, self->pos1, self->pos1 + (self->ad_pos3 * 600.0f), G->cVR_OffHand, G->self);
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (ad_MSG_BROADCAST, self); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, self->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, self->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, self->origin.z);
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
			// if (random() < 0.5) sound (self, ad_CHAN_BODY, "eidolon/elec_arch1.wav", 1, ad_ATTN_NORM);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70200, "eidolon/elec_arch1.wav"), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, "eidolon/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(70201, "eidolon/elec_arch2.wav"), 1.0f, G->TRUE_);
				// self.lip = self.lip + 1;
			}
		}
	}
	self.set (&qfields::lip, self->lip + 1.0f);
	// self.nextthink = time + 0.1; // Slow down to regular time
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.lip == 26) sound (self, ad_CHAN_AUTO, "eidolon/implode_death.wav", 1, ad_ATTN_NONE);
	if (self->lip == 26.0f)
	{
		qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(70202, "eidolon/implode_death.wav"), 1.0f, G->cVR_OffHand);
	}
	// if (self.lip > 40) ad_eidolon_explode();
	if (self->lip > 40.0f)
	{
		qc::ad_eidolon_explode();
	}
	// };
}

// ad/ad_mon_bosseidolon.qc:849
void ad_eidolon_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_die1, 6);
	const Ent self = game::self ();
	// void() ad_eidolon_die1 = [ $crouch1, ad_eidolon_die2 ] {
	QCPP_STATE(87.0f, G->ad_eidolon_die2);
	// self.ad_walkframe = self.lip = 0;
	self.set (&qfields::lip, 0.0f);
	self.set (&qfields::ad_walkframe, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:855
void ad_eidolon_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_die, 5);
	const Ent self = game::self ();
	// self.deadflag = ad_DEAD_DEAD;  // the rock finally crashed
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.effects = 0;    // Remove effects on death
	self.set (&qfields::effects, 0.0f);
	// ad_eidolon_finish_attachment(); // Remove any attachments
	qc::ad_eidolon_finish_attachment();
	// ad_eidolon_remove_attachment();
	qc::ad_eidolon_remove_attachment();
	// sound (self, ad_CHAN_VOICE, "eidolon/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(70203, "eidolon/death.wav"), 1.0f, G->TRUE_);
	// ad_eidolon_die1 ();
	qc::ad_eidolon_die1();
	// };
}

// ad/ad_mon_bosseidolon.qc:869
void ad_eidolon_free2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_free2, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 27) {
	if (self->ad_walkframe > 27.0f)
	{
		// self.yaw_speed = 20;   // Average Speed
		self.set (&qfields::yaw_speed, 20.0f);
		// ad_Resist_ChangeType(self, ad_FALSE); // Default resistance
		qc::ad_Resist_ChangeType(G->self.ofs (), G->cVR_OffHand);
		// self.think = self.ad_th_run;  // Start running!
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.frame = $howl1 + self.ad_walkframe;
	self.set (&qfields::frame, 59.0f + self->ad_walkframe);
	// };
}

// ad/ad_mon_bosseidolon.qc:886
void ad_eidolon_free1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_free1, 9);
	const Ent self = game::self ();
	// void() ad_eidolon_free1 = [ $howl1, ad_eidolon_free2 ] {
	QCPP_STATE(59.0f, G->ad_eidolon_free2);
	// self.takedamage = ad_DAMAGE_YES;  // Enable resistance effects
	self.set (&qfields::takedamage, G->TRUE_);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_sight_sound.bits ()), 1.0f, G->TRUE_);
	// self.ad_walkframe = 0;
	self.set (&qfields::ad_walkframe, 0.0f);
	// };
}

// ad/ad_mon_bosseidolon.qc:896
void ad_eidolon_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_wakeup, 32);
	const Ent self = game::self ();
	// self.use = ad_SUB_Null;   // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_EIDOLON_PHASE2; // Free to fight
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// self.ad_th_stand = ad_eidolon_stand1;
	self.set (&qfields::ad_th_stand, G->ad_eidolon_stand1);
	// self.ad_th_walk = ad_eidolon_walk1;
	self.set (&qfields::ad_th_walk, G->ad_eidolon_walk1);
	// self.ad_th_run = ad_eidolon_run1;
	self.set (&qfields::ad_th_run, G->ad_eidolon_run1);
	// self.ad_th_melee = ad_eidolon_attackC1;
	self.set (&qfields::ad_th_melee, G->ad_eidolon_attackC1);
	// self.ad_th_missile = ad_eidolon_attackA1;
	self.set (&qfields::ad_th_missile, G->ad_eidolon_attackA1);
	// self.ad_th_summon = ad_eidolon_attackE1;
	self.set (&qfields::ad_th_summon, G->ad_eidolon_attackE1);
	// self.ad_th_pain = ad_eidolon_pain;
	self.set (&qfields::ad_th_pain, G->ad_eidolon_pain);
	// self.ad_th_die = ad_eidolon_die;
	self.set (&qfields::ad_th_die, G->ad_eidolon_die);
	// self.ad_pain_finished = time + 3;  // Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// self.think = ad_eidolon_free1;
	self.set (&qfields::think, G->ad_eidolon_free1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_bosseidolon.qc:920
void ad_eidolon_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eidolon_start, 13);
	const Ent self = game::self ();
	int t0;
	// self.use = ad_SUB_Null;   // Suppress trigger events
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_EIDOLON_PHASE1; // Trapped in cage
	self.set (&qfields::style, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.yaw_speed = 6;    // Really slow while in cage
	self.set (&qfields::yaw_speed, 6.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;  // used to stop death re-triggering
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_gibhealth = -1000;   // Special death sequence
	self.set (&qfields::ad_gibhealth, -1000.0f);
	// self.ad_pain_finished = self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::ad_pain_finished, 0.0f);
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
	// ad_eidolon_WaveSetupHP();
	qc::ad_eidolon_WaveSetupHP();
	// self.ad_th_checkattack = ad_EidolonCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_EidolonCheckAttack);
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
	QSETF(G->self, fld::origin_z, 606636, self->origin.z + 1.0f);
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
	// ad_spawn_marker(self.ad_movelast.origin+'0 0 8', ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(self->ad_movelast)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_MONAI_MAXEIDO;
	if (self->ad_tetherrange < 32.0f)
	{
		self.set (&qfields::ad_tetherrange, G->ad_MONAI_MAXEIDO);
	}
	// self.ad_message2 = self.target;
	self.set (&qfields::ad_message2, self->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	self.set (&qfields::ad_deathtarget, game::Str (QSTR(53425, "")));
	self.set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
	self.set (&qfields::target, game::Str (QSTR(53425, "")));
	// self.ad_th_stand = ad_eidolon_stand1;
	self.set (&qfields::ad_th_stand, G->ad_eidolon_stand1);
	// self.ad_th_walk = self.ad_th_run = ad_eidolon_walk1;
	self.set (&qfields::ad_th_run, G->ad_eidolon_walk1);
	self.set (&qfields::ad_th_walk, G->ad_eidolon_walk1);
	// self.think = self.ad_th_stand;
	self.set (&qfields::think, self->ad_th_stand);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.use = ad_eidolon_wakeup;
	self.set (&qfields::use, G->ad_eidolon_wakeup);
	// };
}

// ad/ad_mon_bosseidolon.qc:1007
void ad_monster_eidolon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eidolon, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bosseidolon.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(70204, "progs/mon_bosseidolon.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_PROJ_EIDO1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_EIDO1);
	// precache_model (ad_MODEL_PROJ_GROCK1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK1);
	// precache_model (ad_MODEL_PROJ_GROCK2);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GROCK2);
	// self.ad_gib1mdl = ad_MODEL_PROJ_GROCK1; // small golem rock
	self.set (&qfields::ad_gib1mdl, game::Str (G->ad_MODEL_PROJ_GROCK1));
	// self.ad_gib2mdl = ad_MODEL_PROJ_GROCK2; // medium golem rock
	self.set (&qfields::ad_gib2mdl, game::Str (G->ad_MODEL_PROJ_GROCK2));
	// self.ad_gib1frame = self.ad_gib2frame = 9;
	self.set (&qfields::ad_gib2frame, 9.0f);
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "eidolon/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(70205, "eidolon/idle1.wav")));
	// self.ad_idle_sound2 = "eidolon/idle2.wav";
	self.set (&qfields::ad_idle_sound2, game::Str (QSTR(70206, "eidolon/idle2.wav")));
	// self.ad_pain_sound = "eidolon/pain.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(70207, "eidolon/pain.wav")));
	// self.ad_sight_sound = "eidolon/sight.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(70208, "eidolon/sight.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound ("eidolon/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70203, "eidolon/death.wav"));
	// precache_sound ("eidolon/explode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70199, "eidolon/explode_death.wav"));
	// precache_sound ("eidolon/implode_death.wav");
	QBUILTIN(qb::precache_sound, QSTR(70202, "eidolon/implode_death.wav"));
	// precache_sound ("eidolon/elec_arch1.wav");
	QBUILTIN(qb::precache_sound, QSTR(70200, "eidolon/elec_arch1.wav"));
	// precache_sound ("eidolon/elec_arch2.wav");
	QBUILTIN(qb::precache_sound, QSTR(70201, "eidolon/elec_arch2.wav"));
	// precache_sound ("eidolon/attacka.wav");
	QBUILTIN(qb::precache_sound, QSTR(70145, "eidolon/attacka.wav"));
	// precache_sound ("eidolon/rock_hit1.wav");
	QBUILTIN(qb::precache_sound, QSTR(67652, "eidolon/rock_hit1.wav"));
	// precache_sound ("eidolon/rock_hit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(67653, "eidolon/rock_hit2.wav"));
	// precache_sound ("eidolon/attackc.wav");
	QBUILTIN(qb::precache_sound, QSTR(70173, "eidolon/attackc.wav"));
	// precache_sound (ad_SOUND_IMP_ROCK1);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK1);
	// precache_sound (ad_SOUND_IMP_ROCK2);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK2);
	// precache_sound (ad_SOUND_IMP_ROCK3);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK3);
	// precache_sound (ad_SOUND_IMP_ROCK4);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_IMP_ROCK4);
	// precache_sound ("eidolon/attacke.wav");
	QBUILTIN(qb::precache_sound, QSTR(70177, "eidolon/attacke.wav"));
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
	// self.ad_deathstring = " was pulverized by the Sculptor\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(70212, " was pulverized by the Sculptor\n")));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// self.ad_ticktimer = 0.05;   // Model animations at 20fps
	self.set (&qfields::ad_ticktimer, 0.0500000007f);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self.ofs ());
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.ad_pain_finished = time + ad_LARGE_TIMER;
	self.set (&qfields::ad_pain_finished, G->time + G->ad_LARGE_TIMER);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 200;   // 1/2 Shambler level
	self.set (&qfields::ad_pain_flinch, 200.0f);
	// self.ad_pain_timeout = 2;   // Stop constant pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_infightextra = 3;   // Crazy damage, noinfighting
	self.set (&qfields::ad_infightextra, 3.0f);
	// self.skin = 1;     // New rocky skin
	self.set (&qfields::skin, 1.0f);
	// self.ad_stepc1 = "eidolon/footstep1.wav";
	self.set (&qfields::ad_stepc1, game::Str (QSTR(70213, "eidolon/footstep1.wav")));
	// self.ad_stepc2 = "eidolon/footstep2.wav";
	self.set (&qfields::ad_stepc2, game::Str (QSTR(70214, "eidolon/footstep2.wav")));
	// self.ad_stepc3 = "eidolon/footstep3.wav";
	self.set (&qfields::ad_stepc3, game::Str (QSTR(70215, "eidolon/footstep3.wav")));
	// self.ad_stepc4 = "eidolon/footstep4.wav";
	self.set (&qfields::ad_stepc4, game::Str (QSTR(70216, "eidolon/footstep4.wav")));
	// self.ad_stepc5 = "eidolon/footstep1.wav";
	self.set (&qfields::ad_stepc5, game::Str (QSTR(70213, "eidolon/footstep1.wav")));
	// precache_sound (self.ad_stepc1);
	QBUILTIN(qb::precache_sound, self->ad_stepc1.bits ());
	// precache_sound (self.ad_stepc2);
	QBUILTIN(qb::precache_sound, self->ad_stepc2.bits ());
	// precache_sound (self.ad_stepc3);
	QBUILTIN(qb::precache_sound, self->ad_stepc3.bits ());
	// precache_sound (self.ad_stepc4);
	QBUILTIN(qb::precache_sound, self->ad_stepc4.bits ());
	// precache_sound (self.ad_stepc5);
	QBUILTIN(qb::precache_sound, self->ad_stepc5.bits ());
	// self.ad_steptype = ad_FS_TYPECUSTOM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_classtype = ad_CT_MONEIDOLON;
	self.set (&qfields::ad_classtype, G->ad_CT_MONEIDOLON);
	// self.ad_classgroup = ad_CG_STONE;
	self.set (&qfields::ad_classgroup, G->ad_CG_STONE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.style = 0;
	self.set (&qfields::style, 0.0f);
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[EIDO_BOSS]\b Missing trigger name!\n");
		QBUILTIN(qb::dprint, QSTR(70217, "........... Missing trigger name!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_eidolon_start;
	self.set (&qfields::use, G->ad_eidolon_start);
	// };
}

// ad/ad_mon_bosseidolon.qc:1120
void ad_monster_eidolon_wavetrig ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eidolon_wavetrig, 12);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_MONEIDOLONWAVE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONEIDOLONWAVE);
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
void ad_eidolon_angcheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_eidolon_angcheck (QV(OFS_PARM0), F(OFS_PARM1));
}
void ad_eidolon_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_eidolon_FindTarget ();
}
void ad_eidolon_WaveSetupHP ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_WaveSetupHP ();
	QCPP_DONEG();
}
void ad_eidolon_WaveCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_eidolon_WaveCheck ();
}
void ad_EidolonCheckAttack ()
{
	float *const qg = qcvm->globals;
	qc::ad_EidolonCheckAttack ();
	QCPP_DONEG();
}
void ad_eidolon_idle ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_idle ();
	QCPP_DONEG();
}
void ad_eidolon_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_stand1 ();
	QCPP_DONEG();
}
void ad_eidolon_move ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_move (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_eidolon_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_walk1 ();
	QCPP_DONEG();
}
void ad_eidolon_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_run1 ();
	QCPP_DONEG();
}
void ad_eidolon_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_create_attachment ();
	QCPP_DONEG();
}
void ad_eidolon_setup_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_setup_attachment ();
	QCPP_DONEG();
}
void ad_eidolon_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_finish_attachment ();
	QCPP_DONEG();
}
void ad_eidolon_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_remove_attachment ();
	QCPP_DONEG();
}
void ad_Fire_attackA ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_attackA (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_Setup_attackA ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_attackA (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_eidolon_attackA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackA2 ();
	QCPP_DONEG();
}
void ad_eidolon_attackA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackA1 ();
	QCPP_DONEG();
}
void ad_Fire_attackC ()
{
	float *const qg = qcvm->globals;
	qc::ad_Fire_attackC (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_eidolon_attackC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackC2 ();
	QCPP_DONEG();
}
void ad_eidolon_attackC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackC1 ();
	QCPP_DONEG();
}
void ad_Setup_attackE ()
{
	float *const qg = qcvm->globals;
	qc::ad_Setup_attackE (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_eidolon_attackE_firing ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE_firing ();
	QCPP_DONEG();
}
void ad_eidolon_attackE2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE2 ();
	QCPP_DONEG();
}
void ad_eidolon_attackE_turning ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE_turning ();
	QCPP_DONEG();
}
void ad_eidolon_attackE1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_attackE1 ();
	QCPP_DONEG();
}
void ad_eidolon_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painA2 ();
	QCPP_DONEG();
}
void ad_eidolon_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painB2 ();
	QCPP_DONEG();
}
void ad_eidolon_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painA1 ();
	QCPP_DONEG();
}
void ad_eidolon_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_painB1 ();
	QCPP_DONEG();
}
void ad_eidolon_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_eidolon_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_explode ();
	QCPP_DONEG();
}
void ad_eidolon_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_die2 ();
	QCPP_DONEG();
}
void ad_eidolon_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_die1 ();
	QCPP_DONEG();
}
void ad_eidolon_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_die ();
	QCPP_DONEG();
}
void ad_eidolon_free2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_free2 ();
	QCPP_DONEG();
}
void ad_eidolon_free1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_free1 ();
	QCPP_DONEG();
}
void ad_eidolon_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_wakeup ();
	QCPP_DONEG();
}
void ad_eidolon_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_eidolon_start ();
	QCPP_DONEG();
}
void ad_monster_eidolon ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eidolon ();
	QCPP_DONEG();
}
void ad_monster_eidolon_wavetrig ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eidolon_wavetrig ();
	QCPP_DONEG();
}
} // namespace qct
