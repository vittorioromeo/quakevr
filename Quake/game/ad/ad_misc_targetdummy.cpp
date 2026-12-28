// ad_misc_targetdummy.cpp -- the game code of QuakeC's ad/ad_misc_targetdummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_misc_targetdummy.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int pos1 = 530;
constexpr int count = 527;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_misc_targetdummy_trigger = 11358;
constexpr int ad_misc_targetdummy_stand = 11359;
constexpr int ad_misc_targetdummy_pain = 11360;
constexpr int ad_misc_targetdummy = 11361;
constexpr int ad_misc_targetnumber_dispno = 11362;
constexpr int ad_misc_targetnumber_use = 11363;
constexpr int ad_misc_targetnumber_spawn = 11364;
constexpr int ad_misc_targetnumber = 11365;
constexpr int ad_SUB_Remove = 9731;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm demon_dpain1_wav {55575}; // "demon/dpain1.wav"
constexpr game::StrImm dist {68571}; // ") Dist ("
constexpr game::StrImm dmg {68572}; // ") Dmg ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grenade_launcher {54110}; // "Grenade Launcher"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm lightning_gun {68570}; // "Lightning Gun"
constexpr game::StrImm lightning_upgrade {68569}; // "Lightning Upgrade"
constexpr game::StrImm nail_gun {68567}; // "Nail Gun"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm pos1_limited_to_4_3_0 {68596}; // "......... pos1 limited to '4 3 0'\n"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_misc_digit_mdl {68595}; // "progs/misc_digit.mdl"
constexpr game::StrImm progs_mon_hknight_mdl {68581}; // "progs/mon_hknight.mdl"
constexpr game::StrImm progs_mon_knight_mdl {68573}; // "progs/mon_knight.mdl"
constexpr game::StrImm progs_mon_shalrath_mdl {68589}; // "progs/mon_shalrath.mdl"
constexpr game::StrImm progs_mon_wizard_mdl {68578}; // "progs/mon_wizard.mdl"
constexpr game::StrImm progs_mon_zombie_mdl {68582}; // "progs/mon_zombie.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm progs_targd_hull2_mdl {68594}; // "progs/targd_hull2.mdl"
constexpr game::StrImm progs_targd_massive_mdl {68590}; // "progs/targd_massive.mdl"
constexpr game::StrImm progs_targd_short_mdl {68574}; // "progs/targd_short.mdl"
constexpr game::StrImm progs_targd_tall_mdl {68579}; // "progs/targd_tall.mdl"
constexpr game::StrImm progs_targd_wide_mdl {68580}; // "progs/targd_wide.mdl"
constexpr game::StrImm rocket_launcher {54116}; // "Rocket Launcher"
constexpr game::StrImm rp_space_pct_space_lp {67611}; // ") % ("
constexpr game::StrImm shalrath_pain_wav {55609}; // "shalrath/pain.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shotgun {54095}; // "Shotgun"
constexpr game::StrImm shotgun_upgrade {68565}; // "Shotgun Upgrade"
constexpr game::StrImm super_nail_gun {68568}; // "Super Nail Gun"
constexpr game::StrImm super_shotgun {68566}; // "Super Shotgun"
constexpr game::StrImm unknown {62689}; // "Unknown"
constexpr game::StrImm wizard_wpain_wav {55614}; // "wizard/wpain.wav"
constexpr game::StrImm wpn {68564}; // "Wpn ("
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_misc_targetdummy.qc:38
void ad_misc_targetdummy_trigger (float ad_tvalue, Str ad_tdstr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy_trigger);
	if (QCPP_SEQ (ad_tdstr, qstr::empty))
	{
		return;
	}
	game::self ().set (&qfields::ad_targetnumber, ad_tvalue);
	int ad_tdfind = bi::find (G->world, fld::targetname, ad_tdstr).ofs ();
	if (E (ad_tdfind)->ad_classtype == qk::ad_CT_TARGETNUMBER)
	{
		int ad_tself = G->self.ofs ();
		int ad_tother = G->other.ofs ();
		G->self = Ent (ad_tdfind);
		G->other = Ent (ad_tself);
		QCALLD (E (G->self)->use);
		G->self = Ent (ad_tself);
		G->other = Ent (ad_tother);
	}
}

// ad/ad_misc_targetdummy.qc:54
void ad_misc_targetdummy_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy_stand);
	const Ent self = game::self ();
	float t0;
	int t1;
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame == self->pos1.y)
	{
		self.set (&qfields::frame, self->pos1.x);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->ad_attack_finished < G->time)
	{
		bi::dprint (qstr::wpn);
		if ((float)((int)self->weapon & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			bi::dprint (qstr::shotgun);
		}
		else
		{
			t0 = (float)((int)self->weapon & (int)qk::IT_SUPER_SHOTGUN);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG));
			}
			if (t0 && QF (t1))
			{
				bi::dprint (qstr::shotgun_upgrade);
			}
			else if ((float)((int)self->weapon & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
			{
				bi::dprint (qstr::super_shotgun);
			}
			else if ((float)((int)self->weapon & (int)qk::IT_NAILGUN) != 0.0f)
			{
				bi::dprint (qstr::nail_gun);
			}
			else if ((float)((int)self->weapon & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
			{
				bi::dprint (qstr::super_nail_gun);
			}
			else if ((float)((int)self->weapon & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
			{
				bi::dprint (qstr::grenade_launcher);
			}
			else if ((float)((int)self->weapon & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
			{
				bi::dprint (qstr::rocket_launcher);
			}
			else
			{
				t0 = (float)((int)self->weapon & (int)qk::IT_LIGHTNING);
				t1 = QI (t0 != 0.0f);
				if (t1)
				{
					t1 = QI ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_LG));
				}
				if (t0 && QF (t1))
				{
					bi::dprint (qstr::lightning_upgrade);
				}
				else if ((float)((int)self->weapon & (int)qk::IT_LIGHTNING) != 0.0f)
				{
					bi::dprint (qstr::lightning_gun);
				}
				else
				{
					bi::dprint (qstr::unknown);
				}
			}
		}
		bi::dprint (qstr::dist);
		qc::ad_lftos (G->self, self->ad_enemydist, 3.0f, 2.0f, qk::ad_BUFFER_DPRINT);
		game::dprint (qstr::dmg, self->dmg, qstr::rp_space_pct_space_lp);
		t0 = (float)((int)self->weapon & (int)qk::IT_SHOTGUN);
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			t1 = QI ((float)((int)self->weapon & (int)qk::IT_SUPER_SHOTGUN));
		}
		if (t0 || QF (t1))
		{
			if ((float)((int)self->weapon & (int)qk::IT_SHOTGUN) != 0.0f)
			{
				self.set (&qfields::cnt, self->dmg / 28.0f);
			}
			else if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
			{
				self.set (&qfields::cnt, self->dmg / 84.0f);
			}
			else
			{
				self.set (&qfields::cnt, self->dmg / 56.0f);
			}
			self.set (&qfields::cnt, self->cnt * 100.0f);
		}
		else
		{
			self.set (&qfields::cnt, 100.0f);
		}
		qc::ad_lftos (G->self, self->cnt, 3.0f, 2.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (qstr::nl);
		qc::ad_misc_targetdummy_trigger (self->weapon, self->noise1);
		qc::ad_misc_targetdummy_trigger (self->ad_enemydist, self->noise2);
		qc::ad_misc_targetdummy_trigger (self->dmg, self->noise3);
		qc::ad_misc_targetdummy_trigger (self->cnt, self->noise4);
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
		self.set (&qfields::dmg, 0.0f);
	}
}

// ad/ad_misc_targetdummy.qc:104
void ad_misc_targetdummy_pain (Ent self, Ent ad_inflictor, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy_pain);
	self.set (&qfields::ad_pain_finished, 0.0f);
	if (self->ad_pain_check < G->time)
	{
		qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::ad_pain_check, G->time + 1.0f);
	}
	if ((float)((int)E (ad_attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::weapon, E (ad_attacker)->weapon);
		self.set (&qfields::items, E (ad_attacker)->items);
		self.set (&qfields::ad_moditems, E (ad_attacker)->ad_moditems);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, ad_attacker, 1.0f));
	}
	else
	{
		self.set (&qfields::ad_enemydist, 0.0f);
		self.set (&qfields::weapon, 0.0f);
	}
	if (E (ad_inflictor)->ad_classgroup == qk::ad_CG_PROJSHELLS)
	{
		self.set (&qfields::dmg, ad_damage);
	}
	else
	{
		self.set (&qfields::dmg, self->dmg + ad_damage);
	}
	self.set (&qfields::ad_attack_finished, G->time + 0.5f);
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_DEVMARKER);
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_NONE);
	G->ad_newmis.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_IMPACT));
	G->ad_newmis.set (&qfields::skin, qbi::rint (qbi::random () * 7.0f));
	bi::setorigin (G->ad_newmis, E (ad_inflictor)->origin);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
	G->ad_newmis.set (&qfields::nextthink, G->time + self->wait);
}

// ad/ad_misc_targetdummy.qc:147
void ad_misc_targetdummy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy);
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGKNIGHT) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_mon_knight_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_short_mdl);
		self.set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
		self.set (&qfields::t_width, 0.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
		// stand1-9
		self.set (&qfields::pos1, glm::vec3 (0.0f, 9.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGWIZARD) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_mon_wizard_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_tall_mdl);
		self.set (&qfields::ad_pain_sound, qstr::wizard_wpain_wav);
		self.set (&qfields::t_width, 0.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
		// hover1-8
		self.set (&qfields::pos1, glm::vec3 (0.0f, 8.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGOGRE) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_ogre_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_wide_mdl);
		self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
		self.set (&qfields::t_width, 1.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
		// stand1-9
		self.set (&qfields::pos1, glm::vec3 (0.0f, 9.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGHELLKNIGHT) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_mon_hknight_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_tall_mdl);
		self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
		self.set (&qfields::t_width, 0.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
		// stand1-9
		self.set (&qfields::pos1, glm::vec3 (0.0f, 9.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGZOMBIE) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_mon_zombie_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_short_mdl);
		self.set (&qfields::ad_pain_sound, qstr::zombie_z_pain_wav);
		self.set (&qfields::t_width, 0.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_SHORT);
		// stand 1-15
		self.set (&qfields::pos1, glm::vec3 (0.0f, 15.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGDEMON) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_demon_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_wide_mdl);
		self.set (&qfields::ad_pain_sound, qstr::demon_dpain1_wav);
		self.set (&qfields::t_width, 1.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
		// stand 1-13
		self.set (&qfields::pos1, glm::vec3 (0.0f, 13.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGSHALRATH) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_mon_shalrath_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_wide_mdl);
		self.set (&qfields::ad_pain_sound, qstr::shalrath_pain_wav);
		self.set (&qfields::t_width, 1.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_WIDE);
		// stand 1
		self.set (&qfields::pos1, glm::vec3 (0.0f, 1.0f, 0.0f));
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_MISC_TARGSHAMBLER) != 0.0f)
	{
		self.set (&qfields::mdl, qstr::progs_shambler_mdl);
		self.set (&qfields::ad_headmdl, qstr::progs_targd_massive_mdl);
		self.set (&qfields::ad_pain_sound, qstr::shambler_shurt2_wav);
		self.set (&qfields::t_width, 0.0f);
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_MASSIVE);
		// stand1-17
		self.set (&qfields::pos1, glm::vec3 (0.0f, 17.0f, 0.0f));
		self.set (&qfields::ad_resist_rockets, 0.5f);
	}
	else
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	bi::precache_sound (self->ad_pain_sound);
	// Impact model marker
	bi::precache_model (Str (G->ad_MODEL_IMPACT));
	self.set (&qfields::ad_classtype, qk::ad_CT_TARGETDUMMY);
	self.set (&qfields::ad_classgroup, qk::ad_CG_MONSTERS);
	self.set (&qfields::max_health, 100000.0f);
	self.set (&qfields::health, 100000.0f);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Never move monster
	self.set (&qfields::ad_movespeed, 0.0f);
	// impact marker removal time
	if (self->wait < 1.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	// Always reset this
	self.set (&qfields::ad_pain_finished, 0.0f);
	// Always pass flinch test
	self.set (&qfields::ad_pain_flinch, 1.0f);
	// Accumulated damage per frame
	self.set (&qfields::dmg, 0.0f);
	// Reset timer for checks
	self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	// Default monster offset
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	// Always take damage
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// Setup bounding box
	qc::ad_monster_bbox (self);
	// Display model
	bi::setmodel (self, self->mdl);
	// Update bbox
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::ad_attachment, bi::spawn ());
	self->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
	self->ad_attachment.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setmodel (self->ad_attachment, self->ad_headmdl);
	bi::setorigin (self->ad_attachment, self->origin - self->view_ofs);
	self->ad_attachment.set (&qfields::alpha, 0.300000012f);
	if (self->t_width != 0.0f)
	{
		self.set (&qfields::noise, qstr::progs_targd_hull2_mdl);
		bi::precache_model (self->noise);
		self.set (&qfields::ad_attachment2, bi::spawn ());
		self->ad_attachment2.set (&qfields::solid, qk::SOLID_NOT);
		self->ad_attachment2.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setmodel (self->ad_attachment2, self->noise);
		bi::setorigin (self->ad_attachment2, self->origin - self->view_ofs);
		self->ad_attachment2.set (&qfields::alpha, 0.150000006f);
	}
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_misc_targetdummy_pain));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_misc_targetdummy_stand));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_misc_targetdummy_stand));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_misc_targetdummy_stand));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_misc_targetdummy_stand));
	self.set (&qfields::think, self->ad_th_stand);
	self.set (&qfields::nextthink, (G->time + 0.5f) + qbi::random ());
}

// ad/ad_misc_targetdummy.qc:289
void ad_misc_targetnumber_dispno (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber_dispno);
	float ad_str_result;
	// Upper number length
	float ad_str_counter = self->pos1.x;
	// Setup initial base 10 power for checking
	float ad_str_pow = qc::ad_mathlib_powbit (self->pos1.x, 10.0f);
	self.set (&qfields::count, qbi::fabs (self->count));
	if (self->count > ad_str_pow)
	{
		self.set (&qfields::count, qc::ad_mathlib_truncate (self->count, self->pos1.x, self->pos1.y));
	}
	while (frame.turn () && (ad_str_counter > 0.0f))
	{
		ad_str_pow = ad_str_pow / 10.0f;
		ad_str_result = qc::ad_mathlib_divisible (self->count, ad_str_pow);
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		switch (qcpp_case (ad_str_counter))
		{
			case 4:
				self->ad_tno8.set (&qfields::skin, ad_str_result);
				break;
			case 3:
				self->ad_tno7.set (&qfields::skin, ad_str_result);
				break;
			case 2:
				self->ad_tno6.set (&qfields::skin, ad_str_result);
				break;
			case 1:
				self->ad_tno5.set (&qfields::skin, ad_str_result);
				break;
		}
		self.set (&qfields::count, self->count - (ad_str_result * ad_str_pow));
		ad_str_counter = ad_str_counter - 1.0f;
	}
	ad_str_counter = self->pos1.y;
	float ad_str_low = ad_str_counter;
	ad_str_pow = qc::ad_mathlib_powbit (self->pos1.y, 10.0f);
	while (frame.turn () && (ad_str_low > 0.0f))
	{
		self.set (&qfields::count, self->count * 10.0f);
		ad_str_low = ad_str_low - 1.0f;
	}
	while (frame.turn () && (ad_str_counter > 0.0f))
	{
		ad_str_pow = ad_str_pow / 10.0f;
		ad_str_result = qc::ad_mathlib_divisible (self->count, ad_str_pow);
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		switch (qcpp_case (ad_str_counter))
		{
			case 3:
				self->ad_tno3.set (&qfields::skin, ad_str_result);
				break;
			case 2:
				self->ad_tno2.set (&qfields::skin, ad_str_result);
				break;
			case 1:
				self->ad_tno1.set (&qfields::skin, ad_str_result);
				break;
		}
		self.set (&qfields::count, self->count - (ad_str_result * ad_str_pow));
		ad_str_counter = ad_str_counter - 1.0f;
	}
}

// ad/ad_misc_targetdummy.qc:356
void ad_misc_targetnumber_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber_use);
	self.set (&qfields::count, qbi::fabs (E (G->other)->ad_targetnumber));
	qc::ad_misc_targetnumber_dispno (self);
}

// ad/ad_misc_targetdummy.qc:364
Ent ad_misc_targetnumber_spawn (Ent self, float ad_offset, float ad_startno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber_spawn);
	int ad_tnoent = bi::spawn ().ofs ();
	Ent (ad_tnoent).set (&qfields::ad_classtype, qk::ad_CT_TARGETNUMBER);
	Ent (ad_tnoent).set (&qfields::solid, qk::SOLID_NOT);
	Ent (ad_tnoent).set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::makevectors (self->angles);
	bi::setmodel (Ent (ad_tnoent), self->mdl);
	bi::setorigin (Ent (ad_tnoent), self->origin + (G->v_right * (self->waitmin * ad_offset)));
	bi::setsize (Ent (ad_tnoent), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	Ent (ad_tnoent).set (&qfields::skin, ad_startno);
	Ent (ad_tnoent).set (&qfields::angles, self->angles);
	return Ent (ad_tnoent);
}

// ad/ad_misc_targetdummy.qc:381
void ad_misc_targetnumber (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber);
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_misc_digit_mdl);
	}
	bi::precache_model (self->mdl);
	self.set (&qfields::ad_classtype, qk::ad_CT_TARGETNUMBER);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 8.0f);
	}
	if (self->cnt > 0.0f)
	{
		QSETF (self, fld::count, 534220, self->cnt);
	}
	if ((self->pos1.x > 4.0f) || (self->pos1.y > 3.0f))
	{
		bi::dprint (qstr::pos1_limited_to_4_3_0);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
	}
	if (self->pos1.y > 0.0f)
	{
		if (self->pos1.y == 1.0f)
		{
			self.set (&qfields::ad_tno1, qc::ad_misc_targetnumber_spawn (self, 0.0f, 0.0f));
		}
		else if (self->pos1.y == 2.0f)
		{
			self.set (&qfields::ad_tno1, qc::ad_misc_targetnumber_spawn (self, 0.0f, 0.0f));
			self.set (&qfields::ad_tno2, qc::ad_misc_targetnumber_spawn (self, 1.0f, 0.0f));
		}
		else
		{
			QSETF (self, fld::pos1_y, 534260, 3.0f);
			self.set (&qfields::ad_tno1, qc::ad_misc_targetnumber_spawn (self, 0.0f, 0.0f));
			self.set (&qfields::ad_tno2, qc::ad_misc_targetnumber_spawn (self, 1.0f, 0.0f));
			self.set (&qfields::ad_tno3, qc::ad_misc_targetnumber_spawn (self, 2.0f, 0.0f));
		}
		self.set (&qfields::ad_tno4, qc::ad_misc_targetnumber_spawn (self, self->pos1.y, 10.0f));
		QSETF (self, fld::pos1_z, 534284, self->pos1.y + 1.0f);
	}
	else
	{
		QSETF (self, fld::pos1_z, 534287, 0.0f);
	}
	if (self->pos1.x < 1.0f)
	{
		QSETF (self, fld::pos1, 534292, 1.0f);
	}
	switch (qcpp_case (self->pos1.x))
	{
		case 1:
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			break;
		case 2:
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			self.set (&qfields::ad_tno6, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 1.0f, 0.0f));
			break;
		case 3:
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			self.set (&qfields::ad_tno6, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 1.0f, 0.0f));
			self.set (&qfields::ad_tno7, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 2.0f, 0.0f));
			break;
		default:
			QSETF (self, fld::pos1, 534339, 4.0f);
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			self.set (&qfields::ad_tno6, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 1.0f, 0.0f));
			self.set (&qfields::ad_tno7, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 2.0f, 0.0f));
			self.set (&qfields::ad_tno8, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 3.0f, 0.0f));
			break;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_misc_targetnumber_use));
	}
	if (self->cnt > 0.0f)
	{
		qc::ad_misc_targetnumber_dispno (self);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
