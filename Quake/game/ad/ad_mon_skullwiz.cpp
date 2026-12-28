// ad_mon_skullwiz.cpp -- the game code of QuakeC's ad/ad_mon_skullwiz.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_skullwiz.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_mon.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_skullwiz.h"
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
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_skullw_stand1 = 17064;
constexpr int ad_skullw_stand2 = 17065;
constexpr int ad_skullw_stand3 = 17066;
constexpr int ad_skullw_stand4 = 17067;
constexpr int ad_skullw_stand5 = 17068;
constexpr int ad_skullw_stand6 = 17069;
constexpr int ad_skullw_stand7 = 17070;
constexpr int ad_skullw_stand8 = 17071;
constexpr int ad_skullw_stand9 = 17072;
constexpr int ad_skullw_stand10 = 17073;
constexpr int ad_skullw_stand11 = 17074;
constexpr int ad_skullw_stand12 = 17075;
constexpr int ad_skullw_stand13 = 17076;
constexpr int ad_skullw_stand14 = 17077;
constexpr int ad_skullw_walk1 = 17078;
constexpr int ad_skullw_walk2 = 17079;
constexpr int ad_skullw_walk3 = 17080;
constexpr int ad_skullw_walk4 = 17081;
constexpr int ad_skullw_walk5 = 17082;
constexpr int ad_skullw_walk6 = 17083;
constexpr int ad_skullw_walk7 = 17084;
constexpr int ad_skullw_walk8 = 17085;
constexpr int ad_skullw_walk9 = 17086;
constexpr int ad_skullw_walk10 = 17087;
constexpr int ad_skullw_walk11 = 17088;
constexpr int ad_skullw_walk12 = 17089;
constexpr int ad_skullw_walk13 = 17090;
constexpr int ad_skullw_walk14 = 17091;
constexpr int ad_skullw_walk15 = 17092;
constexpr int ad_skullw_walk16 = 17093;
constexpr int ad_skullw_transA1 = 17094;
constexpr int ad_skullw_transA2 = 17095;
constexpr int ad_skullw_transA3 = 17096;
constexpr int ad_skullw_transA4 = 17097;
constexpr int ad_skullw_transB1 = 17098;
constexpr int ad_skullw_transB2 = 17099;
constexpr int ad_skullw_transB3 = 17100;
constexpr int ad_skullw_stand = 17101;
constexpr int ad_skullw_walk = 17102;
constexpr int ad_skullw_run1 = 17103;
constexpr int ad_skullw_run2 = 17104;
constexpr int ad_skullw_run3 = 17105;
constexpr int ad_skullw_run4 = 17106;
constexpr int ad_skullw_run5 = 17107;
constexpr int ad_skullw_run6 = 17108;
constexpr int ad_skullw_run7 = 17109;
constexpr int ad_skullw_run8 = 17110;
constexpr int ad_skullw_run9 = 17111;
constexpr int ad_skullw_run10 = 17112;
constexpr int ad_skullw_run11 = 17113;
constexpr int ad_skullw_run12 = 17114;
constexpr int ad_skullw_run13 = 17115;
constexpr int ad_skullw_run14 = 17116;
constexpr int ad_skullw_tfin1 = 17117;
constexpr int ad_skullw_tfin2 = 17118;
constexpr int ad_skullw_tfin3 = 17119;
constexpr int ad_skullw_tfin4 = 17120;
constexpr int ad_skullw_tfin5 = 17121;
constexpr int ad_skullw_blink = 17122;
constexpr int ad_skullw_waitforlink = 17123;
constexpr int ad_skullw_checkblinklist = 17124;
constexpr int ad_skullw_tele1 = 17125;
constexpr int ad_skullw_tele2 = 17126;
constexpr int ad_skullw_tele3 = 17127;
constexpr int ad_skullw_tele4 = 17128;
constexpr int ad_skullw_tele6 = 17129;
constexpr int ad_skullw_tele8 = 17130;
constexpr int ad_skullw_tele9 = 17131;
constexpr int ad_skullw_tele10 = 17132;
constexpr int ad_skullw_tele11 = 17133;
constexpr int ad_skullw_tele12 = 17134;
constexpr int ad_skullw_tele13 = 17135;
constexpr int ad_skullw_fire = 17136;
constexpr int ad_skullw_attack1 = 17137;
constexpr int ad_skullw_attack2 = 17138;
constexpr int ad_skullw_attack3 = 17139;
constexpr int ad_skullw_attack4 = 17140;
constexpr int ad_skullw_attack5 = 17141;
constexpr int ad_skullw_attack6 = 17142;
constexpr int ad_skullw_attack7 = 17143;
constexpr int ad_skullw_attack8 = 17144;
constexpr int ad_skullw_poison_touch = 17145;
constexpr int ad_skullw_poison_think = 17146;
constexpr int ad_skullw_guardian = 17147;
constexpr int ad_skullw_create_attachment = 17148;
constexpr int ad_skullw_finish_attachment = 17149;
constexpr int ad_skullw_remove_attachment = 17150;
constexpr int ad_skullw_sumball = 17151;
constexpr int ad_skullw_summon1 = 17152;
constexpr int ad_skullw_summon2 = 17153;
constexpr int ad_skullw_summon3 = 17154;
constexpr int ad_skullw_summon4 = 17155;
constexpr int ad_skullw_summon5 = 17156;
constexpr int ad_skullw_summon6 = 17157;
constexpr int ad_skullw_summon7 = 17158;
constexpr int ad_skullw_summon8 = 17159;
constexpr int ad_skullw_summon9 = 17160;
constexpr int ad_skullw_summon10 = 17161;
constexpr int ad_skullw_summon11 = 17162;
constexpr int ad_skullw_summon12 = 17163;
constexpr int ad_skullw_summon13 = 17164;
constexpr int ad_skullw_summon14 = 17165;
constexpr int ad_skullw_summon15 = 17166;
constexpr int ad_skullw_magic = 17167;
constexpr int ad_skullw_phased = 17168;
constexpr int ad_skullw_wakeup = 17169;
constexpr int ad_skullw_painA1 = 17170;
constexpr int ad_skullw_painA2 = 17171;
constexpr int ad_skullw_painA3 = 17172;
constexpr int ad_skullw_painA4 = 17173;
constexpr int ad_skullw_painA5 = 17174;
constexpr int ad_skullw_painA6 = 17175;
constexpr int ad_skullw_painB1 = 17176;
constexpr int ad_skullw_painB3 = 17177;
constexpr int ad_skullw_painB4 = 17178;
constexpr int ad_skullw_painB5 = 17179;
constexpr int ad_skullw_painB6 = 17180;
constexpr int ad_skullw_painB7 = 17181;
constexpr int ad_skullw_painB8 = 17182;
constexpr int ad_skullw_painB9 = 17183;
constexpr int ad_skullw_painB10 = 17184;
constexpr int ad_skullw_painB11 = 17185;
constexpr int ad_skullw_pain = 17186;
constexpr int ad_skullw_fadeaway = 17187;
constexpr int ad_skullw_explode = 17188;
constexpr int ad_skullw_death1 = 17189;
constexpr int ad_skullw_death2 = 17190;
constexpr int ad_skullw_death3 = 17191;
constexpr int ad_skullw_death4 = 17192;
constexpr int ad_skullw_death5 = 17193;
constexpr int ad_skullw_death6 = 17194;
constexpr int ad_skullw_death7 = 17195;
constexpr int ad_skullw_death8 = 17196;
constexpr int ad_skullw_death9 = 17197;
constexpr int ad_skullw_death10 = 17198;
constexpr int ad_skullw_death11 = 17199;
constexpr int ad_skullw_death12 = 17200;
constexpr int ad_skullw_death13 = 17201;
constexpr int ad_skullw_death14 = 17202;
constexpr int ad_skullw_die = 17203;
constexpr int ad_monster_skullwiz = 17204;
constexpr int ad_info_skullwiz_link = 17205;
constexpr int ad_info_skullwiz_destination = 17206;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_find_minion_template_nl {69530}; // ".......... Cannot find minion template!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_target_or_targetname_nl {69541}; // "............... missing target or targetname\n"
constexpr game::StrImm monster_skullwizminion {57128}; // "monster_skullwizminion"
constexpr game::StrImm progs_h_skullwiz_mdl {69533}; // "progs/h_skullwiz.mdl"
constexpr game::StrImm progs_mon_skullwiz_mdl {69532}; // "progs/mon_skullwiz.mdl"
constexpr game::StrImm progs_w_skullbook_mdl {69534}; // "progs/w_skullbook.mdl"
constexpr game::StrImm skullwiz_attack_wav {69491}; // "skullwiz/attack.wav"
constexpr game::StrImm skullwiz_blinkin_wav {69485}; // "skullwiz/blinkin.wav"
constexpr game::StrImm skullwiz_blinkout_wav {69488}; // "skullwiz/blinkout.wav"
constexpr game::StrImm skullwiz_blinkspk1_wav {69486}; // "skullwiz/blinkspk1.wav"
constexpr game::StrImm skullwiz_blinkspk2_wav {69487}; // "skullwiz/blinkspk2.wav"
constexpr game::StrImm skullwiz_death_wav {69531}; // "skullwiz/death.wav"
constexpr game::StrImm skullwiz_idle1_wav {69535}; // "skullwiz/idle1.wav"
constexpr game::StrImm skullwiz_idle2_wav {69536}; // "skullwiz/idle2.wav"
constexpr game::StrImm skullwiz_pain1_wav {69537}; // "skullwiz/pain1.wav"
constexpr game::StrImm skullwiz_pain2_wav {69538}; // "skullwiz/pain2.wav"
constexpr game::StrImm skullwiz_poison_hit_wav {69495}; // "skullwiz/poison_hit.wav"
constexpr game::StrImm skullwiz_sight_wav {69539}; // "skullwiz/sight.wav"
constexpr game::StrImm skullwiz_skull1_wav {69489}; // "skullwiz/skull1.wav"
constexpr game::StrImm skullwiz_skull2_wav {69490}; // "skullwiz/skull2.wav"
constexpr game::StrImm skullwiz_summon_wav {69502}; // "skullwiz/summon.wav"
constexpr game::StrImm was_blown_apart_by_a_skull {69540}; // " was blown apart by a Skull Wizard\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_skullwiz.qc:58
static void ad_skullw_stand1_act (Ent)
{
	QCPP_VM ();
	// void() ad_skullw_stand1 =[ $stand1, ad_skullw_stand2 ] {
	// self.ad_idlebusy=ad_SKULLW_STAND; ad_monster_idle_sound();ad_ai_stand();};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_skullwiz.qc:75
static void ad_skullw_walk1_act (Ent)
{
	QCPP_VM ();
	// void() ad_skullw_walk1 =[ $walk1,  ad_skullw_walk2 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	// self.ad_idlebusy=ad_SKULLW_WALK; ad_monster_idle_sound();ad_ai_walk(2);};
	game::self ().set (&qfields::ad_idlebusy, G->VR_ATT_DAGGER_);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_skullwiz.qc:107
void ad_skullw_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_stand);
	// if (self.ad_idlebusy == ad_SKULLW_WALK) ad_skullw_transA1();
	if (E (G->self)->ad_idlebusy == G->VR_ATT_DAGGER_)
	{
		game::playFrame (G->ad_skullw_transA1);
		// };
		return;
	}
	// else ad_skullw_stand1();
	game::playFrame (G->ad_skullw_stand1);
	// };
}

// ad/ad_mon_skullwiz.qc:114
void ad_skullw_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_walk);
	// if (self.ad_idlebusy == ad_SKULLW_STAND) ad_skullw_transB1();
	if (E (G->self)->ad_idlebusy == G->TRUE_)
	{
		game::playFrame (G->ad_skullw_transB1);
		// };
		return;
	}
	// else ad_skullw_walk1();
	game::playFrame (G->ad_skullw_walk1);
	// };
}

// ad/ad_mon_skullwiz.qc:139
static void ad_skullw_tfin1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_tfin1 =[ $tele9, ad_skullw_tfin2 ] {
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// self.angles_y = self.ideal_yaw;
	QSETF (self, fld::angles_y, 582204, self->ideal_yaw);
	// sound (self, ad_CHAN_AUTO, "skullwiz/blinkin.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->cVR_OffHand, qstr::skullwiz_blinkin_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:149
static void ad_skullw_tfin5_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_tfin5 =[ $tele1, ad_skullw_run1 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_bodyphased = ad_MONAI_SKULLWSOLID;
	self.set (&qfields::ad_bodyphased, G->TRUE_);
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_skullwiz.qc:157
void ad_skullw_blink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_blink);
	float ad_dist, ad_edist, ad_blinkfinished, ad_blinkcount;
	int t2;
	glm::vec3 ad_org, ad_org_ofs, ad_angle_vec;
	// ad_blinkfinished = ad_TRUE; ad_blinkcount = 0;
	ad_blinkfinished = G->TRUE_;
	ad_blinkcount = 0.0f;
	// ad_org = ad_angle_vec = ad_org_ofs = '0 0 0';
	ad_org_ofs = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_angle_vec = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_org = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_org_ofs_z = self.height;
	ad_org_ofs.z = self->height;
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// traceline(self.origin, self.origin+ad_org_ofs, ad_TRUE, self);
	bi::traceline (self->origin, self->origin + ad_org_ofs, G->TRUE_, self);
	// ad_org_ofs = trace_endpos;
	ad_org_ofs = G->trace_endpos;
	// while(ad_blinkfinished) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_blinkfinished != 0.0f))
			break;
		// ad_blinkcount = ad_blinkcount + 1;  // next loop
		ad_blinkcount = ad_blinkcount + 1.0f;
		// ad_angle_vec_y = random() * 360;  // Random direction
		ad_angle_vec.y = qbi::random () * 360.0f;
		// makevectors(ad_angle_vec);    // make vector
		bi::makevectors (ad_angle_vec);
		// ad_dist = self.ad_distmin + (random() * self.ad_distmax);
		t2 = QI (self->ad_distmin);
		F (OFS_RETURN) = qbi::random ();
		ad_dist = QF (t2) + (F (OFS_RETURN) * self->ad_distmax);
		// ad_org = ad_org_ofs + (v_forward * ad_dist);
		ad_org = ad_org_ofs + (G->v_forward * ad_dist);
		// traceline(ad_org_ofs, ad_org, ad_TRUE, self);
		bi::traceline (ad_org_ofs, ad_org, G->TRUE_, self);
		// ad_dist = vlen(trace_endpos - ad_org_ofs) - 32;
		ad_dist = qbi::vlen (G->trace_endpos - ad_org_ofs) - 32.0f;
		// ad_org = ad_org_ofs + (v_forward * ad_dist);
		ad_org = ad_org_ofs + (G->v_forward * ad_dist);
		// ad_edist = vlen(self.enemy.origin - ad_org);
		ad_edist = qbi::vlen (E (self->enemy)->origin - ad_org);
		// if (ad_edist > ad_MONAI_MELEESKULLW) {
		if (ad_edist > G->QVR_WPNFLAG_SSG_SPENT_)
		{
			// traceline(ad_org, ad_org - '0 0 512', ad_TRUE, self);
			bi::traceline (ad_org, ad_org - glm::vec3 (0.0f, 0.0f, 512.0f), G->TRUE_, self);
			// ad_org = trace_endpos + self.view_ofs;
			ad_org = G->trace_endpos + self->view_ofs;
			// traceline(ad_org, self.origin, ad_TRUE, self);
			bi::traceline (ad_org, self->origin, G->TRUE_, self);
			// if (trace_fraction == 1) ad_blinkfinished = ad_FALSE;
			if (G->trace_fraction == 1.0f)
			{
				ad_blinkfinished = G->cVR_OffHand;
			}
			// if (ad_blinkcount > 10) {
		}
		if (!(ad_blinkcount > 10.0f))
			continue;
		// ad_blinkfinished = ad_FALSE;
		ad_blinkfinished = G->cVR_OffHand;
		// ad_org = self.origin;
		ad_org = self->origin;
	}
	// }
	// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// setorigin(self, ad_org);      // move to new location
	bi::setorigin (self, ad_org);
	// if (!ad_walkmove (0, 0)) {
	t2 = QI (qc::ad_walkmove (self, 0.0f, 0.0f));
	if (!t2)
	{
		// self.solid = ad_SOLID_NOT;     // No world interaction yet
		self.set (&qfields::solid, 0.0f);
		// setmodel(self,"");      // Turn off model
		bi::setmodel (self, qstr::empty);
		// setorigin(self, self.oldorigin);  // restore original location
		bi::setorigin (self, self->oldorigin);
		// self.nextthink = time + 1;    // Keep checking
		self.set (&qfields::nextthink, G->time + 1.0f);
		// self.think = ad_skullw_blink;
		self.set (&qfields::think, G->ad_skullw_blink);
		// };
		return;
	}
	// else ad_skullw_tfin1();
	game::playFrame (G->ad_skullw_tfin1, self);
	// };
}

// ad/ad_mon_skullwiz.qc:237
void ad_skullw_waitforlink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_waitforlink);
	float t0;
	int t1;
	// self.nextthink = time + 0.5 + random();
	t0 = G->time + 0.5f;
	t0 = t0 + qbi::random ();
	self.set (&qfields::nextthink, t0);
	// self.think = ad_skullw_waitforlink;
	self.set (&qfields::think, G->ad_skullw_waitforlink);
	// setorigin(self, self.ad_movelast.origin); // move to new location
	bi::setorigin (self, E (self->ad_movelast)->origin);
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, G->cVR_OffHand));
	// if (self.ad_enemydist > self.ad_movelast.distance || self.enemy.health < 1) {
	t1 = QI (E (self->ad_movelast)->distance);
	t0 = self->ad_enemydist > QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (self->enemy)->health < 1.0f);
	}
	if (t0 || QF (t1))
	{
		// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
		self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setmodel(self, self.mdl);     // Setup model
		bi::setmodel (self, self->mdl);
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
		bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
		// if (!ad_walkmove (0, 0)) {
		t0 = qc::ad_walkmove (self, 0.0f, 0.0f);
		if (!QI (t0))
		{
			// self.solid = ad_SOLID_NOT;     // No world interaction yet
			self.set (&qfields::solid, 0.0f);
			// setmodel(self,"");      // Turn off model
			bi::setmodel (self, qstr::empty);
			// };
			return;
		}
		// else ad_skullw_tfin1();
		game::playFrame (G->ad_skullw_tfin1, self);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:260
void ad_skullw_checkblinklist (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_checkblinklist);
	// if (self.ad_movelast.ad_classtype != ad_CT_SKULLTELEPORT) {
	if (E (self->ad_movelast)->ad_classtype != G->ad_CT_SKULLTELEPORT)
	{
		// self.ad_movelast = find(world,targetname,self.ad_target2);
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_target2));
		// if (self.ad_movelast.ad_classtype == ad_CT_SKULLTELEPORT)
		if (E (self->ad_movelast)->ad_classtype == G->ad_CT_SKULLTELEPORT)
		{
			// ad_skullw_waitforlink();
			qc::ad_skullw_waitforlink (self);
			// else {
			return;
		}
		// self.ad_target2 = "";
		self.set (&qfields::ad_target2, qstr::empty);
		// ad_skullw_blink();
		qc::ad_skullw_blink (self);
		// };
		return;
	}
	// self.ad_movelast = self.ad_movelast.enemy;
	self.set (&qfields::ad_movelast, E (self->ad_movelast)->enemy);
	// ad_skullw_waitforlink();
	qc::ad_skullw_waitforlink (self);
	// };
}

// ad/ad_mon_skullwiz.qc:283
static void ad_skullw_tele1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_tele1 =[ $spellB3, ad_skullw_tele2    ] {
	float t0;
	// self.ad_pain_finished = time + 1;    // no pain during teleportation
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "skullwiz/blinkspk1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::skullwiz_blinkspk1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_VOICE, "skullwiz/blinkspk2.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::skullwiz_blinkspk2_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:292
static void ad_skullw_tele8_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_tele8 =[ $tele1,  ad_skullw_tele9 ] {
	// self.takedamage = ad_DAMAGE_NO; // No damage or impact, phasing out
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.ad_bodyphased = ad_MONAI_SKULLWINVIS;
	self.set (&qfields::ad_bodyphased, G->VR_ATT_DAGGER_);
	// ad_particle_explode(self.origin, 100, 1, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode (self, self->origin, 100.0f, 1.0f, self->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// sound (self, ad_CHAN_VOICE, "skullwiz/blinkout.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::skullwiz_blinkout_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:303
void ad_skullw_tele13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_tele13);
	// setmodel(self,"");
	bi::setmodel (self, qstr::empty);
	// if (self.ad_target2 != "") ad_skullw_checkblinklist();
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_skullw_checkblinklist (self);
		// };
		return;
	}
	// else ad_skullw_blink();
	qc::ad_skullw_blink (self);
	// };
}

// ad/ad_mon_skullwiz.qc:314
void ad_skullw_fire (Ent self, glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_fire);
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "skullwiz/skull1.wav", 1, ad_ATTN_NORM);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (self, G->TRUE_, qstr::skullwiz_skull1_wav, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "skullwiz/skull2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->TRUE_, qstr::skullwiz_skull2_wav, 1.0f, G->TRUE_);
		// ad_ai_face();
	}
	qc::ad_ai_face (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
	// self.ad_attack_speed = ad_SPEED_SWIZMISSILE + (ad_skill * ad_SPEED_SWIZSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_DEFLECTROCKET + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SKULLW, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SKULLW, self->ad_attack_speed);
	// };
}

// ad/ad_mon_skullwiz.qc:340
static void ad_skullw_attack6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_attack6 =[ $spellA12, ad_skullw_attack7 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_skullw_attack6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_skullw_attack6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_skullw_fire('30 0 16');};
	qc::ad_skullw_fire (self, glm::vec3 (30.0f, 0.0f, 16.0f));
}

// ad/ad_mon_skullwiz.qc:350
void ad_skullw_poison_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_poison_touch);
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_TEMPSTREAM) return;
	if (E (G->other)->ad_classtype == G->ad_CT_TEMPSTREAM)
	{
		return;
	}
	// if (other.health > 0) return;
	if (E (G->other)->health > 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + 1;
	self.set (&qfields::ad_attack_finished, G->time + 1.0f);
	// self.modelindex = 0;   // Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_skullwiz.qc:365
void ad_skullw_poison_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_poison_think);
	float t0, t1;
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = self->velocity.z + 10.0f;
	t1 = qbi::random () * 20.0f;
	t0 = t0 + t1;
	QSETF (self, fld::velocity_z, 582590, t0);
	// self.velocity = self.velocity - (self.velocity * 0.125);
	self.set (&qfields::velocity, self->velocity - (self->velocity * 0.125f));
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove (self);
		// };
		return;
	}
	// else self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_skullwiz.qc:377
void ad_skullw_guardian ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_guardian);
	float ad_poison_loop, t2;
	glm::vec3 ad_poison_angles, ad_org, ad_dir;
	// if (!self.ad_poisonous) return;
	if (!QI (E (G->self)->ad_poisonous))
	{
		return;
	}
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove (G->self, 1.0f);
	// sound (self, ad_CHAN_WEAPON, "skullwiz/poison_hit.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::skullwiz_poison_hit_wav, 1.0f, G->TRUE_);
	// if (other.takedamage) {
	if (E (G->other)->takedamage != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, ad_DAMAGE_SWIZPOISON, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), G->IID_LAVA_NAILGUN_, G->TRUE_);
		// if (other.flags & ad_FL_CLIENT) ad_PoisonDeBuff(other);
		if ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			qc::ad_PoisonDeBuff (G->other);
		}
		// ad_poison_loop = 0;
	}
	ad_poison_loop = 0.0f;
	// ad_poison_angles = '0 0 0';
	ad_poison_angles = glm::vec3 (0.0f, 0.0f, 0.0f);
	// while (ad_poison_loop < 360) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_poison_loop < 360.0f))
			break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (bi::spawn ().ofs ());
		// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
		G->ad_newmis.set (&qfields::ad_classtype, G->ad_CT_TEMPSTREAM);
		// ad_newmis.movetype = ad_MOVETYPE_FLY;  // Fly, no gravity
		G->ad_newmis.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
		G->ad_newmis.set (&qfields::solid, G->TRUE_);
		// setmodel(ad_newmis, ad_SBURST_POISON);
		bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_POISON));
		// ad_org = self.origin;
		ad_org = E (G->self)->origin;
		// ad_org_z = ad_org_z + (ad_crandom() * 24);
		t2 = qc::ad_crandom () * 24.0f;
		ad_org.z = ad_org.z + t2;
		// setorigin(ad_newmis, ad_org);
		bi::setorigin (G->ad_newmis, ad_org);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_poison_angles_y = ad_poison_loop;
		ad_poison_angles.y = ad_poison_loop;
		// makevectors(ad_poison_angles);
		bi::makevectors (ad_poison_angles);
		// ad_dir = ad_vecrand(0,50,ad_FALSE);
		ad_dir = qc::ad_vecrand (0.0f, 50.0f, G->cVR_OffHand);
		// ad_dir = ad_dir + (v_forward * (400 + random() * 50));
		t2 = qbi::random () * 50.0f;
		ad_dir = ad_dir + (G->v_forward * (400.0f + t2));
		// ad_newmis.velocity = ad_dir;
		G->ad_newmis.set (&qfields::velocity, ad_dir);
		// ad_newmis.count = 6;
		G->ad_newmis.set (&qfields::count, 6.0f);
		// ad_newmis.frame = rint(random()*2);
		F (OFS_RETURN) = qbi::rint (qbi::random () * 2.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			G->ad_newmis.set (&qfields::effects, E (G->ad_newmis)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_newmis.think = ad_skullw_poison_think;
		G->ad_newmis.set (&qfields::think, G->ad_skullw_poison_think);
		// ad_newmis.touch = ad_skullw_poison_touch;
		G->ad_newmis.set (&qfields::touch, G->ad_skullw_poison_touch);
		// ad_newmis.nextthink = time + 0.1;
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		// ad_poison_loop = ad_poison_loop + rint(random()*15);
		ad_poison_loop = ad_poison_loop + qbi::rint (qbi::random () * 15.0f);
	}
	// }
	// };
}

// ad/ad_mon_skullwiz.qc:433
void ad_skullw_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_SWBALL;
		self->ad_attachment.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_SWBALL));
	}
	// };
}

// ad/ad_mon_skullwiz.qc:445
void ad_skullw_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:454
void ad_skullw_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:465
void ad_skullw_sumball (Ent self, glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_sumball);
	float t0;
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		self->ad_attachment.set (&qfields::state, G->TRUE_);
		// setorigin(self.ad_attachment, self.pos2);
		bi::setorigin (self->ad_attachment, self->pos2);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = 0;
		self->ad_attachment.set (&qfields::skin, 0.0f);
		// self.ad_attachment.alpha = 0.85;
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// setorigin(self.ad_attachment, ad_org);
	bi::setorigin (self->ad_attachment, ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (QI (t0), fld::angles_y, 582781, F (OFS_RETURN));
	// self.ad_attachment.frame = ad_dbframe;
	self->ad_attachment.set (&qfields::frame, ad_dbframe);
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos2, 3, 1, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	if (self->aflag == G->TRUE_)
	{
		qc::ad_particle_explode (self, self->pos2, 3.0f, 1.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:503
static void ad_skullw_summon3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_summon3 =[ $summon5, ad_skullw_summon4 ] {
	// ad_ai_face(); ad_skullw_sumball('23 -3 7',1);
	qc::ad_ai_face (self);
	qc::ad_skullw_sumball (self, glm::vec3 (23.0f, -3.0f, 7.0f), 1.0f);
	// sound (self, ad_CHAN_BODY, "skullwiz/summon.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::skullwiz_summon_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_skullwiz.qc:516
static void ad_skullw_summon7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_summon7 =[ $summon13, ad_skullw_summon8 ] {
	glm::vec3 v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + self.view_ofs + v_forward*64 + v_up*16;
	v0 = self->origin + self->view_ofs;
	v0 = v0 + (G->v_forward * 64.0f);
	self.set (&qfields::pos1, v0 + (G->v_up * 16.0f));
	// self.aflag = ad_find_minionspace(self.pos1);
	self.set (&qfields::aflag, qc::ad_find_minionspace (self->pos1));
	// if (self.aflag == ad_TRUE) {
	if (self->aflag == G->TRUE_)
	{
		// ad_minion_lostsoul(self.pos1, self.enemy);
		qc::ad_minion_lostsoul (self->pos1, self->enemy);
		// self.pos2 = self.pos1 - '0 0 16'; // Where to spawn particles
		self.set (&qfields::pos2, self->pos1 - glm::vec3 (0.0f, 0.0f, 16.0f));
		// ad_skullw_sumball('26 -4 14',4);
		qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -4.0f, 14.0f), 4.0f);
	}
	// };
}

// ad/ad_mon_skullwiz.qc:544
static void ad_skullw_summon13_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_summon13 =[ $summon25, ad_skullw_summon14 ] {ad_skullw_finish_attachment();
	qc::ad_skullw_finish_attachment (self);
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos1, 15, 2, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);};
	if (self->aflag == G->TRUE_)
	{
		qc::ad_particle_explode (self, self->pos1, 15.0f, 2.0f, self->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
}

// ad/ad_mon_skullwiz.qc:547
static void ad_skullw_summon15_act (Ent self)
{
	// void() ad_skullw_summon15 =[ $summon29, ad_skullw_run1 ] {
	float t0;
	// ad_ai_face();ad_SUB_AttackFinished (1 + 2*random());};
	qc::ad_ai_face (self);
	t0 = 2.0f * qbi::random ();
	qc::ad_SUB_AttackFinished (self, 1.0f + t0);
}

// ad/ad_mon_skullwiz.qc:554
void ad_skullw_magic ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_magic);
	float t0, t1;
	int ad_miniondef;
	// ad_skullw_create_attachment();
	qc::ad_skullw_create_attachment (game::self ());
	// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS && !self.ad_minion_active) {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !E (G->self)->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_skullwizminion");
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_skullwizminion).ofs ();
		// if (ad_miniondef.ad_classtype == ad_CT_CACHELOSTSOUL) ad_setup_minionsupport();
		if (E (ad_miniondef)->ad_classtype == G->ad_CT_CACHELOSTSOUL)
		{
			qc::ad_setup_minionsupport (game::self ());
			// else {
			// dprint("\b[SKULLWIZ]\b Cannot find minion template!\n");
		}
		else
		{
			bi::dprint (qstr::cannot_find_minion_template_nl);
			// self.spawnflags = self.spawnflags - ad_MON_SKULLWIZ_MINIONS;
			game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS) {
		if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (ad_query_minionactive(self) == ad_TRUE) ad_skullw_summon1();
			F (OFS_RETURN) = qc::ad_query_minionactive (G->self);
			if (F (OFS_RETURN) == G->TRUE_)
			{
				game::playFrame (G->ad_skullw_summon1);
				// else {
				return;
			}
			// if (self.ad_minion_baseattack > 0 ) ad_skullw_attack1();
			if (E (G->self)->ad_minion_baseattack > 0.0f)
			{
				game::playFrame (G->ad_skullw_attack1);
				// else ad_skullw_run1();
				return;
			}
			game::playFrame (G->ad_skullw_run1);
			// else ad_skullw_attack1();
			return;
		}
		game::playFrame (G->ad_skullw_attack1);
		// };
		return;
	}
	// else ad_skullw_attack1();
	game::playFrame (G->ad_skullw_attack1);
	// };
}

// ad/ad_mon_skullwiz.qc:590
void ad_skullw_phased ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_phased);
	float t0;
	// self.nextthink = time + 0.1; // Keep looking for player
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_skullw_phased;  // Keep looping
	game::self ().set (&qfields::think, G->ad_skullw_phased);
	// if (random() < 0.02)
	t0 = qbi::random () < 0.0199999996f;
	if (QI (t0))
	{
		// ad_particle_explode(self.origin, rint(10+random()*10), 1, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
		t0 = qbi::random () * 10.0f;
		qc::ad_particle_explode (game::self (),
		                         E (G->self)->origin,
		                         qbi::rint (10.0f + t0),
		                         1.0f,
		                         E (G->self)->ad_part_style,
		                         G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// ad_monster_idle_sound();    // High chance of idle sound
	qc::ad_monster_idle_sound (game::self ());
	// ad_ai_stand();      // Keep looking
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_skullwiz.qc:601
void ad_skullw_wakeup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_wakeup);
	int t0;
	// self.ad_th_stand = ad_skullw_stand;
	self.set (&qfields::ad_th_stand, G->ad_skullw_stand);
	// self.ad_th_walk = ad_skullw_walk;
	self.set (&qfields::ad_th_walk, G->ad_skullw_walk);
	// self.ad_th_run = ad_skullw_run1;
	self.set (&qfields::ad_th_run, G->ad_skullw_run1);
	// self.ad_th_missile = ad_skullw_magic;
	self.set (&qfields::ad_th_missile, G->ad_skullw_magic);
	// self.ad_th_melee = ad_skullw_tele1;
	self.set (&qfields::ad_th_melee, G->ad_skullw_tele1);
	// self.ad_th_updmissile = ad_skullw_guardian;
	self.set (&qfields::ad_th_updmissile, G->ad_skullw_guardian);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// if (!ad_walkmove (0, 0)) {
	t0 = QI (qc::ad_walkmove (self, 0.0f, 0.0f));
	if (!t0)
	{
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// setmodel(self,"");
		bi::setmodel (self, qstr::empty);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = ad_skullw_blink;
		self.set (&qfields::think, G->ad_skullw_blink);
		// };
		return;
	}
	// else ad_skullw_tfin1();
	game::playFrame (G->ad_skullw_tfin1, self);
	// };
}

// ad/ad_mon_skullwiz.qc:650
void ad_skullw_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_pain);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_bodyphased == ad_MONAI_SKULLWINVIS) return;
	if (self->ad_bodyphased == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// ad_skullw_finish_attachment();
	qc::ad_skullw_finish_attachment (self);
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
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.85) ad_skullw_painA1(); // classic, body recoil
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_skullw_painA1);
				// };
				return;
			}
			// else ad_skullw_painB1();     // Really long version
			game::playFrame (G->ad_skullw_painB1);
		}
		// };
	}
}

// ad/ad_mon_skullwiz.qc:671
void ad_skullw_fadeaway (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_fadeaway);
	// ad_particle_explode(self.origin, 100, 3, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode (self, self->origin, 100.0f, 3.0f, self->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.think = ad_model_fade;
	self.set (&qfields::think, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_mon_skullwiz.qc:682
void ad_skullw_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_explode);
	// self.health = ad_MON_NOGIBVELOCITY; // Low gib directional modifier
	self.set (&qfields::health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_particle_explode(self.origin, 100, 3, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode (self, self->origin, 100.0f, 3.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.ad_gib2skin = self.ad_exactskin;  // Update book skin
	self.set (&qfields::ad_gib2skin, self->ad_exactskin);
	// ad_ThrowGib(11,1); ad_ThrowGib(12,1);  // Throw head and book
	qc::ad_ThrowGib (self, 11.0f, 1.0f);
	qc::ad_ThrowGib (self, 12.0f, 1.0f);
	// };
}

// ad/ad_mon_skullwiz.qc:703
static void ad_skullw_death14_act (Ent self)
{
	QCPP_VM ();
	// void() ad_skullw_death14 =[ $death15, ad_skullw_death14] {
	float t1;
	int t0;
	// self.think = ad_skullw_fadeaway;
	self.set (&qfields::think, G->ad_skullw_fadeaway);
	// self.nextthink = time + 8 + random() * 8;
	t0 = QI (G->time + 8.0f);
	t1 = qbi::random () * 8.0f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// ad/ad_mon_skullwiz.qc:711
void ad_skullw_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skullw_die);
	// sound (self, ad_CHAN_VOICE, "skullwiz/death.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::skullwiz_death_wav, 1.0f, G->TRUE_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// ad_skullw_remove_attachment();
	qc::ad_skullw_remove_attachment (game::self ());
	// if (self.health < -40) {
	if (E (G->self)->health < -40.0f)
	{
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
		// ad_SpawnExplosion(ad_EXPLODE_MED, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (G->VR_ATT_DAGGER_, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		// self.health = ad_MON_NOGIBVELOCITY; // Low gib directional modifier
		game::self ().set (&qfields::health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// self.ad_gib2skin = self.ad_exactskin;  // Update book skin
		game::self ().set (&qfields::ad_gib2skin, E (G->self)->ad_exactskin);
		// ad_ThrowGib(11,1); ad_ThrowGib(12,1);  // Throw head and book
		qc::ad_ThrowGib (game::self (), 11.0f, 1.0f);
		qc::ad_ThrowGib (game::self (), 12.0f, 1.0f);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// };
		return;
	}
	// ad_particle_explode(self.origin, 100, 3, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode (game::self (),
	                         E (G->self)->origin,
	                         100.0f,
	                         3.0f,
	                         E (G->self)->ad_part_style,
	                         G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// ad_skullw_death1();
	game::playFrame (G->ad_skullw_death1);
	// };
}

// ad/ad_mon_skullwiz.qc:747
void ad_monster_skullwiz ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_skullwiz);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_skullwiz.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_skullwiz_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_SWSKULL);  // explosive flaming skull
	bi::precache_model (Str (G->ad_MODEL_PROJ_SWSKULL));
	// precache_model (ad_MODEL_PROJ_SWSKULLP);  // explosive poison skull
	bi::precache_model (Str (G->ad_MODEL_PROJ_SWSKULLP));
	// precache_model (ad_MODEL_PROJ_SWBALL);   // Purple minion ball
	bi::precache_model (Str (G->ad_MODEL_PROJ_SWBALL));
	// precache_model (ad_SBURST_POISON);    // Poison explosion
	bi::precache_model (Str (G->ad_SBURST_POISON));
	// self.ad_gib1mdl = "progs/h_skullwiz.mdl";  // Skull head
	self.set (&qfields::ad_gib1mdl, qstr::progs_h_skullwiz_mdl);
	// self.ad_gib2mdl = "progs/w_skullbook.mdl";  // Unique book item
	self.set (&qfields::ad_gib2mdl, qstr::progs_w_skullbook_mdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// self.ad_idle_sound = "skullwiz/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::skullwiz_idle1_wav);
	// self.ad_idle_sound2 = "skullwiz/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::skullwiz_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound ("skullwiz/death.wav");
	bi::precache_sound (qstr::skullwiz_death_wav);
	// self.ad_pain_sound = "skullwiz/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::skullwiz_pain1_wav);
	// self.ad_pain_sound2 = "skullwiz/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::skullwiz_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("skullwiz/attack.wav");  // fire spell
	bi::precache_sound (qstr::skullwiz_attack_wav);
	// precache_sound ("skullwiz/skull1.wav");  // Screaming skull attack
	bi::precache_sound (qstr::skullwiz_skull1_wav);
	// precache_sound ("skullwiz/skull2.wav");
	bi::precache_sound (qstr::skullwiz_skull2_wav);
	// precache_sound ("skullwiz/summon.wav");
	bi::precache_sound (qstr::skullwiz_summon_wav);
	// precache_sound ("skullwiz/poison_hit.wav"); // Guardian Explosion
	bi::precache_sound (qstr::skullwiz_poison_hit_wav);
	// precache_sound ("skullwiz/blinkspk1.wav"); // Talk casting blink spell
	bi::precache_sound (qstr::skullwiz_blinkspk1_wav);
	// precache_sound ("skullwiz/blinkspk2.wav");
	bi::precache_sound (qstr::skullwiz_blinkspk2_wav);
	// precache_sound ("skullwiz/blinkout.wav"); // Sound of blink animation
	bi::precache_sound (qstr::skullwiz_blinkout_wav);
	// precache_sound ("skullwiz/blinkin.wav");
	bi::precache_sound (qstr::skullwiz_blinkin_wav);
	// self.ad_sight_sound = "skullwiz/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::skullwiz_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 120.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 50;   // Armour strength robes!
	self.set (&qfields::ad_pain_flinch, 50.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM; // Humanoid footsteps
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_poisonous = ad_FALSE;   // Only Guardians can be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was blown apart by a Skull Wizard\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_apart_by_a_skull);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_idlebusy = ad_SKULLW_STAND;
	self.set (&qfields::ad_idlebusy, G->TRUE_);
	// if (self.height <= 0) self.height = ad_SKULLW_HEIGHT;
	if (self->height <= 0.0f)
	{
		self.set (&qfields::height, G->HIT_NEAR_);
	}
	// if (self.ad_distmin <= 0) self.ad_distmin = ad_SKULLW_DISTMIN;
	if (self->ad_distmin <= 0.0f)
	{
		self.set (&qfields::ad_distmin, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	// if (self.ad_distmax <= 0) self.ad_distmax = ad_SKULLW_DISTMAX;
	if (self->ad_distmax <= 0.0f)
	{
		self.set (&qfields::ad_distmax, G->FL_ONGROUND_);
	}
	// if (!self.ad_bodyphased) self.ad_bodyphased = ad_MONAI_SKULLWSOLID;
	if (!QI (self->ad_bodyphased))
	{
		self.set (&qfields::ad_bodyphased, G->TRUE_);
		// else self.ad_bodyphased = ad_MONAI_SKULLWINVIS;
	}
	else
	{
		self.set (&qfields::ad_bodyphased, G->VR_ATT_DAGGER_);
		// self.ad_th_checkattack = ad_SkullWizCheckAttack;
	}
	self.set (&qfields::ad_th_checkattack, G->ad_SkullWizCheckAttack);
	// self.ad_th_updmissile = ad_skullw_guardian;
	self.set (&qfields::ad_th_updmissile, G->ad_skullw_guardian);
	// self.ad_th_pain = ad_skullw_pain;
	self.set (&qfields::ad_th_pain, G->ad_skullw_pain);
	// self.ad_th_die = ad_skullw_die;
	self.set (&qfields::ad_th_die, G->ad_skullw_die);
	// if (self.ad_bodyphased == ad_MONAI_SKULLWINVIS) {
	if (self->ad_bodyphased == G->VR_ATT_DAGGER_)
	{
		// self.ad_th_stand = ad_skullw_phased;
		self.set (&qfields::ad_th_stand, G->ad_skullw_phased);
		// self.ad_th_walk = ad_skullw_phased;
		self.set (&qfields::ad_th_walk, G->ad_skullw_phased);
		// self.ad_th_run = ad_skullw_wakeup;
		self.set (&qfields::ad_th_run, G->ad_skullw_wakeup);
		// self.ad_th_missile = ad_skullw_wakeup;
		self.set (&qfields::ad_th_missile, G->ad_skullw_wakeup);
		// self.ad_th_melee = ad_skullw_wakeup;
		self.set (&qfields::ad_th_melee, G->ad_skullw_wakeup);
		// else {
		// self.ad_th_stand = ad_skullw_stand;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_skullw_stand);
		// self.ad_th_walk = ad_skullw_walk;
		self.set (&qfields::ad_th_walk, G->ad_skullw_walk);
		// self.ad_th_run = ad_skullw_run1;
		self.set (&qfields::ad_th_run, G->ad_skullw_run1);
		// self.ad_th_missile = ad_skullw_magic;
		self.set (&qfields::ad_th_missile, G->ad_skullw_magic);
		// self.ad_th_melee = ad_skullw_tele1;
		self.set (&qfields::ad_th_melee, G->ad_skullw_tele1);
		// self.ad_classtype = ad_CT_MONSKULLW;
	}
	self.set (&qfields::ad_classtype, G->ad_CT_MONSKULLW);
	// self.ad_classgroup = ad_CG_WIZARD;
	self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health * 1.5;   // 150% HP
		self.set (&qfields::health, self->health * 1.5f);
		// if (!self.ad_exactskin) self.ad_exactskin = 2; // Black robes
		if (!QI (self->ad_exactskin))
		{
			self.set (&qfields::ad_exactskin, 2.0f);
		}
		// else if (self.spawnflags & ad_MON_SKULLWIZ_GUARDIAN) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.health = self.health * 2;    // 200% HP
		self.set (&qfields::health, self->health * 2.0f);
		// if (!self.ad_exactskin) self.ad_exactskin = 3; // Green robes
		if (!QI (self->ad_exactskin))
		{
			self.set (&qfields::ad_exactskin, 3.0f);
		}
		// self.ad_poisonous = ad_TRUE;      // Explosive Poison
		self.set (&qfields::ad_poisonous, G->TRUE_);
	}
	// if (self.ad_exactskin == 1) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
	switch (qcpp_case (self->ad_exactskin))
	{
		case 1:
			self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
			// else if (self.ad_exactskin == 2) self.ad_part_style = ad_PARTICLE_BURST_PURPLE;
			break;
		case 2:
			self.set (&qfields::ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			// else if (self.ad_exactskin == 3) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
			break;
		case 3:
			self.set (&qfields::ad_part_style, G->VR_ATT_DAGGER_);
			// else if (self.ad_exactskin == 4) self.ad_part_style = ad_PARTICLE_BURST_WHITE;
			break;
		case 4:
			self.set (&qfields::ad_part_style, G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// else self.ad_part_style = ad_PARTICLE_BURST_RED;
			break;
		default:
			self.set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_monster_start();
			break;
	}
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_skullwiz.qc:875
void ad_info_skullwiz_link ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skullwiz_link);
	float ad_loopcondition;
	int ad_currlink, ad_master;
	// if (self.enemy) return;
	if (E (G->self)->enemy)
	{
		return;
	}
	// ad_master = self;
	ad_master = G->self.ofs ();
	// ad_loopcondition = ad_TRUE;
	ad_loopcondition = G->TRUE_;
	// while (ad_loopcondition)
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopcondition != 0.0f))
			break;
		// self.enemy = ad_master;
		game::self ().set (&qfields::enemy, Ent (ad_master));
		// ad_currlink = find(world, targetname, self.target);
		ad_currlink = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
		// if (!ad_currlink || ad_currlink == ad_master)
		if (QCPP_ENOT (ad_currlink) || (ad_currlink == ad_master))
		{
			// ad_loopcondition = ad_FALSE;
			ad_loopcondition = G->cVR_OffHand;
			// else {
			continue;
		}
		// self.enemy = ad_currlink;
		game::self ().set (&qfields::enemy, Ent (ad_currlink));
		// self = ad_currlink;
		G->self = Ent (ad_currlink);
	}
	// }
	// };
}

// ad/ad_mon_skullwiz.qc:905
void ad_info_skullwiz_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skullwiz_destination);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "" || self.target == "") {
	t0 = QI (QCPP_SEQ (self->targetname, qstr::empty));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (self->target, qstr::empty));
	}
	if (QF (t0) || QF (t1))
	{
		// dprint("\b[SKULLWIZ_DEST]\b missing target or targetname\n");
		bi::dprint (qstr::missing_target_or_targetname_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.ad_classtype = ad_CT_SKULLTELEPORT;
	self.set (&qfields::ad_classtype, G->ad_CT_SKULLTELEPORT);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// if (self.distance <=0) self.distance = ad_MONAI_MELEESKULLW;
	if (self->distance <= 0.0f)
	{
		self.set (&qfields::distance, G->QVR_WPNFLAG_SSG_SPENT_);
	}
	// self.state = ad_FALSE;
	self.set (&qfields::state, 0.0f);
	// if (self.targetname == self.target) {
	if (QCPP_SEQ (self->targetname, self->target))
	{
		// self.enemy = self;
		self.set (&qfields::enemy, self);
		// self.owner = self;
		self.set (&qfields::owner, self);
		// };
		return;
	}
	// self.think = ad_info_skullwiz_link;
	self.set (&qfields::think, G->ad_info_skullwiz_link);
	// self.nextthink = time + 0.2 + random();
	t0 = QI (G->time + 0.200000003f);
	t0 = QI (QF (t0) + qbi::random ());
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_skullwiz[] = {
	// ad/ad_mon_skullwiz.qc:58
	{fnum::ad_skullw_stand1, 106, fnum::ad_skullw_stand2, ad_skullw_stand1_act}, // $stand1
	{fnum::ad_skullw_stand2, 123, fnum::ad_skullw_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand18
	{fnum::ad_skullw_stand3, 121, fnum::ad_skullw_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand16
	{fnum::ad_skullw_stand4, 119, fnum::ad_skullw_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand14
	{fnum::ad_skullw_stand5, 117, fnum::ad_skullw_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_skullw_stand6, 108, fnum::ad_skullw_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_skullw_stand7, 110, fnum::ad_skullw_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_skullw_stand8, 112, fnum::ad_skullw_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_skullw_stand9, 114, fnum::ad_skullw_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_skullw_stand10, 116, fnum::ad_skullw_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_skullw_stand11, 118, fnum::ad_skullw_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13
	{fnum::ad_skullw_stand12, 120, fnum::ad_skullw_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand15
	{fnum::ad_skullw_stand13, 122, fnum::ad_skullw_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $stand17
	{fnum::ad_skullw_stand14, 124, fnum::ad_skullw_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand19

	// ad/ad_mon_skullwiz.qc:75
	{fnum::ad_skullw_walk1, 125, fnum::ad_skullw_walk2, ad_skullw_walk1_act}, // $walk1
	{fnum::ad_skullw_walk2, 127, fnum::ad_skullw_walk3, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_skullw_walk3, 128, fnum::ad_skullw_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk4
	{fnum::ad_skullw_walk4, 129, fnum::ad_skullw_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_skullw_walk5, 131, fnum::ad_skullw_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk7
	{fnum::ad_skullw_walk6, 132, fnum::ad_skullw_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk8
	{fnum::ad_skullw_walk7, 133, fnum::ad_skullw_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk9
	{fnum::ad_skullw_walk8, 135, fnum::ad_skullw_walk9, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk11
	{fnum::ad_skullw_walk9, 136, fnum::ad_skullw_walk10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (2.0f); }}, // $walk12
	{fnum::ad_skullw_walk10, 137, fnum::ad_skullw_walk11, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk13
	{fnum::ad_skullw_walk11, 139, fnum::ad_skullw_walk12, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk15
	{fnum::ad_skullw_walk12, 140, fnum::ad_skullw_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk16
	{fnum::ad_skullw_walk13, 141, fnum::ad_skullw_walk14, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk17
	{fnum::ad_skullw_walk14, 143, fnum::ad_skullw_walk15, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk19
	{fnum::ad_skullw_walk15, 144, fnum::ad_skullw_walk16, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk20
	{fnum::ad_skullw_walk16, 146, fnum::ad_skullw_walk1, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk22

	// ad/ad_mon_skullwiz.qc:95
	{fnum::ad_skullw_transA1, 61, fnum::ad_skullw_transA2}, // $transA5
	{fnum::ad_skullw_transA2, 63, fnum::ad_skullw_transA3}, // $transA7
	{fnum::ad_skullw_transA3, 65, fnum::ad_skullw_transA4}, // $transA9
	{fnum::ad_skullw_transA4, 67, fnum::ad_skullw_stand1}, // $transA11

	// ad/ad_mon_skullwiz.qc:101
	{fnum::ad_skullw_transB1, 101, fnum::ad_skullw_transB2}, // $transB3
	{fnum::ad_skullw_transB2, 103, fnum::ad_skullw_transB3}, // $transB5
	{fnum::ad_skullw_transB3, 105, fnum::ad_skullw_walk1}, // $transB7

	// ad/ad_mon_skullwiz.qc:120
	{fnum::ad_skullw_run1, 106, fnum::ad_skullw_run2, [] (Ent self) { qc::ad_ai_face (self); qc::ad_monster_idle_sound (game::self ()); qc::ad_ai_run (0.0f); }}, // $stand1
	{fnum::ad_skullw_run2, 123, fnum::ad_skullw_run3, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_run (0.0f); }}, // $stand18
	{fnum::ad_skullw_run3, 121, fnum::ad_skullw_run4, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand16
	{fnum::ad_skullw_run4, 119, fnum::ad_skullw_run5, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand14
	{fnum::ad_skullw_run5, 117, fnum::ad_skullw_run6, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_run (0.0f); }}, // $stand12
	{fnum::ad_skullw_run6, 108, fnum::ad_skullw_run7, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_run (0.0f); }}, // $stand3
	{fnum::ad_skullw_run7, 110, fnum::ad_skullw_run8, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand5
	{fnum::ad_skullw_run8, 112, fnum::ad_skullw_run9, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand7
	{fnum::ad_skullw_run9, 114, fnum::ad_skullw_run10, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_run (0.0f); }}, // $stand9
	{fnum::ad_skullw_run10, 116, fnum::ad_skullw_run11, [] (Ent self) { qc::ad_ai_face (self); qc::ad_ai_run (0.0f); }}, // $stand11
	{fnum::ad_skullw_run11, 118, fnum::ad_skullw_run12, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand13
	{fnum::ad_skullw_run12, 120, fnum::ad_skullw_run13, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand15
	{fnum::ad_skullw_run13, 122, fnum::ad_skullw_run14, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand17
	{fnum::ad_skullw_run14, 124, fnum::ad_skullw_run1, [] (Ent) { qc::ad_ai_run (0.0f); }}, // $stand19

	// ad/ad_mon_skullwiz.qc:139
	{fnum::ad_skullw_tfin1, 157, fnum::ad_skullw_tfin2, ad_skullw_tfin1_act}, // $tele9
	{fnum::ad_skullw_tfin2, 155, fnum::ad_skullw_tfin3, [] (Ent self) { qc::ad_ai_face (self); }}, // $tele7
	{fnum::ad_skullw_tfin3, 153, fnum::ad_skullw_tfin4, [] (Ent self) { qc::ad_ai_face (self); }}, // $tele5
	{fnum::ad_skullw_tfin4, 151, fnum::ad_skullw_tfin5, [] (Ent self) { qc::ad_ai_face (self); }}, // $tele3
	{fnum::ad_skullw_tfin5, 149, fnum::ad_skullw_run1, ad_skullw_tfin5_act}, // $tele1

	// ad/ad_mon_skullwiz.qc:283
	{fnum::ad_skullw_tele1, 86, fnum::ad_skullw_tele2, ad_skullw_tele1_act}, // $spellB3
	{fnum::ad_skullw_tele2, 88, fnum::ad_skullw_tele3}, // $spellB5
	{fnum::ad_skullw_tele3, 90, fnum::ad_skullw_tele4}, // $spellB7
	{fnum::ad_skullw_tele4, 92, fnum::ad_skullw_tele6}, // $spellB9
	{fnum::ad_skullw_tele6, 96, fnum::ad_skullw_tele8}, // $spellB13
	{fnum::ad_skullw_tele8, 149, fnum::ad_skullw_tele9, ad_skullw_tele8_act}, // $tele1
	{fnum::ad_skullw_tele9, 151, fnum::ad_skullw_tele10}, // $tele3
	{fnum::ad_skullw_tele10, 153, fnum::ad_skullw_tele11}, // $tele5
	{fnum::ad_skullw_tele11, 155, fnum::ad_skullw_tele12}, // $tele7
	{fnum::ad_skullw_tele12, 157, fnum::ad_skullw_tele13}, // $tele9

	// ad/ad_mon_skullwiz.qc:334
	{fnum::ad_skullw_attack1, 71, fnum::ad_skullw_attack2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::skullwiz_attack_wav, 1.0f, G->TRUE_); }}, // $spellA3
	{fnum::ad_skullw_attack2, 73, fnum::ad_skullw_attack3, [] (Ent self) { qc::ad_ai_face (self); }}, // $spellA5
	{fnum::ad_skullw_attack3, 75, fnum::ad_skullw_attack4, [] (Ent self) { qc::ad_ai_face (self); }}, // $spellA7
	{fnum::ad_skullw_attack4, 78, fnum::ad_skullw_attack5, [] (Ent self) { qc::ad_ai_face (self); }}, // $spellA10
	{fnum::ad_skullw_attack5, 79, fnum::ad_skullw_attack6, [] (Ent self) { qc::ad_ai_face (self); }}, // $spellA11
	{fnum::ad_skullw_attack6, 80, fnum::ad_skullw_attack7, ad_skullw_attack6_act}, // $spellA12
	{fnum::ad_skullw_attack7, 81, fnum::ad_skullw_attack8}, // $spellA13
	{fnum::ad_skullw_attack8, 83, fnum::ad_skullw_run1}, // $spellA15

	// ad/ad_mon_skullwiz.qc:499
	{fnum::ad_skullw_summon1, 15, fnum::ad_skullw_summon2, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); self.set (&qfields::ad_pain_finished, G->time + 2.0f); }}, // $summon1
	{fnum::ad_skullw_summon2, 17, fnum::ad_skullw_summon3, [] (Ent self) { qc::ad_ai_face (self); qc::ad_skullw_sumball (self, glm::vec3 (22.0f, -2.0f, 6.0f), 0.0f); }}, // $summon3
	{fnum::ad_skullw_summon3, 19, fnum::ad_skullw_summon4, ad_skullw_summon3_act}, // $summon5
	{fnum::ad_skullw_summon4, 21, fnum::ad_skullw_summon5, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (24.0f, -4.0f, 9.0f), 2.0f); }}, // $summon7
	{fnum::ad_skullw_summon5, 23, fnum::ad_skullw_summon6, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -4.0f, 10.0f), 3.0f); }}, // $summon9
	{fnum::ad_skullw_summon6, 25, fnum::ad_skullw_summon7, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -4.0f, 12.0f), 3.0f); }}, // $summon11
	{fnum::ad_skullw_summon7, 27, fnum::ad_skullw_summon8, ad_skullw_summon7_act}, // $summon13
	{fnum::ad_skullw_summon8, 29, fnum::ad_skullw_summon9, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -4.0f, 16.0f), 4.0f); }}, // $summon15
	{fnum::ad_skullw_summon9, 31, fnum::ad_skullw_summon10, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -4.0f, 19.0f), 4.0f); }}, // $summon17
	{fnum::ad_skullw_summon10, 33, fnum::ad_skullw_summon11, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -5.0f, 23.0f), 4.0f); }}, // $summon19
	{fnum::ad_skullw_summon11, 35, fnum::ad_skullw_summon12, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (26.0f, -6.0f, 30.0f), 3.0f); }}, // $summon21
	{fnum::ad_skullw_summon12, 37, fnum::ad_skullw_summon13, [] (Ent self) { qc::ad_skullw_sumball (self, glm::vec3 (19.0f, -7.0f, 32.0f), 1.0f); }}, // $summon23
	{fnum::ad_skullw_summon13, 39, fnum::ad_skullw_summon14, ad_skullw_summon13_act}, // $summon25
	{fnum::ad_skullw_summon14, 41, fnum::ad_skullw_summon15, [] (Ent self) { qc::ad_ai_face (self); }}, // $summon27
	{fnum::ad_skullw_summon15, 43, fnum::ad_skullw_run1, ad_skullw_summon15_act}, // $summon29

	// ad/ad_mon_skullwiz.qc:629
	{fnum::ad_skullw_painA1, 46, fnum::ad_skullw_painA2}, // $painA2
	{fnum::ad_skullw_painA2, 48, fnum::ad_skullw_painA3}, // $painA4
	{fnum::ad_skullw_painA3, 50, fnum::ad_skullw_painA4}, // $painA6
	{fnum::ad_skullw_painA4, 52, fnum::ad_skullw_painA5}, // $painA8
	{fnum::ad_skullw_painA5, 54, fnum::ad_skullw_painA6}, // $painA10
	{fnum::ad_skullw_painA6, 56, fnum::ad_skullw_run1}, // $painA12

	// ad/ad_mon_skullwiz.qc:637
	{fnum::ad_skullw_painB1, 46, fnum::ad_skullw_painB3}, // $painA2
	{fnum::ad_skullw_painB3, 47, fnum::ad_skullw_painB4}, // $painA3
	{fnum::ad_skullw_painB4, 48, fnum::ad_skullw_painB5}, // $painA4
	{fnum::ad_skullw_painB5, 49, fnum::ad_skullw_painB6}, // $painA5
	{fnum::ad_skullw_painB6, 50, fnum::ad_skullw_painB7}, // $painA6
	{fnum::ad_skullw_painB7, 51, fnum::ad_skullw_painB8}, // $painA7
	{fnum::ad_skullw_painB8, 52, fnum::ad_skullw_painB9}, // $painA8
	{fnum::ad_skullw_painB9, 53, fnum::ad_skullw_painB10}, // $painA9
	{fnum::ad_skullw_painB10, 54, fnum::ad_skullw_painB11}, // $painA10
	{fnum::ad_skullw_painB11, 55, fnum::ad_skullw_run1}, // $painA11

	// ad/ad_mon_skullwiz.qc:690
	{fnum::ad_skullw_death1, 1, fnum::ad_skullw_death2, [] (Ent self) { qc::ad_ai_face (self); }}, // $death2
	{fnum::ad_skullw_death2, 2, fnum::ad_skullw_death3, [] (Ent self) { qc::ad_ai_face (self); }}, // $death3
	{fnum::ad_skullw_death3, 3, fnum::ad_skullw_death4, [] (Ent self) { qc::ad_ai_face (self); self.set (&qfields::solid, 0.0f); }}, // $death4
	{fnum::ad_skullw_death4, 4, fnum::ad_skullw_death5, [] (Ent self) { qc::ad_ai_face (self); }}, // $death5
	{fnum::ad_skullw_death5, 5, fnum::ad_skullw_death6, [] (Ent self) { qc::ad_skullw_explode (self); }}, // $death6
	{fnum::ad_skullw_death6, 6, fnum::ad_skullw_death7}, // $death7
	{fnum::ad_skullw_death7, 7, fnum::ad_skullw_death8}, // $death8
	{fnum::ad_skullw_death8, 8, fnum::ad_skullw_death9}, // $death9
	{fnum::ad_skullw_death9, 9, fnum::ad_skullw_death10}, // $death10
	{fnum::ad_skullw_death10, 10, fnum::ad_skullw_death11}, // $death11
	{fnum::ad_skullw_death11, 11, fnum::ad_skullw_death12}, // $death12
	{fnum::ad_skullw_death12, 12, fnum::ad_skullw_death13}, // $death13
	{fnum::ad_skullw_death13, 13, fnum::ad_skullw_death14}, // $death14
	{fnum::ad_skullw_death14, 14, fnum::ad_skullw_death14, ad_skullw_death14_act}, // $death15
};
// clang-format on
extern const game::FrameTable ad_mon_skullwiz_frames {frames_ad_mon_skullwiz, (int)Q_COUNTOF (frames_ad_mon_skullwiz)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_skullw_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_stand ();
	QCPP_DONEG ();
}
void ad_skullw_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_walk ();
	QCPP_DONEG ();
}
void ad_skullw_blink ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_blink (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_waitforlink ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_waitforlink (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_checkblinklist ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_checkblinklist (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_tele13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_tele13 (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_fire (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_skullw_poison_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_poison_touch (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_poison_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_poison_think (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_guardian ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_guardian ();
	QCPP_DONEG ();
}
void ad_skullw_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_sumball ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_sumball (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_skullw_magic ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_magic ();
	QCPP_DONEG ();
}
void ad_skullw_phased ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_phased ();
	QCPP_DONEG ();
}
void ad_skullw_wakeup ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_wakeup (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_skullw_fadeaway ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_fadeaway (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_explode (game::self ());
	QCPP_DONEG ();
}
void ad_skullw_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_skullw_die ();
	QCPP_DONEG ();
}
void ad_monster_skullwiz ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_skullwiz ();
	QCPP_DONEG ();
}
void ad_info_skullwiz_link ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_skullwiz_link ();
	QCPP_DONEG ();
}
void ad_info_skullwiz_destination ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_skullwiz_destination (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
