// vr_chainsaw.cpp -- the game code of QuakeC's vr_chainsaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
#include "../vr/cvars/vr_cvars_misc_d.hpp"
#include "../vr/tunables/vr_tunables_drill.hpp"
#include "../vr/tunables/vr_tunables_gore.hpp"
#include "../vr/vr_drill.hpp"

namespace
{
namespace g
{
} // namespace g
// The drill (drillgun, ROUND28 "drill"): the chainsaw's weapon id with QVR_WPNFLAG_USE_SECONDARY_AMMO (as the hell
// knight's sword is the knight's): its model progs/v_drill.mdl (Misc/quakevr/models_src/drill), the chainsaw's cord,
// fuel, engine and cut, its own sounds, damage, push and bind; the engine bores the world with it (Quake/vr/vr_drill.cpp)
// and sets QVR_WPNFLAG_DRILL_BORE (and _METAL) on its flags while the bit grinds a wall.
constexpr int drillFlag = 1; // QVR_WPNFLAG_USE_SECONDARY_AMMO on WID_CHAINSAW
constexpr int drillBoreFlag = 16384; // QVR_WPNFLAG_DRILL_BORE (bit 14: vr_drill.cpp wpnFlagDrillBore)
constexpr int drillMetalFlag = 32768; // QVR_WPNFLAG_DRILL_METAL (bit 15: the wall it grinds is metal)

[[nodiscard]] bool drillHeld (game::Ent self, float xHand)
{
	const float w = xHand == 0.0f ? self->weapon2 : self->weapon;
	const float f = xHand == 0.0f ? self->weaponflags2 : self->weaponflags;
	return w == 14.0f && ((int)f & drillFlag) != 0;
}
// The drill's recorded set (drillsound, ROUND28 "drillsound"; Misc/quakevr/make_drill_recorded.py): the game plays its
// one-shots (start, bind, stop) and the loop of the bit in a body; the client (Quake/vr/vr_drillsound.cpp) plays the
// motor and the wall's layers, their rates following the bit. vr_drill_sound_old 1: the synthesised set
// (make_drill_sounds.py), every loop played here as before (an A/B).
[[nodiscard]] bool drillOldSounds ()
{
	return qvr::vr_drill_sound_old.value != 0.f;
}
// The drill's sound of the recorded set (`fresh`, under vr/drill/), or of the old one (string literals: the engine
// keeps the pointer).
[[nodiscard]] game::Str drillSound (const char* fresh, const char* old)
{
	return game::Str::engine (drillOldSounds () ? old : fresh);
}
namespace fld
{
constexpr int classname = 28;
constexpr int vr_saw_smoke_due = 2229;
constexpr int vr_saw_kick_next = 2231;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// precache_model("progs/v_chainsaw.mdl");
	bi::precache_model (qstr::progs_v_chainsaw_mdl);
	// precache_sound("vr/saw_pull_weak.wav"); // the cord pulled, the engine turned over and not firing
	bi::precache_sound (qstr::vr_saw_pull_weak_wav);
	// precache_sound("vr/saw_pull.wav");      // a strong pull: its zip, the engine firing a moment and dying
	bi::precache_sound (qstr::vr_saw_pull_wav);
	// precache_sound("vr/saw_start.wav");     // the cord pulled and the engine catching, then idling (its loop)
	bi::precache_sound (qstr::vr_saw_start_wav);
	// precache_sound("vr/saw_idle.wav");      // idling (a loop)
	bi::precache_sound (qstr::vr_saw_idle_wav);
	// precache_sound("vr/saw_run.wav");       // the chain running (a loop)
	bi::precache_sound (qstr::vr_saw_run_wav);
	// precache_sound("vr/saw_cut.wav");       // and cutting (a loop)
	bi::precache_sound (qstr::vr_saw_cut_wav);
	// precache_sound("vr/saw_stall.wav"); // out of fuel
	bi::precache_sound (qstr::vr_saw_stall_wav);
	// precache_sound("misc/null.wav");
	bi::precache_sound (qstr::misc_null_wav);
	// The drill's (Misc/quakevr/make_drill_sounds.py): after the chainsaw's, so their indices stay.
	bi::precache_model (Str::engine ("progs/v_drill.mdl"));
	constexpr const char* drillSounds[] =
	    {"vr/drill_start.wav",
	     "vr/drill_idle.wav",
	     "vr/drill_run.wav",
	     "vr/drill_grind.wav",
	     "vr/drill_bore.wav",
	     "vr/drill_bore_metal.wav",
	     "vr/drill_bind.wav"};
	for (const char* s : drillSounds)
	{
		bi::precache_sound (Str::engine (s));
	}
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
	// };
}

// vr_chainsaw.qc:91
float VR_Saw_Loop (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_Loop);
	float ternary;
	// float(float xHand) VR_Saw_Loop = { return xHand == cVR_OffHand ? self.vr_saw_loop2 : self.vr_saw_loop; };
	if (xHand == G->cVR_OffHand)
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
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_saw_loop2 = xLoop;
		self.set (&qfields::vr_saw_loop2, xLoop);
		// };
		return;
	}
	// self.vr_saw_loop = xLoop;
	self.set (&qfields::vr_saw_loop, xLoop);
	// };
}

// vr_chainsaw.qc:108
void VR_Saw_SoundsLive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_SoundsLive);
	int e;
	// if(!vr_saw_sounds_live)
	if (!QI (G->vr_saw_sounds_live))
	{
		// vr_saw_sounds_live = TRUE;
		G->vr_saw_sounds_live = G->TRUE_;
		// vr_saw_replay_at = time + 0.5;
		G->vr_saw_replay_at = G->time + 0.5f;
		// return;
		return;
	}
	// if(!vr_saw_replay_at || time < vr_saw_replay_at)
	if ((!G->vr_saw_replay_at) || (G->time < G->vr_saw_replay_at))
	{
		// return;
		return;
	}
	// vr_saw_replay_at = 0;
	G->vr_saw_replay_at = 0.0f;
	// VR_Saw_Debug("chainsaw: loops played again (a new map or a loaded game)\n");
	qc::VR_Saw_Debug (qstr::chainsaw_loops_played_again_a_new);
	// entity e = VR_Player();
	e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// e.vr_saw_loop = VR_SAW_LOOP_NONE;
		Ent (e).set (&qfields::vr_saw_loop, 0.0f);
		// e.vr_saw_loop2 = VR_SAW_LOOP_NONE;
		Ent (e).set (&qfields::vr_saw_loop2, 0.0f);
		// e = VR_NextPlayer(e);
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// vr_chainsaw.qc:132
void VR_Saw_Silence (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_Silence);
	// if(VR_Saw_Loop(xHand) != VR_SAW_LOOP_NONE)
	F (OFS_RETURN) = qc::VR_Saw_Loop (self, xHand);
	if (F (OFS_RETURN) != G->cVR_OffHand)
	{
		// sound(self, VRGetGunChannel(xHand), "misc/null.wav", 1, ATTN_NORM);
		qc::sound (self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::misc_null_wav,
		           1.0f,
		           G->TRUE_);
		// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_NONE);
		qc::VR_Saw_SetLoop (self, xHand, G->cVR_OffHand);
	}
	// };
}

// vr_chainsaw.qc:142
void VR_Chainsaw_Silence (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Silence);
	// VR_Saw_SoundsLive();
	qc::VR_Saw_SoundsLive ();
	// VR_Saw_Silence(cVR_MainHand);
	qc::VR_Saw_Silence (self, G->TRUE_);
	// VR_Saw_Silence(cVR_OffHand);
	qc::VR_Saw_Silence (self, G->cVR_OffHand);
	// };
}

// vr_chainsaw.qc:149
void VR_Saw_Debug (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_Debug);
	bool t0;
	// if(cvar_hget(cvarh_vr_debug_chainsaw))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) != 0.0f;
	if (t0)
	{
		// dprint(xWhat);
		bi::dprint (xWhat);
	}
	// };
}

// vr_chainsaw.qc:156
Str VR_Saw_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_HandName);
	int ternary;
	// string(float xHand) VR_Saw_HandName = { return xHand == cVR_OffHand ? "off" : "main"; };
	if (xHand == G->cVR_OffHand)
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
	// xProp.weaponflags = xProp.weaponflags | QVR_WPNFLAG_SAW_RUNNING;
	xProp.set (&qfields::weaponflags, (float)((int)E (xProp)->weaponflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// xProp.vr_saw_prop_on = time;
	xProp.set (&qfields::vr_saw_prop_on, G->time);
	// xProp.vr_saw_smoke_last = 0; // (its smoke and its kicks from now: VR_Saw_PropEngine)
	xProp.set (&qfields::vr_saw_smoke_last, 0.0f);
	// xProp.vr_saw_smoke_due = 0;
	xProp.set (&qfields::vr_saw_smoke_due, 0.0f);
	// xProp.vr_saw_kick_next = 0;
	xProp.set (&qfields::vr_saw_kick_next, 0.0f);
	// xProp.vr_saw_kicks = 0;
	xProp.set (&qfields::vr_saw_kicks, 0.0f);
	// sound(xProp, CHAN_WEAPON, "vr/saw_idle.wav", 1, ATTN_NORM);
	// (a drill let go running idles with its own motor: drillsound)
	qc::sound (xProp,
	           G->TRUE_,
	           ((int)E (xProp)->weaponflags & drillFlag) != 0 // (a chainsaw's prop: the drill by its flag)
	               ? drillSound ("vr/drill/idle.wav", "vr/drill_idle.wav")
	               : qstr::vr_saw_idle_wav,
	           1.0f,
	           G->TRUE_);
	// VR_Saw_Debug(sprintf("chainsaw: let go running: runs on %g s, fuel %g\n", cvar_hget(cvarh_vr_chainsaw_drop_run),
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run);
	// xProp.weaponinst.wi_clip));
	qc::VR_Saw_Debug (Str (QI (
	    bi::sprintf (qstr::chainsaw_let_go_running_runs_on, F (OFS_RETURN), E (E (xProp)->weaponinst)->wi_clip).bits ())));
	// };
}

// vr_chainsaw.qc:189
void VR_Saw_PropSettle (Ent xProp, float xStop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropSettle);
	float t1;
	int t0;
	// max(0, xProp.weaponinst.wi_clip - (time - xProp.vr_saw_prop_on) * cvar_hget(cvarh_vr_chainsaw_idle_fuel_use)));
	t0 = QI (E (E (xProp)->weaponinst)->wi_clip);
	t1 = G->time - E (xProp)->vr_saw_prop_on;
	t1 = t1 * qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use);
	qc::WeaponInst_SetClip (E (xProp)->weaponinst, qbi::max_ (0.0f, QF (t0) - t1));
	// xProp.vr_depleted = VR_Weapon_Spent(xProp.weapon, xProp.weaponinst); // (its last fuel burnt lying: spent)
	const bool wasSpent = xProp->vr_depleted != 0.0f;
	xProp.set (&qfields::vr_depleted, qc::VR_Weapon_Spent (E (xProp)->weapon, E (xProp)->weaponinst));
	if (!wasSpent && xProp->vr_depleted != 0.0f && !xProp->weaponinst.isWorld ())
	{
		// Its last fuel burnt lying: the one-use weapons' spent tell, where it lies (oneusecues).
		const bool drill = ((int)xProp->weaponflags & drillFlag) != 0;
		qc::VR_OneUse_Spent (xProp, G->world, xProp->weaponinst, game::Str::engine (drill ? "drill" : "chainsaw"), 0.0f, false);
	}
	// if(xStop)
	if (xStop != 0.0f)
	{
		// xProp.vr_saw_prop_on = 0;
		xProp.set (&qfields::vr_saw_prop_on, 0.0f);
		// xProp.weaponflags = xProp.weaponflags - (xProp.weaponflags & QVR_WPNFLAG_SAW_STATE);
		t0 = QI (E (xProp)->weaponflags - (float)((int)E (xProp)->weaponflags & (int)G->IID_EMPATHY_SHIELDS_));
		xProp.set (&qfields::weaponflags, QF (t0));
	}
	// };
}

// vr_chainsaw.qc:202
void VR_Saw_PropStop (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropStop);
	// if(xProp.vr_saw_prop_on)
	if (E (xProp)->vr_saw_prop_on != 0.0f)
	{
		// VR_Saw_PropSettle(xProp, TRUE);
		qc::VR_Saw_PropSettle (xProp, G->TRUE_);
		// sound(xProp, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM);
		qc::sound (xProp, G->TRUE_, qstr::misc_null_wav, 1.0f, G->TRUE_);
	}
	// };
}

// vr_chainsaw.qc:212
void VR_Saw_PropTaken (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropTaken);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float t0;
	int ternary;
	// if(xProp.vr_saw_prop_on)
	if (E (xProp)->vr_saw_prop_on != 0.0f)
	{
		// VR_Saw_PropSettle(xProp, xProp.weaponinst.wi_clip <= 0 || time >= xProp.vr_saw_prop_on + cvar_hget(cvarh_vr_chainsaw_drop_run));
		t0 = E (E (xProp)->weaponinst)->wi_clip <= 0.0f;
		if (!QI (t0))
		{
			t1 = E (xProp)->vr_saw_prop_on;
			t1 = t1 + qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run);
			t1 = G->time >= t1;
		}
		qc::VR_Saw_PropSettle (xProp, float (t0 || t1));
		// if(xProp.weaponflags & QVR_WPNFLAG_SAW_RUNNING)
		if ((float)((int)E (xProp)->weaponflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// xProp.vr_saw_prop_on = 0; // (the hand runs it now)
			xProp.set (&qfields::vr_saw_prop_on, 0.0f);
		}
		// sound(xProp, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM);
		qc::sound (xProp, G->TRUE_, qstr::misc_null_wav, 1.0f, G->TRUE_);
		// (xProp.weaponflags & QVR_WPNFLAG_SAW_RUNNING) ? "running" : "stopped", xProp.weaponinst.wi_clip));
		if ((float)((int)E (xProp)->weaponflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			ternary = qstr::running.id ();
		}
		else
		{
			ternary = qstr::stopped.id ();
		}
		qc::VR_Saw_Debug (Str (
		    QI (bi::sprintf (qstr::chainsaw_taken_back_s_fuel_g, ternary, E (E (xProp)->weaponinst)->wi_clip).bits ())));
	}
	// };
}

// vr_chainsaw.qc:232
void VR_Saw_PropEngine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropEngine);
	float dt, ternary, n, kick, t0, t5;
	glm::vec3 at, out, spot, dir, v0, v1;
	// float dt = self.vr_saw_smoke_last ? min(max(0, time - self.vr_saw_smoke_last), 0.1) : 0;
	if (self->vr_saw_smoke_last != 0.0f)
	{
		t0 = qbi::min_ (qbi::max_ (0.0f, G->time - self->vr_saw_smoke_last), 0.100000001f);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	dt = ternary;
	// self.vr_saw_smoke_last = time;
	self.set (&qfields::vr_saw_smoke_last, G->time);
	// self.vr_saw_smoke_due = self.vr_saw_smoke_due + max(0, cvar_hget(cvarh_vr_chainsaw_smoke)) * dt;
	t0 = self->vr_saw_smoke_due;
	t5 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_chainsaw_smoke)) * dt;
	t0 = t0 + t5;
	t5 = QF (QCPP_ADDRESS (self, fld::vr_saw_smoke_due, 225940));
	QCPP_STOREP (QI (t5), QI (t0));
	// if(self.vr_saw_smoke_due >= 1)
	if (self->vr_saw_smoke_due >= 1.0f)
	{
		// float n = floor(self.vr_saw_smoke_due);
		n = qbi::floor (self->vr_saw_smoke_due);
		// self.vr_saw_smoke_due = self.vr_saw_smoke_due - n;
		t5 = QF (QCPP_ADDRESS (self, fld::vr_saw_smoke_due, 225950));
		QCPP_STOREP (QI (t5), QI (self->vr_saw_smoke_due - n));
		// vector at = modelpoint(self, self.angles, VR_SAW_EXHAUST);
		at = bi::modelpoint (self, self->angles, G->VR_SAW_EXHAUST_);
		// vector out = normalize(modelpoint(self, self.angles, VR_SAW_EXHAUST + VR_SAW_EXHAUST_OUT) - at);
		out = qbi::normalize (bi::modelpoint (self, self->angles, glm::vec3 (25.0f, -10.0f, 2.4000001f)) - at);
		// particle2(self.origin + at, out, QVR_PARTICLE_PRESET_SAWSMOKE, n);
		bi::particle2 (self->origin + at, out, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, n);
	}
	// float kick = cvar_hget(cvarh_vr_chainsaw_shake_ground);
	kick = qbi::cvar_hget (G->cvarh_vr_chainsaw_shake_ground);
	// if(kick <= 0 || time < self.vr_saw_kick_next)
	if (kick <= 0.0f || G->time < self->vr_saw_kick_next)
	{
		// return;
		return;
	}
	// self.vr_saw_kick_next = time + VR_SAW_KICK_TICK;
	t5 = QF (QCPP_ADDRESS (self, fld::vr_saw_kick_next, 225981));
	QCPP_STOREP (QI (t5), QI (G->time + G->VR_MELEE_FREE_GRIP_));
	// traceline(self.origin, self.origin - '0 0 24', TRUE, self);
	bi::traceline (self->origin, self->origin - glm::vec3 (0.0f, 0.0f, 24.0f), G->TRUE_, self);
	// if(trace_fraction == 1 || vlen(self.velocity) > 40)
	if (G->trace_fraction == 1.0f || qbi::vlen (self->velocity) > 40.0f)
	{
		// return; // (still in the air, or bouncing, rolling)
		return;
	}
	// if(self.vr_saw_kicks == 20) // (settled by then: what the kicks themselves walk it)
	if (self->vr_saw_kicks == 20.0f)
	{
		// self.vr_saw_kick_from = self.origin;
		self.set (&qfields::vr_saw_kick_from, self->origin);
	}
	// vector spot = VR_SAW_BLOCK;
	spot = G->VR_SAW_BLOCK_;
	// spot_x = spot_x + crandom() * 10;
	t0 = qc::crandom () * 10.0f;
	spot.x = spot.x + t0;
	// spot_y = spot_y + crandom() * 8;
	t0 = qc::crandom () * 8.0f;
	spot.y = spot.y + t0;
	// vector dir = '0 0 1';
	dir = glm::vec3 (0.0f, 0.0f, 1.0f);
	// dir_x = crandom() * 0.35;
	dir.x = qc::crandom () * 0.349999994f;
	// dir_y = crandom() * 0.35;
	dir.y = qc::crandom () * 0.349999994f;
	// if(physicspush(self, self.origin + modelpoint(self, self.angles, spot), normalize(dir) * kick * VRMetersToUnits()))
	v0 = self->origin;
	v0 = v0 + bi::modelpoint (self, self->angles, spot);
	v1 = qbi::normalize (dir) * kick;
	v1 = v1 * qc::VRMetersToUnits ();
	t0 = bi::physicspush (self, v0, v1) != 0.0f;
	if (QI (t0))
	{
		// self.vr_saw_kicks = self.vr_saw_kicks + 1;
		self.set (&qfields::vr_saw_kicks, self->vr_saw_kicks + 1.0f);
	}
	// if(!(self.vr_saw_kicks & 7))
	if (!QI ((float)((int)self->vr_saw_kicks & (int)7.0f)))
	{
		// vlen(self.velocity)));
		F (OFS_RETURN) = qbi::vlen (self->velocity);
		qc::VR_Saw_Debug (Str (QI (
		    bi::sprintf (qstr::chainsaw_lying_running_kick_g_at, self->vr_saw_kicks, self->origin, F (OFS_RETURN)).bits ())));
	}
	// };
}

// vr_chainsaw.qc:279
void VR_Saw_PropThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_PropThink);
	float left, t0, t1;
	// if(!self.vr_saw_prop_on)
	if (!QI (self->vr_saw_prop_on))
	{
		// return;
		return;
	}
	// float left = self.weaponinst.wi_clip - (time - self.vr_saw_prop_on) * cvar_hget(cvarh_vr_chainsaw_idle_fuel_use);
	t0 = E (self->weaponinst)->wi_clip;
	t1 = G->time - self->vr_saw_prop_on;
	t1 = t1 * qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use);
	left = t0 - t1;
	// if(left > 0 && time < self.vr_saw_prop_on + cvar_hget(cvarh_vr_chainsaw_drop_run))
	t0 = left > 0.0f;
	if (QI (t0))
	{
		t1 = self->vr_saw_prop_on;
		t1 = t1 + qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_run);
		t1 = G->time < t1;
	}
	if (t0 && t1)
	{
		// VR_Saw_PropEngine();
		qc::VR_Saw_PropEngine (self);
		// return;
		return;
	}
	// if(self.vr_saw_kicks)
	if (self->vr_saw_kicks != 0.0f)
	{
		// vlen(self.origin - self.vr_saw_kick_from)));
		F (OFS_RETURN) = qbi::vlen (self->origin - self->vr_saw_kick_from);
		qc::VR_Saw_Debug (
		    Str (QI (bi::sprintf (qstr::chainsaw_let_go_g_kicks_on, self->vr_saw_kicks, F (OFS_RETURN)).bits ())));
	}
	// self.vr_saw_kicks = 0;
	self.set (&qfields::vr_saw_kicks, 0.0f);
	// self.vr_saw_smoke_last = 0;
	self.set (&qfields::vr_saw_smoke_last, 0.0f);
	// self.vr_saw_smoke_due = 0;
	self.set (&qfields::vr_saw_smoke_due, 0.0f);
	// VR_Saw_PropSettle(self, TRUE);
	qc::VR_Saw_PropSettle (self, G->TRUE_);
	// sound(self, CHAN_WEAPON, "vr/saw_stall.wav", 1, ATTN_NORM); // (the engine dying: replaces the idle's loop)
	qc::sound (self,
	           G->TRUE_,
	           ((int)E (self)->weaponflags & drillFlag) != 0 && !drillOldSounds ()
	               ? Str::engine ("vr/drill/stop.wav")
	               : qstr::vr_saw_stall_wav,
	           1.0f,
	           G->TRUE_);
	// VR_Saw_Debug(sprintf("chainsaw: let go: its engine stopped, fuel %g\n", self.weaponinst.wi_clip));
	qc::VR_Saw_Debug (
	    Str (QI (bi::sprintf (qstr::chainsaw_let_go_its_engine_stopped, E (self->weaponinst)->wi_clip).bits ())));
	// };
}

// vr_chainsaw.qc:305
void VR_DropOgreChainsaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropOgreChainsaw);
	float least, t0;
	glm::vec3 from, at, vel, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vector from = self.origin + '0 0 8';
	from = self->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	// vector at = self.origin - v_forward * 12 - v_right * 16 + '0 0 8';
	v0 = self->origin - (G->v_forward * 12.0f);
	at = (v0 - (G->v_right * 16.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
	// traceline(from, at, TRUE, self);
	bi::traceline (from, at, G->TRUE_, self);
	// at = trace_endpos + (from - trace_endpos) * 0.2 * (trace_fraction < 1);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float (G->trace_fraction < 1.0f));
	// vector vel = v_forward * -15 - v_right * 20 + v_right * (crandom() * 15) + '0 0 60';
	v0 = (G->v_forward * -15.0f) - (G->v_right * 20.0f);
	t0 = qc::crandom () * 15.0f;
	vel = (v0 + (G->v_right * t0)) + glm::vec3 (0.0f, 0.0f, 60.0f);
	// float least = min(max(0, cvar_hget(cvarh_vr_chainsaw_drop_fuel_min)), VR_CHAINSAW_TANK); // Enemy Weapons: Fuel When Dropped
	F (OFS_PARM0) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_chainsaw_drop_fuel_min));
	F (OFS_PARM1) = G->VR_SHOVE_MINSPEED_;
	QCPP_BUILTIN (226142, 2, 57); // min
	least = F (OFS_RETURN);
	// WeaponInst_New(floor(least + random() * (VR_CHAINSAW_TANK - least))) /* its fuel ./,
	F (OFS_RETURN) = qbi::random ();
	I (OFS_RETURN) = qc::WeaponInst_New (qbi::floor (least + (F (OFS_RETURN) * (G->VR_SHOVE_MINSPEED_ - least)))).ofs ();
	// at, self.angles, vel, randomVec(40),
	t0 = F (OFS_RETURN);
	// WeaponIdToThrowDamage(WID_CHAINSAW))); // (scenery at vr_enemy_held_drops 0)
	v0 = qc::randomVec (40.0f);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (14.0f);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	qc::VR_EnemyHeld_Scenery (Ent (QI (QCALLF (qc::CreateThrownWeapon, self, 14.0f, 0.0f, t0, at, self->angles, vel, v0))));
	// };
}

// vr_chainsaw.qc:327
void VR_Saw_HitFx (Ent e, float m, glm::vec3 at, float dmg, float bleed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Saw_HitFx);
	glm::vec3 spray;
	// if(bleed <= 0)
	if (bleed <= 0.0f)
	{
		// return;
		return;
	}
	// vector spray = crandom() * v_right + v_up; // (metal's row ignores it)
	F (OFS_RETURN) = qc::crandom ();
	spray = (F (OFS_RETURN) * G->v_right) + G->v_up;
	// VR_ImpactFx(m, VR_HIT_SAW, e, at, spray, dmg * 2 * bleed);
	qc::VR_ImpactFx (m, 8.0f, e, at, spray, (dmg * 2.0f) * bleed);
	// };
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
		return drill ? drillSound ("vr/drill/flesh_motor.wav", "vr/drill_grind.wav") : Str (qstr::vr_saw_cut_wav);
	}
	if (loop == 2.0f)
	{
		return drill ? drillSound ("vr/drill/run.wav", "vr/drill_run.wav") : Str (qstr::vr_saw_run_wav);
	}
	if (loop == 1.0f)
	{
		return drill ? drillSound ("vr/drill/idle.wav", "vr/drill_idle.wav") : Str (qstr::vr_saw_idle_wav);
	}
	return drill ? drillSound ("vr/drill/stop.wav", "vr/saw_stall.wav") : Str (qstr::vr_saw_stall_wav);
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
	bi::traceline (G->self->origin, root + (tip - root) * along, G->TRUE_, G->self);
	return G->trace_fraction < 1.0f ? -1.0f : along;
}
static float sawCut (float xHand, float& drillBind, SawBite* bite = nullptr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Cut);
	float t4 = 0.0f;
	float from, along, ternary, lying, dmg, alive, m, hurt, decap, bleed, cut, t2, t3;
	int list, e;
	glm::vec3 hand, tip, root, mid, gmid, greach, dir, at, v6;
	// vector hand = VRGetHandPos(xHand);
	hand = (E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
	       (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand));
	// vector tip = VRGetMuzzlePos(xHand);
	tip = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	      (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
	// float from = VR_BLADE_FROM_SAW;
	from = G->VR_BLADE_FROM_SAW_;
	// if(VR_Melee_Line(self, xHand, VR_MTHING_SAW) && !vr_mline_free)
	t2 = qc::VR_Melee_Line (G->self, xHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t2 && (!G->vr_mline_free))
	{
		// hand = vr_mline_grip;
		hand = G->vr_mline_grip;
		// tip = vr_mline_far;
		tip = G->vr_mline_far;
		// from = VR_Blade_From(VR_MTHING_SAW, vr_mline_from_x);
		from = qc::VR_Blade_From (G->QVR_HS_RIGHT_HIP_HOLSTER_, G->vr_mline_from.x);
	}
	// The drill's bit sweeps its widest step's radius (about 2.5 units) through a body; the chain its 1.
	const float cutRadius = drillHeld (game::self (), xHand) ? qvr::drill::bitRadius (qbi::vlen (tip - hand)) : 1.0f;
	// vector root = hand + (tip - hand) * from;
	root = hand + ((tip - hand) * from);
	// vector mid = (root + tip) * 0.5;
	mid = (root + tip) * 0.5f;
	// entity list = world;
	list = G->world.ofs ();
	// entity e = findradius(mid, vlen(tip - root) * 0.5 + VR_HITMODEL_REACH);
	t2 = qbi::vlen (tip - root) * 0.5f;
	RadiusList inRange (mid, t2 + G->HIT_NEAR_);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e != self && e.takedamage)
		// (drillburn s1: another player is cut in every mode, as a gun's shot and a sword's blow meet him -- co-op and
		// splitscreen too; whether he is hurt is T_Damage's, the team rules there: teamSpared below. Never the holder.)
		t3 = E (e)->takedamage;
		t2 = (e != G->self.ofs ()) && t3;
		if (t2)
		{
			// float along = hitmodel_segment(e, root, tip, 1, HITCLASS_MELEE);
			along = bi::hitmodel_segment (Ent (e), root, tip, cutRadius, G->VR_ATT_DAGGER_);
			// if(along == -2 && e.vr_gib)
			t3 = E (e)->vr_gib;
			if ((along == -2.0f) && t3)
			{
				// along = -1;
				along = -1.0f;
				// if(e.solid == SOLID_NOT_BUT_TOUCHABLE && e.carry_player == world)
				t2 = E (e)->solid == G->AID_LAVA_NAILS_;
				if (QI (t2))
				{
					t3 = E (e)->carry_player == G->world;
				}
				if (t2 && t3)
				{
					// along = VR_SegmentBox(root, tip, e.origin + e.mins - '1 1 1' * VR_SAW_BAR_HALF,
					v6 = (E (e)->origin + E (e)->mins) - glm::vec3 (3.0f, 3.0f, 3.0f);
					// e.origin + e.maxs + '1 1 1' * VR_SAW_BAR_HALF);
					along = qc::VR_SegmentBox (root, tip, v6, (E (e)->origin + E (e)->maxs) + glm::vec3 (3.0f, 3.0f, 3.0f));
				}
				// else if(along == -2 && e.vr_shootnade && e.vr_shot_radius > 0)
			}
			else
			{
				t3 = E (e)->vr_shootnade;
				t2 = (along == -2.0f) && t3;
				if (QI (t2))
				{
					t3 = E (e)->vr_shot_radius > 0.0f;
				}
				if (t2 && t3)
				{
					// vector gmid = e.origin + (e.mins + e.maxs) * 0.5;
					gmid = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
					// vector greach = '1 1 1' * (e.vr_shot_radius + VR_SAW_BAR_HALF);
					greach = glm::vec3 (1.0f, 1.0f, 1.0f) * (E (e)->vr_shot_radius + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// along = VR_SegmentBox(root, tip, gmid - greach, gmid + greach);
					along = qc::VR_SegmentBox (root, tip, gmid - greach, gmid + greach);
					// else if(along == -2)
				}
				else if (along == -2.0f)
				{
					// traceline(root, tip, FALSE, self);
					bi::traceline (root, tip, G->cVR_OffHand, G->self);
					// along = trace_ent == e ? trace_fraction : -1;
					if (G->trace_ent.ofs () == e)
					{
						ternary = G->trace_fraction;
					}
					else
					{
						ternary = -1.0f;
					}
					along = ternary;
					if (bite && along < 0.0f && ((int)E (e)->flags & (int)G->FL_CLIENT_))
					{
						along = barInBox (Ent (e), root, tip);
					}
				}
				// if(cvar_hget(cvarh_vr_debug_chainsaw) >= 2)
			}
			t2 = qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) >= 2.0f;
			if (QI (t2))
			{
				// dprint(sprintf("chainsaw: bar %v .. %v near %s at %v: %g\n", root, tip, e.classname, e.origin, along));
				bi::dprint (
				    bi::sprintf (qstr::chainsaw_bar_v_v_near_s, root, tip, E (e)->classname.bits (), E (e)->origin, along));
			}
			// if(along >= 0)
			if (along >= 0.0f)
			{
				// e.vr_saw_victim = list;
				Ent (e).set (&qfields::vr_saw_victim, Ent (list));
				// e.vr_saw_at = root + (tip - root) * along;
				Ent (e).set (&qfields::vr_saw_at, root + ((tip - root) * along));
				// list = e;
				list = e;
			}
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// e = find(world, classname, "monster_zombie");
	e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.solid == SOLID_NOT && e.takedamage && VR_Zombie_SawDown(e) &&
		t3 = E (e)->takedamage;
		t2 = ((E (e)->solid == G->cVR_OffHand) && t3) && qc::VR_Zombie_SawDown (Ent (e));
		if (QI (t2))
		{
			// vlen(e.origin - mid) < vlen(tip - root) * 0.5 + VR_HITMODEL_REACH)
			t3 = qbi::vlen (E (e)->origin - mid);
			t4 = qbi::vlen (tip - root) * 0.5f;
			t3 = t3 < (t4 + G->HIT_NEAR_);
		}
		if (t2 && t3)
		{
			// float lying = hitmodel_segment(e, root, tip, 1, HITCLASS_MELEE);
			lying = bi::hitmodel_segment (Ent (e), root, tip, cutRadius, G->VR_ATT_DAGGER_);
			// if(lying == -2)
			if (lying == -2.0f)
			{
				// lying = VR_SegmentBox(root, tip, e.origin + e.mins - '1 1 1' * VR_SAW_BAR_HALF,
				v6 = (E (e)->origin + E (e)->mins) - glm::vec3 (3.0f, 3.0f, 3.0f);
				// e.origin + e.maxs + '1 1 1' * VR_SAW_BAR_HALF);
				lying = qc::VR_SegmentBox (root, tip, v6, (E (e)->origin + E (e)->maxs) + glm::vec3 (3.0f, 3.0f, 3.0f));
			}
			// if(cvar_hget(cvarh_vr_debug_chainsaw) >= 2)
			t2 = qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) >= 2.0f;
			if (QI (t2))
			{
				// dprint(sprintf("chainsaw: bar %v .. %v near a zombie lying at %v: %g\n", root, tip, e.origin, lying));
				bi::dprint (bi::sprintf (qstr::chainsaw_bar_v_v_near_a, root, tip, E (e)->origin, lying));
			}
			// if(lying >= 0)
			if (lying >= 0.0f)
			{
				// e.vr_saw_victim = list;
				Ent (e).set (&qfields::vr_saw_victim, Ent (list));
				// e.vr_saw_at = root + (tip - root) * lying;
				Ent (e).set (&qfields::vr_saw_at, root + ((tip - root) * lying));
				// list = e;
				list = e;
			}
			// e = find(e, classname, "monster_zombie");
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	// }
	// if(list == world)
	if (list == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float dmg = cvar_hget(cvarh_vr_chainsaw_damage) * VR_SAW_TICK;
	const bool drillCutHand = drillHeld (game::self (), xHand);
	dmg = (drillCutHand ? qvr::vr_drill_damage.value : qbi::cvar_hget (G->cvarh_vr_chainsaw_damage)) *
	      G->VR_MELEE_RELOAD_FROM_;
	// vector dir = normalize(tip - root);
	dir = qbi::normalize (tip - root);
	// while(list != world)
	for (;;)
	{
		frame.loop ();
		if (!(list != G->world.ofs ()))
			break;
		// e = list;
		e = list;
		// list = e.vr_saw_victim;
		list = E (e)->vr_saw_victim.ofs ();
		// e.vr_saw_victim = world;
		Ent (e).set (&qfields::vr_saw_victim, G->world);
		// vector at = e.vr_saw_at;
		at = E (e)->vr_saw_at;
		const bool bitten = bite && ((int)E (e)->flags & (int)G->FL_CLIENT_);
		if (bitten && bite->damage <= 0.0f)
		{
			continue;
		}
		// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, at, dir);
		qc::VR_Hit_Begin (G->TRUE_, xHand, at, dir);
		// VR_DamageCredit_SetWeapon(self, WID_CHAINSAW);
		qc::VR_DamageCredit_SetWeapon (G->self, 14.0f);
		// float alive = e.health > 0;
		alive = E (e)->health > 0.0f;
		// float m = VR_MaterialOf(e); // (before the damage: a gib may be gone after it)
		m = qc::VR_MaterialOf (Ent (e));
		// float hurt = dmg;
		hurt = dmg;
		// if(e.vr_gib)
		if (E (e)->vr_gib != 0.0f)
		{
			// hurt = max(dmg, e.vr_gib_hp);
			hurt = qbi::max_ (dmg, E (e)->vr_gib_hp);
		}
		// hurt = hurt * VR_Melee_Positional(e, at, dir);
		hurt = hurt * qc::VR_Melee_Positional (Ent (e), at, dir);
		if (bitten)
		{
			hurt = bite->damage; // (as id's ogre's: the same wherever it lands)
			bite->landed = true;
		}
		// hurt = VR_Zombie_SawHurt(e, hurt);
		hurt = qc::VR_Zombie_SawHurt (Ent (e), hurt);
		const bool corpse = E (e)->vr_corpse == 2.0f || E (e)->vr_corpse_dying != 0.0f;
		const float limbsBefore = corpse ? bi::ragdolllimbs (Ent (e), 0.0f) : 0.0f;
		const float headlessBefore = E (e)->vr_headless;
		// float decap = VR_Decap_Saw(e, xHand, at);
		decap = qc::VR_Decap_Saw (Ent (e), xHand, at);
		// if(self.vr_ag && (self.flags & FL_MONSTER) && (e.flags & FL_CLIENT) && decap != 2)
		t2 = E (G->self)->vr_ag;
		t3 = t2 != 0.0f;
		if (QI (t3))
		{
			t3 = (float)((int)E (G->self)->flags & (int)G->FL_MONSTER_);
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			t3 = (float)((int)E (e)->flags & (int)G->FL_CLIENT_);
		}
		t2 = t2 && t3;
		if (t2 && (decap != 2.0f))
		{
			// hurt = VR_Parry(e, self, self, hurt);
			hurt = qc::VR_Parry (Ent (e), G->self, G->self, hurt);
		}
		// float bleed = 1; // (an armed humanoid's unbroken plate: sparks, blood only for what it lets through)
		bleed = 1.0f;
		// if(VR_Material_Fleshy(m) && decap != 2)
		t2 = qc::VR_Material_Fleshy (m);
		if (t2 && (decap != 2.0f))
		{
			// bleed = VR_AgArmor_HitFx(e, at, '0 0 0', hurt);
			bleed = qc::VR_AgArmor_HitFx (Ent (e), at, glm::vec3 (0.0f, 0.0f, 0.0f), hurt);
		}
		// A teammate the team rules spare (teamplay 1, capture the flag: T_Damage's own check, a gun's and a sword's
		// too) loses what T_Damage takes from him there (his armour) and nothing else: no blood, no fire, no cut's sound.
		const bool teamSpared = ((int)E (e)->flags & (int)G->FL_CLIENT_) && ((int)E (G->self)->flags & (int)G->FL_CLIENT_) &&
		                        qc::TeamHealthDam (Ent (e), G->self, G->self, hurt) == 0.0f;
		if (teamSpared)
		{
			bleed = 0.0f;
		}
		// vr_grenshot_saw = TRUE; // (a grenade: the running chain always sets it off, VR_GrenShot_BlowSetsOff)
		G->vr_grenshot_saw = G->TRUE_;
		// float cut = decap == 2;
		cut = decap == 2.0f;
		// if(!cut && hurt > 0)
		if ((!cut) && (hurt > 0.0f))
		{
			// vr_dmg_dealonly = TRUE; // (parried, beheaded and pushed above, as the chain's own)
			G->vr_dmg_dealonly = G->TRUE_;
			// cut = T_Damage(e, self, self, hurt);
			cut = qc::T_Damage (Ent (e), G->self, G->self, hurt);
		}
		// vr_grenshot_saw = FALSE;
		G->vr_grenshot_saw = G->cVR_OffHand;
		// if(decap == 1)
		if (decap == 1.0f)
		{
			// VR_Decap_After(e);
			qc::VR_Decap_After (Ent (e));
		}
		// if(cut && alive)
		if (cut && alive && !teamSpared)
		{
			// VR_QuadSound(self, "the chainsaw cut");
			qc::VR_QuadSound (G->self, qstr::the_chainsaw_cut);
		}
		// if(hurt > 0 && e.takedamage)
		if ((hurt > 0.0f) && E (e)->takedamage && !teamSpared)
		{
			// VR_HotBlade_Struck(self, xHand, e, alive, at, dir); // an incandescent bar sets it on fire (vr_hotblade.qc)
			qc::VR_HotBlade_Struck (G->self, xHand, Ent (e), alive, at, dir);
		}
		if (corpse && bleed > 0.0f)
		{
			wearCorpse (Ent (e),
			            decap == 2.0f || E (e)->vr_headless != headlessBefore ||
			                bi::ragdolllimbs (Ent (e), 0.0f) != limbsBefore);
		}
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// The drill's spinning bit shoves what it grinds along its axis (a monster, a corpse, a ragdoll's body), and a
		// tough one (max_health vr_drill_bind_health or more, alive) binds it a moment: the bit stalls in it (VR_Chainsaw_Frame).
		if (drillCutHand && E (e)->movetype != 0.0f && E (e)->movetype != 7.0f && !((int)E (e)->flags & (int)G->FL_CLIENT_))
		{
			const glm::vec3 shove = dir * (qvr::vr_drill_push.value * G->VR_MELEE_RELOAD_FROM_);
			Ent (e).set (&qfields::velocity, E (e)->velocity + shove);
			if (alive && E (e)->health > 0.0f && E (e)->max_health >= qvr::vr_drill_bind_health.value)
			{
				drillBind = qvr::vr_drill_bind_time.value;
			}
		}
		// VR_Saw_HitFx(e, m, at, dmg, bleed);
		qc::VR_Saw_HitFx (Ent (e), m, at, dmg, bleed);
		if (drillCutHand)
		{
			// (the drill's self-test's counts: vr_drill_test grind)
			qvr::drill::noteGrind (hurt, bleed > 0.0f && qc::VR_Material_Fleshy (m) != 0.0f, drillBind > 0.f);
		}
		// if(cvar_hget(cvarh_vr_debug_chainsaw))
		t2 = qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) != 0.0f;
		if (!QI (t2))
			continue;
		// dprint(sprintf("chainsaw: %s hand cuts %s: %g damage, health %g\n", VR_Saw_HandName(xHand), e.classname, hurt,
		I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
		// e.health));
		bi::dprint (
		    bi::sprintf (qstr::chainsaw_s_hand_cuts_s_g, F (OFS_RETURN), E (e)->classname.bits (), hurt, E (e)->health));
	}
	// }
	// return TRUE;
	return G->TRUE_;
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
	float pulls, ternary, fails, ternary_77503, lo, hi;
	// float pulls = xHand == cVR_OffHand ? self.vr_saw_pulls2 : self.vr_saw_pulls;
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_saw_pulls2;
	}
	else
	{
		ternary = self->vr_saw_pulls;
	}
	pulls = ternary;
	// float fails = xHand == cVR_OffHand ? self.vr_saw_fails2 : self.vr_saw_fails;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77503 = self->vr_saw_fails2;
	}
	else
	{
		ternary_77503 = self->vr_saw_fails;
	}
	fails = ternary_77503;
	// if(pulls <= 0)
	if (pulls <= 0.0f)
	{
		// float lo = max(0, floor(cvar_hget(cvarh_vr_chainsaw_fail_pulls_min)));
		lo = qbi::max_ (0.0f, qbi::floor (qbi::cvar_hget (G->cvarh_vr_chainsaw_fail_pulls_min)));
		// float hi = max(lo, floor(cvar_hget(cvarh_vr_chainsaw_fail_pulls_max)));
		hi = qbi::max_ (lo, qbi::floor (qbi::cvar_hget (G->cvarh_vr_chainsaw_fail_pulls_max)));
		// Older configs allowed up to five forced misses.
		lo = qbi::min_ (lo, 2.0f);
		hi = qbi::min_ (qbi::max_ (lo, hi), 2.0f);
		fails = qbi::min_ (lo + qbi::floor (qbi::random () * ((hi - lo) + 1.0f)), hi);
	}
	// pulls = pulls + 1;
	pulls = pulls + 1.0f;
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_saw_pulls2 = pulls;
		self.set (&qfields::vr_saw_pulls2, pulls);
		// self.vr_saw_fails2 = fails;
		self.set (&qfields::vr_saw_fails2, fails);
		// else
		// self.vr_saw_pulls = pulls;
	}
	else
	{
		self.set (&qfields::vr_saw_pulls, pulls);
		// self.vr_saw_fails = fails;
		self.set (&qfields::vr_saw_fails, fails);
		// VR_Saw_Debug(sprintf("chainsaw: %s hand's pull %g of the start (%g always fail)\n", VR_Saw_HandName(xHand), pulls, fails));
	}
	I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
	qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_pull_g, F (OFS_RETURN), pulls, fails).bits ())));
	// return pulls <= fails;
	return pulls <= fails;
}

// vr_chainsaw.qc:526
void VR_Chainsaw_Frame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Frame);
	float t36 = F (77567); // (read before written on a path: the VM's slot)
	float cord, heldBit, ternary, pullBit, ternary_77504, pulled, loop, flags, fuel, running, chan, ternary_77511,
	    chain, cutting, next, ternary_77515, last, ternary_77517, want, ternary_77519, ternary_77520, playing,
	    ternary_77522, buzz, ternary_77524, ternary_77525, ternary_77526, ternary_77527, ternary_77528, click,
	    ternary_77530, t0, t1, t5, t25;
	// float cord = self.sawcord;
	cord = E (G->self)->sawcord;
	// float heldBit = xHand == cVR_OffHand ? VR_SAWCORD_MAIN_HOLDS : VR_SAWCORD_OFF_HOLDS;
	if (xHand == G->cVR_OffHand)
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	heldBit = ternary;
	// float pullBit = xHand == cVR_OffHand ? VR_SAWCORD_MAIN_PULLED : VR_SAWCORD_OFF_PULLED;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77504 = G->FL_CLIENT_;
	}
	else
	{
		ternary_77504 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	pullBit = ternary_77504;
	// float pulled = (cord & pullBit) && !(self.vr_saw_cord_prev & pullBit);
	t0 = (float)((int)cord & (int)pullBit);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)E (G->self)->vr_saw_cord_prev & (int)pullBit);
	}
	pulled = t0 && t1;
	// self.vr_saw_cord_prev = (self.vr_saw_cord_prev - (self.vr_saw_cord_prev & pullBit)) | (cord & pullBit);
	t0 = E (G->self)->vr_saw_cord_prev - (float)((int)E (G->self)->vr_saw_cord_prev & (int)pullBit);
	t0 = (float)((int)t0 | (int)(float)((int)cord & (int)pullBit));
	game::self ().set (&qfields::vr_saw_cord_prev, t0);
	// VR_Saw_SoundsLive();
	qc::VR_Saw_SoundsLive ();
	// if(VRGetWeapon(xHand) != WID_CHAINSAW || self.health <= 0)
	t5 = E (G->self)->weapon2 * (xHand == G->cVR_OffHand);
	if (((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + t5) != 14.0f || E (G->self)->health <= 0.0f)
	{
		// VR_Saw_Silence(xHand); // (it left the hand)
		qc::VR_Saw_Silence (game::self (), xHand);
		// if(xHand == cVR_OffHand) self.vr_saw_pulls2 = 0;
		if (xHand == G->cVR_OffHand)
		{
			game::self ().set (&qfields::vr_saw_pulls2, 0.0f);
			// return;
			return;
		}
		// else                     self.vr_saw_pulls = 0;
		game::self ().set (&qfields::vr_saw_pulls, 0.0f);
		// return;
		return;
	}
	// float loop = VR_Saw_Loop(xHand);
	loop = qc::VR_Saw_Loop (game::self (), xHand);
	// float flags = VRGetWeaponFlags(xHand);
	flags = (E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
	        (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand));
	const bool drill = ((int)flags & drillFlag) != 0; // (the chainsaw's id: the drill by its flag)
	const Str startSound = drill ? drillSound ("vr/drill/start.wav", "vr/drill_start.wav") : qstr::vr_saw_start_wav;
	// float fuel = max(0, VRGetWeaponClip(xHand));
	fuel = qbi::max_ (0.0f, qc::VRGetWeaponClip (game::self (), xHand));
	// float running = !!(flags & QVR_WPNFLAG_SAW_RUNNING);
	running = !(!(float)((int)flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// float chan = VRGetGunChannel(xHand);
	chan = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
	// VRSetWeaponFrame(xHand, (cord & heldBit) ? VR_SAW_PULLED_FRAME : 0);
	if ((float)((int)cord & (int)heldBit) != 0.0f)
	{
		ternary_77511 = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	qc::VRSetWeaponFrame (game::self (), xHand, ternary_77511);
	// if(pulled)
	if (pulled != 0.0f)
	{
		// if(running)
		if (running != 0.0f)
		{
			// sound(self, VRGetHandChannel(xHand), "vr/saw_pull_weak.wav", 0.6, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::vr_saw_pull_weak_wav,
			           0.600000024f,
			           G->TRUE_);
			// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: already running\n", VR_Saw_HandName(xHand)));
			I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled, F (OFS_RETURN)).bits ())));
			// else if(fuel <= 0)
		}
		else if (fuel <= 0.0f)
		{
			// sound(self, VRGetHandChannel(xHand), "vr/saw_pull_weak.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::vr_saw_pull_weak_wav,
			           1.0f,
			           G->TRUE_);
			// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: no fuel\n", VR_Saw_HandName(xHand)));
			I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled_2, F (OFS_RETURN)).bits ())));
			qc::VR_OneUse_SpentIn (game::self (), xHand, true); // the one-use weapons' spent tell (oneusecues)
		}
		else
		{
			// ForcedFail counts valid, fuelled pulls per hand. The third always
			// catches, including when a custom failure range exceeds two.
			const bool forced = qc::VR_Saw_ForcedFail (game::self (), xHand) != 0.f;
			const float pulls = xHand == G->cVR_OffHand ? E (G->self)->vr_saw_pulls2 : E (G->self)->vr_saw_pulls;
			if (pulls >= 3.f || (!forced && qbi::random () < qbi::cvar_hget (G->cvarh_vr_chainsaw_start_chance)))
			{
				// running = TRUE;
				running = G->TRUE_;
				// if(xHand == cVR_OffHand) self.vr_saw_pulls2 = 0;
				if (xHand == G->cVR_OffHand)
				{
					game::self ().set (&qfields::vr_saw_pulls2, 0.0f);
					// else                     self.vr_saw_pulls = 0;
				}
				else
				{
					game::self ().set (&qfields::vr_saw_pulls, 0.0f);
					// sound(self, chan, "vr/saw_start.wav", 1, ATTN_NORM);
				}
				qc::sound (G->self, chan, startSound, 1.0f, G->TRUE_);
				// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_START);
				qc::VR_Saw_SetLoop (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// loop = VR_SAW_LOOP_START;
				loop = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				// VRGunHaptic(xHand, 0.3, 60, 0.8);
				qc::VRGunHaptic (game::self (), xHand, 0.300000012f, 60.0f, 0.800000012f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: started, fuel %g\n", VR_Saw_HandName(xHand), fuel));
				I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
				qc::VR_Saw_Debug (
				    Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled_3, F (OFS_RETURN), fuel).bits ())));
				// else
				// sound(self, VRGetHandChannel(xHand), "vr/saw_pull.wav", 1, ATTN_NORM);
			}
			else
			{
				qc::sound (G->self,
				           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
				               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
				           qstr::vr_saw_pull_wav,
				           1.0f,
				           G->TRUE_);
				// VRGunHaptic(xHand, 0.15, 40, 0.4);
				qc::VRGunHaptic (game::self (), xHand, 0.150000006f, 40.0f, 0.400000006f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's cord pulled: it didn't catch\n", VR_Saw_HandName(xHand)));
				I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
				qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_cord_pulled_4, F (OFS_RETURN)).bits ())));
				// if(!running && fuel > 0 && VR_FlatPlay(self) && cvar_hget(cvarh_vr_flat_saw_autostart))
			}
		}
	}
	if ((((!running) && (fuel > 0.0f)) && qc::VR_FlatPlay (G->self)) &&
	    bi::clientpref (G->self, G->cvarh_vr_flat_saw_autostart))
	{
		// running = TRUE;
		running = G->TRUE_;
		// if(xHand == cVR_OffHand) self.vr_saw_pulls2 = 0;
		if (xHand == G->cVR_OffHand)
		{
			game::self ().set (&qfields::vr_saw_pulls2, 0.0f);
			// else                     self.vr_saw_pulls = 0;
		}
		else
		{
			game::self ().set (&qfields::vr_saw_pulls, 0.0f);
			// sound(self, chan, "vr/saw_start.wav", 1, ATTN_NORM);
		}
		qc::sound (G->self, chan, startSound, 1.0f, G->TRUE_);
		// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_START);
		qc::VR_Saw_SetLoop (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// loop = VR_SAW_LOOP_START;
		loop = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// VR_Saw_Debug(sprintf("chainsaw: %s hand's started by itself (flatscreen), fuel %g\n", VR_Saw_HandName(xHand), fuel));
		I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
		qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_started_by, F (OFS_RETURN), fuel).bits ())));
	}
	// float chain = FALSE;
	chain = 0.0f;
	// float cutting = FALSE;
	cutting = 0.0f;
	// if(running)
	if (running != 0.0f)
	{
		// chain = (VRGetFireButtonPressed(xHand) && !VRIsHandCarryingByForegrip(self, xHand));
		t25 = (E (G->self)->button0 * (xHand != G->cVR_OffHand)) + (E (G->self)->button3 * (xHand == G->cVR_OffHand));
		if (t25 != 0.0f)
		{
			t36 = !((((E (G->self)->weapon * (xHand != G->cVR_OffHand)) +
			          (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) *
			        (!(!(float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
			                          (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
			                    (int)G->VR_ATT_DAGGER_))));
		}
		chain = t25 && t36;
		// fuel = fuel - frametime * (cvar_hget(cvarh_vr_chainsaw_idle_fuel_use) +
		// chain * cvar_hget(cvarh_vr_chainsaw_fuel_use));
		t25 = qbi::cvar_hget (G->cvarh_vr_chainsaw_idle_fuel_use);
		t36 = chain * qbi::cvar_hget (G->cvarh_vr_chainsaw_fuel_use);
		fuel = fuel - (G->frametime * (t25 + t36));
		// if(fuel <= 0)
		if (fuel <= 0.0f)
		{
			// fuel = 0;
			fuel = 0.0f;
			// running = FALSE;
			running = G->cVR_OffHand;
			// chain = FALSE;
			chain = G->cVR_OffHand;
			// sound(self, chan, "vr/saw_stall.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           chan,
			           drill && !drillOldSounds () ? Str::engine ("vr/drill/stop.wav") : qstr::vr_saw_stall_wav,
			           1.0f,
			           G->TRUE_);
			// VR_Saw_SetLoop(xHand, VR_SAW_LOOP_NONE);
			qc::VR_Saw_SetLoop (game::self (), xHand, G->cVR_OffHand);
			// loop = VR_SAW_LOOP_NONE;
			loop = G->cVR_OffHand;
			// VRGunHaptic(xHand, 0.2, 30, 0.5);
			qc::VRGunHaptic (game::self (), xHand, 0.200000003f, 30.0f, 0.5f);
			// if(xHand == cVR_OffHand) self.vr_saw_click_next2 = time + 0.5;
			if (xHand == G->cVR_OffHand)
			{
				game::self ().set (&qfields::vr_saw_click_next2, G->time + 0.5f);
				// else                     self.vr_saw_click_next = time + 0.5;
			}
			else
			{
				game::self ().set (&qfields::vr_saw_click_next, G->time + 0.5f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's stalled: out of fuel\n", VR_Saw_HandName(xHand)));
			}
			I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_stalled_out, F (OFS_RETURN)).bits ())));
			qc::VR_OneUse_SpentIn (game::self (), xHand, false); // the one-use weapons' spent tell (oneusecues)
		}
		// if(running)
	}
	if (running != 0.0f)
	{
		// float next = xHand == cVR_OffHand ? self.vr_saw_cut_next2 : self.vr_saw_cut_next;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77515 = E (G->self)->vr_saw_cut_next2;
		}
		else
		{
			ternary_77515 = E (G->self)->vr_saw_cut_next;
		}
		next = ternary_77515;
		// float last = xHand == cVR_OffHand ? self.vr_saw_cut_last2 : self.vr_saw_cut_last;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77517 = E (G->self)->vr_saw_cut_last2;
		}
		else
		{
			ternary_77517 = E (G->self)->vr_saw_cut_last;
		}
		last = ternary_77517;
		// if(chain && time >= next)
		if (chain && (G->time >= next))
		{
			// if(VR_Chainsaw_Cut(xHand))
			float drillBind = 0.f;
			t25 = sawCut (xHand, drillBind) != 0.0f;
			if (QI (t25))
			{
				// last = time;
				last = G->time;
			}
			// next = max(next + VR_SAW_TICK, time);
			next = qbi::max_ (next + G->VR_MELEE_RELOAD_FROM_, G->time);
			// The drill bound in a tough foe: its bit stalls there a moment (no damage), a jolt, the motor straining.
			if (drill && QI (t25) && drillBind > 0.f)
			{
				next = G->time + drillBind;
				qc::sound (G->self,
				           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
				               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
				           drillSound ("vr/drill/bind.wav", "vr/drill_bind.wav"),
				           1.0f,
				           G->TRUE_);
				qc::VRGunHaptic (game::self (), xHand, drillBind, 30.0f, 1.0f);
			}
			// else if(!chain)
		}
		else if (!QI (chain))
		{
			// next = time;
			next = G->time;
		}
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// self.vr_saw_cut_next2 = next;
			game::self ().set (&qfields::vr_saw_cut_next2, next);
			// self.vr_saw_cut_last2 = last;
			game::self ().set (&qfields::vr_saw_cut_last2, last);
			// else
			// self.vr_saw_cut_next = next;
		}
		else
		{
			game::self ().set (&qfields::vr_saw_cut_next, next);
			// self.vr_saw_cut_last = last;
			game::self ().set (&qfields::vr_saw_cut_last, last);
			// if(chain && time < last + 0.2)
		}
		t25 = chain != 0.0f;
		if (QI (t25))
		{
			t25 = G->time < (last + 0.200000003f);
		}
		if (chain && t25)
		{
			// cutting = TRUE;
			cutting = G->TRUE_;
		}
		// The drill's bit grinding a wall (the engine's bore: vr_drill.cpp) cuts as a foe does: its loop, its buzz.
		const bool boring = drill && chain && ((int)flags & drillBoreFlag) != 0;
		if (boring)
		{
			cutting = G->TRUE_;
		}
		// float want = cutting ? VR_SAW_LOOP_CUT : chain ? VR_SAW_LOOP_RUN : VR_SAW_LOOP_IDLE;
		if (cutting != 0.0f)
		{
			ternary_77519 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			if (chain != 0.0f)
			{
				ternary_77520 = G->VR_ATT_DAGGER_;
			}
			else
			{
				ternary_77520 = G->TRUE_;
			}
			ternary_77519 = ternary_77520;
		}
		want = ternary_77519;
		// float playing = loop == VR_SAW_LOOP_START ? VR_SAW_LOOP_IDLE : loop;
		if (loop == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77522 = G->TRUE_;
		}
		else
		{
			ternary_77522 = loop;
		}
		playing = ternary_77522;
		// if(want != playing)
		if (want != playing)
		{
			// if(want == VR_SAW_LOOP_CUT)
			if (want == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// sound(self, chan, "vr/saw_cut.wav", 1, ATTN_NORM);
				// (the drill's recorded set: a body's loop here; a wall's the client's, this channel silent)
				const bool old = drillOldSounds ();
				const Str cutSound = !drill    ? qstr::vr_saw_cut_wav
				                     : !old    ? (boring ? qstr::misc_null_wav : Str::engine ("vr/drill/flesh.wav"))
				                     : !boring ? Str::engine ("vr/drill_grind.wav")
				                     : ((int)flags & drillMetalFlag) ? Str::engine ("vr/drill_bore_metal.wav")
				                                                     : Str::engine ("vr/drill_bore.wav");
				qc::sound (G->self, chan, cutSound, 1.0f, G->TRUE_);
				// else if(want == VR_SAW_LOOP_RUN)
			}
			else if (want == G->VR_ATT_DAGGER_)
			{
				// sound(self, chan, "vr/saw_run.wav", 1, ATTN_NORM);
				// (the drill's recorded set: the motor is the client's, this channel silent)
				qc::sound (G->self,
				           chan,
				           !drill ? qstr::vr_saw_run_wav : drillSound ("misc/null.wav", "vr/drill_run.wav"),
				           1.0f,
				           G->TRUE_);
				// else
				// sound(self, chan, "vr/saw_idle.wav", 1, ATTN_NORM);
			}
			else
			{
				qc::sound (G->self,
				           chan,
				           !drill ? qstr::vr_saw_idle_wav : drillSound ("misc/null.wav", "vr/drill_idle.wav"),
				           1.0f,
				           G->TRUE_);
				// VR_Saw_SetLoop(xHand, want);
			}
			qc::VR_Saw_SetLoop (game::self (), xHand, want);
		}
		// float buzz = xHand == cVR_OffHand ? self.vr_saw_buzz_next2 : self.vr_saw_buzz_next;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77524 = E (G->self)->vr_saw_buzz_next2;
		}
		else
		{
			ternary_77524 = E (G->self)->vr_saw_buzz_next;
		}
		buzz = ternary_77524;
		// if(time >= buzz)
		if (G->time >= buzz)
		{
			// VRGunHaptic(xHand, 0.12, cutting ? 90 : chain ? 70 : 45, cutting ? 0.8 : chain ? 0.4 : 0.15);
			if (cutting != 0.0f)
			{
				ternary_77525 = 90.0f;
			}
			else
			{
				if (chain != 0.0f)
				{
					ternary_77526 = 70.0f;
				}
				else
				{
					ternary_77526 = 45.0f;
				}
				ternary_77525 = ternary_77526;
			}
			if (cutting != 0.0f)
			{
				ternary_77527 = 0.800000012f;
			}
			else
			{
				if (chain != 0.0f)
				{
					ternary_77528 = 0.400000006f;
				}
				else
				{
					ternary_77528 = 0.150000006f;
				}
				ternary_77527 = ternary_77528;
			}
			qc::VRGunHaptic (game::self (), xHand, 0.119999997f, ternary_77525, ternary_77527);
			// if(xHand == cVR_OffHand)
			if (xHand == G->cVR_OffHand)
			{
				// self.vr_saw_buzz_next2 = time + 0.1;
				game::self ().set (&qfields::vr_saw_buzz_next2, G->time + 0.100000001f);
				// else
				// self.vr_saw_buzz_next = time + 0.1;
			}
			else
			{
				game::self ().set (&qfields::vr_saw_buzz_next, G->time + 0.100000001f);
				// else if(loop != VR_SAW_LOOP_NONE)
			}
		}
	}
	else if (loop != G->cVR_OffHand)
	{
		// VR_Saw_Silence(xHand); // (stopped some other way: its loop would play on)
		qc::VR_Saw_Silence (game::self (), xHand);
	}
	// if(!running && fuel <= 0 && VRGetFireButtonPressed(xHand) && !VRIsHandCarryingByForegrip(self, xHand))
	if ((((!running) && (fuel <= 0.0f)) &&
	     (E (G->self)->button0 * (xHand != G->cVR_OffHand)) + (E (G->self)->button3 * (xHand == G->cVR_OffHand))) &&
	    !((((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) *
	      (!(!(float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
	                        (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
	                  (int)G->VR_ATT_DAGGER_)))))
	{
		// float click = xHand == cVR_OffHand ? self.vr_saw_click_next2 : self.vr_saw_click_next;
		if (xHand == G->cVR_OffHand)
		{
			ternary_77530 = E (G->self)->vr_saw_click_next2;
		}
		else
		{
			ternary_77530 = E (G->self)->vr_saw_click_next;
		}
		click = ternary_77530;
		// if(time >= click)
		if (G->time >= click)
		{
			// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           G->TRUE_);
			// if(xHand == cVR_OffHand) self.vr_saw_click_next2 = time + 0.5;
			if (xHand == G->cVR_OffHand)
			{
				game::self ().set (&qfields::vr_saw_click_next2, G->time + 0.5f);
				// else                     self.vr_saw_click_next = time + 0.5;
			}
			else
			{
				game::self ().set (&qfields::vr_saw_click_next, G->time + 0.5f);
				// VR_Saw_Debug(sprintf("chainsaw: %s hand's trigger: empty click at %g\n", VR_Saw_HandName(xHand), time));
			}
			I (OFS_RETURN) = qc::VR_Saw_HandName (xHand).id ();
			qc::VR_Saw_Debug (
			    Str (QI (bi::sprintf (qstr::chainsaw_s_hand_s_trigger_empty, F (OFS_RETURN), G->time).bits ())));
			qc::VR_OneUse_SpentIn (game::self (), xHand, true); // the one-use weapons' spent tell (oneusecues)
		}
		// flags = flags - (flags & QVR_WPNFLAG_SAW_STATE);
	}
	flags = flags - (float)((int)flags & (int)G->IID_EMPATHY_SHIELDS_);
	// if(running)
	if (running != 0.0f)
	{
		// flags = flags | QVR_WPNFLAG_SAW_RUNNING;
		flags = (float)((int)flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if(chain)
	if (chain != 0.0f)
	{
		// flags = flags | QVR_WPNFLAG_SAW_CHAIN;
		flags = (float)((int)flags | (int)G->FL_CLIENT_);
	}
	// VRSetWeaponFlags(xHand, flags);
	qc::VRSetWeaponFlags (game::self (), xHand, flags);
	// VRSetWeaponClip(xHand, fuel);
	qc::VRSetWeaponClip (game::self (), xHand, fuel);
	// VRSetAmmoCounter(xHand, ceil(fuel));
	qc::VRSetAmmoCounter (game::self (), xHand, qbi::ceil (fuel));
	// };
}

// vr_chainsaw.qc:724
void VR_Chainsaw_Impulse (Ent self, float xEmpty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_Impulse);
	float h, hand, ternary, flags, t8;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// if(VRGetWeapon(hand) != WID_CHAINSAW)
		if (((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand))) != 14.0f)
		{
			// continue;
			// if(xEmpty)
		}
		else
		{
			if (xEmpty != 0.0f)
			{
				// VRSetWeaponClip(hand, 5);
				qc::VRSetWeaponClip (self, hand, 5.0f);
			}
			// float flags = VRGetWeaponFlags(hand);
			flags = (self->weaponflags * (hand != G->cVR_OffHand)) + (self->weaponflags2 * (hand == G->cVR_OffHand));
			// bprint(sprintf("chainsaw: %s hand: fuel %g, running %g, chain %g, cord %g\n", VR_Saw_HandName(hand),
			// VRGetWeaponClip(hand), !!(flags & QVR_WPNFLAG_SAW_RUNNING), !!(flags & QVR_WPNFLAG_SAW_CHAIN), self.sawcord));
			t8 = qc::VR_Saw_HandName (hand).bits ();
			F (OFS_RETURN) = qc::VRGetWeaponClip (self, hand);
			bi::bprint (bi::sprintf (qstr::chainsaw_s_hand_fuel_g_running,
			                         t8,
			                         F (OFS_RETURN),
			                         float (!(!(float)((int)flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))),
			                         float (!(!(float)((int)flags & (int)G->FL_CLIENT_))),
			                         self->sawcord));
			// }
		}
		h = h + 1.0f;
	}
	// };
}

// vr_chainsaw.qc:744
void VR_Chainsaw_StartAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_StartAll);
	float h, hand, ternary, flags, t4, t5, t10;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// if(VRGetWeapon(hand) != WID_CHAINSAW || VRGetWeaponClip(hand) <= 0)
		t5 = self->weapon2 * (hand == G->cVR_OffHand);
		t4 = ((self->weapon * (hand != G->cVR_OffHand)) + t5) != 14.0f;
		if (!QI (t4))
		{
			t5 = qc::VRGetWeaponClip (self, hand) <= 0.0f;
		}
		if (t4 || t5)
		{
			// continue;
			// float flags = VRGetWeaponFlags(hand);
		}
		else
		{
			flags = (self->weaponflags * (hand != G->cVR_OffHand)) + (self->weaponflags2 * (hand == G->cVR_OffHand));
			// if(!(flags & QVR_WPNFLAG_SAW_RUNNING))
			if (!QI ((float)((int)flags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
			{
				// VRSetWeaponFlags(hand, flags | QVR_WPNFLAG_SAW_RUNNING);
				qc::VRSetWeaponFlags (self, hand, (float)((int)flags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
				// sound(self, VRGetGunChannel(hand), "vr/saw_start.wav", 1, ATTN_NORM);
				qc::sound (self,
				           (hand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (hand == G->cVR_OffHand)),
				           ((int)flags & drillFlag) != 0 ? drillSound ("vr/drill/start.wav", "vr/drill_start.wav")
				                                         : qstr::vr_saw_start_wav,
				           1.0f,
				           G->TRUE_);
				// VR_Saw_SetLoop(hand, VR_SAW_LOOP_START);
				qc::VR_Saw_SetLoop (self, hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			// bprint(sprintf("chainsaw: %s hand's started (test), fuel %g\n", VR_Saw_HandName(hand), VRGetWeaponClip(hand)));
			t10 = qc::VR_Saw_HandName (hand).bits ();
			F (OFS_RETURN) = qc::VRGetWeaponClip (self, hand);
			bi::bprint (bi::sprintf (qstr::chainsaw_s_hand_s_started_test, t10, F (OFS_RETURN)));
			// }
		}
		h = h + 1.0f;
	}
	// };
}

// vr_chainsaw.qc:766
void VR_Chainsaw_DropAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_DropAll);
	float h, hand, ternary, t12;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// float hand = h ? cVR_MainHand : cVR_OffHand;
		if (h != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		hand = ternary;
		// if(VRGetWeapon(hand) == WID_CHAINSAW)
		if (((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand))) == 14.0f)
		{
			// DropWeaponInHand(self, hand, VRGetWeapon(hand), VRGetWeaponFlags(hand));
			t12 = (self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      self,
			                      hand,
			                      t12,
			                      (self->weaponflags * (hand != G->cVR_OffHand)) +
			                          (self->weaponflags2 * (hand == G->cVR_OffHand)));
			// VR_Saw_Silence(hand); // (the hand's loop: the prop plays its own)
			qc::VR_Saw_Silence (self, hand);
		}
		// }
		h = h + 1.0f;
	}
	// };
}

// vr_chainsaw.qc:781
void VR_Chainsaw_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Chainsaw_TakeNearest);
	float t1 = F (82722); // (read before written on a path: the VM's slot)
	float bestDist, hand, ternary, ternary_77504, oldCatching, t0;
	int best, e, oldSelf, oldOther;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 1000;
	bestDist = 1000.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon == WID_CHAINSAW && vlen(e.origin - self.origin) < bestDist)
		t0 = E (e)->weapon == 14.0f;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	t0 = qc::VRIsHandEmpty (G->self, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		ternary = G->TRUE_;
	}
	else
	{
		t0 = qc::VRIsHandEmpty (G->self, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			ternary_77504 = G->cVR_OffHand;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		ternary = ternary_77504;
	}
	hand = ternary;
	// if(best == world || hand < 0 || !best.handtouch)
	t1 = hand < 0.0f;
	if (((best == G->world.ofs ()) || t1) || !(E (best)->handtouch))
	{
		// bprint("chainsaw: none lying within 1000 units, or no empty hand\n");
		bi::bprint (qstr::chainsaw_none_lying_within_1000_units);
		// return;
		return;
	}
	// bprint(sprintf("chainsaw: taking the one %g units away (fuel %g) into the %s hand\n", bestDist, best.weaponinst.wi_clip,
	t0 = E (best)->weaponinst.bits ();
	// VR_Saw_HandName(hand)));
	I (OFS_RETURN) = qc::VR_Saw_HandName (hand).id ();
	bi::bprint (bi::sprintf (qstr::chainsaw_taking_the_one_g_units, bestDist, E (QI (t0))->wi_clip, F (OFS_RETURN)));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = hand;
	game::self ().set (&qfields::touchinghand, hand);
	// best.handtouch_hand = hand;
	Ent (best).set (&qfields::handtouch_hand, hand);
	// best.handtouch_ent = self;
	Ent (best).set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = best;
	G->self = Ent (best);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// best.handtouch();
	QCALLD (E (best)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Chainsaw_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_Precache ();
	QCPP_DONEG ();
}
void VR_Saw_Loop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Saw_Loop (game::self (), F (OFS_PARM0));
}
void VR_Saw_SetLoop ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_SetLoop (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Saw_SoundsLive ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_SoundsLive ();
	QCPP_DONEG ();
}
void VR_Saw_Silence ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_Silence (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Chainsaw_Silence ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_Silence (game::self ());
	QCPP_DONEG ();
}
void VR_Saw_Debug ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_Debug (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Saw_HandName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Saw_HandName (F (OFS_PARM0)).id ();
}
void VR_Saw_PropRuns ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_PropRuns (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Saw_PropSettle ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_PropSettle (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Saw_PropStop ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_PropStop (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Saw_PropTaken ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_PropTaken (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Saw_PropEngine ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_PropEngine (game::self ());
	QCPP_DONEG ();
}
void VR_Saw_PropThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_PropThink (game::self ());
	QCPP_DONEG ();
}
void VR_DropOgreChainsaw ()
{
	float* const qg = qcvm->globals;
	qc::VR_DropOgreChainsaw (game::self ());
	QCPP_DONEG ();
}
void VR_Saw_HitFx ()
{
	float* const qg = qcvm->globals;
	qc::VR_Saw_HitFx (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Chainsaw_Cut ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Chainsaw_Cut (F (OFS_PARM0));
}
void VR_Saw_ForcedFail ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Saw_ForcedFail (game::self (), F (OFS_PARM0));
}
void VR_Chainsaw_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Chainsaw_Impulse ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_Impulse (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Chainsaw_StartAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_StartAll (game::self ());
	QCPP_DONEG ();
}
void VR_Chainsaw_DropAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_DropAll (game::self ());
	QCPP_DONEG ();
}
void VR_Chainsaw_TakeNearest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Chainsaw_TakeNearest ();
	QCPP_DONEG ();
}
} // namespace qct
