// vr_mg3_infected.cpp -- the game code of QuakeC's vr_mg3_infected.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_soldier.h"
#include "decls/orig_mon_zombie.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_infected.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int VR_INFECT_ROWS_ = 22171;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Infected_RiseSound = 8489;
constexpr int MG3_Infected_PrecacheZombie = 8490;
constexpr int MG3_Infected_PrecacheFiend = 8491;
constexpr int VR_Infect_PrecacheDog = 8492;
constexpr int VR_Infect_PrecacheKnight = 8493;
constexpr int VR_Infect_PrecacheHKnight = 8494;
constexpr int VR_Infect_PrecacheShalrath = 8495;
constexpr int MG3_Infected_SetEnemy = 8496;
constexpr int MG3_Infected_Room = 8497;
constexpr int MG3_Infected_DropWeapon = 8498;
constexpr int MG3_Infected_BecomeFiend = 8499;
constexpr int MG3_Infected_BecomeZombie = 8500;
constexpr int VR_Infect_ByName = 8501;
constexpr int VR_Infect_Precache = 8502;
constexpr int VR_Infect_UiCount = 8503;
constexpr int VR_Infect_UiName = 8504;
constexpr int VR_Infect_Toolgun = 8505;
constexpr int VR_Infect_Become = 8506;
constexpr int MG3_Infected_Turn = 8507;
constexpr int MG3_Infected_Mark = 8508;
constexpr int monster_army_infected = 8509;
constexpr int monster_knight_infected = 8510;
constexpr int monster_enforcer_infected = 8511;
constexpr int MG3_HKnight_Resurrect = 8512;
constexpr int MG3_HKnight_TestRise = 8513;
constexpr int MG3_HKnight_Lie = 8514;
constexpr int MG3_HKnight_RiseStep = 8515;
constexpr int MG3_HKnight_Rise = 8516;
constexpr int monster_hell_knight_infected = 8517;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int monster_use = 2451;
constexpr int demon1_stand1 = 4938;
constexpr int demon1_walk1 = 4951;
constexpr int demon1_run1 = 4959;
constexpr int demon1_jump1 = 4965;
constexpr int demon1_pain1 = 4992;
constexpr int demon1_pain = 4998;
constexpr int demon_die = 5008;
constexpr int Demon_MeleeAttack = 5009;
constexpr int hknight_stand1 = 5329;
constexpr int hknight_run1 = 5358;
constexpr int hknight_pain = 5497;
constexpr int zombie_stand1 = 6252;
constexpr int zombie_walk1 = 6274;
constexpr int zombie_run1 = 6293;
constexpr int zombie_missile = 6352;
constexpr int zombie_paina1 = 6353;
constexpr int zombie_die = 6456;
constexpr int zombie_pain = 6458;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm demon_ddeath_wav {55572}; // "demon/ddeath.wav"
constexpr game::StrImm demon_dhit2_wav {55573}; // "demon/dhit2.wav"
constexpr game::StrImm demon_djump_wav {55574}; // "demon/djump.wav"
constexpr game::StrImm demon_dpain1_wav {55575}; // "demon/dpain1.wav"
constexpr game::StrImm demon_idle1_wav {55576}; // "demon/idle1.wav"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm dog_dattack1_wav {55568}; // "dog/dattack1.wav"
constexpr game::StrImm dog_ddeath_wav {55569}; // "dog/ddeath.wav"
constexpr game::StrImm dog_dpain1_wav {55570}; // "dog/dpain1.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_grunt_wav {55567}; // "hknight/grunt.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm hknight_slash1_wav {55565}; // "hknight/slash1.wav"
constexpr game::StrImm infect_rose_as_s_row_g {62989}; // "infect: rose as %s (row %g of %g)\n"
constexpr game::StrImm infect_toolgun_s_infected_with_s {62988}; // "infect: toolgun: %s infected with %s\n"
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm mg3_the_infected_s_drops_his {62986}; // "mg3: the infected %s drops his weapon as he turns\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm owned_mg3_infected_death1_rev_wav {62984}; // "owned/mg3/infected/death1_rev.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_v_spike_mdl {55604}; // "progs/v_spike.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm shalrath_attack2_wav {55606}; // "shalrath/attack2.wav"
constexpr game::StrImm shalrath_attack_wav {55605}; // "shalrath/attack.wav"
constexpr game::StrImm shalrath_death_wav {55607}; // "shalrath/death.wav"
constexpr game::StrImm shalrath_idle_wav {55608}; // "shalrath/idle.wav"
constexpr game::StrImm shalrath_pain_wav {55609}; // "shalrath/pain.wav"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm sound_owned_mg3_infected_death1_rev {62985}; // "sound/owned/mg3/infected/death1_rev.wav"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_mg3_infected.qc:66
Str MG3_Infected_RiseSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_RiseSound);
	return qc::VR_SoundOr (qstr::owned_mg3_infected_death1_rev_wav,
	                       qstr::hknight_sight1_wav,
	                       qstr::sound_owned_mg3_infected_death1_rev);
}

// vr_mg3_infected.qc:71
void MG3_Infected_PrecacheZombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_PrecacheZombie);
	bi::precache_model (qstr::progs_zombie_mdl);
	bi::precache_model (qstr::progs_h_zombie_mdl);
	bi::precache_model (qstr::progs_zom_gib_mdl);
	bi::precache_sound (qstr::zombie_z_idle_wav);
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	bi::precache_sound (qstr::zombie_z_gib_wav);
	bi::precache_sound (qstr::zombie_z_pain_wav);
	bi::precache_sound (qstr::zombie_z_pain1_wav);
	bi::precache_sound (qstr::zombie_z_fall_wav);
	bi::precache_sound (qstr::zombie_z_miss_wav);
	bi::precache_sound (qstr::zombie_z_hit_wav);
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	bi::precache_sound (qstr::player_udeath_wav);
}

// vr_mg3_infected.qc:89
void MG3_Infected_PrecacheFiend ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_PrecacheFiend);
	bi::precache_model (qstr::progs_demon_mdl);
	bi::precache_model (qstr::progs_h_demon_mdl);
	bi::precache_sound (qstr::demon_ddeath_wav);
	bi::precache_sound (qstr::demon_dhit2_wav);
	bi::precache_sound (qstr::demon_djump_wav);
	bi::precache_sound (qstr::demon_dpain1_wav);
	bi::precache_sound (qstr::demon_idle1_wav);
	bi::precache_sound (qstr::demon_sight2_wav);
	bi::precache_sound (qstr::player_udeath_wav);
}

// vr_mg3_infected.qc:102
void VR_Infect_PrecacheDog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheDog);
	bi::precache_model (qstr::progs_h_dog_mdl);
	bi::precache_model (qstr::progs_dog_mdl);
	bi::precache_sound (qstr::dog_dattack1_wav);
	bi::precache_sound (qstr::dog_ddeath_wav);
	bi::precache_sound (qstr::dog_dpain1_wav);
	bi::precache_sound (qstr::dog_dsight_wav);
	bi::precache_sound (qstr::dog_idle_wav);
}

// vr_mg3_infected.qc:113
void VR_Infect_PrecacheKnight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheKnight);
	bi::precache_model (qstr::progs_knight_mdl);
	bi::precache_model (qstr::progs_h_knight_mdl);
	bi::precache_sound (qstr::knight_kdeath_wav);
	bi::precache_sound (qstr::knight_khurt_wav);
	bi::precache_sound (qstr::knight_ksight_wav);
	bi::precache_sound (qstr::knight_sword1_wav);
	bi::precache_sound (qstr::knight_sword2_wav);
	bi::precache_sound (qstr::knight_idle_wav);
}

// vr_mg3_infected.qc:125
void VR_Infect_PrecacheHKnight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheHKnight);
	bi::precache_model (qstr::progs_hknight_mdl);
	bi::precache_model (qstr::progs_k_spike_mdl);
	bi::precache_model (qstr::progs_h_hellkn_mdl);
	bi::precache_sound (qstr::hknight_attack1_wav);
	bi::precache_sound (qstr::hknight_death1_wav);
	bi::precache_sound (qstr::hknight_pain1_wav);
	bi::precache_sound (qstr::hknight_sight1_wav);
	bi::precache_sound (qstr::hknight_hit_wav);
	bi::precache_sound (qstr::hknight_slash1_wav);
	bi::precache_sound (qstr::hknight_idle_wav);
	bi::precache_sound (qstr::hknight_grunt_wav);
	bi::precache_sound (qstr::knight_sword1_wav);
	bi::precache_sound (qstr::knight_sword2_wav);
}

// vr_mg3_infected.qc:142
void VR_Infect_PrecacheShalrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_PrecacheShalrath);
	bi::precache_model (qstr::progs_shalrath_mdl);
	bi::precache_model (qstr::progs_h_shal_mdl);
	bi::precache_model (qstr::progs_v_spike_mdl);
	bi::precache_sound (qstr::shalrath_attack_wav);
	bi::precache_sound (qstr::shalrath_attack2_wav);
	bi::precache_sound (qstr::shalrath_death_wav);
	bi::precache_sound (qstr::shalrath_idle_wav);
	bi::precache_sound (qstr::shalrath_pain_wav);
	bi::precache_sound (qstr::shalrath_sight_wav);
}

// vr_mg3_infected.qc:157
void MG3_Infected_SetEnemy (Ent self, Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_SetEnemy);
	int t1 = I (86367); // (read before written on a path: the VM's slot)
	int t0 = QI (QCPP_ENOT (self->enemy));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (self->enemy)->classname, xClass));
	}
	if (QF (t0) || QF (t1))
	{
		return;
	}
	int f = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn ())
	{
		t0 = QI (f != G->world.ofs ());
		if (t0)
		{
			t1 = QI (E (f)->health <= 0.0f);
		}
		if (!(QF (t0) && QF (t1)))
			break;
		f = bi::find (Ent (f), fld::classname, qstr::player).ofs ();
	}
	if (f != G->world.ofs ())
	{
		if (E (self->enemy)->enemy == self)
		{
			self->enemy.set (&qfields::enemy, Ent (f));
		}
		self.set (&qfields::enemy, Ent (f));
	}
}

// vr_mg3_infected.qc:182
float MG3_Infected_Room (Ent self, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_Room);
	float oldFlags = self->flags;
	float side = 0.0f;
	while (frame.turn () && (side < 5.0f))
	{
		glm::vec3 at = xAt;
		switch (qcpp_case (side))
		{
			case 1:
				at.x = at.x + 24.0f;
				break;
			case 2:
				at.x = at.x - 24.0f;
				break;
			case 3:
				at.y = at.y + 24.0f;
				break;
			case 4:
				at.y = at.y - 24.0f;
				break;
		}
		float lift = 0.0f;
		while (frame.turn () && (lift < 4.0f))
		{
			bi::setorigin (self, at + (glm::vec3 (0.0f, 0.0f, 8.0f) * lift));
			self.set (&qfields::flags,
			          (float)((int)(float)((int)self->flags | (int)qk::FL_ONGROUND) | (int)qk::FL_PARTIALGROUND));
			float room = bi::walkmove (0.0f, 0.0f);
			self.set (&qfields::flags, oldFlags);
			if (room != 0.0f)
			{
				return 1.0f;
			}
			lift = lift + 1.0f;
		}
		side = side + 1.0f;
	}
	bi::setorigin (self, xAt);
	return 0.0f;
}

// vr_mg3_infected.qc:214
void MG3_Infected_DropWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_DropWeapon);
	const Ent self = game::self ();
	float before = G->vr_mg3_infected_drops;
	if (self->vr_ag != 0.0f)
	{
		qc::VR_AG_Dying ();
		// (the gun holders: VR_AM_GUN_KINDS)
		if ((self->vr_ag_kind < 2.0f) || self->vr_wp_had)
		{
			qc::VR_AG_SoldierDrop (self);
		}
		qc::VR_AgArmor_Shed (self, G->self, self->health);
		self.set (&qfields::vr_ag, 0.0f);
		self.set (&qfields::vr_agr, 0.0f);
		self.set (&qfields::vr_attrs, self->vr_attrs - (float)((int)self->vr_attrs & (int)qk::VR_ATTR_ELITE));
		self.set (&qfields::vr_hum_look, 0.0f);
		G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		qc::VR_DropEnemyGun (self, WID_GRUNTGUN);
		G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		qc::VR_DropEnemyGun (self, WID_ENFRIFLE);
		G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
	}
	else
	{
		// (a statue has none: knight_die's test)
		if ((QCPP_SEQ (self->classname, qstr::monster_knight) || QCPP_SEQ (self->classname, qstr::monster_hell_knight)) &&
		    !(!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f)))
		{
			qc::VR_DropKnightSword (self, float (QCPP_SEQ (self->classname, qstr::monster_hell_knight)));
			G->vr_mg3_infected_drops = G->vr_mg3_infected_drops + 1.0f;
		}
	}
	if (G->vr_mg3_infected_drops > before)
	{
		bi::dprint (bi::sprintf (qstr::mg3_the_infected_s_drops_his, self->classname.bits ()));
	}
}

// vr_mg3_infected.qc:255
void MG3_Infected_BecomeFiend (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_BecomeFiend);
	bi::setmodel (self, qstr::progs_demon_mdl);
	// (monster_demon1's)
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f));
	self.set (&qfields::noise, qstr::demon_sight2_wav);
	self.set (&qfields::health, 300.0f);
	self.set (&qfields::max_health, 300.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::demon1_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::demon1_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::demon1_run1));
	self.set (&qfields::th_die, game::Fn (fnum::demon_die));
	self.set (&qfields::th_melee, game::Fn (fnum::Demon_MeleeAttack));
	self.set (&qfields::th_missile, game::Fn (fnum::demon1_jump1));
	self.set (&qfields::th_pain, game::Fn (fnum::demon1_pain));
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_demon, qk::MG3_DEMON_DEATH9, qk::MG3_DEMON_DEATH1, -1.0f, -1.0f);
}

// vr_mg3_infected.qc:272
void MG3_Infected_BecomeZombie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_BecomeZombie);
	bi::setmodel (self, qstr::progs_zombie_mdl);
	// (monster_zombie's)
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	self.set (&qfields::noise, qstr::zombie_z_idle_wav);
	self.set (&qfields::health, 60.0f);
	self.set (&qfields::max_health, 60.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::zombie_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::zombie_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::zombie_run1));
	self.set (&qfields::th_die, game::Fn (fnum::zombie_die));
	self.set (&qfields::th_missile, game::Fn (fnum::zombie_missile));
	// (none: the zombie's flesh is its missile)
	self.set (&qfields::th_melee, E (G->world)->th_melee);
	self.set (&qfields::th_pain, game::Fn (fnum::zombie_pain));
	qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_zombie, qk::MG3_ZOMBIE_PAINE12, G->zombie_paine13);
}

// vr_mg3_infected.qc:317
float VR_Infect_ByName (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_ByName);
	// for(float i = 0; i < VR_INFECT_N; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 10.0f))
	{
		// if(VR_INFECT_ROWS[i].name == xName) { return i; }
		if (QCPP_SEQ (I (g::VR_INFECT_ROWS_ + game::arrayIndex (i * 6.0f, 60)), xName))
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_mg3_infected.qc:327
void VR_Infect_Precache (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_Precache);
	// if(xRow <= 0 || xRow >= VR_INFECT_N) { return; }
	if ((xRow <= 0.0f) || (xRow >= 10.0f))
	{
		return;
	}
	// void() f = VR_INFECT_ROWS[xRow].precache;
	int f = I (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 2.0f, 60));
	QCALLD (f);
	// if(VR_INFECT_ROWS[xRow].fallback) { VR_Infect_Precache(VR_INFECT_ROWS[xRow].fallback); }
	if (F (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 5.0f, 60)) != 0.0f)
	{
		qc::VR_Infect_Precache (F (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 5.0f, 60)));
	}
	bi::precache_sound (qstr::player_udeath_wav);
}

// vr_mg3_infected.qc:336
float VR_Infect_UiCount ()
{
	const FnFrame frame (fnum::VR_Infect_UiCount);
	// float() VR_Infect_UiCount = { return VR_INFECT_N; };
	return 10.0f;
}

// vr_mg3_infected.qc:337
Str VR_Infect_UiName (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_UiName);
	// string(float xRow) VR_Infect_UiName = { return VR_INFECT_ROWS[max(0, min(VR_INFECT_N - 1, xRow))].name; };
	return Str (I (g::VR_INFECT_ROWS_ + game::arrayIndex (qbi::max_ (0.0f, qbi::min_ (9.0f, xRow)) * 6.0f, 60)));
}

// vr_mg3_infected.qc:342
void VR_Infect_Toolgun (Ent e, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_Toolgun);
	// xRow = max(0, min(VR_INFECT_N - 1, floor(xRow)));
	xRow = qbi::max_ (0.0f, qbi::min_ (9.0f, qbi::floor (xRow)));
	e.set (&qfields::vr_mg3_infected, xRow);
	qc::VR_Infect_Precache (xRow);
	// if(xRow) { dprint(sprintf("infect: toolgun: %s infected with %s\n", e.classname, VR_INFECT_ROWS[xRow].name)); }
	if (xRow != 0.0f)
	{
		int t91 = I (g::VR_INFECT_ROWS_ + game::arrayIndex (xRow * 6.0f, 60));
		bi::dprint (bi::sprintf (qstr::infect_toolgun_s_infected_with_s, E (e)->classname.bits (), QF (t91)));
	}
}

// vr_mg3_infected.qc:351
void VR_Infect_Become (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Infect_Become);
	// self.classname = VR_INFECT_ROWS[xRow].classname;
	game::self ().set (&qfields::classname,
	                   game::Str (I (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 1.0f, 60))));
	game::self ().set (&qfields::th_melee, E (G->world)->th_melee);
	game::self ().set (&qfields::th_missile, E (G->world)->th_missile);
	// (the grunt's and the enforcer's shove: vr_enemyshove.qc)
	game::self ().set (&qfields::th_vrshove, E (G->world)->th_vrshove);
	// void() f = VR_INFECT_ROWS[xRow].become;
	int f = I (g::VR_INFECT_ROWS_ + game::arrayIndex ((xRow * 6.0f) + 3.0f, 60));
	if ((xRow == qk::MG3_INFECTED_ZOMBIE) || (xRow == qk::MG3_INFECTED_FIEND))
	{
		QCALLD (f);
		return;
	}
	float monsters = G->total_monsters;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	QCALLD (f);
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	G->total_monsters = monsters;
	game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
	game::self ().set (&qfields::nextthink, 0.0f);
	game::self ().set (&qfields::max_health, E (G->self)->health);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_MONSTER));
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	game::self ().set (&qfields::use, game::Fn (fnum::monster_use));
	if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
}

// vr_mg3_infected.qc:383
void MG3_Infected_Turn (Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_Turn);
	float kind = E (G->self)->vr_mg3_infected;
	// (knocked down: his origin his ragdoll's pelvis, on the floor)
	float wasDown = E (G->self)->vr_knockdown != 0.0f;
	// (the box he stood in: knocked down, the one he had standing)
	glm::vec3 oldMins = wasDown != 0.0f ? E (G->self)->vr_kd_mins : E (G->self)->mins;
	glm::vec3 oldMaxs = wasDown != 0.0f ? E (G->self)->vr_kd_maxs : E (G->self)->maxs;
	game::self ().set (&qfields::vr_mg3_infected, 0.0f);
	game::self ().set (&qfields::enemy, attacker);
	G->vr_mg3_infected_turned = G->vr_mg3_infected_turned + 1.0f;
	// (before the new body: his class and spawnflags still the old monster's)
	qc::MG3_Infected_DropWeapon ();
	qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_army))
	{
		qc::ThrowGib (game::self (), qstr::progs_h_guard_mdl, E (G->self)->health);
	}
	qc::ThrowGib (game::self (), qstr::progs_gib1_mdl, E (G->self)->health);
	qc::ThrowGib (game::self (), qstr::progs_gib2_mdl, E (G->self)->health);
	qc::ThrowGib (game::self (), qstr::progs_gib3_mdl, E (G->self)->health);
	if (G->vr_decap_ent == G->self)
	{
		G->vr_decap_ent = G->world;
	}
	game::self ().set (&qfields::vr_decap_died, 0.0f);
	game::self ().set (&qfields::vr_headless, 0.0f);
	game::self ().set (&qfields::vr_limbcut, 0.0f);
	game::self ().set (&qfields::vr_corpse, 0.0f);
	game::self ().set (&qfields::vr_corpse_dying, 0.0f);
	game::self ().set (&qfields::vr_knockdown, 0.0f);
	game::self ().set (&qfields::deadflag, qk::DEAD_NO);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	game::self ().set (&qfields::spawnflags, 0.0f);
	game::self ().set (&qfields::frame, 0.0f);
	game::self ().set (&qfields::skin, 0.0f);
	QSETF (G->self, fld::angles_x, 400903, 0.0f);
	QSETF (G->self, fld::angles_z, 400905, 0.0f);
	game::self ().set (&qfields::pain_finished, G->time + 1.0f);
	game::self ().set (&qfields::attack_finished, 0.0f);
	glm::vec3 at = E (G->self)->origin;
	float row = kind;
	float room = 0.0f;
	// while(row > 0 && row < VR_INFECT_N)
	while (frame.turn () && (row > 0.0f) && (row < 10.0f))
	{
		qc::VR_Infect_Become (row);
		bi::setorigin (G->self, at);
		qc::MG3_Infected_SetEnemy (game::self (), Str (QI (E (G->self)->classname.bits ())));
		if (wasDown != 0.0f)
		{
			bi::traceline (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
			               E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 64.0f),
			               1.0f,
			               G->self);
			if (!QI (G->trace_startsolid))
			{
				bi::setorigin (G->self, G->trace_endpos + (glm::vec3 (0.0f, 0.0f, 1.0f) * (1.0f - E (G->self)->mins.z)));
			}
		}
		room = qc::MG3_Infected_Room (game::self (), E (G->self)->origin);
		if ((!room) && (oldMaxs.x > 0.0f) && ((row == qk::MG3_INFECTED_ZOMBIE) || (row == qk::MG3_INFECTED_FIEND)))
		{
			glm::vec3 newMins = E (G->self)->mins;
			glm::vec3 newMaxs = E (G->self)->maxs;
			bi::setsize (G->self, oldMins, oldMaxs);
			room = qc::MG3_Infected_Room (game::self (), E (G->self)->origin);
			if (!QI (room))
			{
				bi::setsize (G->self, newMins, newMaxs);
			}
			// if(room || !VR_INFECT_ROWS[row].fallback)
		}
		float t1 = (room != 0.0f) || !F (g::VR_INFECT_ROWS_ + game::arrayIndex ((row * 6.0f) + 5.0f, 60));
		if (room || t1)
		{
			break;
		}
		// row = VR_INFECT_ROWS[row].fallback;
		row = F (g::VR_INFECT_ROWS_ + game::arrayIndex ((row * 6.0f) + 5.0f, 60));
	}
	// infectdog ghost guard: a second blast can kill the body inside the rise window (after
	// VR_Infect_Become, before the arming below). Its death already ran there (dog_die ->
	// ThrowHead: a head gib -- intangible, invincible, classname/th_run/FL_MONSTER left intact).
	// Arming th_run now would run the dog AI on that gib -- the ghost dog. Leave it inert.
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	if (!QI (room))
	{
		game::self ().set (&qfields::health, -100.0f);
		qc::Killed (G->self, attacker);
		return;
	}
	if (row == qk::MG3_INFECTED_FIEND)
	{
		game::playFrame (game::Fn (fnum::demon1_pain1));
	}
	else if (row == qk::MG3_INFECTED_ZOMBIE)
	{
		game::playFrame (game::Fn (fnum::zombie_paina1));
		// if(VR_INFECT_ROWS[row].rise != "") { sound(self, CHAN_VOICE, VR_INFECT_ROWS[row].rise, 1, ATTN_NORM); }
	}
	else
	{
		if (QCPP_SNE (I (g::VR_INFECT_ROWS_ + game::arrayIndex ((row * 6.0f) + 4.0f, 60)), qstr::empty))
		{
			qc::sound (G->self,
			           qk::CHAN_VOICE,
			           Str (I (g::VR_INFECT_ROWS_ + game::arrayIndex ((row * 6.0f) + 4.0f, 60))),
			           1.0f,
			           qk::ATTN_NORM);
		}
		QCALLD (E (G->self)->th_run);
	}
	bi::dprint (bi::sprintf (qstr::infect_rose_as_s_row_g, E (G->self)->classname.bits (), row, kind));
}

// vr_mg3_infected.qc:492
void MG3_Infected_Mark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Infected_Mark);
	qc::VR_Infect_Precache (E (G->self)->vr_mg3_infected);
}

/*QUAKED monster_army_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected grunt. 30 health, a grunt's shotgun; killed, he bursts and gets up as a zombie
(counted once, as the zombie).
*/
// vr_mg3_infected.qc:501
void monster_army_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_army_infected);
	game::self ().set (&qfields::vr_mg3_infected, qk::MG3_INFECTED_ZOMBIE);
	qc::MG3_Infected_Mark ();
	game::self ().set (&qfields::classname, qstr::monster_army);
	qc::monster_army ();
}

/*QUAKED monster_knight_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected knight. 75 health, a knight's sword; killed, he bursts and gets up as a zombie
(counted once, as the zombie).
*/
// vr_mg3_infected.qc:513
void monster_knight_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_knight_infected);
	game::self ().set (&qfields::vr_mg3_infected, qk::MG3_INFECTED_ZOMBIE);
	qc::MG3_Infected_Mark ();
	game::self ().set (&qfields::classname, qstr::monster_knight);
	qc::monster_knight ();
}

/*QUAKED monster_enforcer_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected enforcer. 80 health, an enforcer's laser; killed, he bursts and gets up as a fiend
(counted once, as the fiend).
*/
// vr_mg3_infected.qc:525
void monster_enforcer_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_enforcer_infected);
	game::self ().set (&qfields::vr_mg3_infected, qk::MG3_INFECTED_FIEND);
	qc::MG3_Infected_Mark ();
	game::self ().set (&qfields::classname, qstr::monster_enforcer);
	qc::monster_enforcer ();
}

// vr_mg3_infected.qc:535
void MG3_HKnight_Resurrect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_Resurrect);
	game::self ().set (&qfields::th_pain, game::Fn (fnum::hknight_pain));
	game::self ().set (&qfields::th_run, game::Fn (fnum::hknight_run1));
	game::self ().set (&qfields::th_stand, game::Fn (fnum::hknight_stand1));
	qc::ai_stand ();
}

// vr_mg3_infected.qc:544
float MG3_HKnight_TestRise (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_TestRise);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	if (!QI (bi::walkmove (0.0f, 0.0f)))
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		return 0.0f;
	}
	qc::sound (self, qk::CHAN_VOICE, qc::MG3_Infected_RiseSound (), 1.0f, qk::ATTN_NORM);
	return 1.0f;
}

// vr_mg3_infected.qc:557
void MG3_HKnight_Lie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_Lie);
	float ternary;
	// self.frame = (self.spawnflags & MG3_CORPSE_B) ? MG3_HKNIGHT_DEATHB1 + 8 : MG3_HKNIGHT_DEATH1 + 11;
	if ((float)((int)self->spawnflags & (int)qk::MG3_CORPSE_B) != 0.0f)
	{
		ternary = 62.0f;
	}
	else
	{
		ternary = 53.0f;
	}
	self.set (&qfields::frame, ternary);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::think, game::Fn (fnum::MG3_HKnight_Lie));
	self.set (&qfields::nextthink, G->time + 9999.0f);
}

// vr_mg3_infected.qc:567
void MG3_HKnight_RiseStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_RiseStep);
	float first = (float)((int)E (G->self)->spawnflags & (int)qk::MG3_CORPSE_B) != 0.0f
	                  ? qk::MG3_HKNIGHT_DEATHB1
	                  : qk::MG3_HKNIGHT_DEATH1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::MG3_HKnight_RiseStep));
	if (E (G->self)->frame > first)
	{
		game::self ().set (&qfields::frame, E (G->self)->frame - 1.0f);
		if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::MG3_CORPSE_B)))
		{
			float d = (E (G->self)->frame - qk::MG3_HKNIGHT_DEATH1) + 1.0f;
			if (d == 9.0f)
			{
				qc::ai_forward (game::self (), -11.0f);
				return;
			}
			if (d == 8.0f)
			{
				qc::ai_forward (game::self (), -10.0f);
				return;
			}
			if (d == 3.0f)
			{
				qc::ai_forward (game::self (), -7.0f);
				return;
			}
			if (d == 2.0f)
			{
				qc::ai_forward (game::self (), -8.0f);
			}
		}
		return;
	}
	if (E (G->self)->frame == first)
	{
		// $stand1
		game::self ().set (&qfields::frame, 0.0f);
		return;
	}
	// $stand2
	game::self ().set (&qfields::frame, 1.0f);
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::MG3_CORPSE_B)))
	{
		qc::ai_forward (game::self (), -10.0f);
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & (MG3_CORPSE_A | MG3_CORPSE_B));
	game::self ().set (&qfields::spawnflags,
	                   E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)8454144.0f));
	game::self ().set (&qfields::think, game::Fn (fnum::hknight_run1));
	qc::MG3_HKnight_Resurrect ();
}

// vr_mg3_infected.qc:601
void MG3_HKnight_Rise ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HKnight_Rise);
	if (!QI (qc::MG3_HKnight_TestRise (game::self ())))
	{
		game::self ().set (&qfields::think, game::Fn (fnum::MG3_HKnight_Rise));
		game::self ().set (&qfields::nextthink, G->time + 5.0f);
		return;
	}
	// (rising: woken again or hurt, it goes on rising: HuntTarget thinks th_run)
	game::self ().set (&qfields::th_run, game::Fn (fnum::MG3_HKnight_RiseStep));
	game::self ().set (&qfields::th_stand, game::Fn (fnum::MG3_HKnight_RiseStep));
	game::self ().set (&qfields::pain_finished, G->time + 1.5f);
	qc::MG3_HKnight_RiseStep ();
}

/*QUAKED monster_hell_knight_infected (1 0 0) (-16 -16 -24) (16 16 40) Ambush
Dawn of the Machine: an infected death knight. 250 health, a death knight's sword and flames; killed, he bursts and
gets up as a fiend (counted once, as the fiend). With spawnflags 65536 (MG3's corpse A) or 8388608 (corpse B) he
lies as a corpse, not solid, until his targetname wakes him: then he rises (his death backwards) and fights.
*/
// vr_mg3_infected.qc:620
void monster_hell_knight_infected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_hell_knight_infected);
	game::self ().set (&qfields::vr_mg3_infected, qk::MG3_INFECTED_FIEND);
	qc::MG3_Infected_Mark ();
	game::self ().set (&qfields::classname, qstr::monster_hell_knight);
	// float corpse = self.spawnflags & (MG3_CORPSE_A | MG3_CORPSE_B);
	float corpse = (float)((int)E (G->self)->spawnflags & (int)8454144.0f);
	qc::monster_hell_knight ();
	if (QCPP_SNOT (E (G->self)->model) || (!corpse))
	{
		// (removed, or an ordinary one)
		return;
	}
	bi::precache_sound (Str (QI (qc::MG3_Infected_RiseSound ().bits ())));
	game::self ().set (&qfields::th_stand, game::Fn (fnum::MG3_HKnight_Lie));
	game::self ().set (&qfields::th_run, game::Fn (fnum::MG3_HKnight_Rise));
	game::self ().set (&qfields::th_walk, game::Fn (fnum::MG3_HKnight_Lie));
	game::self ().set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
