// vr_playerdisarm_grab.cpp -- the game code of QuakeC's vr_playerdisarm_grab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_playerdisarm_grab.h"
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
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int weaponhotspot = 82;
constexpr int lagcompbegin = 211;
constexpr int find = 17;
constexpr int lagcompend = 212;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PDG_Log = 20361;
constexpr int VR_PDG_Gap = 20362;
constexpr int VR_PDG_End = 20363;
constexpr int VR_PDG_Try = 20364;
constexpr int VR_PDG_Hold = 20365;
constexpr int VR_PDG_Frame = 20366;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_playerdisarm_grab.qc:17
void VR_PDG_Log (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Log, 3);
	// void(string s) VR_PDG_Log = { dprint(sprintf("pdisarm: %s\n", s)); };
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(72005, "pdisarm: %s\n"), s));
}

// vr_playerdisarm_grab.qc:22
float VR_PDG_Gap (int v, float vh, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Gap, 5);
	float ok, d, i;
	int was;
	glm::vec3 hs;
	// entity was = self;
	was = G->self.ofs ();
	// self = v; // (VR_Melee_Line's helpers read self)
	G->self = Ent (v);
	// float ok = VR_Parry_WeaponLine(v, vh);
	ok = qc::VR_Parry_WeaponLine(v, vh);
	// self = was;
	G->self = Ent (was);
	// if(!ok)
	if (!QI(ok))
	{
		// return 1000000;
		return 1000000.0f;
	}
	// float d = VR_SegmentDistance(at, at, vr_parry_butt, vr_parry_end);
	d = qc::VR_SegmentDistanceEps(at, at, G->vr_parry_butt, G->vr_parry_end, 9.99999975e-05f, 9.99999975e-05f);
	// for(float i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 4.0f)) break;
		// vector hs = weaponhotspot(v, vh, i);
		hs = QBUILTINV(qb::weaponhotspot, v, vh, i);
		// if(hs != '0 0 0')
		if (qvne(hs, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// d = min(d, vlen(at - hs));
			d = qbi::min_(d, qbi::vlen(at - hs));
		}
		// }
		i = i + 1.0f;
	}
	// return d;
	return d;
}

// vr_playerdisarm_grab.qc:44
void VR_PDG_End (int pl, int why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_End, 2);
	float t0;
	// if(why != "")
	if (QI(QCPP_SNE(why, QSTR(53425, ""))))
	{
		// pl.vr_pdg_of.netname, why, pl.vr_pdg_peak, cvar_hget(cvarh_vr_player_disarm_pull)));
		t0 = E(pl)->vr_pdg_of.bits ();
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_pull);
		qc::VR_PDG_Log(QI(QBUILTINF(qb::sprintf, QSTR(72006, "%s lets go of %s's weapon (%s; fastest pull %.2f m/s, %g nee..."), E(pl)->netname.bits (), E(QI(t0))->netname.bits (), why, E(pl)->vr_pdg_peak, F(OFS_RETURN))));
		// vr_pdg_slips = vr_pdg_slips + 1;
		G->vr_pdg_slips = G->vr_pdg_slips + 1.0f;
	}
	// pl.vr_pdg_of = world;
	Ent (pl).set (&qfields::vr_pdg_of, G->world);
	// };
}

// vr_playerdisarm_grab.qc:57
float VR_PDG_Try (int pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Try, 1);
	float t2 = F(87451); // (read before written on a path: the VM's slot)
	float m2u, reach, lc, bestHand, bestGap, vh, g_, most, sp, ternary, t0, t1;
	int best, v;
	glm::vec3 at, rel, v3;
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// float reach = cvar_hget(cvarh_vr_player_disarm_reach) * 0.01 * m2u;
	t0 = qbi::cvar_hget(G->cvarh_vr_player_disarm_reach) * 0.00999999978f;
	reach = t0 * m2u;
	// float lc = lagcompbegin(pl);
	lc = QBUILTINF(qb::lagcompbegin, pl);
	// vector at = VRGetEntHandPos(pl, h);
	at = (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand));
	// entity best = world;
	best = G->world.ofs ();
	// float bestHand = 0;
	bestHand = 0.0f;
	// float bestGap = reach;
	bestGap = reach;
	// entity v = VR_Player();
	v = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(v)
	for (;;)
	{
		frame.loop (1);
		if (!v) break;
		// if(v != pl && (v.flags & FL_CLIENT) && v.health > 0 && v.deadflag == DEAD_NO &&
		t1 = v != pl;
		if (QI(t1))
		{
			t2 = (float)((int)E(v)->flags & (int)G->FL_CLIENT_);
		}
		t1 = t1 && t2;
		if (QI(t1))
		{
			t2 = E(v)->health > 0.0f;
		}
		t1 = t1 && t2;
		if (QI(t1))
		{
			t2 = E(v)->deadflag == G->cVR_OffHand;
		}
		t1 = t1 && t2;
		if (QI(t1))
		{
			// vlen(v.origin - pl.origin) < 200)
			t2 = qbi::vlen(E(v)->origin - E(pl)->origin) < 200.0f;
		}
		if (t1 && t2)
		{
			// for(float vh = 0; vh < 2; vh++)
			vh = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(vh < 2.0f)) break;
				// float g = VR_PDG_Gap(v, vh, at);
				g_ = qc::VR_PDG_Gap(v, vh, at);
				// if(g <= bestGap)
				if (g_ <= bestGap)
				{
					// best = v;
					best = v;
					// bestHand = vh;
					bestHand = vh;
					// bestGap = g;
					bestGap = g_;
				}
				// }
				vh = vh + 1.0f;
			}
		}
		// v = VR_NextPlayer(v);
		v = QBUILTINI(qb::find, v, fld::classname, QSTR(53483, "player"));
	}
	// }
	// vector rel = '0 0 0';
	rel = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(best)
	if (best)
	{
		// rel = VRGetEntHandVelU(pl, h) + pl.velocity - (VRGetEntHandVelU(best, bestHand) + best.velocity);
		QSETV(OFS_RETURN, qc::VRGetEntHandVelU(pl, h));
		v3 = QV(OFS_RETURN) + E(pl)->velocity;
		QSETV(OFS_RETURN, qc::VRGetEntHandVelU(best, bestHand));
		rel = v3 - (QV(OFS_RETURN) + E(best)->velocity);
	}
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		QBUILTIN(qb::lagcompend);
	}
	// if(!best)
	if (!best)
	{
		// return FALSE;
		return 0.0f;
	}
	// float most = cvar_hget(cvarh_vr_agrunt_grab_speed); // (the armed humanoids' rule: a deliberate grab, not a swipe)
	most = qbi::cvar_hget(G->cvarh_vr_agrunt_grab_speed);
	// float sp = vlen(rel) * (vr_hand_time_scale > 0 ? vr_hand_time_scale : 1) / m2u;
	t2 = qbi::vlen(rel);
	if (G->vr_hand_time_scale > 0.0f)
	{
		ternary = G->vr_hand_time_scale;
	}
	else
	{
		ternary = 1.0f;
	}
	sp = (t2 * ternary) / m2u;
	// if(most > 0 && sp > most)
	if ((most > 0.0f) && (sp > most))
	{
		// best.netname, sp));
		qc::VR_PDG_Log(QI(QBUILTINF(qb::sprintf, QSTR(72007, "%s's hand %g through %s's weapon at %.2f m/s: too fast to ta..."), E(pl)->netname.bits (), h, E(best)->netname.bits (), sp)));
		// return FALSE;
		return 0.0f;
	}
	// pl.vr_pdg_of = best;
	Ent (pl).set (&qfields::vr_pdg_of, Ent (best));
	// pl.vr_pdg_hand = h;
	Ent (pl).set (&qfields::vr_pdg_hand, h);
	// pl.vr_pdg_vhand = bestHand;
	Ent (pl).set (&qfields::vr_pdg_vhand, bestHand);
	// pl.vr_pdg_since = time;
	Ent (pl).set (&qfields::vr_pdg_since, G->time);
	// pl.vr_pdg_peak = 0;
	Ent (pl).set (&qfields::vr_pdg_peak, 0.0f);
	// best.netname, bestHand, bestGap, sp));
	qc::VR_PDG_Log(QI(QBUILTINF(qb::sprintf, QSTR(72008, "%s's hand %g takes hold of %s's weapon (hand %g), %.1f units..."), E(pl)->netname.bits (), h, E(best)->netname.bits (), bestHand, bestGap, sp)));
	// return TRUE;
	return G->TRUE_;
}

// vr_playerdisarm_grab.qc:120
void VR_PDG_Hold (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Hold, 6);
	float t5 = F(77534); // (read before written on a path: the VM's slot)
	float h, vh, m2u, lc, gap, pull, ternary, t0, t7, t9, t10, t16, t23;
	int v, name, why, ternary_77519;
	glm::vec3 at, rel, chest, v3;
	// entity v = pl.vr_pdg_of;
	v = E(pl)->vr_pdg_of.ofs ();
	// float h = pl.vr_pdg_hand;
	h = E(pl)->vr_pdg_hand;
	// float vh = pl.vr_pdg_vhand;
	vh = E(pl)->vr_pdg_vhand;
	// if(pl.health <= 0 || !VRIsHandEmpty(pl, h) || VR_HandGrabUtil_Impl_GetLastReleaseTime(pl, h) > pl.vr_pdg_since)
	t0 = E(pl)->health <= 0.0f || !qc::VRIsHandEmpty(pl, h);
	if (!QI(t0))
	{
		t7 = (E(pl)->mainhand_lastreleasetime * (h != G->cVR_OffHand)) + (E(pl)->offhand_lastreleasetime * (h == G->cVR_OffHand));
		t5 = t7 > E(pl)->vr_pdg_since;
	}
	if (t0 || t5)
	{
		// VR_PDG_End(pl, "let go");
		qc::VR_PDG_End(pl, QSTR(53514, "let go"));
		// return;
		return;
	}
	// if(v.health <= 0 || v.deadflag != DEAD_NO || !(v.flags & FL_CLIENT) || VRIsHandWeaponless(v, vh))
	t0 = E(v)->health <= 0.0f;
	if (!QI(t0))
	{
		t5 = E(v)->deadflag != G->cVR_OffHand;
	}
	if (((t0 || t5) || !(float)((int)E(v)->flags & (int)G->FL_CLIENT_)) || ((E(v)->weapon * (vh != G->cVR_OffHand)) + (E(v)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f)
	{
		// VR_PDG_End(pl, ""); // (dead, gone -- a leaver's body is DEAD_DEAD --, or it left his hand some other way)
		qc::VR_PDG_End(pl, QSTR(53425, ""));
		// return;
		return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// float lc = lagcompbegin(pl);
	lc = QBUILTINF(qb::lagcompbegin, pl);
	// vector at = VRGetEntHandPos(pl, h);
	at = (E(pl)->handpos * float(h != G->cVR_OffHand)) + (E(pl)->offhandpos * float(h == G->cVR_OffHand));
	// float gap = VR_PDG_Gap(v, vh, at);
	gap = qc::VR_PDG_Gap(v, vh, at);
	// vector rel = VRGetEntHandVelU(pl, h) + pl.velocity - (VRGetEntHandVelU(v, vh) + v.velocity);
	QSETV(OFS_RETURN, qc::VRGetEntHandVelU(pl, h));
	v3 = QV(OFS_RETURN) + E(pl)->velocity;
	QSETV(OFS_RETURN, qc::VRGetEntHandVelU(v, vh));
	rel = v3 - (QV(OFS_RETURN) + E(v)->velocity);
	// vector chest = v.origin + v.view_ofs * 0.6;
	chest = E(v)->origin + (E(v)->view_ofs * 0.600000024f);
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		QBUILTIN(qb::lagcompend);
	}
	// float pull = (rel * normalize(at - chest)) * (vr_hand_time_scale > 0 ? vr_hand_time_scale : 1) / m2u;
	t9 = qdot(rel, qbi::normalize(at - chest));
	t10 = G->vr_hand_time_scale > 0.0f;
	if (QI(t10))
	{
		ternary = G->vr_hand_time_scale;
	}
	else
	{
		ternary = 1.0f;
	}
	pull = (t9 * ternary) / m2u;
	// pl.vr_pdg_peak = max(pl.vr_pdg_peak, pull);
	F(OFS_RETURN) = qbi::max_(E(pl)->vr_pdg_peak, pull);
	Ent (pl).set (&qfields::vr_pdg_peak, F(OFS_RETURN));
	// if(time > pl.vr_pdg_since && pull >= cvar_hget(cvarh_vr_player_disarm_pull))
	if (G->time > E(pl)->vr_pdg_since && pull >= qbi::cvar_hget(G->cvarh_vr_player_disarm_pull))
	{
		// pl.vr_pdg_of = world;
		Ent (pl).set (&qfields::vr_pdg_of, G->world);
		// vr_pdg_takes = vr_pdg_takes + 1;
		G->vr_pdg_takes = G->vr_pdg_takes + 1.0f;
		// string name = WeaponNameOf(VRGetEntWeapon(v, vh), VRGetEntWeaponFlags(v, vh));
		t16 = (E(v)->weapon * (vh != G->cVR_OffHand)) + (E(v)->weapon2 * (vh == G->cVR_OffHand));
		name = qc::WeaponNameOf(t16, (E(v)->weaponflags * (vh != G->cVR_OffHand)) + (E(v)->weaponflags2 * (vh == G->cVR_OffHand)));
		// string why = sprintf("pulled at %.2f m/s", pull);
		why = QBUILTINI(qb::sprintf, QSTR(72009, "pulled at %.2f m/s"), pull);
		// VR_Player_Disarm(v, vh, pl, h, '0 0 0', 0, why);
		qc::VR_Player_Disarm(v, vh, pl, h, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, why);
		// VRIsHandWeaponless(pl, h) ? "it falls" : "in his hand"));
		if ((((E(pl)->weapon * (h != G->cVR_OffHand)) + (E(pl)->weapon2 * (h == G->cVR_OffHand))) == 0.0f) != 0.0f)
		{
			ternary_77519 = QSTR(72011, "it falls");
		}
		else
		{
			ternary_77519 = QSTR(72012, "in his hand");
		}
		qc::VR_PDG_Log(QI(QBUILTINF(qb::sprintf, QSTR(72010, "%s's %s (hand %g) taken by %s (hand %g): %s; %s"), E(v)->netname.bits (), name, vh, E(pl)->netname.bits (), h, why, ternary_77519)));
		// return;
		return;
	}
	// if(gap > cvar_hget(cvarh_vr_player_disarm_slip) * 0.01 * m2u)
	t23 = qbi::cvar_hget(G->cvarh_vr_player_disarm_slip) * 0.00999999978f;
	if (gap > (t23 * m2u))
	{
		// VR_PDG_End(pl, sprintf("slipped off, %.1f units from it", gap));
		QBUILTIN(qb::sprintf, QSTR(72013, "slipped off, %.1f units from it"), gap);
		qc::VR_PDG_End(pl, QI(F(OFS_RETURN)));
	}
	// };
}

// vr_playerdisarm_grab.qc:166
void VR_PDG_Frame (int pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDG_Frame, 2);
	float t1 = F(87500); // (read before written on a path: the VM's slot)
	float h, t0;
	// if(!cvar_hget(cvarh_vr_player_disarm_pvp) || !cvar_hget(cvarh_vr_player_disarm_grab) || !(pl.flags & FL_CLIENT))
	t0 = !qbi::cvar_hget(G->cvarh_vr_player_disarm_pvp);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_player_disarm_grab);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !(float)((int)E(pl)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 || t1)
	{
		// pl.vr_pdg_of = world;
		Ent (pl).set (&qfields::vr_pdg_of, G->world);
		// return;
		return;
	}
	// if(pl.vr_pdg_of)
	if (E(pl)->vr_pdg_of)
	{
		// VR_PDG_Hold(pl);
		qc::VR_PDG_Hold(pl);
		// return;
		return;
	}
	// if(pl.health <= 0)
	if (E(pl)->health <= 0.0f)
	{
		// return;
		return;
	}
	// for(float h = 0; h < 2; h++)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// if(VR_Hand_Free(pl, h, VR_HANDFREE_LOCKED) && VR_HandGrabUtil_StartedHandGrabbing(pl, h) && VR_PDG_Try(pl, h))
		t0 = qc::VR_Hand_Free(pl, h, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing(pl, h);
		}
		t0 = t0 && F(OFS_RETURN);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_PDG_Try(pl, h);
		}
		if (t0 && F(OFS_RETURN))
		{
			// return;
			return;
		}
		// }
		h = h + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PDG_Log ()
{
	float *const qg = qcvm->globals;
	qc::VR_PDG_Log (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PDG_Gap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PDG_Gap (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
}
void VR_PDG_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_PDG_End (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_PDG_Try ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PDG_Try (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_PDG_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_PDG_Hold (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PDG_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PDG_Frame (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
