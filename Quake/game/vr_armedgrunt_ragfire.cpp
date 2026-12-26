// vr_armedgrunt_ragfire.cpp -- the game code of QuakeC's vr_armedgrunt_ragfire.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_shared_world.hpp"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/weapons.h"
#include "decls/frikbot.h"
#include "gview/vr_armedgrunt_ragfire.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/tunables/vr_tunables_agrunt.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AG_RagFireGun = 20312;
constexpr int VR_AG_RagFireInterval = 20313;
constexpr int VR_AG_RagFire = 20314;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm not_driven {71964}; // "not driven"
constexpr game::StrImm on {58909}; // "on"
constexpr game::StrImm ragfire_s_fired_as_a_ragdoll {71965}; // "ragfire: %s fired as a ragdoll (%s), its gun %.1f deg off..."
constexpr game::StrImm ragfire_s_pointing_0f_deg_off {71963}; // "ragfire: %s pointing %.0f deg off its target (arm reach %..."
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
constexpr float kCorrNear = 8.0f; // deg: its aim's correction learns fully while its gun is this near its target,
constexpr float kCorrFar = 20.0f; // ... not at all past this (it lets go of it instead)
} // namespace

namespace qc
{

qvr::seat::SharedWorld<RagFireStats, qvr::seat::Replication::Authoritative> ragfireStatsStorage {"ragdoll observations"};
RagFireStats& ragfireStats ()
{
	return ragfireStatsStorage.get ();
} // (the tests' measures: test 248, vr_armedgrunt_ragaim_test.cpp)

// vr_armedgrunt_ragfire.qc:36
float VR_AG_RagFireGun (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RagFireGun);
	float t1 = F (87330); // (read before written on a path: the VM's slot)
	float wid, t0;
	int inst;
	// if(!p)
	if (!p)
	{
		// return FALSE;
		return 0.0f;
	}
	// float wid = p.weapon;
	wid = E (p)->weapon;
	// ragfire2 (night): every ranged gun by default (vr_agrunt_ragfire_guns 2; 1 without the launchers, whose blast
	// check VR_AG_ShootProp keeps); never a melee weapon, fists, the grapple or the tool gun; 0 the old light guns below.
	const float guns = qvr::vr_agrunt_ragfire_guns.value;
	if (guns >= 1.0f)
	{
		const float cls = qc::VR_AG_Class (wid);
		if (cls == 0.0f || cls == 1.0f || wid == 1.0f || wid == 19.0f) // (VR_AG_CLASS_FISTS, _MELEE; WID_GRAPPLE, WID_TOOLGUN)
		{
			return 0.0f;
		}
		return cls != 3.0f || guns >= 2.0f ? 1.0f : 0.0f; // (VR_AG_CLASS_EXPLOSIVE)
	}
	// entity inst = p.weaponinst;
	inst = E (p)->weaponinst.ofs ();
	// if(inst && inst.wi_dwvar && DW_VariantFor(wid) == inst.wi_dwvar)
	t0 = QF (inst) && E (inst)->wi_dwvar;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::DW_VariantFor (wid);
		t1 = F (OFS_RETURN) == E (inst)->wi_dwvar;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return wid == WID_SHOTGUN || wid == WID_NAILGUN || wid == WID_NAILPISTOL || wid == WID_REVOLVER ||
	t0 = (wid == 4.0f) || (wid == 6.0f);
	t0 = t0 || (wid == 29.0f);
	t0 = t0 || (wid == 31.0f);
	// wid == WID_GRUNTGUN || wid == WID_ENFRIFLE;
	t0 = t0 || (wid == 15.0f);
	return t0 || (wid == 16.0f);
}

// groundshots: a pistol's own share of the rate (a revolver's or a nail pistol's: one shot, then a pause; slower, it
// mostly fired once a knockdown).
static bool RagFireIsPistol (Ent p)
{
	return E (p)->weapon == 29.0f || E (p)->weapon == 31.0f; // (WID_NAILPISTOL, WID_REVOLVER)
}
static float RagFirePistol (Ent p)
{
	return RagFireIsPistol (p) ? qbi::max_ (0.05f, qvr::vr_agrunt_ragfire_pistol.value) : 1.0f;
}

// groundshots: how much longer one whose pistol fires as it lies stays down (VR_KD_DownScale); 1 anyone else.
float VR_AG_RagFireTime (Ent g_)
{
	QCPP_VM ();
	const Ent p = E (g_)->vr_ag_prop;
	const bool fires = p && RagFireIsPistol (p) && qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire) != 0.0f &&
	                   VR_AG_RagFireGun (p) != 0.0f;
	return fires ? qbi::max_ (0.05f, qvr::vr_agrunt_ragfire_time.value) : 1.0f;
}

// vr_armedgrunt_ragfire.qc:53 (ragrate: the held weapon's own standing rate, times vr_agrunt_ragfire_rate)
// How long its gun waits after a shot as a ragdoll: what the standing armed humanoid waits, divided by the rate (0.75:
// a bit slower than standing). A burst gun (the nailgun, the nail pistol: VR_AG_CLASS_AUTO) fires its animation's frames
// (0.1 s, or the gun's own refire: the plasma gun) five to a burst, then pauses; any other gun one shot, then the pause.
// The pause is the standing one: (1 + random()) / its fire rate (VR_AGAI_AttackFinished), jitter and all. `first`: the
// shot after it became a ragdoll, one pause on.
float VR_AG_RagFireInterval (int g_, int p, float first)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RagFireInterval);
	float rate, iv, fr;
	rate = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_rate)) * RagFirePistol (Ent (p));
	if (first == 0.0f && qc::VR_AG_FireClass (Ent (p)) == 4.0f && (int)(E (g_)->vr_ag_rf_shots + 1.0f) % 5 != 0)
	{
		iv = qc::VR_AG_FireInterval (game::self (), Ent (p));
		if (iv <= 0.0f)
		{
			iv = 0.100000001f;
		}
		return iv / rate;
	}
	{
		const SelfScope selfScope {Ent (g_)};
		fr = qc::VR_AGAI_FireRate (game::self ());
	}
	return (1.0f + qbi::random ()) / fr / rate;
}

namespace
{
// ragfire2 (night): an empty gun reloads lying (the super shotgun's, the launchers' one or two rounds: they fired once a
// knockdown before): its clip filled from its reserve, no animation; returns the time it takes (VR_AG_ReloadTime, the
// standing one's, times vr_agrunt_ragfire_reload), -1 when it can't (nothing in reserve, or the setting 0).
float RagReload (Ent g_, Ent p)
{
	QCPP_VM ();
	const float rl = qvr::vr_agrunt_ragfire_reload.value;
	const Ent inst = E (p)->weaponinst;
	const float n = qbi::min_ (qc::VR_AG_ClipOf (g_, E (p)->weapon, inst) - E (inst)->wi_clip, E (g_)->vr_ag_reserve);
	if (rl <= 0.0f || n < 1.0f)
	{
		return -1.0f;
	}
	inst.set (&qfields::wi_clip, E (inst)->wi_clip + n);
	g_.set (&qfields::vr_ag_reserve, E (g_)->vr_ag_reserve - n);
	g_.set (&qfields::vr_ag_reloads, E (g_)->vr_ag_reloads + 1.0f);
	qc::sound (g_, G->TRUE_, qstr::weapons_lock4_wav, 1.0f, G->TRUE_); // (as its standing reload's click)
	ragfireStats ().reloads++;
	return rl * qc::VR_AG_ReloadTime (g_);
}

// ghostgun: down this long (since it fell or last staggered), it fires no more (vr_agrunt_ragfire_downmax; 0 none).
bool RagFireDownTooLong (Ent g_)
{
	QCPP_VM ();
	const float most = qvr::vr_agrunt_ragfire_downmax.value;
	return most > 0.0f && G->time - E (g_)->vr_kd_since >= most;
}
} // namespace

// ghostgun (his flat notes 2026-12-03: "I could not see any weapon in his hands, yet he kept facing me and shooting"):
// the weapon it would fire lying is one it holds, drawn: its own (owner), in its hand (VR_AG_EF_HELD, what the client
// draws on the hand), seen (a model: not stashed while its holder waits, not faded out). Its record, vr_ag_prop, is
// already its holder's (VR_AG_RagFire): a disarm, a drop or a grab clears that (VR_AG_DropHeld).
bool VR_AG_RagFireHolds (Ent g_, Ent p)
{
	QCPP_VM ();
	if (!p || E (p)->owner != g_ || ((int)E (p)->effects & (int)qk::VR_AG_EF_HELD) == 0)
	{
		return false;
	}
	const float a = E (p)->alpha;
	return E (p)->modelindex > 0.0f && (a == 0.0f || a >= 0.5f);
}

// ghostgun: an armed humanoid down past vr_agrunt_ragfire_downmax gets up, whatever kept it down: its knockdown's
// think given back if another took it (an AI's th_run set on its ragdoll: HuntTarget's, now kept off a knocked-down
// one) and its get-up due now. A hand holding it, or a tug over its weapon, keeps it (their own limits); once its
// get-up has begun (.vr_kd_rise) the knockdown's own rules finish it (vr_knockdown_getup_force: forced up where it lies).
// Called from its weapon's think (VR_AG_PropThink) every frame it is down.
void VR_AG_DownWatch (Ent g_)
{
	QCPP_VM ();
	if (E (g_)->vr_knockdown != 1.0f || E (g_)->health <= 0.0f || !RagFireDownTooLong (g_))
	{
		return;
	}
	if (E (g_)->vr_ag_tug_pl || qc::VR_Knockdown_Held (g_) != 0.0f)
	{
		return;
	}
	const bool lost = E (g_)->think.num () != G->VR_Knockdown_Think.num ();
	const bool due = E (g_)->vr_kd_rise != 0.0f || E (g_)->vr_kd_until <= G->time;
	if (!lost && due && E (g_)->nextthink > 0.0f && E (g_)->nextthink <= G->time + 1.0f)
	{
		return; // (its get-up due and its think coming: the knockdown's own)
	}
	g_.set (&qfields::think, G->VR_Knockdown_Think);
	g_.set (&qfields::nextthink, G->time);
	if (E (g_)->vr_kd_rise == 0.0f)
	{
		g_.set (&qfields::vr_kd_until, G->time);
	}
	ragfireStats ().forced++;
	if (lost)
	{
		ragfireStats ().thinkLost++;
	}
	Con_DPrintf ("ragfire: %s (entity %d) down %.1f s: its get-up forced (vr_agrunt_ragfire_downmax %.1f)%s\n",
	             g_.str (&qfields::classname).c_str (),
	             NUM_FOR_EDICT (g_.ed ()),
	             G->time - E (g_)->vr_kd_since,
	             qvr::vr_agrunt_ragfire_downmax.value,
	             lost ? ", its knockdown's think lost" : "");
}

// vr_armedgrunt_ragfire.qc:60
void VR_AG_RagFire (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RagFire);
	float t12 = F (87330); // (read before written on a path: the VM's slot)
	float reach, aimed, c, ang, blocked, steer, err, before;
	int t, oldself, ternary_77531, ternary_77548, ternary_77549, t0;
	glm::vec3 at, fw, m, to, corr, want, barrel, ternary, dir, k, ternary_77540, a, v0, v1;
	// if(g.vr_ag_prop != p || g.health <= 0 || !isragdoll(g) || g.vr_kd_rise || g.vr_ag_tug_pl || !VR_AG_RagFireGun(p))
	t0 = QI (E (g_)->vr_ag_prop != p);
	if (!t0)
	{
		t12 = E (g_)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t12);
	if (!t0)
	{
		t12 = !bi::isragdoll (g_);
	}
	t0 = QI (QF (t0) || t12);
	t0 = QI (QF (t0) || E (g_)->vr_kd_rise);
	t12 = E (g_)->vr_ag_tug_pl.bits ();
	t0 = QI (QF (t0) || t12);
	if (!t0)
	{
		t12 = !qc::VR_AG_RagFireGun (p);
	}
	if (QF (t0) || t12)
	{
		// return;
		return;
	}
	// ghostgun: no shot from a weapon it does not hold drawn, and none once it has been down too long (it gets up:
	// VR_AG_DownWatch)
	if (!VR_AG_RagFireHolds (g_, p))
	{
		if (G->time >= E (g_)->vr_ag_rf_next)
		{
			ragfireStats ().unheld++;
			g_.set (&qfields::vr_ag_rf_next, G->time + 0.25f); // (looked at again soon)
		}
		return;
	}
	const int num = NUM_FOR_EDICT (g_.ed ());
	edict_t* const holder = qvr::box3d::ragdollHolder (num);
	if ((!holder && RagFireDownTooLong (g_)) ||
	    (!qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_held) && (holder || qc::VR_Knockdown_Held (g_))))
		return;
	t = holder ? EDICT_TO_PROG (holder) : E (g_)->enemy.ofs ();
	if (!t || E (t)->health <= 0.f || !E (t)->takedamage)
		return;
	// if(g.vr_ag_rf_since != g.vr_kd_since || !g.vr_ag_rf_next)
	t12 = E (g_)->vr_kd_since;
	t0 = QI (E (g_)->vr_ag_rf_since != t12);
	if (!t0)
	{
		t12 = !E (g_)->vr_ag_rf_next;
	}
	if (QF (t0) || t12)
	{
		// g.vr_ag_rf_since = g.vr_kd_since; // (a new ragdoll: its first shot an interval on)
		g_.set (&qfields::vr_ag_rf_since, E (g_)->vr_kd_since);
		// (ragfire2 night: its first shot soon, vr_agrunt_ragfire_first plus up to as much again; it was one standing
		// pause, 1-2 s, on top of its arm coming round: "they struggle too much to aim at the player and fire")
		const float soon = qbi::max_ (0.0f, qvr::vr_agrunt_ragfire_first.value) / RagFirePistol (p);
		g_.set (&qfields::vr_ag_rf_next, G->time + soon * (holder ? 0.65f : 1.f) * (1.0f + qbi::random ()));
		// g.vr_ag_rf_corr = '0 0 0';
		g_.set (&qfields::vr_ag_rf_corr, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = g;
	G->self = g_;
	// vector at = VR_AG_AimPoint(); // (its target's chest, as its standing shots')
	// At arm's length, track the holder's chest directly. Standing aim lags movement and can
	// choose an exposed point on somebody else when another player is the AI's current enemy.
	at = holder ? E (t)->origin + E (t)->view_ofs * 0.4f : qc::VR_AG_AimPoint (game::self ());
	// self = oldself;
	G->self = Ent (oldself);
	// VR_AG_DrawnFrame(p); // (its gun as drawn on the ragdoll's hand: vr_ag_df_fw)
	qc::VR_AG_DrawnFrame (p);
	// vector fw = normalize(vr_ag_df_fw);
	fw = qbi::normalize (G->vr_ag_df_fw);
	// vector m = weaponmuzzle(p);
	m = qc::weaponmuzzle (p);
	// if(m == p.origin)
	if (qveq (m, E (p)->origin))
	{
		// m = p.origin + fw * 16;
		m = E (p)->origin + (fw * 16.0f);
	}
	// vector to = normalize(at - m);
	to = qbi::normalize (at - m);
	// float reach = cvar_hget(cvarh_vr_agrunt_ragfire_aim);
	reach = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_aim);
	// float aimed = 0;
	aimed = 0.0f;
	// float c = fw * to;
	c = qdot (fw, to);
	// float ang = atan2(vlen(to - fw * c), c) * 57.29578;
	ang = bi::atan2 (qbi::vlen (to - (fw * c)), c) * 57.2957802f;
	// if(reach > 0)
	if (reach > 0.0f)
	{
		// vector corr = g.vr_ag_rf_corr + (to - fw) * min(1, VR_AG_RF_CORR_RATE * frametime);
		// (ragfirespring: its correction learns at vr_agrunt_ragfire_corr per s (was VR_AG_RF_CORR_RATE, 3) and only while
		// its gun is near its target (within kCorrNear, none past kCorrFar): measured, learning while its arm swung round wound it up and drove the
		// gun past its aim, then slowly off it (an enforcer's 10 deg drifting to 40 over 2 s); far off, it lets go of it
		// as fast (a new way to you: the old miss no longer its)
		v0 = E (g_)->vr_ag_rf_corr;
		const float learn = qbi::min_ (1.0f, qbi::max_ (0.0f, qvr::vr_agrunt_ragfire_corr.value) * G->frametime);
		const float nearBy = qbi::min_ (1.0f, qbi::max_ (0.0f, (kCorrFar - ang) / (kCorrFar - kCorrNear))); // (eased: no switch)
		v1 = (to - fw) * (learn * nearBy) - v0 * (learn * (1.0f - nearBy));
		corr = v0 + v1;
		// if(vlen(corr) > VR_AG_RF_CORR_MOST)
		if (qbi::vlen (corr) > G->VR_MELEE_POMMEL_SWORD_)
		{
			// corr = normalize(corr) * VR_AG_RF_CORR_MOST;
			corr = qbi::normalize (corr) * G->VR_MELEE_POMMEL_SWORD_;
		}
		// g.vr_ag_rf_corr = corr;
		g_.set (&qfields::vr_ag_rf_corr, corr);
		// vector want = normalize(to + corr);
		want = qbi::normalize (to + corr);
		// vector barrel = cvar_hget(cvarh_vr_agrunt_ragfire_wrist) ? fw : '0 0 0';
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_wrist) != 0.0f);
		if (t0)
		{
			ternary = fw;
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		barrel = ternary;
		// aimed = ragdollaim(g, m + want * vlen(at - m), VR_AG_RF_AIM_HOLD, p.origin, min(1, reach), barrel, t.origin + t.view_ofs);
		v0 = want * qbi::vlen (at - m);
		v0 = m + v0;
		// Near the edge of the firing cone the stock is still swinging into place.
		const float centered = qbi::min_ (10.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_cone));
		qvr::box3d::ragdollCheckBarrel (num, G->frametime, E (p)->origin, m, ang <= centered);
		aimed = qc::ragdollaim (g_,
		                        v0,
		                        G->VR_BLADE_FROM_CLUB_,
		                        E (p)->origin,
		                        qbi::min_ (1.0f, reach),
		                        barrel,
		                        E (t)->origin + E (t)->view_ofs);
	}
	// vr_ag_rf_ang = ang;
	G->vr_ag_rf_ang = ang;
	// vr_ag_rf_ang_at = time;
	G->vr_ag_rf_ang_at = G->time;
	// if(time < g.vr_ag_rf_next)
	if (G->time < E (g_)->vr_ag_rf_next)
	{
		// return;
		return;
	}
	// ragfire2 (night): empty, it reloads lying (the super shotgun's, the launchers' one or two rounds: they fired once
	// a knockdown before): its clip filled from its reserve as its shot comes due, the shot one reload time on
	// (VR_AG_ReloadTime, the standing one's, times vr_agrunt_ragfire_reload; 0: never lying, as before).
	if (!E (p)->vr_ag_native && E (E (p)->weaponinst)->wi_clip < qc::VR_AG_ShotRounds (p))
	{
		const float rl = RagReload (g_, p); // (knocked down with it empty)
		g_.set (&qfields::vr_ag_rf_next, G->time + (rl >= 0.0f ? rl : 0.5f)); // (nothing to load: looked at again later)
		return;
	}
	if (!qc::VR_AG_LanceCharge (p)) // (Dwell's Crystal Lance: charged first)
	{
		return;
	}
	// if(ang > cvar_hget(cvarh_vr_agrunt_ragfire_cone))
	const bool offCone = ang > qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_cone);
	// A rare flinch in a player's hands. The drawn barrel determines its direction.
	// Keep normal cooldown, reload, muzzle, obstruction and own-body checks.
	const bool panic = holder && offCone && qc::VR_AG_Class (p->weapon) != 3.f && qvr::box3d::ragdollPanicDue (num);
	if (offCone && !panic)
	{
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f);
		if (t0)
		{
			// p.netname, ang, aimed ? "on" : "not driven", p.origin, m, fw));
			if (aimed != 0.0f)
			{
				ternary_77531 = qstr::on.id ();
			}
			else
			{
				ternary_77531 = qstr::not_driven.id ();
			}
			qc::VR_AG_Log (game::Str (QI (
			    bi::sprintf (qstr::ragfire_s_pointing_0f_deg_off, E (p)->netname.bits (), ang, ternary_77531, E (p)->origin, m, fw)
			        .bits ())));
		}
		ragfireStats ().offCone++;
		// A struggling arm may only stay on target for a few frames.
		g_.set (&qfields::vr_ag_rf_next, G->time + (holder ? 0.05f : 0.1f));
		// return; // (pointing away: its arm still swinging round, or it can't)
		return;
	}
	// vr_ag_rf_asked = vr_ag_rf_asked + 1;
	G->vr_ag_rf_asked = G->vr_ag_rf_asked + 1.0f;
	// traceline(p.origin, m, TRUE, g);
	bi::traceline (E (p)->origin, m, G->TRUE_, g_);
	// float blocked = (trace_fraction < 1 || trace_startsolid);
	blocked = (G->trace_fraction < 1.0f) || G->trace_startsolid;
	// float steer = max(0, cvar_hget(cvarh_vr_agrunt_ragfire_steer));
	steer = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_steer));
	// vector dir = to;
	dir = panic ? fw : to;
	// if(ang > steer)
	if (!panic && ang > steer)
	{
		// k_x = fw_y * to_z - fw_z * to_y; // (fw x to: its turn towards the target)
		k.x = (fw.y * to.z) - (fw.z * to.y);
		// k_y = fw_z * to_x - fw_x * to_z;
		k.y = (fw.z * to.x) - (fw.x * to.z);
		// k_z = fw_x * to_y - fw_y * to_x;
		k.z = (fw.x * to.y) - (fw.y * to.x);
		// dir = vlen(k) > 0.001 ? normalize(VR_AG_Rotate(fw, normalize(k), steer)) : fw;
		t0 = QI (qbi::vlen (k) > 0.00100000005f);
		if (t0)
		{
			v0 = qbi::normalize (qc::VR_AG_Rotate (fw, qbi::normalize (k), steer));
			ternary_77540 = v0;
		}
		else
		{
			ternary_77540 = fw;
		}
		dir = ternary_77540;
	}
	// if(!blocked)
	if (!QI (blocked))
	{
		// traceline(m, m + dir * vlen(at - m), FALSE, g);
		v0 = dir * qbi::vlen (at - m);
		bi::traceline (m, m + v0, G->cVR_OffHand, g_);
		// blocked = (trace_fraction < 1 && trace_ent != t);
		blocked = (G->trace_fraction < 1.0f) && (G->trace_ent.ofs () != t);
	}
	// float err = max(0, cvar_hget(cvarh_vr_agrunt_ragfire_error));
	err = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_error));
	// if(err > 0)
	if (!blocked && err > 0.0f)
	{
		// vector a = VR_AG_Angles(dir);
		a = qc::VR_AG_Angles (dir);
		// a_x = -a_x + crandom() * err; // (a view's pitch for makevectors)
		t0 = QI (0.0f - a.x);
		t12 = qc::crandom () * err;
		a.x = QF (t0) + t12;
		// a_y = a_y + crandom() * err;
		t0 = QI (qc::crandom () * err);
		a.y = a.y + QF (t0);
		// makevectors(a);
		bi::makevectors (a);
		// dir = v_forward;
		dir = G->v_forward;
	}
	const bool ownBody = !blocked && qvr::box3d::ragdollBlocksShot (num, p.ed (), m, m + dir * qbi::vlen (at - m));
	if (ownBody)
		blocked = 1.f;
	// if(blocked)
	if (blocked != 0.0f)
	{
		// vr_ag_rf_blocked = vr_ag_rf_blocked + 1;
		G->vr_ag_rf_blocked = G->vr_ag_rf_blocked + 1.0f;
		ragfireStats ().blocked++;
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f)
			Con_Printf ("ragfire: shot held at %.2f: %s, %.0f degrees off\n",
			            G->time,
			            ownBody ? "its own body" : "the level or another in its way",
			            ang);
		// Recheck clearance as the barrel swings past the body.
		g_.set (&qfields::vr_ag_rf_next, G->time + (holder ? 0.05f : 0.1f));
		// return;
		return;
	}
	// float before = vr_ag_shots_fired;
	before = G->vr_ag_shots_fired;
	// vr_ag_rf_dir = dir;
	G->vr_ag_rf_dir = dir;
	// self = g;
	G->self = g_;
	// VR_AG_ShootProp(p);
	const Ent previous = E (g_)->enemy;
	if (holder)
		g_.set (&qfields::enemy, Ent (t));
	qc::VR_AG_ShootProp (p);
	if (holder && !g_.ed ()->free && E (g_)->enemy == Ent (t))
		g_.set (&qfields::enemy, previous);
	// self = oldself;
	G->self = Ent (oldself);
	// vr_ag_rf_dir = '0 0 0';
	G->vr_ag_rf_dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// g.vr_ag_rf_next = time + VR_AG_RagFireInterval(p);
	F (OFS_RETURN) = qc::VR_AG_RagFireInterval (g_.ofs (), p.ofs (), 0.0f);
	g_.set (&qfields::vr_ag_rf_next, G->time + F (OFS_RETURN));
	// (ragfire2 night: emptied, it reloads at once, lying: its next shot the reload time on if that is longer)
	if (!E (p)->vr_ag_native && E (E (p)->weaponinst)->wi_clip < qc::VR_AG_ShotRounds (p))
	{
		const float rl = RagReload (g_, p);
		if (rl >= 0.0f)
		{
			g_.set (&qfields::vr_ag_rf_next, qbi::max_ (E (g_)->vr_ag_rf_next, G->time + rl));
		}
	}
	// if(vr_ag_shots_fired > before)
	if (G->vr_ag_shots_fired > before)
	{
		if (panic && qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.f)
			Con_Printf ("ragfire: held panic shot %.0f degrees off\n", ang);
		// g.vr_ag_rf_shots = g.vr_ag_rf_shots + 1;
		g_.set (&qfields::vr_ag_rf_shots, E (g_)->vr_ag_rf_shots + 1.0f);
		// vr_ag_rf_fired = vr_ag_rf_fired + 1;
		G->vr_ag_rf_fired = G->vr_ag_rf_fired + 1.0f;
		// vr_ag_rf_shot_ang = ang;
		G->vr_ag_rf_shot_ang = ang;
		const float dc = qdot (dir, to);
		ragfireStats ().shotErr = bi::atan2 (qbi::vlen (dir - to * dc), dc) * 57.2957802f;
		ragfireStats ().shotGun = ang;
		// g.vr_kd_stagger ? "staggering" : VR_Knockdown_Held(g) ? "held" : "down", ang, t.classname, min(ang, steer)));
		if (E (g_)->vr_kd_stagger != 0.0f)
		{
			ternary_77548 = qstr::staggering.id ();
		}
		else
		{
			t0 = QI (qc::VR_Knockdown_Held (g_) != 0.0f);
			if (t0)
			{
				ternary_77549 = qstr::held.id ();
			}
			else
			{
				ternary_77549 = qstr::down.id ();
			}
			ternary_77548 = ternary_77549;
		}
		F (OFS_RETURN) = qbi::min_ (ang, steer);
		qc::VR_AG_Log (game::Str (QI (
		    bi::sprintf (qstr::ragfire_s_fired_as_a_ragdoll,
		                 E (p)->netname.bits (),
		                 ternary_77548,
		                 ang,
		                 E (t)->classname.bits (),
		                 F (OFS_RETURN))
		        .bits ())));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AG_RagFireGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_RagFireGun (Ent (I (OFS_PARM0)));
}
void VR_AG_RagFireInterval ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_RagFireInterval (I (OFS_PARM0), I (OFS_PARM1), F (OFS_PARM2));
}
void VR_AG_RagFire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_RagFire (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
