// vr_enemyguns.cpp -- the game code of QuakeC's vr_enemyguns.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_enemyguns.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int punchangle_x = 25;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_EnemyGuns_Precache = 3525;
constexpr int VR_IsEnemyGun = 3526;
constexpr int VR_EnemyGun_Name = 3527;
constexpr int VR_BurstSound = 3528;
constexpr int VR_GruntGun_ClipSize = 3529;
constexpr int VR_GetBurstLeft = 3530;
constexpr int VR_GetBurstNext = 3531;
constexpr int VR_SetBurst = 3532;
constexpr int VR_EnemyWeapons_Capped = 3533;
constexpr int VR_EnemyWeapons_Counted = 3534;
constexpr int VR_EnemyWeapons_Spared = 3535;
constexpr int VR_EnemyWeapons_FadeThink = 3536;
constexpr int VR_EnemyWeapons_Fade = 3537;
constexpr int VR_EnemyHeld_Scenery = 3538;
constexpr int VR_EnemyWeapons_MendFades = 3539;
constexpr int VR_EnemyWeapons_CountedIn = 3540;
constexpr int VR_EnemyWeapons_MakeRoom = 3541;
constexpr int VR_DropEnemyGun = 3542;
constexpr int VR_FireBurstRound = 3543;
constexpr int VR_FireGruntGun = 3544;
constexpr int VR_RifleLaser_Touch = 3545;
constexpr int VR_FireEnforcerRifle = 3546;
constexpr int VR_EnemyGun_SpentArcs = 3547;
constexpr int VR_EnemyGun_SpentThink = 3548;
constexpr int VR_EnemyGun_Spent = 3549;
constexpr int VR_BurstRound = 3550;
constexpr int VR_EnemyGuns_Frame = 3551;
constexpr int VR_EnemyGun_Attack = 3552;
constexpr int VR_EnemyGun_Counter = 3553;
constexpr int VR_EnemyGuns_Impulse = 3554;
constexpr int VR_EnemyGuns_TakeNearest = 3555;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm burst_rifle {54132}; // "Burst Rifle"
constexpr game::StrImm burst_round_hand_g_g_more {58113}; // "burst round: hand %g, %g more in the burst, %g in the cli..."
constexpr game::StrImm dropcap_s_s_fade_had_stopped {58102}; // "dropcap: %s's fade had stopped: on again\n"
constexpr game::StrImm dropcap_s_s_fade_stalled_1f {58101}; // "dropcap: %s's fade stalled %.1f s ago: removed\n"
constexpr game::StrImm dropcap_the_oldest_s_made_at {58103}; // "dropcap: the oldest %s (made at %.2f) fades away (%g lyin..."
constexpr game::StrImm empty_click_hand_g_s_its {58114}; // "empty click: hand %g, %s (its own ammo spent)\n"
constexpr game::StrImm enemy_gun_none_lying_within_1000 {58117}; // "enemy gun: none lying within 1000 units, or no empty hand\n"
constexpr game::StrImm enemy_gun_s_hand_s_g {58116}; // "enemy gun: %s hand: %s, %g left (a full one: %g; your she..."
constexpr game::StrImm enemy_gun_taking_the_s_g {58118}; // "enemy gun: taking the %s %g units away (%g left) into the..."
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm enforcer_s_rifle {58099}; // "enforcer's rifle"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm in_the_main_hand {55890}; // "in the main hand"
constexpr game::StrImm in_the_off_hand {55889}; // "in the off hand"
constexpr game::StrImm lying_about {55892}; // "lying about"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm out_of_sight_holstered {58111}; // "out of sight (holstered)"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_v_enfrifle_mdl {54134}; // "progs/v_enfrifle.mdl"
constexpr game::StrImm progs_v_gruntgun_mdl {54131}; // "progs/v_gruntgun.mdl"
constexpr game::StrImm rifle_laser {58107}; // "rifle_laser"
constexpr game::StrImm rifle_laser_fired_at_g_from {58108}; // "rifle laser: fired at %g from %v, %g u/s\n"
constexpr game::StrImm rifle_laser_hit_s_s_at {58104}; // "rifle laser: hit %s (%s) at %g at %v, %g damage, health %..."
constexpr game::StrImm rifle_laser_hit_s_s_solid {58105}; // "rifle laser: hit %s (%s, solid %g) at %g at %v (no damage)\n"
constexpr game::StrImm s_fired_hand_g_g_left {58115}; // "%s fired: hand %g, %g left\n"
constexpr game::StrImm soldier_sattck1_wav {55586}; // "soldier/sattck1.wav"
constexpr game::StrImm spent_gun_its_cues_over_after {58109}; // "spent gun: its cues over after %.1f s: %g wisps, arcs sen..."
constexpr game::StrImm spent_gun_s_at_1f_s {58110}; // "spent gun: %s at %.1f s\n"
constexpr game::StrImm spent_gun_s_hand_g_empty {58112}; // "spent gun: %s (hand %g) empty: smoking %g s, crackling %g..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_burst1_wav {58096}; // "vr/burst1.wav"
constexpr game::StrImm vr_burst2_wav {58097}; // "vr/burst2.wav"
constexpr game::StrImm vr_burst3_wav {58098}; // "vr/burst3.wav"
constexpr game::StrImm world {58106}; // "world"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_enemyguns.qc:41
void VR_EnemyGuns_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_Precache);
	bi::precache_model (qstr::progs_v_gruntgun_mdl);
	bi::precache_model (qstr::progs_v_enfrifle_mdl);
	// (the enforcer's own precache is only where enforcers are)
	bi::precache_model (qstr::progs_laser_mdl);
	// the grunt's shot (id's shotgun: vr_grunt_burst 0)
	bi::precache_sound (qstr::soldier_sattck1_wav);
	// a burst's round (Misc/quakevr/make_sounds.py)
	bi::precache_sound (qstr::vr_burst1_wav);
	bi::precache_sound (qstr::vr_burst2_wav);
	bi::precache_sound (qstr::vr_burst3_wav);
	// the enforcer's laser, and where it hits
	bi::precache_sound (qstr::enforcer_enfire_wav);
	bi::precache_sound (qstr::enforcer_enfstop_wav);
	// a spent gun's crackle (VR_EnemyGun_Spent: the shocked corpses')
	bi::precache_sound (qstr::misc_power_wav);
}

// vr_enemyguns.qc:55
float VR_IsEnemyGun (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsEnemyGun);
	// (AD support: AD's soldiers' guns)
	return (xWid == WID_GRUNTGUN) || (xWid == WID_ENFRIFLE) || qc::VR_IsADGun (xWid);
}

// vr_enemyguns.qc:60
game::Str VR_EnemyGun_Name (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Name);
	if (qc::VR_IsADGun (xWid) != 0.0f)
	{
		// AD support
		return qc::VR_ADGun_Name (xWid);
	}
	if (xWid == WID_GRUNTGUN)
	{
		// (always, in your hands: VR_EnemyGun_Attack)
		return qstr::burst_rifle;
	}
	return qstr::enforcer_s_rifle;
}

// vr_enemyguns.qc:74
game::Str VR_BurstSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BurstSound);
	int ternary, ternary_77501;
	float r = qbi::random ();
	if (r < 0.340000004f)
	{
		ternary = qstr::vr_burst1_wav.id ();
		return game::Str (ternary);
	}
	if (r < 0.670000017f)
	{
		ternary_77501 = qstr::vr_burst2_wav.id ();
	}
	else
	{
		ternary_77501 = qstr::vr_burst3_wav.id ();
	}
	ternary = ternary_77501;
	return game::Str (ternary);
}

// vr_enemyguns.qc:82
float VR_GruntGun_ClipSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GruntGun_ClipSize);
	return qbi::max_ (qk::VR_BURST_ROUNDS,
	                  qbi::rint (qbi::cvar_hget (G->cvarh_vr_gruntgun_ammo) / qk::VR_BURST_ROUNDS) * qk::VR_BURST_ROUNDS);
}

// vr_enemyguns.qc:86
float VR_GetBurstLeft (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GetBurstLeft);
	float ternary;
	// float(float xHand) VR_GetBurstLeft = { return xHand == cVR_OffHand ? self.vr_burst_left2 : self.vr_burst_left; };
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_burst_left2;
		return ternary;
	}
	ternary = self->vr_burst_left;
	return ternary;
}

// vr_enemyguns.qc:87
float VR_GetBurstNext (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GetBurstNext);
	float ternary;
	// float(float xHand) VR_GetBurstNext = { return xHand == cVR_OffHand ? self.vr_burst_next2 : self.vr_burst_next; };
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_burst_next2;
		return ternary;
	}
	ternary = self->vr_burst_next;
	return ternary;
}

// vr_enemyguns.qc:89
void VR_SetBurst (Ent self, float xHand, float xLeft, float xNext)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SetBurst);
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_burst_left2, xLeft);
		self.set (&qfields::vr_burst_next2, xNext);
		return;
	}
	self.set (&qfields::vr_burst_left, xLeft);
	self.set (&qfields::vr_burst_next, xNext);
}

// vr_enemyguns.qc:116
float VR_EnemyWeapons_Capped (float xWid)
{
	const FnFrame frame (fnum::VR_EnemyWeapons_Capped);
	// float(float xWid) VR_EnemyWeapons_Capped = { return VR_IsEnemyGun(xWid) || xWid == WID_CHAINSAW; };
	return qc::VR_IsEnemyGun (xWid) || (xWid == WID_CHAINSAW);
}

// vr_enemyguns.qc:121
float VR_EnemyWeapons_Counted (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_Counted);
	float t0 = qc::VR_EnemyWeapons_Capped (E (e)->weapon);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (E (e)->weaponinst)->vr_enemy_drop;
	}
	return t0 && t1 && !E (e)->vr_drop_fade && !qc::VR_AxeStick_Kept (e);
}

// vr_enemyguns.qc:127
float VR_EnemyWeapons_Spared (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_Spared);
	return (E (e)->carry_player != G->world) || (E (e)->fg_state != 0.0f) ||
	       (qbi::vlen (E (e)->velocity) > qk::VR_DROPCAP_FLYING);
}

// vr_enemyguns.qc:132
void VR_EnemyWeapons_FadeThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_FadeThink);
	// (a scenery one's: 1 before)
	self.set (&qfields::alpha,
	          qbi::min_ (1.0f, qbi::max_ (0.00999999978f, 1.0f - ((G->time - self->vr_drop_fade) / qk::VR_DROPCAP_FADE))));
	if (G->time >= (self->vr_drop_fade + qk::VR_DROPCAP_FADE))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// vr_enemyguns.qc:145
void VR_EnemyWeapons_Fade (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_Fade);
	qc::VR_Saw_PropStop (e);
	e.set (&qfields::vr_drop_fade, G->time);
	e.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	e.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE));
	// (VR_Forcegrab_IsEligible: none)
	e.set (&qfields::fg_state, 2.0f);
	e.set (&qfields::alpha, 1.0f);
	e.set (&qfields::think, game::Fn (fnum::VR_EnemyWeapons_FadeThink));
	e.set (&qfields::nextthink, G->time + 0.0199999996f);
}

// vr_enemyguns.qc:165
Ent VR_EnemyHeld_Scenery (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyHeld_Scenery);
	if (w == G->world || qbi::cvar_hget (G->cvarh_vr_enemy_held_drops))
	{
		return w;
	}
	qc::VR_Saw_PropStop (w);
	w.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	w.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	w.set (&qfields::flags, E (w)->flags - (float)((int)E (w)->flags & (int)qk::FL_FORCEGRABBABLE));
	// (VR_Forcegrab_IsEligible: none)
	w.set (&qfields::fg_state, 2.0f);
	// (no loot pillar)
	w.set (&qfields::vr_depleted, 1.0f);
	// (> 0: can't be taken, uncounted)
	w.set (&qfields::vr_drop_fade, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemy_held_drops_linger)));
	w.set (&qfields::alpha, 1.0f);
	w.set (&qfields::think, game::Fn (fnum::VR_EnemyWeapons_FadeThink));
	w.set (&qfields::nextthink, qbi::max_ (G->time + 0.0199999996f, E (w)->vr_drop_fade));
	G->vr_held_scenery_n = G->vr_held_scenery_n + 1.0f;
	return w;
}

// vr_enemyguns.qc:191
float VR_EnemyWeapons_MendFades ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_MendFades);
	float t1 = F (82835); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		if (E (e)->vr_drop_fade > 0.0f)
		{
			if (G->time > ((E (e)->vr_drop_fade + qk::VR_DROPCAP_FADE) + 1.0f))
			{
				bi::dprint (bi::sprintf (qstr::dropcap_s_s_fade_stalled_1f,
				                         E (e)->netname.bits (),
				                         (G->time - E (e)->vr_drop_fade) - qk::VR_DROPCAP_FADE));
				qc::VR_Saw_PropStop (Ent (e));
				bi::remove (Ent (e));
				n = n + 1.0f;
			}
			else
			{
				float t0 = E (e)->think != game::Fn (fnum::VR_EnemyWeapons_FadeThink);
				if (!QI (t0))
				{
					t1 = E (e)->nextthink <= 0.0f;
				}
				if (t0 || t1)
				{
					bi::dprint (bi::sprintf (qstr::dropcap_s_s_fade_had_stopped, E (e)->netname.bits ()));
					Ent (e).set (&qfields::think, game::Fn (fnum::VR_EnemyWeapons_FadeThink));
					t1 = QF (QCPP_ADDRESS (e, fld::nextthink, 241095));
					QCPP_STOREP (QI (t1), QI (G->time + 0.0199999996f));
					n = n + 1.0f;
				}
			}
		}
		e = next;
	}
	G->vr_dropcap_mended = G->vr_dropcap_mended + n;
	return n;
}

// vr_enemyguns.qc:225
float VR_EnemyWeapons_CountedIn (Ent e, float xArena)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_CountedIn);
	if (xArena != 0.0f)
	{
		return (E (e)->vr_monster_drop > 0.0f) && !E (e)->vr_drop_fade;
	}
	return qc::VR_EnemyWeapons_Counted (e);
}

// vr_enemyguns.qc:233
void VR_EnemyWeapons_MakeRoom (Ent xNew)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_MakeRoom);
	float t1 = F (82835); // (read before written on a path: the VM's slot)
	float most = qc::VR_ARENA_GunMost ();
	float arena = most >= 0.0f;
	if (!QI (arena))
	{
		most = qbi::cvar_hget (G->cvarh_vr_enemy_weapon_drop_max);
	}
	bool t0 = most <= 0.0f;
	if (!t0)
	{
		t1 = !qc::VR_EnemyWeapons_CountedIn (xNew, arena);
	}
	if (t0 || t1)
	{
		return;
	}
	qc::VR_EnemyWeapons_MendFades ();
	float n = 0.0f;
	int oldest = G->world.ofs ();
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		n = n + qc::VR_EnemyWeapons_CountedIn (Ent (e), arena);
		t0 = e != xNew.ofs () && qc::VR_EnemyWeapons_CountedIn (Ent (e), arena);
		if (t0)
		{
			t1 = !qc::VR_EnemyWeapons_Spared (Ent (e));
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = (oldest == G->world.ofs ()) || (E (e)->vr_drop_born < E (oldest)->vr_drop_born);
		}
		if (t0 && t1)
		{
			oldest = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	float first = 1.0f;
	while (frame.turn () && (n > most))
	{
		if (!QI (first))
		{
			oldest = G->world.ofs ();
			e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			while (frame.turn () && e)
			{
				t0 = e != xNew.ofs () && qc::VR_EnemyWeapons_CountedIn (Ent (e), arena);
				if (t0)
				{
					t1 = !qc::VR_EnemyWeapons_Spared (Ent (e));
				}
				t0 = t0 && t1;
				if (t0)
				{
					t1 = (oldest == G->world.ofs ()) || (E (e)->vr_drop_born < E (oldest)->vr_drop_born);
				}
				if (t0 && t1)
				{
					oldest = e;
				}
				e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			}
		}
		first = 0.0f;
		if (oldest == G->world.ofs ())
		{
			// (all the rest spared: over the cap a moment)
			return;
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::dropcap_the_oldest_s_made_at, E (oldest)->netname.bits (), E (oldest)->vr_drop_born, n, most));
		}
		qc::VR_EnemyWeapons_Fade (Ent (oldest));
		n = n - 1.0f;
	}
}

// vr_enemyguns.qc:289
void VR_DropEnemyGun (Ent self, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropEnemyGun);
	bi::makevectors (self->angles);
	glm::vec3 from = self->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	glm::vec3 at = ((self->origin + (G->v_forward * 8.0f)) - (G->v_right * 10.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
	bi::traceline (from, at, 1.0f, self);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float (G->trace_fraction < 1.0f));
	glm::vec3 vel = (((G->v_forward * 25.0f) - (G->v_right * 20.0f)) + (G->v_right * (qc::crandom () * 15.0f))) +
	                glm::vec3 (0.0f, 0.0f, 70.0f);
	// VR_EnemyHeld_Scenery(CreateThrownWeapon(self, xWid, 0, WeaponInst_New(WeaponIdToBaseClipSize(xWid)) /* its ammo ./,
	float t0 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWid)).bits ();
	glm::vec3 v0 = qc::randomVec (60.0f);
	float t90 = qc::WeaponIdToThrowDamage (xWid);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	qc::VR_EnemyHeld_Scenery (Ent (QI (QCALLF (qc::CreateThrownWeapon, self, xWid, 0.0f, t0, at, self->angles, vel, v0))));
}

// vr_enemyguns.qc:305
void VR_FireBurstRound (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireBurstRound);
	// (any free one of the hand's, not the gun's: each round's tail rings on)
	float t4 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
	int t90 = qc::VR_BurstSound ().id ();
	qc::sound (G->self, t4, game::Str (t90), 1.0f, qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 241294, -1.0f);
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_gruntgun_damage);
	QSETV (OFS_RETURN, qc::VRGetWeaponFireRotFwd (game::self (), xHand));
	qc::FireBullets (xHand, 1.0f, QV (OFS_RETURN), qk::VR_BURST_SPREAD);
	G->vr_pellet_damage = 0.0f;
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.0799999982f, 110.0f, 0.600000024f);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
}

// vr_enemyguns.qc:318
void VR_FireGruntGun (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireGruntGun);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::soldier_sattck1_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 241336, -2.0f);
	// your shotgun's pellet (Weapon Damage)
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_shotgun);
	qc::FireBullets (xHand,
	                 6.0f,
	                 qc::VRGetWeaponFireRotFwd (game::self (), xHand),
	                 glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f));
	G->vr_pellet_damage = 0.0f;
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.25f, 70.0f, 0.75f);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
}

// vr_enemyguns.qc:332
void VR_RifleLaser_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RifleLaser_Touch);
	int ternary;
	if (qc::VR_OwnerSpared (game::self (), G->other) || (E (G->other)->solid == qk::SOLID_TRIGGER))
	{
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::enforcer_enfstop_wav, 1.0f, qk::ATTN_STATIC);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, E (G->self)->vr_laser_damage);
	float bleed = 0.0f;
	if (E (G->other)->takedamage != 0.0f)
	{
		float before = E (G->other)->health;
		float dmg = E (G->self)->vr_laser_damage * G->vr_proj_factor;
		if (qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg) != 0.0f)
		{
			qc::spawn_touchblood (game::self (), dmg);
			bleed = 1.0f;
		}
		qc::VR_Proj_End ();
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::rifle_laser_hit_s_s_at,
			                         E (G->other)->classname.bits (),
			                         E (G->other)->model.bits (),
			                         G->time,
			                         E (G->self)->origin,
			                         dmg,
			                         before,
			                         E (G->other)->health));
		}
	}
	else
	{
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			if (G->other == G->world)
			{
				ternary = qstr::world.id ();
			}
			else
			{
				ternary = E (G->other)->classname.id ();
			}
			bi::dprint (bi::sprintf (qstr::rifle_laser_hit_s_s_solid,
			                         ternary,
			                         E (G->other)->model.bits (),
			                         E (G->other)->solid,
			                         G->time,
			                         E (G->self)->origin));
		}
	}
	if (!QI (bleed))
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		glm::vec3 v0 = E (G->self)->origin;
		glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
		qc::WriteVec3 (to::everyoneLossy (), v0 - v1);
	}
	bi::remove (G->self);
}

// vr_enemyguns.qc:381
void VR_FireEnforcerRifle (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireEnforcerRifle);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::enforcer_enfire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (self, fld::punchangle_x, 241474, -1.0f);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	int laser = qc::LaunchLaser (self,
	                             (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                 (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                             dir)
	                .ofs ();
	Ent (laser).set (&qfields::vr_laser_damage, qbi::cvar_hget (G->cvarh_vr_enfrifle_damage));
	Ent (laser).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	glm::vec3 v3 = dir * qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_enfrifle_speed));
	v3 = v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	Ent (laser).set (&qfields::velocity, v3);
	Ent (laser).set (&qfields::angles, bi::vectoangles (E (laser)->velocity));
	Ent (laser).set (&qfields::touch, game::Fn (fnum::VR_RifleLaser_Touch));
	Ent (laser).set (&qfields::classname, qstr::rifle_laser);
	qc::VR_ShotLaunched (self, Ent (laser), xHand);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.200000003f, 90.0f, 0.600000024f);
	// its smoke, as your other guns'
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::rifle_laser_fired_at_g_from, G->time, E (laser)->origin, qbi::vlen (E (laser)->velocity)));
	}
}

// vr_enemyguns.qc:423
void VR_EnemyGun_SpentArcs (Ent p, float xWhere, Ent xLying, float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_SpentArcs);
	float ternary;
	G->vr_enemygun_spent_arcs = G->vr_enemygun_spent_arcs + 1.0f;
	if (xWhere == 3.0f)
	{
		bi::bodyshockdeath (xLying, xLeft);
		return;
	}
	const SelfScope selfScope (p);
	if (xWhere == 2.0f)
	{
		ternary = qk::cVR_MainHand;
	}
	else
	{
		ternary = qk::cVR_OffHand;
	}
	bi::watershock (qk::QVR_SHOCK_GUN, E (p)->origin, ternary, xLeft);
}

// vr_enemyguns.qc:439
void VR_EnemyGun_SpentThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_SpentThink);
	float t2 = F (77532); // (read before written on a path: the VM's slot)
	int inst = G->self.ofs ();
	float t = G->time - E (inst)->wi_spent;
	float smoke = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemygun_spent_smoke));
	float crackle = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemygun_spent_crackle));
	if ((t >= smoke) && (t >= crackle))
	{
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::spent_gun_its_cues_over_after, t, E (inst)->wi_spent_puffs, G->vr_enemygun_spent_arcs));
		}
		Ent (inst).set (&qfields::wi_spent, 0.0f);
		Ent (inst).set (&qfields::wi_spent_where, 0.0f);
		return;
	}
	QSETF (inst, fld::nextthink, 241607, G->time + 0.100000001f);
	int p = E (inst)->wi_spent_owner.ofs ();
	float where = 0.0f;
	int lying = G->world.ofs ();
	if ((p != G->world.ofs ()) && (E (p)->weaponinst2.ofs () == inst))
	{
		where = 1.0f;
	}
	else
	{
		if ((p != G->world.ofs ()) && (E (p)->weaponinst.ofs () == inst))
		{
			where = 2.0f;
		}
		else
		{
			int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			while (frame.turn () && e)
			{
				if (E (e)->weaponinst.ofs () == inst)
				{
					lying = e;
					where = 3.0f;
					break;
				}
				e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			}
		}
	}
	if (where != E (inst)->wi_spent_where)
	{
		Ent (inst).set (&qfields::wi_spent_where, where);
		if (where && (t < crackle))
		{
			qc::VR_EnemyGun_SpentArcs (Ent (p), where, Ent (lying), crackle - t);
		}
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			int ternary = where == 1.0f
			                  ? qstr::in_the_off_hand.id ()
			                  : (where == 2.0f
			                         ? qstr::in_the_main_hand.id ()
			                         : (where == 3.0f ? qstr::lying_about.id () : qstr::out_of_sight_holstered.id ()));
			bi::dprint (bi::sprintf (qstr::spent_gun_s_at_1f_s, ternary, t));
		}
	}
	float t1 = t >= smoke;
	float t0 = (!where) || t1;
	if (!QI (t0))
	{
		float t90 = qbi::random ();
		t1 = 0.649999976f * (smoke - t);
		t2 = t90;
		t1 = t1 / qbi::max_ (0.100000001f, smoke);
		t1 = t2 >= (0.349999994f + t1);
	}
	if (t0 || t1)
	{
		return;
	}
	glm::vec3 at = where == 1.0f ? E (p)->offmuzzlepos
	                             : (where == 2.0f ? E (p)->muzzlepos : E (lying)->origin + glm::vec3 (0.0f, 0.0f, 2.0f));
	// if(where != 3 && vlen(at - VRGetEntHandPos(p, where == 2 ? cVR_MainHand : cVR_OffHand)) > 64)
	t0 = where != 3.0f;
	if (QI (t0))
	{
		float ternary_77519 = where == 2.0f ? qk::cVR_MainHand : 0.0f;
		t2 = qbi::vlen (at - ((E (p)->handpos * float (ternary_77519 != 0.0f)) +
		                      (E (p)->offhandpos * float (ternary_77519 == 0.0f)))) > 64.0f;
	}
	if (t0 && t2)
	{
		// (no muzzle reported: a bot's)
		float ternary_77520 = where == 2.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		at = (E (p)->handpos * float (ternary_77520 != 0.0f)) + (E (p)->offhandpos * float (ternary_77520 == 0.0f));
	}
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_BATTERYSMOKE, 1.0f);
	Ent (inst).set (&qfields::wi_spent_puffs, E (inst)->wi_spent_puffs + 1.0f);
}

// The one-use weapons' spent tell (oneusecues, ROUND28; his words 2026-12-17: "reuse the same electrical effect
// consistently for each one-use gun that runs out of ammo/fuel ... so that it becomes a consistent tell"): every one-use
// weapon (VR_Weapon_Spent's: the burst rifle, the enforcer's rifle, AD's soldiers' guns, the ogre's chainsaw and the
// drill, the flare gun) plays the burst rifle's cue the moment it empties and on each dry trigger pull or cord pull
// after: the crackle (misc/power.wav), lightning's lasting arcs over it (in a hand: vr_shock.cpp's gun shock, its
// shake and buzz; lying: a struck corpse's) and its battery smoke (VR_EnemyGun_SpentThink, on the weapon's instance:
// it follows the weapon from hand to floor). `sounder` plays the crackle, `owner` holds it (world: lying, `inst` a
// lying weapon's), `what` names it in vr_debug_shots' lines; `dry`: a dry pull (not replayed while the last crackles).
void VR_OneUse_Spent (Ent sounder, Ent owner, Ent inst, game::Str what, float xHand, bool dry)
{
	QCPP_VM ();
	const float smoke = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemygun_spent_smoke));
	const float crackle = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_enemygun_spent_crackle));
	if (inst.isWorld () || ((smoke <= 0.0f) && (crackle <= 0.0f)))
	{
		return;
	}
	if (dry && inst->wi_spent > 0.0f && G->time - inst->wi_spent < crackle)
	{
		return; // (still crackling from the last)
	}
	inst.set (&qfields::wi_spent, G->time);
	inst.set (&qfields::wi_spent_where, 0.0f);
	inst.set (&qfields::wi_spent_owner, owner);
	inst.set (&qfields::wi_spent_puffs, 0.0f);
	inst.set (&qfields::think, game::Fn (fnum::VR_EnemyGun_SpentThink));
	inst.set (&qfields::nextthink, G->time + 0.0500000007f);
	const float vol = qbi::cvar_hget (G->cvarh_vr_enemygun_spent_volume);
	if ((crackle > 0.0f) && (vol > 0.0f))
	{
		qc::sound (sounder, qk::CHAN_AUTO, qstr::misc_power_wav, qbi::min_ (1.0f, vol), qk::ATTN_NORM);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		if (dry)
		{
			bi::dprint (bi::sprintf (game::Str::engine ("spent gun: %s (hand %g) dry pull: its cue again\n"), what, xHand));
		}
		else
		{
			bi::dprint (bi::sprintf (qstr::spent_gun_s_hand_g_empty, what, xHand, smoke, crackle, vol));
		}
	}
}

// The name of the one-use weapon in `self`'s `xHand` (vr_debug_shots' lines).
game::Str VR_OneUse_Name (Ent self, float xHand)
{
	QCPP_VM ();
	const float wid = xHand == qk::cVR_OffHand ? self->weapon2 : self->weapon;
	const float flags = xHand == qk::cVR_OffHand ? self->weaponflags2 : self->weaponflags;
	if (wid == 14.0f) // WID_CHAINSAW (the drill: its flag)
	{
		return game::Str::engine (((int)flags & 1) != 0 ? "drill" : "chainsaw");
	}
	if (wid == 30.0f) // WID_FLAREGUN
	{
		return game::Str::engine ("flare gun");
	}
	return qc::VR_EnemyGun_Name (wid);
}

// The tell of the one-use weapon in `self`'s `xHand`: emptied now, or a dry pull (VR_OneUse_Spent).
void VR_OneUse_SpentIn (Ent self, float xHand, bool dry)
{
	qc::VR_OneUse_Spent (self, self, qc::VRGetEntWeaponInst (self, xHand), qc::VR_OneUse_Name (self, xHand), xHand, dry);
}

// vr_enemyguns.qc:507
void VR_EnemyGun_Spent (Ent self, float xHand)
{
	const FnFrame frame (fnum::VR_EnemyGun_Spent);
	qc::VR_OneUse_SpentIn (self, xHand, false);
}

// vr_enemyguns.qc:536
void VR_BurstRound (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BurstRound);
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	// wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// QVR: heard (vr_stealth.qc)
	qc::VR_Stealth_Shot (G->self, WID_GRUNTGUN);
	float t0 = qc::VRGetWeaponClip (game::self (), xHand) - 1.0f;
	qc::VRSetWeaponClip (game::self (), xHand, t0);
	qc::player_shot1 (game::self (), xHand);
	qc::VR_FireBurstRound (xHand);
	qc::updateAmmoCounters (game::self ());
	if (qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)
	{
		qc::VR_EnemyGun_Spent (game::self (), xHand);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		t0 = qc::VR_GetBurstLeft (game::self (), xHand);
		float t90 = qc::VRGetWeaponClip (game::self (), xHand);
		bi::dprint (bi::sprintf (qstr::burst_round_hand_g_g_more, xHand, t0, t90, G->time));
	}
}

// vr_enemyguns.qc:558
void VR_EnemyGuns_Frame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_Frame);
	// AD support: a flamethrower's stream ending (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Frame (game::self (), xHand);
	float left = qc::VR_GetBurstLeft (game::self (), xHand);
	if (left < 1.0f)
	{
		return;
	}
	float t5 = E (G->self)->weapon2 * (xHand == qk::cVR_OffHand);
	if (((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + t5) != WID_GRUNTGUN) ||
	     (qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)) ||
	    E (G->self)->health <= 0.0f)
	{
		qc::VR_SetBurst (game::self (), xHand, 0.0f, 0.0f);
		return;
	}
	float t90 = qc::VR_GetBurstNext (game::self (), xHand);
	if (G->time < t90)
	{
		return;
	}
	// VR_SetBurst(xHand, left - 1, VR_GetBurstNext(xHand) + VR_BURST_INTERVAL);
	float t4 = left - 1.0f;
	float t91 = qc::VR_GetBurstNext (game::self (), xHand);
	qc::VR_SetBurst (game::self (), xHand, t4, t91 + 0.0799999982f);
	qc::VR_BurstRound (xHand);
}

// vr_enemyguns.qc:580
void VR_EnemyGun_Attack (float xHand, float xWeapon, float xAttackFinished, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Attack);
	// AD support (vr_ad_enemyguns.qc)
	if (qc::VR_ADGun_Attack (xHand, xWeapon, xAttackFinished, xOutAttackFinished) != 0.0f)
	{
		return;
	}
	if (qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)
	{
		if (G->time > xAttackFinished)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           qk::ATTN_NORM);
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			qc::VR_OneUse_SpentIn (game::self (), xHand, true); // its spent tell again (oneusecues)
			if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
			{
				int t90 = qc::VR_EnemyGun_Name (xWeapon).id ();
				bi::dprint (bi::sprintf (qstr::empty_click_hand_g_s_its, xHand, QF (t90)));
			}
		}
		return;
	}
	qc::RuneApplyBlackNoise (G->self);
	qc::SuperDamageSound (game::self ());
	if (xWeapon == WID_GRUNTGUN)
	{
		// VR_SetBurst(xHand, min(VR_BURST_ROUNDS, VRGetWeaponClip(xHand)) - 1, time + VR_BURST_INTERVAL);
		float t91 = qc::VRGetWeaponClip (game::self (), xHand);
		qc::VR_SetBurst (game::self (), xHand, qbi::min_ (qk::VR_BURST_ROUNDS, t91) - 1.0f, G->time + 0.0799999982f);
		qc::VR_BurstRound (xHand);
		float t92 = qc::RuneApplyHell (qk::VR_BURST_CYCLE, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t92));
		return;
	}
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	// wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// QVR: heard (vr_stealth.qc)
	qc::VR_Stealth_Shot (G->self, WID_GRUNTGUN);
	float t3 = qc::VRGetWeaponClip (game::self (), xHand) - 1.0f;
	qc::VRSetWeaponClip (game::self (), xHand, t3);
	qc::player_shot1 (game::self (), xHand);
	// (the enforcer's: the burst rifle's took the branch above)
	qc::VR_FireEnforcerRifle (game::self (), xHand);
	float t93 = qc::RuneApplyHell (0.300000012f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t93));
	qc::updateAmmoCounters (game::self ());
	if (qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)
	{
		qc::VR_EnemyGun_Spent (game::self (), xHand);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		t3 = qc::VR_EnemyGun_Name (xWeapon).bits ();
		bi::dprint (bi::sprintf (qstr::s_fired_hand_g_g_left, t3, xHand, qc::VRGetWeaponClip (game::self (), xHand)));
	}
}

// vr_enemyguns.qc:629
float VR_EnemyGun_Counter (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Counter);
	if (!QI (qc::VR_IsEnemyGun ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand)))))
	{
		return 0.0f;
	}
	qc::VRSetAmmoCounter (self, xHand, qc::VRGetWeaponClip (self, xHand));
	qc::VRSetWeaponClipSize (self, xHand, 0.0f);
	return 1.0f;
}

// vr_enemyguns.qc:641
void VR_EnemyGuns_Impulse (Ent self, float xOneLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_Impulse);
	float h = 0.0f;
	while (frame.turn () && (h < 2.0f))
	{
		float hand = h != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		if (!QI (qc::VR_IsEnemyGun (
		        (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand)))))
		{
		}
		else
		{
			if (xOneLeft != 0.0f)
			{
				qc::VRSetWeaponClip (self, hand, 1.0f);
				qc::updateAmmoCounters (self);
			}
			int ternary_77503 = hand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ();
			float t8 = qc::VR_EnemyGun_Name (
			               (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand)))
			               .bits ();
			float t9 = qc::VRGetWeaponClip (self, hand);
			float t90 = qc::WeaponIdToBaseClipSize (
			    (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand)));
			bi::bprint (
			    bi::sprintf (qstr::enemy_gun_s_hand_s_g, ternary_77503, t8, t9, t90, self->ammo_shells, self->ammo_cells));
		}
		h = h + 1.0f;
	}
}

// vr_enemyguns.qc:663
void VR_EnemyGuns_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_TakeNearest);
	int best = G->world.ofs ();
	float bestDist = 1000.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		if (qc::VR_IsEnemyGun (E (e)->weapon) && (qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist))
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
		bi::bprint (qstr::enemy_gun_none_lying_within_1000);
		return;
	}
	int t90 = qc::VR_EnemyGun_Name (E (best)->weapon).id ();
	bi::bprint (bi::sprintf (qstr::enemy_gun_taking_the_s_g,
	                         QF (t90),
	                         bestDist,
	                         E (QI (E (best)->weaponinst.bits ()))->wi_clip,
	                         hand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ()));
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
