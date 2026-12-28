// vr_crowbar.cpp -- the game code of QuakeC's vr_crowbar.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crowbar_dropped_at_v_nl {58130}; // "crowbar: dropped at %v\n"
constexpr game::StrImm crowbar_in_the_main_hand_s {58127}; // "crowbar: in the main hand %s, in the off hand %s\n"
constexpr game::StrImm crowbar_lying_at_v_g_units {58126}; // "crowbar: lying at %v, %g units away\n"
constexpr game::StrImm crowbar_none_lying_within_1000_units {58124}; // "crowbar: none lying within 1000 units, or no empty hand\n"
constexpr game::StrImm crowbar_taking_the_one_g_units {58125}; // "crowbar: taking the one %g units away into the %s hand\n"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm progs_v_crowbar_mdl {54135}; // "progs/v_crowbar.mdl"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_crowbar_hit1_wav {58119}; // "vr/crowbar_hit1.wav"
constexpr game::StrImm vr_crowbar_hit2_wav {58120}; // "vr/crowbar_hit2.wav"
constexpr game::StrImm vr_crowbar_hit3_wav {58121}; // "vr/crowbar_hit3.wav"
constexpr game::StrImm vr_crowbar_wall1_wav {58122}; // "vr/crowbar_wall1.wav"
constexpr game::StrImm vr_crowbar_wall2_wav {58123}; // "vr/crowbar_wall2.wav"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_crowbar.qc:18
void VR_Crowbar_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Precache);
	// precache_model("progs/v_crowbar.mdl");
	bi::precache_model (qstr::progs_v_crowbar_mdl);
	// precache_sound("vr/crowbar_hit1.wav"); // a blow landing on something that bleeds (Misc/quakevr/make_sounds.py)
	bi::precache_sound (qstr::vr_crowbar_hit1_wav);
	// precache_sound("vr/crowbar_hit2.wav");
	bi::precache_sound (qstr::vr_crowbar_hit2_wav);
	// precache_sound("vr/crowbar_hit3.wav");
	bi::precache_sound (qstr::vr_crowbar_hit3_wav);
	// precache_sound("vr/crowbar_wall1.wav"); // on a wall: steel ringing on stone
	bi::precache_sound (qstr::vr_crowbar_wall1_wav);
	// precache_sound("vr/crowbar_wall2.wav");
	bi::precache_sound (qstr::vr_crowbar_wall2_wav);
	// };
}

// vr_crowbar.qc:31
Ent VR_Crowbar_Spawn (Ent xFrom, glm::vec3 xOrg, glm::vec3 xAngles, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Spawn);
	float t0;
	glm::vec3 ternary;
	// if(xAngles == '0 0 0')
	if (qveq (xAngles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// xAngles = randomVec(180);
		xAngles = qc::randomVec (180.0f);
	}
	// return CreateThrownWeapon(xFrom, WID_CROWBAR, 0 /* weaponflags ./, WeaponInst_New(0),
	// xVel, xVel == '0 0 0' ? '0 0 0' : randomVec(60),
	t0 = qc::WeaponInst_New (0.0f).bits ();
	if (qveq (xVel, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = qc::randomVec (60.0f);
		// WeaponIdToThrowDamage(WID_CROWBAR));
	}
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (17.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = F (OFS_RETURN);
	return Ent (QCALLI (qc::CreateThrownWeapon, xFrom, 17.0f, 0.0f, t0, xOrg, xAngles, xVel, ternary));
}

// vr_crowbar.qc:48
void VR_Crowbar_OnCrate (Ent xCrate, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_OnCrate);
	float t0;
	int c;
	// if(!(cratecrowbar(i) & CRATETOP_CROWBAR))
	bi::cratecrowbar (i);
	if (!QI ((float)((int)F (OFS_RETURN) & (int)qk::CRATETOP_CROWBAR)))
	{
		// return;
		return;
	}
	// entity c = VR_Crowbar_Spawn(xCrate, xCrate.origin, '0 0 90', '0 0 0');
	c = qc::VR_Crowbar_Spawn (xCrate, E (xCrate)->origin, glm::vec3 (0.0f, 0.0f, 90.0f), glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	// if(!cratecrowbarput(c, i, CRATETOP_CROWBAR))
	t0 = bi::cratecrowbarput (Ent (c), i, qk::CRATETOP_CROWBAR);
	if (!QI (t0))
	{
		// remove(c);
		bi::remove (Ent (c));
	}
	// };
}

/*QUAKED weapon_crowbar (0 .5 .8) (-16 -16 0) (16 16 32)
A crowbar lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor. "angle" or "angles": how it lies (none: any way).
*/
// vr_crowbar.qc:65
void weapon_crowbar (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_crowbar);
	// VR_Crowbar_Spawn(self, self.origin, self.angles, '0 0 0');
	QSETV (OFS_PARM1, self->origin);
	QSETV (OFS_PARM2, self->angles);
	I (OFS_PARM0) = self.ofs ();
	QSETV (OFS_PARM3, glm::vec3 (0.0f, 0.0f, 0.0f));
	QCPP_CALL (242282, 4, qct::VR_Crowbar_Spawn);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_crowbar.qc:73
void W_CrowbarMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_CrowbarMelee);
	float xdmg, k, t0, t4, t7, t12, t13;
	int victim, s, ternary, ternary_77508, ternary_77509;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_crowbar_damage));
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_crowbar_damage));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 30))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 30.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VR_DamageCredit_SetWeapon(self, WID_CROWBAR);
		qc::VR_DamageCredit_SetWeapon (G->self, 17.0f);
		// if(T_Damage_VRMelee(trace_ent, self, self, xdmg))
		t0 = qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f;
		if (QI (t0))
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// float k = min(VR_CROWBAR_HIT_SOUNDS, 1 + floor(random() * VR_CROWBAR_HIT_SOUNDS));
			F (OFS_RETURN) = qbi::random ();
			t4 = 1.0f + qbi::floor (F (OFS_RETURN) * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			k = qbi::min_ (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, t4);
			// string s = k == 1 ? "vr/crowbar_hit1.wav" : (k == 2 ? "vr/crowbar_hit2.wav" : "vr/crowbar_hit3.wav");
			if (k == 1.0f)
			{
				ternary = qstr::vr_crowbar_hit1_wav.id ();
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77508 = qstr::vr_crowbar_hit2_wav.id ();
				}
				else
				{
					ternary_77508 = qstr::vr_crowbar_hit3_wav.id ();
				}
				ternary = ternary_77508;
			}
			s = ternary;
			// VR_SoundVaried(self, VRGetGunChannel(xHand), VR_Melee_HitSoundOn(victim, s, TRUE), 1.0, ATTN_NORM);
			t7 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), game::Str (s), 1.0f).id ();
			qc::VR_SoundVaried (G->self, t7, game::Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		// return;
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, TRUE);
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 1.0f);
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// sound(self, VRGetGunChannel(xHand), random() < 0.5 ? "vr/crowbar_wall1.wav" : "vr/crowbar_wall2.wav", 1, ATTN_NORM);
		t13 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
		t12 = qbi::random () < 0.5f;
		if (QI (t12))
		{
			ternary_77509 = qstr::vr_crowbar_wall1_wav.id ();
		}
		else
		{
			ternary_77509 = qstr::vr_crowbar_wall2_wav.id ();
		}
		qc::sound (G->self, t13, game::Str (ternary_77509), 1.0f, qk::ATTN_NORM);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
	// particle2(org, trace_plane_normal * 60, QVR_PARTICLE_PRESET_SPARKS, 10);
	bi::particle2 (org, G->trace_plane_normal * 60.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 10.0f);
	// };
}

// vr_crowbar.qc:114
void VR_Crowbar_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_TakeNearest);
	float t1 = F (82968); // (read before written on a path: the VM's slot)
	float bestDist, hand, ternary, ternary_77504, oldCatching, t0;
	int best, e, ternary_77505, oldSelf, oldOther;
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
		// if(e.weapon == WID_CROWBAR && vlen(e.origin - self.origin) < bestDist)
		t0 = E (e)->weapon == 17.0f;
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
	t0 = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f;
	if (QI (t0))
	{
		ternary = qk::cVR_MainHand;
	}
	else
	{
		t0 = qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f;
		if (QI (t0))
		{
			ternary_77504 = 0.0f;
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
		// bprint("crowbar: none lying within 1000 units, or no empty hand\n");
		bi::bprint (qstr::crowbar_none_lying_within_1000_units);
		// return;
		return;
	}
	// hand == cVR_MainHand ? "main" : "off"));
	if (hand == qk::cVR_MainHand)
	{
		ternary_77505 = qstr::main.id ();
	}
	else
	{
		ternary_77505 = qstr::off.id ();
	}
	bi::bprint (bi::sprintf (qstr::crowbar_taking_the_one_g_units, bestDist, ternary_77505));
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
	G->forcegrabCatching = 1.0f;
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

// vr_crowbar.qc:152
void VR_Crowbar_Report (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Report);
	float t0, t4;
	int e, ternary, ternary_77501;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon == WID_CROWBAR)
		if (E (e)->weapon == 17.0f)
		{
			// bprint(sprintf("crowbar: lying at %v, %g units away\n", e.origin, vlen(e.origin - self.origin)));
			bi::bprint (
			    bi::sprintf (qstr::crowbar_lying_at_v_g_units, E (e)->origin, qbi::vlen (E (e)->origin - self->origin)));
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// VRGetEntWeapon(self, cVR_MainHand) == WID_CROWBAR ? "yes" : "no",
	t0 = self->weapon;
	if ((t0 + (self->weapon2 * 0.0f)) == 17.0f)
	{
		ternary = qstr::yes.id ();
	}
	else
	{
		ternary = qstr::no.id ();
		// VRGetEntWeapon(self, cVR_OffHand) == WID_CROWBAR ? "yes" : "no"));
	}
	t4 = self->weapon2;
	if (((self->weapon * 0.0f) + t4) == 17.0f)
	{
		ternary_77501 = qstr::yes.id ();
	}
	else
	{
		ternary_77501 = qstr::no.id ();
	}
	bi::bprint (bi::sprintf (qstr::crowbar_in_the_main_hand_s, ternary, ternary_77501));
	// };
}

// vr_crowbar.qc:169
void VR_Crowbar_SpawnAhead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_SpawnAhead);
	int c;
	// makevectors(self.v_angle_y * '0 1 0');
	bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// entity c = VR_Crowbar_Spawn(world, self.origin + v_forward * 48 + '0 0 16', '0 0 0', '0 0 0');
	c = qc::VR_Crowbar_Spawn (G->world,
	                          (self->origin + (G->v_forward * 48.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f),
	                          glm::vec3 (0.0f, 0.0f, 0.0f),
	                          glm::vec3 (0.0f, 0.0f, 0.0f))
	        .ofs ();
	// bprint(sprintf("crowbar: dropped at %v\n", c.origin));
	bi::bprint (bi::sprintf (qstr::crowbar_dropped_at_v_nl, E (c)->origin));
	// VR_Crowbar_Report();
	qc::VR_Crowbar_Report (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Crowbar_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crowbar_Precache ();
	QCPP_DONEG ();
}
void VR_Crowbar_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Crowbar_Spawn (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3)).ofs ();
}
void VR_Crowbar_OnCrate ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crowbar_OnCrate (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void weapon_crowbar ()
{
	float* const qg = qcvm->globals;
	qc::weapon_crowbar (game::self ());
	QCPP_DONEG ();
}
void W_CrowbarMelee ()
{
	float* const qg = qcvm->globals;
	qc::W_CrowbarMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Crowbar_TakeNearest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crowbar_TakeNearest ();
	QCPP_DONEG ();
}
void VR_Crowbar_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crowbar_Report (game::self ());
	QCPP_DONEG ();
}
void VR_Crowbar_SpawnAhead ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crowbar_SpawnAhead (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
