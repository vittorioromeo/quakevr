// ad_monsters.cpp -- the game code of QuakeC's ad/ad_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_monsters.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_liquidcheck = 3396;
constexpr int ad_idletimer = 3504;
constexpr int ad_gibhealth = 3231;
constexpr int flags = 76;
constexpr int targetname = 91;
constexpr int ideal_yaw = 85;
constexpr int ad_attack_finished = 3034;
constexpr int view_ofs_z = 64;
constexpr int angles = 19;
constexpr int angles_z = 21;
constexpr int origin_z = 12;
constexpr int max_health = 79;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int ftos = 23;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int checkclient = 16;
constexpr int vectoyaw = 12;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int vectoangles = 44;
constexpr int traceline = 15;
constexpr int remove = 14;
constexpr int droptofloor = 30;
constexpr int cvar = 38;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_monster_use = 10473;
constexpr int ad_monster_liquid_check = 10474;
constexpr int ad_monster_idle_sound = 10475;
constexpr int ad_monster_sightsound = 10476;
constexpr int ad_monster_footstep = 10477;
constexpr int ad_monster_death_precheck = 10478;
constexpr int ad_monster_fade = 10479;
constexpr int ad_monster_death_postcheck = 10480;
constexpr int ad_monster_deadbody_check = 10481;
constexpr int ad_monster_death_use = 10482;
constexpr int ad_monster_remove_kill = 10483;
constexpr int ad_monster_pain_check = 10484;
constexpr int ad_monster_targets = 10485;
constexpr int ad_monster_spawn = 10486;
constexpr int ad_monster_spawndelay = 10487;
constexpr int ad_monster_bbox = 10488;
constexpr int ad_monster_checkspawn = 10489;
constexpr int ad_monster_start = 10490;
constexpr int ad_walkmonster_start_go = 10491;
constexpr int ad_flymonster_start_go = 10492;
constexpr int ad_swimmonster_start_go = 10493;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_monsters.qc:51
void ad_monster_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_use, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.enemy) return;
	if (E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (((((self.ad_classtype == ad_CT_MONSPIDER && (self.spawnflags & ad_MON_SPIDER_CEILING)) ||
	t0 = QI(E(G->self)->ad_classtype == G->ad_CT_MONSPIDER);
	if (t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		// self.ad_classtype == ad_CT_MONSWAMPLING) && (self.spawnflags & ad_MON_SWAMPLING_CEILING)) ||
		t1 = E(G->self)->ad_classtype == G->ad_CT_MONSWAMPLING;
	}
	t0 = QI(QF(t0) || t1);
	if (t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		// self.ad_classtype == ad_CT_MONVORELING) && (self.spawnflags & ad_MON_VORELING_CEILING)) {
		t1 = E(G->self)->ad_classtype == G->ad_CT_MONVORELING;
	}
	t0 = QI(QF(t0) || t1);
	if (t0)
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF(t0) && t1)
	{
		// self.enemy = ad_activator;
		game::self ().set (&qfields::enemy, G->ad_activator);
		// if (ad_activator.ad_classtype != ad_CT_PLAYER) self.enemy = world;
		if (E(G->ad_activator)->ad_classtype != G->AID_PLASMA_)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// if (ad_activator.items & ad_IT_INVISIBILITY) self.enemy = world;
		if ((float)((int)E(G->ad_activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// if (ad_activator.flags & ad_FL_NOTARGET) self.enemy = world;
		if ((float)((int)E(G->ad_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// self.ad_th_run();
		QCALLD(E(G->self)->ad_th_run);
		// return;
		return;
	}
	// if (ad_activator.ad_classtype != ad_CT_PLAYER) return;
	if (E(G->ad_activator)->ad_classtype != G->AID_PLASMA_)
	{
		return;
	}
	// if (ad_activator.items & ad_IT_INVISIBILITY) return;
	if ((float)((int)E(G->ad_activator)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		return;
	}
	// if (ad_activator.flags & ad_FL_NOTARGET) return;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// self.enemy = ad_activator;
	game::self ().set (&qfields::enemy, G->ad_activator);
	// if (self.ad_wakeuptrigger && self.ad_th_wakeup) {
	t0 = QI(E(G->self)->ad_wakeuptrigger);
	if (QF(t0) && E(G->self)->ad_th_wakeup.bits ())
	{
		// self.ad_wakeuptrigger = ad_FALSE; // Trigger no longer needed, reset
		game::self ().set (&qfields::ad_wakeuptrigger, 0.0f);
		// ad_FoundHuntTarget(ad_TRUE);  // Setup goals and warn other monsters
		qc::ad_FoundHuntTarget(G->TRUE_);
		// self.ad_th_wakeup();
		QCALLD(E(G->self)->ad_th_wakeup);
		// };
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_FoundTarget;
	game::self ().set (&qfields::think, G->ad_FoundTarget);
	// };
}

// ad/ad_monsters.qc:104
void ad_monster_liquid_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_liquid_check, 3);
	float ad_monster_dmg, t1;
	int t2;
	glm::vec3 ad_monster_feet;
	// if (self.ad_no_liquiddmg) return;
	if (E(G->self)->ad_no_liquiddmg != 0.0f)
	{
		return;
	}
	// if (ad_query_configflag(ad_SVR_LIQDAM)) return;
	t1 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI(t1))
	{
		return;
	}
	// if ( !(self.flags & ad_FL_MONSTER)) return;
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_MONSTER_)))
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.ad_liquidcheck > time) return;
	if (E(G->self)->ad_liquidcheck > G->time)
	{
		return;
	}
	// self.ad_liquidcheck = time + ad_LIQUID_TIMER;
	t2 = QCPP_ADDRESS(G->self, fld::ad_liquidcheck, 495653);
	QCPP_STOREP(t2, QI(G->time + G->TRUE_));
	// ad_monster_feet = self.origin;
	ad_monster_feet = E(G->self)->origin;
	// ad_monster_feet_z = ad_monster_feet_z + self.mins_z;
	ad_monster_feet.z = ad_monster_feet.z + E(G->self)->mins.z;
	// self.ad_liquidbase = pointcontents(ad_monster_feet);
	QBUILTIN(qb::pointcontents, ad_monster_feet);
	game::self ().set (&qfields::ad_liquidbase, F(OFS_RETURN));
	// if (ad_framecount < 50) {
	if (G->ad_framecount < 50.0f)
	{
		// if (self.ad_liquidbase == ad_CONTENT_SLIME || self.ad_liquidbase == ad_CONTENT_LAVA)
		t1 = E(G->self)->ad_liquidbase == G->CONTENT_SLIME_;
		if (!QI(t1))
		{
			t2 = QI(E(G->self)->ad_liquidbase == G->CONTENT_LAVA_);
		}
		if (t1 || QF(t2))
		{
			// self.ad_no_liquiddmg = ad_TRUE;
			game::self ().set (&qfields::ad_no_liquiddmg, G->TRUE_);
			// ad_spawn_marker(self.origin, 0);
			qc::ad_spawn_marker(E(G->self)->origin, 0.0f);
			// dprint("\b[Monster]\b ("); dprint(self.classname);
			QBUILTIN(qb::dprint, QSTR(68023, "......... ("));
			QBUILTIN(qb::dprint, E(G->self)->classname.bits ());
			// dprint(") at ("); dprint(vtos(self.origin));
			QBUILTIN(qb::dprint, QSTR(68024, ") at ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			// dprint(") in ("); dprint(ftos(self.ad_liquidbase));
			QBUILTIN(qb::dprint, QSTR(68025, ") in ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_liquidbase));
			// dprint(") FC ("); dprint(ftos(ad_framecount));
			QBUILTIN(qb::dprint, QSTR(68026, ") FC ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_framecount));
			// dprint(")\n");
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// return;
			return;
		}
		// if (self.ad_liquidbase == ad_CONTENT_SLIME) ad_monster_dmg = ad_SLIME_DAMAGE * ad_MON_MULTIPLIER;
	}
	if (E(G->self)->ad_liquidbase == G->CONTENT_SLIME_)
	{
		ad_monster_dmg = 40.0f;
		// else if (self.ad_liquidbase == ad_CONTENT_LAVA) ad_monster_dmg = ad_LAVA_DAMAGE * ad_MON_MULTIPLIER;
	}
	else if (E(G->self)->ad_liquidbase == G->CONTENT_LAVA_)
	{
		ad_monster_dmg = 100.0f;
		// else return;
	}
	else
	{
		return;
		// if (self.health < ad_monster_dmg + 5) {
	}
	if (E(G->self)->health < (ad_monster_dmg + 5.0f))
	{
		// ad_monster_dmg = self.health + 5;
		ad_monster_dmg = E(G->self)->health + 5.0f;
		// self.ad_gibondeath = 1;
		game::self ().set (&qfields::ad_gibondeath, 1.0f);
	}
	// self.ad_pain_finished = 0;  // Always pain
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	// ad_T_Damage (self, world, world, ad_monster_dmg, ad_DAMARMOR);
	qc::ad_T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), ad_monster_dmg, G->TRUE_);
	// };
}

// ad/ad_monsters.qc:162
void ad_monster_idle_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_idle_sound, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if ( !(self.flags & ad_FL_MONSTER) ) return;
	if (!QI((float)((int)self->flags & (int)G->FL_MONSTER_)))
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_idletimer > time) return;
	if (self->ad_idletimer > G->time)
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOIDLE) return;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// self.ad_idletimer = time + 5 + (random() * 3);
	t0 = G->time + 5.0f;
	t1 = qbi::random() * 3.0f;
	t0 = t0 + t1;
	t1 = QF(QCPP_ADDRESS(G->self, fld::ad_idletimer, 495750));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (!self.ad_idlemoreoften && random() > ad_MON_IDLE_SOUND) return;
	t0 = !self->ad_idlemoreoften;
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::random();
		t1 = F(OFS_RETURN) > G->VR_CARRY_GRIP_WINDOW_;
	}
	if (t0 && t1)
	{
		return;
	}
	// if (self.enemy && self.ad_idle_soundcom != "") {
	t0 = self->enemy.bits ();
	if (QI(t0))
	{
		t1 = QCPP_SNE(self->ad_idle_soundcom, QSTR(53425, ""));
	}
	if (t0 && t1)
	{
		// if (self.ad_idle_soundcom2 != "") {
		if (QI(QCPP_SNE(self->ad_idle_soundcom2, QSTR(53425, ""))))
		{
			// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom, 1, ad_ATTN_NORM);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_soundcom.bits ()), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom2, 1, ad_ATTN_NORM);
				goto s495819;
			}
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_soundcom2.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_idle_soundcom, 1, ad_ATTN_NORM);
			goto s495819;
		}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_soundcom.bits ()), 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (self.ad_idle_sound2 != "") {
	if (QI(QCPP_SNE(self->ad_idle_sound2, QSTR(53425, ""))))
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_idle_sound2, 1, ad_ATTN_NORM);
			goto s495819;
		}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_sound2.bits ()), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_sound.bits ()), 1.0f, G->TRUE_);
	// };
s495819:
}

// ad/ad_monsters.qc:196
void ad_monster_sightsound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sightsound, 3);
	const Ent self = game::self ();
	float ad_rsnd;
	// if ( !(self.flags & ad_FL_MONSTER) ) return;
	if (!QI((float)((int)self->flags & (int)G->FL_MONSTER_)))
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_sight_sound) return;
	if (QCPP_SNOT(self->ad_sight_sound))
	{
		return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOSIGHT) return;
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		return;
	}
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// if (self.ad_sight_timeout < time) {
	if (self->ad_sight_timeout < G->time)
	{
		// self.ad_sight_timeout = time + ad_MON_SIGHTSOUND;  // Use pre-defined reset values
		self.set (&qfields::ad_sight_timeout, G->time + G->MOVETYPE_BOUNCE_);
		// ad_rsnd = random();
		ad_rsnd = qbi::random();
		// if (self.ad_sight_count == 2) {
		if (self->ad_sight_count == 2.0f)
		{
			// if (ad_rsnd < 0.5) sound (self, ad_CHAN_BODY, self.ad_sight_sound, 1, ad_ATTN_NORM);
			if (ad_rsnd < 0.5f)
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound.bits ()), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, self.ad_sight_sound2, 1, ad_ATTN_NORM);
				goto s495941;
			}
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound2.bits ()), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else if (self.ad_sight_count == 3) {
		if (self->ad_sight_count == 3.0f)
		{
			// if (ad_rsnd < 0.3) sound (self, ad_CHAN_BODY, self.ad_sight_sound, 1, ad_ATTN_NORM);
			if (ad_rsnd < 0.300000012f)
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound.bits ()), 1.0f, G->TRUE_);
				// else if (ad_rsnd < 0.6) sound (self, ad_CHAN_BODY, self.ad_sight_sound2, 1, ad_ATTN_NORM);
				goto s495941;
			}
			if (ad_rsnd < 0.600000024f)
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound2.bits ()), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, self.ad_sight_sound3, 1, ad_ATTN_NORM);
				goto s495941;
			}
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound3.bits ()), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else if (self.ad_sight_count == 4) {
		if (self->ad_sight_count == 4.0f)
		{
			// if (ad_rsnd < 0.25) sound (self, ad_CHAN_BODY, self.ad_sight_sound, 1, ad_ATTN_NORM);
			if (ad_rsnd < 0.25f)
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound.bits ()), 1.0f, G->TRUE_);
				// else if (ad_rsnd < 0.5) sound (self, ad_CHAN_BODY, self.ad_sight_sound2, 1, ad_ATTN_NORM);
				goto s495941;
			}
			if (ad_rsnd < 0.5f)
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound2.bits ()), 1.0f, G->TRUE_);
				// else if (ad_rsnd < 0.75) sound (self, ad_CHAN_BODY, self.ad_sight_sound3, 1, ad_ATTN_NORM);
				goto s495941;
			}
			if (ad_rsnd < 0.75f)
			{
				qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound3.bits ()), 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_BODY, self.ad_sight_sound4, 1, ad_ATTN_NORM);
				goto s495941;
			}
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound4.bits ()), 1.0f, G->TRUE_);
			// };
			return;
		}
		// else sound (self, ad_CHAN_BODY, self.ad_sight_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->ad_sight_sound.bits ()), 1.0f, G->TRUE_);
	}
	// };
s495941:
}

// ad/ad_monsters.qc:241
void ad_monster_footstep (float ad_altfoot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_footstep, 2);
	const Ent self = game::self ();
	float ad_footstep, ad_footstepnext, ad_footvol, t0;
	int ad_footstepwav;
	// if (ad_query_configflag(ad_SVR_FOOTSTEP)) return; // Default(0) = ON
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.movetype == ad_MOVETYPE_NOCLIP) return;
	if (self->movetype == G->FL_CLIENT_)
	{
		return;
	}
	// if (self.watertype < ad_CONTENT_EMPTY) return;
	if (self->watertype < G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return;
	}
	// if (self.ad_steptype == ad_FS_FLYING) return;
	if (self->ad_steptype == G->MOVETYPE_BOUNCE_)
	{
		return;
	}
	// if (self.flags & ad_FL_CLIENT) ad_footvol = 0.2 + random()*0.6;
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		t0 = qbi::random() * 0.600000024f;
		ad_footvol = 0.200000003f + t0;
		// else if (self.enemy) ad_footvol = 1;
	}
	else if (self->enemy)
	{
		ad_footvol = 1.0f;
		// else if (self.ad_classtype == ad_CT_MONDOG) ad_footvol = 0.2 + random()*0.6;
	}
	else if (self->ad_classtype == G->ad_CT_MONDOG)
	{
		t0 = qbi::random() * 0.600000024f;
		ad_footvol = 0.200000003f + t0;
		// else ad_footvol = 0.7 + random()*0.3;
	}
	else
	{
		t0 = qbi::random() * 0.300000012f;
		ad_footvol = 0.699999988f + t0;
		// if (ad_altfoot) {
	}
	if (ad_altfoot != 0.0f)
	{
		// ad_footstep = self.ad_altsteptype;
		ad_footstep = self->ad_altsteptype;
		// if (self.ad_altsteplast < 1) self.ad_altsteplast = rint(1 + random()*4);
		if (self->ad_altsteplast < 1.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			self.set (&qfields::ad_altsteplast, F(OFS_RETURN));
		}
		// ad_footstepnext = rint(self.ad_altsteplast + 1);
		ad_footstepnext = qbi::rint(self->ad_altsteplast + 1.0f);
		// if (ad_footstepnext > 5) ad_footstepnext = rint(1 + random()*4);
		if (ad_footstepnext > 5.0f)
		{
			t0 = qbi::random() * 4.0f;
			ad_footstepnext = qbi::rint(1.0f + t0);
		}
		// self.ad_altsteplast = ad_footstepnext;
		self.set (&qfields::ad_altsteplast, ad_footstepnext);
		// else {
		// ad_footstep = self.ad_steptype;
	}
	else
	{
		ad_footstep = self->ad_steptype;
		// if (self.ad_steplast < 1) self.ad_steplast = rint(1 + random()*4);
		if (self->ad_steplast < 1.0f)
		{
			t0 = qbi::random() * 4.0f;
			F(OFS_RETURN) = qbi::rint(1.0f + t0);
			self.set (&qfields::ad_steplast, F(OFS_RETURN));
		}
		// if (self.flags & ad_FL_CLIENT) {
		if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_footstepnext = rint(self.ad_steplast + random() + random() + random());
			t0 = self->ad_steplast;
			t0 = t0 + qbi::random();
			t0 = t0 + qbi::random();
			ad_footstepnext = qbi::rint(t0 + qbi::random());
			// if (ad_footstepnext > 5) ad_footstepnext = ad_footstepnext - 5;
			if (ad_footstepnext > 5.0f)
			{
				ad_footstepnext = ad_footstepnext - 5.0f;
			}
			// else {
			// ad_footstepnext = rint(self.ad_steplast + 1);
		}
		else
		{
			ad_footstepnext = qbi::rint(self->ad_steplast + 1.0f);
			// if (ad_footstepnext > 5) ad_footstepnext = rint(1 + random()*4);
			if (ad_footstepnext > 5.0f)
			{
				t0 = qbi::random() * 4.0f;
				ad_footstepnext = qbi::rint(1.0f + t0);
			}
			// self.ad_steplast = ad_footstepnext;
		}
		self.set (&qfields::ad_steplast, ad_footstepnext);
		// if (ad_footstep == ad_FS_TYPELIGHT) {
	}
	if (ad_footstep == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_LIGHT1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT1;
			// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_LIGHT2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT2;
			// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_LIGHT3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT3;
			// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_LIGHT4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT4;
			// else ad_footstepwav = ad_SOUND_FS_LIGHT5;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT5;
			// else if (ad_footstep == ad_FS_TYPEMEDIUM) {
		}
	}
	else if (ad_footstep == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_MEDIUM1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM1;
			// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_MEDIUM2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM2;
			// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_MEDIUM3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM3;
			// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_MEDIUM4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM4;
			// else ad_footstepwav = ad_SOUND_FS_MEDIUM5;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM5;
			// else if (ad_footstep == ad_FS_TYPEHEAVY) {
		}
	}
	else if (ad_footstep == G->AID_LAVA_NAILS_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_HEAVY1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY1;
			// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_HEAVY2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY2;
			// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_HEAVY3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY3;
			// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_HEAVY4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY4;
			// else ad_footstepwav = ad_SOUND_FS_HEAVY5;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY5;
			// else if (ad_footstep == ad_FS_TYPELARGE) {
		}
	}
	else if (ad_footstep == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_LARGE1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE1;
			// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_LARGE2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE2;
			// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_LARGE3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE3;
			// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_LARGE4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE4;
			// else ad_footstepwav = ad_SOUND_FS_LARGE5;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE5;
			// else if (ad_footstep == ad_FS_TYPEGIANT) {
		}
	}
	else if (ad_footstep == G->AID_PLASMA_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_GIANT1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT1;
			// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_GIANT2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT2;
			// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_GIANT3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT3;
			// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_GIANT4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT4;
			// else ad_footstepwav = ad_SOUND_FS_GIANT5;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT5;
			// else if (ad_footstep == ad_FS_TYPECUSTOM) {
		}
	}
	else if (ad_footstep == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = self.ad_stepc1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = self->ad_stepc1.id ();
			// else if (ad_footstepnext < 3) ad_footstepwav = self.ad_stepc2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = self->ad_stepc2.id ();
			// else if (ad_footstepnext < 4) ad_footstepwav = self.ad_stepc3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = self->ad_stepc3.id ();
			// else if (ad_footstepnext < 5) ad_footstepwav = self.ad_stepc4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = self->ad_stepc4.id ();
			// else ad_footstepwav = self.ad_stepc5;
		}
		else
		{
			ad_footstepwav = self->ad_stepc5.id ();
			// else if (ad_footstep == ad_FS_TYPEDRAG) {
		}
	}
	else if (ad_footstep == G->VR_ATT_DAGGER_)
	{
		// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_DRAG1;
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG1;
			// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_DRAG2;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG2;
			// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_DRAG3;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG3;
			// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_DRAG4;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG4;
			// else ad_footstepwav = ad_SOUND_FS_DRAG5;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG5;
			// else {
			// if (ad_footstepnext < 2) ad_footstepwav = ad_SOUND_FS_SLOW1;
		}
	}
	else if (ad_footstepnext < 2.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW1;
		// else if (ad_footstepnext < 3) ad_footstepwav = ad_SOUND_FS_SLOW2;
	}
	else if (ad_footstepnext < 3.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW2;
		// else if (ad_footstepnext < 4) ad_footstepwav = ad_SOUND_FS_SLOW3;
	}
	else if (ad_footstepnext < 4.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW3;
		// else if (ad_footstepnext < 5) ad_footstepwav = ad_SOUND_FS_SLOW4;
	}
	else if (ad_footstepnext < 5.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW4;
		// else ad_footstepwav = ad_SOUND_FS_SLOW5;
	}
	else
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW5;
		// if (ad_footstep == ad_FS_TYPELARGE) sound (self, ad_CHAN_FEET, ad_footstepwav, ad_footvol, ad_ATTN_FEETL);
	}
	if (ad_footstep == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		qc::sound(G->self.ofs (), G->AID_LAVA_NAILS_, ad_footstepwav, ad_footvol, G->VR_MELEE_GUN_LAND_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_FEET, ad_footstepwav, ad_footvol, ad_ATTN_FEET);
	qc::sound(G->self.ofs (), G->AID_LAVA_NAILS_, ad_footstepwav, ad_footvol, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_monsters.qc:376
void ad_monster_death_precheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_precheck, 4);
	// if (self.flags & ad_FL_MONSTER) {
	if ((float)((int)E(G->self)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.owner.ad_minion_active) ad_update_minioncount(self.owner, -1);
		if (E(E(G->self)->owner)->ad_minion_active != 0.0f)
		{
			qc::ad_update_minioncount(QI(E(G->self)->owner.bits ()), -1.0f);
		}
		// self.deadflag = ad_DEAD_DEAD; // Its dead jim!
		game::self ().set (&qfields::deadflag, G->VR_ATT_DAGGER_);
		// self.effects = 0;   // Remove effects on death
		game::self ().set (&qfields::effects, 0.0f);
		// self.think = ad_SUB_Null;  // No more thinking/animation
		game::self ().set (&qfields::think, G->ad_SUB_Null);
		// self.nextthink = -1;  // Never fire think
		game::self ().set (&qfields::nextthink, -1.0f);
		// ad_monster_check_gib();  // Check for gib state
		qc::ad_monster_check_gib();
	}
	// };
}

// ad/ad_monsters.qc:392
void ad_monster_fade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_fade, 11);
	const Ent self = game::self ();
	// self.height = 0;
	self.set (&qfields::height, 0.0f);
	// self.think = ad_model_fade;
	self.set (&qfields::think, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	self.set (&qfields::ltime, self->nextthink);
	// };
}

// ad/ad_monsters.qc:402
void ad_monster_death_postcheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_postcheck, 4);
	const Ent self = game::self ();
	float ad_bodytimer;
	int t0, t1;
	// self.ad_blockudeath = ad_TRUE; // Body is dead, no human death noise
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// if (!self.ad_gibbed) self.ad_bodyonflr = ad_MON_ONFLR;
	if (!QI(self->ad_gibbed))
	{
		self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	}
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// VR_AD_BodySolid();
	qc::VR_AD_BodySolid();
	// self.touch = ad_SUB_Null;
	self.set (&qfields::touch, G->ad_SUB_Null);
	// if (self.ad_corpse_time > 0) self.ad_bodyfadeaway = self.ad_corpse_time;
	if (self->ad_corpse_time > 0.0f)
	{
		self.set (&qfields::ad_bodyfadeaway, self->ad_corpse_time);
	}
	// if (self.ad_bodyfadeaway > 0 || ad_map_bodyfadeaway > 0) {
	if ((self->ad_bodyfadeaway > 0.0f) || (G->ad_map_bodyfadeaway > 0.0f))
	{
		// if (ad_map_bodyfadeaway > 0) ad_bodytimer = ad_map_bodyfadeaway;
		if (G->ad_map_bodyfadeaway > 0.0f)
		{
			ad_bodytimer = G->ad_map_bodyfadeaway;
			// else ad_bodytimer = self.ad_bodyfadeaway;
		}
		else
		{
			ad_bodytimer = self->ad_bodyfadeaway;
			// self.ad_pain_finished = time + 10 + random() * ad_bodytimer;
		}
		t0 = QI(G->time + 10.0f);
		t1 = QI(qbi::random() * ad_bodytimer);
		t0 = QI(QF(t0) + QF(t1));
		self.set (&qfields::ad_pain_finished, QF(t0));
		// };
		return;
	}
	// else self.ad_pain_finished = time + ad_LARGE_TIMER;
	self.set (&qfields::ad_pain_finished, G->time + G->ad_LARGE_TIMER);
	// };
}

// ad/ad_monsters.qc:429
void ad_monster_deadbody_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_deadbody_check, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_pain_finished < time) { ad_monster_fade(); return; }
	if (self->ad_pain_finished < G->time)
	{
		qc::ad_monster_fade();
		return;
	}
	// if (self.deadflag == ad_DEAD_FINISHED) return;
	if (self->deadflag == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return;
	}
	// if ((self.deadflag == ad_DEAD_REMOVE || self.deadflag == ad_DEAD_EXPLODE)
	t0 = self->deadflag == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (!QI(t0))
	{
		t1 = self->deadflag == G->AID_LAVA_NAILS_;
	}
	t0 = t0 || t1;
	// && self.ad_gibbed == ad_FALSE) {
	if (QI(t0))
	{
		t1 = self->ad_gibbed == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// self.touch = ad_SUB_Null;
		self.set (&qfields::touch, G->ad_SUB_Null);
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// self.ad_bodyonflr = "";
		self.set (&qfields::ad_bodyonflr, game::Str (QSTR(53425, "")));
		// self.ad_gibhealth = ad_TRUE;
		self.set (&qfields::ad_gibhealth, G->TRUE_);
		// if (self.deadflag == ad_DEAD_EXPLODE) self.think = ad_monster_ThrowGib;
		if (self->deadflag == G->AID_LAVA_NAILS_)
		{
			self.set (&qfields::think, G->ad_monster_ThrowGib);
			// else self.think = ad_SUB_Remove;
		}
		else
		{
			self.set (&qfields::think, G->ad_SUB_Remove);
			// self.nextthink = time + 0.1;
		}
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.deadflag = ad_DEAD_FINISHED;
		self.set (&qfields::deadflag, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// };
		return;
	}
	// if (ad_map_bodyflrcheck == ad_TRUE)
	if (G->ad_map_bodyflrcheck == G->TRUE_)
	{
		// ad_ent_floorcheck(self, ad_FLOOR_TRACE_MONSTER);
		qc::ad_ent_floorcheck(G->self.ofs (), G->IID_ANTIGRAV_);
	}
	// self.think = ad_monster_deadbody_check;
	self.set (&qfields::think, G->ad_monster_deadbody_check);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_monsters.qc:469
void ad_monster_death_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_use, 4);
	const Ent self = game::self ();
	// if (self.flags & ad_FL_FLY) self.flags = self.flags - ad_FL_FLY;
	if ((float)((int)self->flags & (int)G->TRUE_) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - G->TRUE_);
	}
	// if (self.flags & ad_FL_SWIM) self.flags = self.flags - ad_FL_SWIM;
	if ((float)((int)self->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - G->VR_ATT_DAGGER_);
	}
	// if (self.ad_deathtarget != "") {
	if (QI(QCPP_SNE(self->ad_deathtarget, QSTR(53425, ""))))
	{
		// self.ad_movelast = find(world, targetname, self.ad_deathtarget);
		QBUILTIN(qb::find, G->world, fld::targetname, self->ad_deathtarget.bits ());
		self.set (&qfields::ad_movelast, Ent (I(OFS_RETURN)));
		// if (self.ad_movelast) self.target = self.ad_deathtarget;
		if (self->ad_movelast)
		{
			self.set (&qfields::target, self->ad_deathtarget);
		}
		// if (self.target == "") return;
	}
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		return;
	}
	// ad_activator = self.enemy;
	G->ad_activator = self->enemy;
	// ad_SUB_UseTargets ();
	qc::ad_SUB_UseTargets();
	// };
}

// ad/ad_monsters.qc:496
void ad_monster_remove_kill (int ad_targ, float ad_deathfunc, float ad_gibdeath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_remove_kill, 2);
	float t0, t1;
	// dprint("\b[MON_KILL]\b "); dprint(ad_targ.classname);
	QBUILTIN(qb::dprint, QSTR(68027, ".......... "));
	QBUILTIN(qb::dprint, E(ad_targ)->classname.bits ());
	// dprint(" dropped dead!\n");
	QBUILTIN(qb::dprint, QSTR(68028, " dropped dead!\n"));
	// if (ad_targ.spawnflags & ad_MON_POINT_KNIGHT && ad_targ.health > 0)
	t0 = (float)((int)E(ad_targ)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(ad_targ)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// ad_targ.flags = ad_targ.flags | ad_FL_MONSTER;
		Ent (ad_targ).set (&qfields::flags, (float)((int)E(ad_targ)->flags | (int)G->FL_MONSTER_));
	}
	// if (ad_targ.ad_bossflag) {
	if (E(ad_targ)->ad_bossflag != 0.0f)
	{
		// dprint("\b[MON_KILL]\b Cannot kill bosses this way!\n");
		QBUILTIN(qb::dprint, QSTR(68029, ".......... Cannot kill bosses this way!\n"));
		// ad_spawn_marker(ad_targ.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(ad_targ)->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// if (ad_targ.flags & ad_FL_MONSTER && ad_targ.health > 0 && !ad_targ.deadflag) {
	t0 = (float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(ad_targ)->health > 0.0f;
	}
	if ((t0 && t1) && !E(ad_targ)->deadflag)
	{
		// if (self.target != "") ad_trigger_strs(self.target, self);
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(E(G->self)->target.bits ()), G->self.ofs ());
		}
		// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, self);
		if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(E(G->self)->ad_target2.bits ()), G->self.ofs ());
		}
		// if (ad_deathfunc && ad_targ.ad_th_die) {
		if (ad_deathfunc && E(ad_targ)->ad_th_die.bits ())
		{
			// if (ad_gibdeath) ad_targ.ad_gibondeath = ad_TRUE;
			if (ad_gibdeath != 0.0f)
			{
				Ent (ad_targ).set (&qfields::ad_gibondeath, G->TRUE_);
			}
			// ad_targ.takedamage = ad_DAMAGE_YES;
			Ent (ad_targ).set (&qfields::takedamage, G->TRUE_);
			// ad_T_Damage (ad_targ, world, world, ad_targ.health+1, ad_NOARMOR);
			qc::ad_T_Damage(ad_targ, G->world.ofs (), G->world.ofs (), E(ad_targ)->health + 1.0f, G->VR_ATT_DAGGER_);
			// };
			return;
		}
		// ad_targ.deadflag = ad_DEAD_DEAD;
		Ent (ad_targ).set (&qfields::deadflag, G->VR_ATT_DAGGER_);
		// ad_targ.enemy = world;
		Ent (ad_targ).set (&qfields::enemy, G->world);
		// ad_targ.health = ad_targ.ad_gibhealth;
		Ent (ad_targ).set (&qfields::health, E(ad_targ)->ad_gibhealth);
		// if (ad_targ.ad_nomonstercount) {
		if (E(ad_targ)->ad_nomonstercount != 0.0f)
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// ad_update_hud_totals(ad_HUD_MONSTERS);
			qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// killed_monsters = killed_monsters + 1;
		G->killed_monsters = G->killed_monsters + 1.0f;
		// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
		// ad_targ.think = ad_SUB_Null;
		Ent (ad_targ).set (&qfields::think, G->ad_SUB_Null);
		// ad_targ.nextthink = time + ad_LARGE_TIMER;
		Ent (ad_targ).set (&qfields::nextthink, G->time + G->ad_LARGE_TIMER);
		// ad_entity_hide(ad_targ);
		qc::ad_entity_hide(ad_targ);
		// if (ad_targ.ad_attachment) ad_entity_remove(ad_targ.ad_attachment, 0.1);
		if (E(ad_targ)->ad_attachment)
		{
			qc::ad_entity_remove(QI(E(ad_targ)->ad_attachment.bits ()), 0.100000001f);
		}
		// if (ad_targ.ad_attachment2) ad_entity_remove(ad_targ.ad_attachment2, 0.1);
		if (E(ad_targ)->ad_attachment2)
		{
			qc::ad_entity_remove(QI(E(ad_targ)->ad_attachment2.bits ()), 0.100000001f);
		}
		// if (ad_targ.ad_attachment3) ad_entity_remove(ad_targ.ad_attachment3, 0.1);
		if (E(ad_targ)->ad_attachment3)
		{
			qc::ad_entity_remove(QI(E(ad_targ)->ad_attachment3.bits ()), 0.100000001f);
		}
		// };
	}
}

// ad/ad_monsters.qc:564
void ad_monster_pain_check (int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_pain_check, 5);
	const Ent self = game::self ();
	float t1;
	int t0;
	// self.ad_pain_check = 0; // Reset pain check
	self.set (&qfields::ad_pain_check, 0.0f);
	// if (self.health < 1) self.ad_pain_check = 0;
	if (self->health < 1.0f)
	{
		self.set (&qfields::ad_pain_check, 0.0f);
		// };
		return;
	}
	// else if ((ad_attacker.ad_moditems & ad_IT_UPGRADE_AXE || VR_AD_ShadowAxeHit()) && self.ad_axhitme > 0 && self.ad_pain_longanim) self.ad_pain_check = 2;
	t0 = QI((float)((int)E(ad_attacker)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		F(OFS_RETURN) = qc::VR_AD_ShadowAxeHit();
	}
	t0 = QI(QF(t0) || F(OFS_RETURN));
	if (t0)
	{
		t1 = self->ad_axhitme > 0.0f;
	}
	t0 = QI(QF(t0) && t1);
	t1 = self->ad_pain_longanim;
	if (QF(t0) && t1)
	{
		self.set (&qfields::ad_pain_check, 2.0f);
		// };
		return;
	}
	// else if (time - self.ad_pain_finstate > ad_PAIN_ALWAY) self.ad_pain_check = 1;
	if ((G->time - self->ad_pain_finstate) > G->AID_LAVA_NAILS_)
	{
		self.set (&qfields::ad_pain_check, 1.0f);
		// };
		return;
	}
	// else if (self.ad_liquidbase == ad_CONTENT_SLIME || self.ad_liquidbase == ad_CONTENT_LAVA) self.ad_pain_check = 1;
	t0 = QI(self->ad_liquidbase == G->CONTENT_SLIME_);
	if (!t0)
	{
		t1 = self->ad_liquidbase == G->CONTENT_LAVA_;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::ad_pain_check, 1.0f);
		// };
		return;
	}
	// else if (ad_attacker == world) self.ad_pain_check = 1;
	if (ad_attacker == G->world.ofs ())
	{
		self.set (&qfields::ad_pain_check, 1.0f);
		// };
		return;
	}
	// else if (random()* self.ad_pain_flinch > ad_damage ) self.ad_pain_check = 3;
	F(OFS_RETURN) = qbi::random();
	if ((F(OFS_RETURN) * self->ad_pain_flinch) > ad_damage)
	{
		self.set (&qfields::ad_pain_check, 3.0f);
		// };
		return;
	}
	// else self.ad_pain_check = 1;
	self.set (&qfields::ad_pain_check, 1.0f);
	// };
}

// ad/ad_monsters.qc:589
void ad_monster_targets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_targets, 12);
	const Ent self = game::self ();
	float t1;
	int t0;
	// self.enemy = self.goalentity = self.ad_movetarget = world;
	self.set (&qfields::ad_movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::enemy, G->world);
	// if (self.spawnflags & ad_MON_SPAWN_ANGRY || self.ad_angrytarget) {
	t0 = QI((float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
	t1 = self->ad_angrytarget.bits ();
	if (QF(t0) || t1)
	{
		// if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
		if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			self.set (&qfields::enemy, G->ad_activator);
			// else self.enemy = checkclient ();
		}
		else
		{
			QBUILTIN(qb::checkclient);
			self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
		if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
			if ((float)((int)E(self->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
			{
				self.set (&qfields::enemy, G->world);
				// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
			}
			else if ((float)((int)E(self->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
			{
				self.set (&qfields::enemy, G->world);
			}
			// else self.enemy = world;
		}
		else
		{
			self.set (&qfields::enemy, G->world);
			// if (self.ad_angrytarget) {
		}
		if (self->ad_angrytarget.id ())
		{
			// self.ad_oldenemy = find(world, targetname, self.ad_angrytarget);
			QBUILTIN(qb::find, G->world, fld::targetname, self->ad_angrytarget.bits ());
			self.set (&qfields::ad_oldenemy, Ent (I(OFS_RETURN)));
			// if (self.ad_oldenemy.flags & ad_FL_MONSTER && self.ad_oldenemy.takedamage != ad_DAMAGE_NO)
			t0 = QI((float)((int)E(self->ad_oldenemy)->flags & (int)G->FL_MONSTER_));
			t1 = QF(t0) != 0.0f;
			if (QI(t1))
			{
				t1 = E(self->ad_oldenemy)->takedamage != G->cVR_OffHand;
			}
			if (QF(t0) && t1)
			{
				// self.enemy = self.ad_oldenemy;
				self.set (&qfields::enemy, self->ad_oldenemy);
			}
			// if (self.enemy.flags & (ad_FL_CLIENT | ad_FL_MONSTER) && self.enemy.health > 0) {
		}
		t0 = QI((float)((int)E(self->enemy)->flags & (int)40.0f));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			t1 = E(self->enemy)->health > 0.0f;
		}
		if (!(QF(t0) && t1)) goto s496677;
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = ad_FoundTarget;
		self.set (&qfields::think, G->ad_FoundTarget);
		// ad_monster_sightsound (); // Wake up sound
		qc::ad_monster_sightsound();
		// return;
		return;
	}
	// if (self.target != "") {
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		// self.ad_movetarget = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
		// if (self.ad_movetarget && self.ad_movespeed != -1) {
		t0 = self->ad_movetarget.ofs ();
		if (t0)
		{
			t1 = self->ad_movespeed != -1.0f;
		}
		if (QF(t0) && t1)
		{
			// if (self.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
			if (E(self->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.goalentity = self.ad_movetarget;
				self.set (&qfields::goalentity, self->ad_movetarget);
				// self.ideal_yaw = vectoyaw(self.goalentity.origin - self.origin);
				QBUILTIN(qb::vectoyaw, E(self->goalentity)->origin - self->origin);
				self.set (&qfields::ideal_yaw, F(OFS_RETURN));
				// self.nextthink = time + 0.1 + random()*0.5;
				t0 = QI(G->time + 0.100000001f);
				t1 = qbi::random() * 0.5f;
				t0 = QI(QF(t0) + t1);
				self.set (&qfields::nextthink, QF(t0));
				// self.think = self.ad_th_walk;
				self.set (&qfields::think, self->ad_th_walk);
				// return;
				return;
			}
			// self.nextthink = time + 0.1 + random()*0.5;
		}
	}
s496677:
	t0 = QI(G->time + 0.100000001f);
	t1 = qbi::random() * 0.5f;
	t0 = QI(QF(t0) + t1);
	self.set (&qfields::nextthink, QF(t0));
	// self.think = self.ad_th_stand;     // Stand around
	self.set (&qfields::think, self->ad_th_stand);
	// };
}

// ad/ad_monsters.qc:656
void ad_monster_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_spawn, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.ad_spawnnotelefrag > 0) {
	if (E(G->self)->ad_spawnnotelefrag > 0.0f)
	{
		// self.solid = ad_SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if (self.ad_classmove == ad_MON_MOVESTATIC) self.movetype = ad_MOVETYPE_NONE;
		if (E(G->self)->ad_classmove == G->FL_CLIENT_)
		{
			game::self ().set (&qfields::movetype, 0.0f);
			// else self.movetype = ad_MOVETYPE_STEP;
		}
		else
		{
			game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// setmodel(self, self.mdl);
		}
		QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// setorigin(self, self.oldorigin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
		// self.ad_lastorigin = self.origin;
		game::self ().set (&qfields::ad_lastorigin, E(G->self)->origin);
		// if (self.ad_classmove == ad_MON_MOVEFLY )
		if (E(G->self)->ad_classmove == G->VR_ATT_DAGGER_)
		{
			// self.flags = self.flags | ad_FL_FLY;
			t1 = QCPP_ADDRESS(G->self, fld::flags, 496718);
			QCPP_STOREP(t1, QI((float)((int)E(G->self)->flags | (int)G->TRUE_)));
			// else if (self.ad_classmove == ad_MON_MOVESWIM )
		}
		else if (E(G->self)->ad_classmove == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// self.flags = self.flags | ad_FL_SWIM;
			t1 = QCPP_ADDRESS(G->self, fld::flags, 496726);
			QCPP_STOREP(t1, QI((float)((int)E(G->self)->flags | (int)G->VR_ATT_DAGGER_)));
		}
		// if (!ad_walkmove (0, 0)) {
		t0 = qc::ad_walkmove(0.0f, 0.0f);
		if (!QI(t0))
		{
			// self.solid = ad_SOLID_NOT;
			game::self ().set (&qfields::solid, 0.0f);
			// setmodel(self,"");
			QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
			// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// self.think = ad_monster_spawn;
			game::self ().set (&qfields::think, G->ad_monster_spawn);
			// self.nextthink = time + 0.1 + random()*0.5;
			t0 = G->time + 0.100000001f;
			t1 = QI(qbi::random() * 0.5f);
			t0 = t0 + QF(t1);
			game::self ().set (&qfields::nextthink, t0);
			// return;
			return;
		}
		// self.solid = ad_SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// setmodel(self,"");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// if (self.ad_spawnnosight > 0) {
	if (E(G->self)->ad_spawnnosight > 0.0f)
	{
		// if (self.ad_attack_finished == ad_FALSE) {
		if (E(G->self)->ad_attack_finished == G->cVR_OffHand)
		{
			// if (self.ad_spawnnosighttime < 1) self.ad_spawnnosighttime = 30;
			if (E(G->self)->ad_spawnnosighttime < 1.0f)
			{
				game::self ().set (&qfields::ad_spawnnosighttime, 30.0f);
			}
			// self.ad_attack_finished = time + self.ad_spawnnosighttime;
			t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 496773);
			QCPP_STOREP(t1, QI(G->time + E(G->self)->ad_spawnnosighttime));
		}
		// self.lefty = ad_FALSE;
		game::self ().set (&qfields::lefty, 0.0f);
		// self.ad_oldenemy = checkclient();
		QBUILTIN(qb::checkclient);
		game::self ().set (&qfields::ad_oldenemy, Ent (I(OFS_RETURN)));
		// if (self.ad_oldenemy) {
		if (E(G->self)->ad_oldenemy)
		{
			// if (self.ad_oldenemy.flags & ad_FL_CLIENT) {
			if ((float)((int)E(E(G->self)->ad_oldenemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// ad_enemy_vis = ad_visible(self.ad_oldenemy);
				G->ad_enemy_vis = qc::ad_visible(QI(E(G->self)->ad_oldenemy.bits ()));
				// if (ad_enemy_vis) self.lefty = ad_TRUE;
				if (G->ad_enemy_vis != 0.0f)
				{
					game::self ().set (&qfields::lefty, G->TRUE_);
				}
				// if (self.ad_spawnnosight > 1) {
				if (E(G->self)->ad_spawnnosight > 1.0f)
				{
					// self.ad_enemydist = ad_range_distance(self.ad_oldenemy, ad_FALSE);
					F(OFS_RETURN) = qc::ad_range_distance(QI(E(G->self)->ad_oldenemy.bits ()), G->cVR_OffHand);
					game::self ().set (&qfields::ad_enemydist, F(OFS_RETURN));
					// if (self.ad_enemydist > self.ad_spawnnosight)
					t1 = QI(E(G->self)->ad_spawnnosight);
					if (E(G->self)->ad_enemydist > QF(t1))
					{
						// self.lefty = ad_FALSE;
						game::self ().set (&qfields::lefty, 0.0f);
					}
					// if (self.lefty == ad_TRUE && self.ad_attack_finished > time) {
				}
			}
		}
		t0 = E(G->self)->lefty == G->TRUE_;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_attack_finished > G->time);
		}
		if (t0 && QF(t1))
		{
			// self.think = ad_monster_spawn;
			game::self ().set (&qfields::think, G->ad_monster_spawn);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			// return;
			return;
		}
		// if (self.ad_think1) self.use = self.ad_think1; // different use function?
	}
	if (E(G->self)->ad_think1)
	{
		game::self ().set (&qfields::use, E(G->self)->ad_think1);
		// else self.use = ad_monster_use;    // default trigger event
	}
	else
	{
		game::self ().set (&qfields::use, G->ad_monster_use);
		// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
	}
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_classmove == ad_MON_MOVESTATIC) self.movetype = ad_MOVETYPE_NONE;
	if (E(G->self)->ad_classmove == G->FL_CLIENT_)
	{
		game::self ().set (&qfields::movetype, 0.0f);
		// else self.movetype = ad_MOVETYPE_STEP;   // Standard monster movement
	}
	else
	{
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel(self, self.mdl);     // Setup model
	}
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// self.skin = self.ad_skin_override;    // Restore any skins
	game::self ().set (&qfields::skin, E(G->self)->ad_skin_override);
	// self.frame = self.ad_frame_override;   // Restore any frames
	game::self ().set (&qfields::frame, E(G->self)->ad_frame_override);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (self.ad_delaymonstercount) {
	if (E(G->self)->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		game::self ().set (&qfields::ad_delaymonstercount, 0.0f);
		game::self ().set (&qfields::ad_nomonstercount, 0.0f);
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.ad_savedeffects > 0) self.effects = self.ad_savedeffects;
	if (E(G->self)->ad_savedeffects > 0.0f)
	{
		game::self ().set (&qfields::effects, E(G->self)->ad_savedeffects);
	}
	// if (self.ad_bouncegrenade) self.takedamage = ad_DAMAGE_YES;
	if (E(G->self)->ad_bouncegrenade != 0.0f)
	{
		game::self ().set (&qfields::takedamage, G->TRUE_);
		// else self.takedamage = ad_DAMAGE_AIM;   // Can receive damage
	}
	else
	{
		game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// self.velocity = '0 0 0';     // Make sure stationary
	}
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;     // used to stop death re-triggering
	game::self ().set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;  // Used for liquid content damage
	game::self ().set (&qfields::ad_liquidcheck, 0.0f);
	game::self ().set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0; // combined damage over 0.1s
	game::self ().set (&qfields::ad_dmgtimeframe, 0.0f);
	game::self ().set (&qfields::ad_dmgcombined, 0.0f);
	// if (!self.ad_pain_flinch) self.ad_pain_flinch = self.health;
	if (!QI(E(G->self)->ad_pain_flinch))
	{
		game::self ().set (&qfields::ad_pain_flinch, E(G->self)->health);
	}
	// if (!self.ad_switchoverride) self.ad_switchoverride = 1;
	if (!QI(E(G->self)->ad_switchoverride))
	{
		game::self ().set (&qfields::ad_switchoverride, 1.0f);
	}
	// ad_Resist_CheckRange(self);
	qc::ad_Resist_CheckRange(G->self.ofs ());
	// ad_setup_tethersystem();
	qc::ad_setup_tethersystem();
	// ad_setup_passivestate(self);
	qc::ad_setup_passivestate(G->self.ofs ());
	// if (self.ad_idletimer < 1) {
	if (E(G->self)->ad_idletimer < 1.0f)
	{
		// if (self.ad_classtype == ad_CT_MONSCORPION) self.ad_idletimer = time + 0.1 + random();
		if (E(G->self)->ad_classtype == G->ad_CT_MONSCORPION)
		{
			t0 = G->time + 0.100000001f;
			t0 = t0 + qbi::random();
			game::self ().set (&qfields::ad_idletimer, t0);
			// else self.ad_idletimer = time + 4 + (random() * 4);
		}
		else
		{
			t0 = G->time + 4.0f;
			t1 = QI(qbi::random() * 4.0f);
			t0 = t0 + QF(t1);
			game::self ().set (&qfields::ad_idletimer, t0);
			// if (!self.enemy) self.enemy = self.ad_movetarget = self.goalentity = world;
		}
	}
	if (!E(G->self)->enemy)
	{
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::enemy, G->world);
	}
	// self.ad_pausetime = time + ad_LARGE_TIMER;
	game::self ().set (&qfields::ad_pausetime, G->time + G->ad_LARGE_TIMER);
	// if (!self.ad_pain_timeout) self.ad_pain_timeout = 1; // Default
	if (!QI(E(G->self)->ad_pain_timeout))
	{
		game::self ().set (&qfields::ad_pain_timeout, 1.0f);
	}
	// if (ad_skill == ad_SKILL_HARD) self.ad_pain_timeout = self.ad_pain_timeout + 1;
	if (G->ad_skill == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::ad_pain_timeout, E(G->self)->ad_pain_timeout + 1.0f);
	}
	// if (ad_skill == ad_SKILL_NIGHTMARE) self.ad_pain_timeout = self.ad_pain_timeout + 3;
	if (G->ad_skill == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		game::self ().set (&qfields::ad_pain_timeout, E(G->self)->ad_pain_timeout + 3.0f);
	}
	// if (self.ad_exactskin > 0) self.skin = rint(self.ad_exactskin);
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(E(G->self)->ad_exactskin);
		game::self ().set (&qfields::skin, F(OFS_RETURN));
		// else if (self.ad_randomskin > 1) self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else if (E(G->self)->ad_randomskin > 1.0f)
	{
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (E(G->self)->ad_randomskin + -1.0f));
		game::self ().set (&qfields::skin, F(OFS_RETURN));
	}
	// if (self.skin < 0) self.skin = 0; // Double check no negatives
	if (E(G->self)->skin < 0.0f)
	{
		game::self ().set (&qfields::skin, 0.0f);
	}
	// self.ideal_yaw = self.angles * '0 1 0';
	QSETF(G->self, fld::ideal_yaw, 496972, qdot(E(G->self)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if (self.ad_classmove == ad_MON_MOVEFLY ) { // Flying Monsters
	if (E(G->self)->ad_classmove == G->VR_ATT_DAGGER_)
	{
		// if (!self.yaw_speed) self.yaw_speed = 15;
		if (!QI(E(G->self)->yaw_speed))
		{
			game::self ().set (&qfields::yaw_speed, 15.0f);
		}
		// self.flags = self.flags | ad_FL_FLY;
		game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->TRUE_));
		// else if (self.ad_classmove == ad_MON_MOVESWIM ) { // Swimming Monsters
	}
	else if (E(G->self)->ad_classmove == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (!self.yaw_speed) self.yaw_speed = 10;
		if (!QI(E(G->self)->yaw_speed))
		{
			game::self ().set (&qfields::yaw_speed, 10.0f);
		}
		// self.flags = self.flags | ad_FL_SWIM;
		game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->VR_ATT_DAGGER_));
		// else {
		// if (!self.yaw_speed) self.yaw_speed = 20;
	}
	else if (!QI(E(G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	// if (self.view_ofs_z == 0) {
	if (E(G->self)->view_ofs.z == 0.0f)
	{
		// if (self.maxs_z <= ad_MON_VIEWOFS) self.view_ofs_z = self.maxs_z*0.5;
		if (E(G->self)->maxs.z <= G->IID_NAILS_)
		{
			QSETF(G->self, fld::view_ofs_z, 497010, E(G->self)->maxs.z * 0.5f);
			// else self.view_ofs_z = ad_MON_VIEWOFS;
		}
		else
		{
			QSETF(G->self, fld::view_ofs_z, 497013, G->IID_NAILS_);
			// if ((self.spawnflags & ad_MON_ONFLOOR) && self.ad_classgroup == ad_CG_ZOMBIE) {
		}
	}
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->ad_classgroup == G->ad_CG_ZOMBIE);
	}
	if (t0 && QF(t1))
	{
		// if (self.ad_classtype == ad_CT_MONZOMBIEK) ad_zombiek_onground(ad_MONAI_ZOMBIEFLR);
		if (E(G->self)->ad_classtype == G->ad_CT_MONZOMBIEK)
		{
			qc::ad_zombiek_onground(G->TRUE_);
			// return;
			return;
		}
		// else ad_zombie_onground(ad_MONAI_ZOMBIEFLR);
		qc::ad_zombie_onground(G->TRUE_);
		// return;
		return;
	}
	// if (self.ad_minion_active) {
	if (E(G->self)->ad_minion_active != 0.0f)
	{
		// self.angles = vectoangles(self.enemy.origin - self.origin);
		QBUILTIN(qb::vectoangles, E(E(G->self)->enemy)->origin - E(G->self)->origin);
		QSETV3(G->self, fld::angles, 497040, QV(OFS_RETURN));
		// self.angles_x = self.angles_z = 0;
		QSETF(G->self, fld::angles_z, 497042, 0.0f);
		QSETF(G->self, fld::angles, 497044, 0.0f);
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_pain_finished = time + 1.2;
		game::self ().set (&qfields::ad_pain_finished, G->time + 1.20000005f);
		// self.ad_th_stand();
		QCALLD(E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (((self.ad_classtype == ad_CT_MONGARGOYLE && (self.spawnflags & ad_MON_GARGOYLE_PERCH)) ||
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONGARGOYLE;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	t0 = t0 && QF(t1);
	if (!QI(t0))
	{
		// self.ad_classtype == ad_CT_MONGAUNT) && (self.spawnflags & ad_MON_GAUNT_PERCH) )
		t1 = QI(E(G->self)->ad_classtype == G->ad_CT_MONGAUNT);
	}
	t0 = t0 || QF(t1);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF(t1))
	{
		// self.flags = self.flags | ad_FL_FLY; // Stop any ground checks
		game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->TRUE_));
		// self.ad_th_stand();
		QCALLD(E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (((((self.ad_classtype == ad_CT_MONSPIDER && (self.spawnflags & ad_MON_SPIDER_CEILING)) ||
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONSPIDER;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	t0 = t0 && QF(t1);
	if (!QI(t0))
	{
		// self.ad_classtype == ad_CT_MONSWAMPLING) && (self.spawnflags & ad_MON_SWAMPLING_CEILING)) ||
		t1 = QI(E(G->self)->ad_classtype == G->ad_CT_MONSWAMPLING);
	}
	t0 = t0 || QF(t1);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	t0 = t0 && QF(t1);
	if (!QI(t0))
	{
		// self.ad_classtype == ad_CT_MONVORELING) && (self.spawnflags & ad_MON_VORELING_CEILING)) {
		t1 = QI(E(G->self)->ad_classtype == G->ad_CT_MONVORELING);
	}
	t0 = t0 || QF(t1);
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF(t1))
	{
		// traceline (self.origin, self.origin+'0 0 4096', ad_TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 4096.0f), G->TRUE_, G->self);
		// if (pointcontents(trace_endpos) == ad_CONTENT_EMPTY) {
		QBUILTIN(qb::pointcontents, G->trace_endpos);
		if (F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// self.flags = self.flags | ad_FL_FLY; // Stop any ground checks
			t1 = QCPP_ADDRESS(G->self, fld::flags, 497112);
			QCPP_STOREP(t1, QI((float)((int)E(G->self)->flags | (int)G->TRUE_)));
			// self.ad_classmove = ad_MON_MOVEFLY;  // Avoid ground check function
			game::self ().set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
			// self.origin = trace_endpos;   // Move critter to ceiling
			game::self ().set (&qfields::origin, G->trace_endpos);
			// setorigin(self, self.origin);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
			// self.view_ofs = '0 0 -24';
			game::self ().set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, -24.0f));
			// self.yaw_speed = 20;  // Ground yaw speed
			game::self ().set (&qfields::yaw_speed, 20.0f);
			// setsize(self, '-16 -16 -24', '16 16 0');
			QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 0.0f));
			// else {
			// dprint("\b[MONSTER]\b Trying to place on ceiling, no space!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68036, "......... Trying to place on ceiling, no space!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			return;
			// if (self.ad_classmove == ad_MON_MOVEWALK) {
		}
	}
	if (E(G->self)->ad_classmove == G->TRUE_)
	{
		// self.origin_z = self.origin_z + 1;
		t1 = QCPP_ADDRESS(G->self, fld::origin_z, 497143);
		QCPP_STOREP(t1, QI(E(G->self)->origin.z + 1.0f));
		// droptofloor();
		QBUILTIN(qb::droptofloor);
		// if (!ad_walkmove(0,0)) {
		t0 = qc::ad_walkmove(0.0f, 0.0f);
		if (!QI(t0))
		{
			// self.lip = ad_TRUE;
			game::self ().set (&qfields::lip, G->TRUE_);
			// if (ad_CheckZeroVector(self.ad_idmins) == ad_FALSE) {
			F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->self)->ad_idmins);
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				// self.ad_bbmins = self.ad_idmins; self.ad_bbmaxs = self.ad_idmaxs;
				game::self ().set (&qfields::ad_bbmins, E(G->self)->ad_idmins);
				game::self ().set (&qfields::ad_bbmaxs, E(G->self)->ad_idmaxs);
				// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore ID BB size
				QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
				// self.origin_z = self.origin_z + 1;
				t1 = QCPP_ADDRESS(G->self, fld::origin_z, 497169);
				QCPP_STOREP(t1, QI(E(G->self)->origin.z + 1.0f));
				// droptofloor();
				QBUILTIN(qb::droptofloor);
				// if (ad_walkmove(0,0)) self.lip = ad_FALSE;
				t0 = qc::ad_walkmove(0.0f, 0.0f) != 0.0f;
				if (QI(t0))
				{
					game::self ().set (&qfields::lip, 0.0f);
				}
				// if (pointcontents(self.origin) == ad_CONTENT_EMPTY) self.lip = ad_FALSE;
			}
			QBUILTIN(qb::pointcontents, E(G->self)->origin);
			if (F(OFS_RETURN) == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				game::self ().set (&qfields::lip, 0.0f);
			}
			// if (self.lip) {
			if (E(G->self)->lip != 0.0f)
			{
				// dprint ("\b[STUCK]\b "); dprint (self.classname);
				QBUILTIN(qb::dprint, QSTR(68037, "....... "));
				QBUILTIN(qb::dprint, E(G->self)->classname.bits ());
				// dprint (" at "); dprint (vtos(self.origin));
				QBUILTIN(qb::dprint, QSTR(53810, " at "));
				QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
				// dprint ("\n");
				QBUILTIN(qb::dprint, QSTR(53510, "\n"));
				// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
				qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
				// ad_monster_remove_kill(self, ad_FALSE, ad_TRUE);
				qc::ad_monster_remove_kill(G->self.ofs (), G->cVR_OffHand, G->TRUE_);
				// return;
				return;
			}
			// if (!self.ad_bodyphased) {
		}
	}
	if (!QI(E(G->self)->ad_bodyphased))
	{
		// if (self.ad_nospawndamage == 0)
		if (E(G->self)->ad_nospawndamage == 0.0f)
		{
			// ad_spawn_tdeath(self.origin, self); // 50K damage!
			qc::ad_spawn_tdeath(E(G->self)->origin, G->self.ofs ());
		}
		// if (self.spawnflags & ad_MON_SPAWN_DELAY && !(self.spawnflags & ad_MON_SPAWN_NOGFX))
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
		}
		if (t0 && QF(t1))
		{
			// ad_spawn_tfog(self.origin);
			qc::ad_spawn_tfog(E(G->self)->origin);
		}
		// if (self.ad_classtype == ad_CT_MONHELLK && self.spawnflags & ad_MON_POINT_KNIGHT) {
	}
	t0 = E(G->self)->ad_classtype == G->VR_ESHOVE_DECEL_;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	}
	if (t0 && QF(t1))
	{
		// self.nextthink = time + 0.1 + random()*0.5;
		t0 = G->time + 0.100000001f;
		t1 = QI(qbi::random() * 0.5f);
		t0 = t0 + QF(t1);
		game::self ().set (&qfields::nextthink, t0);
		// self.think = self.ad_th_stand;   // statue function
		game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (self.ad_spawnstatue && self.spawnflags & ad_MON_STATUE) {
	t0 = E(G->self)->ad_spawnstatue;
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	}
	if (t0 && QF(t1))
	{
		// self.takedamage = ad_DAMAGE_NO;  // No damage till wakeup
		game::self ().set (&qfields::takedamage, 0.0f);
		// self.nextthink = time + 0.1 + random()*0.5;
		t0 = G->time + 0.100000001f;
		t1 = QI(qbi::random() * 0.5f);
		t0 = t0 + QF(t1);
		game::self ().set (&qfields::nextthink, t0);
		// self.think = self.ad_th_stand;   // statue function
		game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (self.ad_classtype == ad_CT_MONFLOYD && self.spawnflags & ad_MON_FLOYDCUSTOM) {
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONFLOYD;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_));
	}
	if (t0 && QF(t1))
	{
		// self.nextthink = time + 0.1 + random()*0.5;
		t0 = G->time + 0.100000001f;
		t1 = QI(qbi::random() * 0.5f);
		t0 = t0 + QF(t1);
		game::self ().set (&qfields::nextthink, t0);
		// self.think = self.ad_th_stand;   // custom function
		game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (self.ad_classtype == ad_CT_MONSEEKER && self.spawnflags & ad_MON_SEEK_SHIELD) {
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONSEEKER;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF(t1))
	{
		// self.takedamage = ad_DAMAGE_NO;  // No damage till wakeup
		game::self ().set (&qfields::takedamage, 0.0f);
		// self.nextthink = time + 0.1 + random()*0.5;
		t0 = G->time + 0.100000001f;
		t1 = QI(qbi::random() * 0.5f);
		t0 = t0 + QF(t1);
		game::self ().set (&qfields::nextthink, t0);
		// self.think = self.ad_th_stand;   // statue function
		game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (self.ad_classtype == ad_CT_MONSWEEPER && self.spawnflags & ad_MON_SWEEPER_SHIELD) {
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONSWEEPER;
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF(t1))
	{
		// self.takedamage = ad_DAMAGE_YES;  // Resist damage only till wakeup
		game::self ().set (&qfields::takedamage, G->TRUE_);
		// self.nextthink = time + 0.1 + random()*0.5;
		t0 = G->time + 0.100000001f;
		t1 = QI(qbi::random() * 0.5f);
		t0 = t0 + QF(t1);
		game::self ().set (&qfields::nextthink, t0);
		// self.think = self.ad_th_stand;   // statue function
		game::self ().set (&qfields::think, E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// if (self.ad_classtype == ad_CT_MONSKULLW && self.ad_bodyphased == ad_MONAI_SKULLWINVIS) {
	t0 = E(G->self)->ad_classtype == G->ad_CT_MONSKULLW;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_bodyphased == G->VR_ATT_DAGGER_);
	}
	if (t0 && QF(t1))
	{
		// self.takedamage = ad_DAMAGE_NO;
		game::self ().set (&qfields::takedamage, 0.0f);
		// self.solid = ad_SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// setmodel(self,"");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	}
	// if (self.health > 0) ad_monster_targets();
	if (E(G->self)->health > 0.0f)
	{
		qc::ad_monster_targets();
	}
	// };
}

// ad/ad_monsters.qc:1037
void ad_monster_spawndelay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_spawndelay, 7);
	const Ent self = game::self ();
	// self.think = ad_monster_spawn;
	self.set (&qfields::think, G->ad_monster_spawn);
	// self.nextthink = time + self.ad_spawndelay;
	self.set (&qfields::nextthink, G->time + self->ad_spawndelay);
	// };
}

// ad/ad_monsters.qc:1046
void ad_monster_bbox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_bbox, 3);
	const Ent self = game::self ();
	// if (self.ad_bboxtype == ad_BBOX_CUSTOM) return;
	if (self->ad_bboxtype == G->ad_BBOX_CUSTOM)
	{
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_TINY)
	if (self->ad_bboxtype == G->TRUE_)
	{
		// { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 16'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 16.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_BRKTINY)
	if (self->ad_bboxtype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// { self.ad_bbmins = '-15 -15 -24'; self.ad_bbmaxs = '15 15 16'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-15.0f, -15.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(15.0f, 15.0f, 16.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_SQUARE)
	if (self->ad_bboxtype == G->VR_ATT_DAGGER_)
	{
		// { self.ad_bbmins = '-20 -20 -20'; self.ad_bbmaxs = '20 20 20'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-20.0f, -20.0f, -20.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(20.0f, 20.0f, 20.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_SHORT)
	if (self->ad_bboxtype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 32'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 32.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_TALL)
	if (self->ad_bboxtype == G->AID_LAVA_NAILS_)
	{
		// { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 40'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 40.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_XTALL)
	if (self->ad_bboxtype == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 64'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 64.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_WIDE)
	if (self->ad_bboxtype == G->AID_PLASMA_)
	{
		// { self.ad_bbmins = '-24 -24 -24'; self.ad_bbmaxs = '24 24 40'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-24.0f, -24.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(24.0f, 24.0f, 40.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_GIANT)
	if (self->ad_bboxtype == G->FL_CLIENT_)
	{
		// { self.ad_bbmins = '-24 -24 -24'; self.ad_bbmaxs = '24 24 64'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-24.0f, -24.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(24.0f, 24.0f, 64.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_MASSIVE)
	if (self->ad_bboxtype == G->MOVETYPE_BOUNCE_)
	{
		// { self.ad_bbmins = '-32 -32 -24'; self.ad_bbmaxs = '32 32 64'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-32.0f, -32.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(32.0f, 32.0f, 64.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_XMASSIVE)
	if (self->ad_bboxtype == G->IID_EMPATHY_SHIELDS_)
	{
		// { self.ad_bbmins = '-32 -32 -24'; self.ad_bbmaxs = '32 32 80'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-32.0f, -32.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(32.0f, 32.0f, 80.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_DOG)
	if (self->ad_bboxtype == G->VR_MELEE_JUMP_)
	{
		// { self.ad_bbmins = '-20 -20 -24'; self.ad_bbmaxs = '20 20 16'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-20.0f, -20.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(20.0f, 20.0f, 16.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_FISH)
	if (self->ad_bboxtype == G->IID_LAVA_NAILGUN_)
	{
		// { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 24'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 24.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_FISHS)
	if (self->ad_bboxtype == G->FL_MONSTER_)
	{
		// { self.ad_bbmins = '-12 -12 -14'; self.ad_bbmaxs = '12 12 14'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-12.0f, -12.0f, -14.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(12.0f, 12.0f, 14.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_EEL)
	if (self->ad_bboxtype == G->IID_PLASMA_GUN_)
	{
		// { self.ad_bbmins = '-16 -16 -16'; self.ad_bbmaxs = '16 16 16'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -16.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 16.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_HYDRA)
	if (self->ad_bboxtype == G->IID_LAVA_NAILS_)
	{
		// { self.ad_bbmins = '-20 -20 -16'; self.ad_bbmaxs = '20 20 16'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-20.0f, -20.0f, -16.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(20.0f, 20.0f, 16.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_JUSTICE)
	if (self->ad_bboxtype == G->IID_ANTIGRAV_)
	{
		// { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 56'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 56.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_GOLEM)
	if (self->ad_bboxtype == G->MG3_BASE_HEALTH_)
	{
		// { self.ad_bbmins = '-28 -28 -24'; self.ad_bbmaxs = '28 28 80'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-28.0f, -28.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(28.0f, 28.0f, 80.0f));
		// };
		return;
	}
	// else if (self.ad_bboxtype == ad_BBOX_PSYDER)
	if (self->ad_bboxtype == G->VR_MELEE_TIPJUMP_)
	{
		// { self.ad_bbmins = '-32 -32 16'; self.ad_bbmaxs = '32 32 168'; }
		self.set (&qfields::ad_bbmins, glm::vec3(-32.0f, -32.0f, 16.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3(32.0f, 32.0f, 168.0f));
		// };
		return;
	}
	// else { self.ad_bbmins = '-16 -16 -24'; self.ad_bbmaxs = '16 16 40'; }
	self.set (&qfields::ad_bbmins, glm::vec3(-16.0f, -16.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3(16.0f, 16.0f, 40.0f));
	// };
}

// ad/ad_monsters.qc:1109
float ad_monster_checkspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_checkspawn, 2);
	bool t0;
	// if (deathmatch) { remove(self); return ad_TRUE; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return G->TRUE_;
	}
	// if (cvar("nomonsters") != 0) { remove(self); return ad_TRUE; }
	t0 = QBUILTINF(qb::cvar, QSTR(68086, "nomonsters")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::remove, G->self);
		return G->TRUE_;
	}
	// if (ad_check_nightmare() == ad_TRUE) return ad_TRUE;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return G->TRUE_;
	}
	// if (ad_check_coop() == ad_TRUE) return ad_TRUE;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_monsters.qc:1128
void ad_monster_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_start, 1);
	const Ent self = game::self ();
	int t0, t1;
	// VR_AD_MonsterSetup();
	qc::VR_AD_MonsterSetup();
	// self.flags = ad_FL_MONSTER;   // Always reset this flag
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_ticktimer = 0.1;    // Model animations at 10fps
	self.set (&qfields::ad_ticktimer, 0.100000001f);
	// self.ad_skin_override = self.skin;  // Save for later
	self.set (&qfields::ad_skin_override, self->skin);
	// self.ad_frame_override = self.frame;
	self.set (&qfields::ad_frame_override, self->frame);
	// if (self.effects) {
	if (self->effects != 0.0f)
	{
		// dprint("\b[MONSTER]\b Effects flag active\n");
		QBUILTIN(qb::dprint, QSTR(68087, "......... Effects flag active\n"));
		// self.ad_savedeffects = self.effects;
		self.set (&qfields::ad_savedeffects, self->effects);
	}
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.max_health = self.health;  // Save max health
	t1 = QCPP_ADDRESS(G->self, fld::max_health, 497543);
	QCPP_STOREP(t1, QI(self->health));
	// if (!self.ad_gibhealth) self.ad_gibhealth = 0 - self.health; // Default gib health
	if (!QI(self->ad_gibhealth))
	{
		t1 = QCPP_ADDRESS(G->self, fld::ad_gibhealth, 497549);
		QCPP_STOREP(t1, QI(0.0f - self->health));
	}
	// if (self.ad_turrethealth < 0 || self.ad_turrethealth > 1) self.ad_turrethealth = 0.5;
	t0 = QI(self->ad_turrethealth < 0.0f);
	if (!t0)
	{
		t1 = QI(self->ad_turrethealth > 1.0f);
	}
	if (QF(t0) || QF(t1))
	{
		self.set (&qfields::ad_turrethealth, 0.5f);
	}
	// if (self.jump_flag < 0) self.jump_flag = ad_LARGE_TIMER;
	if (self->jump_flag < 0.0f)
	{
		self.set (&qfields::jump_flag, G->ad_LARGE_TIMER);
	}
	// if (!self.ad_th_checkattack) self.ad_th_checkattack = ad_CheckAttack;
	if (!self->ad_th_checkattack)
	{
		self.set (&qfields::ad_th_checkattack, G->ad_CheckAttack);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_MONSTERS;
	if (!QI(self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, G->VR_SHOVE_FRICTION_);
	}
	// if (self.ad_no_zaware && ad_developer > 0 && !ad_query_configflag(ad_SVR_DEVHELPER))
	t0 = QI(self->ad_no_zaware);
	t1 = QI(G->ad_developer > 0.0f);
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(!qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
	}
	if (QF(t0) && QF(t1))
	{
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_WHITE);
		qc::ad_spawn_marker(self->origin + glm::vec3(0.0f, 0.0f, 32.0f), G->AID_LAVA_NAILS_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// if (self.spawnflags & ad_MON_SPAWN_DELAY && self.targetname == "") {
	t0 = QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SEQ(self->targetname, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		// dprint("\b[MONSTER]\b Cannot delay spawn without targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68088, "......... Cannot delay spawn without targetname!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0)  {
	t0 = QI(self->ad_nomonstercount > 0.0f);
	if (!t0)
	{
		t1 = QI(self->ad_delaymonstercount > 0.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// if (world.ad_no_moncountdevmsg <= 0) {
		if (E(G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			// dprint("\b[MONSTER]\b ("); dprint(self.targetname);
			QBUILTIN(qb::dprint, QSTR(68089, "......... ("));
			QBUILTIN(qb::dprint, self->targetname.bits ());
			// dprint(") - no monster count\n");
			QBUILTIN(qb::dprint, QSTR(68090, ") - no monster count\n"));
		}
		// else total_monsters = total_monsters + 1;
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
		// if (self.armorvalue || self.armortype) {
	}
	t0 = QI(self->armorvalue);
	if (QF(t0) || self->armortype)
	{
		// dprint("\b[MAPHACKS]\b Using armor on monsters, use health key instead!\n");
		QBUILTIN(qb::dprint, QSTR(68091, ".......... Using armor on monsters, use health key instead!\n"));
	}
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// setmodel(self, ad_string_null);
		QBUILTIN(qb::setmodel, G->self, G->ad_string_null);
		// self.solid = ad_SOLID_NOT;    // No world interaction
		self.set (&qfields::solid, 0.0f);
		// self.use = ad_monster_spawn;   // Wait for trigger
		self.set (&qfields::use, G->ad_monster_spawn);
		// if (self.ad_spawndelay != 0) {
		if (self->ad_spawndelay != 0.0f)
		{
			// if (self.ad_spawndelay <= 0) self.ad_spawndelay = 0.1 + random()*0.4;
			if (self->ad_spawndelay <= 0.0f)
			{
				t0 = QI(qbi::random() * 0.400000006f);
				self.set (&qfields::ad_spawndelay, 0.100000001f + QF(t0));
			}
			// self.use = ad_monster_spawndelay;
			self.set (&qfields::use, G->ad_monster_spawndelay);
		}
		// ad_monster_devmarker(self);
		qc::ad_monster_devmarker(G->self.ofs ());
		// };
		return;
	}
	// self.nextthink = time + 0.1 + random()*0.4;
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::random() * 0.400000006f);
	t0 = QI(QF(t0) + QF(t1));
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_monster_spawn;
	self.set (&qfields::think, G->ad_monster_spawn);
	// };
}

// ad/ad_monsters.qc:1218
void ad_walkmonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_walkmonster_start_go, 2);
	// void() ad_walkmonster_start_go = { remove(self); return; };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(497666, 1, 14); // remove
}

// ad/ad_monsters.qc:1219
void ad_flymonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_flymonster_start_go, 2);
	// void() ad_flymonster_start_go = { remove(self); return; };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(497669, 1, 14); // remove
}

// ad/ad_monsters.qc:1220
void ad_swimmonster_start_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swimmonster_start_go, 2);
	// void() ad_swimmonster_start_go = { remove(self); return; };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(497672, 1, 14); // remove
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_monster_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_use ();
	QCPP_DONEG();
}
void ad_monster_liquid_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_liquid_check ();
	QCPP_DONEG();
}
void ad_monster_idle_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_idle_sound ();
	QCPP_DONEG();
}
void ad_monster_sightsound ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_sightsound ();
	QCPP_DONEG();
}
void ad_monster_footstep ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_footstep (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_monster_death_precheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_death_precheck ();
	QCPP_DONEG();
}
void ad_monster_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_fade ();
	QCPP_DONEG();
}
void ad_monster_death_postcheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_death_postcheck ();
	QCPP_DONEG();
}
void ad_monster_deadbody_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_deadbody_check ();
	QCPP_DONEG();
}
void ad_monster_death_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_death_use ();
	QCPP_DONEG();
}
void ad_monster_remove_kill ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_remove_kill (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_monster_pain_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_pain_check (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_monster_targets ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_targets ();
	QCPP_DONEG();
}
void ad_monster_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_spawn ();
	QCPP_DONEG();
}
void ad_monster_spawndelay ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_spawndelay ();
	QCPP_DONEG();
}
void ad_monster_bbox ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_bbox ();
	QCPP_DONEG();
}
void ad_monster_checkspawn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_monster_checkspawn ();
}
void ad_monster_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_start ();
	QCPP_DONEG();
}
void ad_walkmonster_start_go ()
{
	float *const qg = qcvm->globals;
	qc::ad_walkmonster_start_go ();
	QCPP_DONEG();
}
void ad_flymonster_start_go ()
{
	float *const qg = qcvm->globals;
	qc::ad_flymonster_start_go ();
	QCPP_DONEG();
}
void ad_swimmonster_start_go ()
{
	float *const qg = qcvm->globals;
	qc::ad_swimmonster_start_go ();
	QCPP_DONEG();
}
} // namespace qct
