// ad_mon_wraith.cpp -- the game code of QuakeC's ad/ad_mon_wraith.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/ad_mon_wraith.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_wraith.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int velocity_z = 18;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int spawnflags = 89;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_wraith_stand1 = 17686;
constexpr int ad_wraith_stand2 = 17687;
constexpr int ad_wraith_stand3 = 17688;
constexpr int ad_wraith_stand4 = 17689;
constexpr int ad_wraith_stand5 = 17690;
constexpr int ad_wraith_stand6 = 17691;
constexpr int ad_wraith_stand7 = 17692;
constexpr int ad_wraith_stand8 = 17693;
constexpr int ad_wraith_stand9 = 17694;
constexpr int ad_wraith_stand10 = 17695;
constexpr int ad_wraith_stand11 = 17696;
constexpr int ad_wraith_stand12 = 17697;
constexpr int ad_wraith_walk1 = 17698;
constexpr int ad_wraith_walk2 = 17699;
constexpr int ad_wraith_walk3 = 17700;
constexpr int ad_wraith_walk4 = 17701;
constexpr int ad_wraith_walk5 = 17702;
constexpr int ad_wraith_walk6 = 17703;
constexpr int ad_wraith_walk7 = 17704;
constexpr int ad_wraith_walk8 = 17705;
constexpr int ad_wraith_walk9 = 17706;
constexpr int ad_wraith_walk10 = 17707;
constexpr int ad_wraith_run1 = 17708;
constexpr int ad_wraith_run2 = 17709;
constexpr int ad_wraith_run3 = 17710;
constexpr int ad_wraith_run4 = 17711;
constexpr int ad_wraith_run5 = 17712;
constexpr int ad_wraith_run6 = 17713;
constexpr int ad_wraith_run7 = 17714;
constexpr int ad_wraith_run8 = 17715;
constexpr int ad_wraith_run9 = 17716;
constexpr int ad_wraith_run10 = 17717;
constexpr int ad_wraith_create_attachment = 17718;
constexpr int ad_wraith_finish_attachment = 17719;
constexpr int ad_wraith_remove_attachment = 17720;
constexpr int ad_debuff_fade = 17721;
constexpr int ad_wraith_debuff_chunk = 17722;
constexpr int ad_wraith_debuff_shrink = 17723;
constexpr int ad_wraith_fire_touch = 17724;
constexpr int ad_wraith_fire_think = 17725;
constexpr int ad_wraith_debuff_explode = 17726;
constexpr int ad_wraith_debuff_trail = 17727;
constexpr int ad_wraith_debuffball = 17728;
constexpr int ad_wraith_debuff = 17729;
constexpr int ad_wraith_debuff1 = 17730;
constexpr int ad_wraith_magicA2 = 17731;
constexpr int ad_wraith_magicA3 = 17732;
constexpr int ad_wraith_magicA4 = 17733;
constexpr int ad_wraith_magicA5 = 17734;
constexpr int ad_wraith_magicA6 = 17735;
constexpr int ad_wraith_magicA7 = 17736;
constexpr int ad_wraith_magicA8 = 17737;
constexpr int ad_wraith_magicA9 = 17738;
constexpr int ad_wraith_magicA10 = 17739;
constexpr int ad_wraith_magicA11 = 17740;
constexpr int ad_wraith_magicA12 = 17741;
constexpr int ad_wraith_magicA13 = 17742;
constexpr int ad_wraith_magicA14 = 17743;
constexpr int ad_wraith_nailball = 17744;
constexpr int ad_wraith_firenails = 17745;
constexpr int ad_wraith_nails1 = 17746;
constexpr int ad_wraith_magicC2 = 17747;
constexpr int ad_wraith_magicC3 = 17748;
constexpr int ad_wraith_magicC4 = 17749;
constexpr int ad_wraith_magicC5 = 17750;
constexpr int ad_wraith_magicC6 = 17751;
constexpr int ad_wraith_magicC7 = 17752;
constexpr int ad_wraith_magicC8 = 17753;
constexpr int ad_wraith_magicC9 = 17754;
constexpr int ad_wraith_magicC10 = 17755;
constexpr int ad_wraith_magicC11 = 17756;
constexpr int ad_wraith_magicC12 = 17757;
constexpr int ad_wraith_magicC13 = 17758;
constexpr int ad_wraith_magicC14 = 17759;
constexpr int ad_wraith_magicC15 = 17760;
constexpr int ad_Setup_WraithEgg = 17761;
constexpr int ad_wraith_minion1 = 17762;
constexpr int ad_wraith_magicB2 = 17763;
constexpr int ad_wraith_magicB3 = 17764;
constexpr int ad_wraith_magicB4 = 17765;
constexpr int ad_wraith_magicB5 = 17766;
constexpr int ad_wraith_magicB6 = 17767;
constexpr int ad_wraith_magicB7 = 17768;
constexpr int ad_wraith_magicB8 = 17769;
constexpr int ad_wraith_magicB9 = 17770;
constexpr int ad_wraith_magicB10 = 17771;
constexpr int ad_wraith_magicB11 = 17772;
constexpr int ad_wraith_magicB12 = 17773;
constexpr int ad_wraith_magicB13 = 17774;
constexpr int ad_wraith_magic = 17775;
constexpr int ad_wraith_painA1 = 17776;
constexpr int ad_wraith_painA2 = 17777;
constexpr int ad_wraith_painA3 = 17778;
constexpr int ad_wraith_painA4 = 17779;
constexpr int ad_wraith_painA5 = 17780;
constexpr int ad_wraith_painA6 = 17781;
constexpr int ad_wraith_painB1 = 17782;
constexpr int ad_wraith_painB2 = 17783;
constexpr int ad_wraith_painB3 = 17784;
constexpr int ad_wraith_painB4 = 17785;
constexpr int ad_wraith_painB5 = 17786;
constexpr int ad_wraith_painB6 = 17787;
constexpr int ad_wraith_painB7 = 17788;
constexpr int ad_wraith_painB8 = 17789;
constexpr int ad_wraith_painB9 = 17790;
constexpr int ad_wraith_painB10 = 17791;
constexpr int ad_wraith_painB11 = 17792;
constexpr int ad_wraith_pain = 17793;
constexpr int ad_wraith_death2 = 17794;
constexpr int ad_wraith_death3 = 17795;
constexpr int ad_wraith_death4 = 17796;
constexpr int ad_wraith_death5 = 17797;
constexpr int ad_wraith_death7 = 17798;
constexpr int ad_wraith_death9 = 17799;
constexpr int ad_wraith_death11 = 17800;
constexpr int ad_wraith_death13 = 17801;
constexpr int ad_wraith_death15 = 17802;
constexpr int ad_wraith_die = 17803;
constexpr int ad_monster_wraith = 17804;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_WraithCheckAttack = 10292;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_find_scorpion_template_nl {69680}; // "........ Cannot find scorpion template!\n"
constexpr game::StrImm cannot_find_spider_template_nl {69679}; // "........ Cannot find spider template!\n"
constexpr game::StrImm drole_r_explode_wav {67647}; // "drole/r_explode.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_wraithminion {57130}; // "monster_wraithminion"
constexpr game::StrImm monster_wraithminion2 {57131}; // "monster_wraithminion2"
constexpr game::StrImm progs_gib_wraith1_mdl {69684}; // "progs/gib_wraith1.mdl"
constexpr game::StrImm progs_gib_wraith2_mdl {69685}; // "progs/gib_wraith2.mdl"
constexpr game::StrImm progs_gib_wraith3_mdl {69686}; // "progs/gib_wraith3.mdl"
constexpr game::StrImm progs_mon_wraith_glow_mdl {69683}; // "progs/mon_wraith_glow.mdl"
constexpr game::StrImm progs_mon_wraith_mdl {69682}; // "progs/mon_wraith.mdl"
constexpr game::StrImm was_shattered_by_a_wraith_nl {69692}; // " was shattered by a Wraith\n"
constexpr game::StrImm wraith_attack1_wav {69619}; // "wraith/attack1.wav"
constexpr game::StrImm wraith_attack2_wav {69647}; // "wraith/attack2.wav"
constexpr game::StrImm wraith_attack3_wav {69672}; // "wraith/attack3.wav"
constexpr game::StrImm wraith_bounce_wav {67663}; // "wraith/bounce.wav"
constexpr game::StrImm wraith_death1_wav {69681}; // "wraith/death1.wav"
constexpr game::StrImm wraith_idle1_wav {69687}; // "wraith/idle1.wav"
constexpr game::StrImm wraith_idle2_wav {69688}; // "wraith/idle2.wav"
constexpr game::StrImm wraith_idle3_wav {69689}; // "wraith/idle3.wav"
constexpr game::StrImm wraith_pain1_wav {69690}; // "wraith/pain1.wav"
constexpr game::StrImm wraith_sight1_wav {69691}; // "wraith/sight1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_wraith.qc:80
static void ad_wraith_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_wraith_run1 =[ $stand3, ad_wraith_run2 ] {ad_monster_idle_sound();
	qc::ad_monster_idle_sound (game::self ());
	if (E (G->self)->ad_meleeattack < G->time)
	{
		float t0 = G->time + 4.0f;
		float t1 = qbi::random ();
		t1 = t1 + qbi::random ();
		game::self ().set (&qfields::ad_meleeattack, t0 + (t1 + (qbi::random () * 4.0f)));
		game::self ().set (&qfields::lefty, qbi::rint (1.0f - E (G->self)->lefty));
	}
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_wraith.qc:101
void ad_wraith_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
		self->ad_attachment.set (&qfields::alpha, 0.850000024f);
	}
	if (!self->ad_attachment2)
	{
		self.set (&qfields::ad_attachment2, bi::spawn ());
		self->ad_attachment2.set (&qfields::owner, self);
		self->ad_attachment2.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment2.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
		self->ad_attachment2.set (&qfields::alpha, 0.850000024f);
	}
	if (!self->ad_attachment3)
	{
		self.set (&qfields::ad_attachment3, bi::spawn ());
		self->ad_attachment3.set (&qfields::owner, self);
		self->ad_attachment3.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		self->ad_attachment3.set (&qfields::mdl, self->ad_weaponglow);
		self->ad_attachment3.set (&qfields::alpha, 0.5f);
	}
}

// ad/ad_mon_wraith.qc:128
void ad_wraith_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->ad_attachment2)
	{
		bi::setmodel (self->ad_attachment2, qstr::empty);
		self->ad_attachment2.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->ad_attachment3)
	{
		bi::setmodel (self->ad_attachment3, qstr::empty);
		self->ad_attachment3.set (&qfields::state, qk::ad_STATE_OFF);
		self->ad_attachment3.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// ad/ad_mon_wraith.qc:146
void ad_wraith_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_remove_attachment);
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

// ad/ad_mon_wraith.qc:166
void ad_debuff_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_debuff_fade);
	self.set (&qfields::alpha, 0.5f - ((G->time - self->ltime) / 0.5f));
	if (self->alpha < 0.200000003f)
	{
		self.set (&qfields::alpha, 0.0f);
		// Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// hide model
		self.set (&qfields::model, qstr::empty);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_mon_wraith.qc:184
void ad_wraith_debuff_chunk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_chunk);
	self.set (&qfields::think, game::Fn (fnum::ad_debuff_fade));
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::ltime, self->nextthink);
}

// ad/ad_mon_wraith.qc:194
void ad_wraith_debuff_shrink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_shrink);
	self.set (&qfields::lip, self->frame - 1.0f);
	if (self->lip < 0.0f)
	{
		qc::ad_wraith_debuff_chunk (self);
		return;
	}
	self.set (&qfields::frame, self->lip);
	self.set (&qfields::think, game::Fn (fnum::ad_wraith_debuff_shrink));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_wraith.qc:215
void ad_wraith_fire_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_touch);
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	if (E (G->other)->ad_classtype == qk::ad_CT_TEMPSTREAM)
	{
		return;
	}
	if (E (G->other)->health > 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + 1.0f);
	// Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// hide model
	self.set (&qfields::model, qstr::empty);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_wraith.qc:230
void ad_wraith_fire_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_think);
	QSETF (self, fld::velocity_z, 588346, (self->velocity.z + 10.0f) + (qbi::random () * 20.0f));
	self.set (&qfields::velocity, self->velocity - (self->velocity * 0.125f));
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame > self->count)
	{
		qc::ad_SUB_Remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_mon_wraith.qc:242
void ad_wraith_debuff_explode (glm::vec3 ad_start_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_explode);
	float ad_fire_loop = 0.0f;
	glm::vec3 ad_fire_angles = glm::vec3 (0.0f, 0.0f, 0.0f);
	while (frame.turn () && (ad_fire_loop < 360.0f))
	{
		G->ad_newmis = Ent (bi::spawn ().ofs ());
		G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_TEMPSTREAM);
		// Fly, no gravity
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		G->ad_newmis.set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_FLAME));
		glm::vec3 ad_org = ad_start_org;
		ad_org.z = ad_org.z + (qc::ad_crandom () * 24.0f);
		bi::setorigin (G->ad_newmis, ad_org);
		bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		ad_fire_angles.y = ad_fire_loop;
		bi::makevectors (ad_fire_angles);
		glm::vec3 ad_dir = qc::ad_vecrand (0.0f, 50.0f, 0.0f);
		ad_dir = ad_dir + (G->v_forward * (400.0f + (qbi::random () * 50.0f)));
		G->ad_newmis.set (&qfields::velocity, ad_dir);
		G->ad_newmis.set (&qfields::count, 6.0f);
		G->ad_newmis.set (&qfields::frame, qbi::rint (qbi::random () * 2.0f));
		if (G->ad_engine == qk::ad_ENG_DPEXT)
		{
			G->ad_newmis.set (&qfields::effects, E (G->ad_newmis)->effects + qk::ad_EF_NOSHADOW);
		}
		G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_wraith_fire_think));
		G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_wraith_fire_touch));
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		ad_fire_loop = ad_fire_loop + qbi::rint (qbi::random () * 15.0f);
	}
}

// ad/ad_mon_wraith.qc:282
void ad_wraith_debuff_trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_trail);
	int ad_tent;
	bi::makevectors (E (G->self)->angles);
	glm::vec3 ad_orgofs = glm::vec3 (52.0f, 4.0f, 6.0f);
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	glm::vec3 ad_tvec = qc::ad_SUB_orgEnemyTarget (game::self ()) - ad_org;
	glm::vec3 ad_dir = qbi::normalize (ad_tvec);
	glm::vec3 ad_tang = bi::vectoangles (ad_dir);
	float ad_tpc = bi::pointcontents (ad_org);
	if ((ad_tpc == qk::CONTENT_SOLID) || (ad_tpc == qk::CONTENT_SKY))
	{
		return;
	}
	ad_tpc = bi::pointcontents (ad_org + (ad_dir * 16.0f));
	if ((ad_tpc == qk::CONTENT_SOLID) || (ad_tpc == qk::CONTENT_SKY))
	{
		return;
	}
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (game::self ()));
	bi::traceline (ad_org, QV (OFS_RETURN), 0.0f, G->self);
	float ad_tdist = G->trace_fraction * qbi::vlen (ad_tvec);
	if (ad_tdist < 32.0f)
	{
		return;
	}
	float ad_tloop = ad_tdist / 32.0f;
	float ad_tcount = 0.0f;
	if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// Fix for T_damage inside ApplyFireDmg
		game::self ().set (&qfields::owner, G->self);
		F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
		F (OFS_PARM1) = qk::ad_DAMAGE_PYROWRAITH;
		F (OFS_PARM2) = qk::ad_DAMAGE_PYROWRAITH;
		QCPP_CALL (588491, 3, game::entry<qc::ad_ApplyFireDmg>);
	}
	else
	{
		if (qc::ad_ai_foundbreakable (G->self, G->trace_ent, 0.0f) != 0.0f)
		{
			qc::ad_T_Damage (G->trace_ent, G->self, G->self, 100.0f, qk::ad_DAMARMOR);
		}
	}
	while (frame.turn () && (ad_tcount < ad_tloop))
	{
		ad_tvec = ad_org + (ad_dir * (16.0f + (ad_tcount * 32.0f)));
		ad_tent = bi::spawn ().ofs ();
		Ent (ad_tent).set (&qfields::owner, G->self);
		Ent (ad_tent).set (&qfields::ad_classtype, qk::ad_CT_PROJ_WBOLT);
		bi::setsize (Ent (ad_tent), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// Needs to float up
		Ent (ad_tent).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		Ent (ad_tent).set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (Ent (ad_tent), Str (G->ad_MODEL_PROJ_WTRAIL));
		bi::setorigin (Ent (ad_tent), ad_tvec);
		// Slowly drift up to create trail particles
		Ent (ad_tent).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
		// Rotate segment into place
		Ent (ad_tent).set (&qfields::angles, ad_tang);
		// Fast rotate animation group
		Ent (ad_tent).set (&qfields::frame, 2.0f);
		// Flame yellow/red
		Ent (ad_tent).set (&qfields::skin, 3.0f);
		// Next segment
		ad_tcount = ad_tcount + 1.0f;
		Ent (ad_tent).set (&qfields::think, game::Fn (fnum::ad_wraith_debuff_chunk));
		Ent (ad_tent).set (&qfields::nextthink, G->time + (ad_tcount * 0.0500000007f));
	}
	game::self ().set (&qfields::ad_finaldest, ad_tvec + (ad_dir * 16.0f));
	ad_tent = bi::spawn ().ofs ();
	Ent (ad_tent).set (&qfields::owner, G->self);
	Ent (ad_tent).set (&qfields::ad_classtype, qk::ad_CT_PROJ_WBOLT);
	bi::setsize (Ent (ad_tent), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// Needs to float upward
	Ent (ad_tent).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (ad_tent).set (&qfields::solid, qk::SOLID_NOT);
	// Initial ball
	bi::setmodel (Ent (ad_tent), Str (G->ad_MODEL_PROJ_WBALL));
	// Move ball to end of final segment
	bi::setorigin (Ent (ad_tent), E (G->self)->ad_finaldest);
	// Slowly drift upwards
	Ent (ad_tent).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
	// Slight rotation on all axis
	Ent (ad_tent).set (&qfields::avelocity, glm::vec3 (100.0f, 100.0f, 100.0f));
	// Start really large
	Ent (ad_tent).set (&qfields::frame, 6.0f);
	Ent (ad_tent).set (&qfields::skin, qk::ad_BALL_DEBUFF_COL2);
	// Animate manually
	Ent (ad_tent).set (&qfields::think, game::Fn (fnum::ad_wraith_debuff_shrink));
	Ent (ad_tent).set (&qfields::nextthink, G->time + 0.100000001f);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// hard coded explosion
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.z);
	qc::sound (Ent (ad_tent), qk::CHAN_WEAPON, qstr::drole_r_explode_wav, 1.0f, qk::ATTN_NORM);
	qc::ad_wraith_debuff_explode (E (G->self)->ad_finaldest);
}

// ad/ad_mon_wraith.qc:388
void ad_wraith_debuffball (Ent self, Ent ad_handent, glm::vec3 ad_orgofs, glm::vec3 ad_orgside, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuffball);
	if (ad_dbframe == 0.0f)
	{
		ad_handent.set (&qfields::state, qk::ad_STATE_ON);
		bi::setorigin (ad_handent, self->origin);
		bi::setmodel (ad_handent, E (ad_handent)->mdl);
		bi::setsize (ad_handent, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		ad_handent.set (&qfields::movetype, qk::MOVETYPE_NONE);
		ad_handent.set (&qfields::solid, qk::SOLID_NOT);
		ad_handent.set (&qfields::skin, qk::ad_BALL_DEBUFF_COL1);
	}
	glm::vec3 ad_org = ((self->origin + (G->v_forward * ad_orgofs.x)) + (ad_orgside * ad_orgofs.y)) +
	                   (G->v_up * ad_orgofs.z);
	bi::setorigin (ad_handent, ad_org);
	QSETF (ad_handent, fld::angles_y, 588645, qbi::rint (qbi::random () * 359.0f));
	ad_handent.set (&qfields::frame, ad_dbframe);
}

// ad/ad_mon_wraith.qc:411
void ad_wraith_debuff (Ent self, glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff);
	if (self->health < 1.0f)
	{
		return;
	}
	if (ad_dbframe == 0.0f)
	{
		self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wraith_attack1_wav, 1.0f, qk::ATTN_NORM);
		bi::setorigin (self->ad_attachment3, self->origin);
		bi::setmodel (self->ad_attachment3, E (self->ad_attachment3)->mdl);
		bi::setsize (self->ad_attachment3, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment3.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment3.set (&qfields::solid, qk::SOLID_NOT);
	}
	self.set (&qfields::skin, self->ad_exactskin + 1.0f);
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHAFIRE);
	qc::ad_particle_explode (self, self->origin, 20.0f, 2.0f, self->ad_part_style, qk::ad_PARTICLE_BURST_UPWARD);
	self->ad_attachment3.set (&qfields::angles, self->angles);
	self->ad_attachment3.set (&qfields::frame, self->frame);
	self->ad_attachment3.set (&qfields::velocity, self->velocity);
	float t0 = self->ad_attachment3.bits ();
	Ent (QI (t0)).set (&qfields::alpha, 0.100000001f + (qbi::random () * 0.5f));
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	qc::ad_wraith_debuffball (self, self->ad_attachment, ad_orgofs, G->v_right, ad_dbframe);
	qc::ad_wraith_debuffball (self, self->ad_attachment2, ad_orgofs, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right, ad_dbframe);
}

// ad/ad_mon_wraith.qc:465
static void ad_wraith_magicA12_act (Ent)
{
	QCPP_VM ();
	// void() ad_wraith_magicA12 =[ $magicA12, ad_wraith_magicA13 ] {
	qc::ad_wraith_debuff (game::self (), glm::vec3 (52.0f, 4.0f, 6.0f), 6.0f);
	qc::ad_wraith_debuff_trail ();
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	game::self ().set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
}

// ad/ad_mon_wraith.qc:481
void ad_wraith_nailball (Ent self, glm::vec3 ad_orgofs, float ad_nbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_nailball);
	if (self->health < 1.0f)
	{
		return;
	}
	if (ad_nbframe == 0.0f)
	{
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		bi::setorigin (self->ad_attachment, self->origin);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS) != 0.0f)
		{
			self->ad_attachment.set (&qfields::skin, qk::ad_BALL_NAIL_COL2);
			// else self.ad_attachment.skin = ad_BALL_NAIL_COL1;
		}
		else
		{
			self->ad_attachment.set (&qfields::skin, 0.0f);
		}
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wraith_attack2_wav, 1.0f, qk::ATTN_NORM);
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	bi::setorigin (self->ad_attachment, ad_org);
	QSETF (QI (self->ad_attachment.bits ()), fld::angles_y, 588854, qbi::rint (qbi::random () * 359.0f));
	self->ad_attachment.set (&qfields::frame, ad_nbframe);
}

// ad/ad_mon_wraith.qc:514
void ad_wraith_firenails (Ent self, glm::vec3 ad_boneofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_firenails);
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_WRAITHBONE + (G->ad_skill * qk::ad_SPEED_WBONESKILL));
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_boneofs);
	// ad_dir = ad_SUB_orgEnemyTarget() + v_right*(ad_BONEOFFSET*3);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	glm::vec3 ad_dir = QV (OFS_RETURN) + (G->v_right * 24.0f);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, self->ad_attack_speed + (qbi::random () * 25.0f));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_right*(ad_BONEOFFSET*3);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) - (G->v_right * 24.0f);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, self->ad_attack_speed + (qbi::random () * 25.0f));
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) + (G->v_up * qk::ad_BONEOFFSET);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, self->ad_attack_speed + (qbi::random () * 25.0f));
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) - (G->v_up * qk::ad_BONEOFFSET);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, self->ad_attack_speed + (qbi::random () * 25.0f));
}

// ad/ad_mon_wraith.qc:542
static void ad_wraith_nails1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_wraith_nails1 =[ $magicC1, ad_wraith_magicC2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// Fire more frequent
	QCPP_BUILTIN (588937, 0, 7); // random
	qc::ad_SUB_AttackFinished (self, 1.0f + F (OFS_RETURN));
}

// ad/ad_mon_wraith.qc:553
static void ad_wraith_magicC10_act (Ent self)
{
	// void() ad_wraith_magicC10 =[ $magicC10, ad_wraith_magicC11 ] {
	qc::ad_wraith_finish_attachment (self);
	qc::ad_wraith_firenails (self, glm::vec3 (60.0f, 4.0f, 14.0f));
}

// ad/ad_mon_wraith.qc:570
void ad_Setup_WraithEgg (Ent self, glm::vec3 ad_eggofs, float ad_eggframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_WraithEgg);
	if (self->health < 1.0f)
	{
		return;
	}
	if (ad_eggframe == 0.0f)
	{
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		bi::setorigin (self->ad_attachment, self->origin);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_attachment.set (&qfields::skin, qk::ad_BALL_SPIDER_COL1);
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wraith_attack3_wav, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::skin, self->ad_exactskin + 1.0f);
		self.set (&qfields::alpha, qk::ad_WRAITH_ALPHAFIRE);
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_eggofs);
	bi::setorigin (self->ad_attachment, ad_org);
	self->ad_attachment.set (&qfields::angles, self->angles);
	self->ad_attachment.set (&qfields::frame, ad_eggframe);
}

// ad/ad_mon_wraith.qc:616
static void ad_wraith_magicB9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_wraith_magicB9 =[ $magicB9, ad_wraith_magicB10 ] {
	// Not glowing anymore
	self.set (&qfields::skin, self->ad_exactskin);
	// Fade out
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	qc::ad_wraith_finish_attachment (self);
	qc::ad_Create_Egg (self, glm::vec3 (20.0f, 2.0f, 12.0f));
	qc::ad_particle_explode (self, self->origin, 30.0f, 2.0f, self->ad_part_style, qk::ad_PARTICLE_BURST_UPWARD);
}

// ad/ad_mon_wraith.qc:632
void ad_wraith_magic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magic);
	int ad_miniondef;
	qc::ad_wraith_create_attachment (self);
	int ad_truetarg = qc::ad_SUB_entEnemyTarget (self).ofs ();
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS) && !self->ad_minion_active)
	{
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_wraithminion).ofs ();
		if (E (ad_miniondef)->ad_classtype == qk::ad_CT_CACHESPIDER)
		{
			qc::ad_setup_minionsupport (self);
		}
		else
		{
			bi::dprint (qstr::cannot_find_spider_template_nl);
			self.set (&qfields::spawnflags, self->spawnflags - qk::ad_MON_WRAITH_SPIDERS);
			self.set (&qfields::ad_poisonous, 0.0f);
		}
	}
	float t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS);
	if (t0 && (t0 != 0.0f) && !self->ad_minion_active)
	{
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_wraithminion2).ofs ();
		if (E (ad_miniondef)->ad_classtype == qk::ad_CT_CACHESCORPION)
		{
			qc::ad_setup_minionsupport (self);
		}
		else
		{
			bi::dprint (qstr::cannot_find_scorpion_template_nl);
			QSETF (self, fld::spawnflags, 589174, self->spawnflags - qk::ad_MON_WRAITH_SCORPIONS);
		}
	}
	if ((float)((int)E (ad_truetarg)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// if (self.spawnflags & (ad_MON_WRAITH_SPIDERS | ad_MON_WRAITH_SCORPIONS)) {
		if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
		{
			self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
			if ((self->ad_minion_baseattack > 0.0f) && (self->ad_enemydist < qk::ad_MON_RANGE_MELEE))
			{
				game::playFrame (game::Fn (fnum::ad_wraith_nails1), self);
			}
			else
			{
				if (qc::ad_query_minionactive (self) == 1.0f)
				{
					game::playFrame (game::Fn (fnum::ad_wraith_minion1), self);
				}
				else
				{
					game::playFrame (game::Fn (fnum::ad_wraith_nails1), self);
				}
			}
		}
		else if (self->ad_attack_speed < G->time)
		{
			game::playFrame (game::Fn (fnum::ad_wraith_debuff1), self);
		}
		else if (E (ad_truetarg)->ad_burning != 0.0f)
		{
			game::playFrame (game::Fn (fnum::ad_wraith_nails1), self);
		}
		else
		{
			if (qbi::random () < 0.699999988f)
			{
				game::playFrame (game::Fn (fnum::ad_wraith_debuff1), self);
			}
			else
			{
				game::playFrame (game::Fn (fnum::ad_wraith_nails1), self);
			}
		}
		self.set (&qfields::ad_attack_speed, qk::ad_LARGE_TIMER);
		return;
	}
	game::playFrame (game::Fn (fnum::ad_wraith_nails1), self);
}

// ad/ad_mon_wraith.qc:714
void ad_wraith_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_pain);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	self.set (&qfields::skin, self->ad_exactskin);
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	qc::ad_wraith_finish_attachment (self);
	if (self->ad_pain_check > 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		if (self->ad_pain_check == 1.0f)
		{
			if (qbi::random () < 0.850000024f)
			{
				game::playFrame (game::Fn (fnum::ad_wraith_painA1));
				return;
			}
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			game::playFrame (game::Fn (fnum::ad_wraith_painB1));
			return;
		}
		if (self->ad_pain_check == 2.0f)
		{
			self.set (&qfields::ad_axhitme, 0.0f);
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			game::playFrame (game::Fn (fnum::ad_wraith_painB1));
		}
	}
}

// ad/ad_mon_wraith.qc:754
static void ad_wraith_death15_act (Ent)
{
	QCPP_VM ();
	// void() ad_wraith_death15 =[ $death15, ad_wraith_death15]
	game::self ().set (&qfields::max_health, qk::ad_MON_XYGIBVELOCITY);
	qc::ad_monster_ThrowGib ();
	game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	qc::ad_T_RadiusDamage (G->self, G->self, qk::ad_DAMAGE_WRAITH, G->world, qk::ad_IGNORECLASS);
	if (G->ad_ext_dppart != 0.0f)
	{
		bi::particleeffectnum (Str (G->ad_DPP_WRAITHEXPLODE));
		bi::pointparticles (F (OFS_RETURN), E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// Hard coded explosion
		qc::WriteByte (to::everyoneLossy (), TE_TAREXPLOSION);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_REXP3), 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::nextthink, qk::ad_LARGE_TIMER);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	qc::ad_entity_hide (G->self);
}

// ad/ad_mon_wraith.qc:785
void ad_wraith_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_die);
	qc::ad_monster_death_precheck ();
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::wraith_death1_wav, 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	game::self ().set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	qc::ad_wraith_remove_attachment (game::self ());
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
	game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
	game::playFrame (game::Fn (fnum::ad_wraith_death2));
}

// ad/ad_mon_wraith.qc:809
void ad_monster_wraith ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraith);
	const Ent self = game::self ();
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::mdl, qstr::progs_mon_wraith_mdl);
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_wraith_glow_mdl);
	// Forearm
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_wraith1_mdl);
	// Hand/Claw
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_wraith2_mdl);
	// stump?
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_wraith3_mdl);
	bi::precache_model (self->mdl);
	// Glowing halo effect
	bi::precache_model (self->ad_weaponglow);
	// Hitscan blood bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_WTRAIL));
	// ball growing 8 frames
	bi::precache_model (Str (G->ad_MODEL_PROJ_WBALL));
	// ball turned into egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_WEGG));
	// Gibs from Egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_WSHELL));
	// Bone nails (fire/scorpion)
	bi::precache_model (Str (G->ad_MODEL_PROJ_WBONE));
	// Poison nails (spider)
	bi::precache_model (Str (G->ad_MODEL_PROJ_WPOISON));
	bi::precache_model (self->ad_gib1mdl);
	bi::precache_model (self->ad_gib2mdl);
	bi::precache_model (self->ad_gib3mdl);
	self.set (&qfields::ad_idle_sound, qstr::wraith_idle1_wav);
	self.set (&qfields::ad_idle_sound2, qstr::wraith_idle2_wav);
	self.set (&qfields::ad_idle_soundcom, qstr::wraith_idle3_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound2);
	bi::precache_sound (self->ad_idle_soundcom);
	bi::precache_sound (qstr::wraith_death1_wav);
	self.set (&qfields::ad_pain_sound, qstr::wraith_pain1_wav);
	bi::precache_sound (self->ad_pain_sound);
	// HITSCAN bolt
	bi::precache_sound (qstr::wraith_attack1_wav);
	bi::precache_sound (qstr::drole_r_explode_wav);
	// Flames
	bi::precache_model (Str (G->ad_SBURST_FLAME));
	// Nail/Bones
	bi::precache_sound (qstr::wraith_attack2_wav);
	// Minions
	bi::precache_sound (qstr::wraith_attack3_wav);
	// Egg bounce
	bi::precache_sound (qstr::wraith_bounce_wav);
	self.set (&qfields::ad_sight_sound, qstr::wraith_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
	}
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 350.0f);
	}
	// Semi transparent
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	// Can turn really fast
	self.set (&qfields::yaw_speed, 35.0f);
	// Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// Not falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// High pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// Floating around!
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, qk::ad_MONAI_ABOVEDIST);
	}
	// First frame is never used!
	self.set (&qfields::frame, 1.0f);
	self.set (&qfields::ad_deathstring, qstr::was_shattered_by_a_wraith_nl);
	// Half way point
	self.set (&qfields::ad_attack_offset, glm::vec3 (30.0f, 2.0f, 8.0f));
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_WraithCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_wraith_stand1));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_wraith_walk1));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_wraith_run1));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_wraith_magic));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_wraith_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_wraith_die));
	float t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS);
	}
	if (t0 && t1)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_MON_WRAITH_SCORPIONS);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS) != 0.0f)
	{
		if (self->ad_minion_maxcount < 1.0f)
		{
			self.set (&qfields::ad_minion_maxcount, 3.0f);
		}
		// Purple/Blood skin
		self.set (&qfields::ad_exactskin, qk::ad_WRAITH_SKINPURPLE);
		// Must be off for scorpion wraith
		self.set (&qfields::ad_poisonous, 0.0f);
		// Purple cloud
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_PURPLE);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS) != 0.0f)
	{
		// Poison/Green skin
		self.set (&qfields::ad_exactskin, qk::ad_WRAITH_SKINGREEN);
		// Fires Poison needles
		self.set (&qfields::ad_poisonous, 1.0f);
		// Poison cloud
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_GREEN);
		// self.ad_exactskin = ad_WRAITH_SKINBLUE; // Blue/Red skin
	}
	else
	{
		self.set (&qfields::ad_exactskin, 0.0f);
		// Must be off for fire wraith
		self.set (&qfields::ad_poisonous, 0.0f);
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_FIRE);
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MONWRAITH);
	self.set (&qfields::ad_classgroup, qk::ad_CG_SPIDER);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	qc::ad_monster_start ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_wraith[] = {
	// ad/ad_mon_wraith.qc:54
	{fnum::ad_wraith_stand1, 4, fnum::ad_wraith_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_wraith_stand2, 5, fnum::ad_wraith_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_wraith_stand3, 6, fnum::ad_wraith_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_wraith_stand4, 7, fnum::ad_wraith_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_wraith_stand5, 8, fnum::ad_wraith_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_wraith_stand6, 9, fnum::ad_wraith_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_wraith_stand7, 9, fnum::ad_wraith_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9
	{fnum::ad_wraith_stand8, 8, fnum::ad_wraith_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_wraith_stand9, 7, fnum::ad_wraith_stand10, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_wraith_stand10, 6, fnum::ad_wraith_stand11, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_wraith_stand11, 5, fnum::ad_wraith_stand12, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_wraith_stand12, 4, fnum::ad_wraith_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4

	// ad/ad_mon_wraith.qc:68
	{fnum::ad_wraith_walk1, 3, fnum::ad_wraith_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (8.0f); }}, // $stand3
	{fnum::ad_wraith_walk2, 4, fnum::ad_wraith_walk3, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $stand4
	{fnum::ad_wraith_walk3, 5, fnum::ad_wraith_walk4, [] (Ent) { qc::ad_ai_walk (7.0f); }}, // $stand5
	{fnum::ad_wraith_walk4, 6, fnum::ad_wraith_walk5, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $stand6
	{fnum::ad_wraith_walk5, 7, fnum::ad_wraith_walk6, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $stand7
	{fnum::ad_wraith_walk6, 8, fnum::ad_wraith_walk7, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $stand8
	{fnum::ad_wraith_walk7, 9, fnum::ad_wraith_walk8, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $stand9
	{fnum::ad_wraith_walk8, 10, fnum::ad_wraith_walk9, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand10
	{fnum::ad_wraith_walk9, 11, fnum::ad_wraith_walk10, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $stand11
	{fnum::ad_wraith_walk10, 12, fnum::ad_wraith_walk1, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $stand12

	// ad/ad_mon_wraith.qc:80
	{fnum::ad_wraith_run1, 3, fnum::ad_wraith_run2, ad_wraith_run1_act}, // $stand3
	{fnum::ad_wraith_run2, 4, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (7.0f); }}, // $stand4
	{fnum::ad_wraith_run3, 5, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (7.0f); }}, // $stand5
	{fnum::ad_wraith_run4, 6, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $stand6
	{fnum::ad_wraith_run5, 7, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $stand7
	{fnum::ad_wraith_run6, 8, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $stand8
	{fnum::ad_wraith_run7, 9, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $stand9
	{fnum::ad_wraith_run8, 10, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $stand10
	{fnum::ad_wraith_run9, 11, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand11
	{fnum::ad_wraith_run10, 12, fnum::ad_wraith_run3, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand12

	// ad/ad_mon_wraith.qc:454
	{fnum::ad_wraith_debuff1, 13, fnum::ad_wraith_magicA2, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicA1

	// ad/ad_mon_wraith.qc:455
	{fnum::ad_wraith_magicA2, 14, fnum::ad_wraith_magicA3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicA2
	{fnum::ad_wraith_magicA3, 15, fnum::ad_wraith_magicA4, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (30.0f, 32.0f, 8.0f), 0.0f); }}, // $magicA3
	{fnum::ad_wraith_magicA4, 16, fnum::ad_wraith_magicA5, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (14.0f, 46.0f, 20.0f), 1.0f); }}, // $magicA4
	{fnum::ad_wraith_magicA5, 17, fnum::ad_wraith_magicA6, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (-6.0f, 46.0f, 28.0f), 2.0f); }}, // $magicA5
	{fnum::ad_wraith_magicA6, 18, fnum::ad_wraith_magicA7, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (-12.0f, 40.0f, 28.0f), 3.0f); }}, // $magicA6
	{fnum::ad_wraith_magicA7, 19, fnum::ad_wraith_magicA8, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (0.0f, 46.0f, 30.0f), 3.0f); }}, // $magicA7
	{fnum::ad_wraith_magicA8, 20, fnum::ad_wraith_magicA9, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (16.0f, 42.0f, 24.0f), 4.0f); }}, // $magicA8
	{fnum::ad_wraith_magicA9, 21, fnum::ad_wraith_magicA10, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (32.0f, 38.0f, 20.0f), 4.0f); }}, // $magicA9
	{fnum::ad_wraith_magicA10, 22, fnum::ad_wraith_magicA11, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (48.0f, 26.0f, 10.0f), 5.0f); }}, // $magicA10
	{fnum::ad_wraith_magicA11, 23, fnum::ad_wraith_magicA12, [] (Ent self) { qc::ad_wraith_debuff (self, glm::vec3 (52.0f, 14.0f, 6.0f), 5.0f); }}, // $magicA11
	{fnum::ad_wraith_magicA12, 24, fnum::ad_wraith_magicA13, ad_wraith_magicA12_act}, // $magicA12
	{fnum::ad_wraith_magicA13, 25, fnum::ad_wraith_magicA14, [] (Ent self) { qc::ad_wraith_finish_attachment (self); }}, // $magicA13
	{fnum::ad_wraith_magicA14, 26, fnum::ad_wraith_run1}, // $magicA14

	// ad/ad_mon_wraith.qc:542
	{fnum::ad_wraith_nails1, 40, fnum::ad_wraith_magicC2, ad_wraith_nails1_act}, // $magicC1

	// ad/ad_mon_wraith.qc:545
	{fnum::ad_wraith_magicC2, 41, fnum::ad_wraith_magicC3, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicC2
	{fnum::ad_wraith_magicC3, 42, fnum::ad_wraith_magicC4, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (15.0f, 33.0f, 16.0f), 0.0f); }}, // $magicC3
	{fnum::ad_wraith_magicC4, 43, fnum::ad_wraith_magicC5, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (4.0f, 28.0f, 24.0f), 1.0f); }}, // $magicC4
	{fnum::ad_wraith_magicC5, 44, fnum::ad_wraith_magicC6, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (-6.0f, 20.0f, 24.0f), 2.0f); }}, // $magicC5
	{fnum::ad_wraith_magicC6, 45, fnum::ad_wraith_magicC7, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (-10.0f, 16.0f, 20.0f), 3.0f); }}, // $magicC6
	{fnum::ad_wraith_magicC7, 46, fnum::ad_wraith_magicC8, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (6.0f, 16.0f, 14.0f), 4.0f); }}, // $magicC7
	{fnum::ad_wraith_magicC8, 47, fnum::ad_wraith_magicC9, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (14.0f, 16.0f, 10.0f), 5.0f); }}, // $magicC8
	{fnum::ad_wraith_magicC9, 48, fnum::ad_wraith_magicC10, [] (Ent self) { qc::ad_wraith_nailball (self, glm::vec3 (54.0f, 5.0f, 6.0f), 6.0f); }}, // $magicC9
	{fnum::ad_wraith_magicC10, 49, fnum::ad_wraith_magicC11, ad_wraith_magicC10_act}, // $magicC10
	{fnum::ad_wraith_magicC11, 50, fnum::ad_wraith_magicC12, [] (Ent self) { qc::ad_monster_idle_sound (self); }}, // $magicC11
	{fnum::ad_wraith_magicC12, 51, fnum::ad_wraith_magicC13}, // $magicC12
	{fnum::ad_wraith_magicC13, 52, fnum::ad_wraith_magicC14}, // $magicC13
	{fnum::ad_wraith_magicC14, 53, fnum::ad_wraith_magicC15, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicC14
	{fnum::ad_wraith_magicC15, 54, fnum::ad_wraith_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicC15

	// ad/ad_mon_wraith.qc:608
	{fnum::ad_wraith_minion1, 27, fnum::ad_wraith_magicB2, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicB1

	// ad/ad_mon_wraith.qc:609
	{fnum::ad_wraith_magicB2, 28, fnum::ad_wraith_magicB3, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 0.0f); }}, // $magicB2
	{fnum::ad_wraith_magicB3, 29, fnum::ad_wraith_magicB4, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (18.0f, 2.0f, 12.0f), 1.0f); }}, // $magicB3
	{fnum::ad_wraith_magicB4, 30, fnum::ad_wraith_magicB5, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 2.0f); }}, // $magicB4
	{fnum::ad_wraith_magicB5, 31, fnum::ad_wraith_magicB6, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (18.0f, 2.0f, 12.0f), 3.0f); }}, // $magicB5
	{fnum::ad_wraith_magicB6, 32, fnum::ad_wraith_magicB7, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 4.0f); }}, // $magicB6
	{fnum::ad_wraith_magicB7, 33, fnum::ad_wraith_magicB8, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (18.0f, 2.0f, 12.0f), 5.0f); }}, // $magicB7
	{fnum::ad_wraith_magicB8, 34, fnum::ad_wraith_magicB9, [] (Ent self) { qc::ad_Setup_WraithEgg (self, glm::vec3 (20.0f, 2.0f, 12.0f), 6.0f); }}, // $magicB8
	{fnum::ad_wraith_magicB9, 35, fnum::ad_wraith_magicB10, ad_wraith_magicB9_act}, // $magicB9
	{fnum::ad_wraith_magicB10, 36, fnum::ad_wraith_magicB11}, // $magicB10
	{fnum::ad_wraith_magicB11, 37, fnum::ad_wraith_magicB12}, // $magicB11
	{fnum::ad_wraith_magicB12, 38, fnum::ad_wraith_magicB13, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicB12
	{fnum::ad_wraith_magicB13, 39, fnum::ad_wraith_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicB13

	// ad/ad_mon_wraith.qc:691
	{fnum::ad_wraith_painA1, 55, fnum::ad_wraith_painA2}, // $painA1
	{fnum::ad_wraith_painA2, 56, fnum::ad_wraith_painA3}, // $painA2
	{fnum::ad_wraith_painA3, 57, fnum::ad_wraith_painA4}, // $painA3
	{fnum::ad_wraith_painA4, 58, fnum::ad_wraith_painA5}, // $painA4
	{fnum::ad_wraith_painA5, 59, fnum::ad_wraith_painA6}, // $painA5
	{fnum::ad_wraith_painA6, 60, fnum::ad_wraith_run1}, // $painA6

	// ad/ad_mon_wraith.qc:700
	{fnum::ad_wraith_painB1, 61, fnum::ad_wraith_painB2}, // $painB1
	{fnum::ad_wraith_painB2, 62, fnum::ad_wraith_painB3}, // $painB2
	{fnum::ad_wraith_painB3, 63, fnum::ad_wraith_painB4}, // $painB3
	{fnum::ad_wraith_painB4, 64, fnum::ad_wraith_painB5}, // $painB4
	{fnum::ad_wraith_painB5, 65, fnum::ad_wraith_painB6}, // $painB5
	{fnum::ad_wraith_painB6, 66, fnum::ad_wraith_painB7}, // $painB6
	{fnum::ad_wraith_painB7, 67, fnum::ad_wraith_painB8}, // $painB7
	{fnum::ad_wraith_painB8, 68, fnum::ad_wraith_painB9}, // $painB8
	{fnum::ad_wraith_painB9, 69, fnum::ad_wraith_painB10}, // $painB9
	{fnum::ad_wraith_painB10, 70, fnum::ad_wraith_painB11}, // $painB10
	{fnum::ad_wraith_painB11, 71, fnum::ad_wraith_run1}, // $painB11

	// ad/ad_mon_wraith.qc:746
	{fnum::ad_wraith_death2, 73, fnum::ad_wraith_death3}, // $death2
	{fnum::ad_wraith_death3, 74, fnum::ad_wraith_death4}, // $death3
	{fnum::ad_wraith_death4, 75, fnum::ad_wraith_death5}, // $death4
	{fnum::ad_wraith_death5, 76, fnum::ad_wraith_death7}, // $death5
	{fnum::ad_wraith_death7, 78, fnum::ad_wraith_death9}, // $death7
	{fnum::ad_wraith_death9, 80, fnum::ad_wraith_death11}, // $death9
	{fnum::ad_wraith_death11, 82, fnum::ad_wraith_death13}, // $death11
	{fnum::ad_wraith_death13, 84, fnum::ad_wraith_death15}, // $death13
	{fnum::ad_wraith_death15, 86, fnum::ad_wraith_death15, ad_wraith_death15_act}, // $death15
};
// clang-format on
extern const game::FrameTable ad_mon_wraith_frames {frames_ad_mon_wraith, (int)Q_COUNTOF (frames_ad_mon_wraith)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
