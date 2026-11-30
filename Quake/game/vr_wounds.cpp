// vr_wounds.cpp -- the game code of QuakeC's vr_wounds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3_supershambler.h"
#include "gview/vr_wounds.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int vr_wound_liquid_next = 2596;
constexpr int modelindex = 0;
} // namespace fld
namespace qb
{
constexpr int liquidentry = 308;
constexpr int woundevent = 68;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int findflagsdue = 305;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Wound_Level = 3865;
constexpr int VR_Wound_Takes = 3866;
constexpr int VR_Wound_TakesHit = 3867;
constexpr int VR_Wound_CleanFlag = 3868;
constexpr int VR_Wound_Pellet = 3870;
constexpr int VR_Wound_Hit = 3871;
constexpr int VR_Wound_Slam = 3872;
constexpr int VR_Wounds_Frame = 3873;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_wounds.qc:35
float VR_Wound_Level (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Level, 4);
	float level;
	// if(e.flags & FL_CLIENT)
	if ((float)((int)E(e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// vr_wound_liquid = e.watertype;
		G->vr_wound_liquid = E(e)->watertype;
		// return e.waterlevel;
		return E(e)->waterlevel;
	}
	// float level = VR_Liquid_Level(e);
	level = qc::VR_Liquid_Level(e);
	// vr_wound_liquid = vr_liquid_type;
	G->vr_wound_liquid = G->vr_liquid_type;
	// return level;
	return level;
}

// vr_wounds.qc:47
float VR_Wound_Takes (int e)
{
	const FnFrame frame (fnum::VR_Wound_Takes, 4);
	float t0;
	bool t1;
	// return (e.flags & (FL_MONSTER | FL_CLIENT)) && !VR_Dummy_Clean(e);
	t0 = (float)((int)E(e)->flags & (int)40.0f);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Dummy_Clean(e);
	}
	return t0 && t1;
}

// vr_wounds.qc:56
float VR_Wound_TakesHit (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_TakesHit, 2);
	float t0, t1, t2;
	// return VR_Hit_TargetBleeds(e) ||
	t0 = qc::VR_Hit_TargetBleeds(e);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		// (VR_Dummy_Clean(e) && (cvar_hget(cvarh_vr_dummy_dents) || cvar_hget(cvarh_vr_dummy_streams)));
		t1 = qc::VR_Dummy_Clean(e);
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = qbi::cvar_hget(G->cvarh_vr_dummy_dents);
			if (!(t2 != 0.0f))
			{
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dummy_streams);
			}
			t2 = t2 || F(OFS_RETURN);
		}
		t1 = t1 && t2;
	}
	return t0 || t1;
}

// vr_wounds.qc:61
float VR_Wound_CleanFlag (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_CleanFlag, 2);
	float ternary;
	bool t0;
	// return VR_Dummy_Clean(e) ? QVR_WOUND_CLEAN : 0;
	t0 = qc::VR_Dummy_Clean(e) != 0.0f;
	if (t0)
	{
		ternary = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_wounds.qc:67
float VR_Wound_LiquidTop (int e)
{
	QCPP_ENTERF(3869, 13);
	glm::vec3 top, at;
	// vector top = e.origin + '0 0 1' * (e.maxs_z + 1);
	top = E(e)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(e)->maxs.z + 1.0f));
	// vector at = liquidentry(top, e.origin + '0 0 1' * (e.mins_z + 1));
	at = QBUILTINV(qb::liquidentry, top, E(e)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(e)->mins.z + 1.0f)));
	// if(at == top)
	if (qveq(at, top))
	{
		// return top_z + 64; // under it (or no crossing found: the whole of it)
		return QRET(top.z + 64.0f);
	}
	// return at_z;
	I(OFS_RETURN + 0) = QI(at.z); QCPP_LEAVE(); return F(OFS_RETURN);
}

// vr_wounds.qc:79
void VR_Wound_Pellet (int e, glm::vec3 at, glm::vec3 dir, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Pellet, 2);
	float t1 = F(83838); // (read before written on a path: the VM's slot)
	float precise, ternary, t0;
	glm::vec3 v0;
	// if(!VR_Wound_TakesHit(e) || !e.takedamage)
	if (!qc::VR_Wound_TakesHit(e) || !E(e)->takedamage)
	{
		// return;
		return;
	}
	// vr_wound_sent++;
	G->vr_wound_sent = G->vr_wound_sent + 1.0f;
	// float precise = (VR_SelfShot_Live(e) && vlen(at - vr_ss_at) < 0.5) ? QVR_WOUND_PRECISE : 0;
	t0 = qc::VR_SelfShot_Live(e);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qbi::vlen(at - G->vr_ss_at) < 0.5f;
	}
	if (t0 && t1)
	{
		ternary = G->VR_HANDGUARD_MAIN_;
	}
	else
	{
		ternary = 0.0f;
	}
	precise = ternary;
	// woundevent(e, at, normalize(dir), QVR_WOUND_SHOT + VR_Wound_CleanFlag(e) + precise, damage, 1);
	QSETV(OFS_RETURN, qbi::normalize(dir));
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Wound_CleanFlag(e);
	QBUILTIN(qb::woundevent, e, at, v0, (G->TRUE_ + F(OFS_RETURN)) + precise, damage, 1.0f);
	// };
}

// vr_wounds.qc:97
void VR_Wound_Hit (int targ, int inflictor, int attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Hit, 2);
	float t2 = F(83838); // (read before written on a path: the VM's slot)
	float level, ternary, kind, extra, c, ternary_77521, precise, ternary_77523, t0;
	int m;
	glm::vec3 mid, surf, org, dir, v0;
	// if(take > 0 && VR_Hit_Bleeds(inflictor, attacker))
	if (take > 0.0f && qc::VR_Hit_Bleeds(inflictor, attacker))
	{
		// targ.vr_bled_at = time;
		Ent (targ).set (&qfields::vr_bled_at, G->time);
	}
	// if(take > 0 && !targ.vr_bloodied && VR_Hit_Bleeds(inflictor, attacker))
	t0 = take > 0.0f;
	if (QI(t0))
	{
		t2 = !E(targ)->vr_bloodied;
	}
	t0 = t0 && t2;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Hit_Bleeds(inflictor, attacker);
	}
	if (t0 && F(OFS_RETURN))
	{
		// targ.vr_bloodied = TRUE;
		Ent (targ).set (&qfields::vr_bloodied, G->TRUE_);
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI(t0))
		{
			// inflictor.classname, attacker.classname, hit_kind, targ.health));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58491, "wound: %s bled first: %g damage from %s (%s), hit kind %g, h..."), E(targ)->classname.bits (), take, E(inflictor)->classname.bits (), E(attacker)->classname.bits (), G->hit_kind, E(targ)->health));
		}
		// if(take <= 0 || !VR_Wound_TakesHit(targ) || inflictor.classname == "vr_burn" ||
	}
	t0 = take <= 0.0f;
	if (!QI(t0))
	{
		t2 = !qc::VR_Wound_TakesHit(targ);
	}
	t0 = t0 || t2;
	if (!QI(t0))
	{
		t2 = QCPP_SEQ(E(inflictor)->classname, QSTR(55234, "vr_burn"));
	}
	t0 = t0 || t2;
	if (!QI(t0))
	{
		// VR_Hit_Bloodless())
		F(OFS_RETURN) = qc::VR_Hit_Bloodless();
	}
	if (t0 || F(OFS_RETURN))
	{
		// return;
		return;
	}
	// vector mid = (targ.absmin + targ.absmax) * 0.5;
	mid = (E(targ)->absmin + E(targ)->absmax) * 0.5f;
	// if(inflictor == world)
	if (inflictor == G->world.ofs ())
	{
		// if(VR_Dummy_Clean(targ))
		t0 = qc::VR_Dummy_Clean(targ) != 0.0f;
		if (QI(t0))
		{
			// return; // (no dent nor stream from a liquid)
			return;
		}
		// float level = VR_Wound_Level(targ);
		level = qc::VR_Wound_Level(targ);
		// if(level > 0 && (vr_wound_liquid == CONTENT_LAVA || vr_wound_liquid == CONTENT_SLIME))
		t0 = level > 0.0f;
		if (QI(t0))
		{
			t2 = (G->vr_wound_liquid == G->CONTENT_LAVA_) || (G->vr_wound_liquid == G->CONTENT_SLIME_);
		}
		if (t0 && t2)
		{
			// vector surf = mid;
			surf = mid;
			// surf_z = VR_Wound_LiquidTop(targ);
			surf.z = qc::VR_Wound_LiquidTop(targ);
			// woundevent(targ, surf, '0 0 -1', vr_wound_liquid == CONTENT_LAVA ? QVR_WOUND_LAVA : QVR_WOUND_SLIME,
			if (G->vr_wound_liquid == G->CONTENT_LAVA_)
			{
				ternary = G->AID_PLASMA_;
			}
			else
			{
				ternary = G->FL_CLIENT_;
				// min(255, take), level);
			}
			F(OFS_RETURN) = qbi::min_(255.0f, take);
			QBUILTIN(qb::woundevent, targ, surf, glm::vec3(0.0f, 0.0f, -1.0f), ternary, F(OFS_RETURN), level);
		}
		// return;
		return;
	}
	// if(VR_Hit_Pellets() > 0)
	t0 = qc::VR_Hit_Pellets() > 0.0f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// vector org = mid;
	org = mid;
	// vector dir = hit_dir;
	dir = G->hit_dir;
	// float kind = QVR_WOUND_NAIL;
	kind = G->VR_ATT_DAGGER_;
	// float extra = 0;
	extra = 0.0f;
	// string m = inflictor.model;
	m = E(inflictor)->model.id ();
	// float c = VR_Hit_Class(inflictor, attacker);
	c = qc::VR_Hit_Class(inflictor, attacker);
	// if(VR_Hit_Discharge(inflictor, attacker))
	t0 = qc::VR_Hit_Discharge(inflictor, attacker) != 0.0f;
	if (QI(t0))
	{
		// kind = QVR_WOUND_ZAP; // the discharge: a shock
		kind = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// else if(VR_Hit_Blast(inflictor, attacker))
	}
	else
	{
		t0 = qc::VR_Hit_Blast(inflictor, attacker) != 0.0f;
		if (QI(t0))
		{
			// kind = QVR_WOUND_BLAST;
			kind = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// else if(hit_kind == QVR_HITKIND_BLEED)
		}
		else if (G->hit_kind == G->AID_PLASMA_)
		{
			// kind = QVR_WOUND_MELEE; // a stuck blade's bleeding: a blade's wound (his call 2026-11-01)
			kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// else if(hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
		}
		else
		{
			t0 = (G->hit_kind == G->TRUE_) || (G->hit_kind == G->VR_ATT_DAGGER_);
			t0 = t0 || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// hit_kind == QVR_HITKIND_SHOVE)
			t2 = G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			if (t0 || t2)
			{
				// kind = QVR_WOUND_MELEE;
				kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				// extra = (c == QVR_HITCLASS_BLUNT); // a punch, a pommel, a gun, a brick in the fist
				extra = c == G->TRUE_;
				// if(hit_kind == QVR_HITKIND_MELEE && (attacker.flags & FL_CLIENT))
				t0 = G->hit_kind == G->TRUE_;
				if (QI(t0))
				{
					t2 = (float)((int)E(attacker)->flags & (int)G->FL_CLIENT_);
				}
				if (t0 && t2)
				{
					// extra += extra ? QVR_WOUND_MELEE_BLUNT : QVR_WOUND_MELEE_BLADE; // your hand's blow: its blood stream's chance
					if (extra != 0.0f)
					{
						ternary_77521 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
					}
					else
					{
						ternary_77521 = G->VR_ATT_DAGGER_;
					}
					extra = extra + ternary_77521;
				}
				// else if((c == QVR_HITCLASS_BLUNT && !(inflictor.vr_deflect_time > 0)) ||
			}
			else
			{
				t0 = c == G->TRUE_;
				if (QI(t0))
				{
					t2 = !(E(inflictor)->vr_deflect_time > 0.0f);
				}
				t0 = t0 && t2;
				if (!QI(t0))
				{
					// (c == QVR_HITCLASS_BLADE && inflictor.classname != "buzzsaw"))
					t2 = c == G->VR_ATT_DAGGER_ && QCPP_SNE(E(inflictor)->classname, QSTR(53699, "buzzsaw"));
				}
				if (t0 || t2)
				{
					// kind = QVR_WOUND_MELEE;
					kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					// extra = (c == QVR_HITCLASS_BLUNT);
					extra = c == G->TRUE_;
					// if(c == QVR_HITCLASS_BLADE && (attacker.flags & FL_CLIENT))
					t0 = c == G->VR_ATT_DAGGER_;
					if (QI(t0))
					{
						t2 = (float)((int)E(attacker)->flags & (int)G->FL_CLIENT_);
					}
					if (t0 && t2)
					{
						// extra += QVR_WOUND_MELEE_THROWN; // a blade you threw: its blood stream's chance
						extra = extra + G->QVR_HS_RIGHT_HIP_HOLSTER_;
					}
					// else if(VR_Hit_Hitscan())
				}
				else
				{
					t0 = qc::VR_Hit_Hitscan() != 0.0f;
					if (QI(t0))
					{
						// kind = QVR_WOUND_ZAP; // a hitscan shot that is not pellets: lightning (a projectile's hit: its own kind, below)
						kind = G->QVR_HS_RIGHT_HIP_HOLSTER_;
						// else if(m == "progs/lavaball.mdl" || inflictor.classname == "lava_spike" || m == "progs/laser.mdl")
					}
					else
					{
						t0 = QCPP_SEQ(m, QSTR(56721, "progs/lavaball.mdl"));
						if (!QI(t0))
						{
							t2 = QCPP_SEQ(E(inflictor)->classname, QSTR(55219, "lava_spike"));
						}
						t0 = t0 || t2;
						if (t0 || QCPP_SEQ(m, QSTR(55587, "progs/laser.mdl")))
						{
							// kind = QVR_WOUND_BURN;
							kind = G->AID_LAVA_NAILS_;
							// else if(inflictor.flags & (FL_MONSTER | FL_CLIENT))
						}
						else if ((float)((int)E(inflictor)->flags & (int)40.0f) != 0.0f)
						{
							// kind = QVR_WOUND_MELEE; // a monster's claw, bite or blade (the shambler's lightning: from afar)
							kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
							// if(VR_IsShambler(inflictor) && vlen(inflictor.origin - targ.origin) > 120)
							t0 = qc::VR_IsShambler(inflictor);
							t2 = t0 != 0.0f;
							if (QI(t2))
							{
								t2 = qbi::vlen(E(inflictor)->origin - E(targ)->origin) > 120.0f;
							}
							if (t0 && t2)
							{
								// kind = QVR_WOUND_ZAP;
								kind = G->QVR_HS_RIGHT_HIP_HOLSTER_;
							}
							// VR_Hit_Where(targ, inflictor, attacker, dir);
						}
					}
				}
			}
		}
	}
	qc::VR_Hit_Where(targ, inflictor, attacker, dir);
	// org = hit_where;
	org = G->hit_where;
	// dir = hit_whereway;
	dir = G->hit_whereway;
	// float precise = 0;
	precise = 0.0f;
	// if(VR_SelfShot_Live(targ)) // your own shot or missile: where it struck (vr_selfshot.qc; a blast scorches round it)
	t0 = qc::VR_SelfShot_Live(targ) != 0.0f;
	if (QI(t0))
	{
		// org = vr_ss_at;
		org = G->vr_ss_at;
		// dir = vr_ss_dir;
		dir = G->vr_ss_dir;
		// precise = kind != QVR_WOUND_BLAST ? QVR_WOUND_PRECISE : 0;
		if (kind != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77523 = G->VR_HANDGUARD_MAIN_;
		}
		else
		{
			ternary_77523 = 0.0f;
		}
		precise = ternary_77523;
	}
	// if(dir == '0 0 0')
	if (qveq(dir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// dir = '0 0 -1';
		dir = glm::vec3(0.0f, 0.0f, -1.0f);
	}
	// vr_wound_sent++;
	G->vr_wound_sent = G->vr_wound_sent + 1.0f;
	// vr_wound_lastkind = kind + (extra & 1) * 0.5; // (the dents' tests: vr_dents_test.qc)
	G->vr_wound_lastkind = kind + ((float)((int)extra & (int)1.0f) * 0.5f);
	// woundevent(targ, org, normalize(dir), kind + VR_Wound_CleanFlag(targ) + precise, min(255, take), extra);
	QSETV(OFS_RETURN, qbi::normalize(dir));
	v0 = QV(OFS_RETURN);
	t0 = kind + qc::VR_Wound_CleanFlag(targ);
	t0 = t0 + precise;
	F(OFS_RETURN) = qbi::min_(255.0f, take);
	QBUILTIN(qb::woundevent, targ, org, v0, t0, F(OFS_RETURN), extra);
	// };
}

// vr_wounds.qc:226
void VR_Wound_Slam (int targ, glm::vec3 xAt, glm::vec3 xDir, float xTake, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Slam, 2);
	float ternary, t0, t2;
	glm::vec3 v0;
	// if(xTake <= 0 || !VR_Wound_TakesHit(targ))
	if (xTake <= 0.0f || !qc::VR_Wound_TakesHit(targ))
	{
		// return;
		return;
	}
	// if(xDir == '0 0 0')
	if (qveq(xDir, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// xDir = (targ.absmin + targ.absmax) * 0.5 - xAt;
		xDir = ((E(targ)->absmin + E(targ)->absmax) * 0.5f) - xAt;
	}
	// vr_wound_sent++;
	G->vr_wound_sent = G->vr_wound_sent + 1.0f;
	// vr_wound_lastkind = QVR_WOUND_MELEE + 0.5;
	G->vr_wound_lastkind = 3.5f;
	// woundevent(targ, xAt, normalize(xDir), QVR_WOUND_MELEE + VR_Wound_CleanFlag(targ), min(255, xTake),
	QSETV(OFS_RETURN, qbi::normalize(xDir));
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Wound_CleanFlag(targ);
	t0 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_ + F(OFS_RETURN);
	F(OFS_RETURN) = qbi::min_(255.0f, xTake);
	// 1 + (xHand ? QVR_WOUND_MELEE_BLUNT : 0));
	t2 = F(OFS_RETURN);
	if (xHand != 0.0f)
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	else
	{
		ternary = 0.0f;
	}
	QBUILTIN(qb::woundevent, targ, xAt, v0, t0, t2, 1.0f + ternary);
	// };
}

// vr_wounds.qc:245
void VR_Wounds_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wounds_Frame, 7);
	float level, ternary, ternary_77505, t1;
	int e;
	glm::vec3 at;
	// entity e = findflagsdue(world, flags, FL_MONSTER | FL_CLIENT, vr_wound_liquid_next, time, modelindex);
	e = QBUILTINI(qb::findflagsdue, G->world, fld::flags, 40.0f, fld::vr_wound_liquid_next, G->time, fld::modelindex);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// e.vr_wound_liquid_next = time + 0.25;
		Ent (e).set (&qfields::vr_wound_liquid_next, G->time + 0.25f);
		// if(!VR_Dummy_Clean(e))
		t1 = qc::VR_Dummy_Clean(e);
		if (!QI(t1))
		{
			// float level = VR_Wound_Level(e);
			level = qc::VR_Wound_Level(e);
			// if(level > 0)
			if (level > 0.0f)
			{
				// vector at = (e.absmin + e.absmax) * 0.5;
				at = (E(e)->absmin + E(e)->absmax) * 0.5f;
				// at_z = VR_Wound_LiquidTop(e);
				at.z = qc::VR_Wound_LiquidTop(e);
				// woundevent(e, at, '0 0 -1', QVR_WOUND_WATER, 0, vr_wound_liquid == CONTENT_WATER ? 0 : (vr_wound_liquid == CONTENT_SLIME ? 1 : 2));
				if (G->vr_wound_liquid == G->CONTENT_WATER_)
				{
					ternary = 0.0f;
				}
				else
				{
					if (G->vr_wound_liquid == G->CONTENT_SLIME_)
					{
						ternary_77505 = 1.0f;
					}
					else
					{
						ternary_77505 = 2.0f;
					}
					ternary = ternary_77505;
				}
				QBUILTIN(qb::woundevent, e, at, glm::vec3(0.0f, 0.0f, -1.0f), G->QVR_HS_RIGHT_UPPER_HOLSTER_, 0.0f, ternary);
			}
			// e = findflagsdue(e, flags, FL_MONSTER | FL_CLIENT, vr_wound_liquid_next, time, modelindex);
		}
		e = QBUILTINI(qb::findflagsdue, e, fld::flags, 40.0f, fld::vr_wound_liquid_next, G->time, fld::modelindex);
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Wound_Level ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wound_Level (I(OFS_PARM0));
}
void VR_Wound_Takes ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wound_Takes (I(OFS_PARM0));
}
void VR_Wound_TakesHit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wound_TakesHit (I(OFS_PARM0));
}
void VR_Wound_CleanFlag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wound_CleanFlag (I(OFS_PARM0));
}
void VR_Wound_LiquidTop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Wound_LiquidTop (I(OFS_PARM0));
}
void VR_Wound_Pellet ()
{
	float *const qg = qcvm->globals;
	qc::VR_Wound_Pellet (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Wound_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Wound_Hit (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Wound_Slam ()
{
	float *const qg = qcvm->globals;
	qc::VR_Wound_Slam (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Wounds_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Wounds_Frame ();
	QCPP_DONEG();
}
} // namespace qct
