// vr_armedgrunt_deathgun.cpp -- deathgun (his words 2026-12-04: "enemies immediately drop their weapon upon death, I think
// that should only happen for specific sudden deaths (e.g. hand/arm dismemberment, explosion death, gibbing). For the
// other deaths they should probably hold onto the gun for a bit, maybe fire a few final shots (even if wildly off the
// target, they're desperate and just firing), then let it go."), hand-written C++.
//
// An armed humanoid dying an ordinary death keeps its weapon (.vr_ag_prop) in its hand: its prop's think goes on placing
// it on the dying ragdoll's hand (VR_AG_PlaceProp: VR_AG_RagProp) for vr_agrunt_deathgun_hold_min.._max s, then lets
// go (VR_AG_DropHeld: the thrown weapon of every drop, its pickup, physics and ammo rules), sooner when the gun hits
// the floor hard, its gun hand is cut off, its body is gibbed or freed. A hand grabbing it from the dead hand takes it at
// once. Sudden deaths drop it at once, as before: an explosion (a blast's damage), a headshot or beheading (the ragdoll's
// collapse: no strength to hold), its gun hand already cut off, a tug over it, held still (the studios).
// With vr_agrunt_deathgun_shots_chance it squeezes off 1..vr_agrunt_deathgun_shots last shots as it falls: its gun's own
// shot (VR_AG_ShootProp, its clip spent, its damage on its account as any), its muzzle where its falling arm points
// pulled part way to its killer (less each shot), then off by up to vr_agrunt_deathgun_wild deg (half again wilder each
// shot). No aim drive on the ragdoll (no correction), no friend hold (desperate: it hits other monsters too). Never
// faster than its gun fires in your hand, never more than its clip holds (deathrof: Refire, ShotGap).
// A second weapon in its other hand drops at once (the off hand lets go first: the dying ragdoll holds no second grip).
// Server-side, from the game's random: the same in SP and MP, the same with the seed.
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_shared_world.hpp"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_ad.h"
#include "decls/vr.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_deathgun.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cvar.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"

#include <stdio.h>

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int HeadThink = 2570;
} // namespace fnum

namespace
{
using game::Ent;
namespace bi = game::bi;

constexpr float kRagGrace = 0.5f; // s: no ragdoll this long after death (gibbed, ragdolls off): it lets go
constexpr float kFloorHit = 260.0f; // u/s: its gun's speed lost in one frame, moving down, past the first moments: it lets go
constexpr float kFloorAfter = 0.3f; // s: ... not before this
constexpr float kMostSpeed = 600.0f; // u/s: the most its gun leaves its hand with
constexpr float kFirstShot = 0.15f; // s: its first last shot this soon after death at least ...
constexpr float kFirstSpread = 0.35f; // ... plus up to this
constexpr float kShotGap = 0.12f; // s: between its last shots at least ...
constexpr float kShotGapSpread = 0.3f; // ... plus up to this
constexpr int kMostBit = 23; // a part's bit in ragdolllimbs' float mask, exact up to here

// The weapon's ragdoll part (VR_AG_RagProp's .vr_ag_rb) cut off.
bool GunHandCut (Ent g, Ent p)
{
	QCPP_VM ();
	const int b = (int)E (p)->vr_ag_rb - 1;
	if (b < 0 || b > kMostBit || bi::isragdoll (g) == 0.0f)
	{
		return false;
	}
	return (((int)bi::ragdolllimbs (g, 2.0f) >> b) & 1) != 0;
}

// Why it drops its weapon at once as it dies (nullptr: an ordinary death, it holds on).
const char* SuddenWhy (Ent g, Ent p)
{
	QCPP_VM ();
	if (qvr::vr_agrunt_deathgun.value == 0.0f)
	{
		return "off";
	}
	const float cls = qc::VR_AG_Class (E (p)->weapon);
	if (E (p)->weapon <= 0.0f || cls == 0.0f) // (VR_AG_CLASS_FISTS)
	{
		return "its fists";
	}
	if (G->vr_hl_blast_depth > 0.0f) // (inside T_RadiusDamage: a blast killed it)
	{
		return "an explosion";
	}
	if (E (g)->vr_headless != 0.0f || E (g)->vr_death_hit == 1.0f) // (its ragdoll collapses: vr_box3d_ragdoll.cpp)
	{
		return "a headshot";
	}
	if (GunHandCut (g, p))
	{
		return "its gun arm cut off";
	}
	if (E (g)->vr_ag_tug_pl)
	{
		return "in a tug";
	}
	if (qc::VR_AG_Still (g) != 0.0f)
	{
		return "held still";
	}
	return nullptr;
}

// deathrof (his words 2026-12-04: "I still like the random shots and I like that they have inconsistent firing rates, but
// they should not exceed the maximum firing rate of the weapon. They should still respect the rules of the weapon."):
// the least time from a shot of its gun to the next, as the same gun's in your hand (weapons.cpp's attack_finished for
// it, no rune; the nailguns', thunderbolt's and laser cannon's frames 0.1 s; the burst rifle's rounds at most its
// rounds a cycle).
float Refire (Ent g, Ent p)
{
	QCPP_VM ();
	const float wid = E (p)->weapon;
	const float iv = qc::VR_AG_FireInterval (g, p); // (the plasma gun's; the thunderbolt's plasma balls)
	if (iv > 0.0f)
	{
		return iv;
	}
	switch ((int)wid)
	{
		case 4: // WID_SHOTGUN
			return 0.5f;
		case 5: // WID_SUPER_SHOTGUN (AD's widowmaker its own)
			return qc::AD_Widowmaker (g, E (p)->weaponinst) != 0.0f
			           ? qbi::max_ (0.02f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_refire))
			           : 0.7f;
		case 6: // WID_NAILGUN
		case 7: // WID_SUPER_NAILGUN
		case 11: // WID_LIGHTNING
		case 12: // WID_LASER_CANNON
			return 0.1f;
		case 8: // WID_GRENADE_LAUNCHER
		case 9: // WID_PROXIMITY_GUN
			return 0.6f;
		case 10: // WID_ROCKET_LAUNCHER
			return 0.8f;
		case 15: // WID_GRUNTGUN: VR_BURST_ROUNDS rounds VR_BURST_INTERVAL apart, a burst each VR_BURST_CYCLE
			return qbi::max_ (0.0799999982f, 0.5f / qbi::max_ (1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
		case 16: // WID_ENFRIFLE
			return 0.3f;
		case 29: // WID_NAILPISTOL
			return qbi::max_ (0.02f, qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown));
		case 30: // WID_FLAREGUN
			return qbi::max_ (0.05f, qbi::cvar_hget (G->cvarh_vr_flaregun_cooldown));
		case 31: // WID_REVOLVER
			return qbi::max_ (0.05f, qbi::cvar_hget (G->cvarh_vr_revolver_cooldown));
		default:
			break;
	}
	if (wid >= 20.0f && wid <= 28.0f) // (AD's soldiers' guns: their refire, a stream's rate)
	{
		const char* const what = qc::VR_AG_Stream (wid) != 0.0f ? "rate" : "refire";
		return qbi::max_ (0.05f, qc::VR_ADGun_Value (wid, game::Str::engine (what)));
	}
	return kShotGap;
}

// s from a last shot to its next: its gun's refire (deathgun's kShotGap if that is longer) plus up to kShotGapSpread at
// random (its uneven pace kept: before deathrof kShotGap plus the same random, sooner than a slow gun's refire). `more`:
// a shot to come (deathgunStats.slowed counts only those).
float ShotGap (Ent g, Ent p, bool more)
{
	QCPP_VM ();
	const float r = qbi::random () * kShotGapSpread;
	const float rf = Refire (g, p);
	if (more && kShotGap + r < rf - 0.001f)
	{
		qc::deathgunStats ().slowed++;
	}
	return qbi::max_ (kShotGap, rf) + r;
}

// Its first last shot: no sooner than its gun's refire after the gun's last shot as it lived (.vr_ag_kick_at).
float FirstShotAt (Ent g, Ent p, float at)
{
	QCPP_VM ();
	const float last = E (p)->vr_ag_kick_at;
	return last > 0.0f ? qbi::max_ (at, last + Refire (g, p)) : at;
}

// Its weapon fires its last shots (not a melee weapon, the grapple or the tool gun; loaded, or a replacement's own).
bool Shoots (Ent p)
{
	QCPP_VM ();
	const float wid = E (p)->weapon;
	const float cls = qc::VR_AG_Class (wid);
	if (cls == 0.0f || cls == 1.0f || wid == 1.0f || wid == 19.0f) // (VR_AG_CLASS_FISTS, _MELEE; WID_GRAPPLE, WID_TOOLGUN)
	{
		return false;
	}
	return E (p)->vr_ag_native != 0.0f ||
	       (E (p)->weaponinst && E (E (p)->weaponinst)->wi_clip >= qc::VR_AG_ShotRounds (p));
}

// Its gun's speed this frame (placed: from where it was as the frame began).
glm::vec3 GunVel (Ent p)
{
	QCPP_VM ();
	if (E (p)->vr_ag_was_n < 1.0f || G->frametime <= 0.0f)
	{
		return glm::vec3 (0.0f);
	}
	return (E (p)->origin - E (p)->vr_ag_was_o1) * (1.0f / G->frametime);
}

void Release (Ent g, Ent p, const char* why, glm::vec3 vel)
{
	QCPP_VM ();
	g.set (&qfields::vr_ag_dg_until, 0.0f);
	g.set (&qfields::vr_ag_dg_shots, 0.0f);
	if (E (g)->vr_ag_prop != p)
	{
		return;
	}
	const float sp = qbi::vlen (vel);
	if (sp > kMostSpeed)
	{
		vel = vel * (kMostSpeed / sp);
	}
	const float held = G->time - E (g)->vr_ag_dg_since;
	qc::VR_EnemyHeld_Scenery (qc::VR_AG_DropHeld (g, vel));
	qc::deathgunStats ().released++;
	qc::deathgunStats ().lastHeld = held;
	snprintf (qc::deathgunStats ().lastWhy, sizeof qc::deathgunStats ().lastWhy, "%s", why);
	Con_DPrintf ("deathgun: %s (entity %d) let go of its gun after %.2f s: %s\n",
	             g.str (&qfields::classname).c_str (),
	             NUM_FOR_EDICT (g.ed ()),
	             held,
	             why);
}

// A last shot, due: its muzzle where its falling arm points, part way to its killer, then wild.
void LastShot (Ent g, Ent p)
{
	QCPP_VM ();
	if (E (g)->vr_ag_dg_shots <= 0.0f || G->time < E (g)->vr_ag_dg_next)
	{
		return;
	}
	const Ent t = E (g)->enemy;
	if (!t || t == g || !Shoots (p))
	{
		g.set (&qfields::vr_ag_dg_shots, 0.0f); // (no one to fire at, or empty: no more)
		return;
	}
	if (!qc::VR_AG_LanceCharge (p)) // (Dwell's Crystal Lance: charged first, its hand still closed)
	{
		return;
	}
	qc::VR_AG_DrawnFrame (p); // (its gun as drawn on the ragdoll's hand: vr_ag_df_fw)
	glm::vec3 fw = qbi::normalize (G->vr_ag_df_fw);
	if (qbi::vlen (fw) < 0.5f)
	{
		bi::makevectors (E (p)->v_angle);
		fw = G->v_forward;
	}
	glm::vec3 m = qc::weaponmuzzle (p);
	if (qveq (m, E (p)->origin))
	{
		m = E (p)->origin + fw * 16.0f;
	}
	const glm::vec3 at = E (t)->origin + (E (t)->mins + E (t)->maxs) * 0.5f;
	const glm::vec3 to = qbi::normalize (at - m);
	const float i = E (g)->vr_ag_dg_fired;
	const float w = 0.5f / (1.0f + i); // (its killer's pull: half at first, less each shot)
	glm::vec3 dir = qbi::normalize (fw * (1.0f - w) + to * w);
	if (qbi::vlen (dir) < 0.5f) // (its arm pointing right away from its killer, the first shot's half pull: zero, which
	{ // VR_AG_ShootProp takes for no direction and aims at its target: its arm's own instead)
		dir = fw;
	}
	const float wild = qbi::max_ (0.0f, qvr::vr_agrunt_deathgun_wild.value) * (1.0f + 0.5f * i);
	if (wild > 0.0f)
	{
		glm::vec3 a = qc::VR_AG_Angles (dir);
		a.x = -a.x + qc::crandom () * wild; // (a view's pitch for makevectors)
		a.y = a.y + qc::crandom () * wild;
		bi::makevectors (a);
		dir = G->v_forward;
	}
	const float before = G->vr_ag_shots_fired;
	const float lastAt = E (p)->vr_ag_kick_at; // (its gun's last shot: deathrof's measure)
	const Ent oldself = G->self;
	G->vr_ag_rf_dir = dir;
	G->self = g;
	qc::agDyingShot () = true;
	qc::VR_AG_ShootProp (p);
	qc::agDyingShot () = false;
	G->self = oldself;
	G->vr_ag_rf_dir = glm::vec3 (0.0f);
	g.set (&qfields::vr_ag_dg_fired, i + 1.0f);
	g.set (&qfields::vr_ag_dg_shots, E (g)->vr_ag_dg_shots - 1.0f);
	g.set (&qfields::vr_ag_dg_next, G->time + ShotGap (g, p, E (g)->vr_ag_dg_shots > 0.0f && Shoots (p)));
	const float dc = qdot (dir, to);
	const float off = bi::atan2 (qbi::vlen (dir - to * dc), dc) * 57.2957802f;
	if (G->vr_ag_shots_fired > before)
	{
		const float rf = Refire (g, p);
		qc::deathgunStats ().lastRefire = rf;
		if (lastAt > 0.0f && rf > 0.0f)
		{
			const float ratio = (G->time - lastAt) / rf;
			qc::deathgunStats ().gaps++;
			qc::deathgunStats ().tooFast += ratio < 0.99f ? 1 : 0; // (a frame's float rounding aside)
			if (qc::deathgunStats ().leastRatio <= 0.0f || ratio < qc::deathgunStats ().leastRatio)
			{
				qc::deathgunStats ().leastRatio = ratio;
			}
		}
		qc::deathgunStats ().shots++;
		qc::deathgunStats ().lastOff = off;
		qc::deathgunStats ().mostOff = qbi::max_ (qc::deathgunStats ().mostOff, off);
	}
	else
	{
		qc::deathgunStats ().heldBack++;
	}
	Con_DPrintf ("deathgun: %s (entity %d) last shot %.0f %s, %.0f deg off its %s\n",
	             g.str (&qfields::classname).c_str (),
	             NUM_FOR_EDICT (g.ed ()),
	             i + 1.0f,
	             G->vr_ag_shots_fired > before ? "fired" : "held back",
	             off,
	             t.str (&qfields::classname).c_str ());
}
} // namespace

namespace qc
{

qvr::seat::SharedWorld<DeathGunStats, qvr::seat::Replication::Authoritative> deathgunStatsStorage {"last shot stats"};
DeathGunStats& deathgunStats ()
{
	return deathgunStatsStorage.get ();
} // (the tests' measures: test 271, vr_armedgrunt_deathgun_test.cpp)
qvr::seat::SharedWorld<bool, qvr::seat::Replication::Authoritative> agDyingShotStorage {"dying context"};
bool& agDyingShot ()
{
	return agDyingShotStorage.get ();
} // (a last shot being fired: VR_AG_ShootProp holds none back for a friend in its line)
// Called by VR_AG_Dying as it dies: TRUE, it holds on to its weapon (not dropped now); FALSE, it drops it at once.
bool VR_AG_DeathGunBegin (Ent g)
{
	QCPP_VM ();
	g.set (&qfields::vr_ag_dg_until, 0.0f);
	g.set (&qfields::vr_ag_dg_shots, 0.0f);
	const Ent p = E (g)->vr_ag_prop;
	if (!p || !E (g)->vr_ag)
	{
		return false;
	}
	if (const char* why = SuddenWhy (g, p))
	{
		deathgunStats ().atOnce++;
		snprintf (deathgunStats ().lastWhy, sizeof deathgunStats ().lastWhy, "%s", why);
		Con_DPrintf ("deathgun: %s (entity %d) dropped its gun at once: %s\n",
		             g.str (&qfields::classname).c_str (),
		             NUM_FOR_EDICT (g.ed ()),
		             why);
		return false;
	}
	// (its spare rounds into its pockets now, as VR_AG_DropHeld would: its pack drops before its hand lets go)
	qc::VR_AG_Pocket (g, E (p)->weapon, E (p)->weaponflags, E (g)->vr_ag_reserve);
	g.set (&qfields::vr_ag_reserve, 0.0f);
	const float lo = qbi::max_ (0.0f, qvr::vr_agrunt_deathgun_hold_min.value);
	const float hi = qbi::max_ (lo, qvr::vr_agrunt_deathgun_hold_max.value);
	float until = G->time + lo + (hi - lo) * qbi::random ();
	float shots = 0.0f;
	// (deaths2, his words 2026-12-04: "most of the times they should shoot a few times while flailing": a death by shotgun
	// pellets, nails or lightning (combat.cpp VR_Ragdoll_NoteDeathBlow's kinds 1, 2, 4: the staggering deaths) times
	// vr_agrunt_deathgun_shots_hit, at most 1.)
	float chance = qvr::vr_agrunt_deathgun_shots_chance.value;
	const float kind = E (g)->vr_death_kind;
	if (kind == 1.0f || kind == 2.0f || kind == 4.0f)
	{
		chance = qbi::min_ (1.0f, chance * qbi::max_ (0.0f, qvr::vr_agrunt_deathgun_shots_hit.value));
	}
	if (qbi::random () < chance && Shoots (p))
	{
		const float most = qbi::max_ (1.0f, qbi::floor (qvr::vr_agrunt_deathgun_shots.value));
		shots = qbi::min_ (most, 1.0f + qbi::floor (qbi::random () * most));
		// (deathrof: never more than its clip holds; the super shotgun's shot two shells, as yours, a flamer's two rounds)
		const float dwell = qc::VR_AG_DwellVariant (p);
		const float perShot = dwell != 0.0f ? qc::VR_AG_ShotRounds (p)
		                      : E (p)->weapon == 5.0f || qc::VR_AG_Stream (E (p)->weapon) != 0.0f
		                          ? 2.0f
		                          : 1.0f;
		const float inClip = qbi::max_ (1.0f, qbi::floor (E (E (p)->weaponinst)->wi_clip / perShot));
		if (E (p)->vr_ag_native == 0.0f && shots > inClip)
		{
			shots = inClip;
			deathgunStats ().capped++;
		}
		const float first = FirstShotAt (g, p, G->time + kFirstShot + qbi::random () * kFirstSpread);
		g.set (&qfields::vr_ag_dg_next, first);
		const float charge = dwell == 2.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge)) : 0.0f;
		const float gap = qbi::max_ (kShotGap, Refire (g, p)) + kShotGapSpread + charge; // (ShotGap's longest)
		until = qbi::max_ (until, first + shots * gap + 0.1f); // (its shots before it lets go)
	}
	g.set (&qfields::vr_ag_dg_since, G->time);
	g.set (&qfields::vr_ag_dg_until, until);
	g.set (&qfields::vr_ag_dg_shots, shots);
	g.set (&qfields::vr_ag_dg_fired, 0.0f);
	deathgunStats ().holds++;
	deathgunStats ().lastShots = (int)shots;
	Con_DPrintf ("deathgun: %s (entity %d) holds its %s dying: %.2f s, %.0f last shots\n",
	             g.str (&qfields::classname).c_str (),
	             NUM_FOR_EDICT (g.ed ()),
	             p.str (&qfields::netname).c_str (),
	             until - G->time,
	             shots);
	return true;
}

// Its weapon's think while its holder is dead: TRUE, handled (held on its dying hand, a last shot, or let go now);
// FALSE, not holding it (its think removes it, as before).
bool VR_AG_DeathGunFrame (Ent g, Ent p)
{
	QCPP_VM ();
	if (E (g)->vr_ag_dg_until <= 0.0f || E (g)->vr_ag_prop != p)
	{
		return false;
	}
	if (E (g)->health > 0.0f)
	{
		// infectdog: its body rose again as it died (an infected one's turn: MG3_Infected_DropWeapon's VR_AG_Dying
		// began the hold): no dying hand to hold it, dropped now (it was removed with nothing dropped)
		Release (g, p, "its body rose again", glm::vec3 (0.0f));
		return true;
	}
	const float since = G->time - E (g)->vr_ag_dg_since;
	const bool rag = bi::isragdoll (g) != 0.0f;
	const glm::vec3 wasVel = E (p)->vr_ag_was_n >= 2.0f && G->frametime > 0.0f
	                             ? (E (p)->vr_ag_was_o1 - E (p)->vr_ag_was_o2) * (1.0f / G->frametime)
	                             : glm::vec3 (0.0f);
	if (qc::VR_AG_Freed (g) != 0.0f || !E (g)->modelindex)
	{
		Release (g, p, "its body gone", wasVel);
		return true;
	}
	if (E (g)->think.num () == game::Fn (fnum::HeadThink).num () ||
	    E (g)->movetype == 10.0f) // (ThrowHead: its head now; MOVETYPE_BOUNCE)
	{
		Release (g, p, "gibbed", wasVel);
		return true;
	}
	if (!rag && since > kRagGrace)
	{
		Release (g, p, "no ragdoll (gibbed)", wasVel);
		return true;
	}
	if (GunHandCut (g, p))
	{
		Release (g, p, "its gun arm cut off", wasVel);
		return true;
	}
	if (G->time >= E (g)->vr_ag_dg_until)
	{
		Release (g, p, "its hand let go", wasVel);
		return true;
	}
	p.set (&qfields::nextthink, G->time);
	qc::VR_AG_PlaceProp (g, p);
	const glm::vec3 vel = GunVel (p);
	if (since > kFloorAfter && vel.z > wasVel.z && wasVel.z < -80.0f &&
	    qbi::vlen (wasVel) - qbi::vlen (vel) > kFloorHit && E (g)->vr_ag_dg_shots <= 0.0f)
	{
		Release (g, p, "it hit the floor", vel);
		return true;
	}
	LastShot (g, p);
	return true;
}

// A hand grabbing its weapon from its dead hand: into that hand at once (VR_AG_Yank's catch, with no clatter or grunt).
void VR_AG_DeathGunGrab (Ent g, Ent p, Ent pl, float h)
{
	QCPP_VM ();
	if (E (g)->vr_ag_prop != p)
	{
		return;
	}
	g.set (&qfields::vr_ag_dg_until, 0.0f);
	g.set (&qfields::vr_ag_dg_shots, 0.0f);
	bi::setorigin (p, h == qk::cVR_OffHand ? E (pl)->offhandpos : E (pl)->handpos);
	const Ent w = qc::VR_AG_DropHeld (g, glm::vec3 (0.0f));
	if (!w)
	{
		return;
	}
	w.set (&qfields::handtouch_ent, pl);
	w.set (&qfields::handtouch_hand, h);
	const float catching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	qc::wpnthrow_handtouch_ent (w);
	G->forcegrabCatching = catching;
	deathgunStats ().grabbed++;
	Con_DPrintf ("deathgun: %s's gun taken from its dead hand by %s\n",
	             g.str (&qfields::classname).c_str (),
	             pl.str (&qfields::netname).c_str ());
}

} // namespace qc
