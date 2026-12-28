// vr_foegrab_throw.cpp -- the game code of QuakeC's vr_foegrab_throw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_foegrab_throw.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_mgroups.hpp"
#include "../vr/cvars/vr_cvars_foegrab.hpp"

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
constexpr int VR_FoeGrab_ThrowMassTier = 9409;
constexpr int VR_FoeGrab_Throw = 9410;
constexpr int VR_FoeGrab_HandOver = 9411;
constexpr int VR_FoeGrab_Lift = 9412;
constexpr int VR_FoeGrab_BreakFree = 9413;
constexpr int VR_FoeGrab_HeadZone = 9414;
constexpr int VR_FoeGrab_HeadLeft = 9415;
constexpr int VR_FoeGrab_Crack = 9416;
constexpr int VR_FoeGrab_NeckSnap = 9417;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_ragdoll {58542}; // "a ragdoll"
constexpr game::StrImm foegrab_break_free_plays_vr_shove {63921}; // "foegrab: break free plays vr/shove.wav\n"
constexpr game::StrImm held_standing {63929}; // "held standing"
constexpr game::StrImm hurt_it_below_g {63912}; // "hurt it below %g%%"
constexpr game::StrImm its_neck_holds {63923}; // "its neck holds"
constexpr game::StrImm letgo {54260}; // "letgo"
constexpr game::StrImm its_ragdoll_held {63930}; // "its ragdoll held"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm lifted {63920}; // "lifted"
constexpr game::StrImm neck_snapped {63922}; // "neck snapped"
constexpr game::StrImm necksnap_s_s_neck_holds_its {63927}; // "necksnap: %s's neck holds (its monster group's Neck Snap ..."
constexpr game::StrImm necksnap_s_s_neck_snapped_s {63928}; // "necksnap: %s's neck snapped (%s, %s), %s; killed: %g mons..."
constexpr game::StrImm never_thrown {63916}; // "never thrown"
constexpr game::StrImm no_ragdoll {63931}; // "no ragdoll"
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm throw_ {54258}; // "throw"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm vr_necksnap_wav {61159}; // "vr/necksnap.wav"
constexpr game::StrImm vr_shove_wav {54567}; // "vr/shove.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_foegrab_throw.qc:16
float VR_FoeGrab_ThrowMassTier (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_ThrowMassTier);
	float mass;
	bool t0;
	// systhrow (sysauditB Thrown 8): never thrown is the monster's own field, its monster group's Two-Hand Throw
	// (groups.txt `throw` 0: Vores, Spawns, Wraiths, Machines... ), by mass too; was five classnames here (the
	// shalrath, super wrath, tarbaby, slime and scourge: all in a never group)
	if (qvr::mgroups::value (m.ed (), qvr::mgroups::Param::Throw) <= 0.0f)
	{
		return 2.0f;
	}
	// float mass = VR_Grapple_MonsterMass(m);
	mass = qc::VR_Grapple_MonsterMass (m);
	// if(mass <= cvar_hget(cvarh_vr_foegrab_throw_mass_always))
	t0 = mass <= qbi::cvar_hget (G->cvarh_vr_foegrab_throw_mass_always);
	if (t0)
	{
		// return 0;
		return 0.0f;
	}
	// if(mass <= cvar_hget(cvarh_vr_foegrab_throw_mass_hurt))
	t0 = mass <= qbi::cvar_hget (G->cvarh_vr_foegrab_throw_mass_hurt);
	if (t0)
	{
		// return 1;
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// systhrow (sysauditB Thrown 8): a thrown foe's launch towards `xYaw` (decls/vr.h): along the throw at the hands' own speed
// (xHandSpeed m/s: the engine's two hands, vr_foegrab.cpp throwDown) when faster than vr_foegrab_throw_push, else the push
// (was the push always), and vr_foegrab_throw_lift up. Uses makevectors.
glm::vec3 VR_FoeGrab_LaunchVel (float xYaw, float xHandSpeed)
{
	QCPP_VM ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * xYaw);
	const float push = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_foegrab_throw_push));
	const float lift = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_foegrab_throw_lift));
	return G->v_forward * qbi::max_ (push, xHandSpeed * qc::VRMetersToUnits ()) + glm::vec3 (0.0f, 0.0f, lift);
}

// vr_foegrab_throw.qc:40
float VR_FoeGrab_Throw (Ent m, float xYaw, float xTier, float xHandSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Throw);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	float tier, ternary, dummy, full, ternary_77506, ternary_77507, left, ternary_77509, share, ternary_77511, result,
	    ternary_77516, t0;
	glm::vec3 was, at;
	// float tier = xTier < 0 ? VR_FoeGrab_ThrowMassTier(m) : xTier;
	if (xTier < 0.0f)
	{
		t0 = qc::VR_FoeGrab_ThrowMassTier (m);
		ternary = t0;
	}
	else
	{
		ternary = xTier;
	}
	tier = ternary;
	// float dummy = VR_IsDummy(m);
	dummy = qc::VR_IsDummy (m);
	// float full = dummy ? m.vr_dummy_hpmax : (m.max_health > 0 ? m.max_health : m.health);
	if (dummy != 0.0f)
	{
		ternary_77506 = E (m)->vr_dummy_hpmax;
	}
	else
	{
		if (E (m)->max_health > 0.0f)
		{
			ternary_77507 = E (m)->max_health;
		}
		else
		{
			ternary_77507 = E (m)->health;
		}
		ternary_77506 = ternary_77507;
	}
	full = ternary_77506;
	// float left = dummy ? m.vr_dummy_hp : m.health;
	if (dummy != 0.0f)
	{
		ternary_77509 = E (m)->vr_dummy_hp;
	}
	else
	{
		ternary_77509 = E (m)->health;
	}
	left = ternary_77509;
	// float share = full > 0 ? left / full : 1;
	if (full > 0.0f)
	{
		ternary_77511 = left / full;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	share = ternary_77511;
	// if(tier >= 2 || (m.flags & (FL_FLY | FL_SWIM)))
	t0 = tier >= 2.0f;
	if (!QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)3.0f);
	}
	if (t0 || t1)
	{
		// result = 0;
		result = 0.0f;
		// else if(tier == 1 && share >= cvar_hget(cvarh_vr_foegrab_throw_hurt))
	}
	else
	{
		t0 = tier == 1.0f;
		if (QI (t0))
		{
			t1 = share >= qbi::cvar_hget (G->cvarh_vr_foegrab_throw_hurt);
		}
		if (t0 && t1)
		{
			// result = -1;
			result = -1.0f;
			// else if(dummy)
		}
		else if (dummy != 0.0f)
		{
			// result = 2;
			result = 2.0f;
			// else if(m.vr_knockdown || !m.vr_kd_chance_h || !canragdoll(m) || !VR_Knockdown_MakeRoom(m))
		}
		else
		{
			t0 = E (m)->vr_knockdown;
			t1 = t0 != 0.0f;
			if (!QI (t1))
			{
				t1 = !E (m)->vr_kd_chance_h;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = !bi::canragdoll (m);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = !qc::VR_Knockdown_MakeRoom (m);
			}
			if (t0 || t1)
			{
				// result = -2;
				result = -2.0f;
				// else
				// makevectors('0 1 0' * xYaw);
			}
			else
			{
				// vector was = m.velocity;
				was = E (m)->velocity;
				// m.velocity = v_forward * max(0, cvar_hget(cvarh_vr_foegrab_throw_push)) +
				// '0 0 1' * max(0, cvar_hget(cvarh_vr_foegrab_throw_lift));
				m.set (&qfields::velocity, qc::VR_FoeGrab_LaunchVel (xYaw, xHandSpeed));
				// result = VR_Knockdown_Start(m) ? 1 : -2;
				t0 = qc::VR_Knockdown_Start (m) != 0.0f;
				if (QI (t0))
				{
					ternary_77516 = 1.0f;
				}
				else
				{
					ternary_77516 = -2.0f;
				}
				result = ternary_77516;
				// if(result < 1)
				if (result < 1.0f)
				{
					// m.velocity = was; // (not knocked down: it stands, no shove)
					m.set (&qfields::velocity, was);
					// else
					// m.vr_rag_letgo = self;
				}
				else
				{
					m.set (&qfields::vr_rag_letgo, G->self);
					// m.vr_rag_letgo_hand = 0;
					m.set (&qfields::vr_rag_letgo_hand, 0.0f);
					// m.vr_rag_letgo_time = time;
					m.set (&qfields::vr_rag_letgo_time, G->time);
					// if(result < 1)
				}
			}
		}
	}
	if (result < 1.0f)
	{
		// VR_Haptic_Both(VR_Haptic_FoeHolds);
		qc::VR_Haptic_Both (G->VR_Haptic_FoeHolds);
	}
	// if(dummy)
	if (dummy != 0.0f)
	{
		// vector at = m.origin + '0 0 1' * (m.maxs_z + 8);
		at = E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z + 8.0f));
		// if(result == 2)
		if (result == 2.0f)
		{
			// floattext(at, "thrown", '0.4 1 0.4', 0.6);
			bi::floattext (at, qstr::thrown, glm::vec3 (0.400000006f, 1.0f, 0.400000006f), 0.600000024f);
			// return result;
			return result;
		}
		// else if(result == -1)
		if (result == -1.0f)
		{
			// floattext(at, sprintf("hurt it below %g%%", rint(cvar_hget(cvarh_vr_foegrab_throw_hurt) * 100)), '1 0.8 0.2', 0.6);
			F (OFS_RETURN) = qbi::rint (qbi::cvar_hget (G->cvarh_vr_foegrab_throw_hurt) * 100.0f);
			bi::sprintf (qstr::hurt_it_below_g, F (OFS_RETURN));
			bi::floattext (at, Str (QI (F (OFS_RETURN))), glm::vec3 (1.0f, 0.800000012f, 0.200000003f), 0.600000024f);
			// return result;
			return result;
		}
		// floattext(at, "never thrown", '1 0.3 0.2', 0.6);
		bi::floattext (at, qstr::never_thrown, glm::vec3 (1.0f, 0.300000012f, 0.200000003f), 0.600000024f);
	}
	// return result;
	return result;
}

// vr_foegrab_throw.qc:112
float VR_FoeGrab_HandOver (Ent self, Ent m, float xHand, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HandOver);
	// if(!VR_Hand_Free(self, xHand, VR_HANDFREE_FOE) || !isragdoll(m))
	if (!qc::VR_Hand_Free (self, xHand, qk::VR_HANDFREE_FOE) || !bi::isragdoll (m))
	{
		// return 0;
		return 0.0f;
	}
	// VR_Hand_Take(self, xHand, m);
	qc::VR_Hand_Take (self, xHand, m);
	// return 1;
	return 1.0f;
}

// vr_foegrab_throw.qc:126
float VR_FoeGrab_Lift (Ent m, float xUp, float xHold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Lift);
	float dummy, result, ternary, t0, t1;
	glm::vec3 was, v0;
	// float dummy = VR_IsDummy(m);
	dummy = qc::VR_IsDummy (m);
	// if(dummy)
	if (dummy != 0.0f)
	{
		// result = 2;
		result = 2.0f;
		// else if((m.flags & (FL_FLY | FL_SWIM)) || m.vr_knockdown || !m.vr_kd_chance_h || !canragdoll(m) || !VR_Knockdown_MakeRoom(m))
	}
	else
	{
		t0 = (float)((int)E (m)->flags & (int)3.0f);
		t1 = E (m)->vr_knockdown;
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !E (m)->vr_kd_chance_h;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !bi::canragdoll (m);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !qc::VR_Knockdown_MakeRoom (m);
		}
		if (t0 || t1)
		{
			// result = -2;
			result = -2.0f;
			// else
			// vector was = m.velocity;
		}
		else
		{
			was = E (m)->velocity;
			// m.velocity = '0 0 1' * max(0, xUp);
			v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::max_ (0.0f, xUp);
			m.set (&qfields::velocity, v0);
			// result = VR_Knockdown_Start(m) ? 1 : -2;
			t0 = qc::VR_Knockdown_Start (m) != 0.0f;
			if (QI (t0))
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = -2.0f;
			}
			result = ternary;
			// if(result == 1)
			if (result == 1.0f)
			{
				// m.vr_kd_until = max(m.vr_kd_until, time + xHold * VR_KD_DownScale(m));
				t0 = xHold * qc::VR_KD_DownScale (m);
				m.set (&qfields::vr_kd_until, qbi::max_ (E (m)->vr_kd_until, G->time + t0));
				// else
				// m.velocity = was; // (not knocked down: it stands, no hop)
			}
			else
			{
				m.set (&qfields::velocity, was);
				// if(result < 1)
			}
		}
	}
	if (result < 1.0f)
	{
		// VR_Haptic_Both(VR_Haptic_FoeHolds); // (it holds its ground)
		qc::VR_Haptic_Both (G->VR_Haptic_FoeHolds);
	}
	// if(dummy)
	if (dummy != 0.0f)
	{
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "lifted", '0.4 1 0.4', 0.6);
		bi::floattext (E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z + 8.0f)),
		               qstr::lifted,
		               glm::vec3 (0.400000006f, 1.0f, 0.400000006f),
		               0.600000024f);
	}
	// return result;
	return result;
}

// vr_foegrab_throw.qc:165
float VR_FoeGrab_BreakFree (Ent m, float xDist, float xSound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_BreakFree);
	float t0;
	// if(VR_Carry_Held(self, cVR_OffHand) == m)
	t0 = qc::VR_Carry_Held (G->self, qk::cVR_OffHand) == m;
	if (QI (t0))
	{
		// VR_Hand_Release(self, cVR_OffHand, "throw");
		qc::VR_Hand_Release (G->self, qk::cVR_OffHand, qstr::throw_);
	}
	// if(VR_Carry_Held(self, cVR_MainHand) == m)
	t0 = qc::VR_Carry_Held (G->self, qk::cVR_MainHand) == m;
	if (QI (t0))
	{
		// VR_Hand_Release(self, cVR_MainHand, "throw");
		qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::throw_);
	}
	// VR_EnemyShove_Push(self, self.origin - m.origin, xDist);
	qc::VR_EnemyShove_Push (G->self, E (G->self)->origin - E (m)->origin, xDist);
	// if(xSound)
	if (xSound != 0.0f)
	{
		// sound(self, CHAN_AUTO, "vr/shove.wav", 1, ATTN_NORM); // (the shove's)
		qc::sound (G->self, qk::CHAN_AUTO, qstr::vr_shove_wav, 1.0f, qk::ATTN_NORM);
		// dprint("foegrab: break free plays vr/shove.wav\n");
		bi::dprint (qstr::foegrab_break_free_plays_vr_shove);
	}
	// m.vr_kd_until = time;
	m.set (&qfields::vr_kd_until, G->time);
	// VR_Haptic_Both(VR_Haptic_FoeBreakFree);
	qc::VR_Haptic_Both (G->VR_Haptic_FoeBreakFree);
	// return 1;
	return 1.0f;
}

// (foeshove2; the engine's vr_foegrab.cpp shoveOffStep asks it) The Shove pose keys of `m`, an enemy held by a limb as
// an active ragdoll that shoves its holder off: its pose kind * 100 + its keys' class as VR_AGK_Keys picks the Shove's
// (its weapon's; a gun held in one hand: the pistol's). -1: no armed humanoid, no keys (the engine makes the push from
// its own arms).
float VR_FoeGrab_ShoveKeys (Ent m)
{
	QCPP_VM ();
	if (E (m)->vr_ag == 0.0f)
	{
		return -1.0f;
	}
	const Ent p = E (m)->vr_ag_prop;
	float cls_ = qc::VR_AGK_Class (m, p);
	if (qc::VR_AGK_IsGun (cls_) != 0.0f && cls_ != 17.0f && cls_ != 6.0f && qc::VR_AGH_Hands (m, p) == 1.0f)
	{
		cls_ = 17.0f; // (VR_AGK_PISTOL; not two guns, VR_AGK_TWOGUNS: VR_AGK_Keys' vr_agk_gun)
	}
	return qc::VR_AM_PoseKind (E (m)->vr_ag_kind) * 100.0f + cls_;
}

// vr_foegrab_throw.qc:191
glm::vec3 VR_FoeGrab_HeadZone (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HeadZone);
	float t3;
	glm::vec3 r;
	// if(!VR_Decap_HeadZone(m))
	t3 = qc::VR_Decap_HeadZone (m);
	if (!QI (t3))
	{
		// return '0 0 0';
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// r_x = xHeadForward;
	r.x = G->xHeadForward;
	// r_y = xHeadUp;
	r.y = G->xHeadUp;
	// r_z = xHeadRadius;
	r.z = G->xHeadRadius;
	// return r;
	return r;
}

// vr_foegrab_throw.qc:205
float VR_FoeGrab_HeadLeft (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HeadLeft);
	float ternary;
	bool t0;
	// return VR_Decap_HeadZone(m) ? xHeadLeft : 0;
	t0 = qc::VR_Decap_HeadZone (m) != 0.0f;
	if (t0)
	{
		ternary = G->xHeadLeft;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_foegrab_throw.qc:214
void VR_FoeGrab_Crack (Ent self, Ent m, float xVolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Crack);
	float hands;
	// if(xVolume <= 0)
	if (xVolume <= 0.0f)
	{
		// return;
		return;
	}
	// float hands = min(1, 0.7 * xVolume);
	hands = qbi::min_ (1.0f, 0.699999988f * xVolume);
	// sound(self, VRGetHandChannel(cVR_OffHand), "vr/necksnap.wav", hands, ATTN_NORM);
	qc::sound (self, 9.0f, qstr::vr_necksnap_wav, hands, qk::ATTN_NORM);
	// sound(self, VRGetHandChannel(cVR_MainHand), "vr/necksnap.wav", hands, ATTN_NORM);
	qc::sound (self, 8.0f, qstr::vr_necksnap_wav, hands, 1.0f);
	// if(m != world)
	if (m != G->world)
	{
		// sound(m, CHAN_VOICE, "vr/necksnap.wav", min(1, xVolume), ATTN_NORM);
		qc::sound (m, qk::CHAN_VOICE, qstr::vr_necksnap_wav, qbi::min_ (1.0f, xVolume), qk::ATTN_NORM);
	}
	// };
}

namespace
{
// `m`, held by player `by`'s hands, dies in them (the neck snapped, a limb torn off): down as a ragdoll first if it
// stands and can, then killed by `by` as by a blow, a zombie for good. True: its ragdoll is there to hold.
[[nodiscard]] float killHeld (Ent by, Ent m)
{
	QCPP_VM ();
	float t0, t1;
	// float down = m.vr_knockdown == 1 && isragdoll(m);
	t0 = E (m)->vr_knockdown == 1.0f;
	if (QI (t0))
	{
		bi::isragdoll (m);
	}
	float down = t0 && F (OFS_RETURN);
	// if(!down && !m.vr_knockdown && m.vr_kd_chance_h && !(m.flags & (FL_FLY | FL_SWIM)) && canragdoll(m) &&
	t0 = !down && !E (m)->vr_knockdown;
	t1 = E (m)->vr_kd_chance_h;
	t0 = (t0 && t1) && !(float)((int)E (m)->flags & (int)3.0f);
	if (QI (t0))
	{
		bi::canragdoll (m);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// VR_Knockdown_MakeRoom(m))
		F (OFS_RETURN) = qc::VR_Knockdown_MakeRoom (m);
	}
	if (t0 && F (OFS_RETURN))
	{
		// m.velocity = '0 0 0';
		m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// down = VR_Knockdown_Start(m);
		down = qc::VR_Knockdown_Start (m);
	}
	// m.vr_death_hit = 1;
	m.set (&qfields::vr_death_hit, 1.0f);
	// m.vr_death_hitpos = '0 0 0';
	m.set (&qfields::vr_death_hitpos, glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.health = -1;
	m.set (&qfields::health, -1.0f);
	// if(!VR_AD_NeckSnapKilled(m, self)) // AD support: an AD monster dies by AD's Killed (vr_ad_monsters.qc)
	t0 = qc::VR_AD_NeckSnapKilled (m, by);
	if (!QI (t0))
	{
		// if(VR_Limb_IsZombie(m))
		t0 = qc::VR_Limb_IsZombie (m) != 0.0f;
		if (QI (t0))
		{
			// m.th_die = VR_Decap_ZombieDie; // (its death code gibs it)
			m.set (&qfields::th_die, G->VR_Decap_ZombieDie);
		}
		// Killed(m, self); (sysdmg, A Damage 12: the kill tail too: T_Kill)
		qc::T_Kill (m, by, by, 1.0f);
	}
	// m.vr_death_hit = 1; // (its ragdoll, made later standing, collapses)
	m.set (&qfields::vr_death_hit, 1.0f);
	return down;
}
} // namespace

// vr_foegrab_throw.qc:235
float VR_FoeGrab_NeckSnap (Ent m, float xVolume, float xRagdoll)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_NeckSnap);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	float full, ternary, dmg, down, ternary_77511, t0;
	int was, ternary_77506, ternary_77507, ternary_77509, ternary_77510;
	// if(VR_IsDummy(m))
	t0 = qc::VR_IsDummy (m) != 0.0f;
	if (QI (t0))
	{
		// VR_FoeGrab_Crack(m, xVolume);
		qc::VR_FoeGrab_Crack (game::self (), m, xVolume);
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "neck snapped", '0.4 1 0.4', 0.6);
		bi::floattext (E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z + 8.0f)),
		               qstr::neck_snapped,
		               glm::vec3 (0.400000006f, 1.0f, 0.400000006f),
		               0.600000024f);
		// VR_Haptic_Both(VR_Haptic_NeckSnap);
		qc::VR_Haptic_Both (G->VR_Haptic_NeckSnap);
		// return 2;
		return 2.0f;
	}
	// if(m.health <= 0 || !(m.flags & FL_MONSTER) || m.takedamage == DAMAGE_NO)
	t0 = E (m)->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
	}
	if ((t0 || t1) || E (m)->takedamage == qk::DAMAGE_NO)
	{
		// return 0;
		return 0.0f;
	}
	// if(!monstergroupget(m, MGP_SNAPKILLS))
	t0 = bi::monstergroupget (m, qk::MGP_SNAPKILLS);
	if (!QI (t0))
	{
		// float full = m.max_health > 0 ? m.max_health : m.health;
		if (E (m)->max_health > 0.0f)
		{
			ternary = E (m)->max_health;
		}
		else
		{
			ternary = E (m)->health;
		}
		full = ternary;
		// float dmg = max(1, rint(full * max(0, cvar_hget(cvarh_vr_foegrab_necksnap_tough))));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_foegrab_necksnap_tough);
		dmg = qbi::max_ (1.0f, qbi::rint (full * qbi::max_ (0.0f, F (OFS_RETURN))));
		// VR_FoeGrab_Crack(m, xVolume * 0.6);
		qc::VR_FoeGrab_Crack (game::self (), m, xVolume * 0.600000024f);
		// VR_Haptic_Both(VR_Haptic_NeckCrack);
		qc::VR_Haptic_Both (G->VR_Haptic_NeckCrack);
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "its neck holds", '1 0.7 0.3', 0.6);
		bi::floattext (E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z + 8.0f)),
		               qstr::its_neck_holds,
		               glm::vec3 (1.0f, 0.699999988f, 0.300000012f),
		               0.600000024f);
		// m.classname, dmg, m.health, full));
		bi::dprint (bi::sprintf (qstr::necksnap_s_s_neck_holds_its, E (m)->classname.bits (), dmg, E (m)->health, full));
		// T_Damage(m, self, self, dmg);
		qc::T_Damage (m, G->self, G->self, dmg);
		// return 2;
		return 2.0f;
	}
	// string was = m.vr_knockdown == 1 ? (m.vr_kd_stagger ? "staggering" : "knocked down") : "standing";
	if (E (m)->vr_knockdown == 1.0f)
	{
		if (E (m)->vr_kd_stagger != 0.0f)
		{
			ternary_77506 = qstr::staggering.id ();
		}
		else
		{
			ternary_77506 = qstr::knocked_down.id ();
		}
		ternary_77507 = ternary_77506;
	}
	else
	{
		ternary_77507 = qstr::standing.id ();
	}
	was = ternary_77507;
	down = killHeld (G->self, m);
	// VR_FoeGrab_Crack(m, xVolume);
	qc::VR_FoeGrab_Crack (game::self (), m, xVolume);
	// VR_Haptic_Both(VR_Haptic_NeckBreak);
	qc::VR_Haptic_Both (G->VR_Haptic_NeckBreak);
	// xRagdoll ? "a ragdoll" : "held standing", down ? "its ragdoll held" : "no ragdoll", killed_monsters));
	if (xRagdoll != 0.0f)
	{
		ternary_77509 = qstr::a_ragdoll.id ();
	}
	else
	{
		ternary_77509 = qstr::held_standing.id ();
	}
	if (down != 0.0f)
	{
		ternary_77510 = qstr::its_ragdoll_held.id ();
	}
	else
	{
		ternary_77510 = qstr::no_ragdoll.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::necksnap_s_s_neck_snapped_s, E (m)->classname.bits (), was, ternary_77509, ternary_77510, G->killed_monsters));
	// return down ? 1 : 3;
	if (down != 0.0f)
	{
		ternary_77511 = 1.0f;
		return ternary_77511;
	}
	ternary_77511 = 3.0f;
	return ternary_77511;
}
// (limbrip; the engine's vr_foegrab_rip.cpp limbRipCheck measured the pull and calls it) Hand `xHand` of self (a player)
// tears the limb `xBone` hangs by (its joint's bone; below 0 the head) off `m`, held by it: it dies of it, the player's
// kill, a zombie for good, by the same cut, stump and piece as a blade's (vr_limbs, vr_decap), and the piece stays in the
// hand, moved by `xWay` (the limb had fallen behind the hand). One already dead in the hands only loses the limb.
// 0: not this one (its group, the settings, a limb that can't come off); -1: only with Quad Damage or Berserk; 1: torn.
float VR_FoeGrab_LimbRip (Ent m, float xHand, float xBone, glm::vec3 xWay)
{
	QCPP_VM ();
	const Ent p = G->self;
	const bool head = xBone < 0.0f;
	const float rule = qvr::vr_foegrab_rip.value;
	const float kind = qvr::mgroups::value (m.ed (), qvr::mgroups::Param::LimbRip);
	if (rule <= 0.0f || kind <= 0.0f || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER))
	{
		return 0.0f;
	}
	const bool power = E (p)->super_damage_finished > G->time || E (p)->dw_berserk_finished > G->time;
	if (kind < 2.0f && rule < 2.0f && !power)
	{
		return -1.0f;
	}
	const bool live = E (m)->health > 0.0f;
	if ((live && E (m)->takedamage == 0.0f) || !(head ? qc::VR_Decap_Allowed (m) : qc::VR_Limb_Allowed (m)))
	{
		return 0.0f;
	}
	const glm::vec3 vel = (xHand == qk::cVR_OffHand ? E (p)->offhandthrowvel : E (p)->handthrowvel) * qc::VRMetersToUnits ();
	const float cutBefore = bi::ragdolllimbs (m, 2.0f);
	G->vr_limb_last = G->world;
	G->vr_decap_lasthead = G->world;
	if (live)
	{
		// (Armed as a blow: its death cuts it before the death code asks what is left of it.)
		if (head)
		{
			qc::VR_Decap_Arm (m, p, E (m)->origin, vel, VR_DECAP_TORN);
		}
		else
		{
			qc::VR_Limb_Arm (m, p, E (m)->origin, vel, VR_DECAP_TORN, xBone);
		}
		(void)killHeld (p, m);
	}
	if (bi::ragdolllimbs (m, 2.0f) == cutBefore)
	{
		// (Dead already, or the gore's chances left it on.)
		if ((head ? qc::VR_Decap_Cut (m, p, vel, VR_DECAP_TORN)
		          : qc::VR_Limb_Cut (m, p, vel, VR_DECAP_TORN, xBone, live)) == 0.0f)
		{
			return live ? 1.0f : 0.0f;
		}
	}
	const Ent piece = head ? Ent (G->vr_decap_lasthead) : Ent (G->vr_limb_last);
	qc::VR_Hand_Release (p, xHand, qstr::letgo);
	qc::VR_Haptic_NeckBreak (xHand);
	if (piece != G->world)
	{
		qc::VR_Limb_EndTorn (piece); // (its blood bursts out as it comes off)
		// (Into the closed hand: where the ragdoll's hold had it, it hung beside the hand. grip::serverTake `torn`.)
		bi::setorigin (piece, E (piece)->origin + xWay);
		G->vr_carry_asheld = 3.0f;
		qc::VR_Carry_Start (p, xHand, piece);
		G->vr_carry_asheld = 0.0f;
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FoeGrab_ThrowMassTier ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_ThrowMassTier (Ent (I (OFS_PARM0)));
}
void VR_FoeGrab_Throw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Throw (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_FoeGrab_HandOver ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_HandOver (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_Lift ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Lift (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_BreakFree ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_BreakFree (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_ShoveKeys ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_ShoveKeys (Ent (I (OFS_PARM0)));
}
void VR_FoeGrab_HeadZone ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FoeGrab_HeadZone (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_FoeGrab_HeadLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_HeadLeft (Ent (I (OFS_PARM0)));
}
void VR_FoeGrab_Crack ()
{
	float* const qg = qcvm->globals;
	qc::VR_FoeGrab_Crack (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FoeGrab_NeckSnap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_NeckSnap (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_LimbRip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_LimbRip (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), QV (OFS_PARM3));
}
} // namespace qct
