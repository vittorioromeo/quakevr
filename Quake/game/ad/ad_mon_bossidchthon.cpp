// ad_mon_bossidchthon.cpp -- the game code of QuakeC's ad/ad_mon_bossidchthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossidchthon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_func.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossidchthon.h"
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
constexpr int classname = 28;
constexpr int target = 90;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_idchthon_tracking = 18526;
constexpr int ad_idchthon_idle1 = 18527;
constexpr int ad_idchthon_idle2 = 18528;
constexpr int ad_idchthon_idle3 = 18529;
constexpr int ad_idchthon_idle4 = 18530;
constexpr int ad_idchthon_idle5 = 18531;
constexpr int ad_idchthon_idle6 = 18532;
constexpr int ad_idchthon_idle7 = 18533;
constexpr int ad_idchthon_idle8 = 18534;
constexpr int ad_idchthon_idle9 = 18535;
constexpr int ad_idchthon_idle10 = 18536;
constexpr int ad_idchthon_idle11 = 18537;
constexpr int ad_idchthon_idle12 = 18538;
constexpr int ad_idchthon_idle13 = 18539;
constexpr int ad_idchthon_idle14 = 18540;
constexpr int ad_idchthon_idle15 = 18541;
constexpr int ad_idchthon_idle16 = 18542;
constexpr int ad_idchthon_idle17 = 18543;
constexpr int ad_idchthon_idle18 = 18544;
constexpr int ad_idchthon_idle19 = 18545;
constexpr int ad_idchthon_idle20 = 18546;
constexpr int ad_idchthon_idle21 = 18547;
constexpr int ad_idchthon_idle22 = 18548;
constexpr int ad_idchthon_idle23 = 18549;
constexpr int ad_idchthon_idle24 = 18550;
constexpr int ad_idchthon_idle25 = 18551;
constexpr int ad_idchthon_idle26 = 18552;
constexpr int ad_idchthon_idle27 = 18553;
constexpr int ad_idchthon_idle28 = 18554;
constexpr int ad_idchthon_idle29 = 18555;
constexpr int ad_idchthon_idle30 = 18556;
constexpr int ad_idchthon_idle31 = 18557;
constexpr int ad_idchthon_missile = 18558;
constexpr int ad_idchthon_face = 18559;
constexpr int ad_idchthon_missile1 = 18560;
constexpr int ad_idchthon_missile2 = 18561;
constexpr int ad_idchthon_missile3 = 18562;
constexpr int ad_idchthon_missile4 = 18563;
constexpr int ad_idchthon_missile5 = 18564;
constexpr int ad_idchthon_missile6 = 18565;
constexpr int ad_idchthon_missile7 = 18566;
constexpr int ad_idchthon_missile8 = 18567;
constexpr int ad_idchthon_missile9 = 18568;
constexpr int ad_idchthon_missile10 = 18569;
constexpr int ad_idchthon_missile11 = 18570;
constexpr int ad_idchthon_missile12 = 18571;
constexpr int ad_idchthon_missile13 = 18572;
constexpr int ad_idchthon_missile14 = 18573;
constexpr int ad_idchthon_missile15 = 18574;
constexpr int ad_idchthon_missile16 = 18575;
constexpr int ad_idchthon_missile17 = 18576;
constexpr int ad_idchthon_missile18 = 18577;
constexpr int ad_idchthon_missile19 = 18578;
constexpr int ad_idchthon_missile20 = 18579;
constexpr int ad_idchthon_missile21 = 18580;
constexpr int ad_idchthon_missile22 = 18581;
constexpr int ad_idchthon_missile23 = 18582;
constexpr int ad_idchthon_rise1 = 18583;
constexpr int ad_idchthon_rise2 = 18584;
constexpr int ad_idchthon_rise3 = 18585;
constexpr int ad_idchthon_rise4 = 18586;
constexpr int ad_idchthon_rise5 = 18587;
constexpr int ad_idchthon_rise6 = 18588;
constexpr int ad_idchthon_rise7 = 18589;
constexpr int ad_idchthon_rise8 = 18590;
constexpr int ad_idchthon_rise9 = 18591;
constexpr int ad_idchthon_rise10 = 18592;
constexpr int ad_idchthon_rise11 = 18593;
constexpr int ad_idchthon_rise12 = 18594;
constexpr int ad_idchthon_rise13 = 18595;
constexpr int ad_idchthon_rise14 = 18596;
constexpr int ad_idchthon_rise15 = 18597;
constexpr int ad_idchthon_rise16 = 18598;
constexpr int ad_idchthon_rise17 = 18599;
constexpr int ad_idchthon_awake = 18600;
constexpr int ad_idchthon_shocka1 = 18601;
constexpr int ad_idchthon_shocka2 = 18602;
constexpr int ad_idchthon_shocka3 = 18603;
constexpr int ad_idchthon_shocka4 = 18604;
constexpr int ad_idchthon_shocka5 = 18605;
constexpr int ad_idchthon_shocka6 = 18606;
constexpr int ad_idchthon_shocka7 = 18607;
constexpr int ad_idchthon_shocka8 = 18608;
constexpr int ad_idchthon_shocka9 = 18609;
constexpr int ad_idchthon_shocka10 = 18610;
constexpr int ad_idchthon_shockb1 = 18611;
constexpr int ad_idchthon_shockb2 = 18612;
constexpr int ad_idchthon_shockb3 = 18613;
constexpr int ad_idchthon_shockb4 = 18614;
constexpr int ad_idchthon_shockb5 = 18615;
constexpr int ad_idchthon_shockb6 = 18616;
constexpr int ad_idchthon_shockb7 = 18617;
constexpr int ad_idchthon_shockb8 = 18618;
constexpr int ad_idchthon_shockb9 = 18619;
constexpr int ad_idchthon_shockb10 = 18620;
constexpr int ad_idchthon_shockc1 = 18621;
constexpr int ad_idchthon_shockc2 = 18622;
constexpr int ad_idchthon_shockc3 = 18623;
constexpr int ad_idchthon_shockc4 = 18624;
constexpr int ad_idchthon_shockc5 = 18625;
constexpr int ad_idchthon_shockc6 = 18626;
constexpr int ad_idchthon_shockc7 = 18627;
constexpr int ad_idchthon_shockc8 = 18628;
constexpr int ad_idchthon_shockc9 = 18629;
constexpr int ad_idchthon_shockc10 = 18630;
constexpr int ad_lightning_fire = 18631;
constexpr int ad_lightning_use = 18632;
constexpr int ad_idchthon_death1 = 18633;
constexpr int ad_idchthon_death2 = 18634;
constexpr int ad_idchthon_death3 = 18635;
constexpr int ad_idchthon_death4 = 18636;
constexpr int ad_idchthon_death5 = 18637;
constexpr int ad_idchthon_death6 = 18638;
constexpr int ad_idchthon_death7 = 18639;
constexpr int ad_idchthon_death8 = 18640;
constexpr int ad_idchthon_death9 = 18641;
constexpr int ad_idchthon_death10 = 18642;
constexpr int ad_monster_boss = 18643;
constexpr int ad_event_lightning = 18644;
constexpr int ad_teleporttrain_target = 18645;
constexpr int ad_teleporttrain_next = 18646;
constexpr int ad_misc_teleporttrain = 18647;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chthon_attack1_wav {69985}; // "chthon/attack1.wav"
constexpr game::StrImm chthon_death1_wav {69990}; // "chthon/death1.wav"
constexpr game::StrImm chthon_lavasplash_wav {69986}; // "chthon/lavasplash.wav"
constexpr game::StrImm chthon_pain1_wav {69989}; // "chthon/pain1.wav"
constexpr game::StrImm chthon_sight1_wav {69991}; // "chthon/sight1.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm lightning {55236}; // "lightning"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm missing_lightning_targets_nl {69987}; // "........ missing lightning targets\n"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_mon_bosschthon_mdl {69988}; // "progs/mon_bosschthon.mdl"
constexpr game::StrImm progs_teleport_mdl {56773}; // "progs/teleport.mdl"
constexpr game::StrImm tr_bosschthon {69998}; // "TR_BOSSCHTHON"
constexpr game::StrImm was_blown_apart_by_chthon_nl {69999}; // " was blown apart by Chthon\n"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossidchthon.qc:36
void ad_idchthon_tracking ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_tracking);
	// if (!self.enemy) {
	if (!E (G->self)->enemy)
	{
		// self.enemy = find(world, classname, "player");
		game::self ().set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
		// if (!self.enemy) self.enemy = world;
		if (!E (G->self)->enemy)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E (E (G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E (E (G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	// if (self.enemy) self.ad_th_missile();
	if (E (G->self)->enemy)
	{
		QCALLD (E (G->self)->ad_th_missile);
	}
	// };
}

// ad/ad_mon_bossidchthon.qc:88
void ad_idchthon_missile (glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile);
	float ad_projlen;
	int t2 = I (86474); // (read before written on a path: the VM's slot)
	int t1;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy || self.enemy.health < 1 ||
	t1 = QI (QCPP_ENOT (E (G->self)->enemy));
	if (!t1)
	{
		t2 = QI (E (E (G->self)->enemy)->health < 1.0f);
	}
	t1 = QI (QF (t1) || QF (t2));
	// ad_intermission_running > 0 || ad_cinematic_running > 0) {
	t1 = QI (QF (t1) || (G->ad_intermission_running > 0.0f));
	if (QF (t1) || (G->ad_cinematic_running > 0.0f))
	{
		// self.ad_th_stand();
		QCALLD (E (G->self)->ad_th_stand);
		// return;
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "chthon/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::chthon_attack1_wav, 1.0f, G->TRUE_);
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = bi::vectoangles (E (E (G->self)->enemy)->origin - E (G->self)->origin);
	// makevectors (ad_offang);
	bi::makevectors (ad_offang);
	// ad_org = self.origin + ad_orgofs_x*v_forward + ad_orgofs_y*v_right + ad_orgofs_z*'0 0 1';
	v0 = E (G->self)->origin + (ad_orgofs.x * G->v_forward);
	v0 = v0 + (ad_orgofs.y * G->v_right);
	ad_org = v0 + (ad_orgofs.z * glm::vec3 (0.0f, 0.0f, 1.0f));
	// self.ad_attack_speed = 300;
	game::self ().set (&qfields::ad_attack_speed, 300.0f);
	// if (ad_skill > ad_SKILL_NORMAL) {
	if (G->ad_skill > G->TRUE_)
	{
		// ad_projlen = vlen(self.enemy.origin - ad_org) / self.ad_attack_speed;
		ad_projlen = qbi::vlen (E (E (G->self)->enemy)->origin - ad_org) / E (G->self)->ad_attack_speed;
		// ad_vec = self.enemy.velocity;
		ad_vec = E (E (G->self)->enemy)->velocity;
		// ad_vec_z = 0;
		ad_vec.z = 0.0f;
		// ad_mdest = self.enemy.origin + ad_projlen * ad_vec;
		ad_mdest = E (E (G->self)->enemy)->origin + (ad_projlen * ad_vec);
		// else ad_mdest = self.enemy.origin;
	}
	else
	{
		ad_mdest = E (E (G->self)->enemy)->origin;
		// ad_dir = normalize (ad_mdest - ad_org);
	}
	ad_dir = qbi::normalize (ad_mdest - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand (100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_LAVA, self.ad_attack_speed);
	qc::ad_Launch_Missile (game::self (), ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_LAVA, E (G->self)->ad_attack_speed);
	// };
}

// ad/ad_mon_bossidchthon.qc:129
void ad_idchthon_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_face);
	// if (!self.enemy) {
	if (!self->enemy)
	{
		// self.enemy = find(world, classname, "player");
		self.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
		// if (!self.enemy) self.enemy = world;
		if (!self->enemy)
		{
			self.set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E (self->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E (self->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E (self->enemy)->health < 1.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	// if (self.enemy) ad_ai_face();
	if (self->enemy)
	{
		qc::ad_ai_face (self);
	}
	// };
}

// ad/ad_mon_bossidchthon.qc:173
static void ad_idchthon_rise2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_idchthon_rise2 =[ $rise2, ad_idchthon_rise3 ] {
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_sight_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (600736, 5, qct::sound);
}

// ad/ad_mon_bossidchthon.qc:193
void ad_idchthon_awake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_awake);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// if (ad_skill == ad_SKILL_EASY) self.health = 1;
	if (G->ad_skill == G->cVR_OffHand)
	{
		self.set (&qfields::health, 1.0f);
		// else self.health = 3;
	}
	else
	{
		self.set (&qfields::health, 3.0f);
		// self.enemy = ad_activator;
	}
	self.set (&qfields::enemy, G->ad_activator);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
	if (G->ad_ext_dppart != 0.0f)
	{
		self.set (&qfields::ad_traileffectnum, bi::particleeffectnum (self->ad_dpp_name));
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// sound (self, ad_CHAN_WEAPON, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::chthon_lavasplash_wav, 1.0f, G->TRUE_);
	// ad_idchthon_rise1 ();
	game::playFrame (G->ad_idchthon_rise1);
	// };
}

// ad/ad_mon_bossidchthon.qc:258
void ad_lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lightning_fire);
	glm::vec3 ad_p1, ad_p2, v0;
	// if (time >= ad_lightning_end) {
	if (G->time >= G->ad_lightning_end)
	{
		// self = ad_le1;
		G->self = G->ad_le1;
		// ad_func_door_go_down ();
		qc::ad_func_door_go_down (game::self ());
		// self = ad_le2;
		G->self = G->ad_le2;
		// ad_func_door_go_down ();
		qc::ad_func_door_go_down (game::self ());
		// return;
		return;
	}
	// ad_p1 = (ad_le1.mins + ad_le1.maxs) * 0.5;
	ad_p1 = (E (G->ad_le1)->mins + E (G->ad_le1)->maxs) * 0.5f;
	// ad_p1_z = ad_le1.absmin_z - 16;
	ad_p1.z = E (G->ad_le1)->absmin.z - 16.0f;
	// ad_p2 = (ad_le2.mins + ad_le2.maxs) * 0.5;
	ad_p2 = (E (G->ad_le2)->mins + E (G->ad_le2)->maxs) * 0.5f;
	// ad_p2_z = ad_le2.absmin_z - 16;
	ad_p2.z = E (G->ad_le2)->absmin.z - 16.0f;
	// ad_p2 = ad_p2 - normalize(ad_p2-ad_p1)*100;
	v0 = qbi::normalize (ad_p2 - ad_p1) * 100.0f;
	ad_p2 = ad_p2 - v0;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_lightning_fire;
	game::self ().set (&qfields::think, G->ad_lightning_fire);
	// WriteByte (ad_MSG_ALL, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyone (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_ALL, ad_TE_LIGHTNING3);
	qc::WriteByte (to::everyone (), G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity (ad_MSG_ALL, world); WriteByte (ad_MSG_ALL, 0);
	qc::WriteEntity (to::everyone (), G->world);
	qc::WriteByte (to::everyone (), 0.0f);
	// WriteCoord (ad_MSG_ALL, ad_p1_x);
	qc::WriteCoord (to::everyone (), ad_p1.x);
	// WriteCoord (ad_MSG_ALL, ad_p1_y);
	qc::WriteCoord (to::everyone (), ad_p1.y);
	// WriteCoord (ad_MSG_ALL, ad_p1_z);
	qc::WriteCoord (to::everyone (), ad_p1.z);
	// WriteCoord (ad_MSG_ALL, ad_p2_x);
	qc::WriteCoord (to::everyone (), ad_p2.x);
	// WriteCoord (ad_MSG_ALL, ad_p2_y);
	qc::WriteCoord (to::everyone (), ad_p2.y);
	// WriteCoord (ad_MSG_ALL, ad_p2_z);
	qc::WriteCoord (to::everyone (), ad_p2.z);
	// };
}

// ad/ad_mon_bossidchthon.qc:295
void ad_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lightning_use);
	float t0, t1;
	// if (ad_lightning_end >= time + 1) return;
	if (G->ad_lightning_end >= (G->time + 1.0f))
	{
		return;
	}
	// ad_le1 = find( world, target, "lightning");
	G->ad_le1 = Ent (bi::find (G->world, fld::target, qstr::lightning).ofs ());
	// ad_le2 = find( ad_le1, target, "lightning");
	G->ad_le2 = Ent (bi::find (G->ad_le1, fld::target, qstr::lightning).ofs ());
	// if (!ad_le1 || !ad_le2) {
	t1 = QCPP_ENOT (G->ad_le2);
	if (QCPP_ENOT (G->ad_le1) || t1)
	{
		// dprint ("\b[CHTHON]\b missing lightning targets\n");
		bi::dprint (qstr::missing_lightning_targets_nl);
		// return;
		return;
	}
	// (ad_le1.state != ad_STATE_TOP && ad_le1.state != ad_STATE_BOTTOM)
	t0 = E (G->ad_le1)->state != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (G->ad_le1)->state != G->TRUE_;
	}
	t0 = t0 && t1;
	// || (ad_le2.state != ad_STATE_TOP && ad_le2.state != ad_STATE_BOTTOM)
	if (!QI (t0))
	{
		t1 = E (G->ad_le2)->state != G->cVR_OffHand && E (G->ad_le2)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	// || (ad_le1.state != ad_le2.state) )
	if (!QI (t0))
	{
		t1 = E (G->ad_le1)->state != E (G->ad_le2)->state;
	}
	if (t0 || t1)
	{
		// { return; }
		return;
	}
	// ad_le1.nextthink = -1;
	G->ad_le1.set (&qfields::nextthink, -1.0f);
	// ad_le2.nextthink = -1;
	G->ad_le2.set (&qfields::nextthink, -1.0f);
	// ad_lightning_end = time + 1;
	G->ad_lightning_end = G->time + 1.0f;
	// sound (self, ad_CHAN_VOICE, "misc/power.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// ad_lightning_fire ();
	qc::ad_lightning_fire ();
	// self = find (world, classname, "monster_boss");
	G->self = Ent (bi::find (G->world, fld::classname, qstr::monster_boss).ofs ());
	// if (!self) return;
	if (!G->self)
	{
		return;
	}
	// self.enemy = ad_activator;
	game::self ().set (&qfields::enemy, G->ad_activator);
	// if (ad_le1.state == ad_STATE_TOP && self.health > 0) {
	if (E (G->ad_le1)->state == G->cVR_OffHand && E (G->self)->health > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E (G->self)->health - 1.0f);
		// if (self.health >= 2) ad_idchthon_shocka1();
		if (E (G->self)->health >= 2.0f)
		{
			game::playFrame (G->ad_idchthon_shocka1);
			// };
			return;
		}
		// else if (self.health == 1) ad_idchthon_shockb1();
		if (E (G->self)->health == 1.0f)
		{
			game::playFrame (G->ad_idchthon_shockb1);
			// };
			return;
		}
		// else if (self.health == 0) ad_idchthon_shockc1();
		if (E (G->self)->health == 0.0f)
		{
			game::playFrame (G->ad_idchthon_shockc1);
		}
		// };
	}
}

// ad/ad_mon_bossidchthon.qc:334
static void ad_idchthon_death1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_idchthon_death1 = [$death1, ad_idchthon_death2] {
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->ad_death_sound.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 1.0f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (601048, 5, qct::sound);
}

// ad/ad_mon_bossidchthon.qc:343
static void ad_idchthon_death9_act (Ent self)
{
	QCPP_VM ();
	// void() ad_idchthon_death9 = [$death9, ad_idchthon_death10] {
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::chthon_lavasplash_wav, 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// };
}

// ad/ad_mon_bossidchthon.qc:352
static void ad_idchthon_death10_act (Ent)
{
	QCPP_VM ();
	// void() ad_idchthon_death10 = [$death9, ad_idchthon_death10] {
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
	qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	// ad_SUB_UseTargets ();
	qc::ad_SUB_UseTargets ();
	// ad_entity_hide(self);
	qc::ad_entity_hide (G->self);
	// };
}

// ad/ad_mon_bossidchthon.qc:363
void ad_monster_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boss);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_bosschthon_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (ad_MODEL_PROJ_LAVA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_LAVA));
	// precache_sound ("chthon/attack1.wav");
	bi::precache_sound (qstr::chthon_attack1_wav);
	// precache_sound ("weapons/rocket1i.wav");
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound ("misc/power.wav");
	bi::precache_sound (qstr::misc_power_wav);
	// self.ad_pain_sound = "chthon/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::chthon_pain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// self.ad_death_sound = "chthon/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::chthon_death1_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// self.ad_sight_sound = "chthon/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::chthon_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound ("chthon/lavasplash.wav");
	bi::precache_sound (qstr::chthon_lavasplash_wav);
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-80 -80 -24'; // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3 (-80.0f, -80.0f, -24.0f));
	// self.ad_bbmaxs = '80 80 256';
	self.set (&qfields::ad_bbmaxs, glm::vec3 (80.0f, 80.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.health = 3;
	self.set (&qfields::health, 3.0f);
	// self.takedamage = ad_DAMAGE_NO; // Cannot be damaged
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_bouncegrenade = ad_TRUE;  // Grenades bounce off!
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_dpp_name = "TR_BOSSCHTHON";// Lava smoke and sparks
	self.set (&qfields::ad_dpp_name, qstr::tr_bosschthon);
	// self.yaw_speed = 20;   // Fast turner
	self.set (&qfields::yaw_speed, 20.0f);
	// self.ad_deathstring = " was blown apart by Chthon\n";
	self.set (&qfields::ad_deathstring, qstr::was_blown_apart_by_chthon_nl);
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// self.ad_th_stand = ad_idchthon_idle1;
	self.set (&qfields::ad_th_stand, G->ad_idchthon_idle1);
	// self.ad_th_walk = ad_idchthon_idle1;
	self.set (&qfields::ad_th_walk, G->ad_idchthon_idle1);
	// self.ad_th_run = ad_idchthon_idle1;
	self.set (&qfields::ad_th_run, G->ad_idchthon_idle1);
	// self.ad_th_missile = ad_idchthon_missile1;
	self.set (&qfields::ad_th_missile, G->ad_idchthon_missile1);
	// self.ad_classtype = ad_CT_MONIDCHTHON;
	self.set (&qfields::ad_classtype, G->ad_CT_MONIDCHTHON);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_idchthon_awake;
	self.set (&qfields::use, G->ad_idchthon_awake);
	// };
}

// ad/ad_mon_bossidchthon.qc:433
void ad_event_lightning (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_event_lightning);
	// self.use = ad_lightning_use;
	self.set (&qfields::use, G->ad_lightning_use);
	// };
}

// ad/ad_mon_bossidchthon.qc:452
void ad_teleporttrain_target (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_teleporttrain_target);
	glm::vec3 ad_dir, v0;
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.enemy = find (world, targetname, self.target);
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
		// if (self.enemy) {
		if (self->enemy)
		{
			// ad_dir = normalize(self.enemy.origin - self.origin);
			ad_dir = qbi::normalize (E (self->enemy)->origin - self->origin);
			// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
			self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
			// self.velocity = ad_dir * self.speed;
			v0 = ad_dir * self->speed;
			self.set (&qfields::velocity, v0);
			// self.target = self.enemy.target;
			self.set (&qfields::target, E (self->enemy)->target);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// self.think = ad_teleporttrain_next;
			self.set (&qfields::think, G->ad_teleporttrain_next);
			// return;
			return;
		}
		// self.velocity = '0 0 0';
	}
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// };
}

// ad/ad_mon_bossidchthon.qc:478
void ad_teleporttrain_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_teleporttrain_next);
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// self.t_length = vlen(self.enemy.origin - self.origin);
	self.set (&qfields::t_length, qbi::vlen (E (self->enemy)->origin - self->origin));
	// if (self.t_length < 64) ad_teleporttrain_target();
	if (self->t_length < 64.0f)
	{
		qc::ad_teleporttrain_target (self);
		// };
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_teleporttrain_next;
	self.set (&qfields::think, G->ad_teleporttrain_next);
	// };
}

// ad/ad_mon_bossidchthon.qc:493
void ad_misc_teleporttrain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_teleporttrain);
	// self.mdl = "progs/teleport.mdl";
	self.set (&qfields::mdl, qstr::progs_teleport_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.use = ad_teleporttrain_target;
	self.set (&qfields::use, G->ad_teleporttrain_target);
	// self.avelocity = ad_vecrand(50,250,ad_FALSE);
	self.set (&qfields::avelocity, qc::ad_vecrand (50.0f, 250.0f, G->cVR_OffHand));
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// setsize (self, ad_VEC_ORIGIN , ad_VEC_ORIGIN);
	bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (!self.speed) self.speed = 100;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if (self.target == "") {
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
	}
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossidchthon[] = {
	// ad/ad_mon_bossidchthon.qc:54
	{fnum::ad_idchthon_idle1, 17, fnum::ad_idchthon_idle2, [] (Ent) { qc::ad_idchthon_tracking (); }}, // $walk1
	{fnum::ad_idchthon_idle2, 18, fnum::ad_idchthon_idle3}, // $walk2
	{fnum::ad_idchthon_idle3, 19, fnum::ad_idchthon_idle4}, // $walk3
	{fnum::ad_idchthon_idle4, 20, fnum::ad_idchthon_idle5}, // $walk4
	{fnum::ad_idchthon_idle5, 21, fnum::ad_idchthon_idle6}, // $walk5
	{fnum::ad_idchthon_idle6, 22, fnum::ad_idchthon_idle7}, // $walk6
	{fnum::ad_idchthon_idle7, 23, fnum::ad_idchthon_idle8}, // $walk7
	{fnum::ad_idchthon_idle8, 24, fnum::ad_idchthon_idle9}, // $walk8
	{fnum::ad_idchthon_idle9, 25, fnum::ad_idchthon_idle10}, // $walk9
	{fnum::ad_idchthon_idle10, 26, fnum::ad_idchthon_idle11, [] (Ent) { qc::ad_idchthon_tracking (); }}, // $walk10
	{fnum::ad_idchthon_idle11, 27, fnum::ad_idchthon_idle12}, // $walk11
	{fnum::ad_idchthon_idle12, 28, fnum::ad_idchthon_idle13}, // $walk12
	{fnum::ad_idchthon_idle13, 29, fnum::ad_idchthon_idle14}, // $walk13
	{fnum::ad_idchthon_idle14, 30, fnum::ad_idchthon_idle15}, // $walk14
	{fnum::ad_idchthon_idle15, 31, fnum::ad_idchthon_idle16}, // $walk15
	{fnum::ad_idchthon_idle16, 32, fnum::ad_idchthon_idle17}, // $walk16
	{fnum::ad_idchthon_idle17, 33, fnum::ad_idchthon_idle18}, // $walk17
	{fnum::ad_idchthon_idle18, 34, fnum::ad_idchthon_idle19}, // $walk18
	{fnum::ad_idchthon_idle19, 35, fnum::ad_idchthon_idle20}, // $walk19
	{fnum::ad_idchthon_idle20, 36, fnum::ad_idchthon_idle21}, // $walk20
	{fnum::ad_idchthon_idle21, 37, fnum::ad_idchthon_idle22, [] (Ent) { qc::ad_idchthon_tracking (); }}, // $walk21
	{fnum::ad_idchthon_idle22, 38, fnum::ad_idchthon_idle23}, // $walk22
	{fnum::ad_idchthon_idle23, 39, fnum::ad_idchthon_idle24}, // $walk23
	{fnum::ad_idchthon_idle24, 40, fnum::ad_idchthon_idle25}, // $walk24
	{fnum::ad_idchthon_idle25, 41, fnum::ad_idchthon_idle26}, // $walk25
	{fnum::ad_idchthon_idle26, 42, fnum::ad_idchthon_idle27}, // $walk26
	{fnum::ad_idchthon_idle27, 43, fnum::ad_idchthon_idle28}, // $walk27
	{fnum::ad_idchthon_idle28, 44, fnum::ad_idchthon_idle29}, // $walk28
	{fnum::ad_idchthon_idle29, 45, fnum::ad_idchthon_idle30}, // $walk29
	{fnum::ad_idchthon_idle30, 46, fnum::ad_idchthon_idle31}, // $walk30
	{fnum::ad_idchthon_idle31, 47, fnum::ad_idchthon_idle1, [] (Ent) { qc::ad_idchthon_tracking (); }}, // $walk31

	// ad/ad_mon_bossidchthon.qc:147
	{fnum::ad_idchthon_missile1, 57, fnum::ad_idchthon_missile2, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack1
	{fnum::ad_idchthon_missile2, 58, fnum::ad_idchthon_missile3, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack2
	{fnum::ad_idchthon_missile3, 59, fnum::ad_idchthon_missile4, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack3
	{fnum::ad_idchthon_missile4, 60, fnum::ad_idchthon_missile5, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack4
	{fnum::ad_idchthon_missile5, 61, fnum::ad_idchthon_missile6, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack5
	{fnum::ad_idchthon_missile6, 62, fnum::ad_idchthon_missile7, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack6
	{fnum::ad_idchthon_missile7, 63, fnum::ad_idchthon_missile8, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack7
	{fnum::ad_idchthon_missile8, 64, fnum::ad_idchthon_missile9, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack8
	{fnum::ad_idchthon_missile9, 65, fnum::ad_idchthon_missile10, [] (Ent) { qc::ad_idchthon_missile (glm::vec3 (100.0f, 100.0f, 200.0f)); }}, // $attack9
	{fnum::ad_idchthon_missile10, 66, fnum::ad_idchthon_missile11, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack10
	{fnum::ad_idchthon_missile11, 67, fnum::ad_idchthon_missile12, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack11
	{fnum::ad_idchthon_missile12, 68, fnum::ad_idchthon_missile13, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack12
	{fnum::ad_idchthon_missile13, 69, fnum::ad_idchthon_missile14, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack13
	{fnum::ad_idchthon_missile14, 70, fnum::ad_idchthon_missile15, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack14
	{fnum::ad_idchthon_missile15, 71, fnum::ad_idchthon_missile16, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack15
	{fnum::ad_idchthon_missile16, 72, fnum::ad_idchthon_missile17, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack16
	{fnum::ad_idchthon_missile17, 73, fnum::ad_idchthon_missile18, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack17
	{fnum::ad_idchthon_missile18, 74, fnum::ad_idchthon_missile19, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack18
	{fnum::ad_idchthon_missile19, 75, fnum::ad_idchthon_missile20, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack19
	{fnum::ad_idchthon_missile20, 76, fnum::ad_idchthon_missile21, [] (Ent) { qc::ad_idchthon_missile (glm::vec3 (100.0f, -100.0f, 200.0f)); }}, // $attack20
	{fnum::ad_idchthon_missile21, 77, fnum::ad_idchthon_missile22, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack21
	{fnum::ad_idchthon_missile22, 78, fnum::ad_idchthon_missile23, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack22
	{fnum::ad_idchthon_missile23, 79, fnum::ad_idchthon_missile1, [] (Ent self) { qc::ad_idchthon_face (self); }}, // $attack23

	// ad/ad_mon_bossidchthon.qc:172
	{fnum::ad_idchthon_rise1, 0, fnum::ad_idchthon_rise2}, // $rise1
	{fnum::ad_idchthon_rise2, 1, fnum::ad_idchthon_rise3, ad_idchthon_rise2_act}, // $rise2
	{fnum::ad_idchthon_rise3, 2, fnum::ad_idchthon_rise4}, // $rise3
	{fnum::ad_idchthon_rise4, 3, fnum::ad_idchthon_rise5, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise4
	{fnum::ad_idchthon_rise5, 4, fnum::ad_idchthon_rise6}, // $rise5
	{fnum::ad_idchthon_rise6, 5, fnum::ad_idchthon_rise7, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise6
	{fnum::ad_idchthon_rise7, 6, fnum::ad_idchthon_rise8}, // $rise7
	{fnum::ad_idchthon_rise8, 7, fnum::ad_idchthon_rise9, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise8
	{fnum::ad_idchthon_rise9, 8, fnum::ad_idchthon_rise10}, // $rise9
	{fnum::ad_idchthon_rise10, 9, fnum::ad_idchthon_rise11, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise10
	{fnum::ad_idchthon_rise11, 10, fnum::ad_idchthon_rise12}, // $rise11
	{fnum::ad_idchthon_rise12, 11, fnum::ad_idchthon_rise13, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise12
	{fnum::ad_idchthon_rise13, 12, fnum::ad_idchthon_rise14}, // $rise13
	{fnum::ad_idchthon_rise14, 13, fnum::ad_idchthon_rise15, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise14
	{fnum::ad_idchthon_rise15, 14, fnum::ad_idchthon_rise16}, // $rise15
	{fnum::ad_idchthon_rise16, 15, fnum::ad_idchthon_rise17, [] (Ent self) { qc::ad_ai_face (self); }}, // $rise16
	{fnum::ad_idchthon_rise17, 16, fnum::ad_idchthon_missile1}, // $rise17

	// ad/ad_mon_bossidchthon.qc:221
	{fnum::ad_idchthon_shocka1, 80, fnum::ad_idchthon_shocka2}, // $shocka1
	{fnum::ad_idchthon_shocka2, 81, fnum::ad_idchthon_shocka3}, // $shocka2
	{fnum::ad_idchthon_shocka3, 82, fnum::ad_idchthon_shocka4}, // $shocka3
	{fnum::ad_idchthon_shocka4, 83, fnum::ad_idchthon_shocka5}, // $shocka4
	{fnum::ad_idchthon_shocka5, 84, fnum::ad_idchthon_shocka6}, // $shocka5
	{fnum::ad_idchthon_shocka6, 85, fnum::ad_idchthon_shocka7}, // $shocka6
	{fnum::ad_idchthon_shocka7, 86, fnum::ad_idchthon_shocka8}, // $shocka7
	{fnum::ad_idchthon_shocka8, 87, fnum::ad_idchthon_shocka9}, // $shocka8
	{fnum::ad_idchthon_shocka9, 88, fnum::ad_idchthon_shocka10}, // $shocka9
	{fnum::ad_idchthon_shocka10, 89, fnum::ad_idchthon_missile1}, // $shocka10

	// ad/ad_mon_bossidchthon.qc:233
	{fnum::ad_idchthon_shockb1, 90, fnum::ad_idchthon_shockb2}, // $shockb1
	{fnum::ad_idchthon_shockb2, 91, fnum::ad_idchthon_shockb3}, // $shockb2
	{fnum::ad_idchthon_shockb3, 92, fnum::ad_idchthon_shockb4}, // $shockb3
	{fnum::ad_idchthon_shockb4, 93, fnum::ad_idchthon_shockb5}, // $shockb4
	{fnum::ad_idchthon_shockb5, 94, fnum::ad_idchthon_shockb6}, // $shockb5
	{fnum::ad_idchthon_shockb6, 95, fnum::ad_idchthon_shockb7}, // $shockb6
	{fnum::ad_idchthon_shockb7, 90, fnum::ad_idchthon_shockb8}, // $shockb1
	{fnum::ad_idchthon_shockb8, 91, fnum::ad_idchthon_shockb9}, // $shockb2
	{fnum::ad_idchthon_shockb9, 92, fnum::ad_idchthon_shockb10}, // $shockb3
	{fnum::ad_idchthon_shockb10, 93, fnum::ad_idchthon_missile1}, // $shockb4

	// ad/ad_mon_bossidchthon.qc:245
	{fnum::ad_idchthon_shockc1, 96, fnum::ad_idchthon_shockc2}, // $shockc1
	{fnum::ad_idchthon_shockc2, 97, fnum::ad_idchthon_shockc3}, // $shockc2
	{fnum::ad_idchthon_shockc3, 98, fnum::ad_idchthon_shockc4}, // $shockc3
	{fnum::ad_idchthon_shockc4, 99, fnum::ad_idchthon_shockc5}, // $shockc4
	{fnum::ad_idchthon_shockc5, 100, fnum::ad_idchthon_shockc6}, // $shockc5
	{fnum::ad_idchthon_shockc6, 101, fnum::ad_idchthon_shockc7}, // $shockc6
	{fnum::ad_idchthon_shockc7, 102, fnum::ad_idchthon_shockc8}, // $shockc7
	{fnum::ad_idchthon_shockc8, 103, fnum::ad_idchthon_shockc9}, // $shockc8
	{fnum::ad_idchthon_shockc9, 104, fnum::ad_idchthon_shockc10}, // $shockc9
	{fnum::ad_idchthon_shockc10, 105, fnum::ad_idchthon_death1}, // $shockc10

	// ad/ad_mon_bossidchthon.qc:334
	{fnum::ad_idchthon_death1, 48, fnum::ad_idchthon_death2, ad_idchthon_death1_act}, // $death1
	{fnum::ad_idchthon_death2, 49, fnum::ad_idchthon_death3}, // $death2
	{fnum::ad_idchthon_death3, 50, fnum::ad_idchthon_death4}, // $death3
	{fnum::ad_idchthon_death4, 51, fnum::ad_idchthon_death5}, // $death4
	{fnum::ad_idchthon_death5, 52, fnum::ad_idchthon_death6}, // $death5
	{fnum::ad_idchthon_death6, 53, fnum::ad_idchthon_death7}, // $death6
	{fnum::ad_idchthon_death7, 54, fnum::ad_idchthon_death8}, // $death7
	{fnum::ad_idchthon_death8, 55, fnum::ad_idchthon_death9}, // $death8
	{fnum::ad_idchthon_death9, 56, fnum::ad_idchthon_death10, ad_idchthon_death9_act}, // $death9
	{fnum::ad_idchthon_death10, 56, fnum::ad_idchthon_death10, ad_idchthon_death10_act}, // $death9
};
// clang-format on
extern const game::FrameTable ad_mon_bossidchthon_frames {frames_ad_mon_bossidchthon,
                                                          (int)Q_COUNTOF (frames_ad_mon_bossidchthon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_idchthon_tracking ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_tracking ();
	QCPP_DONEG ();
}
void ad_idchthon_missile ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_missile (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_idchthon_face ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_face (game::self ());
	QCPP_DONEG ();
}
void ad_idchthon_awake ()
{
	float* const qg = qcvm->globals;
	qc::ad_idchthon_awake (game::self ());
	QCPP_DONEG ();
}
void ad_lightning_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_lightning_fire ();
	QCPP_DONEG ();
}
void ad_lightning_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_lightning_use ();
	QCPP_DONEG ();
}
void ad_monster_boss ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_boss (game::self ());
	QCPP_DONEG ();
}
void ad_event_lightning ()
{
	float* const qg = qcvm->globals;
	qc::ad_event_lightning (game::self ());
	QCPP_DONEG ();
}
void ad_teleporttrain_target ()
{
	float* const qg = qcvm->globals;
	qc::ad_teleporttrain_target (game::self ());
	QCPP_DONEG ();
}
void ad_teleporttrain_next ()
{
	float* const qg = qcvm->globals;
	qc::ad_teleporttrain_next (game::self ());
	QCPP_DONEG ();
}
void ad_misc_teleporttrain ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_teleporttrain (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
