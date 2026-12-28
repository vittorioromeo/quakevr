// vr_chainsaw.cpp -- the game code of QuakeC's vr_chainsaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_chainsaw.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "../vr/tunables/vr_tunables_drill.hpp"
#include "../vr/tunables/vr_tunables_gore.hpp"
#include "../vr/vr_drill.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
// The drill (drillgun, ROUND28 "drill"): the chainsaw's weapon id with QVR_WPNFLAG_USE_SECONDARY_AMMO (as the hell
// knight's sword is the knight's): its model progs/v_drill.mdl (Misc/quakevr/models_src/drill), the chainsaw's cord,
// fuel, engine and cut, its own sounds, damage, push and bind; the engine bores the world with it (Quake/vr/vr_drill.cpp)
// and sets QVR_WPNFLAG_DRILL_BORE (and _METAL) on its flags while the bit grinds a wall.
constexpr int drillFlag = 1; // QVR_WPNFLAG_USE_SECONDARY_AMMO on WID_CHAINSAW
constexpr int drillBoreFlag = 16384; // QVR_WPNFLAG_DRILL_BORE (bit 14: vr_drill.cpp wpnFlagDrillBore)

[[nodiscard]] bool drillHeld (game::Ent self, float xHand)
{
	const float w = xHand == 0.0f ? self->weapon2 : self->weapon;
	const float f = xHand == 0.0f ? self->weaponflags2 : self->weaponflags;
	return w == 14.0f && ((int)f & drillFlag) != 0;
}
// The drill's recorded set (drillsound, ROUND28 "drillsound"; Misc/quakevr/make_drill_recorded.py): the game plays its
// one-shots (start, bind, stop) and the loop of the bit in a body; the client (Quake/vr/vr_drillsound.cpp) plays the
// motor and the wall's layers, their rates following the bit.
namespace fld
{
constexpr int classname = 28;
constexpr int vr_saw_smoke_due = 2229;
constexpr int vr_saw_kick_next = 2231;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Chainsaw_Precache = 3321;
constexpr int VR_Saw_Loop = 3322;
constexpr int VR_Saw_SetLoop = 3323;
constexpr int VR_Saw_SoundsLive = 3324;
constexpr int VR_Saw_Silence = 3325;
constexpr int VR_Chainsaw_Silence = 3326;
constexpr int VR_Saw_Debug = 3327;
constexpr int VR_Saw_HandName = 3328;
constexpr int VR_Saw_PropRuns = 3329;
constexpr int VR_Saw_PropSettle = 3330;
constexpr int VR_Saw_PropStop = 3331;
constexpr int VR_Saw_PropTaken = 3332;
constexpr int VR_Saw_PropEngine = 3333;
constexpr int VR_Saw_PropThink = 3334;
constexpr int VR_DropOgreChainsaw = 3335;
constexpr int VR_Saw_HitFx = 3336;
constexpr int VR_Chainsaw_Cut = 3337;
constexpr int VR_Saw_ForcedFail = 3338;
constexpr int VR_Chainsaw_Frame = 3339;
constexpr int VR_Chainsaw_Impulse = 3340;
constexpr int VR_Chainsaw_StartAll = 3341;
constexpr int VR_Chainsaw_DropAll = 3342;
constexpr int VR_Chainsaw_TakeNearest = 3343;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chainsaw_bar_v_v_near_a {57702}; // "chainsaw: bar %v .. %v near a zombie lying at %v: %g\n"
constexpr game::StrImm chainsaw_bar_v_v_near_s {57701}; // "chainsaw: bar %v .. %v near %s at %v: %g\n"
constexpr game::StrImm chainsaw_let_go_g_kicks_on {57699}; // "chainsaw: let go: %g kicks on the ground walked it %g uni..."
constexpr game::StrImm chainsaw_let_go_its_engine_stopped {57700}; // "chainsaw: let go: its engine stopped, fuel %g\n"
constexpr game::StrImm chainsaw_let_go_running_runs_on {57691}; // "chainsaw: let go running: runs on %g s, fuel %g\n"
constexpr game::StrImm chainsaw_loops_played_again_a_new {57690}; // "chainsaw: loops played again (a new map or a loaded game)\n"
constexpr game::StrImm chainsaw_lying_running_kick_g_at {57698}; // "chainsaw: lying running: kick %g at %v, velocity %g\n"
constexpr game::StrImm chainsaw_none_lying_within_1000_units {57715}; // "chainsaw: none lying within 1000 units, or no empty hand\n"
constexpr game::StrImm chainsaw_s_hand_cuts_s_g {57704}; // "chainsaw: %s hand cuts %s: %g damage, health %g\n"
constexpr game::StrImm chainsaw_s_hand_fuel_g_running {57713}; // "chainsaw: %s hand: fuel %g, running %g, chain %g, cord %g\n"
constexpr game::StrImm chainsaw_s_hand_s_cord_pulled {57706}; // "chainsaw: %s hand's cord pulled: already running\n"
constexpr game::StrImm chainsaw_s_hand_s_cord_pulled_2 {57707}; // "chainsaw: %s hand's cord pulled: no fuel\n"
constexpr game::StrImm chainsaw_s_hand_s_cord_pulled_3 {57708}; // "chainsaw: %s hand's cord pulled: started, fuel %g\n"
constexpr game::StrImm chainsaw_s_hand_s_cord_pulled_4 {57709}; // "chainsaw: %s hand's cord pulled: it didn't catch\n"
constexpr game::StrImm chainsaw_s_hand_s_pull_g {57705}; // "chainsaw: %s hand's pull %g of the start (%g always fail)\n"
constexpr game::StrImm chainsaw_s_hand_s_stalled_out {57711}; // "chainsaw: %s hand's stalled: out of fuel\n"
constexpr game::StrImm chainsaw_s_hand_s_started_by {57710}; // "chainsaw: %s hand's started by itself (flatscreen), fuel ..."
constexpr game::StrImm chainsaw_s_hand_s_started_test {57714}; // "chainsaw: %s hand's started (test), fuel %g\n"
constexpr game::StrImm chainsaw_s_hand_s_trigger_empty {57712}; // "chainsaw: %s hand's trigger: empty click at %g\n"
constexpr game::StrImm chainsaw_taken_back_s_fuel_g {57692}; // "chainsaw: taken back %s, fuel %g\n"
constexpr game::StrImm chainsaw_taking_the_one_g_units {57716}; // "chainsaw: taking the one %g units away (fuel %g) into the..."
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_v_chainsaw_mdl {54129}; // "progs/v_chainsaw.mdl"
constexpr game::StrImm running {57693}; // "running"
constexpr game::StrImm stopped {57694}; // "stopped"
constexpr game::StrImm the_chainsaw_cut {57703}; // "the chainsaw cut"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_saw_cut_wav {57688}; // "vr/saw_cut.wav"
constexpr game::StrImm vr_saw_idle_wav {57686}; // "vr/saw_idle.wav"
constexpr game::StrImm vr_saw_pull_wav {57684}; // "vr/saw_pull.wav"
constexpr game::StrImm vr_saw_pull_weak_wav {57683}; // "vr/saw_pull_weak.wav"
constexpr game::StrImm vr_saw_run_wav {57687}; // "vr/saw_run.wav"
constexpr game::StrImm vr_saw_stall_wav {57689}; // "vr/saw_stall.wav"
constexpr game::StrImm vr_saw_start_wav {57685}; // "vr/saw_start.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_chainsaw.qc:77
void VR_Chainsaw_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Precache);
	bi::precache_model (qstr::progs_v_chainsaw_mdl);
	// the cord pulled, the engine turned over and not firing
	bi::precache_sound (qstr::vr_saw_pull_weak_wav);
	// a strong pull: its zip, the engine firing a moment and dying
	bi::precache_sound (qstr::vr_saw_pull_wav);
	// the cord pulled and the engine catching, then idling (its loop)
	bi::precache_sound (qstr::vr_saw_start_wav);
	// idling (a loop)
	bi::precache_sound (qstr::vr_saw_idle_wav);
	// the chain running (a loop)
	bi::precache_sound (qstr::vr_saw_run_wav);
	// and cutting (a loop)
	bi::precache_sound (qstr::vr_saw_cut_wav);
	// out of fuel
	bi::precache_sound (qstr::vr_saw_stall_wav);
	bi::precache_sound (qstr::misc_null_wav);
	bi::precache_model (Str::engine ("progs/v_drill.mdl"));
	// The recorded set's (drillsound): the game's one-shots and loops; the client precaches its own layers.
	constexpr const char* drillRecorded[] =
	    {"vr/drill/start.wav",
	     "vr/drill/stop.wav",
	     "vr/drill/bind.wav",
	     "vr/drill/flesh.wav",
	     "vr/drill/idle.wav",
	     "vr/drill/run.wav",
	     "vr/drill/flesh_motor.wav"};
	for (const char* s : drillRecorded)
	{
		bi::precache_sound (Str::engine (s));
	}
}

// vr_chainsaw.qc:91
float VR_Saw_Loop (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_Loop);
	float ternary;
	// float(float xHand) VR_Saw_Loop = { return xHand == cVR_OffHand ? self.vr_saw_loop2 : self.vr_saw_loop; };
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_saw_loop2;
		return ternary;
	}
	ternary = self->vr_saw_loop;
	return ternary;
}

// vr_chainsaw.qc:94
void VR_Saw_SetLoop (Ent self, float xHand, float xLoop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_SetLoop);
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_saw_loop2, xLoop);
		return;
	}
	self.set (&qfields::vr_saw_loop, xLoop);
}

// vr_chainsaw.qc:108
void VR_Saw_SoundsLive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_SoundsLive);
	if (!QI (G->vr_saw_sounds_live))
	{
		G->vr_saw_sounds_live = 1.0f;
		G->vr_saw_replay_at = G->time + 0.5f;
		return;
	}
	if ((!G->vr_saw_replay_at) || (G->time < G->vr_saw_replay_at))
	{
		return;
	}
	G->vr_saw_replay_at = 0.0f;
	qc::VR_Saw_Debug (qstr::chainsaw_loops_played_again_a_new);
	int e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && e)
	{
		Ent (e).set (&qfields::vr_saw_loop, qk::VR_SAW_LOOP_NONE);
		Ent (e).set (&qfields::vr_saw_loop2, qk::VR_SAW_LOOP_NONE);
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	// The armed humanoids' and the ones let go running: a loaded game has no sounds, and a map's own ogres start theirs as
	// it spawns, before anyone hears it.
	for (Ent m = bi::nextent (G->world); m; m = bi::nextent (m))
	{
		if (m->vr_ag_saw_snd != 0.0f)
		{
			m.set (&qfields::vr_ag_saw_snd, 0.0f);
		}
		if (m->vr_saw_prop_on != 0.0f)
		{
			qc::sound (m, 1.0f, qc::VR_Saw_MonsterSound (m->weaponflags, 1.0f), 1.0f, 1.0f);
		}
	}
}

// vr_chainsaw.qc:132
void VR_Saw_Silence (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_Silence);
	if (qc::VR_Saw_Loop (self, xHand) != qk::VR_SAW_LOOP_NONE)
	{
		qc::sound (self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::misc_null_wav,
		           1.0f,
		           qk::ATTN_NORM);
		qc::VR_Saw_SetLoop (self, xHand, qk::VR_SAW_LOOP_NONE);
	}
}

// vr_chainsaw.qc:142
void VR_Chainsaw_Silence (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Silence);
	qc::VR_Saw_SoundsLive ();
	qc::VR_Saw_Silence (self, qk::cVR_MainHand);
	qc::VR_Saw_Silence (self, qk::cVR_OffHand);
}

// vr_chainsaw.qc:149
void VR_Saw_Debug (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_Debug);
	if (qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) != 0.0f)
	{
		bi::dprint (xWhat);
	}
}

// vr_chainsaw.qc:156
Str VR_Saw_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_HandName);
	int ternary;
	// string(float xHand) VR_Saw_HandName = { return xHand == cVR_OffHand ? "off" : "main"; };
	if (xHand == qk::cVR_OffHand)
	{
		ternary = qstr::off.id ();
		return Str (ternary);
	}
	ternary = qstr::main.id ();
	return Str (ternary);
}

// vr_chainsaw.qc:175
void VR_Saw_PropRuns (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropRuns);
	xProp.set (&qfields::weaponflags, (float)((int)E (xProp)->weaponflags | (int)qk::QVR_WPNFLAG_SAW_RUNNING));
	xProp.set (&qfields::vr_saw_prop_on, G->time);
	// (its smoke and its kicks from now: VR_Saw_PropEngine)
	xProp.set (&qfields::vr_saw_smoke_last, 0.0f);
	xProp.set (&qfields::vr_saw_smoke_due, 0.0f);
	xProp.set (&qfields::vr_saw_kick_next, 0.0f);
	xProp.set (&qfields::vr_saw_kicks, 0.0f);
	// (a drill let go running idles with its own motor: drillsound)
	qc::sound (xProp,
	           qk::CHAN_WEAPON,
	           ((int)E (xProp)->weaponflags & drillFlag) != 0 // (a chainsaw's prop: the drill by its flag)
	               ? Str::engine ("vr/drill/idle.wav")
	               : qstr::vr_saw_idle_wav,
	           1.0f,
	           qk::ATTN_NORM);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run);
	qc::VR_Saw_Debug (Str (QI (
	    bi::sprintf (qstr::chainsaw_let_go_running_runs_on, F (OFS_RETURN), E (E (xProp)->weaponinst)->wi_clip).bits ())));
}

// vr_chainsaw.qc:189
void VR_Saw_PropSettle (Ent xProp, float xStop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropSettle);
	qc::WeaponInst_SetClip (E (xProp)->weaponinst,
	                        qbi::max_ (0.0f,
	                                   E (E (xProp)->weaponinst)->wi_clip -
	                                       ((G->time - E (xProp)->vr_saw_prop_on) *
	                                        qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use))));
	// (its last fuel burnt lying: spent)
	const bool wasSpent = xProp->vr_depleted != 0.0f;
	xProp.set (&qfields::vr_depleted, qc::VR_Weapon_Spent (E (xProp)->weapon, E (xProp)->weaponinst));
	if (!wasSpent && xProp->vr_depleted != 0.0f && !xProp->weaponinst.isWorld ())
	{
		// Its last fuel burnt lying: the one-use weapons' spent tell, where it lies (oneusecues).
		const bool drill = ((int)xProp->weaponflags & drillFlag) != 0;
		qc::VR_OneUse_Spent (xProp, G->world, xProp->weaponinst, game::Str::engine (drill ? "drill" : "chainsaw"), 0.0f, false);
	}
	if (xStop != 0.0f)
	{
		xProp.set (&qfields::vr_saw_prop_on, 0.0f);
		xProp.set (&qfields::weaponflags,
		           E (xProp)->weaponflags - (float)((int)E (xProp)->weaponflags & (int)qk::QVR_WPNFLAG_SAW_STATE));
	}
}

// vr_chainsaw.qc:202
void VR_Saw_PropStop (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropStop);
	if (E (xProp)->vr_saw_prop_on != 0.0f)
	{
		qc::VR_Saw_PropSettle (xProp, 1.0f);
		qc::sound (xProp, qk::CHAN_WEAPON, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
	}
}

// vr_chainsaw.qc:212
void VR_Saw_PropTaken (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropTaken);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	if (E (xProp)->vr_saw_prop_on != 0.0f)
	{
		float t0 = E (E (xProp)->weaponinst)->wi_clip <= 0.0f;
		if (!QI (t0))
		{
			t1 = E (xProp)->vr_saw_prop_on;
			t1 = t1 + qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run);
			t1 = G->time >= t1;
		}
		qc::VR_Saw_PropSettle (xProp, float (t0 || t1));
		if ((float)((int)E (xProp)->weaponflags & (int)qk::QVR_WPNFLAG_SAW_RUNNING) != 0.0f)
		{
			// (the hand runs it now)
			xProp.set (&qfields::vr_saw_prop_on, 0.0f);
		}
		qc::sound (xProp, qk::CHAN_WEAPON, qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
		int ternary = (float)((int)E (xProp)->weaponflags & (int)qk::QVR_WPNFLAG_SAW_RUNNING) != 0.0f
		                  ? qstr::running.id ()
		                  : qstr::stopped.id ();
		qc::VR_Saw_Debug (Str (
		    QI (bi::sprintf (qstr::chainsaw_taken_back_s_fuel_g, ternary, E (E (xProp)->weaponinst)->wi_clip).bits ())));
	}
}

// vr_chainsaw.qc:232
void VR_Saw_PropEngine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropEngine);
	float dt = self->vr_saw_smoke_last != 0.0f
	               ? qbi::min_ (qbi::max_ (0.0f, G->time - self->vr_saw_smoke_last), 0.100000001f)
	               : 0.0f;
	self.set (&qfields::vr_saw_smoke_last, G->time);
	QSETF (self,
	       fld::vr_saw_smoke_due,
	       225940,
	       self->vr_saw_smoke_due + (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_chainsaw_smoke)) * dt));
	if (self->vr_saw_smoke_due >= 1.0f)
	{
		float n = qbi::floor (self->vr_saw_smoke_due);
		QSETF (self, fld::vr_saw_smoke_due, 225950, self->vr_saw_smoke_due - n);
		glm::vec3 at = bi::modelpoint (self, self->angles, qk::VR_SAW_EXHAUST);
		// vector out = normalize(modelpoint(self, self.angles, VR_SAW_EXHAUST + VR_SAW_EXHAUST_OUT) - at);
		glm::vec3 out = qbi::normalize (bi::modelpoint (self, self->angles, glm::vec3 (25.0f, -10.0f, 2.4000001f)) - at);
		bi::particle2 (self->origin + at, out, qk::QVR_PARTICLE_PRESET_SAWSMOKE, n);
	}
	float kick = qbi::cvar_hget (G->cvarh_vr_chainsaw_shake_ground);
	if (kick <= 0.0f || G->time < self->vr_saw_kick_next)
	{
		return;
	}
	// self.vr_saw_kick_next = time + VR_SAW_KICK_TICK;
	QSETF (self, fld::vr_saw_kick_next, 225981, G->time + 0.0500000007f);
	bi::traceline (self->origin, self->origin - glm::vec3 (0.0f, 0.0f, 24.0f), 1.0f, self);
	if (G->trace_fraction == 1.0f || qbi::vlen (self->velocity) > 40.0f)
	{
		// (still in the air, or bouncing, rolling)
		return;
	}
	// (settled by then: what the kicks themselves walk it)
	if (self->vr_saw_kicks == 20.0f)
	{
		self.set (&qfields::vr_saw_kick_from, self->origin);
	}
	glm::vec3 spot = qk::VR_SAW_BLOCK;
	spot.x = spot.x + (qc::crandom () * 10.0f);
	spot.y = spot.y + (qc::crandom () * 8.0f);
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 1.0f);
	dir.x = qc::crandom () * 0.349999994f;
	dir.y = qc::crandom () * 0.349999994f;
	glm::vec3 v0 = self->origin;
	v0 = v0 + bi::modelpoint (self, self->angles, spot);
	glm::vec3 v1 = qbi::normalize (dir) * kick;
	if (bi::physicspush (self, v0, v1 * qc::VRMetersToUnits ()) != 0.0f)
	{
		self.set (&qfields::vr_saw_kicks, self->vr_saw_kicks + 1.0f);
	}
	if (!QI ((float)((int)self->vr_saw_kicks & (int)7.0f)))
	{
		qc::VR_Saw_Debug (Str (QI (
		    bi::sprintf (qstr::chainsaw_lying_running_kick_g_at, self->vr_saw_kicks, self->origin, qbi::vlen (self->velocity))
		        .bits ())));
	}
}

// vr_chainsaw.qc:279
void VR_Saw_PropThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropThink);
	if (!QI (self->vr_saw_prop_on))
	{
		return;
	}
	float t0 = E (self->weaponinst)->wi_clip;
	float t1 = G->time - self->vr_saw_prop_on;
	t1 = t1 * qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use);
	float left = t0 - t1;
	t0 = left > 0.0f;
	if (QI (t0))
	{
		t1 = self->vr_saw_prop_on;
		t1 = t1 + qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run);
		t1 = G->time < t1;
	}
	if (t0 && t1)
	{
		qc::VR_Saw_PropEngine (self);
		return;
	}
	if (self->vr_saw_kicks != 0.0f)
	{
		float t90 = qbi::vlen (self->origin - self->vr_saw_kick_from);
		qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_let_go_g_kicks_on, self->vr_saw_kicks, t90).bits ())));
	}
	self.set (&qfields::vr_saw_kicks, 0.0f);
	self.set (&qfields::vr_saw_smoke_last, 0.0f);
	self.set (&qfields::vr_saw_smoke_due, 0.0f);
	qc::VR_Saw_PropSettle (self, 1.0f);
	// (the engine dying: replaces the idle's loop)
	qc::sound (self,
	           qk::CHAN_WEAPON,
	           ((int)E (self)->weaponflags & drillFlag) != 0 ? Str::engine ("vr/drill/stop.wav") : qstr::vr_saw_stall_wav,
	           1.0f,
	           qk::ATTN_NORM);
	qc::VR_Saw_Debug (
	    Str (QI (bi::sprintf (qstr::chainsaw_let_go_its_engine_stopped, E (self->weaponinst)->wi_clip).bits ())));
}

// vr_chainsaw.qc:305
void VR_DropOgreChainsaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropOgreChainsaw);
	bi::makevectors (self->angles);
	glm::vec3 from = self->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	glm::vec3 at = ((self->origin - (G->v_forward * 12.0f)) - (G->v_right * 16.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
	bi::traceline (from, at, 1.0f, self);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float (G->trace_fraction < 1.0f));
	glm::vec3 vel = (((G->v_forward * -15.0f) - (G->v_right * 20.0f)) + (G->v_right * (qc::crandom () * 15.0f))) +
	                glm::vec3 (0.0f, 0.0f, 60.0f);
	// Enemy Weapons: Fuel When Dropped
	F (OFS_PARM0) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_fuel_min));
	F (OFS_PARM1) = qk::VR_CHAINSAW_TANK;
	QCPP_BUILTIN (226142, 2, 57); // min
	float least = F (OFS_RETURN);
	// WeaponInst_New(floor(least + random() * (VR_CHAINSAW_TANK - least))) /* its fuel ./,
	int t91 = qc::WeaponInst_New (qbi::floor (least + (qbi::random () * (qk::VR_CHAINSAW_TANK - least)))).ofs ();
	float t0 = QF (t91);
	// WeaponIdToThrowDamage(WID_CHAINSAW))); // (scenery at vr_enemy_held_drops 0)
	glm::vec3 v0 = qc::randomVec (40.0f);
	float t92 = qc::WeaponIdToThrowDamage (14.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t92;
	qc::VR_EnemyHeld_Scenery (Ent (QI (QCALLF (qc::CreateThrownWeapon, self, 14.0f, 0.0f, t0, at, self->angles, vel, v0))));
}

// vr_chainsaw.qc:327
void VR_Saw_HitFx (Ent e, float m, glm::vec3 at, float dmg, float bleed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_HitFx);
	if (bleed <= 0.0f)
	{
		return;
	}
	// (metal's row ignores it)
	glm::vec3 spray = (qc::crandom () * G->v_right) + G->v_up;
	// VR_ImpactFx(m, VR_HIT_SAW, e, at, spray, dmg * 2 * bleed);
	qc::VR_ImpactFx (m, 8.0f, e, at, spray, (dmg * 2.0f) * bleed);
}

// An armed humanoid's chainsaw's or drill's (`flags`) sound: its engine idling (1), revving (2), cutting (3), stopping (0).
// (Yours: the drill's motor is layers made on the client, vr_drillsound.cpp; a monster's, one loop: cutting, the motor
// bogged down with the bit's chew in it. The chew alone, flesh.wav, is a layer over your motor: from a monster it was
// a low rumble with the motor gone.)
Str VR_Saw_MonsterSound (float flags, float loop)
{
	QCPP_VM ();
	const bool drill = ((int)flags & drillFlag) != 0;
	if (loop == 3.0f)
	{
		return drill ? Str::engine ("vr/drill/flesh_motor.wav") : Str (qstr::vr_saw_cut_wav);
	}
	if (loop == 2.0f)
	{
		return drill ? Str::engine ("vr/drill/run.wav") : Str (qstr::vr_saw_run_wav);
	}
	if (loop == 1.0f)
	{
		return drill ? Str::engine ("vr/drill/idle.wav") : Str (qstr::vr_saw_idle_wav);
	}
	return drill ? Str::engine ("vr/drill/stop.wav") : Str (qstr::vr_saw_stall_wav);
}

// A corpse `e` the chain or the bit has just cut (`off`: a limb or the head came off it): held in it about
// vr_gore_saw_gib_time seconds, it is gibbed whole. A limb off starts the time again; so does half a second out of it.
static void wearCorpse (Ent e, bool off)
{
	QCPP_VM ();
	const float gibAfter = qvr::vr_gore_saw_gib_time.value;
	const bool lying = E (e)->vr_corpse == 2.0f || E (e)->vr_corpse_dying != 0.0f; // (not gibbed by this cut already)
	if (gibAfter <= 0.0f || !lying || !E (e)->takedamage || !qbi::cvar_hget (G->cvarh_vr_corpse_gib) ||
	    qc::VR_Corpse_NoGib (1.0f) != 0.0f)
	{
		return;
	}
	const float since = G->time - E (e)->vr_saw_worn_at;
	const float worn = off || since < 0.0f || since > 0.5f ? 0.0f : E (e)->vr_saw_worn + since;
	e.set (&qfields::vr_saw_worn_at, G->time);
	e.set (&qfields::vr_saw_worn, worn);
	if (worn >= gibAfter && qc::VR_Corpse_Parts (e) != 0.0f)
	{
		e.set (&qfields::vr_saw_worn, 0.0f);
		qc::VR_Corpse_Gib (e, G->self, G->self, 40.0f);
	}
}

// vr_chainsaw.qc:338
// `bite`: a one-handed saw's (VR_Chainsaw_Bite): what a player it meets takes, in place of the chain's own tick.
struct SawBite
{
	float damage; // 0: none any more in this stroke, the bar still in him
	bool landed; // a player bitten
};
// Where along a bar from `root` to `tip` it is in the box of player `e` (a trace begun inside it can miss it), or -1: out of
// it, or a wall between self and there.
static float barInBox (Ent e, glm::vec3 root, glm::vec3 tip)
{
	QCPP_VM ();
	const float along = qc::VR_SegmentBox (root, tip, E (e)->origin + E (e)->mins, E (e)->origin + E (e)->maxs);
	if (along < 0.0f)
	{
		return -1.0f;
	}
	bi::traceline (G->self->origin, root + (tip - root) * along, 1.0f, G->self);
	return G->trace_fraction < 1.0f ? -1.0f : along;
}
static float sawCut (float xHand, float& drillBind, SawBite* bite = nullptr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Cut);
	float t2, t3;
	glm::vec3 v6;
	glm::vec3 hand = (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	                 (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 tip = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	float from = qk::VR_BLADE_FROM_SAW;
	if (qc::VR_Melee_Line (G->self, xHand, qk::VR_MTHING_SAW) && (!G->vr_mline_free))
	{
		hand = G->vr_mline_grip;
		tip = G->vr_mline_far;
		from = qc::VR_Blade_From (qk::VR_MTHING_SAW, G->vr_mline_from.x);
	}
	// The drill's bit sweeps its widest step's radius (about 2.5 units) through a body; the chain its 1.
	const float cutRadius = drillHeld (game::self (), xHand) ? qvr::drill::bitRadius (qbi::vlen (tip - hand)) : 1.0f;
	glm::vec3 root = hand + ((tip - hand) * from);
	glm::vec3 mid = (root + tip) * 0.5f;
	int list = G->world.ofs ();
	RadiusList inRange (mid, (qbi::vlen (tip - root) * 0.5f) + qk::VR_HITMODEL_REACH);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		// if(e != self && e.takedamage)
		// (drillburn s1: another player is cut in every mode, as a gun's shot and a sword's blow meet him -- co-op and
		// splitscreen too; whether he is hurt is T_Damage's, the team rules there: teamSpared below. Never the holder.)
		if ((e != G->self.ofs ()) && E (e)->takedamage)
		{
			float along = bi::hitmodel_segment (Ent (e), root, tip, cutRadius, qk::HITCLASS_MELEE);
			if ((along == -2.0f) && E (e)->vr_gib)
			{
				along = -1.0f;
				if ((E (e)->solid == qk::SOLID_NOT_BUT_TOUCHABLE) && (E (e)->carry_player == G->world))
				{
					// along = VR_SegmentBox(root, tip, e.origin + e.mins - '1 1 1' * VR_SAW_BAR_HALF,
					v6 = (E (e)->origin + E (e)->mins) - glm::vec3 (3.0f, 3.0f, 3.0f);
					// e.origin + e.maxs + '1 1 1' * VR_SAW_BAR_HALF);
					along = qc::VR_SegmentBox (root, tip, v6, (E (e)->origin + E (e)->maxs) + glm::vec3 (3.0f, 3.0f, 3.0f));
				}
			}
			else
			{
				if ((along == -2.0f) && E (e)->vr_shootnade && (E (e)->vr_shot_radius > 0.0f))
				{
					glm::vec3 gmid = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
					glm::vec3 greach = glm::vec3 (1.0f, 1.0f, 1.0f) * (E (e)->vr_shot_radius + qk::VR_SAW_BAR_HALF);
					along = qc::VR_SegmentBox (root, tip, gmid - greach, gmid + greach);
				}
				else if (along == -2.0f)
				{
					bi::traceline (root, tip, 0.0f, G->self);
					along = G->trace_ent.ofs () == e ? G->trace_fraction : -1.0f;
					if (bite && along < 0.0f && ((int)E (e)->flags & (int)qk::FL_CLIENT))
					{
						along = barInBox (Ent (e), root, tip);
					}
				}
			}
			if (qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) >= 2.0f)
			{
				bi::dprint (
				    bi::sprintf (qstr::chainsaw_bar_v_v_near_s, root, tip, E (e)->classname.bits (), E (e)->origin, along));
			}
			if (along >= 0.0f)
			{
				Ent (e).set (&qfields::vr_saw_victim, Ent (list));
				Ent (e).set (&qfields::vr_saw_at, root + ((tip - root) * along));
				list = e;
			}
		}
		e = inRange.next ();
	}
	e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	while (frame.turn () && e)
	{
		t3 = E (e)->takedamage;
		t2 = ((E (e)->solid == qk::SOLID_NOT) && t3) && qc::VR_Zombie_SawDown (Ent (e));
		if (QI (t2))
		{
			t3 = qbi::vlen (E (e)->origin - mid);
			t3 = t3 < ((qbi::vlen (tip - root) * 0.5f) + qk::VR_HITMODEL_REACH);
		}
		if (t2 && t3)
		{
			float lying = bi::hitmodel_segment (Ent (e), root, tip, cutRadius, qk::HITCLASS_MELEE);
			if (lying == -2.0f)
			{
				// lying = VR_SegmentBox(root, tip, e.origin + e.mins - '1 1 1' * VR_SAW_BAR_HALF,
				v6 = (E (e)->origin + E (e)->mins) - glm::vec3 (3.0f, 3.0f, 3.0f);
				// e.origin + e.maxs + '1 1 1' * VR_SAW_BAR_HALF);
				lying = qc::VR_SegmentBox (root, tip, v6, (E (e)->origin + E (e)->maxs) + glm::vec3 (3.0f, 3.0f, 3.0f));
			}
			if (qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) >= 2.0f)
			{
				bi::dprint (bi::sprintf (qstr::chainsaw_bar_v_v_near_a, root, tip, E (e)->origin, lying));
			}
			if (lying >= 0.0f)
			{
				Ent (e).set (&qfields::vr_saw_victim, Ent (list));
				Ent (e).set (&qfields::vr_saw_at, root + ((tip - root) * lying));
				list = e;
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	if (list == G->world.ofs ())
	{
		return 0.0f;
	}
	const bool drillCutHand = drillHeld (game::self (), xHand);
	float dmg = (drillCutHand ? qvr::vr_drill_damage.value : qbi::cvar_hget (G->cvarh_vr_chainsaw_damage)) * qk::VR_SAW_TICK;
	glm::vec3 dir = qbi::normalize (tip - root);
	while (frame.turn () && (list != G->world.ofs ()))
	{
		e = list;
		list = E (e)->vr_saw_victim.ofs ();
		Ent (e).set (&qfields::vr_saw_victim, G->world);
		glm::vec3 at = E (e)->vr_saw_at;
		const bool bitten = bite && ((int)E (e)->flags & (int)qk::FL_CLIENT);
		if (bitten && bite->damage <= 0.0f)
		{
			continue;
		}
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, at, dir);
		qc::VR_DamageCredit_SetWeapon (G->self, WID_CHAINSAW);
		float alive = E (e)->health > 0.0f;
		// (before the damage: a gib may be gone after it)
		float m = qc::VR_MaterialOf (Ent (e));
		float hurt = dmg;
		if (E (e)->vr_gib != 0.0f)
		{
			hurt = qbi::max_ (dmg, E (e)->vr_gib_hp);
		}
		hurt = hurt * qc::VR_Melee_Positional (Ent (e), at, dir);
		if (bitten)
		{
			hurt = bite->damage; // (as id's ogre's: the same wherever it lands)
			bite->landed = true;
		}
		hurt = qc::VR_Zombie_SawHurt (Ent (e), hurt);
		const bool corpse = E (e)->vr_corpse == 2.0f || E (e)->vr_corpse_dying != 0.0f;
		const float limbsBefore = corpse ? bi::ragdolllimbs (Ent (e), 0.0f) : 0.0f;
		const float headlessBefore = E (e)->vr_headless;
		float decap = qc::VR_Decap_Saw (Ent (e), xHand, at);
		t2 = E (G->self)->vr_ag;
		t3 = t2 != 0.0f;
		if (QI (t3))
		{
			t3 = (float)((int)E (G->self)->flags & (int)qk::FL_MONSTER);
		}
		if (t2 && t3 && (float)((int)E (e)->flags & (int)qk::FL_CLIENT) && (decap != 2.0f))
		{
			hurt = qc::VR_Parry (Ent (e), G->self, G->self, hurt);
		}
		// (an armed humanoid's unbroken plate: sparks, blood only for what it lets through)
		float bleed = 1.0f;
		if (qc::VR_Material_Fleshy (m) && (decap != 2.0f))
		{
			bleed = qc::VR_AgArmor_HitFx (Ent (e), at, glm::vec3 (0.0f, 0.0f, 0.0f), hurt);
		}
		// A teammate the team rules spare (teamplay 1, capture the flag: T_Damage's own check, a gun's and a sword's
		// too) loses what T_Damage takes from him there (his armour) and nothing else: no blood, no fire, no cut's sound.
		const bool teamSpared = ((int)E (e)->flags & (int)qk::FL_CLIENT) && ((int)E (G->self)->flags & (int)qk::FL_CLIENT) &&
		                        qc::TeamHealthDam (Ent (e), G->self, G->self, hurt) == 0.0f;
		if (teamSpared)
		{
			bleed = 0.0f;
		}
		// (a grenade: the running chain always sets it off, VR_GrenShot_BlowSetsOff)
		G->vr_grenshot_saw = 1.0f;
		float cut = decap == 2.0f;
		if ((!cut) && (hurt > 0.0f))
		{
			// (parried, beheaded and pushed above, as the chain's own)
			G->vr_dmg_dealonly = 1.0f;
			cut = qc::T_Damage (Ent (e), G->self, G->self, hurt);
		}
		G->vr_grenshot_saw = 0.0f;
		if (decap == 1.0f)
		{
			qc::VR_Decap_After (Ent (e));
		}
		if (cut && alive && !teamSpared)
		{
			qc::VR_QuadSound (G->self, qstr::the_chainsaw_cut);
		}
		if ((hurt > 0.0f) && E (e)->takedamage && !teamSpared)
		{
			// an incandescent bar sets it on fire (vr_hotblade.qc)
			qc::VR_HotBlade_Struck (G->self, xHand, Ent (e), alive, at, dir);
		}
		if (corpse && bleed > 0.0f)
		{
			wearCorpse (Ent (e),
			            decap == 2.0f || E (e)->vr_headless != headlessBefore ||
			                bi::ragdolllimbs (Ent (e), 0.0f) != limbsBefore);
		}
		qc::VR_Hit_End ();
		// The drill's spinning bit shoves what it grinds along its axis (a monster, a corpse, a ragdoll's body), and a
		// tough one (max_health vr_drill_bind_health or more, alive) binds it a moment: the bit stalls in it (VR_Chainsaw_Frame).
		if (drillCutHand && E (e)->movetype != 0.0f && E (e)->movetype != 7.0f && !((int)E (e)->flags & (int)qk::FL_CLIENT))
		{
			const glm::vec3 shove = dir * (qvr::vr_drill_push.value * 0.100000001f);
			Ent (e).set (&qfields::velocity, E (e)->velocity + shove);
			if (alive && E (e)->health > 0.0f && E (e)->max_health >= qvr::vr_drill_bind_health.value)
			{
				drillBind = qvr::vr_drill_bind_time.value;
			}
		}
		qc::VR_Saw_HitFx (Ent (e), m, at, dmg, bleed);
		if (drillCutHand)
		{
			// (the drill's self-test's counts: vr_drill_test grind)
			qvr::drill::noteGrind (hurt, bleed > 0.0f && qc::VR_Material_Fleshy (m) != 0.0f, drillBind > 0.f);
		}
		t2 = qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) != 0.0f;
		if (!QI (t2))
			continue;
		int t90 = qc::VR_Saw_HandName (xHand).id ();
		bi::dprint (bi::sprintf (qstr::chainsaw_s_hand_cuts_s_g, QF (t90), E (e)->classname.bits (), hurt, E (e)->health));
	}
	return 1.0f;
}

float VR_Chainsaw_Cut (float xHand)
{
	float ignored = 0.f;
	return sawCut (xHand, ignored);
}

// self's saw, a player it meets taking `damage`, whatever part of him (0: nothing), others the chain's own tick: whether
// it met anything; `landed`: a player bitten.
bool VR_Chainsaw_Bite (float xHand, float damage, bool& landed)
{
	float ignored = 0.f;
	SawBite bite {damage, false};
	const bool met = sawCut (xHand, ignored, &bite) != 0.0f;
	landed = bite.landed;
	return met;
}

// vr_chainsaw.qc:500
float VR_Saw_ForcedFail (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_ForcedFail);
	float pulls = xHand == qk::cVR_OffHand ? self->vr_saw_pulls2 : self->vr_saw_pulls;
	float fails = xHand == qk::cVR_OffHand ? self->vr_saw_fails2 : self->vr_saw_fails;
	if (pulls <= 0.0f)
	{
		float lo = qbi::max_ (0.0f, qbi::floor (qbi::cvar_hget (G->cvarh_vr_chainsaw_fail_pulls_min)));
		float hi = qbi::max_ (lo, qbi::floor (qbi::cvar_hget (G->cvarh_vr_chainsaw_fail_pulls_max)));
		// Older configs allowed up to five forced misses.
		lo = qbi::min_ (lo, 2.0f);
		hi = qbi::min_ (qbi::max_ (lo, hi), 2.0f);
		fails = qbi::min_ (lo + qbi::floor (qbi::random () * ((hi - lo) + 1.0f)), hi);
	}
	pulls = pulls + 1.0f;
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_saw_pulls2, pulls);
		self.set (&qfields::vr_saw_fails2, fails);
	}
	else
	{
		self.set (&qfields::vr_saw_pulls, pulls);
		self.set (&qfields::vr_saw_fails, fails);
	}
	int t90 = qc::VR_Saw_HandName (xHand).id ();
	qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_pull_g, QF (t90), pulls, fails).bits ())));
	return pulls <= fails;
}

// vr_chainsaw.qc:526
void VR_Chainsaw_Frame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Frame);
	float cord = E (G->self)->sawcord;
	float heldBit = xHand == qk::cVR_OffHand ? qk::VR_SAWCORD_MAIN_HOLDS : qk::VR_SAWCORD_OFF_HOLDS;
	float pullBit = xHand == qk::cVR_OffHand ? qk::VR_SAWCORD_MAIN_PULLED : qk::VR_SAWCORD_OFF_PULLED;
	float pulled = (float)((int)cord & (int)pullBit) && !(float)((int)E (G->self)->vr_saw_cord_prev & (int)pullBit);
	float t0 = E (G->self)->vr_saw_cord_prev - (float)((int)E (G->self)->vr_saw_cord_prev & (int)pullBit);
	game::self ().set (&qfields::vr_saw_cord_prev, (float)((int)t0 | (int)(float)((int)cord & (int)pullBit)));
	qc::VR_Saw_SoundsLive ();
	if (((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) !=
	        WID_CHAINSAW ||
	    E (G->self)->health <= 0.0f)
	{
		// (it left the hand)
		qc::VR_Saw_Silence (game::self (), xHand);
		if (xHand == qk::cVR_OffHand)
		{
			game::self ().set (&qfields::vr_saw_pulls2, 0.0f);
			return;
		}
		game::self ().set (&qfields::vr_saw_pulls, 0.0f);
		return;
	}
	float loop = qc::VR_Saw_Loop (game::self (), xHand);
	float flags = (E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
	              (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand));
	const bool drill = ((int)flags & drillFlag) != 0; // (the chainsaw's id: the drill by its flag)
	const Str startSound = drill ? Str::engine ("vr/drill/start.wav") : qstr::vr_saw_start_wav;
	float fuel = qbi::max_ (0.0f, qc::VRGetWeaponClip (game::self (), xHand));
	float running = !(!(float)((int)flags & (int)qk::QVR_WPNFLAG_SAW_RUNNING));
	float chan = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	qc::VRSetWeaponFrame (game::self (), xHand, (float)((int)cord & (int)heldBit) != 0.0f ? qk::VR_SAW_PULLED_FRAME : 0.0f);
	if (pulled != 0.0f)
	{
		if (running != 0.0f)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_saw_pull_weak_wav,
			           0.600000024f,
			           qk::ATTN_NORM);
			int t90 = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled, QF (t90)).bits ())));
		}
		else if (fuel <= 0.0f)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_saw_pull_weak_wav,
			           1.0f,
			           qk::ATTN_NORM);
			int t91 = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled_2, QF (t91)).bits ())));
			qc::VR_OneUse_SpentIn (game::self (), xHand, true); // the one-use weapons' spent tell (oneusecues)
		}
		else
		{
			// ForcedFail counts valid, fuelled pulls per hand. The third always
			// catches, including when a custom failure range exceeds two.
			const bool forced = qc::VR_Saw_ForcedFail (game::self (), xHand) != 0.f;
			const float pulls = xHand == qk::cVR_OffHand ? E (G->self)->vr_saw_pulls2 : E (G->self)->vr_saw_pulls;
			if (pulls >= 3.f || (!forced && qbi::random () < qbi::cvar_hget (G->cvarh_vr_chainsaw_start_chance)))
			{
				running = 1.0f;
				if (xHand == qk::cVR_OffHand)
				{
					game::self ().set (&qfields::vr_saw_pulls2, 0.0f);
				}
				else
				{
					game::self ().set (&qfields::vr_saw_pulls, 0.0f);
				}
				qc::sound (G->self, chan, startSound, 1.0f, qk::ATTN_NORM);
				qc::VR_Saw_SetLoop (game::self (), xHand, qk::VR_SAW_LOOP_START);
				loop = qk::VR_SAW_LOOP_START;
				qc::VRGunHaptic (game::self (), xHand, 0.300000012f, 60.0f, 0.800000012f);
				int t92 = qc::VR_Saw_HandName (xHand).id ();
				qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled_3, QF (t92), fuel).bits ())));
			}
			else
			{
				qc::sound (G->self,
				           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
				           qstr::vr_saw_pull_wav,
				           1.0f,
				           qk::ATTN_NORM);
				qc::VRGunHaptic (game::self (), xHand, 0.150000006f, 40.0f, 0.400000006f);
				int t93 = qc::VR_Saw_HandName (xHand).id ();
				qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled_4, QF (t93)).bits ())));
			}
		}
	}
	if ((((!running) && (fuel > 0.0f)) && qc::VR_FlatPlay (G->self)) &&
	    bi::clientpref (G->self, G->cvarh_vr_flat_saw_autostart))
	{
		running = 1.0f;
		if (xHand == qk::cVR_OffHand)
		{
			game::self ().set (&qfields::vr_saw_pulls2, 0.0f);
		}
		else
		{
			game::self ().set (&qfields::vr_saw_pulls, 0.0f);
		}
		qc::sound (G->self, chan, startSound, 1.0f, qk::ATTN_NORM);
		qc::VR_Saw_SetLoop (game::self (), xHand, qk::VR_SAW_LOOP_START);
		loop = qk::VR_SAW_LOOP_START;
		int t94 = qc::VR_Saw_HandName (xHand).id ();
		qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_started_by, QF (t94), fuel).bits ())));
	}
	float chain = 0.0f;
	float cutting = 0.0f;
	if (running != 0.0f)
	{
		chain = (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + (E (G->self)->button3 * (xHand == qk::cVR_OffHand)) &&
		        !((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
		            (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) != 0.0f) *
		          (!(!(float)((int)((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                            (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
		                      2))));
		fuel = fuel - (G->frametime * (qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use) +
		                               (chain * qbi::cvar_hget (G->cvarh_vr_chainsaw_fuel_use))));
		if (fuel <= 0.0f)
		{
			fuel = 0.0f;
			running = 0.0f;
			chain = 0.0f;
			qc::sound (G->self, chan, drill ? Str::engine ("vr/drill/stop.wav") : qstr::vr_saw_stall_wav, 1.0f, qk::ATTN_NORM);
			qc::VR_Saw_SetLoop (game::self (), xHand, qk::VR_SAW_LOOP_NONE);
			loop = qk::VR_SAW_LOOP_NONE;
			qc::VRGunHaptic (game::self (), xHand, 0.200000003f, 30.0f, 0.5f);
			if (xHand == qk::cVR_OffHand)
			{
				game::self ().set (&qfields::vr_saw_click_next2, G->time + 0.5f);
			}
			else
			{
				game::self ().set (&qfields::vr_saw_click_next, G->time + 0.5f);
			}
			int t95 = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_stalled_out, QF (t95)).bits ())));
			qc::VR_OneUse_SpentIn (game::self (), xHand, false); // the one-use weapons' spent tell (oneusecues)
		}
	}
	if (running != 0.0f)
	{
		float next = xHand == qk::cVR_OffHand ? E (G->self)->vr_saw_cut_next2 : E (G->self)->vr_saw_cut_next;
		float last = xHand == qk::cVR_OffHand ? E (G->self)->vr_saw_cut_last2 : E (G->self)->vr_saw_cut_last;
		if (chain && (G->time >= next))
		{
			float drillBind = 0.f;
			float t25 = sawCut (xHand, drillBind) != 0.0f;
			if (QI (t25))
			{
				last = G->time;
			}
			next = qbi::max_ (next + qk::VR_SAW_TICK, G->time);
			// The drill bound in a tough foe: its bit stalls there a moment (no damage), a jolt, the motor straining.
			if (drill && QI (t25) && drillBind > 0.f)
			{
				next = G->time + drillBind;
				qc::sound (G->self,
				           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
				           Str::engine ("vr/drill/bind.wav"),
				           1.0f,
				           1.0f);
				qc::VRGunHaptic (game::self (), xHand, drillBind, 30.0f, 1.0f);
			}
		}
		else if (!QI (chain))
		{
			next = G->time;
		}
		if (xHand == qk::cVR_OffHand)
		{
			game::self ().set (&qfields::vr_saw_cut_next2, next);
			game::self ().set (&qfields::vr_saw_cut_last2, last);
		}
		else
		{
			game::self ().set (&qfields::vr_saw_cut_next, next);
			game::self ().set (&qfields::vr_saw_cut_last, last);
		}
		if (chain && (G->time < (last + 0.200000003f)))
		{
			cutting = 1.0f;
		}
		// The drill's bit grinding a wall (the engine's bore: vr_drill.cpp) cuts as a foe does: its loop, its buzz.
		const bool boring = drill && chain && ((int)flags & drillBoreFlag) != 0;
		if (boring)
		{
			cutting = 1.0f;
		}
		float want = cutting != 0.0f ? qk::VR_SAW_LOOP_CUT : (chain != 0.0f ? qk::VR_SAW_LOOP_RUN : qk::VR_SAW_LOOP_IDLE);
		float playing = loop == qk::VR_SAW_LOOP_START ? qk::VR_SAW_LOOP_IDLE : loop;
		if (want != playing)
		{
			if (want == qk::VR_SAW_LOOP_CUT)
			{
				// (the drill's recorded set: a body's loop here; a wall's the client's, this channel silent)
				const Str cutSound = !drill   ? qstr::vr_saw_cut_wav
				                     : boring ? qstr::misc_null_wav
				                              : Str::engine ("vr/drill/flesh.wav");
				qc::sound (G->self, chan, cutSound, 1.0f, qk::ATTN_NORM);
			}
			else if (want == qk::VR_SAW_LOOP_RUN)
			{
				// (the drill's recorded set: the motor is the client's, this channel silent)
				qc::sound (G->self, chan, !drill ? qstr::vr_saw_run_wav : qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, chan, !drill ? qstr::vr_saw_idle_wav : qstr::misc_null_wav, 1.0f, qk::ATTN_NORM);
			}
			qc::VR_Saw_SetLoop (game::self (), xHand, want);
		}
		float buzz = xHand == qk::cVR_OffHand ? E (G->self)->vr_saw_buzz_next2 : E (G->self)->vr_saw_buzz_next;
		if (G->time >= buzz)
		{
			float ternary_77525 = cutting != 0.0f ? 90.0f : (chain != 0.0f ? 70.0f : 45.0f);
			qc::VRGunHaptic (game::self (),
			                 xHand,
			                 0.119999997f,
			                 ternary_77525,
			                 cutting != 0.0f ? 0.800000012f : (chain != 0.0f ? 0.400000006f : 0.150000006f));
			if (xHand == qk::cVR_OffHand)
			{
				game::self ().set (&qfields::vr_saw_buzz_next2, G->time + 0.100000001f);
			}
			else
			{
				game::self ().set (&qfields::vr_saw_buzz_next, G->time + 0.100000001f);
			}
		}
	}
	else if (loop != qk::VR_SAW_LOOP_NONE)
	{
		// (stopped some other way: its loop would play on)
		qc::VR_Saw_Silence (game::self (), xHand);
	}
	if ((((!running) && (fuel <= 0.0f)) &&
	     (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + (E (G->self)->button3 * (xHand == qk::cVR_OffHand))) &&
	    !((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) != 0.0f) *
	      (!(!(float)((int)((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                        (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	                  2)))))
	{
		float click = xHand == qk::cVR_OffHand ? E (G->self)->vr_saw_click_next2 : E (G->self)->vr_saw_click_next;
		if (G->time >= click)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           qk::ATTN_NORM);
			if (xHand == qk::cVR_OffHand)
			{
				game::self ().set (&qfields::vr_saw_click_next2, G->time + 0.5f);
			}
			else
			{
				game::self ().set (&qfields::vr_saw_click_next, G->time + 0.5f);
			}
			int t96 = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_trigger_empty, QF (t96), G->time).bits ())));
			qc::VR_OneUse_SpentIn (game::self (), xHand, true); // the one-use weapons' spent tell (oneusecues)
		}
	}
	flags = flags - (float)((int)flags & (int)qk::QVR_WPNFLAG_SAW_STATE);
	if (running != 0.0f)
	{
		flags = (float)((int)flags | (int)qk::QVR_WPNFLAG_SAW_RUNNING);
	}
	if (chain != 0.0f)
	{
		flags = (float)((int)flags | (int)qk::QVR_WPNFLAG_SAW_CHAIN);
	}
	qc::VRSetWeaponFlags (game::self (), xHand, flags);
	qc::VRSetWeaponClip (game::self (), xHand, fuel);
	qc::VRSetAmmoCounter (game::self (), xHand, qbi::ceil (fuel));
}

// vr_chainsaw.qc:724
void VR_Chainsaw_Impulse (Ent self, float xEmpty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Impulse);
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		if (((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))) != WID_CHAINSAW)
		{
		}
		else
		{
			if (xEmpty != 0.0f)
			{
				qc::VRSetWeaponClip (self, hand, 5.0f);
			}
			float flags = (self->weaponflags * (hand != qk::cVR_OffHand)) +
			              (self->weaponflags2 * (hand == qk::cVR_OffHand));
			float t8 = qc::VR_Saw_HandName (hand).bits ();
			float t90 = qc::VRGetWeaponClip (self, hand);
			bi::bprint (bi::sprintf (qstr::chainsaw_s_hand_fuel_g_running,
			                         t8,
			                         t90,
			                         float (!(!(float)((int)flags & (int)qk::QVR_WPNFLAG_SAW_RUNNING))),
			                         float (!(!(float)((int)flags & (int)qk::QVR_WPNFLAG_SAW_CHAIN))),
			                         self->sawcord));
		}
		h = h + 1.0f;
	}
}

// vr_chainsaw.qc:744
void VR_Chainsaw_StartAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_StartAll);
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		float t5 = self->weapon2 * (hand == qk::cVR_OffHand);
		if ((((self->weapon * (hand != qk::cVR_OffHand)) + t5) != WID_CHAINSAW) ||
		    (qc::VRGetWeaponClip (self, hand) <= 0.0f))
		{
		}
		else
		{
			float flags = (self->weaponflags * (hand != qk::cVR_OffHand)) +
			              (self->weaponflags2 * (hand == qk::cVR_OffHand));
			if (!QI ((float)((int)flags & (int)qk::QVR_WPNFLAG_SAW_RUNNING)))
			{
				qc::VRSetWeaponFlags (self, hand, (float)((int)flags | (int)qk::QVR_WPNFLAG_SAW_RUNNING));
				qc::sound (self,
				           (hand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (hand == qk::cVR_OffHand)),
				           ((int)flags & drillFlag) != 0 ? Str::engine ("vr/drill/start.wav") : qstr::vr_saw_start_wav,
				           1.0f,
				           qk::ATTN_NORM);
				qc::VR_Saw_SetLoop (self, hand, qk::VR_SAW_LOOP_START);
			}
			float t10 = qc::VR_Saw_HandName (hand).bits ();
			bi::bprint (bi::sprintf (qstr::chainsaw_s_hand_s_started_test, t10, qc::VRGetWeaponClip (self, hand)));
		}
		h = h + 1.0f;
	}
}

// vr_chainsaw.qc:766
void VR_Chainsaw_DropAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_DropAll);
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		if (((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))) == WID_CHAINSAW)
		{
			float t12 = (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      self,
			                      hand,
			                      t12,
			                      (self->weaponflags * (hand != qk::cVR_OffHand)) +
			                          (self->weaponflags2 * (hand == qk::cVR_OffHand)));
			// (the hand's loop: the prop plays its own)
			qc::VR_Saw_Silence (self, hand);
		}
		h = h + 1.0f;
	}
}

// vr_chainsaw.qc:781
void VR_Chainsaw_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_TakeNearest);
	float t1 = F (82722); // (read before written on a path: the VM's slot)
	float t0;
	int best = G->world.ofs ();
	float bestDist = 1000.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->weapon == WID_CHAINSAW;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	float hand = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f
	                 ? qk::cVR_MainHand
	                 : (qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f ? 0.0f : -1.0f);
	if (((best == G->world.ofs ()) || (hand < 0.0f)) || !(E (best)->handtouch))
	{
		bi::bprint (qstr::chainsaw_none_lying_within_1000_units);
		return;
	}
	t0 = E (best)->weaponinst.bits ();
	int t90 = qc::VR_Saw_HandName (hand).id ();
	bi::bprint (bi::sprintf (qstr::chainsaw_taking_the_one_g_units, bestDist, E (QI (t0))->wi_clip, QF (t90)));
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	game::self ().set (&qfields::touchinghand, hand);
	Ent (best).set (&qfields::handtouch_hand, hand);
	Ent (best).set (&qfields::handtouch_ent, G->self);
	G->other = G->self;
	G->self = Ent (best);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (best)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
