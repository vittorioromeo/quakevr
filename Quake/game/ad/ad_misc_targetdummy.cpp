// ad_misc_targetdummy.cpp -- the game code of QuakeC's ad/ad_misc_targetdummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_misc_targetdummy.h"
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
constexpr int count = 527;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int ad_tdfind, ad_tself, ad_tother;
	// if (ad_tdstr == "") return;
	if (QCPP_SEQ (ad_tdstr, qstr::empty))
	{
		return;
	}
	// self.ad_targetnumber = ad_tvalue;
	game::self ().set (&qfields::ad_targetnumber, ad_tvalue);
	// ad_tdfind = find(world, targetname, ad_tdstr);
	ad_tdfind = bi::find (G->world, fld::targetname, ad_tdstr).ofs ();
	// if (ad_tdfind.ad_classtype == ad_CT_TARGETNUMBER) {
	if (E (ad_tdfind)->ad_classtype == G->ad_CT_TARGETNUMBER)
	{
		// ad_tself = self; ad_tother = other;
		ad_tself = G->self.ofs ();
		ad_tother = G->other.ofs ();
		// self = ad_tdfind; other = ad_tself;
		G->self = Ent (ad_tdfind);
		G->other = Ent (ad_tself);
		// self.use();
		QCALLD (E (G->self)->use);
		// self = ad_tself; other = ad_tother;
		G->self = Ent (ad_tself);
		G->other = Ent (ad_tother);
	}
	// };
}

// ad/ad_misc_targetdummy.qc:54
void ad_misc_targetdummy_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy_stand);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (self.frame == self.pos1_y) self.frame = self.pos1_x;
	if (self->frame == self->pos1.y)
	{
		self.set (&qfields::frame, self->pos1.x);
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_attack_finished < time) {
	if (self->ad_attack_finished < G->time)
	{
		// dprint("Wpn (");
		bi::dprint (qstr::wpn);
		// if (self.weapon & ad_IT_SHOTGUN) dprint("Shotgun");
		if ((float)((int)self->weapon & (int)G->TRUE_) != 0.0f)
		{
			bi::dprint (qstr::shotgun);
			// else if (self.weapon & ad_IT_SUPER_SHOTGUN && self.ad_moditems & ad_IT_UPGRADE_SSG)
		}
		else
		{
			t0 = (float)((int)self->weapon & (int)G->VR_ATT_DAGGER_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_));
			}
			if (t0 && QF (t1))
			{
				// dprint("Shotgun Upgrade");
				bi::dprint (qstr::shotgun_upgrade);
				// else if (self.weapon & ad_IT_SUPER_SHOTGUN) dprint("Super Shotgun");
			}
			else if ((float)((int)self->weapon & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				bi::dprint (qstr::super_shotgun);
				// else if (self.weapon & ad_IT_NAILGUN) dprint("Nail Gun");
			}
			else if ((float)((int)self->weapon & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				bi::dprint (qstr::nail_gun);
				// else if (self.weapon & ad_IT_SUPER_NAILGUN) dprint("Super Nail Gun");
			}
			else if ((float)((int)self->weapon & (int)G->FL_CLIENT_) != 0.0f)
			{
				bi::dprint (qstr::super_nail_gun);
				// else if (self.weapon & ad_IT_GRENADE_LAUNCHER) dprint("Grenade Launcher");
			}
			else if ((float)((int)self->weapon & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				bi::dprint (qstr::grenade_launcher);
				// else if (self.weapon & ad_IT_ROCKET_LAUNCHER) dprint("Rocket Launcher");
			}
			else if ((float)((int)self->weapon & (int)G->FL_MONSTER_) != 0.0f)
			{
				bi::dprint (qstr::rocket_launcher);
				// else if (self.weapon & ad_IT_LIGHTNING && self.ad_moditems & ad_IT_UPGRADE_LG)
			}
			else
			{
				t0 = (float)((int)self->weapon & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
				t1 = QI (t0 != 0.0f);
				if (t1)
				{
					t1 = QI ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
				}
				if (t0 && QF (t1))
				{
					// dprint("Lightning Upgrade");
					bi::dprint (qstr::lightning_upgrade);
					// else if (self.weapon & ad_IT_LIGHTNING) dprint("Lightning Gun");
				}
				else if ((float)((int)self->weapon & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
				{
					bi::dprint (qstr::lightning_gun);
					// else dprint("Unknown");
				}
				else
				{
					bi::dprint (qstr::unknown);
					// dprint(") Dist ("); ad_lftos(self, self.ad_enemydist, 3, 2, ad_BUFFER_DPRINT);
				}
			}
		}
		bi::dprint (qstr::dist);
		qc::ad_lftos (G->self, self->ad_enemydist, 3.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(") Dmg ("); dprint(ftos(self.dmg));
		// dprint(") % (");
		game::dprint (qstr::dmg, self->dmg, qstr::rp_space_pct_space_lp);
		// if (self.weapon & ad_IT_SHOTGUN || self.weapon & ad_IT_SUPER_SHOTGUN) {
		t0 = (float)((int)self->weapon & (int)G->TRUE_);
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			t1 = QI ((float)((int)self->weapon & (int)G->VR_ATT_DAGGER_));
		}
		if (t0 || QF (t1))
		{
			// if (self.weapon & ad_IT_SHOTGUN) self.cnt = self.dmg / 28;
			if ((float)((int)self->weapon & (int)G->TRUE_) != 0.0f)
			{
				self.set (&qfields::cnt, self->dmg / 28.0f);
				// else if (self.ad_moditems & ad_IT_UPGRADE_SSG) self.cnt = self.dmg / 84;
			}
			else if ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				self.set (&qfields::cnt, self->dmg / 84.0f);
				// else self.cnt = self.dmg / 56;
			}
			else
			{
				self.set (&qfields::cnt, self->dmg / 56.0f);
				// self.cnt = self.cnt * 100;
			}
			self.set (&qfields::cnt, self->cnt * 100.0f);
			// else self.cnt = 100;
		}
		else
		{
			self.set (&qfields::cnt, 100.0f);
			// ad_lftos(self, self.cnt, 3, 2, ad_BUFFER_DPRINT);
		}
		qc::ad_lftos (G->self, self->cnt, 3.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(")\n");
		bi::dprint (qstr::nl);
		// ad_misc_targetdummy_trigger(self.weapon, self.noise1);
		qc::ad_misc_targetdummy_trigger (self->weapon, self->noise1);
		// ad_misc_targetdummy_trigger(self.ad_enemydist, self.noise2);
		qc::ad_misc_targetdummy_trigger (self->ad_enemydist, self->noise2);
		// ad_misc_targetdummy_trigger(self.dmg, self.noise3);
		qc::ad_misc_targetdummy_trigger (self->dmg, self->noise3);
		// ad_misc_targetdummy_trigger(self.cnt, self.noise4);
		qc::ad_misc_targetdummy_trigger (self->cnt, self->noise4);
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.ad_attack_finished = ad_LARGE_TIMER;
		self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
		// self.dmg = 0;
		self.set (&qfields::dmg, 0.0f);
	}
	// };
}

// ad/ad_misc_targetdummy.qc:104
void ad_misc_targetdummy_pain (Ent self, Ent ad_inflictor, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy_pain);
	// self.ad_pain_finished = 0;
	self.set (&qfields::ad_pain_finished, 0.0f);
	// if (self.ad_pain_check < time) {
	if (self->ad_pain_check < G->time)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// self.ad_pain_check = time + 1;
		self.set (&qfields::ad_pain_check, G->time + 1.0f);
	}
	// if (ad_attacker.flags & ad_FL_CLIENT) {
	if ((float)((int)E (ad_attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.weapon = ad_attacker.weapon;
		self.set (&qfields::weapon, E (ad_attacker)->weapon);
		// self.items = ad_attacker.items;
		self.set (&qfields::items, E (ad_attacker)->items);
		// self.ad_moditems = ad_attacker.ad_moditems;
		self.set (&qfields::ad_moditems, E (ad_attacker)->ad_moditems);
		// self.ad_enemydist = ad_range_distance(ad_attacker, ad_TRUE);
		self.set (&qfields::ad_enemydist, qc::ad_range_distance (self, ad_attacker, G->TRUE_));
		// else self.weapon = self.ad_enemydist = 0;
	}
	else
	{
		self.set (&qfields::ad_enemydist, 0.0f);
		self.set (&qfields::weapon, 0.0f);
		// if (ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS) self.dmg = ad_damage;
	}
	if (E (ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT)
	{
		self.set (&qfields::dmg, ad_damage);
		// else self.dmg = self.dmg + ad_damage;
	}
	else
	{
		self.set (&qfields::dmg, self->dmg + ad_damage);
		// self.ad_attack_finished = time + 0.5;
	}
	self.set (&qfields::ad_attack_finished, G->time + 0.5f);
	// ad_newmis = spawn();
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	// ad_newmis.ad_classtype = ad_CT_DEVMARKER;
	G->ad_newmis.set (&qfields::ad_classtype, G->VR_WALLTORCH_KNOCK_SPEED_);
	// ad_newmis.movetype = ad_MOVETYPE_NONE;
	G->ad_newmis.set (&qfields::movetype, 0.0f);
	// ad_newmis.solid = ad_SOLID_NOT;
	G->ad_newmis.set (&qfields::solid, 0.0f);
	// setmodel(ad_newmis, ad_MODEL_IMPACT);
	bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_IMPACT));
	// ad_newmis.skin = rint(random()*7);
	F (OFS_RETURN) = qbi::rint (qbi::random () * 7.0f);
	G->ad_newmis.set (&qfields::skin, F (OFS_RETURN));
	// setorigin(ad_newmis, ad_inflictor.origin);
	bi::setorigin (G->ad_newmis, E (ad_inflictor)->origin);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.think = ad_SUB_Remove;
	G->ad_newmis.set (&qfields::think, G->ad_SUB_Remove);
	// ad_newmis.nextthink = time + self.wait;
	G->ad_newmis.set (&qfields::nextthink, G->time + self->wait);
	// };
}

// ad/ad_misc_targetdummy.qc:147
void ad_misc_targetdummy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetdummy);
	int t0;
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.spawnflags & ad_MISC_TARGKNIGHT) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.mdl = "progs/mon_knight.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_knight_mdl);
		// self.ad_headmdl = "progs/targd_short.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_short_mdl);
		// self.ad_pain_sound = "knight/khurt.wav";
		self.set (&qfields::ad_pain_sound, qstr::knight_khurt_wav);
		// self.t_width = ad_FALSE;
		self.set (&qfields::t_width, 0.0f);
		// self.ad_bboxtype = ad_BBOX_SHORT;
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.pos1 = '0 9 0'; // stand1-9
		self.set (&qfields::pos1, glm::vec3 (0.0f, 9.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGWIZARD) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_wizard.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_wizard_mdl);
		// self.ad_headmdl = "progs/targd_tall.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_tall_mdl);
		// self.ad_pain_sound = "wizard/wpain.wav";
		self.set (&qfields::ad_pain_sound, qstr::wizard_wpain_wav);
		// self.t_width = ad_FALSE;
		self.set (&qfields::t_width, 0.0f);
		// self.ad_bboxtype = ad_BBOX_TALL;
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
		// self.pos1 = '0 8 0'; // hover1-8
		self.set (&qfields::pos1, glm::vec3 (0.0f, 8.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGOGRE) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.mdl = "progs/ogre.mdl";
		self.set (&qfields::mdl, qstr::progs_ogre_mdl);
		// self.ad_headmdl = "progs/targd_wide.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_wide_mdl);
		// self.ad_pain_sound = "ogre/ogpain1.wav";
		self.set (&qfields::ad_pain_sound, qstr::ogre_ogpain1_wav);
		// self.t_width = ad_TRUE;
		self.set (&qfields::t_width, G->TRUE_);
		// self.ad_bboxtype = ad_BBOX_WIDE;
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
		// self.pos1 = '0 9 0'; // stand1-9
		self.set (&qfields::pos1, glm::vec3 (0.0f, 9.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGHELLKNIGHT) {
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.mdl = "progs/mon_hknight.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_hknight_mdl);
		// self.ad_headmdl = "progs/targd_tall.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_tall_mdl);
		// self.ad_pain_sound = "hknight/pain1.wav";
		self.set (&qfields::ad_pain_sound, qstr::hknight_pain1_wav);
		// self.t_width = ad_FALSE;
		self.set (&qfields::t_width, 0.0f);
		// self.ad_bboxtype = ad_BBOX_TALL;
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
		// self.pos1 = '0 9 0'; // stand1-9
		self.set (&qfields::pos1, glm::vec3 (0.0f, 9.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGZOMBIE) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.mdl = "progs/mon_zombie.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_zombie_mdl);
		// self.ad_headmdl = "progs/targd_short.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_short_mdl);
		// self.ad_pain_sound = "zombie/z_pain.wav";
		self.set (&qfields::ad_pain_sound, qstr::zombie_z_pain_wav);
		// self.t_width = ad_FALSE;
		self.set (&qfields::t_width, 0.0f);
		// self.ad_bboxtype = ad_BBOX_SHORT;
		self.set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.pos1 = '0 15 0'; // stand 1-15
		self.set (&qfields::pos1, glm::vec3 (0.0f, 15.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGDEMON) {
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.mdl = "progs/demon.mdl";
		self.set (&qfields::mdl, qstr::progs_demon_mdl);
		// self.ad_headmdl = "progs/targd_wide.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_wide_mdl);
		// self.ad_pain_sound = "demon/dpain1.wav";
		self.set (&qfields::ad_pain_sound, qstr::demon_dpain1_wav);
		// self.t_width = ad_TRUE;
		self.set (&qfields::t_width, G->TRUE_);
		// self.ad_bboxtype = ad_BBOX_WIDE;
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
		// self.pos1 = '0 13 0'; // stand 1-13
		self.set (&qfields::pos1, glm::vec3 (0.0f, 13.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGSHALRATH) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.mdl = "progs/mon_shalrath.mdl";
		self.set (&qfields::mdl, qstr::progs_mon_shalrath_mdl);
		// self.ad_headmdl = "progs/targd_wide.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_wide_mdl);
		// self.ad_pain_sound = "shalrath/pain.wav";
		self.set (&qfields::ad_pain_sound, qstr::shalrath_pain_wav);
		// self.t_width = ad_TRUE;
		self.set (&qfields::t_width, G->TRUE_);
		// self.ad_bboxtype = ad_BBOX_WIDE;
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
		// self.pos1 = '0 1 0'; // stand 1
		self.set (&qfields::pos1, glm::vec3 (0.0f, 1.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGSHAMBLER) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// self.mdl = "progs/shambler.mdl";
		self.set (&qfields::mdl, qstr::progs_shambler_mdl);
		// self.ad_headmdl = "progs/targd_massive.mdl";
		self.set (&qfields::ad_headmdl, qstr::progs_targd_massive_mdl);
		// self.ad_pain_sound = "shambler/shurt2.wav";
		self.set (&qfields::ad_pain_sound, qstr::shambler_shurt2_wav);
		// self.t_width = ad_FALSE;
		self.set (&qfields::t_width, 0.0f);
		// self.ad_bboxtype = ad_BBOX_MASSIVE;
		self.set (&qfields::ad_bboxtype, G->MOVETYPE_BOUNCE_);
		// self.pos1 = '0 17 0'; // stand1-17
		self.set (&qfields::pos1, glm::vec3 (0.0f, 17.0f, 0.0f));
		// self.ad_resist_rockets = 0.5;
		self.set (&qfields::ad_resist_rockets, 0.5f);
		// else { remove(self); return; }
	}
	else
	{
		bi::remove (self);
		return;
		// precache_model (self.mdl);
	}
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_model (ad_MODEL_IMPACT);   // Impact model marker
	bi::precache_model (Str (G->ad_MODEL_IMPACT));
	// self.ad_classtype = ad_CT_TARGETDUMMY;
	self.set (&qfields::ad_classtype, G->VR_SLT_GIVEUP_);
	// self.ad_classgroup = ad_CG_MONSTERS;
	self.set (&qfields::ad_classgroup, G->VR_SHOVE_FRICTION_);
	// self.health = self.max_health = 100000;
	self.set (&qfields::max_health, 100000.0f);
	self.set (&qfields::health, 100000.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.ad_movespeed = 0;     // Never move monster
	self.set (&qfields::ad_movespeed, 0.0f);
	// if (self.wait < 1) self.wait = 2; // impact marker removal time
	if (self->wait < 1.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	// self.ad_pain_finished = 0;    // Always reset this
	self.set (&qfields::ad_pain_finished, 0.0f);
	// self.ad_pain_flinch = 1;    // Always pass flinch test
	self.set (&qfields::ad_pain_flinch, 1.0f);
	// self.dmg = 0;      // Accumulated damage per frame
	self.set (&qfields::dmg, 0.0f);
	// self.ad_attack_finished = ad_LARGE_TIMER; // Reset timer for checks
	self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	// self.view_ofs = '0 0 24';   // Default monster offset
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 24.0f));
	// self.takedamage = ad_DAMAGE_AIM;  // Always take damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// ad_monster_bbox();      // Setup bounding box
	qc::ad_monster_bbox (self);
	// setmodel(self, self.mdl);   // Display model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Update bbox
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.ad_attachment = spawn();
	self.set (&qfields::ad_attachment, bi::spawn ());
	// self.ad_attachment.solid = ad_SOLID_NOT;
	self->ad_attachment.set (&qfields::solid, 0.0f);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	self->ad_attachment.set (&qfields::movetype, 0.0f);
	// setmodel(self.ad_attachment, self.ad_headmdl);
	bi::setmodel (self->ad_attachment, self->ad_headmdl);
	// setorigin(self.ad_attachment, self.origin-self.view_ofs);
	bi::setorigin (self->ad_attachment, self->origin - self->view_ofs);
	// self.ad_attachment.alpha = 0.3;
	self->ad_attachment.set (&qfields::alpha, 0.300000012f);
	// if (self.t_width) {
	if (self->t_width != 0.0f)
	{
		// self.noise = "progs/targd_hull2.mdl";
		self.set (&qfields::noise, qstr::progs_targd_hull2_mdl);
		// precache_model(self.noise);
		bi::precache_model (self->noise);
		// self.ad_attachment2 = spawn();
		self.set (&qfields::ad_attachment2, bi::spawn ());
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		self->ad_attachment2.set (&qfields::solid, 0.0f);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		self->ad_attachment2.set (&qfields::movetype, 0.0f);
		// setmodel(self.ad_attachment2, self.noise);
		bi::setmodel (self->ad_attachment2, self->noise);
		// setorigin(self.ad_attachment2, self.origin-self.view_ofs);
		bi::setorigin (self->ad_attachment2, self->origin - self->view_ofs);
		// self.ad_attachment2.alpha = 0.15;
		self->ad_attachment2.set (&qfields::alpha, 0.150000006f);
	}
	// self.ad_th_pain = ad_misc_targetdummy_pain;
	self.set (&qfields::ad_th_pain, G->ad_misc_targetdummy_pain);
	// self.ad_th_stand = ad_misc_targetdummy_stand;
	self.set (&qfields::ad_th_stand, G->ad_misc_targetdummy_stand);
	// self.ad_th_walk = ad_misc_targetdummy_stand;
	self.set (&qfields::ad_th_walk, G->ad_misc_targetdummy_stand);
	// self.ad_th_run = ad_misc_targetdummy_stand;
	self.set (&qfields::ad_th_run, G->ad_misc_targetdummy_stand);
	// self.ad_th_melee = ad_misc_targetdummy_stand;
	self.set (&qfields::ad_th_melee, G->ad_misc_targetdummy_stand);
	// self.think = self.ad_th_stand;
	self.set (&qfields::think, self->ad_th_stand);
	// self.nextthink = time + 0.5 + random();
	t0 = QI (G->time + 0.5f);
	t0 = QI (QF (t0) + qbi::random ());
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// ad/ad_misc_targetdummy.qc:289
void ad_misc_targetnumber_dispno (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber_dispno);
	float ad_str_counter, ad_str_pow, ad_str_result, ad_str_low;
	int t0;
	// ad_str_counter = self.pos1_x;  // Upper number length
	ad_str_counter = self->pos1.x;
	// ad_str_pow = ad_mathlib_powbit(self.pos1_x,10);// Setup initial base 10 power for checking
	ad_str_pow = qc::ad_mathlib_powbit (self->pos1.x, 10.0f);
	// self.count = fabs(self.count);
	self.set (&qfields::count, qbi::fabs (self->count));
	// if (self.count > ad_str_pow)
	if (self->count > ad_str_pow)
	{
		// self.count = ad_mathlib_truncate(self.count, self.pos1_x, self.pos1_y);
		self.set (&qfields::count, qc::ad_mathlib_truncate (self->count, self->pos1.x, self->pos1.y));
	}
	// while(ad_str_counter > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_str_counter > 0.0f))
			break;
		// ad_str_pow = ad_str_pow / 10;
		ad_str_pow = ad_str_pow / 10.0f;
		// ad_str_result = ad_mathlib_divisible(self.count, ad_str_pow);
		ad_str_result = qc::ad_mathlib_divisible (self->count, ad_str_pow);
		// if (ad_str_result > 9) ad_str_result = 9;
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		// if (ad_str_result < 1) ad_str_result = 0;
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		// if (ad_str_counter == 4) self.ad_tno8.skin = ad_str_result;
		switch (qcpp_case (ad_str_counter))
		{
			case 4:
				self->ad_tno8.set (&qfields::skin, ad_str_result);
				// else if (ad_str_counter == 3) self.ad_tno7.skin = ad_str_result;
				break;
			case 3:
				self->ad_tno7.set (&qfields::skin, ad_str_result);
				// else if (ad_str_counter == 2) self.ad_tno6.skin = ad_str_result;
				break;
			case 2:
				self->ad_tno6.set (&qfields::skin, ad_str_result);
				// else if (ad_str_counter == 1) self.ad_tno5.skin = ad_str_result;
				break;
			case 1:
				self->ad_tno5.set (&qfields::skin, ad_str_result);
				break;
		}
		// self.count = self.count - (ad_str_result * ad_str_pow);
		t0 = QI (self->count - (ad_str_result * ad_str_pow));
		self.set (&qfields::count, QF (t0));
		// ad_str_counter = ad_str_counter - 1;
		ad_str_counter = ad_str_counter - 1.0f;
	}
	// }
	// ad_str_low = ad_str_counter = self.pos1_y;
	ad_str_counter = self->pos1.y;
	ad_str_low = ad_str_counter;
	// ad_str_pow = ad_mathlib_powbit(self.pos1_y,10);
	ad_str_pow = qc::ad_mathlib_powbit (self->pos1.y, 10.0f);
	// while (ad_str_low > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_str_low > 0.0f))
			break;
		// self.count = self.count * 10;
		self.set (&qfields::count, self->count * 10.0f);
		// ad_str_low = ad_str_low - 1;
		ad_str_low = ad_str_low - 1.0f;
	}
	// }
	// while(ad_str_counter > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_str_counter > 0.0f))
			break;
		// ad_str_pow = ad_str_pow / 10;
		ad_str_pow = ad_str_pow / 10.0f;
		// ad_str_result = ad_mathlib_divisible(self.count, ad_str_pow);
		ad_str_result = qc::ad_mathlib_divisible (self->count, ad_str_pow);
		// if (ad_str_result > 9) ad_str_result = 9;
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		// if (ad_str_result < 1) ad_str_result = 0;
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		// if (ad_str_counter == 3) self.ad_tno3.skin = ad_str_result;
		switch (qcpp_case (ad_str_counter))
		{
			case 3:
				self->ad_tno3.set (&qfields::skin, ad_str_result);
				// else if (ad_str_counter == 2) self.ad_tno2.skin = ad_str_result;
				break;
			case 2:
				self->ad_tno2.set (&qfields::skin, ad_str_result);
				// else if (ad_str_counter == 1) self.ad_tno1.skin = ad_str_result;
				break;
			case 1:
				self->ad_tno1.set (&qfields::skin, ad_str_result);
				break;
		}
		// self.count = self.count - (ad_str_result * ad_str_pow);
		t0 = QI (self->count - (ad_str_result * ad_str_pow));
		self.set (&qfields::count, QF (t0));
		// ad_str_counter = ad_str_counter - 1;
		ad_str_counter = ad_str_counter - 1.0f;
	}
	// }
	// };
}

// ad/ad_misc_targetdummy.qc:356
void ad_misc_targetnumber_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber_use);
	// self.count = fabs(other.ad_targetnumber);
	self.set (&qfields::count, qbi::fabs (E (G->other)->ad_targetnumber));
	// ad_misc_targetnumber_dispno();
	qc::ad_misc_targetnumber_dispno (self);
	// };
}

// ad/ad_misc_targetdummy.qc:364
Ent ad_misc_targetnumber_spawn (Ent self, float ad_offset, float ad_startno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber_spawn);
	int ad_tnoent;
	// ad_tnoent = spawn();
	ad_tnoent = bi::spawn ().ofs ();
	// ad_tnoent.ad_classtype = ad_CT_TARGETNUMBER;
	Ent (ad_tnoent).set (&qfields::ad_classtype, G->ad_CT_TARGETNUMBER);
	// ad_tnoent.solid = ad_SOLID_NOT;
	Ent (ad_tnoent).set (&qfields::solid, 0.0f);
	// ad_tnoent.movetype = ad_MOVETYPE_NONE;
	Ent (ad_tnoent).set (&qfields::movetype, 0.0f);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// setmodel(ad_tnoent, self.mdl);
	bi::setmodel (Ent (ad_tnoent), self->mdl);
	// setorigin(ad_tnoent, self.origin + (v_right * (self.waitmin * ad_offset)) );
	bi::setorigin (Ent (ad_tnoent), self->origin + (G->v_right * (self->waitmin * ad_offset)));
	// setsize(ad_tnoent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (Ent (ad_tnoent), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_tnoent.skin = ad_startno;
	Ent (ad_tnoent).set (&qfields::skin, ad_startno);
	// ad_tnoent.angles = self.angles;
	Ent (ad_tnoent).set (&qfields::angles, self->angles);
	// return ad_tnoent;
	return Ent (ad_tnoent);
}

// ad/ad_misc_targetdummy.qc:381
void ad_misc_targetnumber (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_targetnumber);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.mdl == "") self.mdl = "progs/misc_digit.mdl";
	if (QCPP_SEQ (self->mdl, qstr::empty))
	{
		self.set (&qfields::mdl, qstr::progs_misc_digit_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.ad_classtype = ad_CT_TARGETNUMBER;
	self.set (&qfields::ad_classtype, G->ad_CT_TARGETNUMBER);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.waitmin <= 0) self.waitmin = 8;
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 8.0f);
	}
	// if (self.cnt > 0) self.count = self.cnt;
	if (self->cnt > 0.0f)
	{
		t1 = QCPP_ADDRESS (self, fld::count, 534220);
		QCPP_STOREP (t1, QI (self->cnt));
	}
	// if (self.pos1_x > 4 || self.pos1_y > 3) {
	t0 = QI (self->pos1.x > 4.0f);
	if (!t0)
	{
		t1 = QI (self->pos1.y > 3.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// dprint("\b[MISCNUM]\b pos1 limited to '4 3 0'\n");
		bi::dprint (qstr::pos1_limited_to_4_3_0);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
	}
	// if (self.pos1_y > 0) {
	if (self->pos1.y > 0.0f)
	{
		// if (self.pos1_y == 1)
		if (self->pos1.y == 1.0f)
		{
			// self.ad_tno1 = ad_misc_targetnumber_spawn(0, 0);
			self.set (&qfields::ad_tno1, qc::ad_misc_targetnumber_spawn (self, 0.0f, 0.0f));
			// else if (self.pos1_y == 2) {
		}
		else if (self->pos1.y == 2.0f)
		{
			// self.ad_tno1 = ad_misc_targetnumber_spawn(0, 0);
			self.set (&qfields::ad_tno1, qc::ad_misc_targetnumber_spawn (self, 0.0f, 0.0f));
			// self.ad_tno2 = ad_misc_targetnumber_spawn(1, 0);
			self.set (&qfields::ad_tno2, qc::ad_misc_targetnumber_spawn (self, 1.0f, 0.0f));
			// else {
			// self.pos1_y = 3;
		}
		else
		{
			QSETF (self, fld::pos1_y, 534260, 3.0f);
			// self.ad_tno1 = ad_misc_targetnumber_spawn(0, 0);
			self.set (&qfields::ad_tno1, qc::ad_misc_targetnumber_spawn (self, 0.0f, 0.0f));
			// self.ad_tno2 = ad_misc_targetnumber_spawn(1, 0);
			self.set (&qfields::ad_tno2, qc::ad_misc_targetnumber_spawn (self, 1.0f, 0.0f));
			// self.ad_tno3 = ad_misc_targetnumber_spawn(2, 0);
			self.set (&qfields::ad_tno3, qc::ad_misc_targetnumber_spawn (self, 2.0f, 0.0f));
			// self.ad_tno4 = ad_misc_targetnumber_spawn(self.pos1_y, 10);
		}
		self.set (&qfields::ad_tno4, qc::ad_misc_targetnumber_spawn (self, self->pos1.y, 10.0f));
		// self.pos1_z = self.pos1_y +1;
		QSETF (self, fld::pos1_z, 534284, self->pos1.y + 1.0f);
		// else self.pos1_z = 0;
	}
	else
	{
		QSETF (self, fld::pos1_z, 534287, 0.0f);
		// if (self.pos1_x < 1) self.pos1_x = 1;
	}
	if (self->pos1.x < 1.0f)
	{
		QSETF (self, fld::pos1, 534292, 1.0f);
	}
	// if (self.pos1_x == 1)
	switch (qcpp_case (self->pos1.x))
	{
		case 1:
			// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			// else if (self.pos1_x == 2) {
			break;
		case 2:
			// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			// self.ad_tno6 = ad_misc_targetnumber_spawn(self.pos1_z+1, 0);
			self.set (&qfields::ad_tno6, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 1.0f, 0.0f));
			// else if (self.pos1_x == 3) {
			break;
		case 3:
			// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			// self.ad_tno6 = ad_misc_targetnumber_spawn(self.pos1_z+1, 0);
			self.set (&qfields::ad_tno6, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 1.0f, 0.0f));
			// self.ad_tno7 = ad_misc_targetnumber_spawn(self.pos1_z+2, 0);
			self.set (&qfields::ad_tno7, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 2.0f, 0.0f));
			// else {
			// self.pos1_x = 4;
			break;
		default:
			QSETF (self, fld::pos1, 534339, 4.0f);
			// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
			self.set (&qfields::ad_tno5, qc::ad_misc_targetnumber_spawn (self, self->pos1.z, 0.0f));
			// self.ad_tno6 = ad_misc_targetnumber_spawn(self.pos1_z+1, 0);
			self.set (&qfields::ad_tno6, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 1.0f, 0.0f));
			// self.ad_tno7 = ad_misc_targetnumber_spawn(self.pos1_z+2, 0);
			self.set (&qfields::ad_tno7, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 2.0f, 0.0f));
			// self.ad_tno8 = ad_misc_targetnumber_spawn(self.pos1_z+3, 0);
			self.set (&qfields::ad_tno8, qc::ad_misc_targetnumber_spawn (self, self->pos1.z + 3.0f, 0.0f));
			// if (self.targetname != "") self.use = ad_misc_targetnumber_use;
			break;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_misc_targetnumber_use);
	}
	// if (self.cnt > 0) ad_misc_targetnumber_dispno();
	if (self->cnt > 0.0f)
	{
		qc::ad_misc_targetnumber_dispno (self);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_misc_targetdummy_trigger ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetdummy_trigger (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void ad_misc_targetdummy_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetdummy_stand ();
	QCPP_DONEG ();
}
void ad_misc_targetdummy_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetdummy_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_misc_targetdummy ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetdummy (game::self ());
	QCPP_DONEG ();
}
void ad_misc_targetnumber_dispno ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetnumber_dispno (game::self ());
	QCPP_DONEG ();
}
void ad_misc_targetnumber_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetnumber_use (game::self ());
	QCPP_DONEG ();
}
void ad_misc_targetnumber_spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::ad_misc_targetnumber_spawn (game::self (), F (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void ad_misc_targetnumber ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_targetnumber (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
