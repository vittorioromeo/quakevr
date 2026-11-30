// vr_enemyguns.cpp -- the game code of QuakeC's vr_enemyguns.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int particle2 = 67;
constexpr int pointcontents = 36;
constexpr int WriteVec3 = 273;
constexpr int vectoangles = 44;
constexpr int bodyshockdeath = 320;
constexpr int watershock = 78;
constexpr int bprint = 21;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_enemyguns.qc:41
void VR_EnemyGuns_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_Precache, 2);
	// precache_model("progs/v_gruntgun.mdl");
	I(OFS_PARM0) = QSTR(54131, "progs/v_gruntgun.mdl");
	QCPP_BUILTIN(240833, 1, 19); // precache_model
	// precache_model("progs/v_enfrifle.mdl");
	I(OFS_PARM0) = QSTR(54134, "progs/v_enfrifle.mdl");
	QCPP_BUILTIN(240835, 1, 19); // precache_model
	// precache_model("progs/laser.mdl");      // (the enforcer's own precache is only where enforcers are)
	I(OFS_PARM0) = QSTR(55587, "progs/laser.mdl");
	QCPP_BUILTIN(240837, 1, 19); // precache_model
	// precache_sound("soldier/sattck1.wav");  // the grunt's shot (id's shotgun: vr_grunt_burst 0)
	I(OFS_PARM0) = QSTR(55586, "soldier/sattck1.wav");
	QCPP_BUILTIN(240839, 1, 18); // precache_sound
	// precache_sound("vr/burst1.wav");        // a burst's round (Misc/quakevr/make_sounds.py)
	I(OFS_PARM0) = QSTR(58096, "vr/burst1.wav");
	QCPP_BUILTIN(240841, 1, 18); // precache_sound
	// precache_sound("vr/burst2.wav");
	I(OFS_PARM0) = QSTR(58097, "vr/burst2.wav");
	QCPP_BUILTIN(240843, 1, 18); // precache_sound
	// precache_sound("vr/burst3.wav");
	I(OFS_PARM0) = QSTR(58098, "vr/burst3.wav");
	QCPP_BUILTIN(240845, 1, 18); // precache_sound
	// precache_sound("enforcer/enfire.wav");  // the enforcer's laser, and where it hits
	I(OFS_PARM0) = QSTR(55589, "enforcer/enfire.wav");
	QCPP_BUILTIN(240847, 1, 18); // precache_sound
	// precache_sound("enforcer/enfstop.wav");
	I(OFS_PARM0) = QSTR(55590, "enforcer/enfstop.wav");
	QCPP_BUILTIN(240849, 1, 18); // precache_sound
	// precache_sound("misc/power.wav");       // a spent gun's crackle (VR_EnemyGun_Spent: the shocked corpses')
	I(OFS_PARM0) = QSTR(55499, "misc/power.wav");
	QCPP_BUILTIN(240851, 1, 18); // precache_sound
	// };
}

// vr_enemyguns.qc:55
float VR_IsEnemyGun (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsEnemyGun, 4);
	float t0;
	// return xWid == WID_GRUNTGUN || xWid == WID_ENFRIFLE || VR_IsADGun(xWid); // (AD support: AD's soldiers' guns)
	t0 = (xWid == 15.0f) || (xWid == 16.0f);
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::VR_IsADGun(xWid);
	}
	return t0 || F(OFS_RETURN);
}

// vr_enemyguns.qc:60
int VR_EnemyGun_Name (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Name, 2);
	bool t0;
	// if(VR_IsADGun(xWid))
	t0 = qc::VR_IsADGun(xWid) != 0.0f;
	if (t0)
	{
		// return VR_ADGun_Name(xWid); // AD support
		return qc::VR_ADGun_Name(xWid);
	}
	// if(xWid == WID_GRUNTGUN)
	if (xWid == 15.0f)
	{
		// return "Burst Rifle"; // (always, in your hands: VR_EnemyGun_Attack)
		return QSTR(54132, "Burst Rifle");
	}
	// return "enforcer's rifle";
	return QSTR(58099, "enforcer's rifle");
}

// vr_enemyguns.qc:74
int VR_BurstSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BurstSound, 1);
	float r;
	int ternary, ternary_77501;
	// float r = random();
	r = qbi::random();
	// return r < 0.34 ? "vr/burst1.wav" : r < 0.67 ? "vr/burst2.wav" : "vr/burst3.wav";
	if (r < 0.340000004f)
	{
		ternary = QSTR(58096, "vr/burst1.wav");
		return ternary;
	}
	if (r < 0.670000017f)
	{
		ternary_77501 = QSTR(58097, "vr/burst2.wav");
	}
	else
	{
		ternary_77501 = QSTR(58098, "vr/burst3.wav");
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_enemyguns.qc:82
float VR_GruntGun_ClipSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GruntGun_ClipSize, 2);
	// return max(VR_BURST_ROUNDS, rint(cvar_hget(cvarh_vr_gruntgun_ammo) / VR_BURST_ROUNDS) * VR_BURST_ROUNDS);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gruntgun_ammo);
	F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) / G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	return qbi::max_(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, F(OFS_RETURN) * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}

// vr_enemyguns.qc:86
float VR_GetBurstLeft (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GetBurstLeft, 2);
	const Ent self = game::self ();
	float ternary;
	// float(float xHand) VR_GetBurstLeft = { return xHand == cVR_OffHand ? self.vr_burst_left2 : self.vr_burst_left; };
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_burst_left2;
		return ternary;
	}
	ternary = self->vr_burst_left;
	return ternary;
}

// vr_enemyguns.qc:87
float VR_GetBurstNext (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GetBurstNext, 2);
	const Ent self = game::self ();
	float ternary;
	// float(float xHand) VR_GetBurstNext = { return xHand == cVR_OffHand ? self.vr_burst_next2 : self.vr_burst_next; };
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_burst_next2;
		return ternary;
	}
	ternary = self->vr_burst_next;
	return ternary;
}

// vr_enemyguns.qc:89
void VR_SetBurst (float xHand, float xLeft, float xNext)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SetBurst, 2);
	const Ent self = game::self ();
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_burst_left2 = xLeft;
		self.set (&qfields::vr_burst_left2, xLeft);
		// self.vr_burst_next2 = xNext;
		self.set (&qfields::vr_burst_next2, xNext);
		// };
		return;
	}
	// self.vr_burst_left = xLeft;
	self.set (&qfields::vr_burst_left, xLeft);
	// self.vr_burst_next = xNext;
	self.set (&qfields::vr_burst_next, xNext);
	// };
}

// vr_enemyguns.qc:116
float VR_EnemyWeapons_Capped (float xWid)
{
	const FnFrame frame (fnum::VR_EnemyWeapons_Capped, 2);
	float t0;
	// float(float xWid) VR_EnemyWeapons_Capped = { return VR_IsEnemyGun(xWid) || xWid == WID_CHAINSAW; };
	t0 = qc::VR_IsEnemyGun(xWid);
	return t0 || (xWid == 14.0f);
}

// vr_enemyguns.qc:121
float VR_EnemyWeapons_Counted (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_Counted, 2);
	float t0, t1;
	// return VR_EnemyWeapons_Capped(e.weapon) && e.weaponinst.vr_enemy_drop && !e.vr_drop_fade && !VR_AxeStick_Kept(e);
	t0 = qc::VR_EnemyWeapons_Capped(E(e)->weapon);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(e)->weaponinst)->vr_enemy_drop;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(e)->vr_drop_fade;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::VR_AxeStick_Kept(e);
	}
	return t0 && t1;
}

// vr_enemyguns.qc:127
float VR_EnemyWeapons_Spared (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_Spared, 3);
	float t1 = F(82835); // (read before written on a path: the VM's slot)
	int t0;
	// return e.carry_player != world || e.fg_state != 0 || vlen(e.velocity) > VR_DROPCAP_FLYING;
	t0 = QI(E(e)->carry_player != G->world);
	if (!t0)
	{
		t1 = E(e)->fg_state != 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = qbi::vlen(E(e)->velocity) > G->IID_ANTIGRAV_;
	}
	return QF(t0) || t1;
}

// vr_enemyguns.qc:132
void VR_EnemyWeapons_FadeThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_FadeThink, 7);
	const Ent self = game::self ();
	// self.alpha = min(1, max(0.01, 1 - (time - self.vr_drop_fade) / VR_DROPCAP_FADE)); // (a scenery one's: 1 before)
	F(OFS_RETURN) = qbi::max_(0.00999999978f, 1.0f - ((G->time - self->vr_drop_fade) / G->VR_RAGDOLL_LETGO_SPARE_));
	F(OFS_RETURN) = qbi::min_(1.0f, F(OFS_RETURN));
	self.set (&qfields::alpha, F(OFS_RETURN));
	// if(time >= self.vr_drop_fade + VR_DROPCAP_FADE)
	if (G->time >= (self->vr_drop_fade + G->VR_RAGDOLL_LETGO_SPARE_))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.nextthink = time + 0.02;
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// vr_enemyguns.qc:145
void VR_EnemyWeapons_Fade (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_Fade, 2);
	int t0;
	// VR_Saw_PropStop(e);
	qc::VR_Saw_PropStop(e);
	// e.vr_drop_fade = time;
	Ent (e).set (&qfields::vr_drop_fade, G->time);
	// e.handtouch = SUB_Null;
	Ent (e).set (&qfields::handtouch, G->SUB_Null);
	// e.touch = SUB_Null;
	Ent (e).set (&qfields::touch, G->SUB_Null);
	// e.flags = e.flags - (e.flags & FL_FORCEGRABBABLE);
	t0 = QI(E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_FORCEGRABBABLE_));
	Ent (e).set (&qfields::flags, QF(t0));
	// e.fg_state = 2; // (VR_Forcegrab_IsEligible: none)
	Ent (e).set (&qfields::fg_state, 2.0f);
	// e.alpha = 1;
	Ent (e).set (&qfields::alpha, 1.0f);
	// e.think = VR_EnemyWeapons_FadeThink;
	Ent (e).set (&qfields::think, G->VR_EnemyWeapons_FadeThink);
	// e.nextthink = time + 0.02;
	Ent (e).set (&qfields::nextthink, G->time + 0.0199999996f);
	// };
}

// vr_enemyguns.qc:165
int VR_EnemyHeld_Scenery (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyHeld_Scenery, 2);
	float t0;
	// if(w == world || cvar_hget(cvarh_vr_enemy_held_drops))
	if (w == G->world.ofs () || qbi::cvar_hget(G->cvarh_vr_enemy_held_drops))
	{
		// return w;
		return w;
	}
	// VR_Saw_PropStop(w);
	qc::VR_Saw_PropStop(w);
	// w.handtouch = SUB_Null;
	Ent (w).set (&qfields::handtouch, G->SUB_Null);
	// w.touch = SUB_Null;
	Ent (w).set (&qfields::touch, G->SUB_Null);
	// w.flags = w.flags - (w.flags & FL_FORCEGRABBABLE);
	t0 = E(w)->flags - (float)((int)E(w)->flags & (int)G->FL_FORCEGRABBABLE_);
	Ent (w).set (&qfields::flags, t0);
	// w.fg_state = 2; // (VR_Forcegrab_IsEligible: none)
	Ent (w).set (&qfields::fg_state, 2.0f);
	// w.vr_depleted = TRUE; // (no loot pillar)
	Ent (w).set (&qfields::vr_depleted, G->TRUE_);
	// w.vr_drop_fade = time + max(0, cvar_hget(cvarh_vr_enemy_held_drops_linger)); // (> 0: can't be taken, uncounted)
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_enemy_held_drops_linger);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	Ent (w).set (&qfields::vr_drop_fade, G->time + F(OFS_RETURN));
	// w.alpha = 1;
	Ent (w).set (&qfields::alpha, 1.0f);
	// w.think = VR_EnemyWeapons_FadeThink;
	Ent (w).set (&qfields::think, G->VR_EnemyWeapons_FadeThink);
	// w.nextthink = max(time + 0.02, w.vr_drop_fade);
	F(OFS_RETURN) = qbi::max_(G->time + 0.0199999996f, E(w)->vr_drop_fade);
	Ent (w).set (&qfields::nextthink, F(OFS_RETURN));
	// vr_held_scenery_n = vr_held_scenery_n + 1;
	G->vr_held_scenery_n = G->vr_held_scenery_n + 1.0f;
	// return w;
	return w;
}

// vr_enemyguns.qc:191
float VR_EnemyWeapons_MendFades ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_MendFades, 5);
	float t1 = F(82835); // (read before written on a path: the VM's slot)
	float n, t0;
	int e, next;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// entity next = find(e, classname, "thrown_weapon");
		next = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
		// if(e.vr_drop_fade > 0)
		if (E(e)->vr_drop_fade > 0.0f)
		{
			// if(time > e.vr_drop_fade + VR_DROPCAP_FADE + 1)
			if (G->time > ((E(e)->vr_drop_fade + G->VR_RAGDOLL_LETGO_SPARE_) + 1.0f))
			{
				// time - e.vr_drop_fade - VR_DROPCAP_FADE));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58101, "dropcap: %s's fade stalled %.1f s ago: removed\n"), E(e)->netname.bits (), (G->time - E(e)->vr_drop_fade) - G->VR_RAGDOLL_LETGO_SPARE_));
				// VR_Saw_PropStop(e);
				qc::VR_Saw_PropStop(e);
				// remove(e);
				QBUILTIN(qb::remove, e);
				// n = n + 1;
				n = n + 1.0f;
				// else if(e.think != VR_EnemyWeapons_FadeThink || e.nextthink <= 0)
			}
			else
			{
				t0 = E(e)->think != G->VR_EnemyWeapons_FadeThink;
				if (!QI(t0))
				{
					t1 = E(e)->nextthink <= 0.0f;
				}
				if (t0 || t1)
				{
					// dprint(sprintf("dropcap: %s's fade had stopped: on again\n", e.netname));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58102, "dropcap: %s's fade had stopped: on again\n"), E(e)->netname.bits ()));
					// e.think = VR_EnemyWeapons_FadeThink;
					Ent (e).set (&qfields::think, G->VR_EnemyWeapons_FadeThink);
					// e.nextthink = time + 0.02;
					t1 = QF(QCPP_ADDRESS(e, fld::nextthink, 241095));
					QCPP_STOREP(QI(t1), QI(G->time + 0.0199999996f));
					// n = n + 1;
					n = n + 1.0f;
				}
				// e = next;
			}
		}
		e = next;
	}
	// }
	// vr_dropcap_mended = vr_dropcap_mended + n;
	G->vr_dropcap_mended = G->vr_dropcap_mended + n;
	// return n;
	return n;
}

// vr_enemyguns.qc:225
float VR_EnemyWeapons_CountedIn (int e, float xArena)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_CountedIn, 2);
	float t1 = F(82835); // (read before written on a path: the VM's slot)
	float t0;
	// if(xArena) { return e.vr_monster_drop > 0 && !e.vr_drop_fade; }
	if (xArena != 0.0f)
	{
		t0 = E(e)->vr_monster_drop > 0.0f;
		if (QI(t0))
		{
			t1 = !E(e)->vr_drop_fade;
		}
		return t0 && t1;
	}
	// return VR_EnemyWeapons_Counted(e);
	return qc::VR_EnemyWeapons_Counted(e);
}

// vr_enemyguns.qc:233
void VR_EnemyWeapons_MakeRoom (int xNew)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyWeapons_MakeRoom, 1);
	float t1 = F(82835); // (read before written on a path: the VM's slot)
	float t2 = F(82845); // (read before written on a path: the VM's slot)
	float most, arena, n, first;
	int e, oldest;
	bool t0;
	// float most = VR_ARENA_GunMost();
	most = qc::VR_ARENA_GunMost();
	// float arena = most >= 0;
	arena = most >= 0.0f;
	// if(!arena)
	if (!QI(arena))
	{
		// most = cvar_hget(cvarh_vr_enemy_weapon_drop_max);
		most = qbi::cvar_hget(G->cvarh_vr_enemy_weapon_drop_max);
	}
	// if(most <= 0 || !VR_EnemyWeapons_CountedIn(xNew, arena))
	t0 = most <= 0.0f;
	if (!t0)
	{
		t1 = !qc::VR_EnemyWeapons_CountedIn(xNew, arena);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// VR_EnemyWeapons_MendFades();
	qc::VR_EnemyWeapons_MendFades();
	// float n = 0;
	n = 0.0f;
	// entity oldest = world;
	oldest = G->world.ofs ();
	// for(e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + VR_EnemyWeapons_CountedIn(e, arena);
		n = n + qc::VR_EnemyWeapons_CountedIn(e, arena);
		// if(e != xNew && VR_EnemyWeapons_CountedIn(e, arena) && !VR_EnemyWeapons_Spared(e) &&
		t0 = e != xNew && qc::VR_EnemyWeapons_CountedIn(e, arena);
		if (t0)
		{
			t1 = !qc::VR_EnemyWeapons_Spared(e);
		}
		t0 = t0 && t1;
		if (t0)
		{
			// (oldest == world || e.vr_drop_born < oldest.vr_drop_born))
			t1 = oldest == G->world.ofs ();
			if (!QI(t1))
			{
				t2 = E(e)->vr_drop_born < E(oldest)->vr_drop_born;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// oldest = e;
			oldest = e;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// float first = TRUE;
	first = G->TRUE_;
	// while(n > most)
	for (;;)
	{
		frame.loop (2);
		if (!(n > most)) break;
		// if(!first)
		if (!QI(first))
		{
			// oldest = world;
			oldest = G->world.ofs ();
			// for(e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// if(e != xNew && VR_EnemyWeapons_CountedIn(e, arena) && !VR_EnemyWeapons_Spared(e) &&
				t0 = e != xNew && qc::VR_EnemyWeapons_CountedIn(e, arena);
				if (t0)
				{
					t1 = !qc::VR_EnemyWeapons_Spared(e);
				}
				t0 = t0 && t1;
				if (t0)
				{
					// (oldest == world || e.vr_drop_born < oldest.vr_drop_born))
					t1 = oldest == G->world.ofs ();
					if (!QI(t1))
					{
						t2 = E(e)->vr_drop_born < E(oldest)->vr_drop_born;
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					// oldest = e;
					oldest = e;
				}
				// }
				e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			}
		}
		// first = FALSE;
		first = G->cVR_OffHand;
		// if(oldest == world)
		if (oldest == G->world.ofs ())
		{
			// return; // (all the rest spared: over the cap a moment)
			return;
		}
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("dropcap: the oldest %s (made at %.2f) fades away (%g lying about, the most %g)\n", oldest.netname,
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (t0)
		{
			// oldest.vr_drop_born, n, most));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58103, "dropcap: the oldest %s (made at %.2f) fades away (%g lying a..."), E(oldest)->netname.bits (), E(oldest)->vr_drop_born, n, most));
		}
		// VR_EnemyWeapons_Fade(oldest);
		qc::VR_EnemyWeapons_Fade(oldest);
		// n = n - 1;
		n = n - 1.0f;
	}
	// }
	// };
}

// vr_enemyguns.qc:289
void VR_DropEnemyGun (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropEnemyGun, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 from, at, vel, v0;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// vector from = self.origin + '0 0 8';
	from = self->origin + glm::vec3(0.0f, 0.0f, 8.0f);
	// vector at = self.origin + v_forward * 8 - v_right * 10 + '0 0 8';
	v0 = self->origin + (G->v_forward * 8.0f);
	at = (v0 - (G->v_right * 10.0f)) + glm::vec3(0.0f, 0.0f, 8.0f);
	// traceline(from, at, TRUE, self);
	QBUILTIN(qb::traceline, from, at, G->TRUE_, G->self);
	// at = trace_endpos + (from - trace_endpos) * 0.2 * (trace_fraction < 1);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float(G->trace_fraction < 1.0f));
	// vector vel = v_forward * 25 - v_right * 20 + v_right * (crandom() * 15) + '0 0 70';
	v0 = (G->v_forward * 25.0f) - (G->v_right * 20.0f);
	t0 = qc::crandom() * 15.0f;
	vel = (v0 + (G->v_right * t0)) + glm::vec3(0.0f, 0.0f, 70.0f);
	// VR_EnemyHeld_Scenery(CreateThrownWeapon(self, xWid, 0, WeaponInst_New(WeaponIdToBaseClipSize(xWid)) /* its ammo ./,
	I(OFS_RETURN) = qc::WeaponInst_New(qc::WeaponIdToBaseClipSize(xWid));
	// at, self.angles, vel, randomVec(60),
	t0 = F(OFS_RETURN);
	QSETV(OFS_RETURN, qc::randomVec(60.0f));
	// WeaponIdToThrowDamage(xWid)));
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(xWid);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	qc::VR_EnemyHeld_Scenery(QI(QCALLF(qc::CreateThrownWeapon, G->self, xWid, 0.0f, t0, at, self->angles, vel, v0)));
	// };
}

// vr_enemyguns.qc:305
void VR_FireBurstRound (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireBurstRound, 6);
	float t4;
	// sound(self, VRGetHandChannel(xHand), VR_BurstSound(), 1, ATTN_NORM); // (any free one of the hand's, not the gun's: each round's tail rings on)
	t4 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
	I(OFS_RETURN) = qc::VR_BurstSound();
	qc::sound(G->self.ofs (), t4, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	// self.punchangle_x = -1;
	QSETF(G->self, fld::punchangle_x, 241294, -1.0f);
	// vr_pellet_damage = cvar_hget(cvarh_vr_gruntgun_damage);
	G->vr_pellet_damage = qbi::cvar_hget(G->cvarh_vr_gruntgun_damage);
	// FireBullets(xHand, 1, VRGetWeaponFireRotFwd(xHand), VR_BURST_SPREAD);
	QSETV(OFS_RETURN, qc::VRGetWeaponFireRotFwd(xHand));
	qc::FireBullets(xHand, 1.0f, QV(OFS_RETURN), G->VR_BURST_SPREAD_);
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.08, 110, 0.6);
	qc::VRGunHaptic(xHand, 0.0799999982f, 110.0f, 0.600000024f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	QBUILTIN(qb::particle2, (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// };
}

// vr_enemyguns.qc:318
void VR_FireGruntGun (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireGruntGun, 10);
	// sound(self, VRGetGunChannel(xHand), "soldier/sattck1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(55586, "soldier/sattck1.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 241336, -2.0f);
	// vr_pellet_damage = cvar_hget(cvarh_vr_dmg_shotgun); // your shotgun's pellet (Weapon Damage)
	G->vr_pellet_damage = qbi::cvar_hget(G->cvarh_vr_dmg_shotgun);
	// FireBullets(xHand, 6, VRGetWeaponFireRotFwd(xHand), '0.01 0.01 0');
	QSETV(OFS_RETURN, qc::VRGetWeaponFireRotFwd(xHand));
	qc::FireBullets(xHand, 6.0f, QV(OFS_RETURN), glm::vec3(0.00999999978f, 0.00999999978f, 0.0f));
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.25, 70, 0.75);
	qc::VRGunHaptic(xHand, 0.25f, 70.0f, 0.75f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	QBUILTIN(qb::particle2, (E(G->self)->muzzlepos * float(xHand != G->cVR_OffHand)) + (E(G->self)->offmuzzlepos * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// };
}

// vr_enemyguns.qc:332
void VR_RifleLaser_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RifleLaser_Touch, 2);
	float bleed, before, dmg, t0, t1;
	int ternary;
	glm::vec3 v0, v1;
	// if(VR_OwnerSpared(other) || other.solid == SOLID_TRIGGER)
	t0 = qc::VR_OwnerSpared(G->other.ofs ());
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->other)->solid == G->TRUE_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// VR_Proj_Begin(QVR_PROJ_LASER, self.vr_laser_damage);
	qc::VR_Proj_Begin(G->VR_ATT_DAGGER_, E(G->self)->vr_laser_damage);
	// float bleed = FALSE;
	bleed = 0.0f;
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// float before = other.health;
		before = E(G->other)->health;
		// float dmg = self.vr_laser_damage * vr_proj_factor;
		dmg = E(G->self)->vr_laser_damage * G->vr_proj_factor;
		// if(T_Damage(other, self, self.owner, dmg))
		t0 = qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), dmg) != 0.0f;
		if (QI(t0))
		{
			// spawn_touchblood(dmg);
			qc::spawn_touchblood(dmg);
			// bleed = TRUE;
			bleed = G->TRUE_;
		}
		// VR_Proj_End();
		qc::VR_Proj_End();
		// if(cvar_hget(cvarh_vr_debug_shots))
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
		if (QI(t0))
		{
			// other.model, time, self.origin, dmg, before, other.health));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58104, "rifle laser: hit %s (%s) at %g at %v, %g damage, health %g -..."), E(G->other)->classname.bits (), E(G->other)->model.bits (), G->time, E(G->self)->origin, dmg, before, E(G->other)->health));
		}
		// else if(cvar_hget(cvarh_vr_debug_shots))
	}
	else
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
		if (QI(t0))
		{
			// other == world ? "world" : other.classname, other.model, other.solid, time, self.origin));
			if (G->other == G->world)
			{
				ternary = QSTR(58106, "world");
			}
			else
			{
				ternary = E(G->other)->classname.id ();
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58105, "rifle laser: hit %s (%s, solid %g) at %g at %v (no damage)\n"), ternary, E(G->other)->model.bits (), E(G->other)->solid, G->time, E(G->self)->origin));
		}
		// if(!bleed)
	}
	if (!QI(bleed))
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
		qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
		// WriteVec3(MSG_BROADCAST, self.origin - 8 * normalize(self.velocity));
		v0 = E(G->self)->origin;
		v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, v0 - v1);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_enemyguns.qc:381
void VR_FireEnforcerRifle (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireEnforcerRifle, 10);
	const Ent self = game::self ();
	float t4;
	int laser;
	glm::vec3 dir, v3;
	// sound(self, VRGetGunChannel(xHand), "enforcer/enfire.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)), QSTR(55589, "enforcer/enfire.wav"), 1.0f, G->TRUE_);
	// self.punchangle_x = -1;
	QSETF(G->self, fld::punchangle_x, 241474, -1.0f);
	// vector dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd(xHand);
	// entity laser = LaunchLaser(VRGetMuzzlePos(xHand), dir);
	laser = qc::LaunchLaser((self->muzzlepos * float(xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float(xHand == G->cVR_OffHand)), dir);
	// laser.vr_laser_damage = cvar_hget(cvarh_vr_enfrifle_damage);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_enfrifle_damage);
	Ent (laser).set (&qfields::vr_laser_damage, F(OFS_RETURN));
	// laser.movetype = MOVETYPE_FLYMISSILE;
	Ent (laser).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// laser.velocity = dir * max(100, cvar_hget(cvarh_vr_enfrifle_speed)) + vrProjectileVelocity(xHand, VR_PROJK_FAST);
	v3 = dir * qbi::max_(100.0f, qbi::cvar_hget(G->cvarh_vr_enfrifle_speed));
	v3 = v3 + qc::vrProjectileVelocity(xHand, G->cVR_OffHand);
	Ent (laser).set (&qfields::velocity, v3);
	// laser.angles = vectoangles(laser.velocity);
	QBUILTIN(qb::vectoangles, E(laser)->velocity);
	Ent (laser).set (&qfields::angles, QV(OFS_RETURN));
	// laser.touch = VR_RifleLaser_Touch;
	Ent (laser).set (&qfields::touch, G->VR_RifleLaser_Touch);
	// laser.classname = "rifle_laser";
	Ent (laser).set (&qfields::classname, game::Str (QSTR(58107, "rifle_laser")));
	// VR_ShotLaunched(laser, xHand);
	qc::VR_ShotLaunched(laser, xHand);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired(xHand);
	// VRGunHaptic(xHand, 0.2, 90, 0.6);
	qc::VRGunHaptic(xHand, 0.200000003f, 90.0f, 0.600000024f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1); // its smoke, as your other guns'
	QBUILTIN(qb::particle2, (self->muzzlepos * float(xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float(xHand == G->cVR_OffHand)), glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t4 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
	if (QI(t4))
	{
		// dprint(sprintf("rifle laser: fired at %g from %v, %g u/s\n", time, laser.origin, vlen(laser.velocity)));
		F(OFS_RETURN) = qbi::vlen(E(laser)->velocity);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58108, "rifle laser: fired at %g from %v, %g u/s\n"), G->time, E(laser)->origin, F(OFS_RETURN)));
	}
	// };
}

// vr_enemyguns.qc:423
void VR_EnemyGun_SpentArcs (int p, float xWhere, int xLying, float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_SpentArcs, 3);
	float ternary;
	int oldSelf;
	// vr_enemygun_spent_arcs++;
	G->vr_enemygun_spent_arcs = G->vr_enemygun_spent_arcs + 1.0f;
	// if(xWhere == 3)
	if (xWhere == 3.0f)
	{
		// bodyshockdeath(xLying, xLeft);
		QBUILTIN(qb::bodyshockdeath, xLying, xLeft);
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// watershock(QVR_SHOCK_GUN, p.origin, xWhere == 2 ? cVR_MainHand : cVR_OffHand, xLeft);
	if (xWhere == 2.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	QBUILTIN(qb::watershock, G->FL_CLIENT_, E(p)->origin, ternary, xLeft);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_enemyguns.qc:439
void VR_EnemyGun_SpentThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_SpentThink, 5);
	float t2 = F(77532); // (read before written on a path: the VM's slot)
	float t, smoke, crackle, where, ternary_77519, ternary_77520, t0, t1;
	int inst, p, lying, e, ternary, ternary_77508, ternary_77509;
	glm::vec3 at, ternary_77513, ternary_77516;
	// entity inst = self;
	inst = G->self.ofs ();
	// float t = time - inst.wi_spent;
	t = G->time - E(inst)->wi_spent;
	// float smoke = max(0, cvar_hget(cvarh_vr_enemygun_spent_smoke));
	smoke = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_enemygun_spent_smoke));
	// float crackle = max(0, cvar_hget(cvarh_vr_enemygun_spent_crackle));
	crackle = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_enemygun_spent_crackle));
	// if(t >= smoke && t >= crackle)
	if ((t >= smoke) && (t >= crackle))
	{
		// if(cvar_hget(cvarh_vr_debug_shots))
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
		if (QI(t0))
		{
			// vr_enemygun_spent_arcs));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58109, "spent gun: its cues over after %.1f s: %g wisps, arcs sent %..."), t, E(inst)->wi_spent_puffs, G->vr_enemygun_spent_arcs));
		}
		// inst.wi_spent = 0;
		Ent (inst).set (&qfields::wi_spent, 0.0f);
		// inst.wi_spent_where = 0;
		Ent (inst).set (&qfields::wi_spent_where, 0.0f);
		// return;
		return;
	}
	// inst.nextthink = time + 0.1;
	t1 = QF(QCPP_ADDRESS(inst, fld::nextthink, 241607));
	QCPP_STOREP(QI(t1), QI(G->time + 0.100000001f));
	// entity p = inst.wi_spent_owner;
	p = E(inst)->wi_spent_owner.ofs ();
	// float where = 0;
	where = 0.0f;
	// entity lying = world;
	lying = G->world.ofs ();
	// if(p != world && p.weaponinst2 == inst)
	t0 = p != G->world.ofs ();
	if (QI(t0))
	{
		t1 = E(p)->weaponinst2.ofs () == inst;
	}
	if (t0 && t1)
	{
		// where = 1;
		where = 1.0f;
		// else if(p != world && p.weaponinst == inst)
	}
	else
	{
		t0 = p != G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(p)->weaponinst.ofs () == inst;
		}
		if (t0 && t1)
		{
			// where = 2;
			where = 2.0f;
			// else
			// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
		}
		else
		{
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// if(e.weaponinst == inst)
				if (E(e)->weaponinst.ofs () == inst)
				{
					// lying = e;
					lying = e;
					// where = 3;
					where = 3.0f;
					// break;
					break;
				}
				// }
				e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
			}
			// if(where != inst.wi_spent_where)
		}
	}
	if (where != E(inst)->wi_spent_where)
	{
		// inst.wi_spent_where = where;
		Ent (inst).set (&qfields::wi_spent_where, where);
		// if(where && t < crackle)
		if (where && (t < crackle))
		{
			// VR_EnemyGun_SpentArcs(p, where, lying, crackle - t);
			qc::VR_EnemyGun_SpentArcs(p, where, lying, crackle - t);
		}
		// if(cvar_hget(cvarh_vr_debug_shots))
		t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("spent gun: %s at %.1f s\n", where == 1 ? "in the off hand" : (where == 2 ? "in the main hand" :
			if (where == 1.0f)
			{
				ternary = QSTR(55889, "in the off hand");
			}
			else
			{
				if (where == 2.0f)
				{
					ternary_77508 = QSTR(55890, "in the main hand");
					// (where == 3 ? "lying about" : "out of sight (holstered)")), t));
				}
				else
				{
					if (where == 3.0f)
					{
						ternary_77509 = QSTR(55892, "lying about");
					}
					else
					{
						ternary_77509 = QSTR(58111, "out of sight (holstered)");
					}
					ternary_77508 = ternary_77509;
				}
				ternary = ternary_77508;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58110, "spent gun: %s at %.1f s\n"), ternary, t));
		}
		// if(!where || t >= smoke || random() >= 0.35 + 0.65 * (smoke - t) / max(0.1, smoke))
	}
	t1 = t >= smoke;
	t0 = (!where) || t1;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qbi::random();
		t1 = 0.649999976f * (smoke - t);
		t2 = F(OFS_RETURN);
		t1 = t1 / qbi::max_(0.100000001f, smoke);
		t1 = t2 >= (0.349999994f + t1);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// vector at = where == 1 ? p.offmuzzlepos : (where == 2 ? p.muzzlepos : lying.origin + '0 0 2');
	if (where == 1.0f)
	{
		ternary_77513 = E(p)->offmuzzlepos;
	}
	else
	{
		if (where == 2.0f)
		{
			ternary_77516 = E(p)->muzzlepos;
		}
		else
		{
			ternary_77516 = E(lying)->origin + glm::vec3(0.0f, 0.0f, 2.0f);
		}
		ternary_77513 = ternary_77516;
	}
	at = ternary_77513;
	// if(where != 3 && vlen(at - VRGetEntHandPos(p, where == 2 ? cVR_MainHand : cVR_OffHand)) > 64)
	t0 = where != 3.0f;
	if (QI(t0))
	{
		if (where == 2.0f)
		{
			ternary_77519 = G->TRUE_;
		}
		else
		{
			ternary_77519 = G->cVR_OffHand;
		}
		t2 = qbi::vlen(at - ((E(p)->handpos * float(ternary_77519 != G->cVR_OffHand)) + (E(p)->offhandpos * float(ternary_77519 == G->cVR_OffHand)))) > 64.0f;
	}
	if (t0 && t2)
	{
		// at = VRGetEntHandPos(p, where == 2 ? cVR_MainHand : cVR_OffHand); // (no muzzle reported: a bot's)
		if (where == 2.0f)
		{
			ternary_77520 = G->TRUE_;
		}
		else
		{
			ternary_77520 = G->cVR_OffHand;
		}
		at = (E(p)->handpos * float(ternary_77520 != G->cVR_OffHand)) + (E(p)->offhandpos * float(ternary_77520 == G->cVR_OffHand));
	}
	// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_BATTERYSMOKE, 1);
	QBUILTIN(qb::particle2, at, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_PARTICLE_PRESET_BATTERYSMOKE_, 1.0f);
	// inst.wi_spent_puffs = inst.wi_spent_puffs + 1;
	Ent (inst).set (&qfields::wi_spent_puffs, E(inst)->wi_spent_puffs + 1.0f);
	// };
}

// vr_enemyguns.qc:507
void VR_EnemyGun_Spent (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Spent, 3);
	const Ent self = game::self ();
	float smoke, crackle, vol, t0;
	int inst;
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
	// float smoke = max(0, cvar_hget(cvarh_vr_enemygun_spent_smoke));
	smoke = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_enemygun_spent_smoke));
	// float crackle = max(0, cvar_hget(cvarh_vr_enemygun_spent_crackle));
	crackle = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_enemygun_spent_crackle));
	// if(inst == world || (smoke <= 0 && crackle <= 0))
	if (inst == G->world.ofs () || ((smoke <= 0.0f) && (crackle <= 0.0f)))
	{
		// return;
		return;
	}
	// inst.wi_spent = time;
	Ent (inst).set (&qfields::wi_spent, G->time);
	// inst.wi_spent_where = 0;
	Ent (inst).set (&qfields::wi_spent_where, 0.0f);
	// inst.wi_spent_owner = self;
	Ent (inst).set (&qfields::wi_spent_owner, G->self);
	// inst.wi_spent_puffs = 0;
	Ent (inst).set (&qfields::wi_spent_puffs, 0.0f);
	// inst.think = VR_EnemyGun_SpentThink;
	Ent (inst).set (&qfields::think, G->VR_EnemyGun_SpentThink);
	// inst.nextthink = time + 0.05;
	Ent (inst).set (&qfields::nextthink, G->time + 0.0500000007f);
	// float vol = cvar_hget(cvarh_vr_enemygun_spent_volume);
	vol = qbi::cvar_hget(G->cvarh_vr_enemygun_spent_volume);
	// if(crackle > 0 && vol > 0)
	if ((crackle > 0.0f) && (vol > 0.0f))
	{
		// sound(self, CHAN_AUTO, "misc/power.wav", min(1, vol), ATTN_NORM);
		F(OFS_RETURN) = qbi::min_(1.0f, vol);
		qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(55499, "misc/power.wav"), F(OFS_RETURN), G->TRUE_);
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
	if (QI(t0))
	{
		// VR_EnemyGun_Name(VRGetWeapon(xHand)), xHand, smoke, crackle, vol));
		I(OFS_RETURN) = qc::VR_EnemyGun_Name((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand)));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58112, "spent gun: %s (hand %g) empty: smoking %g s, crackling %g s,..."), F(OFS_RETURN), xHand, smoke, crackle, vol));
	}
	// };
}

// vr_enemyguns.qc:536
void VR_BurstRound (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BurstRound, 2);
	float t0;
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// self.show_hostile = time + 1; // wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// VR_Stealth_Shot(self, WID_GRUNTGUN); // QVR: heard (vr_stealth.qc)
	qc::VR_Stealth_Shot(G->self.ofs (), 15.0f);
	// VRSetWeaponClip(xHand, VRGetWeaponClip(xHand) - 1);
	t0 = qc::VRGetWeaponClip(xHand) - 1.0f;
	qc::VRSetWeaponClip(xHand, t0);
	// player_shot1(xHand);
	qc::player_shot1(xHand);
	// VR_FireBurstRound(xHand);
	qc::VR_FireBurstRound(xHand);
	// updateAmmoCounters();
	qc::updateAmmoCounters();
	// if(VRGetWeaponClip(xHand) < 1)
	t0 = qc::VRGetWeaponClip(xHand) < 1.0f;
	if (QI(t0))
	{
		// VR_EnemyGun_Spent(xHand);
		qc::VR_EnemyGun_Spent(xHand);
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
	if (QI(t0))
	{
		// VR_GetBurstLeft(xHand), VRGetWeaponClip(xHand), time));
		F(OFS_RETURN) = qc::VR_GetBurstLeft(xHand);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetWeaponClip(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58113, "burst round: hand %g, %g more in the burst, %g in the clip, ..."), xHand, t0, F(OFS_RETURN), G->time));
	}
	// };
}

// vr_enemyguns.qc:558
void VR_EnemyGuns_Frame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_Frame, 2);
	float left, t4, t5;
	// VR_ADGun_Frame(xHand); // AD support: a flamethrower's stream ending (vr_ad_enemyguns.qc)
	qc::VR_ADGun_Frame(xHand);
	// float left = VR_GetBurstLeft(xHand);
	left = qc::VR_GetBurstLeft(xHand);
	// if(left < 1)
	if (left < 1.0f)
	{
		// return;
		return;
	}
	// if(VRGetWeapon(xHand) != WID_GRUNTGUN || VRGetWeaponClip(xHand) < 1 || self.health <= 0)
	t5 = E(G->self)->weapon2 * (xHand == G->cVR_OffHand);
	t4 = ((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + t5) != 15.0f;
	if (!QI(t4))
	{
		t5 = qc::VRGetWeaponClip(xHand) < 1.0f;
	}
	if ((t4 || t5) || E(G->self)->health <= 0.0f)
	{
		// VR_SetBurst(xHand, 0, 0);
		qc::VR_SetBurst(xHand, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(time < VR_GetBurstNext(xHand))
	F(OFS_RETURN) = qc::VR_GetBurstNext(xHand);
	if (G->time < F(OFS_RETURN))
	{
		// return;
		return;
	}
	// VR_SetBurst(xHand, left - 1, VR_GetBurstNext(xHand) + VR_BURST_INTERVAL);
	t4 = left - 1.0f;
	F(OFS_RETURN) = qc::VR_GetBurstNext(xHand);
	qc::VR_SetBurst(xHand, t4, F(OFS_RETURN) + G->VR_BASH_GAP_);
	// VR_BurstRound(xHand);
	qc::VR_BurstRound(xHand);
	// };
}

// vr_enemyguns.qc:580
void VR_EnemyGun_Attack (float xHand, float xWeapon, float xAttackFinished, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Attack, 5);
	float t0, t3;
	// if(VR_ADGun_Attack(xHand, xWeapon, xAttackFinished, xOutAttackFinished)) { return; } // AD support (vr_ad_enemyguns.qc)
	t0 = qc::VR_ADGun_Attack(xHand, xWeapon, xAttackFinished, xOutAttackFinished) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(VRGetWeaponClip(xHand) < 1)
	t0 = qc::VRGetWeaponClip(xHand) < 1.0f;
	if (QI(t0))
	{
		// if(time > xAttackFinished)
		if (G->time > xAttackFinished)
		{
			// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)), QSTR(54712, "gunclick.wav"), 1.0f, G->TRUE_);
			// *xOutAttackFinished = time + 0.5;
			QCPP_STOREP(xOutAttackFinished, QI(G->time + 0.5f));
			// if(cvar_hget(cvarh_vr_debug_shots))
			t3 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
			if (QI(t3))
			{
				// dprint(sprintf("empty click: hand %g, %s (its own ammo spent)\n", xHand, VR_EnemyGun_Name(xWeapon)));
				I(OFS_RETURN) = qc::VR_EnemyGun_Name(xWeapon);
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58114, "empty click: hand %g, %s (its own ammo spent)\n"), xHand, F(OFS_RETURN)));
			}
			// return;
		}
		return;
	}
	// RuneApplyBlackNoise(self);
	qc::RuneApplyBlackNoise(G->self.ofs ());
	// SuperDamageSound();
	qc::SuperDamageSound();
	// if(xWeapon == WID_GRUNTGUN)
	if (xWeapon == 15.0f)
	{
		// VR_SetBurst(xHand, min(VR_BURST_ROUNDS, VRGetWeaponClip(xHand)) - 1, time + VR_BURST_INTERVAL);
		F(OFS_RETURN) = qc::VRGetWeaponClip(xHand);
		t3 = qbi::min_(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, F(OFS_RETURN)) - 1.0f;
		qc::VR_SetBurst(xHand, t3, G->time + G->VR_BASH_GAP_);
		// VR_BurstRound(xHand);
		qc::VR_BurstRound(xHand);
		// *xOutAttackFinished = time + RuneApplyHell(VR_BURST_CYCLE, self);
		F(OFS_RETURN) = qc::RuneApplyHell(G->cVR_Forcegrab_AfterFoe, G->self.ofs ());
		QCPP_STOREP(xOutAttackFinished, QI(G->time + F(OFS_RETURN)));
		// return;
		return;
	}
	// makevectors(VRGetWeaponFireRot(xHand));
	QBUILTIN(qb::makevectors, qc::VRGetWeaponFireRot(xHand));
	// self.show_hostile = time + 1; // wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// VR_Stealth_Shot(self, WID_GRUNTGUN); // QVR: heard (vr_stealth.qc)
	qc::VR_Stealth_Shot(G->self.ofs (), 15.0f);
	// VRSetWeaponClip(xHand, VRGetWeaponClip(xHand) - 1);
	t3 = qc::VRGetWeaponClip(xHand) - 1.0f;
	qc::VRSetWeaponClip(xHand, t3);
	// player_shot1(xHand);
	qc::player_shot1(xHand);
	// VR_FireEnforcerRifle(xHand); // (the enforcer's: the burst rifle's took the branch above)
	qc::VR_FireEnforcerRifle(xHand);
	// *xOutAttackFinished = time + RuneApplyHell(0.3, self);
	F(OFS_RETURN) = qc::RuneApplyHell(0.300000012f, G->self.ofs ());
	QCPP_STOREP(xOutAttackFinished, QI(G->time + F(OFS_RETURN)));
	// updateAmmoCounters();
	qc::updateAmmoCounters();
	// if(VRGetWeaponClip(xHand) < 1)
	t3 = qc::VRGetWeaponClip(xHand) < 1.0f;
	if (QI(t3))
	{
		// VR_EnemyGun_Spent(xHand);
		qc::VR_EnemyGun_Spent(xHand);
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t3 = qbi::cvar_hget(G->cvarh_vr_debug_shots) != 0.0f;
	if (QI(t3))
	{
		// dprint(sprintf("%s fired: hand %g, %g left\n", VR_EnemyGun_Name(xWeapon), xHand, VRGetWeaponClip(xHand)));
		I(OFS_RETURN) = qc::VR_EnemyGun_Name(xWeapon);
		t3 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VRGetWeaponClip(xHand);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58115, "%s fired: hand %g, %g left\n"), t3, xHand, F(OFS_RETURN)));
	}
	// };
}

// vr_enemyguns.qc:629
float VR_EnemyGun_Counter (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_Counter, 8);
	const Ent self = game::self ();
	float t4;
	// if(!VR_IsEnemyGun(VRGetWeapon(xHand)))
	t4 = qc::VR_IsEnemyGun((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand)));
	if (!QI(t4))
	{
		// return FALSE;
		return 0.0f;
	}
	// VRSetAmmoCounter(xHand, VRGetWeaponClip(xHand));
	F(OFS_RETURN) = qc::VRGetWeaponClip(xHand);
	qc::VRSetAmmoCounter(xHand, F(OFS_RETURN));
	// VRSetWeaponClipSize(xHand, 0);
	qc::VRSetWeaponClipSize(xHand, 0.0f);
	// return TRUE;
	return G->TRUE_;
}

// vr_enemyguns.qc:641
void VR_EnemyGuns_Impulse (float xOneLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_Impulse, 1);
	const Ent self = game::self ();
	float h, hand, ternary, t4, t8, t9;
	int ternary_77503;
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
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
		// if(!VR_IsEnemyGun(VRGetWeapon(hand)))
		t4 = qc::VR_IsEnemyGun((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand)));
		if (!QI(t4))
		{
			// continue;
			// if(xOneLeft)
		}
		else
		{
			if (xOneLeft != 0.0f)
			{
				// VRSetWeaponClip(hand, 1);
				qc::VRSetWeaponClip(hand, 1.0f);
				// updateAmmoCounters();
				qc::updateAmmoCounters();
			}
			// hand == cVR_OffHand ? "off" : "main", VR_EnemyGun_Name(VRGetWeapon(hand)), VRGetWeaponClip(hand),
			if (hand == G->cVR_OffHand)
			{
				ternary_77503 = QSTR(53501, "off");
			}
			else
			{
				ternary_77503 = QSTR(53500, "main");
			}
			I(OFS_RETURN) = qc::VR_EnemyGun_Name((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand)));
			t8 = F(OFS_RETURN);
			// WeaponIdToBaseClipSize(VRGetWeapon(hand)), self.ammo_shells, self.ammo_cells));
			t9 = qc::VRGetWeaponClip(hand);
			F(OFS_RETURN) = qc::WeaponIdToBaseClipSize((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand)));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58116, "enemy gun: %s hand: %s, %g left (a full one: %g; your shells..."), ternary_77503, t8, t9, F(OFS_RETURN), self->ammo_shells, self->ammo_cells));
			// }
		}
		h = h + 1.0f;
	}
	// };
}

// vr_enemyguns.qc:663
void VR_EnemyGuns_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGuns_TakeNearest, 6);
	float bestDist, hand, ternary, ternary_77504, oldCatching, t0, t1, t2;
	int best, e, ternary_77505, oldSelf, oldOther;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 1000;
	bestDist = 1000.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_IsEnemyGun(e.weapon) && vlen(e.origin - self.origin) < bestDist)
		t0 = qc::VR_IsEnemyGun(E(e)->weapon);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = qbi::vlen(E(e)->origin - E(G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen(E(e)->origin - E(G->self)->origin);
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	t0 = qc::VRIsHandEmpty(G->self.ofs (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		ternary = G->TRUE_;
	}
	else
	{
		t0 = qc::VRIsHandEmpty(G->self.ofs (), G->cVR_OffHand) != 0.0f;
		if (QI(t0))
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
	if (((best == G->world.ofs ()) || t1) || !(E(best)->handtouch))
	{
		// bprint("enemy gun: none lying within 1000 units, or no empty hand\n");
		QBUILTIN(qb::bprint, QSTR(58117, "enemy gun: none lying within 1000 units, or no empty hand\n"));
		// return;
		return;
	}
	// bprint(sprintf("enemy gun: taking the %s %g units away (%g left) into the %s hand\n", VR_EnemyGun_Name(best.weapon),
	I(OFS_RETURN) = qc::VR_EnemyGun_Name(E(best)->weapon);
	// bestDist, best.weaponinst.wi_clip, hand == cVR_OffHand ? "off" : "main"));
	t0 = E(best)->weaponinst.bits ();
	t2 = F(OFS_RETURN);
	if (hand == G->cVR_OffHand)
	{
		ternary_77505 = QSTR(53501, "off");
	}
	else
	{
		ternary_77505 = QSTR(53500, "main");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58118, "enemy gun: taking the %s %g units away (%g left) into the %s..."), t2, bestDist, E(QI(t0))->wi_clip, ternary_77505));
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
	QCALLD(E(best)->handtouch);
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
void VR_EnemyGuns_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGuns_Precache ();
	QCPP_DONEG();
}
void VR_IsEnemyGun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_IsEnemyGun (F(OFS_PARM0));
}
void VR_EnemyGun_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_EnemyGun_Name (F(OFS_PARM0));
}
void VR_BurstSound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_BurstSound ();
}
void VR_GruntGun_ClipSize ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GruntGun_ClipSize ();
}
void VR_GetBurstLeft ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GetBurstLeft (F(OFS_PARM0));
}
void VR_GetBurstNext ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GetBurstNext (F(OFS_PARM0));
}
void VR_SetBurst ()
{
	float *const qg = qcvm->globals;
	qc::VR_SetBurst (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_EnemyWeapons_Capped ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyWeapons_Capped (F(OFS_PARM0));
}
void VR_EnemyWeapons_Counted ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyWeapons_Counted (I(OFS_PARM0));
}
void VR_EnemyWeapons_Spared ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyWeapons_Spared (I(OFS_PARM0));
}
void VR_EnemyWeapons_FadeThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyWeapons_FadeThink ();
	QCPP_DONEG();
}
void VR_EnemyWeapons_Fade ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyWeapons_Fade (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EnemyHeld_Scenery ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_EnemyHeld_Scenery (I(OFS_PARM0));
}
void VR_EnemyWeapons_MendFades ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyWeapons_MendFades ();
}
void VR_EnemyWeapons_CountedIn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyWeapons_CountedIn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_EnemyWeapons_MakeRoom ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyWeapons_MakeRoom (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DropEnemyGun ()
{
	float *const qg = qcvm->globals;
	qc::VR_DropEnemyGun (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FireBurstRound ()
{
	float *const qg = qcvm->globals;
	qc::VR_FireBurstRound (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FireGruntGun ()
{
	float *const qg = qcvm->globals;
	qc::VR_FireGruntGun (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RifleLaser_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_RifleLaser_Touch ();
	QCPP_DONEG();
}
void VR_FireEnforcerRifle ()
{
	float *const qg = qcvm->globals;
	qc::VR_FireEnforcerRifle (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EnemyGun_SpentArcs ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGun_SpentArcs (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_EnemyGun_SpentThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGun_SpentThink ();
	QCPP_DONEG();
}
void VR_EnemyGun_Spent ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGun_Spent (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_BurstRound ()
{
	float *const qg = qcvm->globals;
	qc::VR_BurstRound (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EnemyGuns_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGuns_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EnemyGun_Attack ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGun_Attack (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_EnemyGun_Counter ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_EnemyGun_Counter (F(OFS_PARM0));
}
void VR_EnemyGuns_Impulse ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGuns_Impulse (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_EnemyGuns_TakeNearest ()
{
	float *const qg = qcvm->globals;
	qc::VR_EnemyGuns_TakeNearest ();
	QCPP_DONEG();
}
} // namespace qct
