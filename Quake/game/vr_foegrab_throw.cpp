// vr_foegrab_throw.cpp -- the game code of QuakeC's vr_foegrab_throw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "gview/vr_foegrab_throw.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int canragdoll = 159;
constexpr int makevectors = 2;
constexpr int floattext = 270;
constexpr int sprintf = 65;
constexpr int isragdoll = 149;
constexpr int dprint = 22;
constexpr int monstergroupget = 165;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_foegrab_throw.qc:16
float VR_FoeGrab_ThrowMassTier (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_ThrowMassTier, 11);
	float mass;
	int c;
	bool t0;
	// string c = m.classname;
	c = E(m)->classname.id ();
	// if(c == "monster_shalrath" || c == "monster_super_wrath" || c == "monster_tarbaby" || c == "monster_slime" ||
	t0 = QCPP_SEQ(c, QSTR(53653, "monster_shalrath")) || QCPP_SEQ(c, QSTR(53774, "monster_super_wrath"));
	t0 = t0 || QCPP_SEQ(c, QSTR(53521, "monster_tarbaby"));
	t0 = t0 || QCPP_SEQ(c, QSTR(56476, "monster_slime"));
	// c == "monster_scourge")
	if (t0 || QCPP_SEQ(c, QSTR(53656, "monster_scourge")))
	{
		// return 2;
		return 2.0f;
	}
	// float mass = VR_Grapple_MonsterMass(m);
	mass = qc::VR_Grapple_MonsterMass(m);
	// if(mass <= cvar_hget(cvarh_vr_foegrab_throw_mass_always))
	t0 = mass <= qbi::cvar_hget(G->cvarh_vr_foegrab_throw_mass_always);
	if (t0)
	{
		// return 0;
		return 0.0f;
	}
	// if(mass <= cvar_hget(cvarh_vr_foegrab_throw_mass_hurt))
	t0 = mass <= qbi::cvar_hget(G->cvarh_vr_foegrab_throw_mass_hurt);
	if (t0)
	{
		// return 1;
		return 1.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_foegrab_throw.qc:40
float VR_FoeGrab_Throw (int m, float xYaw, float xTier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Throw, 2);
	float t1 = F(86398); // (read before written on a path: the VM's slot)
	float tier, ternary, dummy, full, ternary_77506, ternary_77507, left, ternary_77509, share, ternary_77511, result, ternary_77516, t0;
	glm::vec3 was, at, v0, v1;
	// float tier = xTier < 0 ? VR_FoeGrab_ThrowMassTier(m) : xTier;
	if (xTier < 0.0f)
	{
		t0 = qc::VR_FoeGrab_ThrowMassTier(m);
		ternary = t0;
	}
	else
	{
		ternary = xTier;
	}
	tier = ternary;
	// float dummy = VR_IsDummy(m);
	dummy = qc::VR_IsDummy(m);
	// float full = dummy ? m.vr_dummy_hpmax : (m.max_health > 0 ? m.max_health : m.health);
	if (dummy != 0.0f)
	{
		ternary_77506 = E(m)->vr_dummy_hpmax;
	}
	else
	{
		if (E(m)->max_health > 0.0f)
		{
			ternary_77507 = E(m)->max_health;
		}
		else
		{
			ternary_77507 = E(m)->health;
		}
		ternary_77506 = ternary_77507;
	}
	full = ternary_77506;
	// float left = dummy ? m.vr_dummy_hp : m.health;
	if (dummy != 0.0f)
	{
		ternary_77509 = E(m)->vr_dummy_hp;
	}
	else
	{
		ternary_77509 = E(m)->health;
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
	if (!QI(t0))
	{
		t1 = (float)((int)E(m)->flags & (int)3.0f);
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
		if (QI(t0))
		{
			t1 = share >= qbi::cvar_hget(G->cvarh_vr_foegrab_throw_hurt);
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
			t0 = E(m)->vr_knockdown;
			t1 = t0 != 0.0f;
			if (!QI(t1))
			{
				t1 = !E(m)->vr_kd_chance_h;
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				t1 = !QBUILTINF(qb::canragdoll, m);
			}
			t0 = t0 || t1;
			if (!QI(t0))
			{
				t1 = !qc::VR_Knockdown_MakeRoom(m);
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
				QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * xYaw);
				// vector was = m.velocity;
				was = E(m)->velocity;
				// m.velocity = v_forward * max(0, cvar_hget(cvarh_vr_foegrab_throw_push)) +
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_foegrab_throw_push);
				v0 = G->v_forward * qbi::max_(0.0f, F(OFS_RETURN));
				// '0 0 1' * max(0, cvar_hget(cvarh_vr_foegrab_throw_lift));
				v1 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_foegrab_throw_lift));
				Ent (m).set (&qfields::velocity, v0 + v1);
				// result = VR_Knockdown_Start(m) ? 1 : -2;
				t0 = qc::VR_Knockdown_Start(m) != 0.0f;
				if (QI(t0))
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
					Ent (m).set (&qfields::velocity, was);
					// else
					// m.vr_rag_letgo = self;
				}
				else
				{
					Ent (m).set (&qfields::vr_rag_letgo, G->self);
					// m.vr_rag_letgo_hand = 0;
					Ent (m).set (&qfields::vr_rag_letgo_hand, 0.0f);
					// m.vr_rag_letgo_time = time;
					Ent (m).set (&qfields::vr_rag_letgo_time, G->time);
					// if(result < 1)
				}
			}
		}
	}
	if (result < 1.0f)
	{
		// VR_Haptic_Both(VR_Haptic_FoeHolds);
		qc::VR_Haptic_Both(G->VR_Haptic_FoeHolds.num ());
	}
	// if(dummy)
	if (dummy != 0.0f)
	{
		// vector at = m.origin + '0 0 1' * (m.maxs_z + 8);
		at = E(m)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(m)->maxs.z + 8.0f));
		// if(result == 2)
		if (result == 2.0f)
		{
			// floattext(at, "thrown", '0.4 1 0.4', 0.6);
			QBUILTIN(qb::floattext, at, QSTR(55241, "thrown"), glm::vec3(0.400000006f, 1.0f, 0.400000006f), 0.600000024f);
			// return result;
			return result;
		}
		// else if(result == -1)
		if (result == -1.0f)
		{
			// floattext(at, sprintf("hurt it below %g%%", rint(cvar_hget(cvarh_vr_foegrab_throw_hurt) * 100)), '1 0.8 0.2', 0.6);
			F(OFS_RETURN) = qbi::rint(qbi::cvar_hget(G->cvarh_vr_foegrab_throw_hurt) * 100.0f);
			QBUILTIN(qb::sprintf, QSTR(63912, "hurt it below %g%%"), F(OFS_RETURN));
			QBUILTIN(qb::floattext, at, F(OFS_RETURN), glm::vec3(1.0f, 0.800000012f, 0.200000003f), 0.600000024f);
			// return result;
			return result;
		}
		// floattext(at, "never thrown", '1 0.3 0.2', 0.6);
		QBUILTIN(qb::floattext, at, QSTR(63916, "never thrown"), glm::vec3(1.0f, 0.300000012f, 0.200000003f), 0.600000024f);
	}
	// return result;
	return result;
}

// vr_foegrab_throw.qc:112
float VR_FoeGrab_HandOver (int m, float xHand, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HandOver, 4);
	// if(!VR_Hand_Free(self, xHand, VR_HANDFREE_FOE) || !isragdoll(m))
	if (!qc::VR_Hand_Free(G->self.ofs (), xHand, G->VR_ATT_DAGGER_) || !QBUILTINF(qb::isragdoll, m))
	{
		// return 0;
		return 0.0f;
	}
	// VR_Hand_Take(self, xHand, m);
	qc::VR_Hand_Take(G->self.ofs (), xHand, m);
	// return 1;
	return 1.0f;
}

// vr_foegrab_throw.qc:126
float VR_FoeGrab_Lift (int m, float xUp, float xHold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Lift, 2);
	float dummy, result, ternary, t0, t1;
	glm::vec3 was, v0;
	// float dummy = VR_IsDummy(m);
	dummy = qc::VR_IsDummy(m);
	// if(dummy)
	if (dummy != 0.0f)
	{
		// result = 2;
		result = 2.0f;
		// else if((m.flags & (FL_FLY | FL_SWIM)) || m.vr_knockdown || !m.vr_kd_chance_h || !canragdoll(m) || !VR_Knockdown_MakeRoom(m))
	}
	else
	{
		t0 = (float)((int)E(m)->flags & (int)3.0f);
		t1 = E(m)->vr_knockdown;
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = !E(m)->vr_kd_chance_h;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = !QBUILTINF(qb::canragdoll, m);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = !qc::VR_Knockdown_MakeRoom(m);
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
			was = E(m)->velocity;
			// m.velocity = '0 0 1' * max(0, xUp);
			v0 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::max_(0.0f, xUp);
			Ent (m).set (&qfields::velocity, v0);
			// result = VR_Knockdown_Start(m) ? 1 : -2;
			t0 = qc::VR_Knockdown_Start(m) != 0.0f;
			if (QI(t0))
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
				t0 = xHold * qc::VR_KD_DownScale(m);
				F(OFS_RETURN) = qbi::max_(E(m)->vr_kd_until, G->time + t0);
				Ent (m).set (&qfields::vr_kd_until, F(OFS_RETURN));
				// else
				// m.velocity = was; // (not knocked down: it stands, no hop)
			}
			else
			{
				Ent (m).set (&qfields::velocity, was);
				// if(result < 1)
			}
		}
	}
	if (result < 1.0f)
	{
		// VR_Haptic_Both(VR_Haptic_FoeHolds); // (it holds its ground)
		qc::VR_Haptic_Both(G->VR_Haptic_FoeHolds.num ());
	}
	// if(dummy)
	if (dummy != 0.0f)
	{
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "lifted", '0.4 1 0.4', 0.6);
		QBUILTIN(qb::floattext, E(m)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(m)->maxs.z + 8.0f)), QSTR(63920, "lifted"), glm::vec3(0.400000006f, 1.0f, 0.400000006f), 0.600000024f);
	}
	// return result;
	return result;
}

// vr_foegrab_throw.qc:165
float VR_FoeGrab_BreakFree (int m, float xDist, float xSound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_BreakFree, 3);
	float t0;
	// if(VR_Carry_Held(self, cVR_OffHand) == m)
	t0 = qc::VR_Carry_Held(G->self.ofs (), G->cVR_OffHand) == m;
	if (QI(t0))
	{
		// VR_Hand_Release(self, cVR_OffHand, "throw");
		qc::VR_Hand_Release(G->self.ofs (), G->cVR_OffHand, QSTR(54258, "throw"));
	}
	// if(VR_Carry_Held(self, cVR_MainHand) == m)
	t0 = qc::VR_Carry_Held(G->self.ofs (), G->TRUE_) == m;
	if (QI(t0))
	{
		// VR_Hand_Release(self, cVR_MainHand, "throw");
		qc::VR_Hand_Release(G->self.ofs (), G->TRUE_, QSTR(54258, "throw"));
	}
	// VR_EnemyShove_Push(self, self.origin - m.origin, xDist);
	qc::VR_EnemyShove_Push(G->self.ofs (), E(G->self)->origin - E(m)->origin, xDist);
	// if(xSound)
	if (xSound != 0.0f)
	{
		// sound(self, CHAN_AUTO, "vr/shove.wav", 1, ATTN_NORM); // (the shove's)
		qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(54567, "vr/shove.wav"), 1.0f, G->TRUE_);
		// dprint("foegrab: break free plays vr/shove.wav\n");
		QBUILTIN(qb::dprint, QSTR(63921, "foegrab: break free plays vr/shove.wav\n"));
	}
	// m.vr_kd_until = time;
	Ent (m).set (&qfields::vr_kd_until, G->time);
	// VR_Haptic_Both(VR_Haptic_FoeBreakFree);
	qc::VR_Haptic_Both(G->VR_Haptic_FoeBreakFree.num ());
	// return 1;
	return 1.0f;
}

// vr_foegrab_throw.qc:191
glm::vec3 VR_FoeGrab_HeadZone (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HeadZone, 2);
	float t3;
	glm::vec3 r;
	// if(!VR_Decap_HeadZone(m))
	t3 = qc::VR_Decap_HeadZone(m);
	if (!QI(t3))
	{
		// return '0 0 0';
		return glm::vec3(0.0f, 0.0f, 0.0f);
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
float VR_FoeGrab_HeadLeft (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HeadLeft, 2);
	float ternary;
	bool t0;
	// return VR_Decap_HeadZone(m) ? xHeadLeft : 0;
	t0 = qc::VR_Decap_HeadZone(m) != 0.0f;
	if (t0)
	{
		ternary = G->xHeadLeft;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_foegrab_throw.qc:214
void VR_FoeGrab_Crack (int m, float xVolume)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Crack, 2);
	float hands;
	// if(xVolume <= 0)
	if (xVolume <= 0.0f)
	{
		// return;
		return;
	}
	// float hands = min(1, 0.7 * xVolume);
	hands = qbi::min_(1.0f, 0.699999988f * xVolume);
	// sound(self, VRGetHandChannel(cVR_OffHand), "vr/necksnap.wav", hands, ATTN_NORM);
	qc::sound(G->self.ofs (), 9.0f, QSTR(61159, "vr/necksnap.wav"), hands, G->TRUE_);
	// sound(self, VRGetHandChannel(cVR_MainHand), "vr/necksnap.wav", hands, ATTN_NORM);
	qc::sound(G->self.ofs (), 8.0f, QSTR(61159, "vr/necksnap.wav"), hands, G->TRUE_);
	// if(m != world)
	if (m != G->world.ofs ())
	{
		// sound(m, CHAN_VOICE, "vr/necksnap.wav", min(1, xVolume), ATTN_NORM);
		F(OFS_RETURN) = qbi::min_(1.0f, xVolume);
		qc::sound(m, G->VR_ATT_DAGGER_, QSTR(61159, "vr/necksnap.wav"), F(OFS_RETURN), G->TRUE_);
	}
	// };
}

// vr_foegrab_throw.qc:235
float VR_FoeGrab_NeckSnap (int m, float xVolume, float xRagdoll)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_NeckSnap, 2);
	float t1 = F(86398); // (read before written on a path: the VM's slot)
	float full, ternary, dmg, down, ternary_77511, t0;
	int was, ternary_77506, ternary_77507, ternary_77509, ternary_77510;
	// if(VR_IsDummy(m))
	t0 = qc::VR_IsDummy(m) != 0.0f;
	if (QI(t0))
	{
		// VR_FoeGrab_Crack(m, xVolume);
		qc::VR_FoeGrab_Crack(m, xVolume);
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "neck snapped", '0.4 1 0.4', 0.6);
		QBUILTIN(qb::floattext, E(m)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(m)->maxs.z + 8.0f)), QSTR(63922, "neck snapped"), glm::vec3(0.400000006f, 1.0f, 0.400000006f), 0.600000024f);
		// VR_Haptic_Both(VR_Haptic_NeckSnap);
		qc::VR_Haptic_Both(G->VR_Haptic_NeckSnap.num ());
		// return 2;
		return 2.0f;
	}
	// if(m.health <= 0 || !(m.flags & FL_MONSTER) || m.takedamage == DAMAGE_NO)
	t0 = E(m)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(m)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || E(m)->takedamage == G->cVR_OffHand)
	{
		// return 0;
		return 0.0f;
	}
	// if(!monstergroupget(m, MGP_SNAPKILLS))
	t0 = QBUILTINF(qb::monstergroupget, m, G->IID_CELLS_);
	if (!QI(t0))
	{
		// float full = m.max_health > 0 ? m.max_health : m.health;
		if (E(m)->max_health > 0.0f)
		{
			ternary = E(m)->max_health;
		}
		else
		{
			ternary = E(m)->health;
		}
		full = ternary;
		// float dmg = max(1, rint(full * max(0, cvar_hget(cvarh_vr_foegrab_necksnap_tough))));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_foegrab_necksnap_tough);
		dmg = qbi::max_(1.0f, qbi::rint(full * qbi::max_(0.0f, F(OFS_RETURN))));
		// VR_FoeGrab_Crack(m, xVolume * 0.6);
		qc::VR_FoeGrab_Crack(m, xVolume * 0.600000024f);
		// VR_Haptic_Both(VR_Haptic_NeckCrack);
		qc::VR_Haptic_Both(G->VR_Haptic_NeckCrack.num ());
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "its neck holds", '1 0.7 0.3', 0.6);
		QBUILTIN(qb::floattext, E(m)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(m)->maxs.z + 8.0f)), QSTR(63923, "its neck holds"), glm::vec3(1.0f, 0.699999988f, 0.300000012f), 0.600000024f);
		// m.classname, dmg, m.health, full));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63927, "necksnap: %s's neck holds (its monster group's Neck Snap Kil..."), E(m)->classname.bits (), dmg, E(m)->health, full));
		// T_Damage(m, self, self, dmg);
		qc::T_Damage(m, G->self.ofs (), G->self.ofs (), dmg);
		// return 2;
		return 2.0f;
	}
	// string was = m.vr_knockdown == 1 ? (m.vr_kd_stagger ? "staggering" : "knocked down") : "standing";
	if (E(m)->vr_knockdown == 1.0f)
	{
		if (E(m)->vr_kd_stagger != 0.0f)
		{
			ternary_77506 = QSTR(59348, "staggering");
		}
		else
		{
			ternary_77506 = QSTR(58549, "knocked down");
		}
		ternary_77507 = ternary_77506;
	}
	else
	{
		ternary_77507 = QSTR(58499, "standing");
	}
	was = ternary_77507;
	// float down = m.vr_knockdown == 1 && isragdoll(m);
	t0 = E(m)->vr_knockdown == 1.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::isragdoll, m);
	}
	down = t0 && F(OFS_RETURN);
	// if(!down && !m.vr_knockdown && m.vr_kd_chance_h && !(m.flags & (FL_FLY | FL_SWIM)) && canragdoll(m) &&
	t0 = !down && !E(m)->vr_knockdown;
	t1 = E(m)->vr_kd_chance_h;
	t0 = (t0 && t1) && !(float)((int)E(m)->flags & (int)3.0f);
	if (QI(t0))
	{
		QBUILTIN(qb::canragdoll, m);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// VR_Knockdown_MakeRoom(m))
		F(OFS_RETURN) = qc::VR_Knockdown_MakeRoom(m);
	}
	if (t0 && F(OFS_RETURN))
	{
		// m.velocity = '0 0 0';
		Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// down = VR_Knockdown_Start(m);
		down = qc::VR_Knockdown_Start(m);
	}
	// m.vr_death_hit = 1;
	Ent (m).set (&qfields::vr_death_hit, 1.0f);
	// m.vr_death_hitpos = '0 0 0';
	Ent (m).set (&qfields::vr_death_hitpos, glm::vec3(0.0f, 0.0f, 0.0f));
	// m.health = -1;
	Ent (m).set (&qfields::health, -1.0f);
	// if(!VR_AD_NeckSnapKilled(m, self)) // AD support: an AD monster dies by AD's Killed (vr_ad_monsters.qc)
	t0 = qc::VR_AD_NeckSnapKilled(m, G->self.ofs ());
	if (!QI(t0))
	{
		// if(VR_Limb_IsZombie(m))
		t0 = qc::VR_Limb_IsZombie(m) != 0.0f;
		if (QI(t0))
		{
			// m.th_die = VR_Decap_ZombieDie; // (its death code gibs it)
			Ent (m).set (&qfields::th_die, G->VR_Decap_ZombieDie);
		}
		// Killed(m, self);
		qc::Killed(m, G->self.ofs ());
	}
	// m.vr_death_hit = 1; // (its ragdoll, made later standing, collapses)
	Ent (m).set (&qfields::vr_death_hit, 1.0f);
	// VR_FoeGrab_Crack(m, xVolume);
	qc::VR_FoeGrab_Crack(m, xVolume);
	// VR_Haptic_Both(VR_Haptic_NeckBreak);
	qc::VR_Haptic_Both(G->VR_Haptic_NeckBreak.num ());
	// xRagdoll ? "a ragdoll" : "held standing", down ? "its ragdoll held" : "no ragdoll", killed_monsters));
	if (xRagdoll != 0.0f)
	{
		ternary_77509 = QSTR(58542, "a ragdoll");
	}
	else
	{
		ternary_77509 = QSTR(63929, "held standing");
	}
	if (down != 0.0f)
	{
		ternary_77510 = QSTR(63930, "its ragdoll held");
	}
	else
	{
		ternary_77510 = QSTR(63931, "no ragdoll");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63928, "necksnap: %s's neck snapped (%s, %s), %s; killed: %g monster..."), E(m)->classname.bits (), was, ternary_77509, ternary_77510, G->killed_monsters));
	// return down ? 1 : 3;
	if (down != 0.0f)
	{
		ternary_77511 = 1.0f;
		return ternary_77511;
	}
	ternary_77511 = 3.0f;
	return ternary_77511;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FoeGrab_ThrowMassTier ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_ThrowMassTier (I(OFS_PARM0));
}
void VR_FoeGrab_Throw ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_Throw (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_FoeGrab_HandOver ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_HandOver (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_FoeGrab_Lift ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_Lift (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_FoeGrab_BreakFree ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_BreakFree (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_FoeGrab_HeadZone ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FoeGrab_HeadZone (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_FoeGrab_HeadLeft ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_HeadLeft (I(OFS_PARM0));
}
void VR_FoeGrab_Crack ()
{
	float *const qg = qcvm->globals;
	qc::VR_FoeGrab_Crack (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FoeGrab_NeckSnap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_NeckSnap (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct
