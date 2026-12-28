// ad_monsters.cpp -- the game code of QuakeC's ad/ad_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_monsters.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_model_fade = 9780;
constexpr int ad_monster_ThrowGib = 10088;
constexpr int ad_FoundTarget = 10163;
constexpr int ad_CheckAttack = 10261;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {68024}; // ") at ("
constexpr game::StrImm at_2 {53810}; // " at "
constexpr game::StrImm cannot_delay_spawn_without_targetname_nl {68088}; // "......... Cannot delay spawn without targetname!\n"
constexpr game::StrImm cannot_kill_bosses_this_way_nl {68029}; // ".......... Cannot kill bosses this way!\n"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68023}; // "......... ("
constexpr game::StrImm dot_dot_dot_dot_dot_dot_2 {68027}; // ".......... "
constexpr game::StrImm dot_dot_dot_dot_dot_dot_3 {68037}; // "....... "
constexpr game::StrImm dot_dot_dot_dot_dot_dot_4 {68089}; // "......... ("
constexpr game::StrImm dropped_dead_nl {68028}; // " dropped dead!\n"
constexpr game::StrImm effects_flag_active_nl {68087}; // "......... Effects flag active\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fc {68026}; // ") FC ("
constexpr game::StrImm in {68025}; // ") in ("
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm no_monster_count_nl {68090}; // ") - no monster count\n"
constexpr game::StrImm nomonsters {68086}; // "nomonsters"
constexpr game::StrImm trying_to_place_on_ceiling_no {68036}; // "......... Trying to place on ceiling, no space!\n"
constexpr game::StrImm using_armor_on_monsters_use_health {68091}; // ".......... Using armor on monsters, use health key instea..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_monsters.qc:51
void ad_monster_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_use);
	if (E (G->self)->enemy)
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if ((((((E (G->self)->ad_classtype == qk::ad_CT_MONSPIDER) &&
	        (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SPIDER_CEILING)) ||
	       (E (G->self)->ad_classtype == qk::ad_CT_MONSWAMPLING)) &&
	      (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWAMPLING_CEILING)) ||
	     (E (G->self)->ad_classtype == qk::ad_CT_MONVORELING)) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_VORELING_CEILING))
	{
		game::self ().set (&qfields::enemy, G->ad_activator);
		if (E (G->ad_activator)->ad_classtype != qk::ad_CT_PLAYER)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		if ((float)((int)E (G->ad_activator)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		QCALLD (E (G->self)->ad_th_run);
		return;
	}
	if (E (G->ad_activator)->ad_classtype != qk::ad_CT_PLAYER)
	{
		return;
	}
	if ((float)((int)E (G->ad_activator)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::enemy, G->ad_activator);
	if (E (G->self)->ad_wakeuptrigger && E (G->self)->ad_th_wakeup.bits ())
	{
		// Trigger no longer needed, reset
		game::self ().set (&qfields::ad_wakeuptrigger, 0.0f);
		// Setup goals and warn other monsters
		qc::ad_FoundHuntTarget (game::self (), 1.0f);
		QCALLD (E (G->self)->ad_th_wakeup);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_FoundTarget));
}

// ad/ad_monsters.qc:104
void ad_monster_liquid_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_liquid_check);
	float ad_monster_dmg;
	if (E (G->self)->ad_no_liquiddmg != 0.0f)
	{
		return;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_LIQDAM) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->ad_liquidcheck > G->time)
	{
		return;
	}
	QSETF (G->self, fld::ad_liquidcheck, 495653, G->time + qk::ad_LIQUID_TIMER);
	glm::vec3 ad_monster_feet = E (G->self)->origin;
	ad_monster_feet.z = ad_monster_feet.z + E (G->self)->mins.z;
	game::self ().set (&qfields::ad_liquidbase, bi::pointcontents (ad_monster_feet));
	if (G->ad_framecount < 50.0f)
	{
		if ((E (G->self)->ad_liquidbase == qk::CONTENT_SLIME) || (E (G->self)->ad_liquidbase == qk::CONTENT_LAVA))
		{
			game::self ().set (&qfields::ad_no_liquiddmg, 1.0f);
			qc::ad_spawn_marker (E (G->self)->origin, 0.0f);
			game::dprint (qstr::dot_dot_dot_dot_dot_dot,
			              E (G->self)->classname,
			              qstr::at,
			              E (G->self)->origin,
			              qstr::in,
			              E (G->self)->ad_liquidbase,
			              qstr::fc,
			              G->ad_framecount,
			              qstr::nl);
			return;
		}
		// if (self.ad_liquidbase == ad_CONTENT_SLIME) ad_monster_dmg = ad_SLIME_DAMAGE * ad_MON_MULTIPLIER;
	}
	if (E (G->self)->ad_liquidbase == qk::CONTENT_SLIME)
	{
		ad_monster_dmg = 40.0f;
		// else if (self.ad_liquidbase == ad_CONTENT_LAVA) ad_monster_dmg = ad_LAVA_DAMAGE * ad_MON_MULTIPLIER;
	}
	else if (E (G->self)->ad_liquidbase == qk::CONTENT_LAVA)
	{
		ad_monster_dmg = 100.0f;
	}
	else
	{
		return;
	}
	if (E (G->self)->health < (ad_monster_dmg + 5.0f))
	{
		ad_monster_dmg = E (G->self)->health + 5.0f;
		game::self ().set (&qfields::ad_gibondeath, 1.0f);
	}
	// Always pain
	game::self ().set (&qfields::ad_pain_finished, 0.0f);
	qc::ad_T_Damage (G->self, G->world, G->world, ad_monster_dmg, qk::ad_DAMARMOR);
}

// ad/ad_monsters.qc:162
void ad_monster_idle_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_idle_sound);
	if (!QI ((float)((int)self->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	if (self->ad_idletimer > G->time)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_NOIDLE) != 0.0f)
	{
		return;
	}
	float t0 = G->time + 5.0f;
	t0 = t0 + (qbi::random () * 3.0f);
	float t1 = QF (QCPP_ADDRESS (self, fld::ad_idletimer, 495750));
	QCPP_STOREP (QI (t1), QI (t0));
	t0 = !self->ad_idlemoreoften;
	if (QI (t0))
	{
		t1 = qbi::random () > qk::ad_MON_IDLE_SOUND;
	}
	if (t0 && t1)
	{
		return;
	}
	t0 = self->enemy.bits ();
	if (QI (t0))
	{
		t1 = QCPP_SNE (self->ad_idle_soundcom, qstr::empty);
	}
	if (t0 && t1)
	{
		if (QI (QCPP_SNE (self->ad_idle_soundcom2, qstr::empty)))
		{
			if (qbi::random () < 0.5f)
			{
				qc::sound (self, qk::CHAN_VOICE, self->ad_idle_soundcom, 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_VOICE, self->ad_idle_soundcom2, 1.0f, qk::ATTN_NORM);
			return;
		}
		qc::sound (self, qk::CHAN_VOICE, self->ad_idle_soundcom, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QI (QCPP_SNE (self->ad_idle_sound2, qstr::empty)))
	{
		if (qbi::random () < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_idle_sound, 1.0f, qk::ATTN_NORM);
			return;
		}
		qc::sound (self, qk::CHAN_VOICE, self->ad_idle_sound2, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->ad_idle_sound, 1.0f, qk::ATTN_NORM);
}

// ad/ad_monsters.qc:196
void ad_monster_sightsound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_sightsound);
	if (!QI ((float)((int)self->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	if (QCPP_SNOT (self->ad_sight_sound))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_NOSIGHT) != 0.0f)
	{
		return;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	if (self->ad_sight_timeout < G->time)
	{
		// Use pre-defined reset values
		self.set (&qfields::ad_sight_timeout, G->time + qk::ad_MON_SIGHTSOUND);
		float ad_rsnd = qbi::random ();
		if (self->ad_sight_count == 2.0f)
		{
			if (ad_rsnd < 0.5f)
			{
				qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound, 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound2, 1.0f, qk::ATTN_NORM);
			return;
		}
		if (self->ad_sight_count == 3.0f)
		{
			if (ad_rsnd < 0.300000012f)
			{
				qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound, 1.0f, qk::ATTN_NORM);
				return;
			}
			if (ad_rsnd < 0.600000024f)
			{
				qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound2, 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound3, 1.0f, qk::ATTN_NORM);
			return;
		}
		if (self->ad_sight_count == 4.0f)
		{
			if (ad_rsnd < 0.25f)
			{
				qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound, 1.0f, qk::ATTN_NORM);
				return;
			}
			if (ad_rsnd < 0.5f)
			{
				qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound2, 1.0f, qk::ATTN_NORM);
				return;
			}
			if (ad_rsnd < 0.75f)
			{
				qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound3, 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound4, 1.0f, qk::ATTN_NORM);
			return;
		}
		qc::sound (self, qk::CHAN_BODY, self->ad_sight_sound, 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_monsters.qc:241
void ad_monster_footstep (Ent self, float ad_altfoot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_footstep);
	float ad_footstep, ad_footstepnext, ad_footvol;
	int ad_footstepwav;
	// Default(0) = ON
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) != 0.0f)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	if (self->movetype == qk::MOVETYPE_NOCLIP)
	{
		return;
	}
	if (self->watertype < qk::CONTENT_EMPTY)
	{
		return;
	}
	if (self->ad_steptype == qk::ad_FS_FLYING)
	{
		return;
	}
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ad_footvol = 0.200000003f + (qbi::random () * 0.600000024f);
	}
	else if (self->enemy)
	{
		ad_footvol = 1.0f;
	}
	else if (self->ad_classtype == qk::ad_CT_MONDOG)
	{
		ad_footvol = 0.200000003f + (qbi::random () * 0.600000024f);
	}
	else
	{
		ad_footvol = 0.699999988f + (qbi::random () * 0.300000012f);
	}
	if (ad_altfoot != 0.0f)
	{
		ad_footstep = self->ad_altsteptype;
		if (self->ad_altsteplast < 1.0f)
		{
			self.set (&qfields::ad_altsteplast, qbi::rint (1.0f + (qbi::random () * 4.0f)));
		}
		ad_footstepnext = qbi::rint (self->ad_altsteplast + 1.0f);
		if (ad_footstepnext > 5.0f)
		{
			ad_footstepnext = qbi::rint (1.0f + (qbi::random () * 4.0f));
		}
		self.set (&qfields::ad_altsteplast, ad_footstepnext);
	}
	else
	{
		ad_footstep = self->ad_steptype;
		if (self->ad_steplast < 1.0f)
		{
			self.set (&qfields::ad_steplast, qbi::rint (1.0f + (qbi::random () * 4.0f)));
		}
		if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			float t0 = self->ad_steplast;
			t0 = t0 + qbi::random ();
			t0 = t0 + qbi::random ();
			ad_footstepnext = qbi::rint (t0 + qbi::random ());
			if (ad_footstepnext > 5.0f)
			{
				ad_footstepnext = ad_footstepnext - 5.0f;
			}
		}
		else
		{
			ad_footstepnext = qbi::rint (self->ad_steplast + 1.0f);
			if (ad_footstepnext > 5.0f)
			{
				ad_footstepnext = qbi::rint (1.0f + (qbi::random () * 4.0f));
			}
		}
		self.set (&qfields::ad_steplast, ad_footstepnext);
	}
	if (ad_footstep == qk::ad_FS_TYPELIGHT)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT1;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT2;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT3;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT4;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_LIGHT5;
		}
	}
	else if (ad_footstep == qk::ad_FS_TYPEMEDIUM)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM1;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM2;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM3;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM4;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_MEDIUM5;
		}
	}
	else if (ad_footstep == qk::ad_FS_TYPEHEAVY)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY1;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY2;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY3;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY4;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_HEAVY5;
		}
	}
	else if (ad_footstep == qk::ad_FS_TYPELARGE)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE1;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE2;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE3;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE4;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_LARGE5;
		}
	}
	else if (ad_footstep == qk::ad_FS_TYPEGIANT)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT1;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT2;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT3;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT4;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_GIANT5;
		}
	}
	else if (ad_footstep == qk::ad_FS_TYPECUSTOM)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = self->ad_stepc1.id ();
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = self->ad_stepc2.id ();
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = self->ad_stepc3.id ();
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = self->ad_stepc4.id ();
		}
		else
		{
			ad_footstepwav = self->ad_stepc5.id ();
		}
	}
	else if (ad_footstep == qk::ad_FS_TYPEDRAG)
	{
		if (ad_footstepnext < 2.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG1;
		}
		else if (ad_footstepnext < 3.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG2;
		}
		else if (ad_footstepnext < 4.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG3;
		}
		else if (ad_footstepnext < 5.0f)
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG4;
		}
		else
		{
			ad_footstepwav = G->ad_SOUND_FS_DRAG5;
		}
	}
	else if (ad_footstepnext < 2.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW1;
	}
	else if (ad_footstepnext < 3.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW2;
	}
	else if (ad_footstepnext < 4.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW3;
	}
	else if (ad_footstepnext < 5.0f)
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW4;
	}
	else
	{
		ad_footstepwav = G->ad_SOUND_FS_SLOW5;
	}
	if (ad_footstep == qk::ad_FS_TYPELARGE)
	{
		qc::sound (self, qk::ad_CHAN_FEET, game::Str (ad_footstepwav), ad_footvol, qk::ad_ATTN_FEETL);
		return;
	}
	qc::sound (self, qk::ad_CHAN_FEET, game::Str (ad_footstepwav), ad_footvol, qk::ad_ATTN_FEET);
}

// ad/ad_monsters.qc:376
void ad_monster_death_precheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_precheck);
	if ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if (E (E (G->self)->owner)->ad_minion_active != 0.0f)
		{
			qc::ad_update_minioncount (Ent (QI (E (G->self)->owner.bits ())), -1.0f);
		}
		// Its dead jim!
		game::self ().set (&qfields::deadflag, qk::DEAD_DEAD);
		// Remove effects on death
		game::self ().set (&qfields::effects, 0.0f);
		// No more thinking/animation
		game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
		// Never fire think
		game::self ().set (&qfields::nextthink, -1.0f);
		// Check for gib state
		qc::ad_monster_check_gib ();
	}
}

// ad/ad_monsters.qc:392
void ad_monster_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_fade);
	self.set (&qfields::height, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::ad_model_fade));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::ltime, self->nextthink);
}

// ad/ad_monsters.qc:402
void ad_monster_death_postcheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_postcheck);
	float ad_bodytimer;
	// Body is dead, no human death noise
	self.set (&qfields::ad_blockudeath, 1.0f);
	if (!QI (self->ad_gibbed))
	{
		self.set (&qfields::ad_bodyonflr, game::Str (G->ad_MON_ONFLR));
	}
	bi::setorigin (self, self->origin);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	qc::VR_AD_BodySolid (self);
	self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if (self->ad_corpse_time > 0.0f)
	{
		self.set (&qfields::ad_bodyfadeaway, self->ad_corpse_time);
	}
	if ((self->ad_bodyfadeaway > 0.0f) || (G->ad_map_bodyfadeaway > 0.0f))
	{
		if (G->ad_map_bodyfadeaway > 0.0f)
		{
			ad_bodytimer = G->ad_map_bodyfadeaway;
		}
		else
		{
			ad_bodytimer = self->ad_bodyfadeaway;
		}
		self.set (&qfields::ad_pain_finished, (G->time + 10.0f) + (qbi::random () * ad_bodytimer));
		return;
	}
	self.set (&qfields::ad_pain_finished, G->time + qk::ad_LARGE_TIMER);
}

// ad/ad_monsters.qc:429
void ad_monster_deadbody_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_deadbody_check);
	if (self->ad_pain_finished < G->time)
	{
		qc::ad_monster_fade (self);
		return;
	}
	if (self->deadflag == qk::ad_DEAD_FINISHED)
	{
		return;
	}
	if (((self->deadflag == qk::ad_DEAD_REMOVE) || (self->deadflag == qk::ad_DEAD_EXPLODE)) && (self->ad_gibbed == 0.0f))
	{
		self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::solid, qk::SOLID_NOT);
		self.set (&qfields::ad_bodyonflr, qstr::empty);
		self.set (&qfields::ad_gibhealth, 1.0f);
		if (self->deadflag == qk::ad_DEAD_EXPLODE)
		{
			self.set (&qfields::think, game::Fn (fnum::ad_monster_ThrowGib));
		}
		else
		{
			self.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		}
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::deadflag, qk::ad_DEAD_FINISHED);
		return;
	}
	if (G->ad_map_bodyflrcheck == 1.0f)
	{
		qc::ad_ent_floorcheck (self, qk::ad_FLOOR_TRACE_MONSTER);
	}
	self.set (&qfields::think, game::Fn (fnum::ad_monster_deadbody_check));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_monsters.qc:469
void ad_monster_death_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_use);
	const Ent self = game::self ();
	if ((float)((int)self->flags & (int)qk::FL_FLY) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - qk::FL_FLY);
	}
	if ((float)((int)self->flags & (int)qk::FL_SWIM) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - qk::FL_SWIM);
	}
	if (QI (QCPP_SNE (self->ad_deathtarget, qstr::empty)))
	{
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_deathtarget));
		if (self->ad_movelast)
		{
			self.set (&qfields::target, self->ad_deathtarget);
		}
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		return;
	}
	G->ad_activator = self->enemy;
	qc::ad_SUB_UseTargets ();
}

// ad/ad_monsters.qc:496
void ad_monster_remove_kill (Ent ad_targ, float ad_deathfunc, float ad_gibdeath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_remove_kill);
	game::dprint (qstr::dot_dot_dot_dot_dot_dot_2, E (ad_targ)->classname, qstr::dropped_dead_nl);
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_MON_POINT_KNIGHT) && (E (ad_targ)->health > 0.0f))
	{
		ad_targ.set (&qfields::flags, (float)((int)E (ad_targ)->flags | (int)qk::FL_MONSTER));
	}
	if (E (ad_targ)->ad_bossflag != 0.0f)
	{
		bi::dprint (qstr::cannot_kill_bosses_this_way_nl);
		qc::ad_spawn_marker (E (ad_targ)->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	if (((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER) && (E (ad_targ)->health > 0.0f)) && !E (ad_targ)->deadflag)
	{
		if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
		{
			qc::ad_trigger_strs (game::Str (QI (E (G->self)->target.bits ())), G->self);
		}
		if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
		{
			qc::ad_trigger_strs (game::Str (QI (E (G->self)->ad_target2.bits ())), G->self);
		}
		if (ad_deathfunc && E (ad_targ)->ad_th_die.bits ())
		{
			if (ad_gibdeath != 0.0f)
			{
				ad_targ.set (&qfields::ad_gibondeath, 1.0f);
			}
			ad_targ.set (&qfields::takedamage, qk::DAMAGE_YES);
			qc::ad_T_Damage (ad_targ, G->world, G->world, E (ad_targ)->health + 1.0f, qk::ad_NOARMOR);
			return;
		}
		ad_targ.set (&qfields::deadflag, qk::DEAD_DEAD);
		ad_targ.set (&qfields::enemy, G->world);
		ad_targ.set (&qfields::health, E (ad_targ)->ad_gibhealth);
		if (E (ad_targ)->ad_nomonstercount != 0.0f)
		{
			G->total_monsters = G->total_monsters + 1.0f;
			qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
		}
		G->killed_monsters = G->killed_monsters + 1.0f;
		qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
		ad_targ.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
		ad_targ.set (&qfields::nextthink, G->time + qk::ad_LARGE_TIMER);
		qc::ad_entity_hide (ad_targ);
		if (E (ad_targ)->ad_attachment)
		{
			qc::ad_entity_remove (E (ad_targ)->ad_attachment, 0.100000001f);
		}
		if (E (ad_targ)->ad_attachment2)
		{
			qc::ad_entity_remove (E (ad_targ)->ad_attachment2, 0.100000001f);
		}
		if (E (ad_targ)->ad_attachment3)
		{
			qc::ad_entity_remove (E (ad_targ)->ad_attachment3, 0.100000001f);
		}
	}
}

// ad/ad_monsters.qc:564
void ad_monster_pain_check (Ent self, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_pain_check);
	// Reset pain check
	self.set (&qfields::ad_pain_check, 0.0f);
	if (self->health < 1.0f)
	{
		self.set (&qfields::ad_pain_check, 0.0f);
		return;
	}
	int t0 = QI ((float)((int)E (ad_attacker)->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE));
	if (!(QF (t0) != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_AD_ShadowAxeHit (self);
	}
	if ((QF (t0) || F (OFS_RETURN)) && (self->ad_axhitme > 0.0f) && self->ad_pain_longanim)
	{
		self.set (&qfields::ad_pain_check, 2.0f);
		return;
	}
	if ((G->time - self->ad_pain_finstate) > qk::ad_PAIN_ALWAY)
	{
		self.set (&qfields::ad_pain_check, 1.0f);
		return;
	}
	if ((self->ad_liquidbase == qk::CONTENT_SLIME) || (self->ad_liquidbase == qk::CONTENT_LAVA))
	{
		self.set (&qfields::ad_pain_check, 1.0f);
		return;
	}
	if (ad_attacker == G->world)
	{
		self.set (&qfields::ad_pain_check, 1.0f);
		return;
	}
	if ((qbi::random () * self->ad_pain_flinch) > ad_damage)
	{
		self.set (&qfields::ad_pain_check, 3.0f);
		return;
	}
	self.set (&qfields::ad_pain_check, 1.0f);
}

// ad/ad_monsters.qc:589
void ad_monster_targets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_targets);
	float t1;
	int t0;
	self.set (&qfields::ad_movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::enemy, G->world);
	t0 = QI ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_ANGRY));
	t1 = self->ad_angrytarget.bits ();
	if (QF (t0) || t1)
	{
		if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			self.set (&qfields::enemy, G->ad_activator);
		}
		else
		{
			self.set (&qfields::enemy, bi::checkclient ());
		}
		if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			if ((float)((int)E (self->enemy)->flags & (int)qk::FL_NOTARGET) != 0.0f)
			{
				self.set (&qfields::enemy, G->world);
			}
			else if ((float)((int)E (self->enemy)->items & (int)qk::IT_INVISIBILITY) != 0.0f)
			{
				self.set (&qfields::enemy, G->world);
			}
		}
		else
		{
			self.set (&qfields::enemy, G->world);
		}
		if (self->ad_angrytarget.id ())
		{
			self.set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, self->ad_angrytarget));
			t0 = QI ((float)((int)E (self->ad_oldenemy)->flags & (int)qk::FL_MONSTER));
			t1 = QF (t0) != 0.0f;
			if (QI (t1))
			{
				t1 = E (self->ad_oldenemy)->takedamage != qk::DAMAGE_NO;
			}
			if (QF (t0) && t1)
			{
				self.set (&qfields::enemy, self->ad_oldenemy);
			}
			// if (self.enemy.flags & (ad_FL_CLIENT | ad_FL_MONSTER) && self.enemy.health > 0) {
		}
		t0 = QI ((float)((int)E (self->enemy)->flags & (int)40.0f));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = E (self->enemy)->health > 0.0f;
		}
		if (!(QF (t0) && t1))
			goto s496677;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::think, game::Fn (fnum::ad_FoundTarget));
		// Wake up sound
		qc::ad_monster_sightsound (self);
		return;
	}
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->target));
		t0 = self->ad_movetarget.ofs ();
		if (t0)
		{
			t1 = self->ad_movespeed != -1.0f;
		}
		if (QF (t0) && t1)
		{
			if (E (self->ad_movetarget)->ad_classtype == qk::ad_CT_PATHCORNER)
			{
				self.set (&qfields::goalentity, self->ad_movetarget);
				self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->goalentity)->origin - self->origin));
				t0 = QI (G->time + 0.100000001f);
				t1 = qbi::random () * 0.5f;
				t0 = QI (QF (t0) + t1);
				self.set (&qfields::nextthink, QF (t0));
				self.set (&qfields::think, self->ad_th_walk);
				return;
			}
		}
	}
s496677:
	t0 = QI (G->time + 0.100000001f);
	t1 = qbi::random () * 0.5f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::nextthink, QF (t0));
	// Stand around
	self.set (&qfields::think, self->ad_th_stand);
}

// ad/ad_monsters.qc:656
void ad_monster_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_spawn);
	if (E (G->self)->ad_spawnnotelefrag > 0.0f)
	{
		game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
		if (E (G->self)->ad_classmove == qk::ad_MON_MOVESTATIC)
		{
			game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		}
		else
		{
			game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		}
		bi::setmodel (G->self, E (G->self)->mdl);
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		bi::setorigin (G->self, E (G->self)->oldorigin);
		game::self ().set (&qfields::ad_lastorigin, E (G->self)->origin);
		if (E (G->self)->ad_classmove == qk::ad_MON_MOVEFLY)
		{
			QSETF (G->self, fld::flags, 496718, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
		}
		else if (E (G->self)->ad_classmove == qk::ad_MON_MOVESWIM)
		{
			QSETF (G->self, fld::flags, 496726, (float)((int)E (G->self)->flags | (int)qk::FL_SWIM));
		}
		if (!QI (qc::ad_walkmove (game::self (), 0.0f, 0.0f)))
		{
			game::self ().set (&qfields::solid, qk::SOLID_NOT);
			bi::setmodel (G->self, qstr::empty);
			bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			game::self ().set (&qfields::think, game::Fn (fnum::ad_monster_spawn));
			game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
			return;
		}
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (G->self, qstr::empty);
		bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	if (E (G->self)->ad_spawnnosight > 0.0f)
	{
		if (E (G->self)->ad_attack_finished == 0.0f)
		{
			if (E (G->self)->ad_spawnnosighttime < 1.0f)
			{
				game::self ().set (&qfields::ad_spawnnosighttime, 30.0f);
			}
			QSETF (G->self, fld::ad_attack_finished, 496773, G->time + E (G->self)->ad_spawnnosighttime);
		}
		game::self ().set (&qfields::lefty, 0.0f);
		game::self ().set (&qfields::ad_oldenemy, bi::checkclient ());
		if (E (G->self)->ad_oldenemy)
		{
			if ((float)((int)E (E (G->self)->ad_oldenemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				G->ad_enemy_vis = qc::ad_visible (game::self (), Ent (QI (E (G->self)->ad_oldenemy.bits ())));
				if (G->ad_enemy_vis != 0.0f)
				{
					game::self ().set (&qfields::lefty, 1.0f);
				}
				if (E (G->self)->ad_spawnnosight > 1.0f)
				{
					F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->ad_oldenemy.bits ())), 0.0f);
					game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
					if (E (G->self)->ad_enemydist > E (G->self)->ad_spawnnosight)
					{
						game::self ().set (&qfields::lefty, 0.0f);
					}
				}
			}
		}
		if ((E (G->self)->lefty == 1.0f) && (E (G->self)->ad_attack_finished > G->time))
		{
			game::self ().set (&qfields::think, game::Fn (fnum::ad_monster_spawn));
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			return;
		}
		// different use function?
	}
	if (E (G->self)->ad_think1)
	{
		game::self ().set (&qfields::use, E (G->self)->ad_think1);
		// default trigger event
	}
	else
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_monster_use));
		// Standard monster movement
	}
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	if (E (G->self)->ad_classmove == qk::ad_MON_MOVESTATIC)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		// Standard monster movement
	}
	else
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
		// Setup model
	}
	bi::setmodel (G->self, E (G->self)->mdl);
	// Restore any skins
	game::self ().set (&qfields::skin, E (G->self)->ad_skin_override);
	// Restore any frames
	game::self ().set (&qfields::frame, E (G->self)->ad_frame_override);
	// Restore BB size
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	if (E (G->self)->ad_delaymonstercount != 0.0f)
	{
		game::self ().set (&qfields::ad_delaymonstercount, 0.0f);
		game::self ().set (&qfields::ad_nomonstercount, 0.0f);
		G->total_monsters = G->total_monsters + 1.0f;
		qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
	}
	if (E (G->self)->ad_savedeffects > 0.0f)
	{
		game::self ().set (&qfields::effects, E (G->self)->ad_savedeffects);
	}
	if (E (G->self)->ad_bouncegrenade != 0.0f)
	{
		game::self ().set (&qfields::takedamage, qk::DAMAGE_YES);
		// Can receive damage
	}
	else
	{
		game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
		// Make sure stationary
	}
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// used to stop death re-triggering
	game::self ().set (&qfields::deadflag, qk::DEAD_NO);
	// Used for liquid content damage
	game::self ().set (&qfields::ad_liquidcheck, 0.0f);
	game::self ().set (&qfields::ad_liquidbase, 0.0f);
	// combined damage over 0.1s
	game::self ().set (&qfields::ad_dmgtimeframe, 0.0f);
	game::self ().set (&qfields::ad_dmgcombined, 0.0f);
	if (!QI (E (G->self)->ad_pain_flinch))
	{
		game::self ().set (&qfields::ad_pain_flinch, E (G->self)->health);
	}
	if (!QI (E (G->self)->ad_switchoverride))
	{
		game::self ().set (&qfields::ad_switchoverride, 1.0f);
	}
	qc::ad_Resist_CheckRange (G->self);
	qc::ad_setup_tethersystem (game::self ());
	qc::ad_setup_passivestate (G->self);
	if (E (G->self)->ad_idletimer < 1.0f)
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_MONSCORPION)
		{
			game::self ().set (&qfields::ad_idletimer, (G->time + 0.100000001f) + qbi::random ());
		}
		else
		{
			game::self ().set (&qfields::ad_idletimer, (G->time + 4.0f) + (qbi::random () * 4.0f));
		}
	}
	if (!E (G->self)->enemy)
	{
		game::self ().set (&qfields::goalentity, G->world);
		game::self ().set (&qfields::ad_movetarget, G->world);
		game::self ().set (&qfields::enemy, G->world);
	}
	game::self ().set (&qfields::ad_pausetime, G->time + qk::ad_LARGE_TIMER);
	// Default
	if (!QI (E (G->self)->ad_pain_timeout))
	{
		game::self ().set (&qfields::ad_pain_timeout, 1.0f);
	}
	if (G->ad_skill == qk::ad_SKILL_HARD)
	{
		game::self ().set (&qfields::ad_pain_timeout, E (G->self)->ad_pain_timeout + 1.0f);
	}
	if (G->ad_skill == qk::ad_SKILL_NIGHTMARE)
	{
		game::self ().set (&qfields::ad_pain_timeout, E (G->self)->ad_pain_timeout + 3.0f);
	}
	if (E (G->self)->ad_exactskin > 0.0f)
	{
		game::self ().set (&qfields::skin, qbi::rint (E (G->self)->ad_exactskin));
	}
	else if (E (G->self)->ad_randomskin > 1.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * (E (G->self)->ad_randomskin + -1.0f));
		game::self ().set (&qfields::skin, F (OFS_RETURN));
	}
	// Double check no negatives
	if (E (G->self)->skin < 0.0f)
	{
		game::self ().set (&qfields::skin, 0.0f);
	}
	QSETF (G->self, fld::ideal_yaw, 496972, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// Flying Monsters
	if (E (G->self)->ad_classmove == qk::ad_MON_MOVEFLY)
	{
		if (!QI (E (G->self)->yaw_speed))
		{
			game::self ().set (&qfields::yaw_speed, 15.0f);
		}
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
		// Swimming Monsters
	}
	else if (E (G->self)->ad_classmove == qk::ad_MON_MOVESWIM)
	{
		if (!QI (E (G->self)->yaw_speed))
		{
			game::self ().set (&qfields::yaw_speed, 10.0f);
		}
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_SWIM));
	}
	else if (!QI (E (G->self)->yaw_speed))
	{
		game::self ().set (&qfields::yaw_speed, 20.0f);
	}
	if (E (G->self)->view_ofs.z == 0.0f)
	{
		if (E (G->self)->maxs.z <= qk::ad_MON_VIEWOFS)
		{
			QSETF (G->self, fld::view_ofs_z, 497010, E (G->self)->maxs.z * 0.5f);
		}
		else
		{
			QSETF (G->self, fld::view_ofs_z, 497013, qk::ad_MON_VIEWOFS);
		}
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_ONFLOOR);
	if (t0 && (t0 != 0.0f) && (E (G->self)->ad_classgroup == qk::ad_CG_ZOMBIE))
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_MONZOMBIEK)
		{
			qc::ad_zombiek_onground (game::self (), qk::ad_MONAI_ZOMBIEFLR);
			return;
		}
		qc::ad_zombie_onground (game::self (), qk::ad_MONAI_ZOMBIEFLR);
		return;
	}
	if (E (G->self)->ad_minion_active != 0.0f)
	{
		bi::vectoangles (E (E (G->self)->enemy)->origin - E (G->self)->origin);
		QSETV3 (G->self, fld::angles, 497040, QV (OFS_RETURN));
		QSETF (G->self, fld::angles_z, 497042, 0.0f);
		QSETF (G->self, fld::angles, 497044, 0.0f);
		qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
		game::self ().set (&qfields::ad_pain_finished, G->time + 1.20000005f);
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	if ((((E (G->self)->ad_classtype == qk::ad_CT_MONGARGOYLE) &&
	      (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_GARGOYLE_PERCH)) ||
	     (E (G->self)->ad_classtype == qk::ad_CT_MONGAUNT)) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_GAUNT_PERCH))
	{
		// Stop any ground checks
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	if ((((((E (G->self)->ad_classtype == qk::ad_CT_MONSPIDER) &&
	        (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SPIDER_CEILING)) ||
	       (E (G->self)->ad_classtype == qk::ad_CT_MONSWAMPLING)) &&
	      (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWAMPLING_CEILING)) ||
	     (E (G->self)->ad_classtype == qk::ad_CT_MONVORELING)) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_VORELING_CEILING))
	{
		bi::traceline (E (G->self)->origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 4096.0f), 1.0f, G->self);
		if (bi::pointcontents (G->trace_endpos) == qk::CONTENT_EMPTY)
		{
			// Stop any ground checks
			QSETF (G->self, fld::flags, 497112, (float)((int)E (G->self)->flags | (int)qk::FL_FLY));
			// Avoid ground check function
			game::self ().set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
			// Move critter to ceiling
			game::self ().set (&qfields::origin, G->trace_endpos);
			bi::setorigin (G->self, E (G->self)->origin);
			game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -24.0f));
			// Ground yaw speed
			game::self ().set (&qfields::yaw_speed, 20.0f);
			bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 0.0f));
		}
		else
		{
			bi::dprint (qstr::trying_to_place_on_ceiling_no);
			qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
			bi::remove (G->self);
			return;
		}
	}
	if (E (G->self)->ad_classmove == qk::ad_MON_MOVEWALK)
	{
		QSETF (G->self, fld::origin_z, 497143, E (G->self)->origin.z + 1.0f);
		bi::droptofloor ();
		if (!QI (qc::ad_walkmove (game::self (), 0.0f, 0.0f)))
		{
			game::self ().set (&qfields::lip, 1.0f);
			if (qc::ad_CheckZeroVector (E (G->self)->ad_idmins) == 0.0f)
			{
				game::self ().set (&qfields::ad_bbmins, E (G->self)->ad_idmins);
				game::self ().set (&qfields::ad_bbmaxs, E (G->self)->ad_idmaxs);
				// Restore ID BB size
				bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
				QSETF (G->self, fld::origin_z, 497169, E (G->self)->origin.z + 1.0f);
				bi::droptofloor ();
				if (qc::ad_walkmove (game::self (), 0.0f, 0.0f) != 0.0f)
				{
					game::self ().set (&qfields::lip, 0.0f);
				}
			}
			if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_EMPTY)
			{
				game::self ().set (&qfields::lip, 0.0f);
			}
			if (E (G->self)->lip != 0.0f)
			{
				bi::dprint (qstr::dot_dot_dot_dot_dot_dot_3);
				bi::dprint (E (G->self)->classname);
				bi::dprint (qstr::at_2);
				bi::dprint (bi::vtos (E (G->self)->origin));
				bi::dprint (qstr::nl_2);
				qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
				qc::ad_monster_remove_kill (G->self, 0.0f, 1.0f);
				return;
			}
		}
	}
	if (!QI (E (G->self)->ad_bodyphased))
	{
		if (E (G->self)->ad_nospawndamage == 0.0f)
		{
			// 50K damage!
			qc::ad_spawn_tdeath (E (G->self)->origin, G->self);
		}
		t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SPAWN_DELAY);
		if (t0 && (t0 != 0.0f) && !(float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SPAWN_NOGFX))
		{
			qc::ad_spawn_tfog (E (G->self)->origin);
		}
	}
	if ((E (G->self)->ad_classtype == qk::ad_CT_MONHELLK) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_POINT_KNIGHT))
	{
		game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
		// statue function
		game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
		return;
	}
	t0 = E (G->self)->ad_spawnstatue;
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_STATUE));
	}
	if (t0 && QF (t1))
	{
		// No damage till wakeup
		game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
		game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
		// statue function
		game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
		return;
	}
	if ((E (G->self)->ad_classtype == qk::ad_CT_MONFLOYD) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_FLOYDCUSTOM))
	{
		game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
		// custom function
		game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
		return;
	}
	if ((E (G->self)->ad_classtype == qk::ad_CT_MONSEEKER) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SEEK_SHIELD))
	{
		// No damage till wakeup
		game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
		game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
		// statue function
		game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
		return;
	}
	if ((E (G->self)->ad_classtype == qk::ad_CT_MONSWEEPER) &&
	    (float)((int)E (G->self)->spawnflags & (int)qk::ad_MON_SWEEPER_SHIELD))
	{
		// Resist damage only till wakeup
		game::self ().set (&qfields::takedamage, qk::DAMAGE_YES);
		game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.5f));
		// statue function
		game::self ().set (&qfields::think, E (G->self)->ad_th_stand);
		return;
	}
	if ((E (G->self)->ad_classtype == qk::ad_CT_MONSKULLW) && (E (G->self)->ad_bodyphased == qk::ad_MONAI_SKULLWINVIS))
	{
		game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (G->self, qstr::empty);
	}
	if (E (G->self)->health > 0.0f)
	{
		qc::ad_monster_targets (game::self ());
	}
}

// ad/ad_monsters.qc:1037
void ad_monster_spawndelay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_spawndelay);
	self.set (&qfields::think, game::Fn (fnum::ad_monster_spawn));
	self.set (&qfields::nextthink, G->time + self->ad_spawndelay);
}

// ad/ad_monsters.qc:1046
void ad_monster_bbox (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_bbox);
	if (self->ad_bboxtype == qk::ad_BBOX_CUSTOM)
	{
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_TINY)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 16.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_BRKTINY)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-15.0f, -15.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (15.0f, 15.0f, 16.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_SQUARE)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-20.0f, -20.0f, -20.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (20.0f, 20.0f, 20.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_SHORT)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 32.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_TALL)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 40.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_XTALL)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 64.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_WIDE)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-24.0f, -24.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (24.0f, 24.0f, 40.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_GIANT)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-24.0f, -24.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (24.0f, 24.0f, 64.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_MASSIVE)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 64.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_XMASSIVE)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 80.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_DOG)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-20.0f, -20.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (20.0f, 20.0f, 16.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_FISH)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 24.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_FISHS)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-12.0f, -12.0f, -14.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (12.0f, 12.0f, 14.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_EEL)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -16.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 16.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_HYDRA)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-20.0f, -20.0f, -16.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (20.0f, 20.0f, 16.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_JUSTICE)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 56.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_GOLEM)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-28.0f, -28.0f, -24.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (28.0f, 28.0f, 80.0f));
		return;
	}
	if (self->ad_bboxtype == qk::ad_BBOX_PSYDER)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-32.0f, -32.0f, 16.0f));
		self.set (&qfields::ad_bbmaxs, glm::vec3 (32.0f, 32.0f, 168.0f));
		return;
	}
	self.set (&qfields::ad_bbmins, glm::vec3 (-16.0f, -16.0f, -24.0f));
	self.set (&qfields::ad_bbmaxs, glm::vec3 (16.0f, 16.0f, 40.0f));
}

// ad/ad_monsters.qc:1109
float ad_monster_checkspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_checkspawn);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return 1.0f;
	}
	if (bi::cvar (qstr::nomonsters) != 0.0f)
	{
		bi::remove (self);
		return 1.0f;
	}
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return 1.0f;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_monsters.qc:1128
void ad_monster_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_start);
	const Ent self = game::self ();
	qc::VR_AD_MonsterSetup ();
	// Always reset this flag
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Model animations at 10fps
	self.set (&qfields::ad_ticktimer, 0.100000001f);
	// Save for later
	self.set (&qfields::ad_skin_override, self->skin);
	self.set (&qfields::ad_frame_override, self->frame);
	if (self->effects != 0.0f)
	{
		bi::dprint (qstr::effects_flag_active_nl);
		self.set (&qfields::ad_savedeffects, self->effects);
	}
	self.set (&qfields::effects, 0.0f);
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Save max health
	QSETF (G->self, fld::max_health, 497543, self->health);
	// Default gib health
	if (!QI (self->ad_gibhealth))
	{
		QSETF (G->self, fld::ad_gibhealth, 497549, 0.0f - self->health);
	}
	if ((self->ad_turrethealth < 0.0f) || (self->ad_turrethealth > 1.0f))
	{
		self.set (&qfields::ad_turrethealth, 0.5f);
	}
	if (self->jump_flag < 0.0f)
	{
		self.set (&qfields::jump_flag, qk::ad_LARGE_TIMER);
	}
	if (!self->ad_th_checkattack)
	{
		self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_CheckAttack));
	}
	if (!QI (self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, qk::ad_CG_MONSTERS);
	}
	int t0 = QI (self->ad_no_zaware);
	int t1 = QI (G->ad_developer > 0.0f);
	if (QF (t0) && QF (t1) && !qc::ad_query_configflag (qk::ad_SVR_DEVHELPER))
	{
		qc::ad_spawn_marker (self->origin + glm::vec3 (0.0f, 0.0f, 32.0f), qk::ad_SPNMARK_WHITE);
	}
	qc::ad_monster_bbox (self);
	t0 = QI ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY));
	if (QF (t0) && (QF (t0) != 0.0f) && QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::cannot_delay_spawn_without_targetname_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	if ((self->ad_nomonstercount > 0.0f) || (self->ad_delaymonstercount > 0.0f))
	{
		if (E (G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			game::dprint (qstr::dot_dot_dot_dot_dot_dot_4, self->targetname, qstr::no_monster_count_nl);
		}
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
	}
	if (self->armorvalue || self->armortype)
	{
		bi::dprint (qstr::using_armor_on_monsters_use_health);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY) != 0.0f)
	{
		bi::setmodel (G->self, G->ad_string_null);
		// No world interaction
		self.set (&qfields::solid, qk::SOLID_NOT);
		// Wait for trigger
		self.set (&qfields::use, game::Fn (fnum::ad_monster_spawn));
		if (self->ad_spawndelay != 0.0f)
		{
			if (self->ad_spawndelay <= 0.0f)
			{
				self.set (&qfields::ad_spawndelay, 0.100000001f + (qbi::random () * 0.400000006f));
			}
			self.set (&qfields::use, game::Fn (fnum::ad_monster_spawndelay));
		}
		qc::ad_monster_devmarker (G->self);
		return;
	}
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.400000006f));
	self.set (&qfields::think, game::Fn (fnum::ad_monster_spawn));
}

// ad/ad_monsters.qc:1218
void ad_walkmonster_start_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_walkmonster_start_go);
	bi::remove (self);
}

// ad/ad_monsters.qc:1219
void ad_flymonster_start_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_flymonster_start_go);
	bi::remove (self);
}

// ad/ad_monsters.qc:1220
void ad_swimmonster_start_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_swimmonster_start_go);
	bi::remove (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
