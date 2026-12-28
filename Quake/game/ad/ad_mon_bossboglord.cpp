// ad_mon_bossboglord.cpp -- the game code of QuakeC's ad/ad_mon_bossboglord.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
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
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_BogLordCheckAttack = 10266;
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
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
	}
	if (!self->ad_attachment2)
	{
		self.set (&qfields::ad_attachment2, bi::spawn ());
		self->ad_attachment2.set (&qfields::owner, self);
		self->ad_attachment2.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment2.set (&qfields::alpha, 0.850000024f);
	}
	if (!self->ad_attachment3)
	{
		self.set (&qfields::ad_attachment3, bi::spawn ());
		self->ad_attachment3.set (&qfields::owner, self);
		self->ad_attachment3.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment3.set (&qfields::alpha, 1.0f);
	}
}

// ad/ad_mon_bossboglord.qc:104
void ad_bogl_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
	}
	if (self->ad_attachment2)
	{
		bi::setmodel (self->ad_attachment2, qstr::empty);
	}
	if (self->ad_attachment3)
	{
		bi::setmodel (self->ad_attachment3, qstr::empty);
	}
}

// ad/ad_mon_bossboglord.qc:112
void ad_bogl_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	if (self->ad_attachment2)
	{
		self->ad_attachment2.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment2.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	if (self->ad_attachment3)
	{
		self->ad_attachment3.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment3.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_bossboglord.qc:131
void ad_bogl_throwslime (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_throwslime);
	qc::ad_bogl_finish_attachment (self);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_BLORDBALL + (G->ad_skill * qk::ad_SPEED_BLORDSKILL));
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_leftofs);
	v0 = E (self->enemy)->origin + (G->v_right * 8.0f);
	glm::vec3 ad_btarg = v0 - (G->v_up * 8.0f);
	glm::vec3 ad_dir = qbi::normalize (ad_btarg - ad_org);
	glm::vec3 ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_BLORD, self->ad_attack_speed);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_rightofs);
	v0 = E (self->enemy)->origin - (G->v_right * 8.0f);
	ad_btarg = v0 - (G->v_up * 8.0f);
	ad_dir = qbi::normalize (ad_btarg - ad_org);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, 0.0f);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, ad_avel, qk::ad_CT_PROJ_BLORD, self->ad_attack_speed);
}

// ad/ad_mon_bossboglord.qc:162
void ad_bogl_slimeball (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_sbframe, float ad_chfeet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_slimeball);
	if (self->health < 1.0f)
	{
		return;
	}
	if (!self->ad_attachment)
	{
		qc::ad_bogl_create_attachment (self);
	}
	if (ad_sbframe == 0.0f)
	{
		bi::setorigin (self->ad_attachment, self->origin);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORD2B));
		}
		else
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORD1B));
		}
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		bi::setorigin (self->ad_attachment2, self->origin);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORD2B));
		}
		else
		{
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORD1B));
		}
		bi::setsize (self->ad_attachment2, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment2.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment2.set (&qfields::solid, qk::SOLID_NOT);
	}
	qc::ad_ai_charge (self, ad_chfeet);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_leftofs);
	bi::setorigin (self->ad_attachment, ad_org);
	QSETF (QI (self->ad_attachment.bits ()), fld::angles_y, 604216, qbi::rint (qbi::random () * 359.0f));
	self->ad_attachment.set (&qfields::frame, ad_sbframe);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_rightofs);
	bi::setorigin (self->ad_attachment2, ad_org);
	QSETF (QI (self->ad_attachment2.bits ()), fld::angles_y, 604232, qbi::rint (qbi::random () * 359.0f));
	self->ad_attachment2.set (&qfields::frame, ad_sbframe);
}

// ad/ad_mon_bossboglord.qc:206
static void ad_bogl_smash1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_smash1  =[ $smash1,  ad_bogl_smash2 ] { ad_ai_charge(2);
	qc::ad_ai_charge (self, 2.0f);
	self.set (&qfields::ad_meleeattack, self->ad_meleeattack + 1.0f);
	if (self->ad_meleeattack > 2.0f)
	{
		self.set (&qfields::ad_meleeattack, 0.0f);
	}
	if (self->ad_meleeattack == 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::boglord_melee1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (self->ad_meleeattack == 1.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::boglord_melee2_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, qstr::boglord_melee3_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_bossboglord.qc:217
static void ad_bogl_smash2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_smash2  =[ $smash2,  ad_bogl_smash3 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, 0.0f);
	qc::ad_bogl_slimeball (self, glm::vec3 (21.0f, 70.0f, 60.0f), glm::vec3 (32.0f, -53.0f, 64.0f), 0.0f, 6.0f);
}

// ad/ad_mon_bossboglord.qc:219
static void ad_bogl_smash3_act (Ent self)
{
	// void() ad_bogl_smash3  =[ $smash3,  ad_bogl_smash4 ] {
	qc::ad_bogl_slimeball (self, glm::vec3 (-5.0f, 66.0f, 102.0f), glm::vec3 (2.0f, -58.0f, 104.0f), 1.0f, 6.0f);
}

// ad/ad_mon_bossboglord.qc:221
static void ad_bogl_smash4_act (Ent self)
{
	// void() ad_bogl_smash4  =[ $smash4,  ad_bogl_smash5 ] {
	qc::ad_bogl_slimeball (self, glm::vec3 (-34.0f, 48.0f, 122.0f), glm::vec3 (-34.0f, -48.0f, 124.0f), 2.0f, 5.0f);
}

// ad/ad_mon_bossboglord.qc:223
static void ad_bogl_smash5_act (Ent self)
{
	// void() ad_bogl_smash5  =[ $smash5,  ad_bogl_smash6 ] {
	qc::ad_bogl_slimeball (self, glm::vec3 (-58.0f, 30.0f, 114.0f), glm::vec3 (-60.0f, -30.0f, 114.0f), 3.0f, 4.0f);
}

// ad/ad_mon_bossboglord.qc:225
static void ad_bogl_smash6_act (Ent self)
{
	// void() ad_bogl_smash6  =[ $smash6,  ad_bogl_smash7 ] {
	qc::ad_bogl_slimeball (self, glm::vec3 (-58.0f, 20.0f, 109.0f), glm::vec3 (-62.0f, -17.0f, 110.0f), 4.0f, 1.0f);
}

// ad/ad_mon_bossboglord.qc:227
static void ad_bogl_smash7_act (Ent self)
{
	// void() ad_bogl_smash7  =[ $smash7,  ad_bogl_smash8 ] {
	qc::ad_bogl_slimeball (self, glm::vec3 (-24.0f, 20.0f, 114.0f), glm::vec3 (-26.0f, -14.0f, 124.0f), 5.0f, 0.0f);
}

// ad/ad_mon_bossboglord.qc:229
static void ad_bogl_smash8_act (Ent self)
{
	// void() ad_bogl_smash8  =[ $smash8,  ad_bogl_smash9 ] {
	qc::ad_bogl_slimeball (self, glm::vec3 (32.0f, 24.0f, 108.0f), glm::vec3 (42.0f, -18.0f, 108.0f), 6.0f, 0.0f);
}

// ad/ad_mon_bossboglord.qc:241
void ad_bogl_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_lightning);
	if (self->health < 1.0f)
	{
		return;
	}
	qc::ad_ai_face (self);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_BLORDBOLT + (G->ad_skill * qk::ad_SPEED_BLORDSKILL));
	qc::sound (self, qk::CHAN_WEAPON, qstr::boglord_bolt_fire_wav, 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->ad_pos3;
	glm::vec3 ad_org = v0 + qc::ad_vecrand (10.0f, 10.0f, 1.0f);
	float t0 = qc::ad_crandom ();
	glm::vec3 ad_vec = G->v_right * (t0 * (20.0f + (qbi::random () * 50.0f)));
	glm::vec3 ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_BLBOLT, self->ad_attack_speed);
	v0 = self->ad_pos3;
	ad_org = v0 + qc::ad_vecrand (10.0f, 10.0f, 1.0f);
	t0 = qc::ad_crandom ();
	ad_vec = G->v_right * (t0 * (20.0f + (qbi::random () * 50.0f)));
	ad_dir = qbi::normalize ((E (self->enemy)->origin + ad_vec) - ad_org);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_BLBOLT, self->ad_attack_speed);
}

// ad/ad_mon_bossboglord.qc:267
void ad_bogl_casting (Ent self, glm::vec3 ad_leftofs, glm::vec3 ad_rightofs, float ad_sbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_casting);
	if (self->health < 1.0f)
	{
		return;
	}
	if (!self->ad_attachment)
	{
		qc::ad_bogl_create_attachment (self);
	}
	if (ad_sbframe == 0.0f)
	{
		bi::setorigin (self->ad_attachment, self->origin);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORDBEAM2));
		}
		else
		{
			bi::setmodel (self->ad_attachment, Str (G->ad_MODEL_PROJ_BLORDBEAM1));
		}
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_attachment.set (&qfields::frame, 1.0f);
		bi::setorigin (self->ad_attachment2, self->origin);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORDBEAM2));
		}
		else
		{
			bi::setmodel (self->ad_attachment2, Str (G->ad_MODEL_PROJ_BLORDBEAM1));
		}
		bi::setsize (self->ad_attachment2, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment2.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment2.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_attachment2.set (&qfields::frame, 1.0f);
		bi::setorigin (self->ad_attachment3, self->origin);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
		{
			bi::setmodel (self->ad_attachment3, Str (G->ad_MODEL_PROJ_BLORD2B));
		}
		else
		{
			bi::setmodel (self->ad_attachment3, Str (G->ad_MODEL_PROJ_BLORD1B));
		}
		bi::setsize (self->ad_attachment3, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment3.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment3.set (&qfields::solid, qk::SOLID_NOT);
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	self.set (&qfields::pos1, v0 + qc::ad_attack_vector (ad_leftofs));
	v0 = self->origin;
	self.set (&qfields::pos2, v0 + qc::ad_attack_vector (ad_rightofs));
	glm::vec3 ad_dir = qbi::normalize (self->pos2 - self->pos1);
	glm::vec3 ad_tang = bi::vectoangles (ad_dir);
	float ad_midpoint = qbi::vlen (self->pos2 - self->pos1) * 0.5f;
	self.set (&qfields::ad_pos3, self->pos1 + (ad_dir * ad_midpoint));
	bi::setorigin (self->ad_attachment, self->pos1 + (ad_dir * 16.0f));
	bi::setorigin (self->ad_attachment2, self->pos2 - (ad_dir * 16.0f));
	float t0 = self->ad_attachment.bits ();
	self->ad_attachment2.set (&qfields::angles, ad_tang);
	Ent (QI (t0)).set (&qfields::angles, ad_tang);
	bi::setorigin (self->ad_attachment3, self->ad_pos3);
	QSETF (QI (self->ad_attachment3.bits ()), fld::angles_y, 604560, qbi::rint (qbi::random () * 359.0f));
	self->ad_attachment3.set (&qfields::frame, ad_sbframe + 8.0f);
	qc::ad_particle_explode (self, self->pos1, 5.0f + (qbi::random () * 5.0f), 1.0f, self->ad_part_style, qk::ad_PARTICLE_BURST_LOSTUP);
	qc::ad_particle_explode (self, self->pos2, 5.0f + (qbi::random () * 5.0f), 1.0f, self->ad_part_style, qk::ad_PARTICLE_BURST_LOSTUP);
}

// ad/ad_mon_bossboglord.qc:332
static void ad_bogl_magic1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_magic1 =[ $magic1, ad_bogl_magic2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	qc::sound (self, qk::CHAN_WEAPON, qstr::boglord_attack2_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_bossboglord.qc:339
static void ad_bogl_magic4_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_magic4 =[ $magic4, ad_bogl_magic5 ] {ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep (self, 0.0f);
	qc::ad_bogl_casting (self, glm::vec3 (-28.0f, 48.0f, 100.0f), glm::vec3 (6.0f, 3.0f, 110.0f), 2.0f);
}

// ad/ad_mon_bossboglord.qc:343
static void ad_bogl_magic6_act (Ent self)
{
	// void() ad_bogl_magic6 =[ $magic6, ad_bogl_magic9 ] {ad_bogl_lightning();
	qc::ad_bogl_lightning (self);
	qc::ad_bogl_finish_attachment (self);
	qc::ad_SpawnExplosion (self->ad_part_life, self->ad_pos3, qstr::boglord_slime_explode_wav);
}

// ad/ad_mon_bossboglord.qc:350
static void ad_bogl_magic11_act (Ent self)
{
	QCPP_VM ();
	// void() ad_bogl_magic11 =[ $magic11, ad_bogl_magic12 ] {
	if (G->ad_skill == qk::ad_SKILL_NIGHTMARE)
	{
		qc::ad_bogl_lightning (self);
	}
}

// ad/ad_mon_bossboglord.qc:356
void ad_bogl_tetherattack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_tetherattack);
	if (qbi::random () > 0.5f)
	{
		QCALLD (E (G->self)->ad_th_melee);
		return;
	}
	QCALLD (E (G->self)->ad_th_missile);
}

// ad/ad_mon_bossboglord.qc:374
void ad_bogl_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_pain);
	qc::ad_bogl_finish_attachment (self);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	if (self->ad_pain_check > 0.0f)
	{
		if (qbi::random () < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
		}
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			game::playFrame (game::Fn (fnum::ad_bogl_pain1));
		}
	}
}

// ad/ad_mon_bossboglord.qc:407
void ad_bogl_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_bogl_die);
	qc::ad_bogl_finish_attachment (game::self ());
	qc::ad_bogl_remove_attachment (game::self ());
	qc::ad_monster_death_precheck ();
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::boglord_death1_wav, 1.0f, qk::ATTN_NORM);
		game::playFrame (game::Fn (fnum::ad_bogl_death1));
		return;
	}
	qc::ad_T_RadiusDamage (G->self, G->self, E (G->self)->dmg, G->world, qk::ad_DAMAGEALL);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	qc::ad_SpawnExplosion (qk::ad_EXPLODE_SMALL, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
}

// ad/ad_mon_bossboglord.qc:451
void ad_monster_boglord ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boglord);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_bossboglord_mdl);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_BOGL_STRONG) != 0.0f)
	{
		// +2 skins
		self.set (&qfields::ad_headmdl, qstr::progs_h_boglordb_mdl);
		// Left claw
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_blclaw1b_mdl);
		// Right claw
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_blclaw2b_mdl);
		// foot
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_blfoot1b_mdl);
		// foot
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_blfoot2b_mdl);
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_RED);
		self.set (&qfields::ad_part_life, qk::ad_EXPLODE_MED);
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 2000.0f);
		}
		// Dark red/purple
		self.set (&qfields::ad_exactskin, 1.0f);
		// Cannot be poisonous
		self.set (&qfields::ad_poisonous, 0.0f);
		self.set (&qfields::ad_deathstring, qstr::was_toasted_by_a_fire_shambler);
		// +2 skins
	}
	else
	{
		self.set (&qfields::ad_headmdl, qstr::progs_h_boglord_mdl);
		// Left claw
		self.set (&qfields::ad_gib1mdl, qstr::progs_gib_blclaw1_mdl);
		// Right claw
		self.set (&qfields::ad_gib2mdl, qstr::progs_gib_blclaw2_mdl);
		// foot
		self.set (&qfields::ad_gib3mdl, qstr::progs_gib_blfoot1_mdl);
		// foot
		self.set (&qfields::ad_gib4mdl, qstr::progs_gib_blfoot2_mdl);
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_YELLOW);
		self.set (&qfields::ad_part_life, qk::ad_EXPLODE_POISON_MED);
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 1200.0f);
		}
		// Swampy green
		self.set (&qfields::ad_exactskin, 0.0f);
		// precache gibs
		qc::ad_precache_poisongibs ();
		// Green vulcan blood!
		self.set (&qfields::ad_poisonous, 1.0f);
		// Liquid Poison
		self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		self.set (&qfields::ad_deathstring, qstr::was_obliterated_by_the_bog_lord);
	}
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	bi::precache_model (self->ad_gib1mdl);
	bi::precache_model (self->ad_gib2mdl);
	bi::precache_model (self->ad_gib3mdl);
	bi::precache_model (self->ad_gib4mdl);
	// Slime ball
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORD1B));
	// Fire ball
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORD2B));
	// Floor blobs
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORD1S));
	// Lightning between hands
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBEAM1));
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBEAM2));
	// Large Bolt Projectile
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBOLT1));
	bi::precache_model (Str (G->ad_MODEL_PROJ_BLORDBOLT2));
	self.set (&qfields::ad_idle_sound, qstr::boglord_idle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::boglord_idle2_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	bi::precache_sound (qstr::boglord_death1_wav);
	self.set (&qfields::ad_pain_sound, qstr::boglord_pain1_wav);
	self.set (&qfields::ad_pain_sound2, qstr::boglord_pain2_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound2);
	bi::precache_sound (qstr::boglord_melee1_wav);
	bi::precache_sound (qstr::boglord_melee2_wav);
	bi::precache_sound (qstr::boglord_melee3_wav);
	bi::precache_sound (qstr::boglord_bolt_fire_wav);
	bi::precache_sound (qstr::boglord_attack2_wav);
	bi::precache_sound (qstr::boglord_slime_explode_wav);
	bi::precache_sound (qstr::boglord_slime_miss_wav);
	self.set (&qfields::ad_sight_sound, qstr::boglord_sight_wav);
	bi::precache_sound (self->ad_sight_sound);
	bi::precache_sound (qstr::boglord_thud_wav);
	bi::precache_sound (qstr::boglord_bangdoor1_wav);
	bi::precache_sound (qstr::boglord_bangdoor2_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Special Size
	self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 80.0f));
	// Custom size
	self.set (&qfields::ad_bboxtype, qk::ad_BBOX_CUSTOM);
	// Shambler gibness!
	self.set (&qfields::ad_gibhealth, -60.0f);
	// Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// long pause on pain
	self.set (&qfields::ad_pain_timeout, 2.0f);
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 8.0f);
	}
	// Large stomping feet
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPELARGE);
	// No player gib sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// cannot be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// no slime/lava damage
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// Always turn towards enemy
	self.set (&qfields::ad_tetherturn, 1.0f);
	// Rarely pauses to attacks
	self.set (&qfields::ad_tetherpause, 0.899999976f);
	// Radius dmg for gibondeath
	self.set (&qfields::dmg, 40.0f);
	if (self->ad_attack_rage <= 0.0f)
	{
		self.set (&qfields::ad_attack_rage, 0.0f);
	}
	if (self->ad_attack_rage >= 1.0f)
	{
		self.set (&qfields::ad_attack_rage, 1.0f);
	}
	qc::ad_setup_passivestate_boss (G->self);
	if (QCPP_SEQ (self->classname, qstr::monster_gug))
	{
		self.set (&qfields::ad_resist_nails, 0.0f);
		self.set (&qfields::ad_resist_shells, 0.0f);
		self.set (&qfields::ad_resist_rockets, 0.5f);
		self.set (&qfields::ad_resist_cells, 0.0f);
	}
	else
	{
		self.set (&qfields::ad_resist_nails, 0.0f);
		self.set (&qfields::ad_resist_shells, 0.0f);
		self.set (&qfields::ad_resist_cells, 0.75f);
		self.set (&qfields::ad_resist_rockets, 0.75f);
		// Reflect lightning strikes
		self.set (&qfields::ad_reflectlightning, 1.0f);
		// Reflect plasma projectiles
		self.set (&qfields::ad_reflectplasma, 1.0f);
	}
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_BogLordCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_bogl_stand1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_bogl_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_bogl_run1));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_bogl_smash1));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_bogl_magic1));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_bogl_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_bogl_die));
	self.set (&qfields::ad_th_wakeup, game::Fn (fnum::ad_bogl_wakeup1));
	self.set (&qfields::ad_th_tether, game::Fn (fnum::ad_bogl_tetherattack));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONBOGLORD);
	self.set (&qfields::ad_classgroup, qk::ad_CG_DEMON);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// ad/ad_mon_bossboglord.qc:602
void ad_monster_gug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gug);
	const Ent self = game::self ();
	self.set (&qfields::ad_attack_rage, 0.800000012f);
	if (self->health <= 0.0f)
	{
		self.set (&qfields::health, 2000.0f);
	}
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_MON_BOGL_STRONG));
	qc::ad_monster_boglord ();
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
	{fnum::ad_bogl_walk2, 18, fnum::ad_bogl_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (9.0f); }}, // $walk2
	{fnum::ad_bogl_walk3, 19, fnum::ad_bogl_walk4, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk3
	{fnum::ad_bogl_walk4, 20, fnum::ad_bogl_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk4
	{fnum::ad_bogl_walk5, 21, fnum::ad_bogl_walk6, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk5
	{fnum::ad_bogl_walk6, 22, fnum::ad_bogl_walk7, [] (Ent) { qc::ad_ai_walk (12.0f); }}, // $walk6
	{fnum::ad_bogl_walk7, 23, fnum::ad_bogl_walk8, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (8.0f); }}, // $walk7
	{fnum::ad_bogl_walk8, 24, fnum::ad_bogl_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_bogl_walk9, 25, fnum::ad_bogl_walk10, [] (Ent) { qc::ad_ai_walk (13.0f); }}, // $walk9
	{fnum::ad_bogl_walk10, 26, fnum::ad_bogl_walk11, [] (Ent) { qc::ad_ai_walk (9.0f); }}, // $walk10
	{fnum::ad_bogl_walk11, 27, fnum::ad_bogl_walk12, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk11
	{fnum::ad_bogl_walk12, 28, fnum::ad_bogl_walk1, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $walk12

	// ad/ad_mon_bossboglord.qc:68
	{fnum::ad_bogl_run1, 29, fnum::ad_bogl_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_bogl_run2, 30, fnum::ad_bogl_run3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (24.0f); }}, // $run2
	{fnum::ad_bogl_run3, 31, fnum::ad_bogl_run4, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run3
	{fnum::ad_bogl_run4, 32, fnum::ad_bogl_run5, [] (Ent) { qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_bogl_run5, 33, fnum::ad_bogl_run6, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (24.0f); }}, // $run5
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
	{fnum::ad_bogl_magic10, 74, fnum::ad_bogl_magic11, [] (Ent self) { qc::ad_bogl_lightning (self); qc::ad_monster_footstep (self, 0.0f); }}, // $magic10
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
	{fnum::ad_bogl_wakeup2, 42, fnum::ad_bogl_wakeup3, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, qstr::boglord_melee3_wav, 1.0f, qk::ATTN_NORM); }}, // $smash8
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
