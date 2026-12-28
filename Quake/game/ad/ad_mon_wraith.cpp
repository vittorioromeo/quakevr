// ad_mon_wraith.cpp -- the game code of QuakeC's ad/ad_mon_wraith.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0, t1, t2;
	qc::ad_monster_idle_sound (game::self ());
	// if (self.ad_meleeattack < time) {
	if (E (G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random ();
		t1 = t1 + qbi::random ();
		t2 = qbi::random () * 4.0f;
		t0 = t0 + (t1 + t2);
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		game::self ().set (&qfields::lefty, qbi::rint (1.0f - E (G->self)->lefty));
	}
	// ad_ai_run(8);
	qc::ad_ai_run (8.0f);
	// };
}

// ad/ad_mon_wraith.qc:101
void ad_wraith_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_WBALL;
		self->ad_attachment.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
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
		self->ad_attachment2.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		// self.ad_attachment2.mdl = ad_MODEL_PROJ_WBALL;
		self->ad_attachment2.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_WBALL));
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
		self->ad_attachment3.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
		// self.ad_attachment3.mdl = self.ad_weaponglow;
		self->ad_attachment3.set (&qfields::mdl, self->ad_weaponglow);
		// self.ad_attachment3.alpha = 0.5;
		self->ad_attachment3.set (&qfields::alpha, 0.5f);
	}
	// };
}

// ad/ad_mon_wraith.qc:128
void ad_wraith_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
	// if (self.ad_attachment2) {
	if (self->ad_attachment2)
	{
		// setmodel(self.ad_attachment2, "");
		bi::setmodel (self->ad_attachment2, qstr::empty);
		// self.ad_attachment2.state = ad_STATE_OFF;
		self->ad_attachment2.set (&qfields::state, qk::ad_STATE_OFF);
	}
	// if (self.ad_attachment3) {
	if (self->ad_attachment3)
	{
		// setmodel(self.ad_attachment3, "");
		bi::setmodel (self->ad_attachment3, qstr::empty);
		// self.ad_attachment3.state = ad_STATE_OFF;
		self->ad_attachment3.set (&qfields::state, qk::ad_STATE_OFF);
		// self.ad_attachment3.velocity = '0 0 0';
		self->ad_attachment3.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// ad/ad_mon_wraith.qc:146
void ad_wraith_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_remove_attachment);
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

// ad/ad_mon_wraith.qc:166
void ad_debuff_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_debuff_fade);
	// self.alpha = 0.5 - ((time - self.ltime) / 0.5);
	self.set (&qfields::alpha, 0.5f - ((G->time - self->ltime) / 0.5f));
	// if (self.alpha < 0.2) {
	if (self->alpha < 0.200000003f)
	{
		// self.alpha = 0;
		self.set (&qfields::alpha, 0.0f);
		// self.modelindex = 0;  // Make sure no model
		self.set (&qfields::modelindex, 0.0f);
		// self.model = "";   // hide model
		self.set (&qfields::model, qstr::empty);
		// self.think = ad_SUB_Remove;
		self.set (&qfields::think, G->ad_SUB_Remove);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// ad/ad_mon_wraith.qc:184
void ad_wraith_debuff_chunk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_chunk);
	// self.think = ad_debuff_fade;
	self.set (&qfields::think, G->ad_debuff_fade);
	// self.nextthink = time + ad_FADEDEBUFF_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_mon_wraith.qc:194
void ad_wraith_debuff_shrink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_shrink);
	// self.lip = self.frame - 1;
	self.set (&qfields::lip, self->frame - 1.0f);
	// if (self.lip < 0) ad_wraith_debuff_chunk();
	if (self->lip < 0.0f)
	{
		qc::ad_wraith_debuff_chunk (self);
		// };
		return;
	}
	// self.frame = self.lip;
	self.set (&qfields::frame, self->lip);
	// self.think = ad_wraith_debuff_shrink;
	self.set (&qfields::think, G->ad_wraith_debuff_shrink);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_wraith.qc:215
void ad_wraith_fire_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_touch);
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_TEMPSTREAM) return;
	if (E (G->other)->ad_classtype == qk::ad_CT_TEMPSTREAM)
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
	// self.modelindex = 0;  // Make sure no model
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";   // hide model
	self.set (&qfields::model, qstr::empty);
	// self.think = ad_SUB_Remove;
	self.set (&qfields::think, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_wraith.qc:230
void ad_wraith_fire_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_fire_think);
	float t0, t1;
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = self->velocity.z + 10.0f;
	t1 = qbi::random () * 20.0f;
	t0 = t0 + t1;
	QSETF (self, fld::velocity_z, 588346, t0);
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

// ad/ad_mon_wraith.qc:242
void ad_wraith_debuff_explode (glm::vec3 ad_start_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_explode);
	float ad_fire_loop, t2;
	glm::vec3 ad_fire_angles, ad_org, ad_dir;
	// ad_fire_loop = 0;
	ad_fire_loop = 0.0f;
	// ad_fire_angles = '0 0 0';
	ad_fire_angles = glm::vec3 (0.0f, 0.0f, 0.0f);
	// while (ad_fire_loop < 360) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_fire_loop < 360.0f))
			break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (bi::spawn ().ofs ());
		// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
		G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_TEMPSTREAM);
		// ad_newmis.movetype = ad_MOVETYPE_FLY;  // Fly, no gravity
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_FLY);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
		G->ad_newmis.set (&qfields::solid, qk::SOLID_TRIGGER);
		// setmodel(ad_newmis, ad_SBURST_FLAME);
		bi::setmodel (G->ad_newmis, Str (G->ad_SBURST_FLAME));
		// ad_org = ad_start_org;
		ad_org = ad_start_org;
		// ad_org_z = ad_org_z + (ad_crandom() * 24);
		t2 = qc::ad_crandom () * 24.0f;
		ad_org.z = ad_org.z + t2;
		// setorigin(ad_newmis, ad_org);
		bi::setorigin (G->ad_newmis, ad_org);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// ad_fire_angles_y = ad_fire_loop;
		ad_fire_angles.y = ad_fire_loop;
		// makevectors(ad_fire_angles);
		bi::makevectors (ad_fire_angles);
		// ad_dir = ad_vecrand(0,50,ad_FALSE);
		ad_dir = qc::ad_vecrand (0.0f, 50.0f, 0.0f);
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
		if (G->ad_engine == qk::ad_ENG_DPEXT)
		{
			G->ad_newmis.set (&qfields::effects, E (G->ad_newmis)->effects + qk::ad_EF_NOSHADOW);
		}
		// ad_newmis.think = ad_wraith_fire_think;
		G->ad_newmis.set (&qfields::think, G->ad_wraith_fire_think);
		// ad_newmis.touch = ad_wraith_fire_touch;
		G->ad_newmis.set (&qfields::touch, G->ad_wraith_fire_touch);
		// ad_newmis.nextthink = time + 0.1;
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
		// ad_fire_loop = ad_fire_loop + rint(random()*15);
		ad_fire_loop = ad_fire_loop + qbi::rint (qbi::random () * 15.0f);
	}
	// }
	// };
}

// ad/ad_mon_wraith.qc:282
void ad_wraith_debuff_trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff_trail);
	float ad_tdist, ad_tloop, ad_tcount, ad_tpc, t0;
	int ad_tent;
	glm::vec3 ad_org, ad_orgofs, ad_dir, ad_tvec, ad_tang, v0;
	// makevectors (self.angles);
	bi::makevectors (E (G->self)->angles);
	// ad_orgofs = '52 4 6';
	ad_orgofs = glm::vec3 (52.0f, 4.0f, 6.0f);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E (G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_orgofs);
	// ad_tvec = ad_SUB_orgEnemyTarget() - ad_org;
	ad_tvec = qc::ad_SUB_orgEnemyTarget (game::self ()) - ad_org;
	// ad_dir = normalize(ad_tvec);
	ad_dir = qbi::normalize (ad_tvec);
	// ad_tang = vectoangles(ad_dir);
	ad_tang = bi::vectoangles (ad_dir);
	// ad_tpc = pointcontents(ad_org);
	ad_tpc = bi::pointcontents (ad_org);
	// if (ad_tpc == ad_CONTENT_SOLID || ad_tpc == ad_CONTENT_SKY) return;
	if ((ad_tpc == qk::CONTENT_SOLID) || (ad_tpc == qk::CONTENT_SKY))
	{
		return;
	}
	// ad_tpc = pointcontents(ad_org+(ad_dir*16));
	ad_tpc = bi::pointcontents (ad_org + (ad_dir * 16.0f));
	// if (ad_tpc == ad_CONTENT_SOLID || ad_tpc == ad_CONTENT_SKY) return;
	if ((ad_tpc == qk::CONTENT_SOLID) || (ad_tpc == qk::CONTENT_SKY))
	{
		return;
	}
	// traceline(ad_org, ad_SUB_orgEnemyTarget(), ad_FALSE, self);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (game::self ()));
	bi::traceline (ad_org, QV (OFS_RETURN), 0.0f, G->self);
	// ad_tdist = trace_fraction * vlen(ad_tvec);
	ad_tdist = G->trace_fraction * qbi::vlen (ad_tvec);
	// if (ad_tdist < 32) return;
	if (ad_tdist < 32.0f)
	{
		return;
	}
	// ad_tloop = ad_tdist / 32;
	ad_tloop = ad_tdist / 32.0f;
	// ad_tcount = 0;
	ad_tcount = 0.0f;
	// if (trace_ent.flags & ad_FL_CLIENT) {
	if ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// self.owner = self; // Fix for T_damage inside ApplyFireDmg
		game::self ().set (&qfields::owner, G->self);
		// ad_ApplyFireDmg(ad_SUB_entEnemyTarget(), ad_DAMAGE_PYROWRAITH, ad_DAMAGE_PYROWRAITH);
		F (OFS_PARM0) = qc::ad_SUB_entEnemyTarget (game::self ()).bits ();
		F (OFS_PARM1) = qk::ad_DAMAGE_PYROWRAITH;
		F (OFS_PARM2) = qk::ad_DAMAGE_PYROWRAITH;
		QCPP_CALL (588491, 3, qct::ad_ApplyFireDmg);
		// else if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE))
	}
	else
	{
		t0 = qc::ad_ai_foundbreakable (G->self, G->trace_ent, 0.0f) != 0.0f;
		if (QI (t0))
		{
			// ad_T_Damage (trace_ent, self, self, 100, ad_DAMARMOR);
			qc::ad_T_Damage (G->trace_ent, G->self, G->self, 100.0f, qk::ad_DAMARMOR);
		}
		// while(ad_tcount < ad_tloop) {
	}
	for (;;)
	{
		frame.loop ();
		if (!(ad_tcount < ad_tloop))
			break;
		// ad_tvec = ad_org + (ad_dir* (16 + ad_tcount*32) );
		ad_tvec = ad_org + (ad_dir * (16.0f + (ad_tcount * 32.0f)));
		// ad_tent = spawn();
		ad_tent = bi::spawn ().ofs ();
		// ad_tent.owner = self;
		Ent (ad_tent).set (&qfields::owner, G->self);
		// ad_tent.ad_classtype = ad_CT_PROJ_WBOLT;
		Ent (ad_tent).set (&qfields::ad_classtype, qk::ad_CT_PROJ_WBOLT);
		// setsize (ad_tent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (Ent (ad_tent), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// ad_tent.movetype = ad_MOVETYPE_FLYMISSILE; // Needs to float up
		Ent (ad_tent).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
		// ad_tent.solid = ad_SOLID_NOT;
		Ent (ad_tent).set (&qfields::solid, 0.0f);
		// setmodel(ad_tent, ad_MODEL_PROJ_WTRAIL);
		bi::setmodel (Ent (ad_tent), Str (G->ad_MODEL_PROJ_WTRAIL));
		// setorigin(ad_tent, ad_tvec);
		bi::setorigin (Ent (ad_tent), ad_tvec);
		// ad_tent.velocity = -v_up*5; // Slowly drift up to create trail particles
		Ent (ad_tent).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
		// ad_tent.angles = ad_tang;   // Rotate segment into place
		Ent (ad_tent).set (&qfields::angles, ad_tang);
		// ad_tent.frame = 2;    // Fast rotate animation group
		Ent (ad_tent).set (&qfields::frame, 2.0f);
		// ad_tent.skin = 3;    // Flame yellow/red
		Ent (ad_tent).set (&qfields::skin, 3.0f);
		// ad_tcount = ad_tcount + 1;  // Next segment
		ad_tcount = ad_tcount + 1.0f;
		// ad_tent.think = ad_wraith_debuff_chunk;
		Ent (ad_tent).set (&qfields::think, G->ad_wraith_debuff_chunk);
		// ad_tent.nextthink = time + (ad_tcount *0.05);
		Ent (ad_tent).set (&qfields::nextthink, G->time + (ad_tcount * 0.0500000007f));
	}
	// }
	// self.ad_finaldest = ad_tvec+(ad_dir *16);
	game::self ().set (&qfields::ad_finaldest, ad_tvec + (ad_dir * 16.0f));
	// ad_tent = spawn();
	ad_tent = bi::spawn ().ofs ();
	// ad_tent.owner = self;
	Ent (ad_tent).set (&qfields::owner, G->self);
	// ad_tent.ad_classtype = ad_CT_PROJ_WBOLT;
	Ent (ad_tent).set (&qfields::ad_classtype, qk::ad_CT_PROJ_WBOLT);
	// setsize (ad_tent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (Ent (ad_tent), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// ad_tent.movetype = ad_MOVETYPE_FLYMISSILE;// Needs to float upward
	Ent (ad_tent).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// ad_tent.solid = ad_SOLID_NOT;
	Ent (ad_tent).set (&qfields::solid, 0.0f);
	// setmodel(ad_tent, ad_MODEL_PROJ_WBALL); // Initial ball
	bi::setmodel (Ent (ad_tent), Str (G->ad_MODEL_PROJ_WBALL));
	// setorigin(ad_tent, self.ad_finaldest); // Move ball to end of final segment
	bi::setorigin (Ent (ad_tent), E (G->self)->ad_finaldest);
	// ad_tent.velocity = -v_up*5;   // Slowly drift upwards
	Ent (ad_tent).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_up) * 5.0f);
	// ad_tent.avelocity = '100 100 100';  // Slight rotation on all axis
	Ent (ad_tent).set (&qfields::avelocity, glm::vec3 (100.0f, 100.0f, 100.0f));
	// ad_tent.frame = 6;      // Start really large
	Ent (ad_tent).set (&qfields::frame, 6.0f);
	// ad_tent.skin = ad_BALL_DEBUFF_COL2;
	Ent (ad_tent).set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_tent.think = ad_wraith_debuff_shrink; // Animate manually
	Ent (ad_tent).set (&qfields::think, G->ad_wraith_debuff_shrink);
	// ad_tent.nextthink = time + 0.1;
	Ent (ad_tent).set (&qfields::nextthink, G->time + 0.100000001f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION); // hard coded explosion
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.x);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.y);
	// WriteCoord (ad_MSG_BROADCAST, self.ad_finaldest_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->ad_finaldest.z);
	// sound(ad_tent, ad_CHAN_WEAPON, "drole/r_explode.wav", 1, ad_ATTN_NORM);
	qc::sound (Ent (ad_tent), qk::CHAN_WEAPON, qstr::drole_r_explode_wav, 1.0f, qk::ATTN_NORM);
	// ad_wraith_debuff_explode(self.ad_finaldest);
	qc::ad_wraith_debuff_explode (E (G->self)->ad_finaldest);
	// };
}

// ad/ad_mon_wraith.qc:388
void ad_wraith_debuffball (Ent self, Ent ad_handent, glm::vec3 ad_orgofs, glm::vec3 ad_orgside, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuffball);
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// ad_handent.state = ad_STATE_ON;
		ad_handent.set (&qfields::state, qk::ad_STATE_ON);
		// setorigin(ad_handent, self.origin);
		bi::setorigin (ad_handent, self->origin);
		// setmodel(ad_handent, ad_handent.mdl);
		bi::setmodel (ad_handent, E (ad_handent)->mdl);
		// setsize (ad_handent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (ad_handent, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// ad_handent.movetype = ad_MOVETYPE_NONE;
		ad_handent.set (&qfields::movetype, 0.0f);
		// ad_handent.solid = ad_SOLID_NOT;
		ad_handent.set (&qfields::solid, 0.0f);
		// ad_handent.skin = ad_BALL_DEBUFF_COL1;
		ad_handent.set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// ad_org = self.origin + v_forward*ad_orgofs_x + ad_orgside*ad_orgofs_y + v_up*ad_orgofs_z;
	v0 = self->origin + (G->v_forward * ad_orgofs.x);
	v0 = v0 + (ad_orgside * ad_orgofs.y);
	ad_org = v0 + (G->v_up * ad_orgofs.z);
	// setorigin(ad_handent, ad_org);
	bi::setorigin (ad_handent, ad_org);
	// ad_handent.angles_y = rint(random()*359);
	F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
	QSETF (ad_handent, fld::angles_y, 588645, F (OFS_RETURN));
	// ad_handent.frame = ad_dbframe;
	ad_handent.set (&qfields::frame, ad_dbframe);
	// };
}

// ad/ad_mon_wraith.qc:411
void ad_wraith_debuff (Ent self, glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_debuff);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// self.ad_pain_finished = time + 1.1;
		self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack1.wav", 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wraith_attack1_wav, 1.0f, qk::ATTN_NORM);
		// setorigin(self.ad_attachment3, self.origin);
		bi::setorigin (self->ad_attachment3, self->origin);
		// setmodel(self.ad_attachment3, self.ad_attachment3.mdl);
		bi::setmodel (self->ad_attachment3, E (self->ad_attachment3)->mdl);
		// setsize (self.ad_attachment3, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment3, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// self.ad_attachment3.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment3.set (&qfields::movetype, 0.0f);
		// self.ad_attachment3.solid = ad_SOLID_NOT;
		self->ad_attachment3.set (&qfields::solid, 0.0f);
	}
	// self.skin = self.ad_exactskin + 1;
	self.set (&qfields::skin, self->ad_exactskin + 1.0f);
	// self.alpha = ad_WRAITH_ALPHAFIRE;
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHAFIRE);
	// ad_particle_explode(self.origin, 20, 2, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode (self, self->origin, 20.0f, 2.0f, self->ad_part_style, qk::ad_PARTICLE_BURST_UPWARD);
	// self.ad_attachment3.angles = self.angles;
	self->ad_attachment3.set (&qfields::angles, self->angles);
	// self.ad_attachment3.frame = self.frame;
	self->ad_attachment3.set (&qfields::frame, self->frame);
	// self.ad_attachment3.velocity = self.velocity;
	self->ad_attachment3.set (&qfields::velocity, self->velocity);
	// self.ad_attachment3.alpha = 0.1 + random()*0.5;
	t0 = self->ad_attachment3.bits ();
	t1 = QI (qbi::random () * 0.5f);
	Ent (QI (t0)).set (&qfields::alpha, 0.100000001f + QF (t1));
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_wraith_debuffball(self.ad_attachment, ad_orgofs, v_right, ad_dbframe);
	qc::ad_wraith_debuffball (self, self->ad_attachment, ad_orgofs, G->v_right, ad_dbframe);
	// ad_wraith_debuffball(self.ad_attachment2, ad_orgofs, -v_right, ad_dbframe);
	qc::ad_wraith_debuffball (self, self->ad_attachment2, ad_orgofs, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_right, ad_dbframe);
	// };
}

// ad/ad_mon_wraith.qc:465
static void ad_wraith_magicA12_act (Ent)
{
	QCPP_VM ();
	// void() ad_wraith_magicA12 =[ $magicA12, ad_wraith_magicA13 ] {
	// ad_wraith_debuff('52 4 6',6);
	qc::ad_wraith_debuff (game::self (), glm::vec3 (52.0f, 4.0f, 6.0f), 6.0f);
	// ad_wraith_debuff_trail();
	qc::ad_wraith_debuff_trail ();
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	game::self ().set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	// };
}

// ad/ad_mon_wraith.qc:481
void ad_wraith_nailball (Ent self, glm::vec3 ad_orgofs, float ad_nbframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_nailball);
	float t0;
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_nbframe == 0) {
	if (ad_nbframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// if (self.spawnflags & ad_MON_WRAITH_SPIDERS) self.ad_attachment.skin = ad_BALL_NAIL_COL2;
		if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS) != 0.0f)
		{
			self->ad_attachment.set (&qfields::skin, qk::ad_BALL_NAIL_COL2);
			// else self.ad_attachment.skin = ad_BALL_NAIL_COL1;
		}
		else
		{
			self->ad_attachment.set (&qfields::skin, 0.0f);
			// self.ad_pain_finished = time + 1;
		}
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack2.wav", 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wraith_attack2_wav, 1.0f, qk::ATTN_NORM);
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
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
	QSETF (QI (t0), fld::angles_y, 588854, F (OFS_RETURN));
	// self.ad_attachment.frame = ad_nbframe;
	self->ad_attachment.set (&qfields::frame, ad_nbframe);
	// };
}

// ad/ad_mon_wraith.qc:514
void ad_wraith_firenails (Ent self, glm::vec3 ad_boneofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_firenails);
	float t0;
	int t1;
	glm::vec3 ad_org, ad_dir, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ad_attack_speed = ad_SPEED_WRAITHBONE + (ad_skill * ad_SPEED_WBONESKILL);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_WRAITHBONE + (G->ad_skill * qk::ad_SPEED_WBONESKILL));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_boneofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_boneofs);
	// ad_dir = ad_SUB_orgEnemyTarget() + v_right*(ad_BONEOFFSET*3);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) + (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, t0 + QF (t1));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_right*(ad_BONEOFFSET*3);
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) - (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, t0 + QF (t1));
	// ad_dir = ad_SUB_orgEnemyTarget() + v_up*ad_BONEOFFSET;
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) + (G->v_up * qk::ad_BONEOFFSET);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, t0 + QF (t1));
	// ad_dir = ad_SUB_orgEnemyTarget() - v_up*ad_BONEOFFSET;
	QSETV (OFS_RETURN, qc::ad_SUB_orgEnemyTarget (self));
	ad_dir = QV (OFS_RETURN) - (G->v_up * qk::ad_BONEOFFSET);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_WBONE, self.ad_attack_speed+random()*25);
	t0 = self->ad_attack_speed;
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, qk::ad_CT_PROJ_WBONE, t0 + QF (t1));
	// };
}

// ad/ad_mon_wraith.qc:542
static void ad_wraith_nails1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_wraith_nails1 =[ $magicC1, ad_wraith_magicC2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// ad_SUB_AttackFinished(1 + random()); // Fire more frequent
	QCPP_BUILTIN (588937, 0, 7); // random
	qc::ad_SUB_AttackFinished (self, 1.0f + F (OFS_RETURN));
	// };
}

// ad/ad_mon_wraith.qc:553
static void ad_wraith_magicC10_act (Ent self)
{
	// void() ad_wraith_magicC10 =[ $magicC10, ad_wraith_magicC11 ] {
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment (self);
	// ad_wraith_firenails('60 4 14');
	qc::ad_wraith_firenails (self, glm::vec3 (60.0f, 4.0f, 14.0f));
	// };
}

// ad/ad_mon_wraith.qc:570
void ad_Setup_WraithEgg (Ent self, glm::vec3 ad_eggofs, float ad_eggframe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_WraithEgg);
	glm::vec3 ad_org, v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (ad_eggframe == 0) {
	if (ad_eggframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
		// setorigin(self.ad_attachment, self.origin);
		bi::setorigin (self->ad_attachment, self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		bi::setmodel (self->ad_attachment, E (self->ad_attachment)->mdl);
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (self->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment.set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		self->ad_attachment.set (&qfields::solid, 0.0f);
		// self.ad_attachment.skin = ad_BALL_SPIDER_COL1;
		self->ad_attachment.set (&qfields::skin, qk::ad_BALL_SPIDER_COL1);
		// self.ad_pain_finished = time + 1;
		self.set (&qfields::ad_pain_finished, G->time + 1.0f);
		// sound (self, ad_CHAN_WEAPON, "wraith/attack3.wav", 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_WEAPON, qstr::wraith_attack3_wav, 1.0f, qk::ATTN_NORM);
		// self.skin = self.ad_exactskin + 1;
		self.set (&qfields::skin, self->ad_exactskin + 1.0f);
		// self.alpha = ad_WRAITH_ALPHAFIRE;
		self.set (&qfields::alpha, qk::ad_WRAITH_ALPHAFIRE);
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_eggofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_eggofs);
	// setorigin(self.ad_attachment, ad_org);
	bi::setorigin (self->ad_attachment, ad_org);
	// self.ad_attachment.angles = self.angles;
	self->ad_attachment.set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_eggframe;
	self->ad_attachment.set (&qfields::frame, ad_eggframe);
	// };
}

// ad/ad_mon_wraith.qc:616
static void ad_wraith_magicB9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_wraith_magicB9 =[ $magicB9, ad_wraith_magicB10 ] {
	// self.skin = self.ad_exactskin; // Not glowing anymore
	self.set (&qfields::skin, self->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA; // Fade out
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment (self);
	// ad_Create_Egg('20 2 12');
	qc::ad_Create_Egg (self, glm::vec3 (20.0f, 2.0f, 12.0f));
	// ad_particle_explode(self.origin, 30, 2, self.ad_part_style, ad_PARTICLE_BURST_UPWARD);
	qc::ad_particle_explode (self, self->origin, 30.0f, 2.0f, self->ad_part_style, qk::ad_PARTICLE_BURST_UPWARD);
	// };
}

// ad/ad_mon_wraith.qc:632
void ad_wraith_magic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_magic);
	float t0, t1;
	int ad_truetarg, ad_miniondef;
	// ad_wraith_create_attachment();
	qc::ad_wraith_create_attachment (self);
	// ad_truetarg = ad_SUB_entEnemyTarget();
	ad_truetarg = qc::ad_SUB_entEnemyTarget (self).ofs ();
	// if (self.spawnflags & ad_MON_WRAITH_SPIDERS && !self.ad_minion_active) {
	t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !self->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_wraithminion");
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_wraithminion).ofs ();
		// if (ad_miniondef.ad_classtype == ad_CT_CACHESPIDER) ad_setup_minionsupport();
		if (E (ad_miniondef)->ad_classtype == qk::ad_CT_CACHESPIDER)
		{
			qc::ad_setup_minionsupport (self);
			// else {
			// dprint("\b[WRAITH]\b Cannot find spider template!\n");
		}
		else
		{
			bi::dprint (qstr::cannot_find_spider_template_nl);
			// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SPIDERS;
			self.set (&qfields::spawnflags, self->spawnflags - qk::ad_MON_WRAITH_SPIDERS);
			// self.ad_poisonous = ad_FALSE;
			self.set (&qfields::ad_poisonous, 0.0f);
			// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS && !self.ad_minion_active) {
		}
	}
	t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !self->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_wraithminion2");
		ad_miniondef = bi::find (G->world, fld::classname, qstr::monster_wraithminion2).ofs ();
		// if (ad_miniondef.ad_classtype == ad_CT_CACHESCORPION) ad_setup_minionsupport();
		if (E (ad_miniondef)->ad_classtype == qk::ad_CT_CACHESCORPION)
		{
			qc::ad_setup_minionsupport (self);
			// else {
			// dprint("\b[WRAITH]\b Cannot find scorpion template!\n");
		}
		else
		{
			bi::dprint (qstr::cannot_find_scorpion_template_nl);
			// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SCORPIONS;
			t1 = QF (QCPP_ADDRESS (self, fld::spawnflags, 589174));
			QCPP_STOREP (QI (t1), QI (self->spawnflags - qk::ad_MON_WRAITH_SCORPIONS));
			// if (ad_truetarg.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E (ad_truetarg)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// if (self.spawnflags & (ad_MON_WRAITH_SPIDERS | ad_MON_WRAITH_SCORPIONS)) {
		if ((float)((int)self->spawnflags & (int)6.0f) != 0.0f)
		{
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
			self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, self->enemy, 1.0f));
			// if (self.ad_minion_baseattack > 0 && self.ad_enemydist < ad_MON_RANGE_MELEE) ad_wraith_nails1();
			t0 = self->ad_minion_baseattack > 0.0f;
			if (QI (t0))
			{
				t1 = self->ad_enemydist < qk::ad_MON_RANGE_MELEE;
			}
			if (t0 && t1)
			{
				game::playFrame (G->ad_wraith_nails1, self);
				// else {
				// if (ad_query_minionactive(self) == ad_TRUE) ad_wraith_minion1();
			}
			else
			{
				F (OFS_RETURN) = qc::ad_query_minionactive (self);
				if (F (OFS_RETURN) == 1.0f)
				{
					game::playFrame (G->ad_wraith_minion1, self);
					// else ad_wraith_nails1();
				}
				else
				{
					game::playFrame (G->ad_wraith_nails1, self);
					// else if (self.ad_attack_speed < time) ad_wraith_debuff1();
				}
			}
		}
		else if (self->ad_attack_speed < G->time)
		{
			game::playFrame (G->ad_wraith_debuff1, self);
			// else if (ad_truetarg.ad_burning) ad_wraith_nails1();
		}
		else if (E (ad_truetarg)->ad_burning != 0.0f)
		{
			game::playFrame (G->ad_wraith_nails1, self);
			// else {
			// if (random() < 0.7) ad_wraith_debuff1();
		}
		else
		{
			t0 = qbi::random () < 0.699999988f;
			if (QI (t0))
			{
				game::playFrame (G->ad_wraith_debuff1, self);
				// else ad_wraith_nails1();
			}
			else
			{
				game::playFrame (G->ad_wraith_nails1, self);
				// self.ad_attack_speed = ad_LARGE_TIMER;
			}
		}
		self.set (&qfields::ad_attack_speed, qk::ad_LARGE_TIMER);
		// };
		return;
	}
	// else ad_wraith_nails1();
	game::playFrame (G->ad_wraith_nails1, self);
	// };
}

// ad/ad_mon_wraith.qc:714
void ad_wraith_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// self.skin = self.ad_exactskin;
	self.set (&qfields::skin, self->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	// ad_wraith_finish_attachment();
	qc::ad_wraith_finish_attachment (self);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// if (random() < 0.85) ad_wraith_painA1 ();
			t0 = qbi::random () < 0.850000024f;
			if (QI (t0))
			{
				game::playFrame (G->ad_wraith_painA1);
				// else {
				return;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_wraith_painB1 ();
			game::playFrame (G->ad_wraith_painB1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_wraith_painB1 ();
			game::playFrame (G->ad_wraith_painB1);
		}
		// };
	}
}

// ad/ad_mon_wraith.qc:754
static void ad_wraith_death15_act (Ent)
{
	QCPP_VM ();
	// void() ad_wraith_death15 =[ $death15, ad_wraith_death15]
	// self.max_health = ad_MON_XYGIBVELOCITY;
	game::self ().set (&qfields::max_health, qk::ad_MON_XYGIBVELOCITY);
	// ad_monster_ThrowGib();
	qc::ad_monster_ThrowGib ();
	// self.origin = self.origin + '0 0 24';
	game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// ad_T_RadiusDamage (self, self, ad_DAMAGE_WRAITH, world, ad_IGNORECLASS);
	qc::ad_T_RadiusDamage (G->self, G->self, qk::ad_DAMAGE_WRAITH, G->world, qk::ad_IGNORECLASS);
	// if (ad_ext_dppart)
	if (G->ad_ext_dppart != 0.0f)
	{
		// pointparticles(particleeffectnum(ad_DPP_WRAITHEXPLODE), self.origin, '0 0 0', 1);
		bi::particleeffectnum (Str (G->ad_DPP_WRAITHEXPLODE));
		bi::pointparticles (F (OFS_RETURN), E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		// else {
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_TAREXPLOSION); // Hard coded explosion
		qc::WriteByte (to::everyoneLossy (), TE_TAREXPLOSION);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// sound(self, ad_CHAN_WEAPON, ad_SOUND_REXP3, 1, ad_ATTN_NORM);
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (G->ad_SOUND_REXP3), 1.0f, qk::ATTN_NORM);
	// self.nextthink = ad_LARGE_TIMER;
	game::self ().set (&qfields::nextthink, qk::ad_LARGE_TIMER);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// ad_entity_hide(self);
	qc::ad_entity_hide (G->self);
	// };
}

// ad/ad_mon_wraith.qc:785
void ad_wraith_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_wraith_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// sound (self, ad_CHAN_VOICE, "wraith/death1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::wraith_death1_wav, 1.0f, qk::ATTN_NORM);
	// self.skin = self.ad_exactskin;
	game::self ().set (&qfields::skin, E (G->self)->ad_exactskin);
	// self.alpha = ad_WRAITH_ALPHA;
	game::self ().set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	// ad_wraith_remove_attachment();
	qc::ad_wraith_remove_attachment (game::self ());
	// self.flags = self.flags | ad_FL_FLY;
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
	// self.movetype = ad_MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
	// ad_wraith_death2();
	game::playFrame (G->ad_wraith_death2);
	// };
}

// ad/ad_mon_wraith.qc:809
void ad_monster_wraith ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraith);
	const Ent self = game::self ();
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// self.mdl = "progs/mon_wraith.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_wraith_mdl);
	// self.ad_weaponglow = "progs/mon_wraith_glow.mdl";
	self.set (&qfields::ad_weaponglow, qstr::progs_mon_wraith_glow_mdl);
	// self.ad_gib1mdl = "progs/gib_wraith1.mdl"; // Forearm
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_wraith1_mdl);
	// self.ad_gib2mdl = "progs/gib_wraith2.mdl"; // Hand/Claw
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_wraith2_mdl);
	// self.ad_gib3mdl = "progs/gib_wraith3.mdl"; // stump?
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_wraith3_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_weaponglow);  // Glowing halo effect
	bi::precache_model (self->ad_weaponglow);
	// precache_model (ad_MODEL_PROJ_WTRAIL);  // Hitscan blood bolt
	bi::precache_model (Str (G->ad_MODEL_PROJ_WTRAIL));
	// precache_model (ad_MODEL_PROJ_WBALL);  // ball growing 8 frames
	bi::precache_model (Str (G->ad_MODEL_PROJ_WBALL));
	// precache_model (ad_MODEL_PROJ_WEGG);  // ball turned into egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_WEGG));
	// precache_model (ad_MODEL_PROJ_WSHELL);  // Gibs from Egg
	bi::precache_model (Str (G->ad_MODEL_PROJ_WSHELL));
	// precache_model (ad_MODEL_PROJ_WBONE);  // Bone nails (fire/scorpion)
	bi::precache_model (Str (G->ad_MODEL_PROJ_WBONE));
	// precache_model (ad_MODEL_PROJ_WPOISON); // Poison nails (spider)
	bi::precache_model (Str (G->ad_MODEL_PROJ_WPOISON));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_idle_sound = "wraith/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::wraith_idle1_wav);
	// self.ad_idle_sound2 = "wraith/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::wraith_idle2_wav);
	// self.ad_idle_soundcom = "wraith/idle3.wav";
	self.set (&qfields::ad_idle_soundcom, qstr::wraith_idle3_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_idle_soundcom);
	bi::precache_sound (self->ad_idle_soundcom);
	// precache_sound ("wraith/death1.wav");
	bi::precache_sound (qstr::wraith_death1_wav);
	// self.ad_pain_sound = "wraith/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::wraith_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound ("wraith/attack1.wav"); // HITSCAN bolt
	bi::precache_sound (qstr::wraith_attack1_wav);
	// precache_sound ("drole/r_explode.wav");
	bi::precache_sound (qstr::drole_r_explode_wav);
	// precache_model (ad_SBURST_FLAME);   // Flames
	bi::precache_model (Str (G->ad_SBURST_FLAME));
	// precache_sound ("wraith/attack2.wav"); // Nail/Bones
	bi::precache_sound (qstr::wraith_attack2_wav);
	// precache_sound ("wraith/attack3.wav"); // Minions
	bi::precache_sound (qstr::wraith_attack3_wav);
	// precache_sound ("wraith/bounce.wav"); // Egg bounce
	bi::precache_sound (qstr::wraith_bounce_wav);
	// self.ad_sight_sound = "wraith/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::wraith_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
	}
	// if (self.health < 1) self.health = 350;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 350.0f);
	}
	// self.alpha = ad_WRAITH_ALPHA;   // Semi transparent
	self.set (&qfields::alpha, qk::ad_WRAITH_ALPHA);
	// self.yaw_speed = 35;    // Can turn really fast
	self.set (&qfields::yaw_speed, 35.0f);
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	self.set (&qfields::ad_gibhealth, qk::ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;    // Not falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 70;    // High pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, 1.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Floating around!
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, qk::ad_MONAI_ABOVEDIST);
	}
	// self.frame = 1;      // First frame is never used!
	self.set (&qfields::frame, 1.0f);
	// self.ad_deathstring = " was shattered by a Wraith\n";
	self.set (&qfields::ad_deathstring, qstr::was_shattered_by_a_wraith_nl);
	// self.ad_attack_offset = '30 2 8';  // Half way point
	self.set (&qfields::ad_attack_offset, glm::vec3 (30.0f, 2.0f, 8.0f));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_WraithCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_WraithCheckAttack);
	// self.ad_th_stand = ad_wraith_stand1;
	self.set (&qfields::ad_th_stand, G->ad_wraith_stand1);
	// self.ad_th_walk = ad_wraith_walk1;
	self.set (&qfields::ad_th_walk, G->ad_wraith_walk1);
	// self.ad_th_run = ad_wraith_run1;
	self.set (&qfields::ad_th_run, G->ad_wraith_run1);
	// self.ad_th_missile = ad_wraith_magic;
	self.set (&qfields::ad_th_missile, G->ad_wraith_magic);
	// self.ad_th_pain = ad_wraith_pain;
	self.set (&qfields::ad_th_pain, G->ad_wraith_pain);
	// self.ad_th_die = ad_wraith_die;
	self.set (&qfields::ad_th_die, G->ad_wraith_die);
	// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS && self.spawnflags & ad_MON_WRAITH_SPIDERS)
	t0 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS);
	}
	if (t0 && t1)
	{
		// self.spawnflags = self.spawnflags - ad_MON_WRAITH_SCORPIONS;
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_MON_WRAITH_SCORPIONS);
	}
	// if (self.spawnflags & ad_MON_WRAITH_SCORPIONS) {
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SCORPIONS) != 0.0f)
	{
		// if (self.ad_minion_maxcount < 1) self.ad_minion_maxcount = 3;
		if (self->ad_minion_maxcount < 1.0f)
		{
			self.set (&qfields::ad_minion_maxcount, 3.0f);
		}
		// self.ad_exactskin = ad_WRAITH_SKINPURPLE;   // Purple/Blood skin
		self.set (&qfields::ad_exactskin, qk::ad_WRAITH_SKINPURPLE);
		// self.ad_poisonous = ad_FALSE;      // Must be off for scorpion wraith
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_part_style = ad_PARTICLE_BURST_PURPLE; // Purple cloud
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_PURPLE);
		// else if (self.spawnflags & ad_MON_WRAITH_SPIDERS) {
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MON_WRAITH_SPIDERS) != 0.0f)
	{
		// self.ad_exactskin = ad_WRAITH_SKINGREEN;   // Poison/Green skin
		self.set (&qfields::ad_exactskin, qk::ad_WRAITH_SKINGREEN);
		// self.ad_poisonous = ad_TRUE;      // Fires Poison needles
		self.set (&qfields::ad_poisonous, 1.0f);
		// self.ad_part_style = ad_PARTICLE_BURST_GREEN;  // Poison cloud
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_GREEN);
		// else {
		// self.ad_exactskin = ad_WRAITH_SKINBLUE; // Blue/Red skin
	}
	else
	{
		self.set (&qfields::ad_exactskin, 0.0f);
		// self.ad_poisonous = ad_FALSE;    // Must be off for fire wraith
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_part_style = ad_PARTICLE_BURST_FIRE;
		self.set (&qfields::ad_part_style, qk::ad_PARTICLE_BURST_FIRE);
		// self.ad_classtype = ad_CT_MONWRAITH;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MONWRAITH);
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, qk::ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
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
namespace qct
{
void ad_wraith_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_debuff_fade ()
{
	float* const qg = qcvm->globals;
	qc::ad_debuff_fade (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_debuff_chunk ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_chunk (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_debuff_shrink ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_shrink (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_fire_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_fire_touch (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_fire_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_fire_think (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_debuff_explode ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_explode (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_wraith_debuff_trail ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff_trail ();
	QCPP_DONEG ();
}
void ad_wraith_debuffball ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuffball (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void ad_wraith_debuff ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_debuff (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_wraith_nailball ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_nailball (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_wraith_firenails ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_firenails (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_Setup_WraithEgg ()
{
	float* const qg = qcvm->globals;
	qc::ad_Setup_WraithEgg (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_wraith_magic ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_magic (game::self ());
	QCPP_DONEG ();
}
void ad_wraith_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_wraith_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_wraith_die ();
	QCPP_DONEG ();
}
void ad_monster_wraith ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_wraith ();
	QCPP_DONEG ();
}
} // namespace qct
