// vr_crowbar.cpp -- the game code of QuakeC's vr_crowbar.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_crowbar.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int cratecrowbar = 142;
constexpr int cratecrowbarput = 143;
constexpr int remove = 14;
constexpr int particle2 = 67;
constexpr int find = 17;
constexpr int bprint = 21;
constexpr int sprintf = 65;
constexpr int makevectors = 2;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Crowbar_Precache = 3556;
constexpr int VR_Crowbar_Spawn = 3557;
constexpr int VR_Crowbar_OnCrate = 3558;
constexpr int weapon_crowbar = 3559;
constexpr int W_CrowbarMelee = 3560;
constexpr int VR_Crowbar_TakeNearest = 3561;
constexpr int VR_Crowbar_Report = 3562;
constexpr int VR_Crowbar_SpawnAhead = 3563;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_crowbar.qc:18
void VR_Crowbar_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Precache, 2);
	// precache_model("progs/v_crowbar.mdl");
	I(OFS_PARM0) = QSTR(54135, "progs/v_crowbar.mdl");
	QCPP_BUILTIN(242216, 1, 19); // precache_model
	// precache_sound("vr/crowbar_hit1.wav"); // a blow landing on something that bleeds (Misc/quakevr/make_sounds.py)
	I(OFS_PARM0) = QSTR(58119, "vr/crowbar_hit1.wav");
	QCPP_BUILTIN(242218, 1, 18); // precache_sound
	// precache_sound("vr/crowbar_hit2.wav");
	I(OFS_PARM0) = QSTR(58120, "vr/crowbar_hit2.wav");
	QCPP_BUILTIN(242220, 1, 18); // precache_sound
	// precache_sound("vr/crowbar_hit3.wav");
	I(OFS_PARM0) = QSTR(58121, "vr/crowbar_hit3.wav");
	QCPP_BUILTIN(242222, 1, 18); // precache_sound
	// precache_sound("vr/crowbar_wall1.wav"); // on a wall: steel ringing on stone
	I(OFS_PARM0) = QSTR(58122, "vr/crowbar_wall1.wav");
	QCPP_BUILTIN(242224, 1, 18); // precache_sound
	// precache_sound("vr/crowbar_wall2.wav");
	I(OFS_PARM0) = QSTR(58123, "vr/crowbar_wall2.wav");
	QCPP_BUILTIN(242226, 1, 18); // precache_sound
	// };
}

// vr_crowbar.qc:31
int VR_Crowbar_Spawn (int xFrom, glm::vec3 xOrg, glm::vec3 xAngles, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Spawn, 2);
	float t0;
	glm::vec3 ternary;
	// if(xAngles == '0 0 0')
	if (qveq(xAngles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// xAngles = randomVec(180);
		xAngles = qc::randomVec(180.0f);
	}
	// return CreateThrownWeapon(xFrom, WID_CROWBAR, 0 /* weaponflags ./, WeaponInst_New(0),
	I(OFS_RETURN) = qc::WeaponInst_New(0.0f);
	// xVel, xVel == '0 0 0' ? '0 0 0' : randomVec(60),
	t0 = F(OFS_RETURN);
	if (qveq(xVel, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = qc::randomVec(60.0f);
		// WeaponIdToThrowDamage(WID_CROWBAR));
	}
	F(OFS_RETURN) = qc::WeaponIdToThrowDamage(17.0f);
	F(54559) = G->cVR_OffHand;
	F(54562) = G->cVR_OffHand;
	F(54605) = F(OFS_RETURN);
	return QCALLI(qc::CreateThrownWeapon, xFrom, 17.0f, 0.0f, t0, xOrg, xAngles, xVel, ternary);
}

// vr_crowbar.qc:48
void VR_Crowbar_OnCrate (int xCrate, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_OnCrate, 2);
	float t0;
	int c;
	// if(!(cratecrowbar(i) & CRATETOP_CROWBAR))
	QBUILTIN(qb::cratecrowbar, i);
	if (!QI((float)((int)F(OFS_RETURN) & (int)G->TRUE_)))
	{
		// return;
		return;
	}
	// entity c = VR_Crowbar_Spawn(xCrate, xCrate.origin, '0 0 90', '0 0 0');
	c = qc::VR_Crowbar_Spawn(xCrate, E(xCrate)->origin, glm::vec3(0.0f, 0.0f, 90.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(!cratecrowbarput(c, i, CRATETOP_CROWBAR))
	t0 = QBUILTINF(qb::cratecrowbarput, c, i, G->TRUE_);
	if (!QI(t0))
	{
		// remove(c);
		QBUILTIN(qb::remove, c);
	}
	// };
}

/*QUAKED weapon_crowbar (0 .5 .8) (-16 -16 0) (16 16 32)
A crowbar lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor. "angle" or "angles": how it lies (none: any way).
*/
// vr_crowbar.qc:65
void weapon_crowbar ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_crowbar, 5);
	const Ent self = game::self ();
	// VR_Crowbar_Spawn(self, self.origin, self.angles, '0 0 0');
	QSETV(OFS_PARM1, self->origin);
	QSETV(OFS_PARM2, self->angles);
	I(OFS_PARM0) = G->self.ofs ();
	QSETV(OFS_PARM3, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_CALL(242282, 4, qct::VR_Crowbar_Spawn);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(242284, 1, 14); // remove
	// };
}

// vr_crowbar.qc:73
void W_CrowbarMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_CrowbarMelee, 2);
	float xdmg, k, t0, t4, t7, t12, t13;
	int victim, s, ternary, ternary_77508, ternary_77509;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_crowbar_damage));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_crowbar_damage);
	xdmg = qc::VRMeleeDmg(xHand, F(OFS_RETURN));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 30))
	t0 = qc::VRDoMeleeAttackTracelineFor(xHand, 22.0f, 30.0f);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E(G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		Ent (G->trace_ent).set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VR_DamageCredit_SetWeapon(self, WID_CROWBAR);
		qc::VR_DamageCredit_SetWeapon(G->self.ofs (), 17.0f);
		// if(T_Damage_VRMelee(trace_ent, self, self, xdmg))
		t0 = qc::T_Damage_VRMelee(G->trace_ent.ofs (), G->self.ofs (), G->self.ofs (), xdmg) != 0.0f;
		if (QI(t0))
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash(victim, org, xdmg);
		}
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E(G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + (E(G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand(xHand);
			// float k = min(VR_CROWBAR_HIT_SOUNDS, 1 + floor(random() * VR_CROWBAR_HIT_SOUNDS));
			F(OFS_RETURN) = qbi::random();
			t4 = 1.0f + qbi::floor(F(OFS_RETURN) * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			k = qbi::min_(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, t4);
			// string s = k == 1 ? "vr/crowbar_hit1.wav" : (k == 2 ? "vr/crowbar_hit2.wav" : "vr/crowbar_hit3.wav");
			if (k == 1.0f)
			{
				ternary = QSTR(58119, "vr/crowbar_hit1.wav");
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77508 = QSTR(58120, "vr/crowbar_hit2.wav");
				}
				else
				{
					ternary_77508 = QSTR(58121, "vr/crowbar_hit3.wav");
				}
				ternary = ternary_77508;
			}
			s = ternary;
			// VR_SoundVaried(self, VRGetGunChannel(xHand), VR_Melee_HitSoundOn(victim, s, TRUE), 1.0, ATTN_NORM);
			t7 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
			I(OFS_RETURN) = qc::VR_Melee_HitSoundOn(victim, s, G->TRUE_);
			qc::VR_SoundVaried(G->self.ofs (), t7, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
		}
		// return;
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, TRUE);
	qc::VR_Melee_WallMark(xHand, xdmg, G->TRUE_);
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E(G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + (E(G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand(xHand);
		// sound(self, VRGetGunChannel(xHand), random() < 0.5 ? "vr/crowbar_wall1.wav" : "vr/crowbar_wall2.wav", 1, ATTN_NORM);
		t13 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
		t12 = qbi::random() < 0.5f;
		if (QI(t12))
		{
			ternary_77509 = QSTR(58122, "vr/crowbar_wall1.wav");
		}
		else
		{
			ternary_77509 = QSTR(58123, "vr/crowbar_wall2.wav");
		}
		qc::sound(G->self.ofs (), t13, ternary_77509, 1.0f, G->TRUE_);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
	}
	// particle2(org, trace_plane_normal * 60, QVR_PARTICLE_PRESET_SPARKS, 10);
	QBUILTIN(qb::particle2, org, G->trace_plane_normal * 60.0f, G->AID_LAVA_NAILS_, 10.0f);
	// };
}

// vr_crowbar.qc:114
void VR_Crowbar_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_TakeNearest, 6);
	float t1 = F(82968); // (read before written on a path: the VM's slot)
	float bestDist, hand, ternary, ternary_77504, oldCatching, t0;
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
		// if(e.weapon == WID_CROWBAR && vlen(e.origin - self.origin) < bestDist)
		t0 = E(e)->weapon == 17.0f;
		if (QI(t0))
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
		// bprint("crowbar: none lying within 1000 units, or no empty hand\n");
		QBUILTIN(qb::bprint, QSTR(58124, "crowbar: none lying within 1000 units, or no empty hand\n"));
		// return;
		return;
	}
	// hand == cVR_MainHand ? "main" : "off"));
	if (hand == G->TRUE_)
	{
		ternary_77505 = QSTR(53500, "main");
	}
	else
	{
		ternary_77505 = QSTR(53501, "off");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58125, "crowbar: taking the one %g units away into the %s hand\n"), bestDist, ternary_77505));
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

// vr_crowbar.qc:152
void VR_Crowbar_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Report, 4);
	const Ent self = game::self ();
	float t0, t4;
	int e, ternary, ternary_77501;
	// entity e = find(world, classname, "thrown_weapon");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.weapon == WID_CROWBAR)
		if (E(e)->weapon == 17.0f)
		{
			// bprint(sprintf("crowbar: lying at %v, %g units away\n", e.origin, vlen(e.origin - self.origin)));
			F(OFS_RETURN) = qbi::vlen(E(e)->origin - self->origin);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58126, "crowbar: lying at %v, %g units away\n"), E(e)->origin, F(OFS_RETURN)));
		}
		// e = find(e, classname, "thrown_weapon");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// }
	// VRGetEntWeapon(self, cVR_MainHand) == WID_CROWBAR ? "yes" : "no",
	t0 = self->weapon;
	if ((t0 + (self->weapon2 * 0.0f)) == 17.0f)
	{
		ternary = QSTR(58128, "yes");
	}
	else
	{
		ternary = QSTR(58129, "no");
		// VRGetEntWeapon(self, cVR_OffHand) == WID_CROWBAR ? "yes" : "no"));
	}
	t4 = self->weapon2;
	if (((self->weapon * 0.0f) + t4) == 17.0f)
	{
		ternary_77501 = QSTR(58128, "yes");
	}
	else
	{
		ternary_77501 = QSTR(58129, "no");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58127, "crowbar: in the main hand %s, in the off hand %s\n"), ternary, ternary_77501));
	// };
}

// vr_crowbar.qc:169
void VR_Crowbar_SpawnAhead ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_SpawnAhead, 3);
	const Ent self = game::self ();
	int c;
	// makevectors(self.v_angle_y * '0 1 0');
	QBUILTIN(qb::makevectors, self->v_angle.y * glm::vec3(0.0f, 1.0f, 0.0f));
	// entity c = VR_Crowbar_Spawn(world, self.origin + v_forward * 48 + '0 0 16', '0 0 0', '0 0 0');
	c = qc::VR_Crowbar_Spawn(G->world.ofs (), (self->origin + (G->v_forward * 48.0f)) + glm::vec3(0.0f, 0.0f, 16.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// bprint(sprintf("crowbar: dropped at %v\n", c.origin));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58130, "crowbar: dropped at %v\n"), E(c)->origin));
	// VR_Crowbar_Report();
	qc::VR_Crowbar_Report();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Crowbar_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Crowbar_Precache ();
	QCPP_DONEG();
}
void VR_Crowbar_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Crowbar_Spawn (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_Crowbar_OnCrate ()
{
	float *const qg = qcvm->globals;
	qc::VR_Crowbar_OnCrate (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void weapon_crowbar ()
{
	float *const qg = qcvm->globals;
	qc::weapon_crowbar ();
	QCPP_DONEG();
}
void W_CrowbarMelee ()
{
	float *const qg = qcvm->globals;
	qc::W_CrowbarMelee (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Crowbar_TakeNearest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Crowbar_TakeNearest ();
	QCPP_DONEG();
}
void VR_Crowbar_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_Crowbar_Report ();
	QCPP_DONEG();
}
void VR_Crowbar_SpawnAhead ()
{
	float *const qg = qcvm->globals;
	qc::VR_Crowbar_SpawnAhead ();
	QCPP_DONEG();
}
} // namespace qct
