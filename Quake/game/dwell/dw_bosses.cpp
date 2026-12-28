// dw_bosses.cpp -- the game code of QuakeC's dwell/dw_bosses.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/dwell/dw_bosses.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int DW_HELL_ = 50558;
} // namespace g
namespace fld
{
constexpr int avelocity = 22;
constexpr int nextthink = 46;
constexpr int attack_finished = 475;
constexpr int targetname = 91;
constexpr int classname = 28;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int angles = 19;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dw_d1_missile = 24589;
constexpr int dw_d1_strafe = 24590;
constexpr int dw_d1_run = 24591;
constexpr int dw_d1_bigev = 24592;
constexpr int dw_d1_sideev = 24593;
constexpr int dw_d1_sidenext = 24594;
constexpr int dw_d1_side = 24595;
constexpr int dw_d1_attack = 24596;
constexpr int dw_d1_check = 24597;
constexpr int dw_d1_channel = 24598;
constexpr int dw_d1_wake = 24599;
constexpr int dw_d1_survive = 24600;
constexpr int dw_d1_deathev = 24601;
constexpr int dw_d1_die = 24602;
constexpr int dw_d1_pain = 24603;
constexpr int dw_d1_walk = 24604;
constexpr int dw_monster_d1boss = 24605;
constexpr int dw_d2_head = 24606;
constexpr int dw_d2_nextcorner = 24607;
constexpr int dw_d2_turn = 24608;
constexpr int DW_SwarmShot = 24609;
constexpr int dw_d2_swarm = 24610;
constexpr int dw_d2_fly = 24611;
constexpr int dw_d2_pushout = 24612;
constexpr int dw_d2_freeplayers = 24613;
constexpr int dw_d2_think = 24614;
constexpr int DW_D2_FightBox = 24615;
constexpr int dw_d2_wake = 24616;
constexpr int dw_d2_intro = 24617;
constexpr int dw_d2_survive = 24618;
constexpr int dw_d2_deathev = 24619;
constexpr int dw_d2_dead = 24620;
constexpr int dw_d2_die = 24621;
constexpr int dw_monster_d2boss = 24622;
constexpr int dw_killboss_use = 24623;
constexpr int dw_trigger_killboss = 24624;
constexpr int DW_HellHit = 24625;
constexpr int dw_hb_fade = 24626;
constexpr int dw_hb_resume = 24627;
constexpr int dw_hb_touch = 24628;
constexpr int DW_HellShot = 24629;
constexpr int DW_HellPiece = 24630;
constexpr int DW_HellRing = 24631;
constexpr int DW_PulseRadius = 24632;
constexpr int dw_hell_wheelshot = 24633;
constexpr int dw_hell_tick = 24634;
constexpr int DW_HellStart = 24635;
constexpr int dw_bullethell_use = 24636;
constexpr int dw_target_bullethell = 24637;
constexpr int SUB_Remove = 881;
constexpr int DW_Run = 24494;
constexpr int DW_MissileHome = 24500;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm d1boss_aggro_wav {76240}; // "d1boss/aggro.wav"
constexpr game::StrImm d1boss_atk_wav {76234}; // "d1boss/atk.wav"
constexpr game::StrImm d1boss_pain1_wav {76238}; // "d1boss/pain1.wav"
constexpr game::StrImm d1boss_pain2_wav {76239}; // "d1boss/pain2.wav"
constexpr game::StrImm d1boss_phasechange_wav {76236}; // "d1boss/phasechange.wav"
constexpr game::StrImm d1boss_proj_wav {76233}; // "d1boss/proj.wav"
constexpr game::StrImm d2boss_death_wav {76269}; // "d2boss/death.wav"
constexpr game::StrImm dw_d2_shield {76271}; // "dw_d2_shield"
constexpr game::StrImm dw_hellmark {76249}; // "dw_hellmark"
constexpr game::StrImm dw_hellshot {76274}; // "dw_hellshot"
constexpr game::StrImm dw_helltask {76275}; // "dw_helltask"
constexpr game::StrImm dwboss_d1boss_died_nl {76237}; // "dwboss: d1boss died\n"
constexpr game::StrImm dwboss_d1boss_phase_g_over_nl {76235}; // "dwboss: d1boss phase %g over\n"
constexpr game::StrImm dwboss_d2boss_died_nl {76268}; // "dwboss: d2boss died\n"
constexpr game::StrImm dwboss_d2boss_fight_nl {76259}; // "dwboss: d2boss fight\n"
constexpr game::StrImm dwboss_d2boss_marked_nl {76273}; // "dwboss: d2boss marked\n"
constexpr game::StrImm dwboss_d2boss_phase_over_nl {76267}; // "dwboss: d2boss phase over\n"
constexpr game::StrImm dwboss_d2boss_pushed_s_out_of {76252}; // "dwboss: d2boss pushed %s out of its box to %v\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_d1boss {55782}; // "monster_d1boss"
constexpr game::StrImm monster_d2boss {55783}; // "monster_d2boss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_e2_hell_rocket_mdl {76248}; // "progs/e2/hell_rocket.mdl"
constexpr game::StrImm progs_e2_marker_mdl {76250}; // "progs/e2/marker.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_gib_d2bosscrystala_mdl {76261}; // "progs/gib_d2bosscrystala.mdl"
constexpr game::StrImm progs_gib_d2bosscrystalb_mdl {76262}; // "progs/gib_d2bosscrystalb.mdl"
constexpr game::StrImm progs_gib_d2bosscrystalc_mdl {76264}; // "progs/gib_d2bosscrystalc.mdl"
constexpr game::StrImm progs_gib_d2bossstonec_mdl {76265}; // "progs/gib_d2bossstonec.mdl"
constexpr game::StrImm progs_gib_d2bossstoned_mdl {76266}; // "progs/gib_d2bossstoned.mdl"
constexpr game::StrImm progs_mon_d1boss_mdl {56471}; // "progs/mon_d1boss.mdl"
constexpr game::StrImm progs_mon_d2boss_mdl {76270}; // "progs/mon_d2boss.mdl"
constexpr game::StrImm progs_mon_d2bossb_mdl {76260}; // "progs/mon_d2bossb.mdl"
constexpr game::StrImm progs_proj_d1boss_mdl {76232}; // "progs/proj_d1boss.mdl"
constexpr game::StrImm was_killed_by_the_sculptor {76272}; // " was killed by the Sculptor"
constexpr game::StrImm was_put_to_sleep_by_the {76241}; // " was put to sleep by The Awoken"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// dwell/dw_bosses.qc:17
float dw_d1_missile (Ent self, float offSide, float isDash)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_missile);
	float ternary, ternary_77511, ternary_77512, ternary_77514, ternary_77515;
	if (!self->enemy)
	{
		return 0.0f;
	}
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin + (G->v_forward * 16.0f);
	v0 = v0 + (G->v_up * 12.0f);
	glm::vec3 org = (v0 + (G->v_right * offSide)) + glm::vec3 (0.0f, 0.0f, 72.0f);
	glm::vec3 dir = qbi::normalize (qc::VR_AI_Origin (self, self->enemy) - org);
	float d = qbi::vlen (E (self->enemy)->origin - self->origin);
	if (isDash != 0.0f)
	{
		ternary = 0.400000006f;
	}
	else
	{
		ternary = 0.100000001f;
	}
	float spread = ternary;
	float delay = 0.5f;
	if (d <= 720.0f)
	{
		spread = spread * 0.5f;
		if (d > 320.0f)
		{
			ternary_77511 = 0.25f;
		}
		else
		{
			ternary_77511 = 0.00999999978f;
		}
		delay = ternary_77511;
	}
	if (d <= 320.0f)
	{
		spread = 0.0f;
	}
	if (!QI (offSide))
	{
		dir = dir + (G->v_up * 0.300000012f);
	}
	else
	{
		if (offSide > 0.0f)
		{
			ternary_77512 = spread;
		}
		else
		{
			ternary_77512 = 0.0f - spread;
		}
		dir = dir + (G->v_right * ternary_77512);
	}
	if ((G->skill >= 2.0f) || G->coop)
	{
		ternary_77514 = 55.0f;
	}
	else
	{
		if (G->skill == 1.0f)
		{
			ternary_77515 = 35.0f;
		}
		else
		{
			ternary_77515 = 25.0f;
		}
		ternary_77514 = ternary_77515;
	}
	float dmg = ternary_77514;
	v0 = qbi::normalize (dir) * 750.0f;
	int m = qc::DW_Missile (self, org, v0, qstr::progs_proj_d1boss_mdl, 0.0f, dmg, 5.0f).ofs ();
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (m).set (&qfields::lip, 750.0f);
	Ent (m).set (&qfields::pain_finished, G->time + 1.25f);
	Ent (m).set (&qfields::think, game::Fn (fnum::DW_MissileHome));
	Ent (m).set (&qfields::nextthink, G->time + delay);
	qc::sound (self, qk::CHAN_WEAPON, qstr::d1boss_proj_wav, 1.0f, qk::ATTN_NORM);
	return 1.0f;
}

// dwell/dw_bosses.qc:42
void dw_d1_strafe (Ent self, float dist, float toLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_strafe);
	float ternary;
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	bi::ChangeYaw ();
	if (toLeft != 0.0f)
	{
		ternary = 90.0f;
	}
	else
	{
		ternary = -90.0f;
	}
	float ofs = ternary;
	if (!QI (bi::walkmove (self->ideal_yaw + ofs, dist)))
	{
		bi::walkmove (self->ideal_yaw - ofs, dist);
	}
}

// dwell/dw_bosses.qc:50
void dw_d1_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_run);
	if (!QI (E (G->self)->takedamage))
	{
		game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	qc::DW_Seq (0.0f, 7.0f, qk::DW_AI_RUN, 24.0f, game::Fn (QI (0.0f)), game::Fn (QI (0.0f)));
}

// dwell/dw_bosses.qc:56
void dw_d1_bigev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_bigev);
	if (self->frame == 41.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::d1boss_atk_wav, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::cnt, 1.0f);
		return;
	}
	if (self->frame == 58.0f)
	{
		qc::dw_d1_missile (self, -16.0f, 1.0f);
		return;
	}
	if (self->frame == 59.0f)
	{
		qc::dw_d1_missile (self, 0.0f, 0.0f);
		return;
	}
	if (self->frame == 60.0f)
	{
		qc::dw_d1_missile (self, 16.0f, 1.0f);
		self.set (&qfields::attack_finished, G->time + 1.5f);
	}
}

// dwell/dw_bosses.qc:64
void dw_d1_sideev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_sideev);
	// (1: to its left)
	float left = self->dw_dist;
	float k = self->frame - (left != 0.0f ? 32.0f : 23.0f);
	if (k == 0.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::d1boss_atk_wav, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::lip, self->lip - 1.0f);
		return;
	}
	float dash = (float)((int)self->state & (int)16.0f);
	float step = dash != 0.0f
	                 ? (k == 1.0f
	                        ? 64.0f
	                        : (k == 2.0f ? 50.0f : (k == 3.0f ? 48.0f : (k == 4.0f ? 32.0f : (k == 8.0f ? 2.0f : 8.0f)))))
	                 : (k < 4.0f ? 26.0f - (k * 2.0f) : 16.0f);
	if (self->enemy)
	{
		qc::dw_d1_strafe (self, step, left);
	}
	if (k == 5.0f)
	{
		qc::dw_d1_missile (self, left != 0.0f ? -64.0f : 64.0f, dash);
		if (!QI (dash))
		{
			self.set (&qfields::attack_finished, G->time + 2.0f);
		}
	}
}

// dwell/dw_bosses.qc:75
void dw_d1_sidenext ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_sidenext);
	int t1 = E (G->self)->enemy.ofs ();
	if ((E (G->self)->lip > 0.0f) && QF (t1) && (E (E (G->self)->enemy)->health > 0.0f))
	{
		qc::dw_d1_side ();
		return;
	}
	game::self ().set (&qfields::state, E (G->self)->state - (float)((int)E (G->self)->state & (int)16.0f));
	QCALLD (E (G->self)->th_run);
}

// dwell/dw_bosses.qc:81
void dw_d1_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_side);
	float left = qbi::random () < 0.5f;
	if (left != 0.0f)
	{
		qc::DW_Seq (32.0f, 40.0f, qk::DW_AI_NONE, 1.0f, game::Fn (fnum::dw_d1_sideev), game::Fn (fnum::dw_d1_sidenext));
		return;
	}
	qc::DW_Seq (23.0f, 31.0f, qk::DW_AI_NONE, 0.0f, game::Fn (fnum::dw_d1_sideev), game::Fn (fnum::dw_d1_sidenext));
}

// dwell/dw_bosses.qc:88
void dw_d1_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_attack);
	if (qbi::random () > 0.800000012f && !E (G->self)->cnt)
	{
		qc::DW_Seq (41.0f, 64.0f, qk::DW_AI_FACE, 0.0f, game::Fn (fnum::dw_d1_bigev), game::Fn (fnum::DW_Run));
		return;
	}
	game::self ().set (&qfields::cnt, 0.0f);
	if (qbi::random () > 0.5f)
	{
		game::self ().set (&qfields::lip, 3.0f);
		game::self ().set (&qfields::state, (float)((int)E (G->self)->state | (int)16.0f));
	}
	else
	{
		game::self ().set (&qfields::lip, 2.0f);
		game::self ().set (&qfields::state, E (G->self)->state - (float)((int)E (G->self)->state & (int)16.0f));
	}
	qc::dw_d1_side ();
}

// dwell/dw_bosses.qc:101
float dw_d1_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_check);
	if ((G->time > self->attack_finished) && G->enemy_vis)
	{
		self.set (&qfields::attack_state, qk::AS_MISSILE);
		return 1.0f;
	}
	return 0.0f;
}

// dwell/dw_bosses.qc:110
void dw_d1_channel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_channel);
	// void() dw_d1_channel = { self.takedamage = DAMAGE_NO; DW_Seq(65, 87, DW_AI_STAND, 0, __NULL__, __NULL__); };
	game::self ().set (&qfields::takedamage, 0.0f);
	qc::DW_Seq (65.0f, 87.0f, qk::DW_AI_STAND, 0.0f, game::Fn (QI (0.0f)), game::Fn (QI (0.0f)));
}

// dwell/dw_bosses.qc:114
void dw_d1_wake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_wake);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	game::self ().set (&qfields::health, 1400.0f);
	int dest = bi::find (G->world, fld::targetname, E (G->self)->wad).ofs ();
	if (dest)
	{
		bi::setorigin (G->self, E (dest)->origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (dest)->origin - E (G->self)->origin));
	}
	game::self ().set (&qfields::dw_mon, qk::DW_MON_D1BOSS);
	qc::dw_d1_channel ();
}

// dwell/dw_bosses.qc:129
float dw_d1_survive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_survive);
	int ternary;
	float phase = (float)((int)E (G->self)->state & (int)15.0f);
	if (!QI (phase))
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
	{
		ternary = E (G->self)->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	if (phase == 3.0f)
	{
		qc::DW_UseNamed (Str (QI (E (G->self)->target.bits ())));
	}
	else if (phase == 2.0f)
	{
		qc::DW_UseNamed (Str (QI (E (G->self)->cu_target2.bits ())));
	}
	else
	{
		qc::DW_UseNamed (Str (QI (E (G->self)->cu_target3.bits ())));
	}
	bi::dprint (bi::sprintf (qstr::dwboss_d1boss_phase_g_over_nl, phase));
	game::self ().set (&qfields::state, E (G->self)->state - 1.0f);
	game::self ().set (&qfields::health, 1.0f);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::goalentity, G->world);
	game::self ().set (&qfields::enemy, G->world);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::d1boss_phasechange_wav, 1.0f, qk::ATTN_NONE);
	// DW_Seq(89, 123, DW_AI_NONE, 0, __NULL__, dw_d1_wake);
	qc::DW_Seq (89.0f, 123.0f, 0.0f, 0.0f, game::Fn (QI (0.0f)), game::Fn (fnum::dw_d1_wake));
	return 1.0f;
}

// dwell/dw_bosses.qc:147
void dw_d1_deathev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_deathev);
	if (self->frame != 112.0f)
	{
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		qc::ThrowGib (self, qstr::progs_gib1_mdl, -50.0f - (qbi::random () * 50.0f));
		qc::ThrowGib (self, qstr::progs_gib3_mdl, -50.0f - (qbi::random () * 50.0f));
		i = i + 1.0f;
	}
}

// dwell/dw_bosses.qc:157
void dw_d1_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_die);
	bi::dprint (qstr::dwboss_d1boss_died_nl);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::d1boss_phasechange_wav, 1.0f, qk::ATTN_NONE);
	qc::DW_UseNamed (Str (QI (E (G->self)->cu_target4.bits ())));
	qc::DW_Seq (89.0f, 123.0f, qk::DW_AI_NONE, 0.0f, game::Fn (fnum::dw_d1_deathev), game::Fn (fnum::SUB_Remove));
}

// dwell/dw_bosses.qc:166
void dw_d1_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_pain);
	float t1 = F (87952); // (read before written on a path: the VM's slot)
	float t0 = self->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = qbi::random () * 70.0f;
		t1 = (t1 + 20.0f) > damage;
	}
	if (t0 || t1)
	{
		return;
	}
	if (qbi::random () > 0.5f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::d1boss_pain1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (qbi::random () > 0.75f)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::d1boss_pain2_wav, 1.0f, qk::ATTN_NORM);
	}
}

// dwell/dw_bosses.qc:172
void dw_d1_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_walk);
	qc::DW_Seq (0.0f, 22.0f, qk::DW_AI_WALK, 16.0f, game::Fn (QI (0.0f)), game::Fn (QI (0.0f)));
}

/*dw:QUAKED monster_d1boss (1 0 0) (-32 -32 -96) (32 32 96)
Dwell's first boss, the Awoken: 1400 health, three phases.
target, target2, target3: fired as each phase ends
target4: fired at its death
include: where it wakes after a phase
*/
// dwell/dw_bosses.qc:181
void dw_monster_d1boss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_monster_d1boss);
	const Ent self = game::self ();
	if (!QI (qc::DW_SpawnOk (self)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	bi::precache_model (qstr::progs_mon_d1boss_mdl);
	bi::precache_model (qstr::progs_proj_d1boss_mdl);
	bi::precache_sound (qstr::d1boss_aggro_wav);
	bi::precache_sound (qstr::d1boss_atk_wav);
	bi::precache_sound (qstr::d1boss_phasechange_wav);
	bi::precache_sound (qstr::d1boss_pain1_wav);
	bi::precache_sound (qstr::d1boss_pain2_wav);
	bi::precache_sound (qstr::d1boss_proj_wav);
	self.set (&qfields::classname, qstr::monster_d1boss);
	self.set (&qfields::dw_mon, qk::DW_MON_D1BOSS);
	self.set (&qfields::health, 1400.0f);
	// (phases left; 16: a dash)
	self.set (&qfields::state, 3.0f);
	self.set (&qfields::yaw_speed, 30.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::dw_d1_channel));
	self.set (&qfields::th_walk, game::Fn (fnum::dw_d1_walk));
	self.set (&qfields::th_run, game::Fn (fnum::dw_d1_run));
	self.set (&qfields::th_missile, game::Fn (fnum::dw_d1_attack));
	self.set (&qfields::th_melee, game::Fn (fnum::dw_d1_run));
	self.set (&qfields::th_pain, game::Fn (fnum::dw_d1_pain));
	self.set (&qfields::th_die, game::Fn (fnum::dw_d1_die));
	self.set (&qfields::th_survive, game::Fn (fnum::dw_d1_survive));
	self.set (&qfields::vr_th_checkattack, game::Fn (fnum::dw_d1_check));
	if (QCPP_SEQ (self->deathtype, qstr::empty))
	{
		self.set (&qfields::deathtype, qstr::was_put_to_sleep_by_the);
	}
	qc::monster_add_to_counter (self);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (G->self, qstr::progs_mon_d1boss_mdl);
	// (P2b: up to its head, 125 up: shots at it hit the box)
	bi::setsize (G->self, glm::vec3 (-32.0f, -32.0f, -96.0f), glm::vec3 (32.0f, 32.0f, 140.0f));
	qc::DW_MonsterRow ();
	qc::flymonster_start (self);
}

// dwell/dw_bosses.qc:243
void dw_d2_head (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_head);
	if (!self->goalentity)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	glm::vec3 d = E (self->goalentity)->origin - self->origin;
	self.set (&qfields::velocity, qbi::normalize (d) * self->speed);
	// (when it is there)
	self.set (&qfields::attack_state, G->time + qbi::max_ (qbi::vlen (d) / qbi::max_ (self->speed, 1.0f), 0.0500000007f));
}

// dwell/dw_bosses.qc:256
void dw_d2_nextcorner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_nextcorner);
	self.set (&qfields::goalentity,
	          Ent (self->goalentity ? QI (bi::find (G->world, fld::targetname, E (self->goalentity)->target).bits ())
	                                : bi::find (G->world, fld::targetname, self->wad).ofs ()));
	qc::dw_d2_head (self);
}

// dwell/dw_bosses.qc:264
void dw_d2_turn (Ent self, float want)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_turn);
	float d = want - self->angles.x;
	d = d - (360.0f * qbi::floor ((d + 180.0f) / 360.0f));
	float y = 0.0f - self->angles.y;
	y = y - (360.0f * qbi::floor ((y + 180.0f) / 360.0f));
	QSETF (self, fld::avelocity, 831238, d * 5.0f);
	QSETF (self, fld::avelocity_y, 831241, y * 5.0f);
}

// dwell/dw_bosses.qc:276
Ent DW_SwarmShot (Ent self, glm::vec3 from, glm::vec3 spot, float dmg, float spd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_SwarmShot);
	int m = qc::DW_Missile (self, from, glm::vec3 (0.0f, 0.0f, 400.0f), qstr::progs_e2_hell_rocket_mdl, 0.0f, dmg, 8.0f).ofs ();
	// (an enemy's shot whatever fired it: a swing bats it back, vr_deflect)
	Ent (m).set (&qfields::vr_foeshot, 1.0f);
	Ent (m).set (&qfields::lip, spd);
	Ent (m).set (&qfields::think, game::Fn (fnum::DW_MissileHome));
	Ent (m).set (&qfields::nextthink, G->time + 0.100000001f);
	int mk = bi::spawn ().ofs ();
	Ent (mk).set (&qfields::classname, qstr::dw_hellmark);
	bi::setmodel (Ent (mk), qstr::progs_e2_marker_mdl);
	bi::setorigin (Ent (mk), spot);
	Ent (mk).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (mk).set (&qfields::nextthink, G->time + 5.0f);
	Ent (mk).set (&qfields::health, 1.0f);
	Ent (m).set (&qfields::enemy, Ent (mk));
	Ent (m).set (&qfields::pain_finished, G->time + 4.0f);
	return Ent (m);
}

// dwell/dw_bosses.qc:296
void dw_d2_swarm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_swarm);
	float ternary_77514, ternary_77515, ternary_77520;
	glm::vec3 ternary, ternary_77506;
	int centre = bi::find (G->world, fld::targetname, self->cu_target2).ofs ();
	if (centre)
	{
		ternary = E (centre)->origin;
	}
	else
	{
		if (self->enemy)
		{
			ternary_77506 = E (self->enemy)->origin;
		}
		else
		{
			ternary_77506 = self->origin;
		}
		ternary = ternary_77506;
	}
	glm::vec3 mid = ternary;
	float a = qbi::random () * 360.0f;
	glm::vec3 v0 = qc::DW_Yaw (a) * 320.0f;
	v0 = v0 * qbi::random ();
	glm::vec3 aim = (mid + v0) - glm::vec3 (0.0f, 0.0f, 160.0f);
	if ((G->skill >= 2.0f) || G->coop)
	{
		ternary_77514 = 80.0f;
	}
	else
	{
		if (G->skill == 1.0f)
		{
			ternary_77515 = 60.0f;
		}
		else
		{
			ternary_77515 = 20.0f;
		}
		ternary_77514 = ternary_77515;
	}
	float dmg = ternary_77514;
	float i = 0.0f;
	while (frame.turn () && (i < 7.0f))
	{
		v0 = qc::DW_Yaw (i * 51.4000015f);
		if (i != 0.0f)
		{
			ternary_77520 = 192.0f;
		}
		else
		{
			ternary_77520 = 0.0f;
		}
		glm::vec3 spot = aim + (v0 * ternary_77520);
		bi::traceline (spot + glm::vec3 (0.0f, 0.0f, 256.0f), spot - glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, self);
		// (the swarm lands spread out)
		qc::DW_SwarmShot (self, self->origin + glm::vec3 (0.0f, 0.0f, 160.0f), G->trace_endpos, dmg, 400.0f + (50.0f * i));
		i = i + 1.0f;
	}
}

// dwell/dw_bosses.qc:313
void dw_d2_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_fly);
	bi::setmodel (self->dw_child, qstr::empty);
	self->dw_child.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::state, qk::DW_D2_FLYING);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	QSETF (self, fld::avelocity_z, 831366, self->yaw_speed);
	self.set (&qfields::goalentity, G->world);
	qc::dw_d2_nextcorner (self);
}

// dwell/dw_bosses.qc:329
float dw_d2_pushout (Ent self, Ent p, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_pushout);
	glm::vec3 c = self->origin;
	glm::vec3 at = E (p)->origin;
	// (the boxes' half sizes together, past the
	float hx = (self->maxs.x - E (p)->mins.x) + 3.0f;
	float hy = (self->maxs.y - E (p)->mins.y) + 3.0f;
	float t = 1000000.0f;
	if (xDir.x > 0.00999999978f)
	{
		t = qbi::min_ (t, ((c.x + hx) - at.x) / xDir.x);
	}
	else if (xDir.x < -0.00999999978f)
	{
		t = qbi::min_ (t, ((c.x - hx) - at.x) / xDir.x);
	}
	if (xDir.y > 0.00999999978f)
	{
		t = qbi::min_ (t, ((c.y + hy) - at.y) / xDir.y);
	}
	else if (xDir.y < -0.00999999978f)
	{
		t = qbi::min_ (t, ((c.y - hy) - at.y) / xDir.y);
	}
	if (xDir.z > 0.5f)
	{
		t = ((((c.z + self->maxs.z) - E (p)->mins.z) + 3.0f) - at.z) / xDir.z;
	}
	if ((t >= 1000000.0f) || (t < 0.0f))
	{
		return 0.0f;
	}
	glm::vec3 to = at + (xDir * t);
	// (room there: nothing but the Sculptor)
	bi::tracebox (to, E (p)->mins, E (p)->maxs, to, 0.0f, self);
	if (G->trace_startsolid || G->trace_allsolid)
	{
		return 0.0f;
	}
	// (and the way there through the world: no wall crossed)
	bi::tracebox (at, E (p)->mins, E (p)->maxs, to, 1.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		return 0.0f;
	}
	bi::setorigin (p, to);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	p.set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
	bi::dprint (bi::sprintf (qstr::dwboss_d2boss_pushed_s_out_of, E (p)->netname.bits (), to));
	return 1.0f;
}

// dwell/dw_bosses.qc:353
void dw_d2_freeplayers (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_freeplayers);
	float t2 = F (87952); // (read before written on a path: the VM's slot)
	if (self->solid != qk::SOLID_BBOX)
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		float t1 = E (p)->health > 0.0f;
		if (QI (t1))
		{
			t2 = E (p)->solid == qk::SOLID_SLIDEBOX;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmin.x < self->absmax.x;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmax.x > self->absmin.x;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmin.y < self->absmax.y;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmax.y > self->absmin.y;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmin.z < self->absmax.z;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmax.z > self->absmin.z;
		}
		if (t1 && t2)
		{
			glm::vec3 away = E (p)->origin - self->origin;
			away.z = 0.0f;
			float yaw = qbi::vlen (away) > 1.0f ? bi::vectoyaw (away) : E (p)->angles.y;
			float done = 0.0f;
			float k = 0.0f;
			while (frame.turn ())
			{
				t2 = !done;
				if (!((k < 9.0f) && t2))
					break;
				float a = yaw + ((45.0f * qbi::ceil (k / 2.0f)) * ((float)((int)k & (int)1.0f) != 0.0f ? 1.0f : -1.0f));
				done = qc::dw_d2_pushout (self, Ent (p), k < 8.0f ? qc::DW_Yaw (a) : glm::vec3 (0.0f, 0.0f, 1.0f));
				k = k + 1.0f;
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// dwell/dw_bosses.qc:380
void dw_d2_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_think);
	QSETF (self, fld::nextthink, 831577, G->time + 0.100000001f);
	qc::dw_d2_freeplayers (self);
	int sh = self->dw_child.ofs ();
	float e = G->time - self->dw_r0;
	if (self->state == qk::DW_D2_FLYING)
	{
		if (G->time >= self->attack_state)
		{
			if (self->goalentity)
			{
				bi::setorigin (self, E (self->goalentity)->origin);
			}
			qc::dw_d2_nextcorner (self);
		}
		else
		{
			qc::dw_d2_head (self);
		}
		if (self->attack_state > G->time)
		{
			self.set (&qfields::nextthink, qbi::min_ (self->nextthink, self->attack_state));
		}
		int t2 = self->enemy.ofs ();
		if ((G->time >= self->attack_finished) && QF (t2))
		{
			qc::dw_d2_swarm (self);
			QSETF (self, fld::attack_finished, 831616, (G->time + 2.0f) + (2.0f * qbi::random ()));
		}
		if (QCPP_ENOT (self->enemy) || (E (self->enemy)->health <= 0.0f))
		{
			self.set (&qfields::enemy, bi::checkclient ());
		}
		glm::vec3 look = bi::vectoangles (E (self->enemy)->origin - self->origin);
		qc::dw_d2_turn (self, self->enemy ? look.x : -90.0f);
		// (still: nothing pushes it)
	}
	else
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (self->state == qk::DW_D2_SHIELD)
	{
		qc::dw_d2_turn (self, -90.0f);
		if (e >= 0.5f)
		{
			if (QCPP_SEQ (E (sh)->model, qstr::empty))
			{
				// setmodel(sh, DW_D2_SHIELD_MDL);
				bi::setmodel (Ent (sh), Str (G->DW_D2_SHIELD_MDL_));
				bi::setorigin (Ent (sh), self->origin);
			}
			Ent (sh).set (&qfields::angles, self->angles);
			Ent (sh).set (&qfields::frame, 16.0f + qbi::min_ (5.0f, qbi::floor ((e - 0.5f) * 10.0f)));
			Ent (sh).set (&qfields::alpha, 0.100000001f * (E (sh)->frame - 15.0f));
		}
		if (!(e >= 1.10000002f))
		{
			return;
		}
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::state, qk::DW_D2_TELEPORT);
		self.set (&qfields::dw_r0, G->time);
		return;
	}
	if (self->state == qk::DW_D2_TELEPORT)
	{
		self.set (&qfields::frame, qbi::min_ (15.0f, 1.0f + qbi::floor (e * 10.0f)));
		int dest = bi::find (G->world, fld::targetname, self->cu_target2).ofs ();
		// (out: to its arena's centre, coming in)
		if ((self->frame >= 9.0f) && QF (dest) && qvne (self->origin, E (dest)->origin))
		{
			bi::setorigin (self, E (dest)->origin);
			bi::setorigin (Ent (sh), self->origin);
		}
		Ent (sh).set (&qfields::frame, self->frame);
		if (!(e >= 1.5f))
		{
			return;
		}
		self.set (&qfields::frame, 0.0f);
		Ent (sh).set (&qfields::frame, 0.0f);
		self.set (&qfields::state, qk::DW_D2_REST);
		QSETF (self, fld::avelocity_z, 831731, self->yaw_speed * -0.5f);
		QSETF (sh, fld::avelocity_z, 831734, self->avelocity.z);
		self.set (&qfields::pain_finished, G->time + self->wait);
		return;
	}
	if ((self->state == qk::DW_D2_REST) && (G->time >= self->pain_finished))
	{
		qc::dw_d2_fly (self);
	}
}

// dwell/dw_bosses.qc:456
void DW_D2_FightBox (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_D2_FightBox);
	e.set (&qfields::solid, qk::SOLID_BBOX);
	bi::setsize (e, glm::vec3 (-144.0f, -144.0f, -144.0f), glm::vec3 (144.0f, 144.0f, 144.0f));
}

// dwell/dw_bosses.qc:462
void dw_d2_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_wake);
	bi::dprint (qstr::dwboss_d2boss_fight_nl);
	qc::DW_D2_FightBox (self);
	self.set (&qfields::attack_finished, G->time + 3.0f);
	self.set (&qfields::enemy, bi::checkclient ());
	qc::dw_d2_fly (self);
	self.set (&qfields::think, game::Fn (fnum::dw_d2_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// dwell/dw_bosses.qc:473
void dw_d2_intro (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_intro);
	if (self->state != qk::DW_D2_DORMANT)
	{
		return;
	}
	self.set (&qfields::enemy, G->activator);
	bi::setmodel (self, qstr::progs_mon_d2bossb_mdl);
	qc::ThrowGib (self, qstr::progs_gib_d2bosscrystala_mdl, -50.0f);
	qc::ThrowGib (self, qstr::progs_gib_d2bosscrystalb_mdl, -65.0f);
	qc::ThrowGib (self, qstr::progs_gib_d2bosscrystalc_mdl, -55.0f);
	qc::ThrowGib (self, qstr::progs_gib_d2bossstonec_mdl, -25.0f);
	qc::ThrowGib (self, qstr::progs_gib_d2bossstoned_mdl, -25.0f);
	qc::DW_Boom (self->origin);
	self.set (&qfields::state, qk::DW_D2_INTRO);
	self.set (&qfields::think, game::Fn (fnum::dw_d2_wake));
	self.set (&qfields::nextthink, G->time + 2.0f);
}

// dwell/dw_bosses.qc:491
float dw_d2_survive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_survive);
	const Ent self = game::self ();
	int ternary;
	// (trigger_killboss's mark)
	if (self->dw_marked != 0.0f)
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	bi::dprint (qstr::dwboss_d2boss_phase_over_nl);
	qc::DW_UseNamed (self->target);
	self.set (&qfields::health, self->max_health);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::state, qk::DW_D2_SHIELD);
	self.set (&qfields::dw_r0, G->time);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	return 1.0f;
}

// dwell/dw_bosses.qc:508
void dw_d2_deathev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_deathev);
	QSETF (self, fld::avelocity_z, 831843, self->avelocity.z * 0.850000024f);
	if (qbi::random () < 0.400000006f)
	{
		glm::vec3 v0 = self->origin;
		glm::vec3 v1 = glm::vec3 (128.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 128.0f, 0.0f) * qc::crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 0.0f, 128.0f) * qc::crandom ();
		qc::DW_Boom (v0 + v1);
	}
}

// dwell/dw_bosses.qc:513
void dw_d2_dead ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_dead);
	const Ent self = game::self ();
	int ternary;
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	qc::DW_UseNamed (self->cu_target4);
	if (self->dw_child)
	{
		bi::remove (self->dw_child);
	}
	bi::remove (G->self);
}

// dwell/dw_bosses.qc:520
void dw_d2_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_die);
	bi::dprint (qstr::dwboss_d2boss_died_nl);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::d2boss_death_wav, 1.0f, qk::ATTN_NONE);
	game::self ().set (&qfields::state, qk::DW_D2_DYING);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (G->self, fld::avelocity, 831891, 0.0f);
	QSETF (G->self, fld::avelocity_y, 831893, 0.0f);
	bi::setmodel (E (G->self)->dw_child, qstr::empty);
	qc::DW_Seq (16.0f, 80.0f, qk::DW_AI_NONE, 0.0f, game::Fn (fnum::dw_d2_deathev), game::Fn (fnum::dw_d2_dead));
}

/*dw:QUAKED monster_d2boss (1 0 0) (-48 -48 -48) (48 48 48)
Dwell's second boss, the Sculptor: dormant until used.
strength: health (1000)
speed: flight speed (300)
wait: rest after a phase (40)
include: its first path corner
target: fired as each phase ends
target2: its arena's centre
target4: fired at its death
*/
// dwell/dw_bosses.qc:543
void dw_monster_d2boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_monster_d2boss);
	float ternary, ternary_77501;
	if (!QI (qc::DW_SpawnOk (self)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_mon_d2boss_mdl);
	bi::precache_model (qstr::progs_mon_d2bossb_mdl);
	bi::precache_model (qstr::progs_gib_d2bosscrystala_mdl);
	bi::precache_model (qstr::progs_gib_d2bosscrystalb_mdl);
	bi::precache_model (qstr::progs_gib_d2bosscrystalc_mdl);
	bi::precache_model (qstr::progs_gib_d2bossstonec_mdl);
	bi::precache_model (qstr::progs_gib_d2bossstoned_mdl);
	bi::precache_model (qstr::progs_e2_marker_mdl);
	bi::precache_model (qstr::progs_e2_hell_rocket_mdl);
	// precache_model(DW_D2_SHIELD_MDL);
	bi::precache_model (Str (G->DW_D2_SHIELD_MDL_));
	bi::precache_sound (qstr::d2boss_death_wav);
	int sh = bi::spawn ().ofs ();
	Ent (sh).set (&qfields::classname, qstr::dw_d2_shield);
	Ent (sh).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (sh).set (&qfields::owner, self);
	bi::setorigin (Ent (sh), self->origin);
	self.set (&qfields::dw_child, Ent (sh));
	self.set (&qfields::classname, qstr::monster_d2boss);
	self.set (&qfields::dw_mon, qk::DW_MON_D2BOSS);
	if (self->cu_strength > 0.0f)
	{
		ternary = self->cu_strength;
	}
	else
	{
		ternary = 1000.0f;
	}
	self.set (&qfields::health, ternary);
	self.set (&qfields::max_health, self->health);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 300.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 40.0f);
	}
	if (self->fixangle != 0.0f)
	{
		ternary_77501 = self->fixangle;
	}
	else
	{
		ternary_77501 = 180.0f;
	}
	self.set (&qfields::yaw_speed, ternary_77501);
	self.set (&qfields::fixangle, 0.0f);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	G->total_monsters = G->total_monsters + 1.0f;
	qc::monster_add_to_counter (self);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	bi::setmodel (self, qstr::progs_mon_d2boss_mdl);
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (self, fld::angles, 832002, -90.0f);
	self.set (&qfields::state, qk::DW_D2_DORMANT);
	self.set (&qfields::th_die, game::Fn (fnum::dw_d2_die));
	self.set (&qfields::th_survive, game::Fn (fnum::dw_d2_survive));
	self.set (&qfields::use, game::Fn (fnum::dw_d2_intro));
	if (QCPP_SEQ (self->deathtype, qstr::empty))
	{
		self.set (&qfields::deathtype, qstr::was_killed_by_the_sculptor);
	}
	// (the toolgun's: no map to wake it)
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		self.set (&qfields::think, game::Fn (fnum::dw_d2_intro));
		self.set (&qfields::nextthink, G->time + 1.0f);
	}
}

// dwell/dw_bosses.qc:595
void dw_killboss_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_killboss_use);
	int b = bi::find (G->world, fld::targetname, self->target).ofs ();
	if (!b)
	{
		return;
	}
	bi::dprint (qstr::dwboss_d2boss_marked_nl);
	Ent (b).set (&qfields::dw_marked, 1.0f);
	Ent (b).set (&qfields::health, 666.0f);
}

/*dw:QUAKED trigger_killboss (.5 .5 .5) (-8 -8 -8) (8 8 8)
Dwell: used, marks the boss its target names to die next time (666 health left).
*/
// dwell/dw_bosses.qc:606
void dw_trigger_killboss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_trigger_killboss);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::dw_killboss_use));
}

// dwell/dw_bosses.qc:678
void DW_HellHit (Ent victim, Ent inflictor, Ent attacker, float dmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellHit);
	G->dw_hell_hits = G->dw_hell_hits + 1.0f;
	glm::vec3 keep = E (victim)->velocity;
	qc::T_Damage (victim, inflictor, attacker, dmg);
	if ((float)((int)E (victim)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		victim.set (&qfields::velocity, keep);
	}
}

// dwell/dw_bosses.qc:687
void dw_hb_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hb_fade);
	self.set (&qfields::alpha,
	          0.899999976f - (0.300000012f * qbi::floor (((G->time - self->pain_finished) * 10.0f) + 0.00999999978f)));
	if (self->alpha < 0.100000001f)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::dw_hb_fade));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// dwell/dw_bosses.qc:700
void dw_hb_resume (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hb_resume);
	self.set (&qfields::velocity, self->dw_vel);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::think, game::Fn (fnum::dw_hb_fade));
	self.set (&qfields::nextthink, qbi::max_ (G->time, self->pain_finished));
}

// dwell/dw_bosses.qc:710
void dw_hb_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hb_touch);
	int ternary = I (77500); // (read before written on a path: the VM's slot)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	// (another shot overlapping it: a trigger)
	if (E (G->other)->solid == qk::SOLID_TRIGGER || E (G->other)->solid == qk::SOLID_NOT)
	{
		return;
	}
	float batted = (float)((int)E (E (G->self)->owner)->flags & (int)qk::FL_CLIENT);
	float t0 = E (G->other)->takedamage;
	if (t0 != 0.0f)
	{
		ternary = batted != 0.0f ? QI (G->other.ofs () != QI (E (G->self)->owner.bits ()))
		                         : QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT));
	}
	if (t0 && QF (ternary))
	{
		qc::DW_HellHit (G->other,
		                G->self,
		                Ent (batted != 0.0f ? E (G->self)->owner.ofs () : E (G->self)->dw_shooter.ofs ()),
		                E (G->self)->dmg);
		bi::remove (G->self);
		return;
	}
	if (!batted && (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		game::self ().set (&qfields::owner, G->other);
		game::self ().set (&qfields::think, game::Fn (fnum::dw_hb_resume));
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	bi::remove (G->self);
}

// dwell/dw_bosses.qc:735
Ent DW_HellShot (Ent self, glm::vec3 org, glm::vec3 dir, float spd, float hurt, float life)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellShot);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, qstr::dw_hellshot);
	Ent (b).set (&qfields::owner, self->owner);
	Ent (b).set (&qfields::dw_shooter, self->owner);
	Ent (b).set (&qfields::vr_foeshot, 1.0f);
	Ent (b).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// (it hits what it flies into, never another of its kind: they start together)
	Ent (b).set (&qfields::solid, qk::SOLID_TRIGGER);
	// setmodel(b, DW_HELL_MDL);
	bi::setmodel (Ent (b), Str (G->DW_HELL_MDL_));
	bi::setsize (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (b), org);
	glm::vec3 v0 = qbi::normalize (dir) * spd;
	Ent (b).set (&qfields::velocity, v0);
	Ent (b).set (&qfields::dw_vel, E (b)->velocity);
	Ent (b).set (&qfields::angles, bi::vectoangles (E (b)->velocity));
	Ent (b).set (&qfields::dmg, hurt);
	Ent (b).set (&qfields::touch, game::Fn (fnum::dw_hb_touch));
	Ent (b).set (&qfields::pain_finished, G->time + life);
	Ent (b).set (&qfields::think, game::Fn (fnum::dw_hb_fade));
	Ent (b).set (&qfields::nextthink, E (b)->pain_finished);
	G->dw_hell_shots = G->dw_hell_shots + 1.0f;
	return Ent (b);
}

// dwell/dw_bosses.qc:760
Ent DW_HellPiece (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellPiece);
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::classname, qstr::dw_hellshot);
	Ent (b).set (&qfields::owner, self);
	Ent (b).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	// setmodel(b, DW_HELL_MDL);
	bi::setmodel (Ent (b), Str (G->DW_HELL_MDL_));
	bi::setsize (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (b), org);
	G->dw_hell_shots = G->dw_hell_shots + 1.0f;
	return Ent (b);
}

// dwell/dw_bosses.qc:774
void DW_HellRing (glm::vec3 c, float lo, float hi, float dmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellRing);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if ((E (p)->health > 0.0f) && E (p)->takedamage && (c.z > E (p)->absmin.z) && (c.z < E (p)->absmax.z))
		{
			glm::vec3 d = E (p)->origin - c;
			d.z = 0.0f;
			if ((qbi::vlen (d) >= lo) && (qbi::vlen (d) <= hi))
			{
				qc::DW_HellHit (Ent (p), G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// dwell/dw_bosses.qc:791
float DW_PulseRadius (float e, float lo, float hi, float idle, float spd, float n)
{
	const FnFrame frame (fnum::DW_PulseRadius);
	e = e - 0.400000006f;
	float d = (hi - lo) / spd;
	float per = (2.0f * idle) + (2.0f * d);
	if (e < 0.0f || e >= (n * per))
	{
		return lo;
	}
	e = e - (per * qbi::floor (e / per));
	if (e < idle)
	{
		return lo;
	}
	e = e - idle;
	if (e < d)
	{
		return lo + (e * spd);
	}
	e = e - d;
	if (e < idle)
	{
		return hi;
	}
	return hi - (qbi::min_ (e - idle, d) * spd);
}

// dwell/dw_bosses.qc:808
void dw_hell_wheelshot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hell_wheelshot);
	int w = self->owner.ofs ();
	if (QCPP_SNE (E (w)->classname, qstr::dw_helltask) || (G->time >= self->pain_finished))
	{
		qc::dw_hb_fade (self);
		return;
	}
	float rad = E (w)->lip;
	float e = (G->time + 0.100000001f) - self->dw_r0;
	float r = qbi::min_ (rad, 100.0f * e);
	float ang = self->cnt + (225.0f * qbi::max_ (0.0f, e - (rad / 100.0f)));
	glm::vec3 v0 = E (w)->origin + (E (w)->velocity * 0.100000001f);
	glm::vec3 v1 = qc::DW_Yaw (ang) * r;
	glm::vec3 want = v0 + v1;
	self.set (&qfields::velocity, (want - self->origin) * 10.0f);
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	self.set (&qfields::think, game::Fn (fnum::dw_hell_wheelshot));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// dwell/dw_bosses.qc:828
void dw_hell_tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hell_tick);
	float i;
	int sct;
	glm::vec3 v3, v4, v5, v6, v7;
	// dw_hell_row r = DW_HELL[self.dw_row];
	float t0 = E (G->self)->dw_row * 11.0f;
	v4.x = F (g::DW_HELL_ + game::arrayIndex (t0, 308));
	v4.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 1.0f, 308));
	v4.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 2.0f, 308));
	v5.x = F (g::DW_HELL_ + game::arrayIndex (t0 + 3.0f, 308));
	v5.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 4.0f, 308));
	v5.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 5.0f, 308));
	v6.x = F (g::DW_HELL_ + game::arrayIndex (t0 + 6.0f, 308));
	v6.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 7.0f, 308));
	v6.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 8.0f, 308));
	float t1 = F (g::DW_HELL_ + game::arrayIndex (t0 + 9.0f, 308));
	float t2 = F (g::DW_HELL_ + game::arrayIndex (t0 + 10.0f, 308));
	glm::vec3 v0 = v4;
	glm::vec3 v1 = v5;
	glm::vec3 v2 = v6;
	float r_dmg = t1;
	float r_flag = t2;
	game::self ().set (&qfields::nextthink, G->time + qbi::max_ (v1.z, 0.0500000007f));
	if ((v0.y == qk::DW_HK_LINE) || (v0.y == qk::DW_HK_TWOLINES) || (v0.y == qk::DW_HK_BARRAGE))
	{
		if ((E (G->self)->cnt < 1.0f) || (E (E (G->self)->enemy)->health <= 0.0f))
		{
			bi::remove (G->self);
			return;
		}
		glm::vec3 at = v0.z != 0.0f ? E (E (G->self)->enemy)->origin : E (G->self)->oldorigin;
		if (v0.y == qk::DW_HK_LINE)
		{
			qc::DW_HellShot (game::self (), E (G->self)->origin, at - E (G->self)->origin, v2.z, r_dmg, v2.x);
		}
		else if (v0.y == qk::DW_HK_TWOLINES)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (at - E (G->self)->origin));
			qc::DW_HellShot (game::self (), E (G->self)->origin, (G->v_forward * 100.0f) + (G->v_right * v1.x), v2.z, r_dmg, v2.x);
			qc::DW_HellShot (game::self (), E (G->self)->origin, (G->v_forward * 100.0f) - (G->v_right * v1.x), v2.z, r_dmg, v2.x);
		}
		else
		{
			v3 = qc::DW_Yaw (qbi::random () * 360.0f);
			glm::vec3 spot = at + ((v3 * qbi::random ()) * v0.z);
			bi::traceline (spot + glm::vec3 (0.0f, 0.0f, 64.0f),
			               spot - glm::vec3 (0.0f, 0.0f, 1024.0f),
			               1.0f,
			               E (G->self)->enemy);
			int m = qc::DW_SwarmShot (game::self (), E (G->self)->origin, G->trace_endpos, r_dmg, v2.z).ofs ();
			Ent (m).set (&qfields::owner, E (G->self)->owner);
			// (its siblings pass each other: DW_MissileTouch)
			Ent (m).set (&qfields::classname, qstr::dw_hellshot);
			G->dw_hell_shots = G->dw_hell_shots + 1.0f;
		}
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		return;
	}
	if (v0.y == qk::DW_HK_CIRCLE)
	{
		if (E (G->self)->cnt < 1.0f)
		{
			bi::remove (G->self);
			return;
		}
		float steps = v1.x - v0.z;
		if (steps <= 0.0f)
		{
			steps = steps + 24.0f;
		}
		float half = E (E (G->self)->owner)->cnt != 0.0f ? 0.5f : 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < steps))
		{
			QSETV (OFS_RETURN, qc::DW_Yaw (((v0.z + i) + half) * 15.0f));
			qc::DW_HellShot (game::self (), E (G->self)->origin, QV (OFS_RETURN), v2.z, r_dmg, v2.x);
			i = i + 1.0f;
		}
		if (r_flag != 0.0f)
		{
			Ent (E (G->self)->owner).set (&qfields::cnt, !E (E (G->self)->owner)->cnt);
		}
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		return;
	}
	if (v0.y == qk::DW_HK_SPIRAL)
	{
		if (E (G->self)->cnt < 1.0f)
		{
			bi::remove (G->self);
			return;
		}
		QSETV (OFS_RETURN, qc::DW_Yaw (E (G->self)->count * 7.5f));
		qc::DW_HellShot (game::self (), E (G->self)->origin, QV (OFS_RETURN), v2.z, r_dmg, v2.x);
		game::self ().set (&qfields::count, E (G->self)->count + (r_flag != 0.0f ? 1.0f : -1.0f));
		game::self ().set (&qfields::count, E (G->self)->count - (48.0f * qbi::floor (E (G->self)->count / 48.0f)));
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	float e = G->time - E (G->self)->dw_r0;
	if (v0.y == qk::DW_HK_WHEEL)
	{
		// (its start: drifting off, its shots out)
		if (!QI (E (G->self)->lip))
		{
			game::self ().set (&qfields::lip, v0.z * 100.0f);
			game::self ().set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
			v3 = qc::DW_Yaw (qbi::random () * 360.0f) * v2.z;
			game::self ().set (&qfields::velocity, v3);
			i = 0.0f;
			while (frame.turn () && (i < v1.y))
			{
				int s = qc::DW_HellPiece (game::self (), E (G->self)->origin).ofs ();
				Ent (s).set (&qfields::cnt, (i * 360.0f) / v1.y);
				Ent (s).set (&qfields::dw_r0, G->time);
				Ent (s).set (&qfields::pain_finished, (G->time + v2.x) - 1.0f);
				Ent (s).set (&qfields::think, game::Fn (fnum::dw_hell_wheelshot));
				Ent (s).set (&qfields::nextthink, G->time);
				i = i + 1.0f;
			}
			return;
		}
		if (e >= v2.x)
		{
			bi::remove (G->self);
			return;
		}
		if (e >= v0.z)
		{
			qc::DW_HellRing (E (G->self)->origin, E (G->self)->lip - 9.0f, E (G->self)->lip + 9.0f, r_dmg);
		}
		return;
	}
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 1.0f);
		game::self ().set (&qfields::count, v0.z);
		i = 23.0f;
		while (frame.turn () && (i >= 0.0f))
		{
			v3 = E (G->self)->origin;
			v7 = qc::DW_Yaw (i * 15.0f) * v0.z;
			sct = qc::DW_HellPiece (game::self (), v3 + v7).ofs ();
			Ent (sct).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * (i * 15.0f));
			Ent (sct).set (&qfields::alpha, 0.300000012f);
			Ent (sct).set (&qfields::enemy, E (G->self)->enemy);
			game::self ().set (&qfields::enemy, Ent (sct));
			i = i + -1.0f;
		}
		return;
	}
	float total = 0.400000006f + (v1.y * ((2.0f * v1.z) + ((2.0f * (v1.x - v0.z)) / v2.z)));
	float now = qc::DW_PulseRadius (e, v0.z, v1.x, v1.z, v2.z, v1.y);
	float next = qc::DW_PulseRadius (e + 0.100000001f, v0.z, v1.x, v1.z, v2.z, v1.y);
	float seen = e < 0.400000006f ? qbi::min_ (1.0f, 0.300000012f + (e * 1.75f)) : 1.0f;
	if (e >= total)
	{
		seen = 0.899999976f - (3.0f * (e - total));
	}
	sct = E (G->self)->enemy.ofs ();
	i = 0.0f;
	while (frame.turn () && sct)
	{
		int nx = E (sct)->enemy.ofs ();
		if (seen < 0.100000001f)
		{
			bi::remove (Ent (sct));
		}
		else
		{
			v3 = E (G->self)->origin;
			v7 = qc::DW_Yaw (i * 15.0f) * next;
			Ent (sct).set (&qfields::velocity, ((v3 + v7) - E (sct)->origin) * 10.0f);
			Ent (sct).set (&qfields::alpha, seen);
		}
		sct = nx;
		i = i + 1.0f;
	}
	if (seen < 0.100000001f)
	{
		bi::remove (G->self);
		return;
	}
	if ((e >= 0.300000012f) && (e < total))
	{
		qc::DW_HellRing (E (G->self)->origin,
		                 qbi::min_ (E (G->self)->count, now) - 17.0f,
		                 qbi::max_ (E (G->self)->count, now) + 17.0f,
		                 r_dmg);
	}
	game::self ().set (&qfields::count, now);
}

// dwell/dw_bosses.qc:962
void DW_HellStart (Ent self, float row)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellStart);
	[[maybe_unused]] float r_dmg;
	float r_flag, each, ternary_77515, ternary_77516, ternary_77517, t0, t1, t2, t3;
	int p, ternary, t;
	glm::vec3 v0, v1, v2, v3, v4, v5;
	// dw_hell_row r = DW_HELL[row];
	t0 = row * 11.0f;
	v3.x = F (g::DW_HELL_ + game::arrayIndex (t0, 308));
	v3.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 1.0f, 308));
	v3.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 2.0f, 308));
	v4.x = F (g::DW_HELL_ + game::arrayIndex (t0 + 3.0f, 308));
	v4.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 4.0f, 308));
	v4.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 5.0f, 308));
	v5.x = F (g::DW_HELL_ + game::arrayIndex (t0 + 6.0f, 308));
	v5.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 7.0f, 308));
	v5.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 8.0f, 308));
	t1 = F (g::DW_HELL_ + game::arrayIndex (t0 + 9.0f, 308));
	t2 = F (g::DW_HELL_ + game::arrayIndex (t0 + 10.0f, 308));
	v0 = v3;
	v1 = v4;
	v2 = v5;
	r_dmg = t1;
	r_flag = t2;
	t0 = (v0.y == qk::DW_HK_LINE) || (v0.y == qk::DW_HK_TWOLINES);
	t3 = v0.y == qk::DW_HK_BARRAGE;
	each = t0 || t3;
	if (each != 0.0f)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	p = ternary;
	do
	{
		frame.loop ();
		t0 = !each;
		if (!QI (t0))
		{
			t3 = E (p)->health > 0.0f && E (p)->deadflag == qk::DEAD_NO;
		}
		if (t0 || t3)
		{
			t = bi::spawn ().ofs ();
			Ent (t).set (&qfields::classname, qstr::dw_helltask);
			Ent (t).set (&qfields::owner, self);
			Ent (t).set (&qfields::dw_row, row);
			bi::setorigin (Ent (t), self->origin);
			Ent (t).set (&qfields::enemy, Ent (p));
			Ent (t).set (&qfields::oldorigin, E (p)->origin);
			Ent (t).set (&qfields::cnt, v1.y);
			Ent (t).set (&qfields::count, v0.z);
			// (its steps round from a to b, Dwell's count)
			if (v0.y == qk::DW_HK_SPIRAL)
			{
				if (r_flag != 0.0f)
				{
					if (v1.x > v0.z)
					{
						ternary_77515 = v1.x - v0.z;
					}
					else
					{
						ternary_77515 = (48.0f - v0.z) + v1.x;
					}
					ternary_77516 = ternary_77515;
				}
				else
				{
					if (v0.z < v1.x)
					{
						ternary_77517 = (v0.z + 48.0f) - v1.x;
					}
					else
					{
						ternary_77517 = v0.z - v1.x;
					}
					ternary_77516 = ternary_77517;
				}
				Ent (t).set (&qfields::cnt, ternary_77516);
			}
			Ent (t).set (&qfields::dw_r0, G->time + v2.y);
			Ent (t).set (&qfields::think, game::Fn (fnum::dw_hell_tick));
			t3 = QF (QCPP_ADDRESS (t, fld::nextthink, 832878));
			QCPP_STOREP (QI (t3), QI (G->time + v2.y));
		}
		if (!QI (each))
		{
			return;
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	} while (p);
}

// dwell/dw_bosses.qc:994
void dw_bullethell_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_bullethell_use);
	[[maybe_unused]] float r_dmg;
	[[maybe_unused]] float r_flag;
	[[maybe_unused]] glm::vec3 v4;
	[[maybe_unused]] glm::vec3 v5;
	glm::vec3 v3;
	float s = self->style != 0.0f ? self->style : 1.0f + qbi::floor (qbi::random () * 6.98999977f);
	float i = 0.0f;
	while (frame.turn () && (i < qk::DW_HELL_N))
	{
		// dw_hell_row r = DW_HELL[i];
		float t0 = i * 11.0f;
		v3.x = F (g::DW_HELL_ + game::arrayIndex (t0, 308));
		v3.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 1.0f, 308));
		v3.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 2.0f, 308));
		v4.x = F (g::DW_HELL_ + game::arrayIndex (t0 + 3.0f, 308));
		v4.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 4.0f, 308));
		v4.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 5.0f, 308));
		v5.x = F (g::DW_HELL_ + game::arrayIndex (t0 + 6.0f, 308));
		v5.y = F (g::DW_HELL_ + game::arrayIndex (t0 + 7.0f, 308));
		v5.z = F (g::DW_HELL_ + game::arrayIndex (t0 + 8.0f, 308));
		float t1 = F (g::DW_HELL_ + game::arrayIndex (t0 + 9.0f, 308));
		float t2 = F (g::DW_HELL_ + game::arrayIndex (t0 + 10.0f, 308));
		glm::vec3 v0 = v3;
		r_dmg = t1;
		r_flag = t2;
		if (v0.x == s)
		{
			qc::DW_HellStart (self, i);
		}
		i = i + 1.0f;
	}
}

/*dw:QUAKED target_bullethell (.5 .5 .5) (-8 -8 -8) (8 8 8)
Dwell: used, a bullet-hell pattern out from it.
style: 0 random (1-7), 1 a line at each player, 2 two lines, 3 ring, 4 two spirals, 5 moving wheel, 6 rocket barrage, 7 pulse, 8 Dwell's program A
*/
// dwell/dw_bosses.qc:1009
void dw_target_bullethell (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_target_bullethell);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	// precache_model(DW_HELL_MDL);
	bi::precache_model (Str (G->DW_HELL_MDL_));
	bi::precache_model (qstr::progs_e2_hell_rocket_mdl);
	bi::precache_model (qstr::progs_e2_marker_mdl);
	self.set (&qfields::use, game::Fn (fnum::dw_bullethell_use));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
