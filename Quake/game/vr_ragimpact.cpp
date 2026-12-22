// vr_ragimpact.cpp -- the game code of QuakeC's vr_ragimpact.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ragimpact.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int vr_rimp_next = 23373;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Manhandle_Shaken = 9419;
constexpr int VR_FoeGrab_Manhandle = 9420;
constexpr int VR_RagImpact_By = 9421;
constexpr int VR_RagImpact_Piece = 9422;
constexpr int VR_RagImpact_Amount = 9423;
constexpr int VR_RagImpact_Scale = 9424;
constexpr int VR_RagImpact_Deal = 9425;
constexpr int VR_RagSmash = 9426;
constexpr int VR_RagImpact_Hit = 9427;
constexpr int VR_RagImpact_StandingAt = 9428;
constexpr int VR_RagImpact_Underfoot = 9429;
constexpr int VR_RagImpact_Stomp = 9430;
constexpr int VR_RagImpact_CrushPush = 9431;
constexpr int VR_RagImpact_CrushSound = 9432;
constexpr int VR_RagImpact_Crush = 9433;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_corpse {58543}; // "a corpse"
constexpr game::StrImm a_limb_worn_through_by_impacts {63942}; // "a limb worn through by impacts"
constexpr game::StrImm a_ragdoll {58542}; // "a ragdoll"
constexpr game::StrImm big {63966}; // ", big"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm crushed_s_s_you_landing_at {63965}; // "crushed (%s%s), you landing at %.1f m/s, wearing %.2f"
constexpr game::StrImm demon_dland2_wav {53818}; // "demon/dland2.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm gib_something_popped {63962}; // "gib (something popped)"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm held {63950}; // " held"
constexpr game::StrImm impact {63939}; // "impact"
constexpr game::StrImm its_head_pops {63941}; // ", its head pops"
constexpr game::StrImm its_head_worn_through_by_impacts {63940}; // "its head worn through by impacts"
constexpr game::StrImm limb {58042}; // "limb"
constexpr game::StrImm limb_g {62301}; // "limb %g"
constexpr game::StrImm manhandle_s_health_g_of_g {63935}; // "manhandle: %s (health %g of %g, staggered %.2f s ago): kn..."
constexpr game::StrImm nothing_touched {63953}; // "nothing touched"
constexpr game::StrImm piece_g_at_v {63952}; // "piece %g at %v"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm ragimpact_crush_push_s_s_part {63960}; // "ragimpact crush push: %s's part at %v down and out at %.0..."
constexpr game::StrImm ragimpact_crush_s_under_your_feet {63951}; // "ragimpact crush: %s under your feet at %v: %s\n"
constexpr game::StrImm ragimpact_crush_sound_s_volume_2f {63961}; // "ragimpact crush sound: %s, volume %.2f\n"
constexpr game::StrImm ragimpact_landed_at_0f_u_s {63964}; // "ragimpact: landed at %.0f u/s: no monster under your feet\n"
constexpr game::StrImm ragimpact_s_corpse_s_s_1f {63938}; // "ragimpact: %s corpse, %s: %s, %.1f into its %s (worn %.1f..."
constexpr game::StrImm ragimpact_s_dented_at_its_s {63948}; // "ragimpact: %s dented at its %s (%.1f damage, into %v)\n"
constexpr game::StrImm ragimpact_s_health_g_s_1f {63944}; // "ragimpact: %s (health %g), %s: %.1f damage"
constexpr game::StrImm ragimpact_stomp_s_0f_kg_knocked {63959}; // "ragimpact stomp: %s (%.0f kg) knocked down, health %g: la..."
constexpr game::StrImm ragimpact_stomp_s_0f_kg_stands {63956}; // "ragimpact stomp: %s (%.0f kg) stands: landed at %.0f u/s,..."
constexpr game::StrImm ragimpact_stomp_s_cannot_be_knocked {63954}; // "ragimpact stomp: %s cannot be knocked down (knockdown %g,..."
constexpr game::StrImm ragimpact_stomp_s_no_ragdoll_no {63958}; // "ragimpact stomp: %s: no ragdoll (no room)\n"
constexpr game::StrImm ragimpact_stomp_s_stands_its_group {63957}; // "ragimpact stomp: %s stands: its group's Knockdown Chance ..."
constexpr game::StrImm ragsmash_s_at_v_out_v {63946}; // "ragsmash: %s at %v (out %v), %.1f m/s, %.1f past the leas..."
constexpr game::StrImm staggered {55917}; // "staggered"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm struck_at_1f_m_s_1f {63949}; // "struck at %.1f m/s (%.1f raw)%s, %.1f kg behind it"
constexpr game::StrImm the_limb_pops {63943}; // ", the limb pops"
constexpr game::StrImm thud_nothing_popped {63963}; // "thud (nothing popped)"
constexpr game::StrImm to_its_s_worn_1f_of {63945}; // " to its %s (worn %.1f of %.1f)%s\n"
constexpr game::StrImm torso {63937}; // "torso"
constexpr game::StrImm weak {63936}; // "weak"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ragimpact.qc:38
void ArrayGet_vr_rimp_next (float __indexg)
{
	QCPP_ENTERF (24953);
	// .float vr_rimp_next[VR_LIMB_JOINTS + 1]; // until when a strike on each piece does not count again (the torso 0, the head 1, a limb its joint + 1: every rig joi
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_rimp_next);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_rimp_next + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_rimp_next + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::vr_rimp_next + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_rimp_next + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::vr_rimp_next + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::vr_rimp_next + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::vr_rimp_next + 23);
			return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG (g::vr_rimp_next + 24);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 25.0f));
	QCPP_RETURNG (g::vr_rimp_next + 24);
	return;
}


// vr_ragimpact.qc:46
void VR_Manhandle_Shaken (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Manhandle_Shaken);
	// e.vr_kd_shaken = time;
	e.set (&qfields::vr_kd_shaken, G->time);
	// };
}

// vr_ragimpact.qc:55
float VR_FoeGrab_Manhandle (Ent m, float xHand, float xHold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Manhandle);
	float full, ternary, window, weak, why, ternary_77510, t0, t1;
	int ternary_77511;
	glm::vec3 was;
	// if(m.health <= 0 || m.vr_knockdown || !m.vr_kd_chance_h || (m.flags & (FL_FLY | FL_SWIM)) || !(m.flags & FL_MONSTER) ||
	t1 = E (m)->vr_knockdown;
	t0 = (E (m)->health <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = !E (m)->vr_kd_chance_h;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// VR_IsDummy(m) || !canragdoll(m))
		F (OFS_RETURN) = qc::VR_IsDummy (m);
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		t1 = !bi::canragdoll (m);
	}
	if (t0 || t1)
	{
		// return 0;
		return 0.0f;
	}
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
	// float window = cvar_hget(cvarh_vr_foegrab_manhandle_stagger);
	window = qbi::cvar_hget (G->cvarh_vr_foegrab_manhandle_stagger);
	// float weak = cvar_hget(cvarh_vr_foegrab_manhandle_health);
	weak = qbi::cvar_hget (G->cvarh_vr_foegrab_manhandle_health);
	// float why = 0;
	why = 0.0f;
	// if(window > 0 && m.vr_kd_shaken > 0 && time - m.vr_kd_shaken <= window)
	t0 = window > 0.0f;
	if (QI (t0))
	{
		t1 = E (m)->vr_kd_shaken > 0.0f;
	}
	if ((t0 && t1) && (G->time - E (m)->vr_kd_shaken) <= window)
	{
		// why = 1;
		why = 1.0f;
		// else if(weak > 0 && m.health <= full * weak)
	}
	else
	{
		if (weak > 0.0f && E (m)->health <= (full * weak))
		{
			// why = 2;
			why = 2.0f;
		}
		// if(!why || !VR_Knockdown_MakeRoom(m))
	}
	if (!why || !qc::VR_Knockdown_MakeRoom (m))
	{
		// return 0;
		return 0.0f;
	}
	// vector was = m.velocity;
	was = E (m)->velocity;
	// m.velocity = '0 0 0';
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(!VR_Knockdown_Start(m))
	t0 = qc::VR_Knockdown_Start (m);
	if (!QI (t0))
	{
		// m.velocity = was;
		m.set (&qfields::velocity, was);
		// return 0;
		return 0.0f;
	}
	// m.vr_kd_until = max(m.vr_kd_until, time + xHold * VR_KD_DownScale(m));
	t0 = xHold * qc::VR_KD_DownScale (m);
	m.set (&qfields::vr_kd_until, qbi::max_ (E (m)->vr_kd_until, G->time + t0));
	// haptic(xHand, 0, 0.12, 50, 0.7);
	bi::haptic (xHand, 0.0f, 0.119999997f, 50.0f, 0.699999988f);
	// if(cvar_hget(cvarh_vr_knockdown_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_knockdown_debug) != 0.0f;
	if (QI (t0))
	{
		// full, m.vr_kd_shaken > 0 ? time - m.vr_kd_shaken : -1, why == 1 ? "staggered" : "weak"));
		if (E (m)->vr_kd_shaken > 0.0f)
		{
			ternary_77510 = G->time - E (m)->vr_kd_shaken;
		}
		else
		{
			ternary_77510 = -1.0f;
		}
		if (why == 1.0f)
		{
			ternary_77511 = qstr::staggered.id ();
		}
		else
		{
			ternary_77511 = qstr::weak.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::manhandle_s_health_g_of_g, E (m)->classname.bits (), E (m)->health, full, ternary_77510, ternary_77511));
	}
	// return why;
	return why;
}

// Limb grabs (raggrab; the engine's vr_foegrab.cpp limbGrab, vr_foegrab_ragdoll): hand `xHand` of self (a player)
// just took `m` (a living humanoid of a group whose Limb Grab is on, standing) by a limb: its knockdown's ragdoll made
// from the pose it is drawn in and a stagger begun where it stands (no carry, its balance `xBalance`), as the weapon
// tug's begins (VR_AG_TugBegin). 1: staggering (the engine hands its hold over to the ragdoll); 2: down instead (no
// stagger: held as any knockdown); 0: it can't be one now (held standing).
float VR_FoeGrab_RagGrab (Ent m, float xHand, float xBalance)
{
	QCPP_VM ();
	if (E (m)->health <= 0.0f || E (m)->vr_knockdown != 0.0f || E (m)->vr_kd_chance_h == 0.0f ||
	    ((int)E (m)->flags & 3) != 0 || ((int)E (m)->flags & (int)G->FL_MONSTER_) == 0 || qc::VR_IsDummy (m) != 0.0f ||
	    bi::canragdoll (m) == 0.0f || qc::VR_Knockdown_MakeRoom (m) == 0.0f)
	{
		return 0.0f;
	}
	glm::vec3 way = E (m)->origin - E (G->self)->origin;
	way.z = 0.0f;
	if (qbi::vlen (way) < 1.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
		way = G->v_forward * -1.0f;
	}
	way = qbi::normalize (way);
	const glm::vec3 wasVel = E (m)->velocity;
	const float wasFlags = E (m)->flags;
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::flags, (float)((int)E (m)->flags | (int)qk::FL_ONGROUND));
	if (qc::VR_Knockdown_Start (m) == 0.0f)
	{
		m.set (&qfields::velocity, wasVel);
		m.set (&qfields::flags, wasFlags);
		return 0.0f;
	}
	bi::haptic (xHand, 0.0f, 0.1f, 60.0f, 0.6f);
	if (bi::ragdollstagger (m, way, 0.0f, qbi::min_ (1.0f, qbi::max_ (0.0f, xBalance)), 0.0f, -1.0f, 0.0f) == 0.0f)
	{
		return 2.0f;
	}
	m.set (&qfields::vr_kd_stagger, 1.0f);
	m.set (&qfields::vr_kd_balance, xBalance);
	m.set (&qfields::vr_kd_dir, way);
	m.set (&qfields::nextthink, G->time + 0.0500000007f);
	return 1.0f;
}

// vr_ragimpact.qc:97
Ent VR_RagImpact_By (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_By);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	float t0;
	int p;
	// for(entity p = VR_Player(); p != world; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(p != G->world.ofs ()))
			break;
		// if(VR_Carry_Held(p, cVR_MainHand) == m || VR_Carry_Held(p, cVR_OffHand) == m)
		t0 = qc::VR_Carry_Held (Ent (p), G->TRUE_) == m;
		if (!QI (t0))
		{
			t1 = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand) == m;
		}
		if (t0 || t1)
		{
			// return p;
			return Ent (p);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// if(m.vr_rag_letgo != world && time - m.vr_rag_letgo_time <= max(0, cvar_hget(cvarh_vr_ragimpact_time)))
	t0 = E (m)->vr_rag_letgo != G->world;
	if (QI (t0))
	{
		t1 = G->time - E (m)->vr_rag_letgo_time;
		t1 = t1 <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_time));
	}
	if (t0 && t1)
	{
		// return m.vr_rag_letgo;
		return E (m)->vr_rag_letgo;
	}
	// return world;
	return G->world;
}

// vr_ragimpact.qc:114
float VR_RagImpact_Piece (Ent m, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Piece);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float p, t0;
	// if(m.health <= 0)
	if (E (m)->health <= 0.0f)
	{
		// float p = VR_Limb_WearPiece(m, xAt);
		p = qc::VR_Limb_WearPiece (m, xAt);
		// if(p > 0 && !(VR_Limb_Allowed(m) && cvar_hget(cvarh_vr_limbs_corpses)))
		t0 = p > 0.0f;
		if (QI (t0))
		{
			t1 = qc::VR_Limb_Allowed (m);
			if (t1 != 0.0f)
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
			}
			t1 = !(t1 && F (OFS_RETURN));
		}
		if (t0 && t1)
		{
			// return -1;
			return -1.0f;
		}
		// return p;
		return p;
	}
	// return VR_Limb_PieceAt(m, xAt, VR_Decap_Allowed(m), VR_Limb_Allowed(m));
	t0 = qc::VR_Decap_Allowed (m);
	return qc::VR_Limb_PieceAt (m, xAt, t0, qc::VR_Limb_Allowed (m));
}

// vr_ragimpact.qc:131
float VR_RagImpact_Amount (float xMass, float xExcess)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Amount);
	float dmg, curve, t0;
	// if(xExcess <= 0)
	if (xExcess <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float dmg = max(0, cvar_hget(cvarh_vr_ragimpact_damage)) * max(0, xMass) * xExcess;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_damage));
	t0 = t0 * qbi::max_ (0.0f, xMass);
	dmg = t0 * xExcess;
	// float curve = max(0.1, cvar_hget(cvarh_vr_ragimpact_curve));
	curve = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragimpact_curve));
	// if(curve != 1)
	if (curve != 1.0f)
	{
		// dmg = dmg * pow(xExcess / max(0.1, cvar_hget(cvarh_vr_ragimpact_curve_ref)), curve - 1);
		t0 = xExcess / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragimpact_curve_ref));
		dmg = dmg * bi::pow (t0, curve - 1.0f);
	}
	// return dmg;
	return dmg;
}

// vr_ragimpact.qc:148
float VR_RagImpact_Scale (float xDamage, float xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Scale);
	float most, ternary, t0;
	// if(xPiece == 0)
	if (xPiece == 0.0f)
	{
		// xDamage = xDamage * max(0, cvar_hget(cvarh_vr_ragimpact_head));
		xDamage = xDamage * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_head));
		// else if(xPiece > 0)
	}
	else if (xPiece > 0.0f)
	{
		// xDamage = xDamage * max(0, cvar_hget(cvarh_vr_ragimpact_limb));
		xDamage = xDamage * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_limb));
	}
	// float most = cvar_hget(cvarh_vr_ragimpact_max);
	most = qbi::cvar_hget (G->cvarh_vr_ragimpact_max);
	// return most > 0 ? min(most, xDamage) : xDamage;
	if (most > 0.0f)
	{
		t0 = qbi::min_ (most, xDamage);
		ternary = t0;
		return ternary;
	}
	ternary = xDamage;
	return ternary;
}

// vr_ragimpact.qc:165
void VR_RagImpact_Deal (Ent m, Ent xBy, glm::vec3 xAt, float xPiece, float xDamage, float xShare, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Deal);
	float hp, loud, wear, ternary_77520, worn, dmg, t0, t1;
	int piece, ternary, ternary_77517, pops;
	glm::vec3 mid, vel;
	// VR_Corpse_Parts(m);
	qc::VR_Corpse_Parts (m);
	// float hp = max(1, VR_Corpse_Health() * max(0, cvar_hget(cvarh_vr_ragimpact_piece_hp)));
	F (OFS_RETURN) = qc::VR_Corpse_Health ();
	t0 = F (OFS_RETURN);
	t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_piece_hp));
	hp = qbi::max_ (1.0f, t0);
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	// vector vel = normalize(xAt - mid) * 200; // (a pop's burst: its blood and bits go out from the body)
	vel = qbi::normalize (xAt - mid) * 200.0f;
	// string piece = xPiece == 0 ? "head" : (xPiece > 0 ? sprintf("limb %g", xPiece) : "torso");
	if (xPiece == 0.0f)
	{
		ternary = qstr::head.id ();
	}
	else
	{
		if (xPiece > 0.0f)
		{
			t0 = bi::sprintf (qstr::limb_g, xPiece).bits ();
			ternary_77517 = QI (t0);
		}
		else
		{
			ternary_77517 = qstr::torso.id ();
		}
		ternary = ternary_77517;
	}
	piece = ternary;
	// float loud = vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug);
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	loud = G->vr_rimp_test || F (OFS_RETURN);
	// float wear = xShare >= 0 ? xShare * hp : xDamage * max(0, cvar_hget(cvarh_vr_ragimpact_wear)); // (its own health's loss)
	if (xShare >= 0.0f)
	{
		ternary_77520 = xShare * hp;
	}
	else
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragimpact_wear);
		ternary_77520 = xDamage * qbi::max_ (0.0f, F (OFS_RETURN));
	}
	wear = ternary_77520;
	// if(m.health <= 0)
	if (E (m)->health <= 0.0f)
	{
		// if(xPiece < 0)
		if (xPiece < 0.0f)
		{
			// return;
			return;
		}
		// vr_rimp_dealt = vr_rimp_dealt + 1;
		G->vr_rimp_dealt = G->vr_rimp_dealt + 1.0f;
		// vr_rimp_total = vr_rimp_total + xDamage;
		G->vr_rimp_total = G->vr_rimp_total + xDamage;
		// if(loud)
		if (loud != 0.0f)
		{
			// xBy.classname, xDamage, piece, m.vr_limb_corpse_dmg[xPiece] + wear, hp));
			t0 = QCPP_LOADF (m, (qc::ArrayGet_vr_limb_corpse_dmg (xPiece), I (OFS_RETURN)));
			bi::dprint (bi::sprintf (qstr::ragimpact_s_corpse_s_s_1f,
			                         E (m)->classname.bits (),
			                         xWhat,
			                         E (xBy)->classname.bits (),
			                         xDamage,
			                         piece,
			                         t0 + wear,
			                         hp));
		}
		// if(wear > 0)
		if (wear > 0.0f)
		{
			// VR_Limb_WearInto(m, xBy, xPiece, wear, vel, QVR_DECAP_BLUNT, hp, "impact");
			qc::VR_Limb_WearInto (m, xBy, xPiece, wear, vel, G->AID_PLASMA_, hp, qstr::impact);
		}
		// return;
		return;
	}
	// vr_rimp_dealt = vr_rimp_dealt + 1;
	G->vr_rimp_dealt = G->vr_rimp_dealt + 1.0f;
	// vr_rimp_total = vr_rimp_total + xDamage;
	G->vr_rimp_total = G->vr_rimp_total + xDamage;
	// float worn = 0;
	worn = 0.0f;
	// if(xPiece >= 0)
	if (xPiece >= 0.0f)
	{
		// m.vr_limb_corpse_dmg[xPiece] = m.vr_limb_corpse_dmg[xPiece] + wear;
		qc::ArrayGet_vr_limb_corpse_dmg (xPiece);
		t0 = F (OFS_RETURN);
		t1 = QCPP_LOADF (m, (qc::ArrayGet_vr_limb_corpse_dmg (xPiece), I (OFS_RETURN)));
		QSETF (m, QI (t0), 425905, t1 + wear);
		// worn = m.vr_limb_corpse_dmg[xPiece];
		worn = QCPP_LOADF (m, (qc::ArrayGet_vr_limb_corpse_dmg (xPiece), I (OFS_RETURN)));
	}
	// float dmg = xDamage;
	dmg = xDamage;
	// string pops = "";
	pops = qstr::empty.id ();
	// if(xPiece == 0 && worn >= hp)
	if ((xPiece == 0.0f) && (worn >= hp))
	{
		// if(VR_Decap_Arm(m, xBy, xAt, vel, QVR_DECAP_BLUNT))
		t0 = qc::VR_Decap_Arm (m, xBy, xAt, vel, G->AID_PLASMA_) != 0.0f;
		if (QI (t0))
		{
			// vr_decap_chance = 1000; // (sure: past its health, whatever the pop chances)
			G->vr_decap_chance = 1000.0f;
			// vr_decap_why = "its head worn through by impacts";
			G->vr_decap_why = qstr::its_head_worn_through_by_impacts;
			// pops = ", its head pops";
			pops = qstr::its_head_pops.id ();
		}
		// dmg = max(dmg, m.health + 1);
		dmg = qbi::max_ (dmg, E (m)->health + 1.0f);
		// else if(xPiece > 0 && worn >= hp && dmg >= m.health && VR_Limb_Arm(m, xBy, xAt, vel, QVR_DECAP_BLUNT, xPiece))
	}
	else
	{
		t1 = worn >= hp;
		if ((((xPiece > 0.0f) && t1) && dmg >= E (m)->health) && qc::VR_Limb_Arm (m, xBy, xAt, vel, G->AID_PLASMA_, xPiece))
		{
			// vr_decap_chance = 1000;
			G->vr_decap_chance = 1000.0f;
			// vr_decap_why = "a limb worn through by impacts";
			G->vr_decap_why = qstr::a_limb_worn_through_by_impacts;
			// pops = ", the limb pops";
			pops = qstr::the_limb_pops.id ();
		}
		// if(loud)
	}
	if (loud != 0.0f)
	{
		// dprint(sprintf("ragimpact: %s (health %g), %s: %.1f damage", m.classname, m.health, xWhat, dmg));
		bi::dprint (bi::sprintf (qstr::ragimpact_s_health_g_s_1f, E (m)->classname.bits (), E (m)->health, xWhat, dmg));
		// dprint(sprintf(" to its %s (worn %.1f of %.1f)%s\n", piece, worn, hp, pops));
		bi::dprint (bi::sprintf (qstr::to_its_s_worn_1f_of, piece, worn, hp, pops));
	}
	// VR_Hit_BeginAs(QVR_HITKIND_NONE, FALSE); // (no kind: the ragdoll's own strike)
	qc::VR_Hit_BeginAs (G->cVR_OffHand, G->cVR_OffHand);
	// T_Damage(m, world, xBy, dmg);
	qc::T_Damage (m, G->world, xBy, dmg);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// };
}

// vr_ragimpact.qc:248
void VR_RagSmash (Ent m, glm::vec3 xAt, float xSpeed, float xExcess, glm::vec3 xInto)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagSmash);
	float t1 = F (77517); // (read before written on a path: the VM's slot)
	float t, vol, size, bleeds, ternary, t0, t2;
	glm::vec3 n, v0, v1;
	// if(!cvar_hget(cvarh_vr_ragsmash) || time < m.vr_rsmash_next || xSpeed < cvar_hget(cvarh_vr_ragsmash_min_speed))
	t0 = !qbi::cvar_hget (G->cvarh_vr_ragsmash);
	if (!QI (t0))
	{
		t1 = G->time < E (m)->vr_rsmash_next;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = xSpeed < qbi::cvar_hget (G->cvarh_vr_ragsmash_min_speed);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// m.vr_rsmash_next = time + max(0, cvar_hget(cvarh_vr_ragsmash_cooldown));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragsmash_cooldown);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	m.set (&qfields::vr_rsmash_next, G->time + F (OFS_RETURN));
	// float t = min(1, max(0, xExcess / max(0.1, cvar_hget(cvarh_vr_ragsmash_full_speed))));
	t0 = xExcess / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragsmash_full_speed));
	t = qbi::min_ (1.0f, qbi::max_ (0.0f, t0));
	// float vol = min(4, (0.25 + 0.75 * t) * max(0, cvar_hget(cvarh_vr_ragsmash_volume)));
	t0 = 0.25f + (0.75f * t);
	t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragsmash_volume));
	vol = qbi::min_ (4.0f, t0);
	// vr_rsmash_vol = vol;
	G->vr_rsmash_vol = vol;
	// vr_rsmash_t = t;
	G->vr_rsmash_t = t;
	// if(vol > 0)
	if (vol > 0.0f)
	{
		// sound_pitch(m, CHAN_AUTO, "zombie/z_hit.wav", vol, ATTN_NORM, 110 - 22 * t + crandom() * 4);
		t0 = 110.0f - (22.0f * t);
		t1 = qc::crandom () * 4.0f;
		qc::sound_pitch (m, G->cVR_OffHand, qstr::zombie_z_hit_wav, vol, G->TRUE_, t0 + t1);
		// sound_pitch(m, CHAN_AUTO, "demon/dland2.wav", vol * 0.6, ATTN_NORM, 104 - 14 * t + crandom() * 3);
		t0 = vol * 0.600000024f;
		t1 = 104.0f - (14.0f * t);
		t2 = qc::crandom () * 3.0f;
		qc::sound_pitch (m, G->cVR_OffHand, qstr::demon_dland2_wav, t0, G->TRUE_, t1 + t2);
		// vr_rsmash_sounds = vr_rsmash_sounds + 1;
		G->vr_rsmash_sounds = G->vr_rsmash_sounds + 1.0f;
	}
	// float size = rint((18 + 22 * t) * min(3, max(0, cvar_hget(cvarh_vr_ragsmash_decal_size))));
	t0 = 18.0f + (22.0f * t);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragsmash_decal_size);
	size = qbi::rint (t0 * qbi::min_ (3.0f, qbi::max_ (0.0f, F (OFS_RETURN))));
	// float bleeds = size >= 1 && VR_Gore_Bleeds(m);
	t0 = size >= 1.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Gore_Bleeds (m);
	}
	bleeds = t0 && F (OFS_RETURN);
	// vector n = normalize(xInto);
	n = qbi::normalize (xInto);
	// if(n == '0 0 0')
	if (qveq (n, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// n = '0 0 1';
		n = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	// if(bleeds)
	if (bleeds != 0.0f)
	{
		// particle2(xAt + n * 4, n * -7, QVR_GORE_SMASH, min(999, size) + 1000 * rint(t * 10));
		v0 = xAt + (n * 4.0f);
		v1 = n * -7.0f;
		t0 = qbi::min_ (999.0f, size);
		t1 = 1000.0f * qbi::rint (t * 10.0f);
		bi::particle2 (v0, v1, G->QVR_GORE_SMASH_, t0 + t1);
		// vr_rsmash_bloods = vr_rsmash_bloods + 1;
		G->vr_rsmash_bloods = G->vr_rsmash_bloods + 1.0f;
	}
	// vr_rsmash_at = xAt;
	G->vr_rsmash_at = xAt;
	// if(vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug))
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	if (G->vr_rimp_test || F (OFS_RETURN))
	{
		// xAt, n, xSpeed, xExcess, vol, bleeds ? size : 0));
		if (bleeds != 0.0f)
		{
			ternary = size;
		}
		else
		{
			ternary = 0.0f;
		}
		bi::dprint (
		    bi::sprintf (qstr::ragsmash_s_at_v_out_v, E (m)->classname.bits (), xAt, n, xSpeed, xExcess, vol, ternary));
	}
	// };
}

// vr_ragimpact.qc:290
void VR_RagImpact_Hit (Ent m, glm::vec3 xAt, float xSpeed, float xMass, float xRaw, float xHeld, glm::vec3 xInto)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Hit);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	float piece, slot, least, ternary, dmg, dent, t0;
	int by, ternary_77517, ternary_77518, ternary_77519;
	// VR_AG_FallTouch(m, xSpeed, xInto); // (an armed humanoid's body met the level: its impact rule, whatever the damage)
	qc::VR_AG_FallTouch (m, xSpeed, xInto);
	// if(cvar_hget(cvarh_vr_ragimpact))
	t0 = qbi::cvar_hget (G->cvarh_vr_ragimpact) != 0.0f;
	if (QI (t0))
	{
		// VR_WP_Impact(m, xAt, xSpeed); // (a worn backpack torn off by a hard landing: vr_wornpack.qc)
		qc::VR_WP_Impact (m, xAt, xSpeed);
	}
	// if(!cvar_hget(cvarh_vr_ragimpact) || !(m.flags & FL_MONSTER) || m.vr_gib || !isragdoll(m))
	t0 = !qbi::cvar_hget (G->cvarh_vr_ragimpact) || !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	t1 = E (m)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !bi::isragdoll (m);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// entity by = VR_RagImpact_By(m);
	by = qc::VR_RagImpact_By (m).ofs ();
	// if(by == world || (m.health > 0 && (m.vr_knockdown != 1 || !m.takedamage)))
	t0 = by == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = E (m)->health > 0.0f && (E (m)->vr_knockdown != 1.0f || !E (m)->takedamage);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// vr_rsmash_strikes = vr_rsmash_strikes + 1;
	G->vr_rsmash_strikes = G->vr_rsmash_strikes + 1.0f;
	// vr_rsmash_fastest = max(vr_rsmash_fastest, xSpeed);
	G->vr_rsmash_fastest = qbi::max_ (G->vr_rsmash_fastest, xSpeed);
	// float piece = VR_RagImpact_Piece(m, xAt);
	piece = qc::VR_RagImpact_Piece (m, xAt);
	// float slot = piece + 1; // (the torso 0, the head 1, a limb its joint + 1)
	slot = piece + 1.0f;
	// float least = xHeld ? max(0.25, cvar_hget(cvarh_vr_ragimpact_held_speed)) :
	if (xHeld != 0.0f)
	{
		t0 = qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_ragimpact_held_speed));
		ternary = t0;
		// max(0.5, cvar_hget(cvarh_vr_ragimpact_min_speed));
	}
	else
	{
		ternary = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_ragimpact_min_speed));
	}
	least = ternary;
	// float dmg = VR_RagImpact_Scale(VR_RagImpact_Amount(xMass, xSpeed - least) * max(0, cvar_hget(cvarh_vr_ragimpact_mult)),
	t0 = qc::VR_RagImpact_Amount (xMass, xSpeed - least);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragimpact_mult);
	// piece);
	dmg = qc::VR_RagImpact_Scale (t0 * qbi::max_ (0.0f, F (OFS_RETURN)), piece);
	// vr_rimp_last = dmg;
	G->vr_rimp_last = dmg;
	// if(dmg >= 0.5)
	if (dmg >= 0.5f)
	{
		// VR_RagSmash(m, xAt, xSpeed, xSpeed - least, xInto); // (its sound and blood: the body's own cooldown, not the piece's gap)
		qc::VR_RagSmash (m, xAt, xSpeed, xSpeed - least, xInto);
	}
	// if(time < m.vr_rimp_next[slot] || dmg < 0.5)
	t0 = QCPP_LOADF (m, (qc::ArrayGet_vr_rimp_next (slot), I (OFS_RETURN)));
	if ((G->time < t0) || (dmg < 0.5f))
	{
		// return;
		return;
	}
	// m.vr_rimp_next[slot] = time + VR_RIMP_GAP;
	qc::ArrayGet_vr_rimp_next (slot);
	QSETF (m, I (OFS_RETURN), 426235, G->time + G->VR_PARRY_ROCK_);
	// float dent = cvar_hget(cvarh_vr_ragimpact_dent);
	dent = qbi::cvar_hget (G->cvarh_vr_ragimpact_dent);
	// if(dent > 0 && dmg >= dent)
	if ((dent > 0.0f) && (dmg >= dent))
	{
		// vr_rimp_dents = vr_rimp_dents + 1;
		G->vr_rimp_dents = G->vr_rimp_dents + 1.0f;
		// if(vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug))
		if (!(G->vr_rimp_test != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
		}
		if (G->vr_rimp_test || F (OFS_RETURN))
		{
			// piece == 0 ? "head" : (piece > 0 ? "limb" : "torso"), dmg, xInto));
			if (piece == 0.0f)
			{
				ternary_77517 = qstr::head.id ();
			}
			else
			{
				if (piece > 0.0f)
				{
					ternary_77518 = qstr::limb.id ();
				}
				else
				{
					ternary_77518 = qstr::torso.id ();
				}
				ternary_77517 = ternary_77518;
			}
			bi::dprint (
			    bi::sprintf (qstr::ragimpact_s_dented_at_its_s, E (m)->classname.bits (), ternary_77517, dmg, xInto));
		}
		// VR_Wound_Slam(m, xAt, xInto, dmg, xHeld);
		qc::VR_Wound_Slam (m, xAt, xInto, dmg, xHeld);
	}
	// xHeld ? " held" : "", xMass));
	if (xHeld != 0.0f)
	{
		ternary_77519 = qstr::held.id ();
	}
	else
	{
		ternary_77519 = qstr::empty.id ();
	}
	bi::sprintf (qstr::struck_at_1f_m_s_1f, xSpeed, xRaw, ternary_77519, xMass);
	qc::VR_RagImpact_Deal (m, Ent (by), xAt, piece, dmg, -1.0f, game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_ragimpact.qc:346
glm::vec3 VR_RagImpact_StandingAt (Ent m, glm::vec3 xFeet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_StandingAt);
	float k, f, bone, ternary_77518, t0;
	glm::vec3 top, at, from, ternary;
	// vector top = xFeet;
	top = xFeet;
	// top_x = min(m.absmax_x, max(m.absmin_x, top_x));
	top.x = qbi::min_ (E (m)->absmax.x, qbi::max_ (E (m)->absmin.x, top.x));
	// top_y = min(m.absmax_y, max(m.absmin_y, top_y));
	top.y = qbi::min_ (E (m)->absmax.y, qbi::max_ (E (m)->absmin.y, top.y));
	// top_z = m.absmax_z;
	top.z = E (m)->absmax.z;
	// vector at = top;
	at = top;
	// for(float k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// vector from = k == 0 ? top : (top + m.origin) * 0.5;
		if (k == 0.0f)
		{
			ternary = top;
		}
		else
		{
			ternary = (top + E (m)->origin) * 0.5f;
		}
		from = ternary;
		// from_z = m.absmax_z + 8;
		from.z = E (m)->absmax.z + 8.0f;
		// float f = hitmodel_segment(m, from, from - '0 0 1' * (m.size_z * 0.6 + 8), 2, HITCLASS_MELEE);
		f = bi::hitmodel_segment (m,
		                          from,
		                          from - (glm::vec3 (0.0f, 0.0f, 1.0f) * ((E (m)->size.z * 0.600000024f) + 8.0f)),
		                          2.0f,
		                          G->VR_ATT_DAGGER_);
		// if(f >= 0)
		if (f >= 0.0f)
		{
			// at = from - '0 0 1' * (m.size_z * 0.6 + 8) * f;
			at = from - ((glm::vec3 (0.0f, 0.0f, 1.0f) * ((E (m)->size.z * 0.600000024f) + 8.0f)) * f);
			// break;
			break;
		}
		// }
		k = k + 1.0f;
	}
	// vr_rimp_piece = -1;
	G->vr_rimp_piece = -1.0f;
	// if(VR_Decap_Allowed(m) && VR_Decap_OnHead(m, at, '0 0 -1'))
	t0 = qc::VR_Decap_Allowed (m);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_OnHead (m, at, glm::vec3 (0.0f, 0.0f, -1.0f));
	}
	if (t0 && F (OFS_RETURN))
	{
		// vr_rimp_piece = 0;
		G->vr_rimp_piece = 0.0f;
		// return at;
		return at;
	}
	// else if(VR_Limb_Allowed(m))
	t0 = qc::VR_Limb_Allowed (m) != 0.0f;
	if (QI (t0))
	{
		// float bone = VR_Limb_At(m, at);
		bone = qc::VR_Limb_At (m, at);
		// vr_rimp_piece = (bone > 0 && bone < VR_LIMB_JOINTS) ? bone : -1;
		if ((bone > 0.0f) && (bone < 24.0f))
		{
			ternary_77518 = bone;
		}
		else
		{
			ternary_77518 = -1.0f;
		}
		G->vr_rimp_piece = ternary_77518;
	}
	// return at;
	return at;
}

// vr_ragimpact.qc:385
float VR_RagImpact_Underfoot (Ent m, glm::vec3 xFeet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Underfoot);
	float rank, loud, i, row, z, piece, r, ternary, ternary_77517, t0;
	int ternary_77518;
	glm::vec3 off, at, v0;
	// float rank = 1000000;
	rank = 1000000.0f;
	// float loud = vr_rimp_test;
	loud = G->vr_rimp_test;
	// for(float i = 0; i < 9; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 9.0f))
			break;
		// float row = floor(i / 3);
		row = qbi::floor (i / 3.0f);
		// vector off = '1 0 0' * (row - 1) * VR_RIMP_FOOT + '0 1 0' * (i - row * 3 - 1) * VR_RIMP_FOOT;
		v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * (row - 1.0f)) * G->QVR_HS_RIGHT_HIP_HOLSTER_;
		off = v0 + ((glm::vec3 (0.0f, 1.0f, 0.0f) * ((i - (row * 3.0f)) - 1.0f)) * G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// for(float z = -VR_RIMP_FOOT_LOW; z <= VR_RIMP_FOOT_HIGH; z = z + 8)
		z = -6.0f;
		for (;;)
		{
			frame.loop ();
			if (!(z <= G->IID_CELLS_))
				break;
			// vector at = xFeet + off + '0 0 1' * z;
			at = (xFeet + off) + (glm::vec3 (0.0f, 0.0f, 1.0f) * z);
			// if(ragdollbone(m, at, 2) < 0)
			t0 = bi::ragdollbone (m, at, 2.0f) < 0.0f;
			if (QI (t0))
			{
				// continue;
				// float piece = VR_RagImpact_Piece(m, at);
			}
			else
			{
				piece = qc::VR_RagImpact_Piece (m, at);
				// float r = ((piece == 0) ? 0 : ((piece > 0) ? 100 : 200)) + vlen(off) + z * 0.1;
				if (piece == 0.0f)
				{
					ternary = 0.0f;
				}
				else
				{
					if (piece > 0.0f)
					{
						ternary_77517 = 100.0f;
					}
					else
					{
						ternary_77517 = 200.0f;
					}
					ternary = ternary_77517;
				}
				t0 = ternary + qbi::vlen (off);
				r = t0 + (z * 0.100000001f);
				// if(r < rank)
				if (r < rank)
				{
					// rank = r;
					rank = r;
					// vr_rimp_piece = piece;
					G->vr_rimp_piece = piece;
					// vr_rimp_at = at;
					G->vr_rimp_at = at;
				}
				// }
			}
			z = z + 8.0f;
		}
		// }
		i = i + 1.0f;
	}
	// if(loud)
	if (loud != 0.0f)
	{
		// dprint(sprintf("ragimpact crush: %s under your feet at %v: %s\n", m.classname, xFeet, (rank < 1000000) ?
		if (rank < 1000000.0f)
		{
			// sprintf("piece %g at %v", vr_rimp_piece, vr_rimp_at) : "nothing touched"));
			t0 = bi::sprintf (qstr::piece_g_at_v, G->vr_rimp_piece, G->vr_rimp_at).bits ();
			ternary_77518 = QI (t0);
		}
		else
		{
			ternary_77518 = qstr::nothing_touched.id ();
		}
		bi::dprint (bi::sprintf (qstr::ragimpact_crush_s_under_your_feet, E (m)->classname.bits (), xFeet, ternary_77518));
	}
	// return rank;
	return rank;
}

// vr_ragimpact.qc:423
float VR_RagImpact_Stomp (Ent m, Ent p, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Stomp);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float need, heavy, mass, loud, bounce, t0;
	glm::vec3 dir;
	// if(!cvar_hget(cvarh_vr_ragimpact_stomp) || !cvar_hget(cvarh_vr_knockdown) || m.health <= 0 || m.vr_knockdown ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_knockdown);
	}
	t0 = (t0 || t1) || E (m)->health <= 0.0f;
	t1 = E (m)->vr_knockdown;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// isragdoll(m) || !m.vr_kd_chance_h || (m.flags & (FL_FLY | FL_SWIM)) || !(m.flags & FL_MONSTER) || !canragdoll(m) ||
		bi::isragdoll (m);
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		t1 = !E (m)->vr_kd_chance_h;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (m)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !bi::canragdoll (m);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (VR_IsDummy(m) && cvar_hget(cvarh_vr_dummy_anchored)))
		t1 = qc::VR_IsDummy (m);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	if (t0 || t1)
	{
		// if(vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug))
		if (!(G->vr_rimp_test != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
		}
		if (G->vr_rimp_test || F (OFS_RETURN))
		{
			// m.classname, m.vr_knockdown, isragdoll(m), canragdoll(m)));
			t0 = bi::isragdoll (m);
			bi::canragdoll (m);
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_cannot_be_knocked,
			                         E (m)->classname.bits (),
			                         E (m)->vr_knockdown,
			                         t0,
			                         F (OFS_RETURN)));
		}
		// return FALSE;
		return 0.0f;
	}
	// float need = cvar_hget(cvarh_vr_ragimpact_stomp_speed);
	need = qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_speed);
	// float heavy = cvar_hget(cvarh_vr_ragimpact_stomp_heavy);
	heavy = qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_heavy);
	// float mass = VR_Grapple_MonsterMass(m);
	mass = qc::VR_Grapple_MonsterMass (m);
	// if(heavy > 0 && mass > heavy)
	t1 = mass > heavy;
	if ((heavy > 0.0f) && t1)
	{
		// need = need * pow(mass / heavy, 1 / 3); // (a cube root: a shambler about a storey higher than a grunt)
		need = need * bi::pow (mass / heavy, 0.333333343f);
	}
	// float loud = vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug);
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	loud = G->vr_rimp_test || F (OFS_RETURN);
	// if(xSpeed < need)
	if (xSpeed < need)
	{
		// if(loud)
		if (loud != 0.0f)
		{
			// xSpeed, need));
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_0f_kg_stands, E (m)->classname.bits (), mass, xSpeed, need));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_KD_SureRoll(m)) // (a tough monster group's: by its Knockdown Chance)
	t0 = qc::VR_KD_SureRoll (m);
	if (!QI (t0))
	{
		// if(loud)
		if (loud != 0.0f)
		{
			// dprint(sprintf("ragimpact stomp: %s stands: its group's Knockdown Chance %.2f\n", m.classname, VR_KD_Scale(m)));
			F (OFS_RETURN) = qc::VR_KD_Scale (m);
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_stands_its_group, E (m)->classname.bits (), F (OFS_RETURN)));
		}
		// return FALSE;
		return 0.0f;
	}
	// vector dir = p.velocity;
	dir = E (p)->velocity;
	// dir_z = 0;
	dir.z = 0.0f;
	// if(vlen(dir) < 50)
	t0 = qbi::vlen (dir) < 50.0f;
	if (QI (t0))
	{
		// dir = m.origin - p.origin;
		dir = E (m)->origin - E (p)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
	}
	// if(vlen(dir) < 1)
	t0 = qbi::vlen (dir) < 1.0f;
	if (QI (t0))
	{
		// makevectors(m.angles);
		bi::makevectors (E (m)->angles);
		// dir = '0 0 0' - v_forward; // (straight down on it: over backwards)
		dir = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward;
	}
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// if(!VR_Knockdown_MakeRoom(m) || !VR_Knockdown_Start(m))
	t0 = !qc::VR_Knockdown_MakeRoom (m);
	if (!QI (t0))
	{
		t1 = !qc::VR_Knockdown_Start (m);
	}
	if (t0 || t1)
	{
		// if(loud)
		if (loud != 0.0f)
		{
			// dprint(sprintf("ragimpact stomp: %s: no ragdoll (no room)\n", m.classname));
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_no_ragdoll_no, E (m)->classname.bits ()));
		}
		// return FALSE;
		return 0.0f;
	}
	// ragdollshovetopple(m, dir, 1, FALSE, 24);
	bi::ragdollshovetopple (m, dir, 1.0f, G->cVR_OffHand, 24.0f);
	// float bounce = max(0, cvar_hget(cvarh_vr_ragimpact_stomp_bounce));
	bounce = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_bounce));
	// if(bounce > 0)
	if (bounce > 0.0f)
	{
		// p.velocity_z = max(p.velocity_z, bounce);
		F (OFS_RETURN) = qbi::max_ (E (p)->velocity.z, bounce);
		QSETF (p, fld::velocity_z, 426628, F (OFS_RETURN));
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
		p.set (&qfields::flags, t0);
	}
	// if(loud)
	if (loud != 0.0f)
	{
		// "at %.0f u/s\n", m.classname, mass, m.health, xSpeed, need, p.velocity_z));
		bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_0f_kg_knocked,
		                         E (m)->classname.bits (),
		                         mass,
		                         E (m)->health,
		                         xSpeed,
		                         need,
		                         E (p)->velocity.z));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ragimpact.qc:507
void VR_RagImpact_CrushPush (Ent m, Ent p, glm::vec3 xAt, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_CrushPush);
	float v, mass, flung, b, d, f, t0;
	glm::vec3 mid, out, at, away, v0;
	// float v = min(VR_RIMP_PUSH_MOST, xSpeed * max(0, cvar_hget(cvarh_vr_ragimpact_crush_push)));
	t0 = xSpeed * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_push));
	v = qbi::min_ (G->VR_BUZZ_FLING_, t0);
	// if(v < 1 || !isragdoll(m))
	if (v < 1.0f || !bi::isragdoll (m))
	{
		// return;
		return;
	}
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	// vector out = xAt - mid;
	out = xAt - mid;
	// out_z = 0;
	out.z = 0.0f;
	// if(vlen(out) < 4)
	t0 = qbi::vlen (out) < 4.0f;
	if (QI (t0))
	{
		// out = p.velocity;
		out = E (p)->velocity;
		// out_z = 0;
		out.z = 0.0f;
	}
	// if(vlen(out) < 1)
	t0 = qbi::vlen (out) < 1.0f;
	if (QI (t0))
	{
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// out = v_forward;
		out = G->v_forward;
		// out_z = 0;
		out.z = 0.0f;
	}
	// out = normalize(out);
	out = qbi::normalize (out);
	// float mass = max(1, cvar_hget(cvarh_vr_ragimpact_crush_mass));
	mass = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_mass));
	// physicspush(m, xAt, normalize(out - '0 0 0.5') * v, mass);
	v0 = qbi::normalize (out - glm::vec3 (0.0f, 0.0f, 0.5f)) * v;
	bi::physicspush (m, xAt, v0, mass);
	// float flung = 0;
	flung = 0.0f;
	// for(float b = 0; b < VR_LIMB_JOINTS; b++)
	b = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b < 24.0f))
			break;
		// vector at = ragdollpoint(m, b, '0 0 0', 1);
		at = bi::ragdollpoint (m, b, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		// vector away = at - xAt;
		away = at - xAt;
		// away_z = 0;
		away.z = 0.0f;
		// float d = vlen(away);
		d = qbi::vlen (away);
		// if(at == '0 0 0' || d < VR_RIMP_PUSH_NEAR || d > VR_RIMP_PUSH_FAR)
		t0 = qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)) || (d < G->QVR_HS_RIGHT_HIP_HOLSTER_);
		if (t0 || (d > G->AR_NAV_NEAR_))
		{
			// continue;
			// float f = 1 - (d - VR_RIMP_PUSH_NEAR) / (VR_RIMP_PUSH_FAR - VR_RIMP_PUSH_NEAR);
		}
		else
		{
			f = 1.0f - ((d - G->QVR_HS_RIGHT_HIP_HOLSTER_) / 50.0f);
			// physicspush(m, at, normalize(normalize(away) * 0.6 + '0 0 1') * v * VR_RIMP_PUSH_BODY * f, mass);
			v0 = qbi::normalize (away) * 0.600000024f;
			v0 = qbi::normalize (v0 + glm::vec3 (0.0f, 0.0f, 1.0f)) * v;
			bi::physicspush (m, at, (v0 * G->VR_MELEE_POMMEL_SWORD_) * f, mass);
			// flung = flung + 1;
			flung = flung + 1.0f;
			// }
		}
		b = b + 1.0f;
	}
	// if(vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug))
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	if (G->vr_rimp_test || F (OFS_RETURN))
	{
		// "up to %.0f u/s\n", m.classname, xAt, v, flung, v * VR_RIMP_PUSH_BODY));
		bi::dprint (
		    bi::sprintf (qstr::ragimpact_crush_push_s_s_part, E (m)->classname.bits (), xAt, v, flung, v * G->VR_MELEE_POMMEL_SWORD_));
	}
	// };
}

// vr_ragimpact.qc:556
void VR_RagImpact_CrushSound (Ent m, float xPopped, float xSpeed, float xDamage, float xShare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_CrushSound);
	float vol, least, t, t0, t1;
	int ternary;
	// if(xPopped)
	if (xPopped != 0.0f)
	{
		// vol = min(1, max(0.7, max(xDamage / 40, xShare)));
		F (OFS_RETURN) = qbi::max_ (xDamage / 40.0f, xShare);
		vol = qbi::min_ (1.0f, qbi::max_ (0.699999988f, F (OFS_RETURN)));
		// sound(m, CHAN_AUTO, "player/udeath.wav", vol, ATTN_NORM);
		qc::sound (m, G->cVR_OffHand, qstr::player_udeath_wav, vol, G->TRUE_);
		// else
		// float least = cvar_hget(cvarh_vr_ragimpact_crush_speed);
	}
	else
	{
		least = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_speed);
		// float t = min(1, max(0, (xSpeed - least) / max(1, cvar_hget(cvarh_vr_ragimpact_crush_pop) - least)));
		t0 = xSpeed - least;
		t1 = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_pop) - least;
		t0 = t0 / qbi::max_ (1.0f, t1);
		t = qbi::min_ (1.0f, qbi::max_ (0.0f, t0));
		// vol = 0.45 + 0.4 * t;
		vol = 0.449999988f + (0.400000006f * t);
		// VR_SoundVaried(m, CHAN_AUTO, "fisthit.wav", vol, ATTN_NORM);
		qc::VR_SoundVaried (m, G->cVR_OffHand, qstr::fisthit_wav, vol, G->TRUE_);
		// sound(m, CHAN_AUTO, "demon/dland2.wav", vol * 0.6, ATTN_NORM);
		qc::sound (m, G->cVR_OffHand, qstr::demon_dland2_wav, vol * 0.600000024f, G->TRUE_);
		// if(vr_rimp_test || cvar_hget(cvarh_vr_knockdown_debug))
	}
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	if (G->vr_rimp_test || F (OFS_RETURN))
	{
		// dprint(sprintf("ragimpact crush sound: %s, volume %.2f\n", xPopped ? "gib (something popped)" : "thud (nothing popped)",
		if (xPopped != 0.0f)
		{
			ternary = qstr::gib_something_popped.id ();
		}
		else
		{
			ternary = qstr::thud_nothing_popped.id ();
			// vol));
		}
		bi::dprint (bi::sprintf (qstr::ragimpact_crush_sound_s_volume_2f, ternary, vol));
	}
	// };
}

// vr_ragimpact.qc:585
float VR_RagImpact_Crush (Ent p, float xSpeed, float xOnGround)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Crush);
	float t3 = F (86414); // (read before written on a path: the VM's slot)
	float k, least, crush, stomp, standingCrush, standing, bestDist, bestPiece, rank, m2u, speed, upright, bigKg, big,
	    dmg, share, most, ternary, per, pop, t, ternary_77534, ternary_77535, hit, came, t0, t1;
	int best, m, ternary_77538, ternary_77539, ternary_77540;
	glm::vec3 feet, bestAt, sat;
	// float k = max(0, cvar_hget(cvarh_vr_ragimpact_crush));
	k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush));
	// float least = cvar_hget(cvarh_vr_ragimpact_crush_speed);
	least = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_speed);
	// float crush = k > 0 && xSpeed >= least;
	crush = (k > 0.0f) && (xSpeed >= least);
	// float stomp = cvar_hget(cvarh_vr_ragimpact_stomp) && xSpeed >= cvar_hget(cvarh_vr_ragimpact_stomp_speed);
	t0 = qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = xSpeed >= qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_speed);
	}
	stomp = t0 && t1;
	// if(!crush && !stomp)
	t1 = !stomp;
	if ((!crush) && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector feet = p.origin + '0 0 1' * p.mins_z;
	feet = E (p)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (p)->mins.z);
	// float standingCrush = cvar_hget(cvarh_vr_ragimpact_crush_standing);
	standingCrush = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_standing);
	// float standing = standingCrush || stomp;
	standing = standingCrush || stomp;
	// entity best = world;
	best = G->world.ofs ();
	// vector bestAt = '0 0 0';
	bestAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float bestDist = 1000000;
	bestDist = 1000000.0f;
	// float bestPiece = -1;
	bestPiece = -1.0f;
	// for(entity m = findradius(feet, 128); m != world; m = m.chain)
	RadiusList inRange (feet, 128.0f);
	m = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!(m != G->world.ofs ()))
			break;
		// if(!(m.flags & FL_MONSTER) || !m.takedamage || m.vr_gib || m == p || (m.health <= 0 && !isragdoll(m)))
		t0 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		if (!QI (t0))
		{
			t1 = !E (m)->takedamage;
		}
		t0 = t0 || t1;
		t0 = t0 || E (m)->vr_gib;
		t1 = m == p.ofs ();
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (m)->health <= 0.0f;
			if (QI (t1))
			{
				t3 = !bi::isragdoll (Ent (m));
			}
			t1 = t1 && t3;
		}
		if (t0 || t1)
		{
			// continue; // (a corpse: as a ragdoll only, its head and limbs worn as a weapon's hits wear them)
			// if(!isragdoll(m))
		}
		else
		{
			t0 = bi::isragdoll (Ent (m));
			if (!QI (t0))
			{
				// if(!standing || feet_z < m.absmax_z - 8 || feet_z > m.absmax_z + 16 || p.absmax_x <= m.absmin_x ||
				t0 = !standing;
				if (!QI (t0))
				{
					t1 = feet.z < (E (m)->absmax.z - 8.0f);
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t1 = feet.z > (E (m)->absmax.z + 16.0f);
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t3 = E (m)->absmin.x;
					t1 = E (p)->absmax.x <= t3;
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					// p.absmin_x >= m.absmax_x || p.absmax_y <= m.absmin_y || p.absmin_y >= m.absmax_y)
					t3 = E (m)->absmax.x;
					t1 = E (p)->absmin.x >= t3;
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t3 = E (m)->absmin.y;
					t1 = E (p)->absmax.y <= t3;
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t3 = E (m)->absmax.y;
					t1 = E (p)->absmin.y >= t3;
				}
				if (t0 || t1)
				{
					// continue;
					// vector sat = VR_RagImpact_StandingAt(m, feet);
				}
				else
				{
					sat = qc::VR_RagImpact_StandingAt (Ent (m), feet);
					// if(vlen(sat - feet) < bestDist)
					t0 = qbi::vlen (sat - feet) < bestDist;
					if (QI (t0))
					{
						// bestDist = vlen(sat - feet);
						bestDist = qbi::vlen (sat - feet);
						// best = m;
						best = m;
						// bestAt = sat;
						bestAt = sat;
						// bestPiece = vr_rimp_piece;
						bestPiece = G->vr_rimp_piece;
					}
					// continue;
					// if(!crush)
				}
			}
			else if (!QI (crush))
			{
				// continue; // (a ragdoll is only crushed)
				// float rank = VR_RagImpact_Underfoot(m, feet);
			}
			else
			{
				rank = qc::VR_RagImpact_Underfoot (Ent (m), feet);
				// if(rank < bestDist)
				if (rank < bestDist)
				{
					// bestDist = rank;
					bestDist = rank;
					// best = m;
					best = m;
					// bestAt = vr_rimp_at;
					bestAt = G->vr_rimp_at;
					// bestPiece = vr_rimp_piece;
					bestPiece = G->vr_rimp_piece;
				}
				// }
			}
		}
		m = inRange.next ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// if(vr_rimp_test && xOnGround)
		if (G->vr_rimp_test && xOnGround)
		{
			// dprint(sprintf("ragimpact: landed at %.0f u/s: no monster under your feet\n", xSpeed));
			bi::dprint (bi::sprintf (qstr::ragimpact_landed_at_0f_u_s, xSpeed));
		}
		// return FALSE;
		return 0.0f;
	}
	// float m2u = max(1, VRMetersToUnits());
	m2u = qbi::max_ (1.0f, qc::VRMetersToUnits ());
	// float speed = xSpeed / m2u;
	speed = xSpeed / m2u;
	// float upright = !isragdoll(best);
	upright = !bi::isragdoll (Ent (best));
	// float bigKg = cvar_hget(cvarh_vr_ragimpact_crush_big);
	bigKg = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_big);
	// float big = bigKg > 0 && VR_Grapple_MonsterMass(best) > bigKg;
	t0 = bigKg > 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_Grapple_MonsterMass (Ent (best)) > bigKg;
	}
	big = t0 && t1;
	// if(big)
	if (big != 0.0f)
	{
		// bestPiece = -1;
		bestPiece = -1.0f;
	}
	// float dmg = 0;
	dmg = 0.0f;
	// float share = 0;
	share = 0.0f;
	// if(crush && (!upright || standingCrush))
	t0 = crush != 0.0f;
	if (QI (t0))
	{
		t0 = (!upright) || standingCrush;
	}
	if (crush && t0)
	{
		// dmg = VR_RagImpact_Scale(VR_RagImpact_Amount(cvar_hget(cvarh_vr_ragimpact_crush_mass), speed - least / m2u) * k,
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_mass);
		// bestPiece);
		dmg = qc::VR_RagImpact_Scale (qc::VR_RagImpact_Amount (F (OFS_RETURN), speed - (least / m2u)) * k, bestPiece);
		// float most = cvar_hget(cvarh_vr_ragimpact_crush_big_max);
		most = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_big_max);
		// if(big && most > 0 && best.health > 0)
		t0 = big && (most > 0.0f);
		if (QI (t0))
		{
			t1 = E (best)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// dmg = min(dmg, max(1, (best.max_health > 0 ? best.max_health : best.health) * most));
			if (E (best)->max_health > 0.0f)
			{
				ternary = E (best)->max_health;
			}
			else
			{
				ternary = E (best)->health;
			}
			dmg = qbi::min_ (dmg, qbi::max_ (1.0f, ternary * most));
		}
		// float per = max(0, cvar_hget(cvarh_vr_ragimpact_crush_wear));
		per = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_wear));
		// float pop = cvar_hget(cvarh_vr_ragimpact_crush_pop);
		pop = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_pop);
		// if(bestPiece >= 0 && per > 0)
		if ((bestPiece >= 0.0f) && (per > 0.0f))
		{
			// float t = pop > least ? min(1, max(0, (xSpeed - least) / (pop - least))) : 1;
			if (pop > least)
			{
				t0 = qbi::min_ (1.0f, qbi::max_ (0.0f, (xSpeed - least) / (pop - least)));
				ternary_77534 = t0;
			}
			else
			{
				ternary_77534 = 1.0f;
			}
			t = ternary_77534;
			// share = xSpeed >= pop ? 1 : min(1, per + (1 - per) * t * t);
			if (xSpeed >= pop)
			{
				ternary_77535 = 1.0f;
			}
			else
			{
				ternary_77535 = qbi::min_ (1.0f, per + (((1.0f - per) * t) * t));
			}
			share = ternary_77535;
		}
		// float hit = FALSE;
	}
	hit = 0.0f;
	// if(dmg >= 0.5 || share > 0)
	t1 = share > 0.0f;
	if ((dmg >= 0.5f) || t1)
	{
		// if(!upright)
		if (!QI (upright))
		{
			// VR_RagImpact_CrushPush(best, p, bestAt, xSpeed);
			qc::VR_RagImpact_CrushPush (Ent (best), p, bestAt, xSpeed);
		}
		// float came = vr_decap_count + vr_limb_pops + vr_limb_cuts; // (what comes off: a pop's gib sound)
		came = (G->vr_decap_count + G->vr_limb_pops) + G->vr_limb_cuts;
		// "wearing %.2f", upright ? "standing" : (best.health > 0 ? "a ragdoll" : "a corpse"), big ? ", big" : "", speed,
		if (upright != 0.0f)
		{
			ternary_77538 = qstr::standing.id ();
		}
		else
		{
			if (E (best)->health > 0.0f)
			{
				ternary_77539 = qstr::a_ragdoll.id ();
			}
			else
			{
				ternary_77539 = qstr::a_corpse.id ();
			}
			ternary_77538 = ternary_77539;
		}
		if (big != 0.0f)
		{
			ternary_77540 = qstr::big.id ();
		}
		else
		{
			ternary_77540 = qstr::empty.id ();
			// share));
		}
		bi::sprintf (qstr::crushed_s_s_you_landing_at, ternary_77538, ternary_77540, speed, share);
		qc::VR_RagImpact_Deal (Ent (best), p, bestAt, bestPiece, dmg, share, game::Str (QI (F (OFS_RETURN))));
		// VR_RagImpact_CrushSound(best, best.vr_gib || vr_decap_count + vr_limb_pops + vr_limb_cuts > came, xSpeed, dmg,
		t0 = E (best)->vr_gib;
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = ((G->vr_decap_count + G->vr_limb_pops) + G->vr_limb_cuts) > came;
		}
		// share);
		qc::VR_RagImpact_CrushSound (Ent (best), float (t0 || t1), xSpeed, dmg, share);
		// hit = TRUE;
		hit = G->TRUE_;
	}
	// if(upright && stomp && best.health > 0 && VR_RagImpact_Stomp(best, p, xSpeed))
	if (((upright && stomp) && E (best)->health > 0.0f) && qc::VR_RagImpact_Stomp (Ent (best), p, xSpeed))
	{
		// hit = TRUE;
		hit = G->TRUE_;
	}
	// return hit;
	return hit;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_rimp_next ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rimp_next (F (OFS_PARM0));
}
void VR_Manhandle_Shaken ()
{
	float* const qg = qcvm->globals;
	qc::VR_Manhandle_Shaken (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FoeGrab_Manhandle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_Manhandle (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FoeGrab_RagGrab ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_RagGrab (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RagImpact_By ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RagImpact_By (Ent (I (OFS_PARM0))).ofs ();
}
void VR_RagImpact_Piece ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagImpact_Piece (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_RagImpact_Amount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagImpact_Amount (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_RagImpact_Scale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagImpact_Scale (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_RagImpact_Deal ()
{
	float* const qg = qcvm->globals;
	qc::VR_RagImpact_Deal (Ent (I (OFS_PARM0)),
	                       Ent (I (OFS_PARM1)),
	                       QV (OFS_PARM2),
	                       F (OFS_PARM3),
	                       F (OFS_PARM4),
	                       F (OFS_PARM5),
	                       game::Str (I (OFS_PARM6)));
	QCPP_DONEG ();
}
void VR_RagSmash ()
{
	float* const qg = qcvm->globals;
	qc::VR_RagSmash (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_RagImpact_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_RagImpact_Hit (Ent (I (OFS_PARM0)),
	                      QV (OFS_PARM1),
	                      F (OFS_PARM2),
	                      F (OFS_PARM3),
	                      F (OFS_PARM4),
	                      F (OFS_PARM5),
	                      QV (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_RagImpact_StandingAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RagImpact_StandingAt (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_RagImpact_Underfoot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagImpact_Underfoot (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_RagImpact_Stomp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagImpact_Stomp (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_RagImpact_CrushPush ()
{
	float* const qg = qcvm->globals;
	qc::VR_RagImpact_CrushPush (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_RagImpact_CrushSound ()
{
	float* const qg = qcvm->globals;
	qc::VR_RagImpact_CrushSound (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_RagImpact_Crush ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagImpact_Crush (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct
