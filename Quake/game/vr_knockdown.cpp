// vr_knockdown.cpp -- the game code of QuakeC's vr_knockdown.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "gview/vr_knockdown.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_box3d.hpp"
#include "../vr/tunables/vr_tunables_flat.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int monstergroupget = 165;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int nextent = 41;
constexpr int isragdoll = 149;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int tracebox = 208;
constexpr int ragdollstaggered = 170;
constexpr int ragdollstagger = 169;
constexpr int walkmove = 29;
constexpr int ragdollgetup = 162;
constexpr int ragdollknockdown = 160;
constexpr int canragdoll = 159;
constexpr int makevectors = 2;
constexpr int ragdollshovetopple = 161;
constexpr int ragdolldrown = 166;
constexpr int traceline = 15;
constexpr int ragdollcanstagger = 163;
constexpr int monstergroup = 164;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_KD_Scale = 9337;
constexpr int VR_KD_DownScale = 9338;
constexpr int VR_KD_SureRoll = 9339;
constexpr int VR_Knockdown_Keep = 9340;
constexpr int VR_Knockdown_Held = 9341;
constexpr int VR_Knockdown_SetupOwn = 9342;
constexpr int VR_Knockdown_SetupReverse = 9343;
constexpr int VR_Knockdown_Interval = 9344;
constexpr int VR_Knockdown_RemoveBody = 9345;
constexpr int VR_PlacedCorpse_Near = 9346;
constexpr int VR_Knockdown_MakeRoom = 9347;
constexpr int VR_Knockdown_FastForwardDeath = 9348;
constexpr int VR_Knockdown_EaseDummy = 9349;
constexpr int VR_Knockdown_Reverse = 9350;
constexpr int VR_Knockdown_Step = 9351;
constexpr int VR_Knockdown_Upright = 9352;
constexpr int VR_Knockdown_Afoot = 9353;
constexpr int VR_Knockdown_Stand = 9354;
constexpr int VR_Knockdown_Think = 9355;
constexpr int VR_Knockdown_Start = 9356;
constexpr int VR_Knockdown_ZombieFall = 9357;
constexpr int VR_Knockdown_Drown = 9358;
constexpr int VR_Shove_Reach = 9359;
constexpr int VR_Knockdown_Ledge = 9360;
constexpr int VR_Knockdown_Stagger = 9361;
constexpr int VR_Knockdown_LedgeBackpedal = 9362;
constexpr int VR_Knockdown_Try = 9363;
constexpr int VR_Knockdown_GetUpShove = 9364;
constexpr int VR_Knockdown_WhyNot = 9365;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_knockdown.qc:48
float VR_KD_Scale (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KD_Scale, 3);
	float t0;
	// return max(0, monstergroupget(m, MGP_KDSCALE)) / VR_Attr_Mult(m, VR_ATTR_ST_STEADY);
	QBUILTIN(qb::monstergroupget, m, G->SVC_TEMPENTITY_);
	t0 = qbi::max_(0.0f, F(OFS_RETURN));
	t0 = t0 / qc::VR_Attr_Mult(m, G->IID_EMPATHY_SHIELDS_);
	return t0;
}

// vr_knockdown.qc:52
float VR_KD_DownScale (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KD_DownScale, 3);
	float t0;
	// return max(0.05, monstergroupget(m, MGP_DOWNTIME)) / VR_Attr_Mult(m, VR_ATTR_ST_GETUP);
	QBUILTIN(qb::monstergroupget, m, G->IID_NAILS_);
	t0 = qbi::max_(0.0500000007f, F(OFS_RETURN));
	t0 = t0 / qc::VR_Attr_Mult(m, G->IID_WETSUIT_);
	return t0;
}

// vr_knockdown.qc:57
float VR_KD_SureRoll (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KD_SureRoll, 2);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float k, t0;
	// float k = VR_KD_Scale(m);
	k = qc::VR_KD_Scale(m);
	// return k >= 1 || random() < k;
	t0 = k >= 1.0f;
	if (!QI(t0))
	{
		t1 = qbi::random() < k;
	}
	return t0 || t1;
}

// vr_knockdown.qc:63
void VR_Knockdown_Keep (int m, float xFor, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Keep, 2);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float t2 = F(86388); // (read before written on a path: the VM's slot)
	float most, until, dbg, t0;
	// float most = cvar_hget(cvarh_vr_knockdown_keep_max) * VR_KD_DownScale(m);
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_keep_max);
	most = t0 * qc::VR_KD_DownScale(m);
	// xFor = xFor * VR_KD_DownScale(m);
	xFor = xFor * qc::VR_KD_DownScale(m);
	// if(m.health <= 0 || m.vr_knockdown != 1 || m.vr_kd_stagger || m.vr_kd_rise || xFor <= 0 || most <= 0)
	t0 = E(m)->health <= 0.0f || E(m)->vr_knockdown != 1.0f;
	t0 = t0 || E(m)->vr_kd_stagger;
	t0 = t0 || E(m)->vr_kd_rise;
	t0 = t0 || (xFor <= 0.0f);
	if (t0 || (most <= 0.0f))
	{
		// return;
		return;
	}
	// float until = min(m.vr_kd_since + most, time + xFor);
	t1 = G->time + xFor;
	until = qbi::min_(E(m)->vr_kd_since + most, t1);
	// if(until <= m.vr_kd_until)
	if (until <= E(m)->vr_kd_until)
	{
		// return;
		return;
	}
	// float dbg = cvar_hget(cvarh_vr_knockdown_debug);
	dbg = qbi::cvar_hget(G->cvarh_vr_knockdown_debug);
	// if(dbg >= 2 || (dbg && (xWhat != "held" || m.vr_kd_until <= m.vr_kd_due)))
	t0 = dbg >= 2.0f;
	if (!QI(t0))
	{
		t1 = dbg != 0.0f;
		if (QI(t1))
		{
			t1 = QCPP_SNE(xWhat, QSTR(54759, "held"));
			if (!QI(t1))
			{
				t2 = E(m)->vr_kd_until <= E(m)->vr_kd_due;
			}
			t1 = t1 || t2;
		}
		t1 = dbg && t1;
	}
	if (t0 || t1)
	{
		// "most %.2f s)\n", m.classname, xWhat, until - time, time - m.vr_kd_since, m.vr_kd_due - m.vr_kd_since, most));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63725, "knockdown: %s kept down (%s): up in %.2f s at the soonest, %..."), E(m)->classname.bits (), xWhat, until - G->time, G->time - E(m)->vr_kd_since, E(m)->vr_kd_due - E(m)->vr_kd_since, most));
	}
	// m.vr_kd_until = until;
	Ent (m).set (&qfields::vr_kd_until, until);
	// };
}

// vr_knockdown.qc:87
float VR_Knockdown_Held (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Held, 4);
	int p;
	// for(entity p = VR_Player(); p != world; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (2);
		if (!(p != G->world.ofs ())) break;
		// if(VR_Carry_Held(p, cVR_MainHand) == m || VR_Carry_Held(p, cVR_OffHand) == m)
		if (qc::VR_Carry_Held(p, G->TRUE_) == m || qc::VR_Carry_Held(p, G->cVR_OffHand) == m)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// return FALSE;
	return 0.0f;
}

// vr_knockdown.qc:104
void VR_Knockdown_SetupOwn (float xChanceH, float xFrame, int xGetup)
{
	const FnFrame frame (fnum::VR_Knockdown_SetupOwn, 9);
	const Ent self = game::self ();
	// self.vr_kd_chance_h = xChanceH;
	self.set (&qfields::vr_kd_chance_h, xChanceH);
	// self.vr_kd_frame = xFrame;
	self.set (&qfields::vr_kd_frame, xFrame);
	// self.vr_kd_frame2 = -1;
	self.set (&qfields::vr_kd_frame2, -1.0f);
	// self.vr_kd_getup = xGetup;
	self.set (&qfields::vr_kd_getup, game::Fn (xGetup));
	// };
}

// vr_knockdown.qc:113
void VR_Knockdown_SetupReverse (float xChanceH, float xLastA, float xFirstA, float xLastB, float xFirstB)
{
	const FnFrame frame (fnum::VR_Knockdown_SetupReverse, 11);
	const Ent self = game::self ();
	// self.vr_kd_chance_h = xChanceH;
	self.set (&qfields::vr_kd_chance_h, xChanceH);
	// self.vr_kd_frame = xLastA;
	self.set (&qfields::vr_kd_frame, xLastA);
	// self.vr_kd_rev_end = xFirstA;
	self.set (&qfields::vr_kd_rev_end, xFirstA);
	// self.vr_kd_frame2 = xLastB;
	self.set (&qfields::vr_kd_frame2, xLastB);
	// self.vr_kd_rev_end2 = xFirstB;
	self.set (&qfields::vr_kd_rev_end2, xFirstB);
	// };
}

// vr_knockdown.qc:122
float VR_Knockdown_Interval ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Interval, 2);
	float t0;
	// return 0.1 / min(10, max(0.1, cvar_hget(cvarh_vr_knockdown_getup_speed) * max(0.1, monstergroupget(self, MGP_GETUP)) *
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_getup_speed);
	QBUILTIN(qb::monstergroupget, G->self, G->IID_ROCKETS_);
	t0 = t0 * qbi::max_(0.100000001f, F(OFS_RETURN));
	// VR_Attr_Mult(self, VR_ATTR_ST_GETUP)));
	t0 = t0 * qc::VR_Attr_Mult(G->self.ofs (), G->IID_WETSUIT_);
	t0 = 0.100000001f / qbi::min_(10.0f, qbi::max_(0.100000001f, t0));
	return t0;
}

// vr_knockdown.qc:130
void VR_Knockdown_RemoveBody (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_RemoveBody, 2);
	// VR_Head_StopFlies(e);
	qc::VR_Head_StopFlies(e);
	// VR_AG_RemoveWith(e); // (its worn pack and weapons with it)
	qc::VR_AG_RemoveWith(e);
	// remove(e);
	QBUILTIN(qb::remove, e);
	// };
}

// vr_knockdown.qc:139
float VR_PlacedCorpse_Near (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PlacedCorpse_Near, 2);
	float reach;
	int p;
	bool t0;
	// float reach = max(0, cvar_hget(cvarh_vr_corpse_placed_wake)) * 1.5;
	reach = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_corpse_placed_wake)) * 1.5f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// if(vlen(p.origin - e.origin) < reach)
		t0 = qbi::vlen(E(p)->origin - E(e)->origin) < reach;
		if (t0)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// return FALSE;
	return 0.0f;
}

// vr_knockdown.qc:155
float VR_Knockdown_MakeRoom (int xFor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_MakeRoom, 2);
	float t1 = F(77508); // (read before written on a path: the VM's slot)
	float t2 = F(86388); // (read before written on a path: the VM's slot)
	float most, guard, count, t0;
	int dead, alive, x, ternary;
	// float most = cvar_hget(cvarh_vr_ragdoll_max);
	most = qbi::cvar_hget(G->cvarh_vr_ragdoll_max);
	// if(most < 1)
	if (most < 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// for(guard = 0; guard < 64; guard = guard + 1)
	guard = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(guard < 64.0f)) break;
		// float count = 0;
		count = 0.0f;
		// entity dead = world;
		dead = G->world.ofs ();
		// entity alive = world;
		alive = G->world.ofs ();
		// entity x = nextent(world);
		x = QBUILTINI(qb::nextent, G->world);
		// while(x)
		for (;;)
		{
			frame.loop (1);
			if (!x) break;
			// if(x != xFor && isragdoll(x) && x.vr_corpse_placed != 1)
			t0 = x != xFor;
			if (QI(t0))
			{
				QBUILTIN(qb::isragdoll, x);
			}
			t0 = t0 && F(OFS_RETURN);
			if (QI(t0))
			{
				t1 = E(x)->vr_corpse_placed != 1.0f;
			}
			if (t0 && t1)
			{
				// count = count + 1;
				count = count + 1.0f;
				// if(x.health <= 0)
				if (E(x)->health <= 0.0f)
				{
					// if(!VR_DeathDoll_InUse(x) && !(x.vr_corpse_placed && VR_PlacedCorpse_Near(x)) &&
					t0 = !qc::VR_DeathDoll_InUse(x);
					if (QI(t0))
					{
						t1 = E(x)->vr_corpse_placed;
						t2 = t1 != 0.0f;
						if (QI(t2))
						{
							F(OFS_RETURN) = qc::VR_PlacedCorpse_Near(x);
						}
						t1 = !(t1 && F(OFS_RETURN));
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						// (dead == world || x.vr_corpse_since < dead.vr_corpse_since))
						t1 = dead == G->world.ofs ();
						if (!QI(t1))
						{
							t2 = E(x)->vr_corpse_since < E(dead)->vr_corpse_since;
						}
						t1 = t1 || t2;
					}
					if (t0 && t1)
					{
						// dead = x;
						dead = x;
					}
					// else if(x.vr_knockdown == 1 && (alive == world || x.vr_kd_since < alive.vr_kd_since))
				}
				else
				{
					t0 = E(x)->vr_knockdown == 1.0f;
					if (QI(t0))
					{
						t1 = alive == G->world.ofs ();
						if (!QI(t1))
						{
							t2 = E(x)->vr_kd_since < E(alive)->vr_kd_since;
						}
						t1 = t1 || t2;
					}
					if (t0 && t1)
					{
						// alive = x;
						alive = x;
					}
					// x = nextent(x);
				}
			}
			x = QBUILTINI(qb::nextent, x);
		}
		// }
		// if(count < most)
		if (count < most)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(dead != world)
		if (dead != G->world.ofs ())
		{
			// if(cvar_hget(cvarh_vr_knockdown_debug))
			t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
			if (QI(t0))
			{
				// dead.vr_corpse_placed ? "lies as placed again" : "goes"));
				if (E(dead)->vr_corpse_placed != 0.0f)
				{
					ternary = QSTR(63727, "lies as placed again");
				}
				else
				{
					ternary = QSTR(63728, "goes");
				}
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63726, "knockdown: ragdolls at %g: a dead %s's body %s\n"), most, E(dead)->classname.bits (), ternary));
			}
			// if(dead.vr_corpse_placed)
			if (E(dead)->vr_corpse_placed != 0.0f)
			{
				// dead.vr_corpse_placed = 1; // (a mapper's corpse stays: asleep, as placed; its ragdoll goes)
				Ent (dead).set (&qfields::vr_corpse_placed, 1.0f);
				// else
				// VR_Knockdown_RemoveBody(dead);
			}
			else
			{
				qc::VR_Knockdown_RemoveBody(dead);
				// else if(alive != world && !vr_kd_room_dead_only) // (a situational knockdown's room: never a living one killed)
			}
		}
		else
		{
			t1 = !G->vr_kd_room_dead_only;
			if ((alive != G->world.ofs ()) && t1)
			{
				// if(cvar_hget(cvarh_vr_knockdown_debug))
				t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
				if (QI(t0))
				{
					// dprint(sprintf("knockdown: ragdolls at %g: a knocked-down %s is killed, its body goes\n", most, alive.classname));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63729, "knockdown: ragdolls at %g: a knocked-down %s is killed, its ..."), most, E(alive)->classname.bits ()));
				}
				// alive.health = -1;
				Ent (alive).set (&qfields::health, -1.0f);
				// if(!VR_AD_NeckSnapKilled(alive, world))
				t0 = qc::VR_AD_NeckSnapKilled(alive, G->world.ofs ());
				if (!QI(t0))
				{
					// Killed(alive, world);
					qc::Killed(alive, G->world.ofs ());
				}
				// if(alive.modelindex) // (not gone already: its death code may remove it)
				if (E(alive)->modelindex != 0.0f)
				{
					// VR_Knockdown_RemoveBody(alive);
					qc::VR_Knockdown_RemoveBody(alive);
				}
				// else
				// return FALSE;
			}
			else
			{
				return 0.0f;
				// }
			}
		}
		guard = guard + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_knockdown.qc:240
void VR_Knockdown_FastForwardDeath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_FastForwardDeath, 1);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float i, t0;
	int f;
	// for(i = 0; i < 40; i = i + 1)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 40.0f)) break;
		// if(!self.think || !self.modelindex || self.nextthink <= 0 || self.nextthink > time + 0.15)
		t0 = !(E(G->self)->think);
		if (!QI(t0))
		{
			t1 = !E(G->self)->modelindex;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->nextthink <= 0.0f;
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = E(G->self)->nextthink > (G->time + 0.150000006f);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// void() f = self.think;
		f = E(G->self)->think.num ();
		// f();
		QCALLD(f);
		// if(!self.modelindex || self.think == f)
		t0 = !E(G->self)->modelindex;
		if (!QI(t0))
		{
			t1 = E(G->self)->think.num () == f;
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_knockdown.qc:259
void VR_Knockdown_EaseDummy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_EaseDummy, 8);
	const Ent self = game::self ();
	int t0;
	// self.think = vr_dummy_think;
	self.set (&qfields::think, G->vr_dummy_think);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.vr_dummy_painframe = 0;
	self.set (&qfields::vr_dummy_painframe, 0.0f);
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f);
	if (t0)
	{
		// time - self.vr_kd_since));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63730, "knockdown: %s eased up, back in its training pose after %.1f..."), self->classname.bits (), G->time - self->vr_kd_since));
	}
	// };
}

// vr_knockdown.qc:272
void VR_Knockdown_Reverse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Reverse, 3);
	const Ent self = game::self ();
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.health <= 0 || self.vr_knockdown != 2)
	t0 = self->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = self->vr_knockdown != 2.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(self.frame <= self.vr_kd_rev_to)
	if (self->frame <= self->vr_kd_rev_to)
	{
		// self.vr_knockdown = 0;
		self.set (&qfields::vr_knockdown, 0.0f);
		// self.think = self.th_run;
		self.set (&qfields::think, self->th_run);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// if(VR_IsDummy(self)) // (the training dummy: no AI, back to its training pose; VR_Knockdown_Stand)
		t0 = qc::VR_IsDummy(G->self.ofs ()) != 0.0f;
		if (QI(t0))
		{
			// VR_Knockdown_EaseDummy();
			qc::VR_Knockdown_EaseDummy();
			// return;
			return;
		}
		// if(VR_AD_Code(self))
		t0 = qc::VR_AD_Code(G->self.ofs ()) != 0.0f;
		if (QI(t0))
		{
			// VR_AD_RunNow(); // AD support: AD's monsters run by AD's th_run (vr_ad_monsters.qc)
			qc::VR_AD_RunNow();
		}
		// return;
		return;
	}
	// self.frame = self.frame - 1;
	self.set (&qfields::frame, self->frame - 1.0f);
	// self.think = VR_Knockdown_Reverse;
	self.set (&qfields::think, G->VR_Knockdown_Reverse);
	// self.nextthink = time + VR_Knockdown_Interval();
	F(OFS_RETURN) = qc::VR_Knockdown_Interval();
	self.set (&qfields::nextthink, G->time + F(OFS_RETURN));
	// };
}

// vr_knockdown.qc:301
void VR_Knockdown_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Step, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float t0, t2;
	int f;
	// if(self.health <= 0 || self.vr_knockdown != 2)
	if (E(G->self)->health <= 0.0f || E(G->self)->vr_knockdown != 2.0f)
	{
		// return;
		return;
	}
	// void() f = self.vr_kd_next;
	f = E(G->self)->vr_kd_next.num ();
	// f();
	QCALLD(f);
	// if(self.health <= 0 || self.vr_knockdown != 2)
	if (E(G->self)->health <= 0.0f || E(G->self)->vr_knockdown != 2.0f)
	{
		// return;
		return;
	}
	// if(self.think == self.th_run || self.think == f || VR_AD_IsRunning(self) || // (AD support: AD's th_run)
	t1 = E(G->self)->th_run.bits ();
	t0 = E(G->self)->think.num () == QI(t1);
	if (!QI(t0))
	{
		t1 = E(G->self)->think.num () == f;
	}
	t0 = (t0 || t1) || qc::VR_AD_IsRunning(G->self.ofs ());
	if (!QI(t0))
	{
		// (VR_IsDummy(self) && self.think == self.vr_dummy_th_run))
		t1 = qc::VR_IsDummy(G->self.ofs ());
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(G->self)->think == E(G->self)->vr_dummy_th_run;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// self.vr_knockdown = 0; // (its run goes on at its own pace)
		game::self ().set (&qfields::vr_knockdown, 0.0f);
		// if(VR_IsDummy(self)) // (the training dummy: no AI, back to its training pose)
		t0 = qc::VR_IsDummy(G->self.ofs ()) != 0.0f;
		if (QI(t0))
		{
			// VR_Knockdown_EaseDummy();
			qc::VR_Knockdown_EaseDummy();
			// self.nextthink = time + 0.05;
			game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
		}
		// return;
		return;
	}
	// self.vr_kd_next = self.think;
	game::self ().set (&qfields::vr_kd_next, E(G->self)->think);
	// self.think = VR_Knockdown_Step;
	game::self ().set (&qfields::think, G->VR_Knockdown_Step);
	// self.nextthink = time + VR_Knockdown_Interval();
	F(OFS_RETURN) = qc::VR_Knockdown_Interval();
	game::self ().set (&qfields::nextthink, G->time + F(OFS_RETURN));
	// };
}

// vr_knockdown.qc:331
void VR_Knockdown_Upright ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Upright, 9);
	const Ent self = game::self ();
	int t0;
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = self.vr_kd_movetype;
	self.set (&qfields::movetype, self->vr_kd_movetype);
	// setsize(self, self.vr_kd_mins, self.vr_kd_maxs);
	QBUILTIN(qb::setsize, G->self, self->vr_kd_mins, self->vr_kd_maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.flags = self.flags | FL_ONGROUND;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_ONGROUND_));
	// tracebox(self.origin, self.mins, self.maxs, self.origin - '0 0 2', FALSE, self);
	QBUILTIN(qb::tracebox, self->origin, self->mins, self->maxs, self->origin - glm::vec3(0.0f, 0.0f, 2.0f), G->cVR_OffHand, G->self);
	// if(trace_fraction >= 1 && !trace_startsolid)
	if ((G->trace_fraction >= 1.0f) && (!G->trace_startsolid))
	{
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = QI(self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
		self.set (&qfields::flags, QF(t0));
	}
	// };
}

// vr_knockdown.qc:349
void VR_Knockdown_Afoot (int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Afoot, 1);
	const Ent self = game::self ();
	int t0;
	// VR_Knockdown_Upright();
	qc::VR_Knockdown_Upright();
	// self.vr_knockdown = 0;
	self.set (&qfields::vr_knockdown, 0.0f);
	// self.vr_kd_stagger = 0;
	self.set (&qfields::vr_kd_stagger, 0.0f);
	// VR_Manhandle_Shaken(self); // (just back on its feet: a hand's hold may knock it down again a moment)
	qc::VR_Manhandle_Shaken(G->self.ofs ());
	// self.think = self.th_run;
	self.set (&qfields::think, self->th_run);
	// if(VR_IsDummy(self))
	t0 = QI(qc::VR_IsDummy(G->self.ofs ()) != 0.0f);
	if (t0)
	{
		// self.think = vr_dummy_think;
		self.set (&qfields::think, G->vr_dummy_think);
		// self.movetype = MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// self.vr_dummy_painframe = 0;
		self.set (&qfields::vr_dummy_painframe, 0.0f);
		// else if(VR_AD_Code(self))
	}
	else
	{
		t0 = QI(qc::VR_AD_Code(G->self.ofs ()) != 0.0f);
		if (t0)
		{
			// VR_AD_RunNow(); // AD support: AD's monsters run by AD's th_run (its own th_run none: it stood frozen)
			qc::VR_AD_RunNow();
			// else if(!self.think)
		}
		else if (!self->think)
		{
			// self.think = self.th_stand;
			self.set (&qfields::think, self->th_stand);
		}
		// if(!self.think)
	}
	if (!self->think)
	{
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("knockdown: %s %s after %.1f s\n", self.classname, xWhat, time - self.vr_kd_since));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63731, "knockdown: %s %s after %.1f s\n"), self->classname.bits (), xWhat, G->time - self->vr_kd_since));
	}
	// };
}

// vr_knockdown.qc:384
void VR_Knockdown_Stand (float xWhich)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Stand, 3);
	float ternary, ternary_77501, t1;
	int t0;
	// self.vr_knockdown = 2;
	game::self ().set (&qfields::vr_knockdown, 2.0f);
	// VR_Knockdown_Upright();
	qc::VR_Knockdown_Upright();
	// if(VR_IsDummy(self) && self.vr_kd_getup && !self.vr_dummy_th_run)
	t0 = QI(qc::VR_IsDummy(G->self.ofs ()));
	t1 = E(G->self)->vr_kd_getup.bits ();
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !(E(G->self)->vr_dummy_th_run);
	}
	if (QF(t0) && t1)
	{
		// VR_Knockdown_Afoot("returns to its training pose");
		qc::VR_Knockdown_Afoot(QSTR(63732, "returns to its training pose"));
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("knockdown: %s gets up after %.1f s\n", self.classname, time - self.vr_kd_since));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63733, "knockdown: %s gets up after %.1f s\n"), E(G->self)->classname.bits (), G->time - E(G->self)->vr_kd_since));
	}
	// if(self.vr_kd_getup)
	if (E(G->self)->vr_kd_getup)
	{
		// self.vr_kd_next = self.vr_kd_getup;
		game::self ().set (&qfields::vr_kd_next, E(G->self)->vr_kd_getup);
		// VR_Knockdown_Step();
		qc::VR_Knockdown_Step();
		// return;
		return;
	}
	// self.frame = xWhich == 2 ? self.vr_kd_frame2 : self.vr_kd_frame;
	if (xWhich == 2.0f)
	{
		ternary = E(G->self)->vr_kd_frame2;
	}
	else
	{
		ternary = E(G->self)->vr_kd_frame;
	}
	game::self ().set (&qfields::frame, ternary);
	// self.vr_kd_rev_to = xWhich == 2 ? self.vr_kd_rev_end2 : self.vr_kd_rev_end;
	if (xWhich == 2.0f)
	{
		ternary_77501 = E(G->self)->vr_kd_rev_end2;
	}
	else
	{
		ternary_77501 = E(G->self)->vr_kd_rev_end;
	}
	game::self ().set (&qfields::vr_kd_rev_to, ternary_77501);
	// self.think = VR_Knockdown_Reverse;
	game::self ().set (&qfields::think, G->VR_Knockdown_Reverse);
	// self.nextthink = time + VR_Knockdown_Interval();
	F(OFS_RETURN) = qc::VR_Knockdown_Interval();
	game::self ().set (&qfields::nextthink, G->time + F(OFS_RETURN));
	// };
}

// vr_knockdown.qc:417
void VR_Knockdown_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Think, 3);
	float t1 = F(86387); // (read before written on a path: the VM's slot)
	float st, lo, hi, search, which, floating, giveup, force, t0;
	int t2 = I(86388); // (read before written on a path: the VM's slot)
	// if(self.health <= 0 || self.vr_knockdown != 1)
	t0 = E(G->self)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->vr_knockdown != 1.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// self.think = VR_Knockdown_Think;
	game::self ().set (&qfields::think, G->VR_Knockdown_Think);
	// self.nextthink = time + 0.1;
	t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 418062));
	QCPP_STOREP(QI(t1), QI(G->time + 0.100000001f));
	// if(self.vr_kd_stagger)
	if (E(G->self)->vr_kd_stagger != 0.0f)
	{
		// float st = ragdollstaggered(self, self.vr_kd_mins, self.vr_kd_maxs);
		st = QBUILTINF(qb::ragdollstaggered, G->self, E(G->self)->vr_kd_mins, E(G->self)->vr_kd_maxs);
		// if(st == 1 && (time - self.vr_kd_since < VR_KD_STAGGER_MOST || self.vr_ag_tug_pl != world)) // (a tug's: its own end)
		t0 = st == 1.0f;
		if (QI(t0))
		{
			t1 = (G->time - E(G->self)->vr_kd_since) < G->FL_CLIENT_;
			if (!QI(t1))
			{
				t2 = QI(E(G->self)->vr_ag_tug_pl != G->world);
			}
			t1 = t1 || QF(t2);
		}
		if (t0 && t1)
		{
			// self.nextthink = time + 0.05;
			game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
			// return;
			return;
		}
		// if(st == 2)
		if (st == 2.0f)
		{
			// if(self.vr_kd_parry) // (a parry's: VR_Parry_Ragdoll, as VR_Parry_Recover ends the pose's)
			if (E(G->self)->vr_kd_parry != 0.0f)
			{
				// self.vr_kd_parry = 0;
				game::self ().set (&qfields::vr_kd_parry, 0.0f);
				// self.vr_parry_stagger_until = 0;
				game::self ().set (&qfields::vr_parry_stagger_until, 0.0f);
				// self.vr_melee_begun = 0;
				game::self ().set (&qfields::vr_melee_begun, 0.0f);
				// self.attack_state = AS_STRAIGHT;
				game::self ().set (&qfields::attack_state, G->TRUE_);
				// time - self.vr_kd_since));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63734, "parry interrupt: %s recovered (a ragdoll's stagger, %.2f s)\n"), E(G->self)->classname.bits (), G->time - E(G->self)->vr_kd_since));
			}
			// VR_Knockdown_Afoot("recovers from its stagger");
			qc::VR_Knockdown_Afoot(QSTR(63735, "recovers from its stagger"));
			// return;
			return;
		}
		// if(st == 3 && ragdollstagger(self, self.vr_kd_dir, 0, self.vr_kd_balance, 0))
		t0 = st == 3.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::ragdollstagger, G->self, E(G->self)->vr_kd_dir, 0.0f, E(G->self)->vr_kd_balance, 0.0f);
		}
		if (t0 && F(OFS_RETURN))
		{
			// self.vr_kd_since = time;
			game::self ().set (&qfields::vr_kd_since, G->time);
			// if(cvar_hget(cvarh_vr_knockdown_debug))
			t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
			if (QI(t0))
			{
				// self.vr_kd_balance));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63736, "knockdown: %s's stagger begun again (a loaded game), balance..."), E(G->self)->classname.bits (), E(G->self)->vr_kd_balance));
			}
			// self.nextthink = time + 0.05;
			game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
			// return;
			return;
		}
		// self.vr_kd_stagger = 0;
		game::self ().set (&qfields::vr_kd_stagger, 0.0f);
		// if(self.vr_kd_parry)
		if (E(G->self)->vr_kd_parry != 0.0f)
		{
			// self.vr_kd_parry = 0;
			game::self ().set (&qfields::vr_kd_parry, 0.0f);
			// time - self.vr_kd_since));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63737, "parry interrupt: %s went down from a ragdoll's stagger after..."), E(G->self)->classname.bits (), G->time - E(G->self)->vr_kd_since));
		}
		// float lo = max(0, cvar_hget(cvarh_vr_knockdown_time_min)) * VR_KD_DownScale(self);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_time_min);
		t0 = qbi::max_(0.0f, F(OFS_RETURN));
		lo = t0 * qc::VR_KD_DownScale(G->self.ofs ());
		// float hi = max(lo, cvar_hget(cvarh_vr_knockdown_time_max) * VR_KD_DownScale(self));
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_time_max);
		t0 = t0 * qc::VR_KD_DownScale(G->self.ofs ());
		hi = qbi::max_(lo, t0);
		// self.vr_kd_since = time;
		game::self ().set (&qfields::vr_kd_since, G->time);
		// self.vr_kd_until = time + lo + random() * (hi - lo);
		t0 = G->time + lo;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * (hi - lo));
		game::self ().set (&qfields::vr_kd_until, t0);
		// self.vr_kd_due = self.vr_kd_until;
		game::self ().set (&qfields::vr_kd_due, E(G->self)->vr_kd_until);
		// self.vr_kd_rise = 0;
		game::self ().set (&qfields::vr_kd_rise, 0.0f);
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI(t0))
		{
			// dprint(sprintf("knockdown: %s staggered and fell: down %.1f s\n", self.classname, self.vr_kd_until - time));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63738, "knockdown: %s staggered and fell: down %.1f s\n"), E(G->self)->classname.bits (), E(G->self)->vr_kd_until - G->time));
		}
		// return;
		return;
	}
	// if(!self.vr_kd_rise && VR_Knockdown_Held(self))
	t0 = !E(G->self)->vr_kd_rise;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Knockdown_Held(G->self.ofs ());
	}
	if (t0 && F(OFS_RETURN))
	{
		// VR_Knockdown_Keep(self, cvar_hget(cvarh_vr_knockdown_keep_time), "held");
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_keep_time);
		qc::VR_Knockdown_Keep(G->self.ofs (), F(OFS_RETURN), QSTR(54759, "held"));
	}
	// if(time < self.vr_kd_until)
	if (G->time < E(G->self)->vr_kd_until)
	{
		// return;
		return;
	}
	// if(!self.vr_kd_rise)
	if (!QI(E(G->self)->vr_kd_rise))
	{
		// self.vr_kd_rise = 1;
		game::self ().set (&qfields::vr_kd_rise, 1.0f);
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI(t0))
		{
			// time - self.vr_kd_since, self.vr_kd_due - self.vr_kd_since));
			t1 = E(G->self)->vr_kd_due - E(G->self)->vr_kd_since;
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63739, "knockdown: %s's get-up due after %.2f s down (its own timer ..."), E(G->self)->classname.bits (), G->time - E(G->self)->vr_kd_since, t1));
		}
		// if(!isragdoll(self))
	}
	t0 = QBUILTINF(qb::isragdoll, G->self);
	if (!QI(t0))
	{
		// setsize(self, self.vr_kd_mins, self.vr_kd_maxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->vr_kd_mins, E(G->self)->vr_kd_maxs);
		// self.solid = SOLID_SLIDEBOX;
		game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if(!walkmove(0, 0))
		t0 = QBUILTINF(qb::walkmove, 0.0f, 0.0f);
		if (!QI(t0))
		{
			// self.solid = SOLID_NOT_BUT_TOUCHABLE;
			game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
			// self.vr_kd_until = time + max(0.1, cvar_hget(cvarh_vr_knockdown_retry));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_retry);
			F(OFS_RETURN) = qbi::max_(0.100000001f, F(OFS_RETURN));
			game::self ().set (&qfields::vr_kd_until, G->time + F(OFS_RETURN));
			// return;
			return;
		}
		// VR_Knockdown_Stand(0);
		qc::VR_Knockdown_Stand(0.0f);
		// return;
		return;
	}
	// float search = max(0, cvar_hget(cvarh_vr_knockdown_search));
	search = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_search));
	// float which = ragdollgetup(self, self.vr_kd_frame, self.vr_kd_frame2, self.vr_kd_mins, self.vr_kd_maxs, search);
	which = QBUILTINF(qb::ragdollgetup, G->self, E(G->self)->vr_kd_frame, E(G->self)->vr_kd_frame2, E(G->self)->vr_kd_mins, E(G->self)->vr_kd_maxs, search);
	// if(which < 0)
	if (which < 0.0f)
	{
		// self.vr_kd_wet_since = 0;
		game::self ().set (&qfields::vr_kd_wet_since, 0.0f);
		// self.nextthink = time + 0.05;
		game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// if(which >= 3)
	if (which >= 3.0f)
	{
		// VR_Knockdown_Afoot("rises through its get-up");
		qc::VR_Knockdown_Afoot(QSTR(63740, "rises through its get-up"));
		// return;
		return;
	}
	// float floating = FALSE;
	floating = 0.0f;
	// if(!which)
	if (!QI(which))
	{
		// float giveup = cvar_hget(cvarh_vr_knockdown_water_giveup);
		giveup = qbi::cvar_hget(G->cvarh_vr_knockdown_water_giveup);
		// if(giveup > 0 && VR_Liquid_Level(self) > 0)
		t0 = giveup > 0.0f;
		if (QI(t0))
		{
			t1 = qc::VR_Liquid_Level(G->self.ofs ()) > 0.0f;
		}
		if (t0 && t1)
		{
			// if(!self.vr_kd_wet_since)
			if (!QI(E(G->self)->vr_kd_wet_since))
			{
				// self.vr_kd_wet_since = time;
				game::self ().set (&qfields::vr_kd_wet_since, G->time);
			}
			// if(time >= self.vr_kd_wet_since + giveup)
			if (G->time >= (E(G->self)->vr_kd_wet_since + giveup))
			{
				// max(48, search), TRUE);
				F(OFS_RETURN) = qbi::max_(48.0f, search);
				which = QBUILTINF(qb::ragdollgetup, G->self, E(G->self)->vr_kd_frame, E(G->self)->vr_kd_frame2, E(G->self)->vr_kd_mins, E(G->self)->vr_kd_maxs, F(OFS_RETURN), G->TRUE_);
				// floating = which != 0;
				floating = which != 0.0f;
			}
			// else
			// self.vr_kd_wet_since = 0;
		}
		else
		{
			game::self ().set (&qfields::vr_kd_wet_since, 0.0f);
			// float force = cvar_hget(cvarh_vr_knockdown_getup_force);
			force = qbi::cvar_hget(G->cvarh_vr_knockdown_getup_force);
			// if(force > 0 && time >= self.vr_kd_since + force)
			t0 = force > 0.0f;
			if (QI(t0))
			{
				t1 = G->time >= (E(G->self)->vr_kd_since + force);
			}
			if (t0 && t1)
			{
				// max(48, search), TRUE);
				F(OFS_RETURN) = qbi::max_(48.0f, search);
				which = QBUILTINF(qb::ragdollgetup, G->self, E(G->self)->vr_kd_frame, E(G->self)->vr_kd_frame2, E(G->self)->vr_kd_mins, E(G->self)->vr_kd_maxs, F(OFS_RETURN), G->TRUE_);
				// if(which && cvar_hget(cvarh_vr_knockdown_debug))
				if (which != 0.0f)
				{
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_debug);
				}
				if (which && F(OFS_RETURN))
				{
					// time - self.vr_kd_since));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63741, "knockdown: %s forced up after %.2f s down (no room to stand)..."), E(G->self)->classname.bits (), G->time - E(G->self)->vr_kd_since));
				}
				// if(!which)
			}
		}
		if (!QI(which))
		{
			// self.vr_kd_until = time + max(0.1, cvar_hget(cvarh_vr_knockdown_retry));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_retry);
			F(OFS_RETURN) = qbi::max_(0.100000001f, F(OFS_RETURN));
			game::self ().set (&qfields::vr_kd_until, G->time + F(OFS_RETURN));
			// return;
			return;
		}
		// self.vr_kd_wet_since = 0;
	}
	game::self ().set (&qfields::vr_kd_wet_since, 0.0f);
	// VR_Knockdown_Stand(which);
	qc::VR_Knockdown_Stand(which);
	// if(floating)
	if (floating != 0.0f)
	{
		// self.flags = self.flags - (self.flags & FL_ONGROUND); // (nothing under it: it sinks)
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI(t0))
		{
			// self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63742, "knockdown: %s found no floor out of the liquid: up where it ..."), E(G->self)->classname.bits (), E(G->self)->origin));
		}
		// };
	}
}

// vr_knockdown.qc:583
float VR_Knockdown_Start (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Start, 3);
	float oldSolid, pace, rise, lo, hi;
	int t1 = I(86387); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if(e.vr_shove != world && e.vr_shove.classname == "vr_shove" && e.vr_shove.owner == e)
	t0 = QI(E(e)->vr_shove != G->world);
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(E(e)->vr_shove)->classname, QSTR(53750, "vr_shove")));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(E(e)->vr_shove)->owner.ofs () == e);
	}
	if (QF(t0) && QF(t1))
	{
		// remove(e.vr_shove); // (its slide: the ragdoll is thrown instead)
		QBUILTIN(qb::remove, E(e)->vr_shove.bits ());
	}
	// e.vr_shove = world;
	Ent (e).set (&qfields::vr_shove, G->world);
	// e.vr_kd_stagger = 0;
	Ent (e).set (&qfields::vr_kd_stagger, 0.0f);
	// e.vr_kd_parry = 0;
	Ent (e).set (&qfields::vr_kd_parry, 0.0f);
	// e.vr_kd_mins = e.mins;
	Ent (e).set (&qfields::vr_kd_mins, E(e)->mins);
	// e.vr_kd_maxs = e.maxs;
	Ent (e).set (&qfields::vr_kd_maxs, E(e)->maxs);
	// e.vr_kd_movetype = e.movetype;
	Ent (e).set (&qfields::vr_kd_movetype, E(e)->movetype);
	// float oldSolid = e.solid;
	oldSolid = E(e)->solid;
	// e.vr_knockdown = 1;
	Ent (e).set (&qfields::vr_knockdown, 1.0f);
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (e).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// e.velocity = e.velocity * max(0, cvar_hget(cvarh_vr_knockdown_push));
	v0 = E(e)->velocity;
	v0 = v0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_push));
	Ent (e).set (&qfields::velocity, v0);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t0 = QI(E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_));
	Ent (e).set (&qfields::flags, QF(t0));
	// if(!ragdollknockdown(e))
	t0 = QI(QBUILTINF(qb::ragdollknockdown, e));
	if (!t0)
	{
		// e.vr_knockdown = 0;
		Ent (e).set (&qfields::vr_knockdown, 0.0f);
		// e.solid = oldSolid;
		Ent (e).set (&qfields::solid, oldSolid);
		// return FALSE;
		return 0.0f;
	}
	// float pace = VR_Attr_Mult(e, VR_ATTR_ST_RECOVER);
	pace = qc::VR_Attr_Mult(e, G->MOVETYPE_BOUNCE_);
	// float rise = VR_Attr_Mult(e, VR_ATTR_ST_GETUP);
	rise = qc::VR_Attr_Mult(e, G->IID_WETSUIT_);
	// if(pace != 1 || rise != 1)
	if ((pace != 1.0f) || (rise != 1.0f))
	{
		// ragdollpace(e, pace, rise);
		qc::ragdollpace(e, pace, rise);
	}
	// float lo = max(0, cvar_hget(cvarh_vr_knockdown_time_min)) * VR_KD_DownScale(e);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_time_min);
	t0 = QI(qbi::max_(0.0f, F(OFS_RETURN)));
	lo = QF(t0) * qc::VR_KD_DownScale(e);
	// float hi = max(lo, cvar_hget(cvarh_vr_knockdown_time_max) * VR_KD_DownScale(e));
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_knockdown_time_max));
	t0 = QI(QF(t0) * qc::VR_KD_DownScale(e));
	hi = qbi::max_(lo, QF(t0));
	// e.vr_kd_since = time;
	Ent (e).set (&qfields::vr_kd_since, G->time);
	// e.vr_kd_until = time + lo + random() * (hi - lo);
	t0 = QI(G->time + lo);
	F(OFS_RETURN) = qbi::random();
	t0 = QI(QF(t0) + (F(OFS_RETURN) * (hi - lo)));
	Ent (e).set (&qfields::vr_kd_until, QF(t0));
	// e.vr_kd_due = e.vr_kd_until;
	Ent (e).set (&qfields::vr_kd_due, E(e)->vr_kd_until);
	// e.vr_kd_rise = 0;
	Ent (e).set (&qfields::vr_kd_rise, 0.0f);
	// e.think = VR_Knockdown_Think;
	Ent (e).set (&qfields::think, G->VR_Knockdown_Think);
	// e.nextthink = time + 0.1;
	Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:632
float VR_Knockdown_ZombieFall (int e, int xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_ZombieFall, 7);
	float room, t0, t2;
	glm::vec3 way;
	// if(e.health <= 0 || e.vr_knockdown || e.vr_corpse || !e.vr_kd_chance_h || !canragdoll(e))
	t0 = (E(e)->health <= 0.0f) || E(e)->vr_knockdown;
	t2 = E(e)->vr_corpse;
	t0 = t0 || t2;
	if (!QI(t0))
	{
		t2 = !E(e)->vr_kd_chance_h;
	}
	if ((t0 || t2) || !QBUILTINF(qb::canragdoll, e))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_kd_room_dead_only = TRUE;
	G->vr_kd_room_dead_only = G->TRUE_;
	// float room = VR_Knockdown_MakeRoom(e);
	room = qc::VR_Knockdown_MakeRoom(e);
	// vr_kd_room_dead_only = FALSE;
	G->vr_kd_room_dead_only = G->cVR_OffHand;
	// if(!room || !VR_Knockdown_Start(e))
	if (!room || !qc::VR_Knockdown_Start(e))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector way = e.origin - xBy.origin;
	way = E(e)->origin - E(xBy)->origin;
	// way_z = 0;
	way.z = 0.0f;
	// if(xBy == world || xBy == e || vlen(way) < 1)
	t2 = xBy == e;
	if (((xBy == G->world.ofs ()) || t2) || qbi::vlen(way) < 1.0f)
	{
		// makevectors(e.angles);
		QBUILTIN(qb::makevectors, E(e)->angles);
		// way = '0 0 0' - v_forward;
		way = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward;
	}
	// ragdollshovetopple(e, normalize(way), VR_KD_ZOMBIE_PUSH, FALSE, VR_KD_ZOMBIE_REACH);
	QSETV(OFS_RETURN, qbi::normalize(way));
	QBUILTIN(qb::ragdollshovetopple, e, QV(OFS_RETURN), G->VR_MELEE_POMMEL_SWORD_, G->cVR_OffHand, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// e.vr_kd_until - time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63743, "knockdown: %s falls as a ragdoll (its own fall): down %.1f s..."), E(e)->classname.bits (), E(e)->vr_kd_until - G->time));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:665
float VR_Knockdown_Drown (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Drown, 2);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_knockdown) || e.health <= 0 || e.vr_knockdown || !e.vr_kd_chance_h ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_knockdown) || E(e)->health <= 0.0f;
	t1 = E(e)->vr_knockdown;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !E(e)->vr_kd_chance_h;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (e.flags & (FL_FLY | FL_SWIM)) || !(e.flags & FL_MONSTER) || random() >= cvar_hget(cvarh_vr_ragdoll_active_drown) ||
		t1 = (float)((int)E(e)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		F(OFS_RETURN) = qbi::random();
		t1 = F(OFS_RETURN);
		t1 = t1 >= qbi::cvar_hget(G->cvarh_vr_ragdoll_active_drown);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !ragdolldrown(e, 0))
		t1 = !QBUILTINF(qb::ragdolldrown, e, 0.0f);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Knockdown_MakeRoom(e) || !VR_Knockdown_Start(e))
	if (!qc::VR_Knockdown_MakeRoom(e) || !qc::VR_Knockdown_Start(e))
	{
		// return FALSE;
		return 0.0f;
	}
	// ragdolldrown(e, 1);
	QBUILTIN(qb::ragdolldrown, e, 1.0f);
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// e.vr_kd_until - time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63744, "knockdown: %s drowning: it struggles as a ragdoll, down %.1f..."), E(e)->classname.bits (), E(e)->vr_kd_until - G->time));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:694
float VR_Shove_Reach (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Reach, 4);
	float speed, g_, ternary, travel, t0, t2;
	glm::vec3 dir;
	// vector dir = e.velocity;
	dir = E(e)->velocity;
	// dir_z = 0;
	dir.z = 0.0f;
	// float speed = vlen(dir);
	speed = qbi::vlen(dir);
	// float g = max(1, cvar_hget(cvarh_sv_gravity) * (e.gravity ? e.gravity : 1));
	t2 = qbi::cvar_hget(G->cvarh_sv_gravity);
	if (E(e)->gravity != 0.0f)
	{
		ternary = E(e)->gravity;
	}
	else
	{
		ternary = 1.0f;
	}
	g_ = qbi::max_(1.0f, t2 * ternary);
	// float travel = speed * 2 * max(0, e.velocity_z) / g;
	t0 = speed * 2.0f;
	t0 = t0 * qbi::max_(0.0f, E(e)->velocity.z);
	travel = t0 / g_;
	// if(speed >= VR_SHOVE_MINSPEED)
	if (speed >= G->VR_SHOVE_MINSPEED_)
	{
		// travel = travel + speed * speed / (2 * VR_SHOVE_FRICTION);
		travel = travel + ((speed * speed) / 1000.0f);
	}
	// return travel;
	return travel;
}

// vr_knockdown.qc:719
float VR_Knockdown_Ledge (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Ledge, 2);
	float height, speed, travel, reach, clear, ground, half, d, t0;
	glm::vec3 dir, start, p, q;
	// float height = cvar_hget(cvarh_vr_knockdown_ledge_drop);
	height = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_drop);
	// vector dir = e.velocity;
	dir = E(e)->velocity;
	// dir_z = 0;
	dir.z = 0.0f;
	// float speed = vlen(dir);
	speed = qbi::vlen(dir);
	// if(!cvar_hget(cvarh_vr_knockdown_ledge) || height <= 0 || speed < 1)
	t0 = !qbi::cvar_hget(G->cvarh_vr_knockdown_ledge);
	t0 = t0 || (height <= 0.0f);
	if (t0 || (speed < 1.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// dir = dir * (1 / speed);
	dir = dir * (1.0f / speed);
	// float travel = VR_Shove_Reach(e);
	travel = qc::VR_Shove_Reach(e);
	// float reach = travel * max(0, cvar_hget(cvarh_vr_knockdown_ledge_reach)) + max(0, cvar_hget(cvarh_vr_knockdown_ledge_margin));
	t0 = travel * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_reach));
	reach = t0 + qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_margin));
	// if(reach < 1)
	if (reach < 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector start = e.origin + '0 0 1';
	start = E(e)->origin + glm::vec3(0.0f, 0.0f, 1.0f);
	// tracebox(start, e.mins, e.maxs, start + dir * reach, TRUE, e);
	QBUILTIN(qb::tracebox, start, E(e)->mins, E(e)->maxs, start + (dir * reach), G->TRUE_, e);
	// if(trace_startsolid)
	if (G->trace_startsolid != 0.0f)
	{
		// start = e.origin;
		start = E(e)->origin;
		// tracebox(start, e.mins, e.maxs, start + dir * reach, TRUE, e);
		QBUILTIN(qb::tracebox, start, E(e)->mins, E(e)->maxs, start + (dir * reach), G->TRUE_, e);
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// float clear = trace_fraction * reach;
	}
	clear = G->trace_fraction * reach;
	// float ground = e.origin_z + e.mins_z; // (its feet)
	ground = E(e)->origin.z + E(e)->mins.z;
	// float half = max(e.maxs_x, e.maxs_y);
	half = qbi::max_(E(e)->maxs.x, E(e)->maxs.y);
	// float d = 0;
	d = 0.0f;
	// while(d < clear)
s418743:
	for (;;)
	{
		frame.loop (2);
		if (!(d < clear)) goto s418804;
		// d = min(clear, d + VR_KD_LEDGE_STEP);
		d = qbi::min_(clear, d + G->FL_CLIENT_);
		// vector p = start + dir * d;
		p = start + (dir * d);
		// traceline(p, p - '0 0 1' * (p_z - ground + height), TRUE, e);
		QBUILTIN(qb::traceline, p, p - (glm::vec3(0.0f, 0.0f, 1.0f) * ((p.z - ground) + height)), G->TRUE_, e);
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// break;
			goto s418804;
		}
		// if(trace_fraction < 1)
		if (!(G->trace_fraction < 1.0f)) break;
		// ground = trace_endpos_z;
		ground = G->trace_endpos.z;
	}
	// continue;
	// vector q = p + dir * half;
	q = p + (dir * half);
	// tracebox(q, e.mins, e.maxs, q - '0 0 1' * (q_z + e.mins_z - (ground - height)), TRUE, e);
	QBUILTIN(qb::tracebox, q, E(e)->mins, E(e)->maxs, q - (glm::vec3(0.0f, 0.0f, 1.0f) * ((q.z + E(e)->mins.z) - (ground - height))), G->TRUE_, e);
	// if(!trace_startsolid && trace_fraction == 1)
	if (!((!G->trace_startsolid) && (G->trace_fraction == 1.0f))) goto s418743;
	// vr_kd_ledge_past = d + half;
	G->vr_kd_ledge_past = d + half;
	// vr_kd_ledge_edge = d;
	G->vr_kd_ledge_edge = d;
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// e.classname, d, reach, clear, height));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63745, "knockdown ledge: %s: an edge %.0f units ahead (reach %.0f, c..."), E(e)->classname.bits (), d, reach, clear, height));
	}
	// return TRUE;
	return G->TRUE_;
	// if(cvar_hget(cvarh_vr_knockdown_debug))
s418804:
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("knockdown ledge: %s: none (reach %.0f, clear %.0f)\n", e.classname, reach, clear));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63746, "knockdown ledge: %s: none (reach %.0f, clear %.0f)\n"), E(e)->classname.bits (), reach, clear));
	}
	// return FALSE;
	return 0.0f;
}

// vr_knockdown.qc:792
float VR_Knockdown_Stagger (int e, glm::vec3 xForward, float xPush, float xBalance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Stagger, 2);
	float slide, t0;
	// if(!VR_Knockdown_MakeRoom(e))
	t0 = qc::VR_Knockdown_MakeRoom(e);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float slide = VR_Shove_Reach(e); // (before its launch is cut: the shove's own)
	slide = qc::VR_Shove_Reach(e);
	// if(!VR_Knockdown_Start(e))
	t0 = qc::VR_Knockdown_Start(e);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(ragdollstagger(e, xForward, xPush, xBalance, slide, vr_kd_stagger_recover, vr_kd_stagger_sure, max(1, vr_kd_stagger_far)))
	F(OFS_RETURN) = qbi::max_(1.0f, G->vr_kd_stagger_far);
	t0 = QBUILTINF(qb::ragdollstagger, e, xForward, xPush, xBalance, slide, G->vr_kd_stagger_recover, G->vr_kd_stagger_sure, F(OFS_RETURN)) != 0.0f;
	if (QI(t0))
	{
		// e.vr_kd_stagger = 1;
		Ent (e).set (&qfields::vr_kd_stagger, 1.0f);
		// e.vr_kd_balance = xBalance;
		Ent (e).set (&qfields::vr_kd_balance, xBalance);
		// e.vr_kd_dir = xForward;
		Ent (e).set (&qfields::vr_kd_dir, xForward);
		// e.nextthink = time + 0.05;
		Ent (e).set (&qfields::nextthink, G->time + 0.0500000007f);
		// return TRUE;
		return G->TRUE_;
	}
	// ragdollshovetopple(e, xForward, xPush, FALSE, slide);
	QBUILTIN(qb::ragdollshovetopple, e, xForward, xPush, G->cVR_OffHand, slide);
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:826
float VR_Knockdown_LedgeBackpedal (int e, glm::vec3 xForward, float xPush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_LedgeBackpedal, 2);
	float vary, speed, carry, off, lowest, balance, t0, t7;
	glm::vec3 pushed, forward, across, way;
	// if(!VR_Knockdown_MakeRoom(e))
	t0 = qc::VR_Knockdown_MakeRoom(e);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector pushed = e.velocity;
	pushed = E(e)->velocity;
	// pushed_z = 0;
	pushed.z = 0.0f;
	// float vary = max(0, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_vary));
	vary = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_vary));
	// float speed = vlen(pushed) * max(0, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_speed)) * (1 + vary * (2 * random() - 1));
	t0 = qbi::vlen(pushed);
	t0 = t0 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_speed));
	t7 = 2.0f * qbi::random();
	speed = t0 * (1.0f + (vary * (t7 - 1.0f)));
	// speed = min(max(1, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_most)), max(cvar_hget(cvarh_vr_knockdown_ledge_backpedal_least), speed));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_most);
	t0 = qbi::max_(1.0f, F(OFS_RETURN));
	speed = qbi::min_(t0, qbi::max_(qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_least), speed));
	// float carry = VR_Shove_Reach(e) * (1 + vary * (2 * random() - 1)); // (before its launch is cut: the shove's own)
	t0 = qc::VR_Shove_Reach(e);
	t7 = 2.0f * qbi::random();
	carry = t0 * (1.0f + (vary * (t7 - 1.0f)));
	// carry = max(carry, vr_kd_ledge_past * max(1, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_carry)) * (1 + vary * random()));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_carry);
	t0 = G->vr_kd_ledge_past * qbi::max_(1.0f, F(OFS_RETURN));
	t7 = vary * qbi::random();
	carry = qbi::max_(carry, t0 * (1.0f + t7));
	// float off = cvar_hget(cvarh_vr_knockdown_ledge_backpedal_yaw) * (2 * random() - 1);
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_yaw);
	t7 = 2.0f * qbi::random();
	off = t0 * (t7 - 1.0f);
	// float lowest = min(1, max(0, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_balance)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_balance);
	lowest = qbi::min_(1.0f, qbi::max_(0.0f, F(OFS_RETURN)));
	// float balance = lowest + (1 - lowest) * random();
	t0 = 1.0f - lowest;
	t0 = t0 * qbi::random();
	balance = lowest + t0;
	// vector forward = xForward;
	forward = xForward;
	// forward_z = 0;
	forward.z = 0.0f;
	// forward = normalize(forward);
	forward = qbi::normalize(forward);
	// vector across = '0 0 0';
	across = glm::vec3(0.0f, 0.0f, 0.0f);
	// across_x = 0 - forward_y;
	across.x = 0.0f - forward.y;
	// across_y = forward_x;
	across.y = forward.x;
	// vector way = normalize(forward + across * (off * (3.14159 / 180))); // (a small angle)
	way = qbi::normalize(forward + (across * (off * 0.0174532793f)));
	// if(!VR_Knockdown_Start(e))
	t0 = qc::VR_Knockdown_Start(e);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!ragdollstagger(e, way, xPush * max(0, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_push)), balance, carry, 0, 2, speed))
	t0 = xPush * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_push));
	t0 = QBUILTINF(qb::ragdollstagger, e, way, t0, balance, carry, 0.0f, 2.0f, speed);
	if (!QI(t0))
	{
		// ragdollshovetopple(e, xForward, xPush, TRUE, vr_kd_ledge_past);
		QBUILTIN(qb::ragdollshovetopple, e, xForward, xPush, G->TRUE_, G->vr_kd_ledge_past);
		// return TRUE;
		return G->TRUE_;
	}
	// e.vr_kd_stagger = 1;
	Ent (e).set (&qfields::vr_kd_stagger, 1.0f);
	// e.vr_kd_balance = balance;
	Ent (e).set (&qfields::vr_kd_balance, balance);
	// e.vr_kd_dir = way;
	Ent (e).set (&qfields::vr_kd_dir, way);
	// e.nextthink = time + 0.05;
	Ent (e).set (&qfields::nextthink, G->time + 0.0500000007f);
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// e.classname, carry, speed, vr_kd_ledge_past, balance, off));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63747, "knockdown ledge: %s backpedals %.0f units from %.0f u/s (the..."), E(e)->classname.bits (), carry, speed, G->vr_kd_ledge_past, balance, off));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:874
float VR_Knockdown_Try (int e, glm::vec3 xForward, float xKind, float xHand, float xPush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Try, 2);
	const Ent self = game::self ();
	float t1 = F(77542); // (read before written on a path: the VM's slot)
	float base, chance, full, ternary, lost, ternary_77511, hands, ternary_77513, stamina, most, left, ternary_77517, ledge, ternary_77519, backpedal, topple, far_, surprise, ternary_77526, roll, balance, ternary_77529, reach, ternary_77540, t0;
	int ternary_77523, ternary_77524, ternary_77530, ternary_77531, ternary_77532, ternary_77533, ternary_77534, ternary_77535, ternary_77536, ternary_77537, ternary_77538;
	// if(!cvar_hget(cvarh_vr_knockdown) || !(self.flags & FL_CLIENT) || e.health <= 0 || e.vr_knockdown || !e.vr_kd_chance_h ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_knockdown);
	if (!QI(t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = (t0 || t1) || E(e)->health <= 0.0f;
	t1 = E(e)->vr_knockdown;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !E(e)->vr_kd_chance_h;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (e.flags & (FL_FLY | FL_SWIM)) || !(e.flags & FL_MONSTER) || !canragdoll(e) ||
		t1 = (float)((int)E(e)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !QBUILTINF(qb::canragdoll, e);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (VR_IsDummy(e) && cvar_hget(cvarh_vr_dummy_anchored)))
		t1 = qc::VR_IsDummy(e);
		if (t1 != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F(OFS_RETURN);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Manhandle_Shaken(e); // (a hand's hold may knock it down a moment: vr_foegrab_manhandle_stagger)
	qc::VR_Manhandle_Shaken(e);
	// float base = monstergroupget(e, MGP_SHOVE) * VR_Poise_Factor(e);
	QBUILTIN(qb::monstergroupget, e, G->IID_WETSUIT_);
	t0 = F(OFS_RETURN);
	base = t0 * qc::VR_Poise_Factor(e);
	// float chance = base * max(0, cvar_hget(cvarh_vr_knockdown_chance));
	chance = base * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_chance));
	// float full = e.max_health > 0 ? e.max_health : e.health;
	if (E(e)->max_health > 0.0f)
	{
		ternary = E(e)->max_health;
	}
	else
	{
		ternary = E(e)->health;
	}
	full = ternary;
	// float lost = full > 0 ? min(1, max(0, 1 - e.health / full)) : 0;
	if (full > 0.0f)
	{
		t0 = qbi::min_(1.0f, qbi::max_(0.0f, 1.0f - (E(e)->health / full)));
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	lost = ternary_77511;
	// chance = chance * (1 + max(0, cvar_hget(cvarh_vr_knockdown_damage)) * lost);
	t0 = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_damage)) * lost;
	chance = chance * (1.0f + t0);
	// float hands = xHand == -1 ? cvar_hget(cvarh_vr_knockdown_twohand) : cvar_hget(cvarh_vr_knockdown_onehand);
	if (xHand == -1.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_twohand);
		ternary_77513 = t0;
	}
	else
	{
		ternary_77513 = qbi::cvar_hget(G->cvarh_vr_knockdown_onehand);
	}
	hands = ternary_77513;
	// chance = chance * max(0, hands);
	chance = chance * qbi::max_(0.0f, hands);
	// (flatkick: the front kick knocks down vr_flat_kick_knockdown times as often as the two-handed shove)
	if (qvr::flatkick::gameKicking ())
	{
		chance = chance * qbi::max_(0.0f, qvr::vr_flat_kick_knockdown.value);
	}
	qvr::flatkick::gameReport ().chance = chance;
	// if(xKind != QVR_HITKIND_SHOVE)
	if (xKind != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// chance = chance * max(0, cvar_hget(cvarh_vr_knockdown_bash));
		chance = chance * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_bash));
	}
	// float stamina = 1;
	stamina = 1.0f;
	// if(VR_Stamina_On())
	t0 = qc::VR_Stamina_On() != 0.0f;
	if (QI(t0))
	{
		// float most = VR_Stamina_Max();
		most = qc::VR_Stamina_Max();
		// float left = most > 0 ? VR_Stamina_Left(self) / most : 1;
		if (most > 0.0f)
		{
			ternary_77517 = qc::VR_Stamina_Left(G->self.ofs ()) / most;
		}
		else
		{
			ternary_77517 = 1.0f;
		}
		left = ternary_77517;
		// stamina = max(0, 1 - max(0, cvar_hget(cvarh_vr_knockdown_stamina)) * (1 - left));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_stamina);
		stamina = qbi::max_(0.0f, 1.0f - (qbi::max_(0.0f, F(OFS_RETURN)) * (1.0f - left)));
	}
	// chance = chance * stamina * VR_KD_Scale(e); // (its group's Knockdown Chance: the Mini Bosses' half)
	t0 = chance * stamina;
	const float rested = chance; // (kickhit: before the stamina's cut)
	chance = t0 * qc::VR_KD_Scale(e);
	// kickhit (his words 2026-12-01: "Kicking while out of stamina also pushes enemies very far back because the active
	// ragdoll path isn't taken, the pushing distance when that path isn't taken should be consistent"): a flat blow on a
	// monster that would have staggered as a ragdoll but for the stamina's cut slides only as far as that stagger would
	// have carried it (box3d::staggerTravel: its share of the slide, the kick's speed), its launch scaled to match.
	if (qvr::flatkick::gameFlatBlow () && chance <= 0.0f && rested > 0.0f && stamina <= 0.0f)
	{
		QBUILTIN(qb::ragdollcanstagger, e);
		if (F(OFS_RETURN) != 0.0f)
		{
			const float slide = qc::VR_Shove_Reach(e);
			const float travel = qvr::box3d::staggerTravel (Ent (e).ed (), slide, qbi::max_(1.0f, G->vr_kd_stagger_far));
			if (slide > 1.0f && travel >= 0.0f)
			{
				Ent (e).set (&qfields::velocity, E(e)->velocity * za::sqrt (travel / slide));
				qvr::flatkick::gameReport ().slideFrom = slide;
				qvr::flatkick::gameReport ().slideTo = travel;
			}
		}
	}
	// float ledge = chance > 0 && VR_Knockdown_Ledge(e) && VR_KD_SureRoll(e);
	ledge = (chance > 0.0f && qc::VR_Knockdown_Ledge(e)) && qc::VR_KD_SureRoll(e);
	// vr_kd_ledge_zone = ledge ? 1 : 0;
	if (ledge != 0.0f)
	{
		ternary_77519 = 1.0f;
	}
	else
	{
		ternary_77519 = 0.0f;
	}
	G->vr_kd_ledge_zone = ternary_77519;
	// float backpedal = ledge && cvar_hget(cvarh_vr_knockdown_ledge_backpedal) && ragdollcanstagger(e);
	if (ledge != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal);
	}
	t0 = ledge && F(OFS_RETURN);
	if (QI(t0))
	{
		QBUILTIN(qb::ragdollcanstagger, e);
	}
	backpedal = t0 && F(OFS_RETURN);
	// if(ledge && cvar_hget(cvarh_vr_knockdown_ledge_backpedal))
	if (ledge != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal);
	}
	if (ledge && F(OFS_RETURN))
	{
		// float topple = max(0, cvar_hget(cvarh_vr_knockdown_ledge_topple));
		topple = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_topple));
		// float far = max(topple, cvar_hget(cvarh_vr_knockdown_ledge_backpedal_reach));
		far_ = qbi::max_(topple, qbi::cvar_hget(G->cvarh_vr_knockdown_ledge_backpedal_reach));
		// if(vr_kd_ledge_edge <= topple)
		if (G->vr_kd_ledge_edge <= topple)
		{
			// backpedal = FALSE;
			backpedal = G->cVR_OffHand;
			// else if(vr_kd_ledge_edge > far)
		}
		else if (G->vr_kd_ledge_edge > far_)
		{
			// ledge = FALSE;
			ledge = G->cVR_OffHand;
			// vr_kd_ledge_zone = 3;
			G->vr_kd_ledge_zone = 3.0f;
			// backpedal = FALSE;
			backpedal = G->cVR_OffHand;
		}
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI(t0))
		{
			// !ledge ? "too far, an ordinary shove" : backpedal ? "a backpedal" : "toppled over at once"));
			if (!QI(ledge))
			{
				ternary_77523 = QSTR(63749, "too far, an ordinary shove");
			}
			else
			{
				if (backpedal != 0.0f)
				{
					ternary_77524 = QSTR(63750, "a backpedal");
				}
				else
				{
					ternary_77524 = QSTR(63751, "toppled over at once");
				}
				ternary_77523 = ternary_77524;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63748, "knockdown ledge: %s: the edge %.0f units on: %s\n"), E(e)->classname.bits (), G->vr_kd_ledge_edge, ternary_77523));
		}
		// if(backpedal)
	}
	if (backpedal != 0.0f)
	{
		// vr_kd_ledge_zone = 2;
		G->vr_kd_ledge_zone = 2.0f;
	}
	// float surprise = (chance > 0 && VR_KD_SureRoll(e)) ? vr_kd_surprise : 0;
	if (chance > 0.0f && qc::VR_KD_SureRoll(e))
	{
		ternary_77526 = G->vr_kd_surprise;
	}
	else
	{
		ternary_77526 = 0.0f;
	}
	surprise = ternary_77526;
	// float roll = random();
	roll = qbi::random();
	if (roll < chance)
	{
		qvr::flatkick::gameReport ().downs++; // (flatkick: the rolls that say down, a stagger's balance under half; vr_flat_kick_test)
	}
	// if(backpedal)
	if (backpedal != 0.0f)
	{
		// return VR_Knockdown_LedgeBackpedal(e, xForward, xPush);
		return qc::VR_Knockdown_LedgeBackpedal(e, xForward, xPush);
	}
	// if(chance > 0 && !ledge && ragdollcanstagger(e))
	t0 = (chance > 0.0f) && (!ledge);
	if (QI(t0))
	{
		QBUILTIN(qb::ragdollcanstagger, e);
	}
	if (t0 && F(OFS_RETURN))
	{
		// float balance = surprise ? 0 : min(1, max(0, 0.5 + (roll - chance) * VR_KD_STAGGER_SLOPE));
		if (surprise != 0.0f)
		{
			ternary_77529 = 0.0f;
		}
		else
		{
			ternary_77529 = qbi::min_(1.0f, qbi::max_(0.0f, 0.5f + ((roll - chance) * G->VR_MELEE_WRIST_POMMEL_)));
		}
		balance = ternary_77529;
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI(t0))
		{
			// xKind == QVR_HITKIND_SHOVE ? "shove" : "bash", e.classname, xHand == -1 ? "two hands" : "one hand", base,
			if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				ternary_77530 = QSTR(54550, "shove");
			}
			else
			{
				ternary_77530 = QSTR(54549, "bash");
			}
			if (xHand == -1.0f)
			{
				ternary_77531 = QSTR(53828, "two hands");
			}
			else
			{
				ternary_77531 = QSTR(54525, "one hand");
				// e.health, full, stamina));
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63752, "knockdown: %s %s (%s): base %.2f, health %g of %g, stamina x..."), ternary_77530, E(e)->classname.bits (), ternary_77531, base, E(e)->health, full, stamina));
			// surprise == 1 ? " (unaware: down)" : surprise == 2 ? " (from behind: down)" : ""));
			if (surprise == 1.0f)
			{
				ternary_77532 = QSTR(63754, " (unaware: down)");
			}
			else
			{
				if (surprise == 2.0f)
				{
					ternary_77533 = QSTR(63755, " (from behind: down)");
				}
				else
				{
					ternary_77533 = QSTR(53425, "");
				}
				ternary_77532 = ternary_77533;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63753, ": chance %.2f, roll %.2f: a stagger, balance %.2f%s\n"), chance, roll, balance, ternary_77532));
		}
		// return VR_Knockdown_Stagger(e, xForward, xPush, balance);
		return qc::VR_Knockdown_Stagger(e, xForward, xPush, balance);
	}
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// xKind == QVR_HITKIND_SHOVE ? "shove" : "bash", e.classname, xHand == -1 ? "two hands" : "one hand", base, e.health,
		if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77534 = QSTR(54550, "shove");
		}
		else
		{
			ternary_77534 = QSTR(54549, "bash");
		}
		if (xHand == -1.0f)
		{
			ternary_77535 = QSTR(53828, "two hands");
		}
		else
		{
			ternary_77535 = QSTR(54525, "one hand");
			// full, stamina));
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63752, "knockdown: %s %s (%s): base %.2f, health %g of %g, stamina x..."), ternary_77534, E(e)->classname.bits (), ternary_77535, base, E(e)->health, full, stamina));
		// ledge ? " (over a ledge: down)" : surprise ? " (surprised: down)" : "", roll,
		if (ledge != 0.0f)
		{
			ternary_77536 = QSTR(63757, " (over a ledge: down)");
		}
		else
		{
			if (surprise != 0.0f)
			{
				ternary_77537 = QSTR(63758, " (surprised: down)");
			}
			else
			{
				ternary_77537 = QSTR(53425, "");
			}
			ternary_77536 = ternary_77537;
			// (ledge || surprise || roll < chance) ? ": down" : ""));
		}
		if ((ledge || surprise) || (roll < chance))
		{
			ternary_77538 = QSTR(63759, ": down");
		}
		else
		{
			ternary_77538 = QSTR(53425, "");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63756, ": chance %.2f%s, roll %.2f%s\n"), chance, ternary_77536, roll, ternary_77538));
	}
	// if(roll >= chance && !ledge && !surprise)
	t0 = (roll >= chance) && (!ledge);
	if (t0 && (!surprise))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Knockdown_MakeRoom(e))
	t0 = qc::VR_Knockdown_MakeRoom(e);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float reach = ledge ? vr_kd_ledge_past : VR_Shove_Reach(e); // (before its launch is cut: the shove's own)
	if (ledge != 0.0f)
	{
		ternary_77540 = G->vr_kd_ledge_past;
	}
	else
	{
		ternary_77540 = qc::VR_Shove_Reach(e);
	}
	reach = ternary_77540;
	// if(!VR_Knockdown_Start(e))
	t0 = qc::VR_Knockdown_Start(e);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// ragdollshovetopple(e, xForward, xPush, ledge, reach);
	QBUILTIN(qb::ragdollshovetopple, e, xForward, xPush, ledge, reach);
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:998
float VR_Knockdown_GetUpShove (int e, glm::vec3 xForward, float xPush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_GetUpShove, 2);
	const Ent self = game::self ();
	float t1 = F(77511); // (read before written on a path: the VM's slot)
	float how, reach, lo, hi, t0;
	int ternary, ternary_77509;
	// if(!cvar_hget(cvarh_vr_knockdown_getup_shove) || !cvar_hget(cvarh_vr_knockdown) || !(self.flags & FL_CLIENT) ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_knockdown_getup_shove);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_knockdown);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// e.health <= 0 || !(e.flags & FL_MONSTER) || !e.vr_knockdown || (VR_IsDummy(e) && cvar_hget(cvarh_vr_dummy_anchored)))
		t1 = E(e)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !E(e)->vr_knockdown;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qc::VR_IsDummy(e);
		if (t1 != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F(OFS_RETURN);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float how = 0;
	how = 0.0f;
	// if(e.vr_knockdown == 1 && e.vr_kd_rise && !e.vr_kd_stagger && isragdoll(e))
	t1 = E(e)->vr_kd_rise;
	t0 = ((E(e)->vr_knockdown == 1.0f) && t1) && !E(e)->vr_kd_stagger;
	if (QI(t0))
	{
		QBUILTIN(qb::isragdoll, e);
	}
	if (t0 && F(OFS_RETURN))
	{
		// how = ragdollstagger(e, xForward, xPush, max(0, cvar_hget(cvarh_vr_knockdown_getup_shove_step)),
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_getup_shove_step);
		F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
		// cvar_hget(cvarh_vr_knockdown_getup_shove_late), 0, 3);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_getup_shove_late);
		how = QBUILTINF(qb::ragdollstagger, e, xForward, xPush, t0, F(OFS_RETURN), 0.0f, 3.0f);
		// if(how == 2)
		if (how == 2.0f)
		{
			// e.vr_kd_stagger = 1;
			Ent (e).set (&qfields::vr_kd_stagger, 1.0f);
			// e.vr_kd_since = time;
			Ent (e).set (&qfields::vr_kd_since, G->time);
			// e.vr_kd_dir = xForward;
			Ent (e).set (&qfields::vr_kd_dir, xForward);
			// e.vr_kd_balance = 0;
			Ent (e).set (&qfields::vr_kd_balance, 0.0f);
			// e.nextthink = time + 0.05;
			Ent (e).set (&qfields::nextthink, G->time + 0.0500000007f);
		}
		// else if(e.vr_knockdown == 2 && VR_Knockdown_MakeRoom(e))
	}
	else
	{
		t0 = E(e)->vr_knockdown == 2.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Knockdown_MakeRoom(e);
		}
		if (t0 && F(OFS_RETURN))
		{
			// float reach = VR_Shove_Reach(e);
			reach = qc::VR_Shove_Reach(e);
			// if(VR_Knockdown_Start(e))
			t0 = qc::VR_Knockdown_Start(e) != 0.0f;
			if (QI(t0))
			{
				// ragdollshovetopple(e, xForward, xPush, FALSE, reach);
				QBUILTIN(qb::ragdollshovetopple, e, xForward, xPush, G->cVR_OffHand, reach);
				// how = 3;
				how = 3.0f;
			}
			// if(!how)
		}
	}
	if (!QI(how))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(how != 2)
	if (how != 2.0f)
	{
		// float lo = max(0, cvar_hget(cvarh_vr_knockdown_time_min)) * VR_KD_DownScale(e);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_time_min);
		t0 = qbi::max_(0.0f, F(OFS_RETURN));
		lo = t0 * qc::VR_KD_DownScale(e);
		// float hi = max(lo, cvar_hget(cvarh_vr_knockdown_time_max) * VR_KD_DownScale(e));
		t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_time_max);
		t0 = t0 * qc::VR_KD_DownScale(e);
		hi = qbi::max_(lo, t0);
		// e.vr_kd_since = time;
		Ent (e).set (&qfields::vr_kd_since, G->time);
		// e.vr_kd_until = time + lo + random() * (hi - lo);
		t0 = G->time + lo;
		F(OFS_RETURN) = qbi::random();
		t0 = t0 + (F(OFS_RETURN) * (hi - lo));
		Ent (e).set (&qfields::vr_kd_until, t0);
		// e.vr_kd_due = e.vr_kd_until;
		Ent (e).set (&qfields::vr_kd_due, E(e)->vr_kd_until);
		// e.vr_kd_rise = 0;
		Ent (e).set (&qfields::vr_kd_rise, 0.0f);
		// e.think = VR_Knockdown_Think;
		Ent (e).set (&qfields::think, G->VR_Knockdown_Think);
		// e.nextthink = time + 0.1;
		Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// vr_kd_getup_shoves++;
	G->vr_kd_getup_shoves = G->vr_kd_getup_shoves + 1.0f;
	// vr_kd_getup_shove_how = how;
	G->vr_kd_getup_shove_how = how;
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI(t0))
	{
		// how == 2 ? "a balance step" : how == 3 ? "down again from its get-up" : "back down, an active ragdoll"));
		if (how == 2.0f)
		{
			ternary = QSTR(63761, "a balance step");
		}
		else
		{
			if (how == 3.0f)
			{
				ternary_77509 = QSTR(63762, "down again from its get-up");
			}
			else
			{
				ternary_77509 = QSTR(63763, "back down, an active ragdoll");
			}
			ternary = ternary_77509;
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63760, "knockdown: %s shoved getting up (push %.2f): %s\n"), E(e)->classname.bits (), xPush, ternary));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_knockdown.qc:1064
void VR_Knockdown_WhyNot (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_WhyNot, 2);
	float most, ternary, count, freeable, t0, t1, t2, t3, t4, t5;
	int x, why, ternary_77506;
	// float most = cvar_hget(cvarh_vr_ragdoll_max);
	most = qbi::cvar_hget(G->cvarh_vr_ragdoll_max);
	// m.vr_knockdown, m.vr_kd_chance_h, m.flags & (FL_FLY | FL_SWIM))); // (sprintf: 8 arguments at most)
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63764, "whynot: %s health %g, vr_knockdown %g, chance handle %g, fla..."), E(m)->classname.bits (), E(m)->health, E(m)->vr_knockdown, E(m)->vr_kd_chance_h, (float)((int)E(m)->flags & (int)3.0f)));
	// dprint(sprintf(", monster group %g's chance %g x vr_knockdown_chance %g\n", monstergroup(m),
	QBUILTIN(qb::monstergroup, m);
	// monstergroupget(m, MGP_SHOVE), cvar_hget(cvarh_vr_knockdown_chance)));
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::monstergroupget, m, G->IID_WETSUIT_);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_knockdown_chance);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63765, ", monster group %g's chance %g x vr_knockdown_chance %g\n"), t0, t1, F(OFS_RETURN)));
	// cvar_hget(cvarh_vr_knockdown), canragdoll(m), ragdollcanstagger(m), isragdoll(m),
	t0 = qbi::cvar_hget(G->cvarh_vr_knockdown);
	QBUILTIN(qb::canragdoll, m);
	t1 = F(OFS_RETURN);
	QBUILTIN(qb::ragdollcanstagger, m);
	t2 = F(OFS_RETURN);
	QBUILTIN(qb::isragdoll, m);
	// VR_IsDummy(m) && cvar_hget(cvarh_vr_dummy_anchored), VR_Stamina_On() ? VR_Stamina_Left(self) : -1, VR_Stamina_Max()));
	t3 = F(OFS_RETURN);
	t4 = qc::VR_IsDummy(m);
	if (t4 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dummy_anchored);
	}
	t4 = t4 && F(OFS_RETURN);
	t5 = qc::VR_Stamina_On() != 0.0f;
	if (QI(t5))
	{
		t5 = qc::VR_Stamina_Left(G->self.ofs ());
		ternary = t5;
	}
	else
	{
		ternary = -1.0f;
	}
	F(OFS_RETURN) = qc::VR_Stamina_Max();
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63766, "whynot: vr_knockdown %g, canragdoll %g, ragdollcanstagger %g..."), t0, t1, t2, t3, t4, ternary, F(OFS_RETURN)));
	// float count = 0;
	count = 0.0f;
	// float freeable = 0;
	freeable = 0.0f;
	// for(entity x = nextent(world); x; x = nextent(x))
	x = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!x) break;
		// if(x == m || !isragdoll(x) || x.vr_corpse_placed == 1)
		t0 = x == m;
		if (!QI(t0))
		{
			t1 = !QBUILTINF(qb::isragdoll, x);
		}
		t0 = t0 || t1;
		if (!QI(t0))
		{
			t1 = E(x)->vr_corpse_placed == 1.0f;
		}
		if (t0 || t1)
		{
			// continue;
			// count = count + 1;
		}
		else
		{
			count = count + 1.0f;
			// if(x.health <= 0)
			if (E(x)->health <= 0.0f)
			{
				// if(VR_DeathDoll_InUse(x))
				t0 = qc::VR_DeathDoll_InUse(x) != 0.0f;
				if (QI(t0))
				{
					// why = "kept: a dead player's body";
					why = QSTR(63767, "kept: a dead player's body");
					// else if(x.vr_corpse_placed && VR_PlacedCorpse_Near(x))
				}
				else
				{
					t0 = E(x)->vr_corpse_placed;
					t1 = t0 != 0.0f;
					if (QI(t1))
					{
						F(OFS_RETURN) = qc::VR_PlacedCorpse_Near(x);
					}
					if (t0 && F(OFS_RETURN))
					{
						// why = "kept: a placed corpse near you";
						why = QSTR(63768, "kept: a placed corpse near you");
						// else
						// why = "dead: can go";
					}
					else
					{
						why = QSTR(63769, "dead: can go");
						// freeable = freeable + 1;
						freeable = freeable + 1.0f;
						// else if(x.vr_knockdown == 1)
					}
				}
			}
			else if (E(x)->vr_knockdown == 1.0f)
			{
				// why = "knocked down: can be killed for room";
				why = QSTR(63770, "knocked down: can be killed for room");
				// freeable = freeable + 1;
				freeable = freeable + 1.0f;
				// else
				// why = "ALIVE, not knocked down: never freed";
			}
			else
			{
				why = QSTR(63771, "ALIVE, not knocked down: never freed");
				// x.vr_knockdown, why));
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63772, "whynot:   ragdoll %s at %v health %g, vr_knockdown %g: %s\n"), E(x)->classname.bits (), E(x)->origin, E(x)->health, E(x)->vr_knockdown, why));
			// }
		}
		x = QBUILTINI(qb::nextent, x);
	}
	// (most >= 1 && (count < most || freeable > 0)) ? "room" : "NO ROOM (no shove, throw or lift makes a ragdoll)"));
	if (most >= 1.0f && ((count < most) || (freeable > 0.0f)))
	{
		ternary_77506 = QSTR(63774, "room");
	}
	else
	{
		ternary_77506 = QSTR(63775, "NO ROOM (no shove, throw or lift makes a ragdoll)");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63773, "whynot: ragdolls %g of vr_ragdoll_max %g, %g can be freed: %..."), count, most, freeable, ternary_77506));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_KD_Scale ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KD_Scale (I(OFS_PARM0));
}
void VR_KD_DownScale ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KD_DownScale (I(OFS_PARM0));
}
void VR_KD_SureRoll ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KD_SureRoll (I(OFS_PARM0));
}
void VR_Knockdown_Keep ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Keep (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Knockdown_Held ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Held (I(OFS_PARM0));
}
void VR_Knockdown_SetupOwn ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_SetupOwn (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Knockdown_SetupReverse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_SetupReverse (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void VR_Knockdown_Interval ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Interval ();
}
void VR_Knockdown_RemoveBody ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_RemoveBody (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PlacedCorpse_Near ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PlacedCorpse_Near (I(OFS_PARM0));
}
void VR_Knockdown_MakeRoom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_MakeRoom (I(OFS_PARM0));
}
void VR_Knockdown_FastForwardDeath ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_FastForwardDeath ();
	QCPP_DONEG();
}
void VR_Knockdown_EaseDummy ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_EaseDummy ();
	QCPP_DONEG();
}
void VR_Knockdown_Reverse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Reverse ();
	QCPP_DONEG();
}
void VR_Knockdown_Step ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Step ();
	QCPP_DONEG();
}
void VR_Knockdown_Upright ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Upright ();
	QCPP_DONEG();
}
void VR_Knockdown_Afoot ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Afoot (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Knockdown_Stand ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Stand (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Knockdown_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_Think ();
	QCPP_DONEG();
}
void VR_Knockdown_Start ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Start (I(OFS_PARM0));
}
void VR_Knockdown_ZombieFall ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_ZombieFall (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Knockdown_Drown ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Drown (I(OFS_PARM0));
}
void VR_Shove_Reach ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Shove_Reach (I(OFS_PARM0));
}
void VR_Knockdown_Ledge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Ledge (I(OFS_PARM0));
}
void VR_Knockdown_Stagger ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Stagger (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_Knockdown_LedgeBackpedal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_LedgeBackpedal (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
}
void VR_Knockdown_Try ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_Try (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_Knockdown_GetUpShove ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Knockdown_GetUpShove (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
}
void VR_Knockdown_WhyNot ()
{
	float *const qg = qcvm->globals;
	qc::VR_Knockdown_WhyNot (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
