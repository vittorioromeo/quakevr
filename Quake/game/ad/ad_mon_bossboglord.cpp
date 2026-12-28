// ad_mon_bossboglord.cpp -- the game code of QuakeC's ad/ad_mon_bossboglord.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossboglord.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossboglord.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_bogl_stand1 = 18783;
constexpr int ad_bogl_stand2 = 18784;
constexpr int ad_bogl_stand3 = 18785;
constexpr int ad_bogl_stand4 = 18786;
constexpr int ad_bogl_stand5 = 18787;
constexpr int ad_bogl_stand6 = 18788;
constexpr int ad_bogl_stand7 = 18789;
constexpr int ad_bogl_stand8 = 18790;
constexpr int ad_bogl_stand9 = 18791;
constexpr int ad_bogl_stand10 = 18792;
constexpr int ad_bogl_stand11 = 18793;
constexpr int ad_bogl_stand12 = 18794;
constexpr int ad_bogl_stand13 = 18795;
constexpr int ad_bogl_stand14 = 18796;
constexpr int ad_bogl_stand15 = 18797;
constexpr int ad_bogl_stand16 = 18798;
constexpr int ad_bogl_stand17 = 18799;
constexpr int ad_bogl_walk1 = 18800;
constexpr int ad_bogl_walk2 = 18801;
constexpr int ad_bogl_walk3 = 18802;
constexpr int ad_bogl_walk4 = 18803;
constexpr int ad_bogl_walk5 = 18804;
constexpr int ad_bogl_walk6 = 18805;
constexpr int ad_bogl_walk7 = 18806;
constexpr int ad_bogl_walk8 = 18807;
constexpr int ad_bogl_walk9 = 18808;
constexpr int ad_bogl_walk10 = 18809;
constexpr int ad_bogl_walk11 = 18810;
constexpr int ad_bogl_walk12 = 18811;
constexpr int ad_bogl_run1 = 18812;
constexpr int ad_bogl_run2 = 18813;
constexpr int ad_bogl_run3 = 18814;
constexpr int ad_bogl_run4 = 18815;
constexpr int ad_bogl_run5 = 18816;
constexpr int ad_bogl_run6 = 18817;
constexpr int ad_bogl_create_attachment = 18818;
constexpr int ad_bogl_finish_attachment = 18819;
constexpr int ad_bogl_remove_attachment = 18820;
constexpr int ad_bogl_throwslime = 18821;
constexpr int ad_bogl_slimeball = 18822;
constexpr int ad_bogl_smash1 = 18823;
constexpr int ad_bogl_smash2 = 18824;
constexpr int ad_bogl_smash3 = 18825;
constexpr int ad_bogl_smash4 = 18826;
constexpr int ad_bogl_smash5 = 18827;
constexpr int ad_bogl_smash6 = 18828;
constexpr int ad_bogl_smash7 = 18829;
constexpr int ad_bogl_smash8 = 18830;
constexpr int ad_bogl_smash9 = 18831;
constexpr int ad_bogl_smash10 = 18832;
constexpr int ad_bogl_smash11 = 18833;
constexpr int ad_bogl_smash12 = 18834;
constexpr int ad_bogl_lightning = 18835;
constexpr int ad_bogl_casting = 18836;
constexpr int ad_bogl_magic1 = 18837;
constexpr int ad_bogl_magic2 = 18838;
constexpr int ad_bogl_magic3 = 18839;
constexpr int ad_bogl_magic4 = 18840;
constexpr int ad_bogl_magic5 = 18841;
constexpr int ad_bogl_magic6 = 18842;
constexpr int ad_bogl_magic9 = 18843;
constexpr int ad_bogl_magic10 = 18844;
constexpr int ad_bogl_magic11 = 18845;
constexpr int ad_bogl_magic12 = 18846;
constexpr int ad_bogl_tetherattack = 18847;
constexpr int ad_bogl_pain1 = 18848;
constexpr int ad_bogl_pain2 = 18849;
constexpr int ad_bogl_pain3 = 18850;
constexpr int ad_bogl_pain4 = 18851;
constexpr int ad_bogl_pain5 = 18852;
constexpr int ad_bogl_pain6 = 18853;
constexpr int ad_bogl_pain = 18854;
constexpr int ad_bogl_death1 = 18855;
constexpr int ad_bogl_death2 = 18856;
constexpr int ad_bogl_death3 = 18857;
constexpr int ad_bogl_death4 = 18858;
constexpr int ad_bogl_death5 = 18859;
constexpr int ad_bogl_death6 = 18860;
constexpr int ad_bogl_death7 = 18861;
constexpr int ad_bogl_death8 = 18862;
constexpr int ad_bogl_death9 = 18863;
constexpr int ad_bogl_death10 = 18864;
constexpr int ad_bogl_death11 = 18865;
constexpr int ad_bogl_die = 18866;
constexpr int ad_bogl_wakeup1 = 18867;
constexpr int ad_bogl_wakeup2 = 18868;
constexpr int ad_bogl_wakeup3 = 18869;
constexpr int ad_bogl_wakeup4 = 18870;
constexpr int ad_bogl_wakeup5 = 18871;
constexpr int ad_bogl_wakeup6 = 18872;
constexpr int ad_monster_boglord = 18873;
constexpr int ad_monster_gug = 18874;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boglord_attack2_wav {70101}; // "boglord/attack2.wav"
constexpr game::StrImm boglord_bangdoor1_wav {70143}; // "boglord/bangdoor1.wav"
constexpr game::StrImm boglord_bangdoor2_wav {70144}; // "boglord/bangdoor2.wav"
constexpr game::StrImm boglord_bolt_fire_wav {70100}; // "boglord/bolt_fire.wav"
constexpr game::StrImm boglord_death1_wav {70126}; // "boglord/death1.wav"
constexpr game::StrImm boglord_idle1_wav {70136}; // "boglord/idle1.wav"
constexpr game::StrImm boglord_idle2_wav {70137}; // "boglord/idle2.wav"
constexpr game::StrImm boglord_melee1_wav {70055}; // "boglord/melee1.wav"
constexpr game::StrImm boglord_melee2_wav {70056}; // "boglord/melee2.wav"
constexpr game::StrImm boglord_melee3_wav {70057}; // "boglord/melee3.wav"
constexpr game::StrImm boglord_pain1_wav {70138}; // "boglord/pain1.wav"
constexpr game::StrImm boglord_pain2_wav {70139}; // "boglord/pain2.wav"
constexpr game::StrImm boglord_sight_wav {70141}; // "boglord/sight.wav"
constexpr game::StrImm boglord_slime_explode_wav {67649}; // "boglord/slime_explode.wav"
constexpr game::StrImm boglord_slime_miss_wav {70140}; // "boglord/slime_miss.wav"
constexpr game::StrImm boglord_thud_wav {70142}; // "boglord/thud.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_gug {57116}; // "monster_gug"
constexpr game::StrImm progs_gib_blclaw1_mdl {68834}; // "progs/gib_blclaw1.mdl"
constexpr game::StrImm progs_gib_blclaw1b_mdl {70129}; // "progs/gib_blclaw1b.mdl"
constexpr game::StrImm progs_gib_blclaw2_mdl {68835}; // "progs/gib_blclaw2.mdl"
constexpr game::StrImm progs_gib_blclaw2b_mdl {70130}; // "progs/gib_blclaw2b.mdl"
constexpr game::StrImm progs_gib_blfoot1_mdl {68836}; // "progs/gib_blfoot1.mdl"
constexpr game::StrImm progs_gib_blfoot1b_mdl {70131}; // "progs/gib_blfoot1b.mdl"
constexpr game::StrImm progs_gib_blfoot2_mdl {68837}; // "progs/gib_blfoot2.mdl"
constexpr game::StrImm progs_gib_blfoot2b_mdl {70132}; // "progs/gib_blfoot2b.mdl"
constexpr game::StrImm progs_h_boglord_mdl {70134}; // "progs/h_boglord.mdl"
constexpr game::StrImm progs_h_boglordb_mdl {70128}; // "progs/h_boglordb.mdl"
constexpr game::StrImm progs_mon_bossboglord_mdl {70127}; // "progs/mon_bossboglord.mdl"
constexpr game::StrImm was_obliterated_by_the_bog_lord {70135}; // " was obliterated by The Bog Lord\n"
constexpr game::StrImm was_toasted_by_a_fire_shambler {70133}; // " was toasted by a Fire Shambler\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossboglord.qc:79
void ad_bogl_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment.alpha = 0.85;
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
	}
	// if (!self.ad_attachment2) {
	if (!self->ad_attachment2)
	{
		// self.ad_attachment2 = spawn();
		self.set (&qfields::ad_attachment2, bi::spawn ());
		// self.ad_attachment2.owner = self;
		self->ad_attachment2.set (&qfields::owner, self);
		// self.ad_attachment2.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment2.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment2.alpha = 0.85;
		self->ad_attachment2.set (&qfields::alpha, 0.850000024f);
	}
	// if (!self.ad_attachment3) {
	if (!self->ad_attachment3)
	{
		// self.ad_attachment3 = spawn();
		self.set (&qfields::ad_attachment3, bi::spawn ());
		// self.ad_attachment3.owner = self;
		self->ad_attachment3.set (&qfields::owner, self);
		// self.ad_attachment3.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment3.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// self.ad_attachment3.alpha = 1.0;
		self->ad_attachment3.set (&qfields::alpha, 1.0f);
	}
	// };
}

// ad/ad_mon_bossboglord.qc:104
void ad_bogl_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_finish_attachment);
	// if (self.ad_attachment) setmodel(self.ad_attachment, "");
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
	}
	// if (self.ad_attachment2) setmodel(self.ad_attachment2, "");
	if (self->ad_attachment2)
	{
		bi::setmodel (self->ad_attachment2, qstr::empty);
	}
	// if (self.ad_attachment3) setmodel(self.ad_attachment3, "");
	if (self->ad_attachment3)
	{
		bi::setmodel (self->ad_attachment3, qstr::empty);
	}
	// };
}

// ad/ad_mon_bossboglord.qc:112
void ad_bogl_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// self.ad_attachment2.think = ad_SUB_Remove;
		self->ad_attachment2.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment2.nextthink = time + 0.1;
		self->ad_attachment2.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (self.ad_attachment3) {
	if (self->ad_attachment3)
	{
		// self.ad_attachment3.think = ad_SUB_Remove;
		self->ad_attachment3.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment3.nextthink = time + 0.1;
		self->ad_attachment3.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_bossboglord.qc:131
void ad_bogl_throwslime (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_throwslime);
	glm::vec3 ad_org, ad_btarg, ad_dir, ad_avel, v0;
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment (self);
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
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_BLORDBALL + (ad_skill * ad_SPEED_BLORDSKILL);
	self.set (&qfields::ad_attack_speed, G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	// ad_org = self.origin + ad_attack_vector(ad_leftofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_leftofs);
	// ad_btarg =self.enemy.origin + v_right*8 - v_up*8;
	v0 = E (self->enemy)->origin + (G->v_right * 8.0f);
	ad_btarg = v0 - (G->v_up * 8.0f);
	// ad_dir = normalize(ad_btarg - ad_org);
	ad_dir = qbi::normalize (ad_btarg - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_BLORD, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_BLORD, self->ad_attack_speed);
	// ad_org = self.origin + ad_attack_vector(ad_rightofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_rightofs);
	// ad_btarg =self.enemy.origin - v_right*8 - v_up*8;
	v0 = E (self->enemy)->origin - (G->v_right * 8.0f);
	ad_btarg = v0 - (G->v_up * 8.0f);
	// ad_dir = normalize(ad_btarg - ad_org);
	ad_dir = qbi::normalize (ad_btarg - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_BLORD, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_BLORD, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossboglord.qc:162
void ad_bogl_slimeball (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_sbframe, float ad_chfeet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_slimeball);
	float t0;
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_bogl_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_bogl_create_attachment (self);
	}
	// if (ad_sbframe == 0) {
	if (ad_sbframe == 0.0f)
	{
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORD2B);
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORD2B));
			// else setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORD1B));
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// setorigin(self.ad_attachment2, self.origin);
		bi::setorigin (self->ad_attachment2, self->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORD2B);
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORD2B));
			// else setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORD1B));
			// setsize (self.ad_attachment2, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		bi::setsize (self->ad_attachment2, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment2.set (&qfields::movetype, 0.0f);
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		self->ad_attachment2.set (&qfields::solid, 0.0f);
	}
	// ad_ai_charge(ad_chfeet);
	qc::ad_ai_charge (self, ad_chfeet);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_leftofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_leftofs);
	// setorigin(self.ad_attachment, ad_org);
	bi::setorigin (self->ad_attachment, ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = self->ad_attachment.bits ();
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (QI (t0), fld::angles_y, 604216, F (OFS_RETURN));
	// self.ad_attachment.frame = ad_sbframe;
	self->ad_attachment.set (&qfields::frame, ad_sbframe);
	// ad_org = self.origin + ad_attack_vector(ad_rightofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_rightofs);
	// setorigin(self.ad_attachment2, ad_org);
	bi::setorigin (self->ad_attachment2, ad_org);
	// self.ad_attachment2.angles_y = rint(random()*359);
	t0 = self->ad_attachment2.bits ();
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (QI (t0), fld::angles_y, 604232, F (OFS_RETURN));
	// self.ad_attachment2.frame = ad_sbframe;
	self->ad_attachment2.set (&qfields::frame, ad_sbframe);
	// };
}

// ad/ad_mon_bossboglord.qc:206
static void ad_bogl_smash1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_smash1  =[ $smash1,  ad_bogl_smash2 ] { ad_ai_charge(2);
	qc::ad_ai_charge (self, 2.0f);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack > 2) self.ad_meleeattack = 0;
	if (self->ad_meleeattack > 2.0f)
	{
		self.set (&qfields::ad_meleeattack, 0.0f);
	}
	// if (self.ad_meleeattack == 0) {
	if (self->ad_meleeattack == 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, "boglord/melee1.wav", 1, ad_ATTN_NORM);}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boglord_melee1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.ad_meleeattack == 1) {
	if (self->ad_meleeattack == 1.0f)
	{
		// sound (self, ad_CHAN_VOICE, "boglord/melee2.wav", 1, ad_ATTN_NORM);}
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::boglord_melee2_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else {sound (self, ad_CHAN_VOICE, "boglord/melee3.wav", 1, ad_ATTN_NORM);}
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boglord_melee3_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossboglord.qc:217
static void ad_bogl_smash2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_smash2  =[ $smash2,  ad_bogl_smash3 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// ad_bogl_slimeball('21 70 60','32 -53 64',0,6);};
	qc::ad_bogl_slimeball (self, glm::vec3 (21.0f, 70.0f, 60.0f), glm::vec3 (32.0f, -53.0f, 64.0f), 0.0f, 6.0f);
}

// ad/ad_mon_bossboglord.qc:219
static void ad_bogl_smash3_act (Ent self)
{
	// void() ad_bogl_smash3  =[ $smash3,  ad_bogl_smash4 ] {
	// ad_bogl_slimeball('-5 66 102','2 -58 104',1,6);};
	qc::ad_bogl_slimeball (self, glm::vec3 (-5.0f, 66.0f, 102.0f), glm::vec3 (2.0f, -58.0f, 104.0f), 1.0f, 6.0f);
}

// ad/ad_mon_bossboglord.qc:221
static void ad_bogl_smash4_act (Ent self)
{
	// void() ad_bogl_smash4  =[ $smash4,  ad_bogl_smash5 ] {
	// ad_bogl_slimeball('-34 48 122','-34 -48 124',2,5);};
	qc::ad_bogl_slimeball (self, glm::vec3 (-34.0f, 48.0f, 122.0f), glm::vec3 (-34.0f, -48.0f, 124.0f), 2.0f, 5.0f);
}

// ad/ad_mon_bossboglord.qc:223
static void ad_bogl_smash5_act (Ent self)
{
	// void() ad_bogl_smash5  =[ $smash5,  ad_bogl_smash6 ] {
	// ad_bogl_slimeball('-58 30 114','-60 -30 114',3,4);};
	qc::ad_bogl_slimeball (self, glm::vec3 (-58.0f, 30.0f, 114.0f), glm::vec3 (-60.0f, -30.0f, 114.0f), 3.0f, 4.0f);
}

// ad/ad_mon_bossboglord.qc:225
static void ad_bogl_smash6_act (Ent self)
{
	// void() ad_bogl_smash6  =[ $smash6,  ad_bogl_smash7 ] {
	// ad_bogl_slimeball('-58 20 109','-62 -17 110',4,1);};
	qc::ad_bogl_slimeball (self, glm::vec3 (-58.0f, 20.0f, 109.0f), glm::vec3 (-62.0f, -17.0f, 110.0f), 4.0f, 1.0f);
}

// ad/ad_mon_bossboglord.qc:227
static void ad_bogl_smash7_act (Ent self)
{
	// void() ad_bogl_smash7  =[ $smash7,  ad_bogl_smash8 ] {
	// ad_bogl_slimeball('-24 20 114','-26 -14 124',5,0);};
	qc::ad_bogl_slimeball (self, glm::vec3 (-24.0f, 20.0f, 114.0f), glm::vec3 (-26.0f, -14.0f, 124.0f), 5.0f, 0.0f);
}

// ad/ad_mon_bossboglord.qc:229
static void ad_bogl_smash8_act (Ent self)
{
	// void() ad_bogl_smash8  =[ $smash8,  ad_bogl_smash9 ] {
	// ad_bogl_slimeball('32 24 108','42 -18 108',6,0);};
	qc::ad_bogl_slimeball (self, glm::vec3 (32.0f, 24.0f, 108.0f), glm::vec3 (42.0f, -18.0f, 108.0f), 6.0f, 0.0f);
}

// ad/ad_mon_bossboglord.qc:241
void ad_bogl_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_lightning);
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face ();
	qc::ad_ai_face (self);
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_BLORDBOLT + (ad_skill * ad_SPEED_BLORDSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_TRAILER_CLEAN_RADIUS_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	// sound (self, ad_CHAN_WEAPON, "boglord/bolt_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::boglord_bolt_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.ad_pos3 + ad_vecrand(10,10,1);
	v0 = self->ad_pos3;
	ad_org = v0 + qc::ad_vecrand (10.0f, 10.0f, 1.0f);
	// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	t0 = qc::ad_crandom ();
	t1 = QI (qbi::random () * 50.0f);
	ad_vec = G->v_right * (t0 * (20.0f + QF (t1)));
	// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
	ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_BLBOLT, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_BLBOLT, self->ad_attack_speed);
	// ad_org = self.ad_pos3 + ad_vecrand(10,10,1);
	v0 = self->ad_pos3;
	ad_org = v0 + qc::ad_vecrand (10.0f, 10.0f, 1.0f);
	// ad_vec = v_right*(ad_crandom()*(20+random()*50));
	t0 = qc::ad_crandom ();
	t1 = QI (qbi::random () * 50.0f);
	ad_vec = G->v_right * (t0 * (20.0f + QF (t1)));
	// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
	ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
	// ad_launch_projectile(ad_org, ad_dir, ad_CT_PROJ_BLBOLT, self.ad_attack_speed);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_BLBOLT, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossboglord.qc:267
void ad_bogl_casting (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_sbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_casting);
	float ad_midpoint, t0;
	glm::vec3 ad_dir, ad_tang, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) ad_bogl_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_bogl_create_attachment (self);
	}
	// if (ad_sbframe == 0) {
	if (ad_sbframe == 0.0f)
	{
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORDBEAM2);
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORDBEAM2));
			// else setmodel(self.ad_attachment, ad_MODEL_PROJ_BLORDBEAM1);
		}
		else
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORDBEAM1));
			// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		bi::setsize (self->ad_attachment, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.frame = 1;
		self->ad_attachment.set (&qfields::frame, 1.0f);
		// setorigin(self.ad_attachment2, self.origin);
		bi::setorigin (self->ad_attachment2, self->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORDBEAM2);
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORDBEAM2));
			// else setmodel(self.ad_attachment2, ad_MODEL_PROJ_BLORDBEAM1);
		}
		else
		{
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORDBEAM1));
			// setsize (self.ad_attachment2, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		bi::setsize (self->ad_attachment2, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment2.set (&qfields::movetype, 0.0f);
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		self->ad_attachment2.set (&qfields::solid, 0.0f);
		// self.ad_attachment2.frame = 1;
		self->ad_attachment2.set (&qfields::frame, 1.0f);
		// setorigin(self.ad_attachment3, self.origin);
		bi::setorigin (self->ad_attachment3, self->origin);
		// if (self.spawnflags & ad_MON_BOGL_STRONG)
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// setmodel(self.ad_attachment3, ad_MODEL_PROJ_BLORD2B);
			bi::setmodel (self->ad_attachment3, Str (G->ad_MODEL_PROJ_BLORD2B));
			// else setmodel(self.ad_attachment3, ad_MODEL_PROJ_BLORD1B);
		}
		else
		{
			bi::setmodel (self->ad_attachment3, Str (G->ad_MODEL_PROJ_BLORD1B));
			// setsize (self.ad_attachment3, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		bi::setsize (self->ad_attachment3, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment3.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment3.set (&qfields::movetype, 0.0f);
		// self.ad_attachment3.solid = ad_SOLID_NOT;
		self->ad_attachment3.set (&qfields::solid, 0.0f);
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + ad_attack_vector(ad_leftofs);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (ad_leftofs);
	self.set (&qfields::pos1, v0);
	// self.pos2 = self.origin + ad_attack_vector(ad_rightofs);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (ad_rightofs);
	self.set (&qfields::pos2, v0);
	// ad_dir = normalize(self.pos2 - self.pos1);
	ad_dir = qbi::normalize (self->pos2 - self->pos1);
	// ad_tang = vectoangles(ad_dir);
	ad_tang = bi::vectoangles (ad_dir);
	// ad_midpoint = vlen(self.pos2 - self.pos1) * 0.5;
	ad_midpoint = qbi::vlen (self->pos2 - self->pos1) * 0.5f;
	// self.ad_pos3 = self.pos1 + (ad_dir*ad_midpoint);
	self.set (&qfields::ad_pos3, self->pos1 + (ad_dir * ad_midpoint));
	// setorigin(self.ad_attachment, self.pos1+(ad_dir*16));
	bi::setorigin (self->ad_attachment, self->pos1 + (ad_dir * 16.0f));
	// setorigin(self.ad_attachment2, self.pos2-(ad_dir*16));
	bi::setorigin (self->ad_attachment2, self->pos2 - (ad_dir * 16.0f));
	// self.ad_attachment.angles = self.ad_attachment2.angles = ad_tang;
	t0 = self->ad_attachment.bits ();
	self->ad_attachment2.set (&qfields::angles, ad_tang);
	Ent (QI (t0)).set (&qfields::angles, ad_tang);
	// setorigin(self.ad_attachment3, self.ad_pos3);
	bi::setorigin (self->ad_attachment3, self->ad_pos3);
	// self.ad_attachment3.angles_y = rint(random()*359);
	t0 = self->ad_attachment3.bits ();
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (QI (t0), fld::angles_y, 604560, F (OFS_RETURN));
	// self.ad_attachment3.frame = ad_sbframe+8;
	self->ad_attachment3.set (&qfields::frame, ad_sbframe + 8.0f);
	// ad_particle_explode(self.pos1, 5+random()*5, 1, self.ad_part_style, ad_PARTICLE_BURST_LOSTUP);
	t0 = qbi::random () * 5.0f;
	qc::ad_particle_explode (self, self->pos1, 5.0f + t0, 1.0f, self->ad_part_style, G->QVR_VRBITS0_HANDSTRACKED_);
	// ad_particle_explode(self.pos2, 5+random()*5, 1, self.ad_part_style, ad_PARTICLE_BURST_LOSTUP);
	t0 = qbi::random () * 5.0f;
	qc::ad_particle_explode (self, self->pos2, 5.0f + t0, 1.0f, self->ad_part_style, G->QVR_VRBITS0_HANDSTRACKED_);
	// };
}

// ad/ad_mon_bossboglord.qc:332
static void ad_bogl_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_magic1 =[ $magic1, ad_bogl_magic2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "boglord/attack2.wav", 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, qstr::boglord_attack2_wav, 1.0f, G->TRUE_);
}

// ad/ad_mon_bossboglord.qc:339
static void ad_bogl_magic4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_magic4 =[ $magic4, ad_bogl_magic5 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	// ad_bogl_casting('-28 48 100','6 3 110',2);};
	qc::ad_bogl_casting (self, glm::vec3 (-28.0f, 48.0f, 100.0f), glm::vec3 (6.0f, 3.0f, 110.0f), 2.0f);
}

// ad/ad_mon_bossboglord.qc:343
static void ad_bogl_magic6_act (Ent self)
{
	// void() ad_bogl_magic6 =[ $magic6, ad_bogl_magic9 ] {ad_bogl_lightning();
	qc::ad_bogl_lightning (self);
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment (self);
	// ad_SpawnExplosion(self.ad_part_life, self.ad_pos3, "boglord/slime_explode.wav");
	qc::ad_SpawnExplosion (self->ad_part_life, self->ad_pos3, qstr::boglord_slime_explode_wav);
	// };
}

// ad/ad_mon_bossboglord.qc:350
static void ad_bogl_magic11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_magic11 =[ $magic11, ad_bogl_magic12 ] {
	// if (ad_skill == ad_SKILL_NIGHTMARE) ad_bogl_lightning();};
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_bogl_lightning (self);
	}
}

// ad/ad_mon_bossboglord.qc:356
void ad_bogl_tetherattack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_tetherattack);
	float t0;
	// if (random() > 0.5) self.ad_th_melee();
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		QCALLD (E (G->self)->ad_th_melee);
		// };
		return;
	}
	// else self.ad_th_missile();
	QCALLD (E (G->self)->ad_th_missile);
	// };
}

// ad/ad_mon_bossboglord.qc:374
void ad_bogl_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_pain);
	float t0;
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment (self);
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
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) ad_bogl_pain1 ();
		}
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			game::playFrame (G->ad_bogl_pain1);
		}
		// };
	}
}

// ad/ad_mon_bossboglord.qc:407
void ad_bogl_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_die);
	// ad_bogl_finish_attachment();
	qc::ad_bogl_finish_attachment (game::self ());
	// ad_bogl_remove_attachment();
	qc::ad_bogl_remove_attachment (game::self ());
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "boglord/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::boglord_death1_wav, 1.0f, G->TRUE_);
		// ad_bogl_death1 ();
		game::playFrame (G->ad_bogl_death1);
		// };
		return;
	}
	// ad_T_RadiusDamage (self, self, self.dmg, world, ad_DAMAGEALL);
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->dmg, G->world, G->FL_CLIENT_);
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
	// ad_SpawnExplosion(ad_EXPLODE_SMALL, self.origin, ad_SOUND_REXP3);
	qc::ad_SpawnExplosion (G->TRUE_, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
	// };
}

// ad/ad_mon_bossboglord.qc:451
void ad_monster_boglord ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boglord);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bossboglord.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_bossboglord_mdl);
	// if (self.spawnflags & ad_MON_BOGL_STRONG) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_headmdl = "progs/h_boglordb.mdl";  // +2 skins
		self.set (&qfields::ad_headmdl, qstr::progs_h_boglordb_mdl);
		// self.ad_gib1mdl = "progs/gib_blclaw1b.mdl"; // Left claw
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_blclaw1b_mdl);
		// self.ad_gib2mdl = "progs/gib_blclaw2b.mdl"; // Right claw
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_blclaw2b_mdl);
		// self.ad_gib3mdl = "progs/gib_blfoot1b.mdl"; // foot
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_blfoot1b_mdl);
		// self.ad_gib4mdl = "progs/gib_blfoot2b.mdl"; // foot
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_blfoot2b_mdl);
		// self.ad_part_style = ad_PARTICLE_BURST_RED;
		self.set (&qfields::ad_part_style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_part_life = ad_EXPLODE_MED;
		self.set (&qfields::ad_part_life, G->VR_ATT_DAGGER_);
		// if (self.health < 1) self.health = 2000;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 2000.0f);
		}
		// self.ad_exactskin = 1;   // Dark red/purple
		self.set (&qfields::ad_exactskin, 1.0f);
		// self.ad_poisonous = ad_FALSE;  // Cannot be poisonous
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_deathstring = " was toasted by a Fire Shambler\n";
		self.set (&qfields::ad_deathstring, qstr::was_toasted_by_a_fire_shambler);
		// else {
		// self.ad_headmdl = "progs/h_boglord.mdl";  // +2 skins
	}
	else
	{
		self.set (&qfields::ad_headmdl, qstr::progs_h_boglord_mdl);
		// self.ad_gib1mdl = "progs/gib_blclaw1.mdl";  // Left claw
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_blclaw1_mdl);
		// self.ad_gib2mdl = "progs/gib_blclaw2.mdl";  // Right claw
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_blclaw2_mdl);
		// self.ad_gib3mdl = "progs/gib_blfoot1.mdl";  // foot
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_blfoot1_mdl);
		// self.ad_gib4mdl = "progs/gib_blfoot2.mdl";  // foot
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_blfoot2_mdl);
		// self.ad_part_style = ad_PARTICLE_BURST_YELLOW;
		self.set (&qfields::ad_part_style, G->TRUE_);
		// self.ad_part_life = ad_EXPLODE_POISON_MED;
		self.set (&qfields::ad_part_life, G->VR_GUARD_NEAR_);
		// if (self.health < 1) self.health = 1200;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 1200.0f);
		}
		// self.ad_exactskin = 0;    // Swampy green
		self.set (&qfields::ad_exactskin, 0.0f);
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_poisonous = ad_TRUE;   // Green vulcan blood!
		self.set (&qfields::ad_poisonous, G->TRUE_);
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Liquid Poison
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// self.ad_deathstring = " was obliterated by The Bog Lord\n";
		self.set (&qfields::ad_deathstring, qstr::was_obliterated_by_the_bog_lord);
		// precache_model (self.mdl);
	}
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// precache_model (self.ad_gib4mdl);
	bi::precache_model (self->ad_gib4mdl);
	// precache_model (ad_MODEL_PROJ_BLORD1B); // Slime ball
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORD1B));
	// precache_model (ad_MODEL_PROJ_BLORD2B); // Fire ball
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORD2B));
	// precache_model (ad_MODEL_PROJ_BLORD1S); // Floor blobs
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORD1S));
	// precache_model (ad_MODEL_PROJ_BLORDBEAM1); // Lightning between hands
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBEAM1));
	// precache_model (ad_MODEL_PROJ_BLORDBEAM2);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBEAM2));
	// precache_model (ad_MODEL_PROJ_BLORDBOLT1); // Large Bolt Projectile
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBOLT1));
	// precache_model (ad_MODEL_PROJ_BLORDBOLT2);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBOLT2));
	// self.ad_idle_sound = "boglord/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::boglord_idle1_wav);
	// self.ad_idle_sound2 = "boglord/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::boglord_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound ("boglord/death1.wav");
	bi::precache_sound (qstr::boglord_death1_wav);
	// self.ad_pain_sound = "boglord/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::boglord_pain1_wav);
	// self.ad_pain_sound2 = "boglord/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::boglord_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// precache_sound ("boglord/melee1.wav");
	bi::precache_sound (qstr::boglord_melee1_wav);
	// precache_sound ("boglord/melee2.wav");
	bi::precache_sound (qstr::boglord_melee2_wav);
	// precache_sound ("boglord/melee3.wav");
	bi::precache_sound (qstr::boglord_melee3_wav);
	// precache_sound ("boglord/bolt_fire.wav");
	bi::precache_sound (qstr::boglord_bolt_fire_wav);
	// precache_sound ("boglord/attack2.wav");
	bi::precache_sound (qstr::boglord_attack2_wav);
	// precache_sound ("boglord/slime_explode.wav");
	bi::precache_sound (qstr::boglord_slime_explode_wav);
	// precache_sound ("boglord/slime_miss.wav");
	bi::precache_sound (qstr::boglord_slime_miss_wav);
	// self.ad_sight_sound = "boglord/sight.wav";
	self.set (&qfields::ad_sight_sound, qstr::boglord_sight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound ("boglord/thud.wav");
	bi::precache_sound (qstr::boglord_thud_wav);
	// precache_sound ("boglord/bangdoor1.wav");
	bi::precache_sound (qstr::boglord_bangdoor1_wav);
	// precache_sound ("boglord/bangdoor2.wav");
	bi::precache_sound (qstr::boglord_bangdoor2_wav);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-32 -32 -24'; // Special Size
	self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	// self.ad_bbmaxs = '32 32 80';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 80.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM; // Custom size
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.ad_gibhealth = -60;   // Shambler gibness!
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;   // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;   // Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_timeout = 2;   // long pause on pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 8;
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 8.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE; // Large stomping feet
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_blockudeath = ad_TRUE;  // No player gib sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_pain_longanim = ad_FALSE;  // cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.ad_tetherturn = ad_TRUE;   // Always turn towards enemy
	self.set (&qfields::ad_tetherturn, G->TRUE_);
	// self.ad_tetherpause = 0.9;   // Rarely pauses to attacks
	self.set (&qfields::ad_tetherpause, 0.899999976f);
	// self.dmg = 40;     // Radius dmg for gibondeath
	self.set (&qfields::dmg, 40.0f);
	// if (self.ad_attack_rage <= 0) self.ad_attack_rage = 0;
	if (self->ad_attack_rage <= 0.0f)
	{
		self.set (&qfields::ad_attack_rage, 0.0f);
	}
	// if (self.ad_attack_rage >= 1) self.ad_attack_rage = 1;
	if (self->ad_attack_rage >= 1.0f)
	{
		self.set (&qfields::ad_attack_rage, 1.0f);
	}
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (G->self);
	// if (self.classname == "monster_gug") {
	if (QCPP_SEQ (self->classname, qstr::monster_gug))
	{
		// self.ad_resist_shells = self.ad_resist_nails = 0;
		self.set (&qfields::ad_resist_nails, 0.0f);
		self.set (&qfields::ad_resist_shells, 0.0f);
		// self.ad_resist_rockets = 0.5; self.ad_resist_cells = 0;
		self.set (&qfields::ad_resist_rockets, 0.5f);
		self.set (&qfields::ad_resist_cells, 0.0f);
		// else {
		// self.ad_resist_shells = self.ad_resist_nails = 0;
	}
	else
	{
		self.set (&qfields::ad_resist_nails, 0.0f);
		self.set (&qfields::ad_resist_shells, 0.0f);
		// self.ad_resist_rockets = self.ad_resist_cells = 0.75;
		self.set (&qfields::ad_resist_cells, 0.75f);
		self.set (&qfields::ad_resist_rockets, 0.75f);
		// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
		self.set (&qfields::ad_reflectlightning, G->TRUE_);
		// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
		self.set (&qfields::ad_reflectplasma, G->TRUE_);
		// self.ad_th_checkattack = ad_BogLordCheckAttack;
	}
	self.set (&qfields::ad_th_checkattack, G->ad_BogLordCheckAttack);
	// self.ad_th_stand = ad_bogl_stand1;
	self.set (&qfields::ad_th_stand, G->ad_bogl_stand1);
	// self.ad_th_walk = ad_bogl_walk1;
	self.set (&qfields::ad_th_walk, G->ad_bogl_walk1);
	// self.ad_th_run = ad_bogl_run1;
	self.set (&qfields::ad_th_run, G->ad_bogl_run1);
	// self.ad_th_melee = ad_bogl_smash1;
	self.set (&qfields::ad_th_melee, G->ad_bogl_smash1);
	// self.ad_th_missile = ad_bogl_magic1;
	self.set (&qfields::ad_th_missile, G->ad_bogl_magic1);
	// self.ad_th_pain = ad_bogl_pain;
	self.set (&qfields::ad_th_pain, G->ad_bogl_pain);
	// self.ad_th_die = ad_bogl_die;
	self.set (&qfields::ad_th_die, G->ad_bogl_die);
	// self.ad_th_wakeup = ad_bogl_wakeup1;
	self.set (&qfields::ad_th_wakeup, G->ad_bogl_wakeup1);
	// self.ad_th_tether = ad_bogl_tetherattack;
	self.set (&qfields::ad_th_tether, G->ad_bogl_tetherattack);
	// self.ad_classtype = ad_CT_MONBOGLORD;
	self.set (&qfields::ad_classtype, G->ad_CT_MONBOGLORD);
	// self.ad_classgroup = ad_CG_DEMON;
	self.set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_bossboglord.qc:602
void ad_monster_gug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gug);
	const Ent self = game::self ();
	// self.ad_attack_rage = 0.8;
	self.set (&qfields::ad_attack_rage, 0.800000012f);
	// if (self.health <= 0) self.health = 2000;
	if (self->health <= 0.0f)
	{
		self.set (&qfields::health, 2000.0f);
	}
	// self.spawnflags = self.spawnflags | ad_MON_BOGL_STRONG;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
	// ad_monster_boglord();
	qc::ad_monster_boglord ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossboglord[] = {
	// ad/ad_mon_bossboglord.qc:35
	{fnum::ad_bogl_stand1, 0, fnum::ad_bogl_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_bogl_stand2, 1, fnum::ad_bogl_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_bogl_stand3, 2, fnum::ad_bogl_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_bogl_stand4, 3, fnum::ad_bogl_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_bogl_stand5, 4, fnum::ad_bogl_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_bogl_stand6, 5, fnum::ad_bogl_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_bogl_stand7, 6, fnum::ad_bogl_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_bogl_stand8, 7, fnum::ad_bogl_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_bogl_stand9, 8, fnum::ad_bogl_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_bogl_stand10, 9, fnum::ad_bogl_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand10
	{fnum::ad_bogl_stand11, 10, fnum::ad_bogl_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand11
	{fnum::ad_bogl_stand12, 11, fnum::ad_bogl_stand13, [] (Ent) { qc::ad_ai_stand (); }}, // $stand12
	{fnum::ad_bogl_stand13, 12, fnum::ad_bogl_stand14, [] (Ent) { qc::ad_ai_stand (); }}, // $stand13
	{fnum::ad_bogl_stand14, 13, fnum::ad_bogl_stand15, [] (Ent) { qc::ad_ai_stand (); }}, // $stand14
	{fnum::ad_bogl_stand15, 14, fnum::ad_bogl_stand16, [] (Ent) { qc::ad_ai_stand (); }}, // $stand15
	{fnum::ad_bogl_stand16, 15, fnum::ad_bogl_stand17, [] (Ent) { qc::ad_ai_stand (); }}, // $stand16
	{fnum::ad_bogl_stand17, 16, fnum::ad_bogl_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand17

	// ad/ad_mon_bossboglord.qc:54
	{fnum::ad_bogl_walk1, 17, fnum::ad_bogl_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (10.0f); }}, // $walk1
	{fnum::ad_bogl_walk2, 18, fnum::ad_bogl_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (9.0f); }}, // $walk2
	{fnum::ad_bogl_walk3, 19, fnum::ad_bogl_walk4, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk3
	{fnum::ad_bogl_walk4, 20, fnum::ad_bogl_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk4
	{fnum::ad_bogl_walk5, 21, fnum::ad_bogl_walk6, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk5
	{fnum::ad_bogl_walk6, 22, fnum::ad_bogl_walk7, [] (Ent) { qc::ad_ai_walk (12.0f); }}, // $walk6
	{fnum::ad_bogl_walk7, 23, fnum::ad_bogl_walk8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walk7
	{fnum::ad_bogl_walk8, 24, fnum::ad_bogl_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_bogl_walk9, 25, fnum::ad_bogl_walk10, [] (Ent) { qc::ad_ai_walk (13.0f); }}, // $walk9
	{fnum::ad_bogl_walk10, 26, fnum::ad_bogl_walk11, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk10
	{fnum::ad_bogl_walk11, 27, fnum::ad_bogl_walk12, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk11
	{fnum::ad_bogl_walk12, 28, fnum::ad_bogl_walk1, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk12

	// ad/ad_mon_bossboglord.qc:68
	{fnum::ad_bogl_run1, 29, fnum::ad_bogl_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_bogl_run2, 30, fnum::ad_bogl_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (24.0f); }}, // $run2
	{fnum::ad_bogl_run3, 31, fnum::ad_bogl_run4, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run3
	{fnum::ad_bogl_run4, 32, fnum::ad_bogl_run5, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_bogl_run5, 33, fnum::ad_bogl_run6, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (24.0f); }}, // $run5
	{fnum::ad_bogl_run6, 34, fnum::ad_bogl_run1, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run6

	// ad/ad_mon_bossboglord.qc:206
	{fnum::ad_bogl_smash1, 35, fnum::ad_bogl_smash2, ad_bogl_smash1_act}, // $smash1
	{fnum::ad_bogl_smash2, 36, fnum::ad_bogl_smash3, ad_bogl_smash2_act}, // $smash2
	{fnum::ad_bogl_smash3, 37, fnum::ad_bogl_smash4, ad_bogl_smash3_act}, // $smash3
	{fnum::ad_bogl_smash4, 38, fnum::ad_bogl_smash5, ad_bogl_smash4_act}, // $smash4
	{fnum::ad_bogl_smash5, 39, fnum::ad_bogl_smash6, ad_bogl_smash5_act}, // $smash5
	{fnum::ad_bogl_smash6, 40, fnum::ad_bogl_smash7, ad_bogl_smash6_act}, // $smash6
	{fnum::ad_bogl_smash7, 41, fnum::ad_bogl_smash8, ad_bogl_smash7_act}, // $smash7
	{fnum::ad_bogl_smash8, 42, fnum::ad_bogl_smash9, ad_bogl_smash8_act}, // $smash8
	{fnum::ad_bogl_smash9, 43, fnum::ad_bogl_smash10, [] (Ent self) { qc::ad_bogl_throwslime (self, glm::vec3 (32.0f, 24.0f, 108.0f), glm::vec3 (42.0f, -18.0f, 108.0f)); }}, // $smash9
	{fnum::ad_bogl_smash10, 44, fnum::ad_bogl_smash11, [] (Ent self) { qc::ad_ai_charge (self, 0.0f); }}, // $smash10
	{fnum::ad_bogl_smash11, 45, fnum::ad_bogl_smash12, [] (Ent self) { qc::ad_ai_charge (self, 5.0f); }}, // $smash11
	{fnum::ad_bogl_smash12, 46, fnum::ad_bogl_run1, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $smash12

	// ad/ad_mon_bossboglord.qc:332
	{fnum::ad_bogl_magic1, 65, fnum::ad_bogl_magic2, ad_bogl_magic1_act}, // $magic1
	{fnum::ad_bogl_magic2, 66, fnum::ad_bogl_magic3, [] (Ent self) { qc::ad_bogl_casting (self, glm::vec3 (0.0f, 53.0f, 86.0f), glm::vec3 (21.0f, -10.0f, 102.0f), 0.0f); }}, // $magic2
	{fnum::ad_bogl_magic3, 67, fnum::ad_bogl_magic4, [] (Ent self) { qc::ad_bogl_casting (self, glm::vec3 (-16.0f, 50.0f, 95.0f), glm::vec3 (11.0f, 0.0f, 108.0f), 1.0f); }}, // $magic3
	{fnum::ad_bogl_magic4, 68, fnum::ad_bogl_magic5, ad_bogl_magic4_act}, // $magic4
	{fnum::ad_bogl_magic5, 69, fnum::ad_bogl_magic6, [] (Ent self) { qc::ad_bogl_casting (self, glm::vec3 (-3.0f, 34.0f, 119.0f), glm::vec3 (19.0f, -15.0f, 110.0f), 3.0f); }}, // $magic5
	{fnum::ad_bogl_magic6, 70, fnum::ad_bogl_magic9, ad_bogl_magic6_act}, // $magic6
	{fnum::ad_bogl_magic9, 73, fnum::ad_bogl_magic10, [] (Ent self) { qc::ad_bogl_lightning (self); }}, // $magic9
	{fnum::ad_bogl_magic10, 74, fnum::ad_bogl_magic11, [] (Ent self) { QCPP_VM (); qc::ad_bogl_lightning (self); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $magic10
	{fnum::ad_bogl_magic11, 75, fnum::ad_bogl_magic12, ad_bogl_magic11_act}, // $magic11
	{fnum::ad_bogl_magic12, 76, fnum::ad_bogl_run1}, // $magic12

	// ad/ad_mon_bossboglord.qc:365
	{fnum::ad_bogl_pain1, 77, fnum::ad_bogl_pain2}, // $pain1
	{fnum::ad_bogl_pain2, 78, fnum::ad_bogl_pain3}, // $pain2
	{fnum::ad_bogl_pain3, 79, fnum::ad_bogl_pain4}, // $pain3
	{fnum::ad_bogl_pain4, 80, fnum::ad_bogl_pain5}, // $pain4
	{fnum::ad_bogl_pain5, 81, fnum::ad_bogl_pain6}, // $pain5
	{fnum::ad_bogl_pain6, 82, fnum::ad_bogl_run1}, // $pain6

	// ad/ad_mon_bossboglord.qc:392
	{fnum::ad_bogl_death1, 83, fnum::ad_bogl_death2}, // $death1
	{fnum::ad_bogl_death2, 84, fnum::ad_bogl_death3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_bogl_death3, 85, fnum::ad_bogl_death4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_bogl_death4, 86, fnum::ad_bogl_death5}, // $death4
	{fnum::ad_bogl_death5, 87, fnum::ad_bogl_death6}, // $death5
	{fnum::ad_bogl_death6, 88, fnum::ad_bogl_death7}, // $death6
	{fnum::ad_bogl_death7, 89, fnum::ad_bogl_death8}, // $death7
	{fnum::ad_bogl_death8, 90, fnum::ad_bogl_death9}, // $death8
	{fnum::ad_bogl_death9, 91, fnum::ad_bogl_death10}, // $death9
	{fnum::ad_bogl_death10, 92, fnum::ad_bogl_death11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death10
	{fnum::ad_bogl_death11, 93, fnum::ad_bogl_death11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death11

	// ad/ad_mon_bossboglord.qc:439
	{fnum::ad_bogl_wakeup1, 41, fnum::ad_bogl_wakeup2}, // $smash7
	{fnum::ad_bogl_wakeup2, 42, fnum::ad_bogl_wakeup3, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::boglord_melee3_wav, 1.0f, G->TRUE_); }}, // $smash8
	{fnum::ad_bogl_wakeup3, 43, fnum::ad_bogl_wakeup4}, // $smash9
	{fnum::ad_bogl_wakeup4, 44, fnum::ad_bogl_wakeup5}, // $smash10
	{fnum::ad_bogl_wakeup5, 45, fnum::ad_bogl_wakeup6}, // $smash11
	{fnum::ad_bogl_wakeup6, 46, fnum::ad_bogl_run1}, // $smash12
};
// clang-format on
extern const game::FrameTable ad_mon_bossboglord_frames {frames_ad_mon_bossboglord,
                                                         (int)Q_COUNTOF (frames_ad_mon_bossboglord)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_bogl_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_bogl_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_bogl_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_bogl_throwslime ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_throwslime (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_bogl_slimeball ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_slimeball (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_bogl_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_lightning (game::self ());
	QCPP_DONEG ();
}
void ad_bogl_casting ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_casting (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_bogl_tetherattack ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_tetherattack ();
	QCPP_DONEG ();
}
void ad_bogl_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_bogl_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_bogl_die ();
	QCPP_DONEG ();
}
void ad_monster_boglord ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_boglord ();
	QCPP_DONEG ();
}
void ad_monster_gug ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_gug ();
	QCPP_DONEG ();
}
} // namespace qct
