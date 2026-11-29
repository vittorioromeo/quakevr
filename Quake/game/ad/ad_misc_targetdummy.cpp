// ad_misc_targetdummy.cpp -- the game code of QuakeC's ad/ad_misc_targetdummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_targetnumber = 3328;
constexpr int targetname = 91;
constexpr int frame = 30;
constexpr int nextthink = 46;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int ad_attack_finished = 3034;
constexpr int dmg = 518;
constexpr int ad_pain_finished = 3035;
constexpr int ad_pain_check = 3492;
constexpr int weapon = 50;
constexpr int items = 58;
constexpr int ad_moditems = 3188;
constexpr int ad_enemydist = 3518;
constexpr int ad_classtype = 3226;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int skin = 31;
constexpr int think = 44;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_pain_sound = 3495;
constexpr int t_width = 501;
constexpr int ad_bboxtype = 3202;
constexpr int pos1 = 530;
constexpr int ad_classgroup = 3227;
constexpr int max_health = 79;
constexpr int ad_movespeed = 3089;
constexpr int wait = 511;
constexpr int ad_pain_flinch = 3489;
constexpr int view_ofs = 62;
constexpr int takedamage = 59;
constexpr int ad_attachment = 3257;
constexpr int alpha = 662;
constexpr int noise = 101;
constexpr int ad_attachment2 = 3258;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int count = 527;
constexpr int angles = 19;
constexpr int waitmin = 537;
constexpr int ad_tno1 = 3329;
constexpr int ad_tno2 = 3330;
constexpr int pos1_y = 531;
constexpr int ad_tno3 = 3331;
constexpr int ad_tno4 = 3332;
constexpr int pos1_z = 532;
constexpr int ad_tno5 = 3333;
constexpr int ad_tno6 = 3334;
constexpr int ad_tno7 = 3335;
constexpr int ad_tno8 = 3336;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_misc_targetdummy.qc:38
void ad_misc_targetdummy_trigger (float ad_tvalue, int ad_tdstr)
{
	QCPP_ENTERF(11358, 2);
	int ad_tdfind, ad_tself, ad_tother;
	// if (ad_tdstr == "") return;
	if (QCPP_SEQ(ad_tdstr, QSTR(53418, "")))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_targetnumber = ad_tvalue;
	QSETF(G->self, fld::ad_targetnumber, 533503, ad_tvalue);
	// ad_tdfind = find(world, targetname, ad_tdstr);
	ad_tdfind = QBUILTINI(qb::find, G->world, fld::targetname, ad_tdstr);
	// if (ad_tdfind.ad_classtype == ad_CT_TARGETNUMBER) {
	if (E(ad_tdfind)->ad_classtype == G->ad_CT_TARGETNUMBER)
	{
		// ad_tself = self; ad_tother = other;
		ad_tself = G->self;
		ad_tother = G->other;
		// self = ad_tdfind; other = ad_tself;
		G->self = ad_tdfind;
		G->other = ad_tself;
		// self.use();
		QCALLD(E(G->self)->use);
		// self = ad_tself; other = ad_tother;
		G->self = ad_tself;
		G->other = ad_tother;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_targetdummy.qc:54
void ad_misc_targetdummy_stand ()
{
	QCPP_ENTERF(11359, 8);
	float t0;
	int t1;
	// self.frame = self.frame + 1;
	QSETF(G->self, fld::frame, 533524, E(G->self)->frame + 1.0f);
	// if (self.frame == self.pos1_y) self.frame = self.pos1_x;
	if (E(G->self)->frame == E(G->self)->pos1.y)
	{
		QSETF(G->self, fld::frame, 533531, E(G->self)->pos1.x);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 533534, G->time + 0.100000001f);
	// if (self.ad_attack_finished < time) {
	if (E(G->self)->ad_attack_finished < G->time)
	{
		// dprint("Wpn (");
		QBUILTIN(qb::dprint, QSTR(68557, "Wpn ("));
		// if (self.weapon & ad_IT_SHOTGUN) dprint("Shotgun");
		if ((float)((int)E(G->self)->weapon & (int)G->TRUE_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(54088, "Shotgun"));
			// else if (self.weapon & ad_IT_SUPER_SHOTGUN && self.ad_moditems & ad_IT_UPGRADE_SSG)
		}
		else
		{
			t0 = (float)((int)E(G->self)->weapon & (int)G->VR_ATT_DAGGER_);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI((float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_));
			}
			if (t0 && QF(t1))
			{
				// dprint("Shotgun Upgrade");
				QBUILTIN(qb::dprint, QSTR(68558, "Shotgun Upgrade"));
				// else if (self.weapon & ad_IT_SUPER_SHOTGUN) dprint("Super Shotgun");
			}
			else if ((float)((int)E(G->self)->weapon & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(68559, "Super Shotgun"));
				// else if (self.weapon & ad_IT_NAILGUN) dprint("Nail Gun");
			}
			else if ((float)((int)E(G->self)->weapon & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(68560, "Nail Gun"));
				// else if (self.weapon & ad_IT_SUPER_NAILGUN) dprint("Super Nail Gun");
			}
			else if ((float)((int)E(G->self)->weapon & (int)G->FL_CLIENT_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(68561, "Super Nail Gun"));
				// else if (self.weapon & ad_IT_GRENADE_LAUNCHER) dprint("Grenade Launcher");
			}
			else if ((float)((int)E(G->self)->weapon & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(54103, "Grenade Launcher"));
				// else if (self.weapon & ad_IT_ROCKET_LAUNCHER) dprint("Rocket Launcher");
			}
			else if ((float)((int)E(G->self)->weapon & (int)G->FL_MONSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(54109, "Rocket Launcher"));
				// else if (self.weapon & ad_IT_LIGHTNING && self.ad_moditems & ad_IT_UPGRADE_LG)
			}
			else
			{
				t0 = (float)((int)E(G->self)->weapon & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
				t1 = QI(t0 != 0.0f);
				if (t1)
				{
					t1 = QI((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
				}
				if (t0 && QF(t1))
				{
					// dprint("Lightning Upgrade");
					QBUILTIN(qb::dprint, QSTR(68562, "Lightning Upgrade"));
					// else if (self.weapon & ad_IT_LIGHTNING) dprint("Lightning Gun");
				}
				else if ((float)((int)E(G->self)->weapon & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
				{
					QBUILTIN(qb::dprint, QSTR(68563, "Lightning Gun"));
					// else dprint("Unknown");
				}
				else
				{
					QBUILTIN(qb::dprint, QSTR(62682, "Unknown"));
					// dprint(") Dist ("); ad_lftos(self, self.ad_enemydist, 3, 2, ad_BUFFER_DPRINT);
				}
			}
		}
		QBUILTIN(qb::dprint, QSTR(68564, ") Dist ("));
		qc::ad_lftos(G->self, E(G->self)->ad_enemydist, 3.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(") Dmg ("); dprint(ftos(self.dmg));
		QBUILTIN(qb::dprint, QSTR(68565, ") Dmg ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->dmg));
		// dprint(") % (");
		QBUILTIN(qb::dprint, QSTR(67604, ") % ("));
		// if (self.weapon & ad_IT_SHOTGUN || self.weapon & ad_IT_SUPER_SHOTGUN) {
		t0 = (float)((int)E(G->self)->weapon & (int)G->TRUE_);
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			t1 = QI((float)((int)E(G->self)->weapon & (int)G->VR_ATT_DAGGER_));
		}
		if (t0 || QF(t1))
		{
			// if (self.weapon & ad_IT_SHOTGUN) self.cnt = self.dmg / 28;
			if ((float)((int)E(G->self)->weapon & (int)G->TRUE_) != 0.0f)
			{
				QSETF(G->self, fld::cnt, 533644, E(G->self)->dmg / 28.0f);
				// else if (self.ad_moditems & ad_IT_UPGRADE_SSG) self.cnt = self.dmg / 84;
			}
			else if ((float)((int)E(G->self)->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QSETF(G->self, fld::cnt, 533653, E(G->self)->dmg / 84.0f);
				// else self.cnt = self.dmg / 56;
			}
			else
			{
				QSETF(G->self, fld::cnt, 533658, E(G->self)->dmg / 56.0f);
				// self.cnt = self.cnt * 100;
			}
			QSETF(G->self, fld::cnt, 533662, E(G->self)->cnt * 100.0f);
			// else self.cnt = 100;
		}
		else
		{
			QSETF(G->self, fld::cnt, 533665, 100.0f);
			// ad_lftos(self, self.cnt, 3, 2, ad_BUFFER_DPRINT);
		}
		qc::ad_lftos(G->self, E(G->self)->cnt, 3.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62824, ")\n"));
		// ad_misc_targetdummy_trigger(self.weapon, self.noise1);
		qc::ad_misc_targetdummy_trigger(E(G->self)->weapon, QI(QF(E(G->self)->noise1)));
		// ad_misc_targetdummy_trigger(self.ad_enemydist, self.noise2);
		qc::ad_misc_targetdummy_trigger(E(G->self)->ad_enemydist, QI(QF(E(G->self)->noise2)));
		// ad_misc_targetdummy_trigger(self.dmg, self.noise3);
		qc::ad_misc_targetdummy_trigger(E(G->self)->dmg, QI(QF(E(G->self)->noise3)));
		// ad_misc_targetdummy_trigger(self.cnt, self.noise4);
		qc::ad_misc_targetdummy_trigger(E(G->self)->cnt, QI(QF(E(G->self)->noise4)));
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 533688, E(G->self)->max_health);
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 533690, G->ad_LARGE_TIMER);
		// self.dmg = 0;
		QSETF(G->self, fld::dmg, 533692, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_targetdummy.qc:104
void ad_misc_targetdummy_pain (int ad_inflictor, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(11360, 5);
	// self.ad_pain_finished = 0;
	QSETF(G->self, fld::ad_pain_finished, 533695, 0.0f);
	// if (self.ad_pain_check < time) {
	if (E(G->self)->ad_pain_check < G->time)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// self.ad_pain_check = time + 1;
		QSETF(G->self, fld::ad_pain_check, 533707, G->time + 1.0f);
	}
	// if (ad_attacker.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.weapon = ad_attacker.weapon;
		QSETF(G->self, fld::weapon, 533714, E(ad_attacker)->weapon);
		// self.items = ad_attacker.items;
		QSETF(G->self, fld::items, 533717, E(ad_attacker)->items);
		// self.ad_moditems = ad_attacker.ad_moditems;
		QSETF(G->self, fld::ad_moditems, 533720, E(ad_attacker)->ad_moditems);
		// self.ad_enemydist = ad_range_distance(ad_attacker, ad_TRUE);
		F(OFS_RETURN) = qc::ad_range_distance(ad_attacker, G->TRUE_);
		QSETF(G->self, fld::ad_enemydist, 533725, F(OFS_RETURN));
		// else self.weapon = self.ad_enemydist = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_enemydist, 533728, 0.0f);
		QSETF(G->self, fld::weapon, 533730, 0.0f);
		// if (ad_inflictor.ad_classgroup == ad_CG_PROJSHELLS) self.dmg = ad_damage;
	}
	if (E(ad_inflictor)->ad_classgroup == G->ad_PARTICLE_STYLE_PENT)
	{
		QSETF(G->self, fld::dmg, 533735, ad_damage);
		// else self.dmg = self.dmg + ad_damage;
	}
	else
	{
		QSETF(G->self, fld::dmg, 533740, E(G->self)->dmg + ad_damage);
		// self.ad_attack_finished = time + 0.5;
	}
	QSETF(G->self, fld::ad_attack_finished, 533743, G->time + 0.5f);
	// ad_newmis = spawn();
	G->ad_newmis = QBUILTINI(qb::spawn);
	// ad_newmis.ad_classtype = ad_CT_DEVMARKER;
	QSETF(G->ad_newmis, fld::ad_classtype, 533747, G->VR_WALLTORCH_KNOCK_SPEED_);
	// ad_newmis.movetype = ad_MOVETYPE_NONE;
	QSETF(G->ad_newmis, fld::movetype, 533749, 0.0f);
	// ad_newmis.solid = ad_SOLID_NOT;
	QSETF(G->ad_newmis, fld::solid, 533751, 0.0f);
	// setmodel(ad_newmis, ad_MODEL_IMPACT);
	QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_IMPACT);
	// ad_newmis.skin = rint(random()*7);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 7.0f);
	QSETF(G->ad_newmis, fld::skin, 533759, F(OFS_RETURN));
	// setorigin(ad_newmis, ad_inflictor.origin);
	QBUILTIN(qb::setorigin, G->ad_newmis, E(ad_inflictor)->origin);
	// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_newmis.think = ad_SUB_Remove;
	QSETI(G->ad_newmis, fld::think, 533768, G->ad_SUB_Remove);
	// ad_newmis.nextthink = time + self.wait;
	QSETF(G->ad_newmis, fld::nextthink, 533772, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_targetdummy.qc:147
void ad_misc_targetdummy ()
{
	QCPP_ENTERF(11361, 12);
	int t0;
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 533775, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 533777, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 533779, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 533781, 0.0f);
	// if (self.spawnflags & ad_MISC_TARGKNIGHT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.mdl = "progs/mon_knight.mdl";
		QSETI(G->self, fld::mdl, 533787, QSTR(68566, "progs/mon_knight.mdl"));
		// self.ad_headmdl = "progs/targd_short.mdl";
		QSETI(G->self, fld::ad_headmdl, 533789, QSTR(68567, "progs/targd_short.mdl"));
		// self.ad_pain_sound = "knight/khurt.wav";
		QSETI(G->self, fld::ad_pain_sound, 533791, QSTR(55551, "knight/khurt.wav"));
		// self.t_width = ad_FALSE;
		QSETF(G->self, fld::t_width, 533793, 0.0f);
		// self.ad_bboxtype = ad_BBOX_SHORT;
		QSETF(G->self, fld::ad_bboxtype, 533795, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.pos1 = '0 9 0'; // stand1-9
		QSETV3(G->self, fld::pos1, 533797, glm::vec3(0.0f, 9.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGWIZARD) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_wizard.mdl";
		QSETI(G->self, fld::mdl, 533804, QSTR(68571, "progs/mon_wizard.mdl"));
		// self.ad_headmdl = "progs/targd_tall.mdl";
		QSETI(G->self, fld::ad_headmdl, 533806, QSTR(68572, "progs/targd_tall.mdl"));
		// self.ad_pain_sound = "wizard/wpain.wav";
		QSETI(G->self, fld::ad_pain_sound, 533808, QSTR(55607, "wizard/wpain.wav"));
		// self.t_width = ad_FALSE;
		QSETF(G->self, fld::t_width, 533810, 0.0f);
		// self.ad_bboxtype = ad_BBOX_TALL;
		QSETF(G->self, fld::ad_bboxtype, 533812, G->AID_LAVA_NAILS_);
		// self.pos1 = '0 8 0'; // hover1-8
		QSETV3(G->self, fld::pos1, 533814, glm::vec3(0.0f, 8.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGOGRE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.mdl = "progs/ogre.mdl";
		QSETI(G->self, fld::mdl, 533821, QSTR(55353, "progs/ogre.mdl"));
		// self.ad_headmdl = "progs/targd_wide.mdl";
		QSETI(G->self, fld::ad_headmdl, 533823, QSTR(68573, "progs/targd_wide.mdl"));
		// self.ad_pain_sound = "ogre/ogpain1.wav";
		QSETI(G->self, fld::ad_pain_sound, 533825, QSTR(55573, "ogre/ogpain1.wav"));
		// self.t_width = ad_TRUE;
		QSETF(G->self, fld::t_width, 533827, G->TRUE_);
		// self.ad_bboxtype = ad_BBOX_WIDE;
		QSETF(G->self, fld::ad_bboxtype, 533829, G->AID_PLASMA_);
		// self.pos1 = '0 9 0'; // stand1-9
		QSETV3(G->self, fld::pos1, 533831, glm::vec3(0.0f, 9.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGHELLKNIGHT) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.mdl = "progs/mon_hknight.mdl";
		QSETI(G->self, fld::mdl, 533838, QSTR(68574, "progs/mon_hknight.mdl"));
		// self.ad_headmdl = "progs/targd_tall.mdl";
		QSETI(G->self, fld::ad_headmdl, 533840, QSTR(68572, "progs/targd_tall.mdl"));
		// self.ad_pain_sound = "hknight/pain1.wav";
		QSETI(G->self, fld::ad_pain_sound, 533842, QSTR(55556, "hknight/pain1.wav"));
		// self.t_width = ad_FALSE;
		QSETF(G->self, fld::t_width, 533844, 0.0f);
		// self.ad_bboxtype = ad_BBOX_TALL;
		QSETF(G->self, fld::ad_bboxtype, 533846, G->AID_LAVA_NAILS_);
		// self.pos1 = '0 9 0'; // stand1-9
		QSETV3(G->self, fld::pos1, 533848, glm::vec3(0.0f, 9.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGZOMBIE) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.mdl = "progs/mon_zombie.mdl";
		QSETI(G->self, fld::mdl, 533855, QSTR(68575, "progs/mon_zombie.mdl"));
		// self.ad_headmdl = "progs/targd_short.mdl";
		QSETI(G->self, fld::ad_headmdl, 533857, QSTR(68567, "progs/targd_short.mdl"));
		// self.ad_pain_sound = "zombie/z_pain.wav";
		QSETI(G->self, fld::ad_pain_sound, 533859, QSTR(55613, "zombie/z_pain.wav"));
		// self.t_width = ad_FALSE;
		QSETF(G->self, fld::t_width, 533861, 0.0f);
		// self.ad_bboxtype = ad_BBOX_SHORT;
		QSETF(G->self, fld::ad_bboxtype, 533863, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.pos1 = '0 15 0'; // stand 1-15
		QSETV3(G->self, fld::pos1, 533865, glm::vec3(0.0f, 15.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGDEMON) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.mdl = "progs/demon.mdl";
		QSETI(G->self, fld::mdl, 533872, QSTR(55461, "progs/demon.mdl"));
		// self.ad_headmdl = "progs/targd_wide.mdl";
		QSETI(G->self, fld::ad_headmdl, 533874, QSTR(68573, "progs/targd_wide.mdl"));
		// self.ad_pain_sound = "demon/dpain1.wav";
		QSETI(G->self, fld::ad_pain_sound, 533876, QSTR(55568, "demon/dpain1.wav"));
		// self.t_width = ad_TRUE;
		QSETF(G->self, fld::t_width, 533878, G->TRUE_);
		// self.ad_bboxtype = ad_BBOX_WIDE;
		QSETF(G->self, fld::ad_bboxtype, 533880, G->AID_PLASMA_);
		// self.pos1 = '0 13 0'; // stand 1-13
		QSETV3(G->self, fld::pos1, 533882, glm::vec3(0.0f, 13.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGSHALRATH) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.mdl = "progs/mon_shalrath.mdl";
		QSETI(G->self, fld::mdl, 533889, QSTR(68582, "progs/mon_shalrath.mdl"));
		// self.ad_headmdl = "progs/targd_wide.mdl";
		QSETI(G->self, fld::ad_headmdl, 533891, QSTR(68573, "progs/targd_wide.mdl"));
		// self.ad_pain_sound = "shalrath/pain.wav";
		QSETI(G->self, fld::ad_pain_sound, 533893, QSTR(55602, "shalrath/pain.wav"));
		// self.t_width = ad_TRUE;
		QSETF(G->self, fld::t_width, 533895, G->TRUE_);
		// self.ad_bboxtype = ad_BBOX_WIDE;
		QSETF(G->self, fld::ad_bboxtype, 533897, G->AID_PLASMA_);
		// self.pos1 = '0 1 0'; // stand 1
		QSETV3(G->self, fld::pos1, 533899, glm::vec3(0.0f, 1.0f, 0.0f));
		// else if (self.spawnflags & ad_MISC_TARGSHAMBLER) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// self.mdl = "progs/shambler.mdl";
		QSETI(G->self, fld::mdl, 533906, QSTR(55471, "progs/shambler.mdl"));
		// self.ad_headmdl = "progs/targd_massive.mdl";
		QSETI(G->self, fld::ad_headmdl, 533908, QSTR(68583, "progs/targd_massive.mdl"));
		// self.ad_pain_sound = "shambler/shurt2.wav";
		QSETI(G->self, fld::ad_pain_sound, 533910, QSTR(55592, "shambler/shurt2.wav"));
		// self.t_width = ad_FALSE;
		QSETF(G->self, fld::t_width, 533912, 0.0f);
		// self.ad_bboxtype = ad_BBOX_MASSIVE;
		QSETF(G->self, fld::ad_bboxtype, 533914, G->MOVETYPE_BOUNCE_);
		// self.pos1 = '0 17 0'; // stand1-17
		QSETV3(G->self, fld::pos1, 533916, glm::vec3(0.0f, 17.0f, 0.0f));
		// self.ad_resist_rockets = 0.5;
		QSETF(G->self, fld::ad_resist_rockets, 533918, 0.5f);
		// else { remove(self); return; }
	}
	else
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_model (ad_MODEL_IMPACT);   // Impact model marker
	QBUILTIN(qb::precache_model, G->ad_MODEL_IMPACT);
	// self.ad_classtype = ad_CT_TARGETDUMMY;
	QSETF(G->self, fld::ad_classtype, 533932, G->VR_SLT_GIVEUP_);
	// self.ad_classgroup = ad_CG_MONSTERS;
	QSETF(G->self, fld::ad_classgroup, 533934, G->VR_SHOVE_FRICTION_);
	// self.health = self.max_health = 100000;
	QSETF(G->self, fld::max_health, 533936, 100000.0f);
	QSETF(G->self, fld::health, 533938, 100000.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 533940, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 533942, 0.0f);
	// self.ad_movespeed = 0;     // Never move monster
	QSETF(G->self, fld::ad_movespeed, 533944, 0.0f);
	// if (self.wait < 1) self.wait = 2; // impact marker removal time
	if (E(G->self)->wait < 1.0f)
	{
		QSETF(G->self, fld::wait, 533949, 2.0f);
	}
	// self.ad_pain_finished = 0;    // Always reset this
	QSETF(G->self, fld::ad_pain_finished, 533951, 0.0f);
	// self.ad_pain_flinch = 1;    // Always pass flinch test
	QSETF(G->self, fld::ad_pain_flinch, 533953, 1.0f);
	// self.dmg = 0;      // Accumulated damage per frame
	QSETF(G->self, fld::dmg, 533955, 0.0f);
	// self.ad_attack_finished = ad_LARGE_TIMER; // Reset timer for checks
	QSETF(G->self, fld::ad_attack_finished, 533957, G->ad_LARGE_TIMER);
	// self.view_ofs = '0 0 24';   // Default monster offset
	QSETV3(G->self, fld::view_ofs, 533959, glm::vec3(0.0f, 0.0f, 24.0f));
	// self.takedamage = ad_DAMAGE_AIM;  // Always take damage
	QSETF(G->self, fld::takedamage, 533961, G->VR_ATT_DAGGER_);
	// ad_monster_bbox();      // Setup bounding box
	qc::ad_monster_bbox();
	// setmodel(self, self.mdl);   // Display model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Update bbox
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.ad_attachment = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_attachment, 533972, I(OFS_RETURN));
	// self.ad_attachment.solid = ad_SOLID_NOT;
	QSETF(E(G->self)->ad_attachment, fld::solid, 533975, 0.0f);
	// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
	QSETF(E(G->self)->ad_attachment, fld::movetype, 533978, 0.0f);
	// setmodel(self.ad_attachment, self.ad_headmdl);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(G->self)->ad_headmdl));
	// setorigin(self.ad_attachment, self.origin-self.view_ofs);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin - E(G->self)->view_ofs);
	// self.ad_attachment.alpha = 0.3;
	QSETF(E(G->self)->ad_attachment, fld::alpha, 533990, 0.300000012f);
	// if (self.t_width) {
	if (E(G->self)->t_width != 0.0f)
	{
		// self.noise = "progs/targd_hull2.mdl";
		QSETI(G->self, fld::noise, 533995, QSTR(68587, "progs/targd_hull2.mdl"));
		// precache_model(self.noise);
		QBUILTIN(qb::precache_model, QF(E(G->self)->noise));
		// self.ad_attachment2 = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment2, 534000, I(OFS_RETURN));
		// self.ad_attachment2.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment2, fld::solid, 534003, 0.0f);
		// self.ad_attachment2.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment2, fld::movetype, 534006, 0.0f);
		// setmodel(self.ad_attachment2, self.noise);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment2), QF(E(G->self)->noise));
		// setorigin(self.ad_attachment2, self.origin-self.view_ofs);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment2), E(G->self)->origin - E(G->self)->view_ofs);
		// self.ad_attachment2.alpha = 0.15;
		QSETF(E(G->self)->ad_attachment2, fld::alpha, 534018, 0.150000006f);
	}
	// self.ad_th_pain = ad_misc_targetdummy_pain;
	QSETI(G->self, fld::ad_th_pain, 534020, G->ad_misc_targetdummy_pain);
	// self.ad_th_stand = ad_misc_targetdummy_stand;
	QSETI(G->self, fld::ad_th_stand, 534022, G->ad_misc_targetdummy_stand);
	// self.ad_th_walk = ad_misc_targetdummy_stand;
	QSETI(G->self, fld::ad_th_walk, 534024, G->ad_misc_targetdummy_stand);
	// self.ad_th_run = ad_misc_targetdummy_stand;
	QSETI(G->self, fld::ad_th_run, 534026, G->ad_misc_targetdummy_stand);
	// self.ad_th_melee = ad_misc_targetdummy_stand;
	QSETI(G->self, fld::ad_th_melee, 534028, G->ad_misc_targetdummy_stand);
	// self.think = self.ad_th_stand;
	QSETI(G->self, fld::think, 534031, E(G->self)->ad_th_stand);
	// self.nextthink = time + 0.5 + random();
	t0 = QI(G->time + 0.5f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 534036, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_targetdummy.qc:289
void ad_misc_targetnumber_dispno ()
{
	QCPP_ENTERF(11362, 4);
	float ad_str_counter, ad_str_pow, ad_str_result, ad_str_low;
	int t0;
	// ad_str_counter = self.pos1_x;  // Upper number length
	ad_str_counter = E(G->self)->pos1.x;
	// ad_str_pow = ad_mathlib_powbit(self.pos1_x,10);// Setup initial base 10 power for checking
	ad_str_pow = qc::ad_mathlib_powbit(E(G->self)->pos1.x, 10.0f);
	// self.count = fabs(self.count);
	F(OFS_RETURN) = qbi::fabs(E(G->self)->count);
	QSETF(G->self, fld::count, 534046, F(OFS_RETURN));
	// if (self.count > ad_str_pow)
	if (E(G->self)->count > ad_str_pow)
	{
		// self.count = ad_mathlib_truncate(self.count, self.pos1_x, self.pos1_y);
		F(OFS_RETURN) = qc::ad_mathlib_truncate(E(G->self)->count, E(G->self)->pos1.x, E(G->self)->pos1.y);
		QSETF(G->self, fld::count, 534055, F(OFS_RETURN));
	}
	// while(ad_str_counter > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_str_counter > 0.0f)) break;
		// ad_str_pow = ad_str_pow / 10;
		ad_str_pow = ad_str_pow / 10.0f;
		// ad_str_result = ad_mathlib_divisible(self.count, ad_str_pow);
		ad_str_result = qc::ad_mathlib_divisible(E(G->self)->count, ad_str_pow);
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
		switch (qcpp_case(ad_str_counter))
		{
		case 4:
			QSETF(E(G->self)->ad_tno8, fld::skin, 534073, ad_str_result);
			// else if (ad_str_counter == 3) self.ad_tno7.skin = ad_str_result;
			break;
		case 3:
			QSETF(E(G->self)->ad_tno7, fld::skin, 534079, ad_str_result);
			// else if (ad_str_counter == 2) self.ad_tno6.skin = ad_str_result;
			break;
		case 2:
			QSETF(E(G->self)->ad_tno6, fld::skin, 534085, ad_str_result);
			// else if (ad_str_counter == 1) self.ad_tno5.skin = ad_str_result;
			break;
		case 1:
			QSETF(E(G->self)->ad_tno5, fld::skin, 534091, ad_str_result);
			break;
		}
		// self.count = self.count - (ad_str_result * ad_str_pow);
		t0 = QI(E(G->self)->count - (ad_str_result * ad_str_pow));
		QSETF(G->self, fld::count, 534096, QF(t0));
		// ad_str_counter = ad_str_counter - 1;
		ad_str_counter = ad_str_counter - 1.0f;
	}
	// }
	// ad_str_low = ad_str_counter = self.pos1_y;
	ad_str_counter = E(G->self)->pos1.y;
	ad_str_low = ad_str_counter;
	// ad_str_pow = ad_mathlib_powbit(self.pos1_y,10);
	ad_str_pow = qc::ad_mathlib_powbit(E(G->self)->pos1.y, 10.0f);
	// while (ad_str_low > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_str_low > 0.0f)) break;
		// self.count = self.count * 10;
		QSETF(G->self, fld::count, 534110, E(G->self)->count * 10.0f);
		// ad_str_low = ad_str_low - 1;
		ad_str_low = ad_str_low - 1.0f;
	}
	// }
	// while(ad_str_counter > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_str_counter > 0.0f)) break;
		// ad_str_pow = ad_str_pow / 10;
		ad_str_pow = ad_str_pow / 10.0f;
		// ad_str_result = ad_mathlib_divisible(self.count, ad_str_pow);
		ad_str_result = qc::ad_mathlib_divisible(E(G->self)->count, ad_str_pow);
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
		switch (qcpp_case(ad_str_counter))
		{
		case 3:
			QSETF(E(G->self)->ad_tno3, fld::skin, 534130, ad_str_result);
			// else if (ad_str_counter == 2) self.ad_tno2.skin = ad_str_result;
			break;
		case 2:
			QSETF(E(G->self)->ad_tno2, fld::skin, 534136, ad_str_result);
			// else if (ad_str_counter == 1) self.ad_tno1.skin = ad_str_result;
			break;
		case 1:
			QSETF(E(G->self)->ad_tno1, fld::skin, 534142, ad_str_result);
			break;
		}
		// self.count = self.count - (ad_str_result * ad_str_pow);
		t0 = QI(E(G->self)->count - (ad_str_result * ad_str_pow));
		QSETF(G->self, fld::count, 534147, QF(t0));
		// ad_str_counter = ad_str_counter - 1;
		ad_str_counter = ad_str_counter - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_targetdummy.qc:356
void ad_misc_targetnumber_use ()
{
	QCPP_ENTERF(11363, 2);
	// self.count = fabs(other.ad_targetnumber);
	F(OFS_RETURN) = qbi::fabs(E(G->other)->ad_targetnumber);
	QSETF(G->self, fld::count, 534154, F(OFS_RETURN));
	// ad_misc_targetnumber_dispno();
	qc::ad_misc_targetnumber_dispno();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_targetdummy.qc:364
int ad_misc_targetnumber_spawn (float ad_offset, float ad_startno)
{
	QCPP_ENTERF(11364, 1);
	int ad_tnoent;
	// ad_tnoent = spawn();
	ad_tnoent = QBUILTINI(qb::spawn);
	// ad_tnoent.ad_classtype = ad_CT_TARGETNUMBER;
	QSETF(ad_tnoent, fld::ad_classtype, 534160, G->ad_CT_TARGETNUMBER);
	// ad_tnoent.solid = ad_SOLID_NOT;
	QSETF(ad_tnoent, fld::solid, 534162, 0.0f);
	// ad_tnoent.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_tnoent, fld::movetype, 534164, 0.0f);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// setmodel(ad_tnoent, self.mdl);
	QBUILTIN(qb::setmodel, ad_tnoent, QF(E(G->self)->mdl));
	// setorigin(ad_tnoent, self.origin + (v_right * (self.waitmin * ad_offset)) );
	QBUILTIN(qb::setorigin, ad_tnoent, E(G->self)->origin + (G->v_right * (E(G->self)->waitmin * ad_offset)));
	// setsize(ad_tnoent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_tnoent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_tnoent.skin = ad_startno;
	QSETF(ad_tnoent, fld::skin, 534183, ad_startno);
	// ad_tnoent.angles = self.angles;
	QSETV3(ad_tnoent, fld::angles, 534186, E(G->self)->angles);
	// return ad_tnoent;
	return QRET(ad_tnoent);
}

// ad/ad_misc_targetdummy.qc:381
void ad_misc_targetnumber ()
{
	QCPP_ENTERF(11365, 3);
	int t1 = I(86457); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.mdl == "") self.mdl = "progs/misc_digit.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53418, "")))
	{
		QSETI(G->self, fld::mdl, 534192, QSTR(68588, "progs/misc_digit.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_TARGETNUMBER;
	QSETF(G->self, fld::ad_classtype, 534196, G->ad_CT_TARGETNUMBER);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 534198, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 534200, 0.0f);
	// if (self.waitmin <= 0) self.waitmin = 8;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 534205, 8.0f);
	}
	// if (self.cnt > 0) self.count = self.cnt;
	if (E(G->self)->cnt > 0.0f)
	{
		t1 = QCPP_ADDRESS(G->self, fld::count, 534211);
		QCPP_STOREP(t1, QI(E(G->self)->cnt));
	}
	// if (self.pos1_x > 4 || self.pos1_y > 3) {
	t0 = QI(E(G->self)->pos1.x > 4.0f);
	if (!t0)
	{
		t1 = QI(E(G->self)->pos1.y > 3.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// dprint("\b[MISCNUM]\b pos1 limited to '4 3 0'\n");
		QBUILTIN(qb::dprint, QSTR(68589, "......... pos1 limited to '4 3 0'\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
	}
	// if (self.pos1_y > 0) {
	if (E(G->self)->pos1.y > 0.0f)
	{
		// if (self.pos1_y == 1)
		if (E(G->self)->pos1.y == 1.0f)
		{
			// self.ad_tno1 = ad_misc_targetnumber_spawn(0, 0);
			I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(0.0f, 0.0f);
			QSETI(G->self, fld::ad_tno1, 534234, I(OFS_RETURN));
			// else if (self.pos1_y == 2) {
		}
		else if (E(G->self)->pos1.y == 2.0f)
		{
			// self.ad_tno1 = ad_misc_targetnumber_spawn(0, 0);
			I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(0.0f, 0.0f);
			QSETI(G->self, fld::ad_tno1, 534243, I(OFS_RETURN));
			// self.ad_tno2 = ad_misc_targetnumber_spawn(1, 0);
			I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(1.0f, 0.0f);
			QSETI(G->self, fld::ad_tno2, 534248, I(OFS_RETURN));
			// else {
			// self.pos1_y = 3;
		}
		else
		{
			QSETF(G->self, fld::pos1_y, 534251, 3.0f);
			// self.ad_tno1 = ad_misc_targetnumber_spawn(0, 0);
			I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(0.0f, 0.0f);
			QSETI(G->self, fld::ad_tno1, 534256, I(OFS_RETURN));
			// self.ad_tno2 = ad_misc_targetnumber_spawn(1, 0);
			I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(1.0f, 0.0f);
			QSETI(G->self, fld::ad_tno2, 534261, I(OFS_RETURN));
			// self.ad_tno3 = ad_misc_targetnumber_spawn(2, 0);
			I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(2.0f, 0.0f);
			QSETI(G->self, fld::ad_tno3, 534266, I(OFS_RETURN));
			// self.ad_tno4 = ad_misc_targetnumber_spawn(self.pos1_y, 10);
		}
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.y, 10.0f);
		QSETI(G->self, fld::ad_tno4, 534271, I(OFS_RETURN));
		// self.pos1_z = self.pos1_y +1;
		QSETF(G->self, fld::pos1_z, 534275, E(G->self)->pos1.y + 1.0f);
		// else self.pos1_z = 0;
	}
	else
	{
		QSETF(G->self, fld::pos1_z, 534278, 0.0f);
		// if (self.pos1_x < 1) self.pos1_x = 1;
	}
	if (E(G->self)->pos1.x < 1.0f)
	{
		QSETF(G->self, fld::pos1, 534283, 1.0f);
	}
	// if (self.pos1_x == 1)
	switch (qcpp_case(E(G->self)->pos1.x))
	{
	case 1:
		// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z, 0.0f);
		QSETI(G->self, fld::ad_tno5, 534291, I(OFS_RETURN));
		// else if (self.pos1_x == 2) {
		break;
	case 2:
		// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z, 0.0f);
		QSETI(G->self, fld::ad_tno5, 534300, I(OFS_RETURN));
		// self.ad_tno6 = ad_misc_targetnumber_spawn(self.pos1_z+1, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z + 1.0f, 0.0f);
		QSETI(G->self, fld::ad_tno6, 534306, I(OFS_RETURN));
		// else if (self.pos1_x == 3) {
		break;
	case 3:
		// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z, 0.0f);
		QSETI(G->self, fld::ad_tno5, 534315, I(OFS_RETURN));
		// self.ad_tno6 = ad_misc_targetnumber_spawn(self.pos1_z+1, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z + 1.0f, 0.0f);
		QSETI(G->self, fld::ad_tno6, 534321, I(OFS_RETURN));
		// self.ad_tno7 = ad_misc_targetnumber_spawn(self.pos1_z+2, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z + 2.0f, 0.0f);
		QSETI(G->self, fld::ad_tno7, 534327, I(OFS_RETURN));
		// else {
		// self.pos1_x = 4;
		break;
	default:
		QSETF(G->self, fld::pos1, 534330, 4.0f);
		// self.ad_tno5 = ad_misc_targetnumber_spawn(self.pos1_z, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z, 0.0f);
		QSETI(G->self, fld::ad_tno5, 534335, I(OFS_RETURN));
		// self.ad_tno6 = ad_misc_targetnumber_spawn(self.pos1_z+1, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z + 1.0f, 0.0f);
		QSETI(G->self, fld::ad_tno6, 534341, I(OFS_RETURN));
		// self.ad_tno7 = ad_misc_targetnumber_spawn(self.pos1_z+2, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z + 2.0f, 0.0f);
		QSETI(G->self, fld::ad_tno7, 534347, I(OFS_RETURN));
		// self.ad_tno8 = ad_misc_targetnumber_spawn(self.pos1_z+3, 0);
		I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn(E(G->self)->pos1.z + 3.0f, 0.0f);
		QSETI(G->self, fld::ad_tno8, 534353, I(OFS_RETURN));
		// if (self.targetname != "") self.use = ad_misc_targetnumber_use;
		break;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53418, ""))))
	{
		QSETI(G->self, fld::use, 534358, G->ad_misc_targetnumber_use);
	}
	// if (self.cnt > 0) ad_misc_targetnumber_dispno();
	if (E(G->self)->cnt > 0.0f)
	{
		qc::ad_misc_targetnumber_dispno();
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_misc_targetdummy_trigger ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetdummy_trigger (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_misc_targetdummy_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetdummy_stand ();
	QCPP_DONEG();
}
void ad_misc_targetdummy_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetdummy_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_misc_targetdummy ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetdummy ();
	QCPP_DONEG();
}
void ad_misc_targetnumber_dispno ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetnumber_dispno ();
	QCPP_DONEG();
}
void ad_misc_targetnumber_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetnumber_use ();
	QCPP_DONEG();
}
void ad_misc_targetnumber_spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_misc_targetnumber_spawn (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_misc_targetnumber ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_targetnumber ();
	QCPP_DONEG();
}
} // namespace qct
