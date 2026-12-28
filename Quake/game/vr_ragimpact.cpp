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
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_z = 18;
} // namespace fld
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


// vr_ragimpact.qc:46
void VR_Manhandle_Shaken (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Manhandle_Shaken);
	e.set (&qfields::vr_kd_shaken, G->time);
}

// vr_ragimpact.qc:55
float VR_FoeGrab_Manhandle (Ent m, float xHand, float xHold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_Manhandle);
	// if(m.health <= 0 || m.vr_knockdown || !m.vr_kd_chance_h || (m.flags & (FL_FLY | FL_SWIM)) || !(m.flags & FL_MONSTER) ||
	float t0 = (E (m)->health <= 0.0f) || E (m)->vr_knockdown || !E (m)->vr_kd_chance_h ||
	           (float)((int)E (m)->flags & (int)3.0f) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_IsDummy (m);
	}
	if (t0 || F (OFS_RETURN) || !bi::canragdoll (m))
	{
		return 0.0f;
	}
	float full = E (m)->max_health > 0.0f ? E (m)->max_health : E (m)->health;
	float window = qbi::cvar_hget (G->cvarh_vr_foegrab_manhandle_stagger);
	float weak = qbi::cvar_hget (G->cvarh_vr_foegrab_manhandle_health);
	float why = 0.0f;
	if (((window > 0.0f) && (E (m)->vr_kd_shaken > 0.0f)) && (G->time - E (m)->vr_kd_shaken) <= window)
	{
		why = 1.0f;
	}
	else
	{
		if (weak > 0.0f && E (m)->health <= (full * weak))
		{
			why = 2.0f;
		}
	}
	if (!why || !qc::VR_Knockdown_MakeRoom (m))
	{
		return 0.0f;
	}
	glm::vec3 was = E (m)->velocity;
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (qc::VR_Knockdown_Start (m)))
	{
		m.set (&qfields::velocity, was);
		return 0.0f;
	}
	t0 = xHold * qc::VR_KD_DownScale (m);
	m.set (&qfields::vr_kd_until, qbi::max_ (E (m)->vr_kd_until, G->time + t0));
	bi::haptic (xHand, 0.0f, 0.119999997f, 50.0f, 0.699999988f);
	if (qbi::cvar_hget (G->cvarh_vr_knockdown_debug) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::manhandle_s_health_g_of_g,
		                         E (m)->classname.bits (),
		                         E (m)->health,
		                         full,
		                         E (m)->vr_kd_shaken > 0.0f ? G->time - E (m)->vr_kd_shaken : -1.0f,
		                         why == 1.0f ? qstr::staggered.id () : qstr::weak.id ()));
	}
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
	    ((int)E (m)->flags & 3) != 0 || ((int)E (m)->flags & (int)qk::FL_MONSTER) == 0 || qc::VR_IsDummy (m) != 0.0f ||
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
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		t0 = qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand) == m;
		if (!QI (t0))
		{
			t1 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand) == m;
		}
		if (t0 || t1)
		{
			return Ent (p);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	t0 = E (m)->vr_rag_letgo != G->world;
	if (QI (t0))
	{
		t1 = G->time - E (m)->vr_rag_letgo_time;
		t1 = t1 <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_time));
	}
	if (t0 && t1)
	{
		return E (m)->vr_rag_letgo;
	}
	return G->world;
}

// vr_ragimpact.qc:114
float VR_RagImpact_Piece (Ent m, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Piece);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float t0;
	if (E (m)->health <= 0.0f)
	{
		float p = qc::VR_Limb_WearPiece (m, xAt);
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
			return -1.0f;
		}
		return p;
	}
	t0 = qc::VR_Decap_Allowed (m);
	return qc::VR_Limb_PieceAt (m, xAt, t0, qc::VR_Limb_Allowed (m));
}

// vr_ragimpact.qc:131
float VR_RagImpact_Amount (float xMass, float xExcess)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Amount);
	if (xExcess <= 0.0f)
	{
		return 0.0f;
	}
	float dmg = (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_damage)) * qbi::max_ (0.0f, xMass)) * xExcess;
	float curve = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragimpact_curve));
	if (curve != 1.0f)
	{
		dmg = dmg * bi::pow (xExcess / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragimpact_curve_ref)),
		                     curve - 1.0f);
	}
	return dmg;
}

// vr_ragimpact.qc:148
float VR_RagImpact_Scale (float xDamage, float xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Scale);
	if (xPiece == 0.0f)
	{
		xDamage = xDamage * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_head));
	}
	else if (xPiece > 0.0f)
	{
		xDamage = xDamage * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_limb));
	}
	float most = qbi::cvar_hget (G->cvarh_vr_ragimpact_max);
	if (most > 0.0f)
	{
		return qbi::min_ (most, xDamage);
	}
	return xDamage;
}

// vr_ragimpact.qc:165
void VR_RagImpact_Deal (Ent m, Ent xBy, glm::vec3 xAt, float xPiece, float xDamage, float xShare, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Deal);
	float t0, t1;
	int ternary, ternary_77517;
	qc::VR_Corpse_Parts (m);
	F (OFS_RETURN) = qc::VR_Corpse_Health ();
	float hp = qbi::max_ (1.0f, F (OFS_RETURN) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_piece_hp)));
	glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	// (a pop's burst: its blood and bits go out from the body)
	glm::vec3 vel = qbi::normalize (xAt - mid) * 200.0f;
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
	int piece = ternary;
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	float loud = G->vr_rimp_test || F (OFS_RETURN);
	// (its own health's loss)
	float wear = xShare >= 0.0f ? xShare * hp : xDamage * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_wear));
	if (E (m)->health <= 0.0f)
	{
		if (xPiece < 0.0f)
		{
			return;
		}
		G->vr_rimp_dealt = G->vr_rimp_dealt + 1.0f;
		G->vr_rimp_total = G->vr_rimp_total + xDamage;
		if (loud != 0.0f)
		{
			t0 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, xPiece));
			bi::dprint (bi::sprintf (qstr::ragimpact_s_corpse_s_s_1f,
			                         E (m)->classname.bits (),
			                         xWhat,
			                         E (xBy)->classname.bits (),
			                         xDamage,
			                         piece,
			                         t0 + wear,
			                         hp));
		}
		if (wear > 0.0f)
		{
			qc::VR_Limb_WearInto (m, xBy, xPiece, wear, vel, qk::QVR_DECAP_BLUNT, hp, qstr::impact);
		}
		return;
	}
	G->vr_rimp_dealt = G->vr_rimp_dealt + 1.0f;
	G->vr_rimp_total = G->vr_rimp_total + xDamage;
	float worn = 0.0f;
	if (xPiece >= 0.0f)
	{
		int t91 = game::at (G->vr_limb_corpse_dmg, xPiece);
		t0 = QF (t91);
		t1 = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, xPiece));
		QSETF (m, QI (t0), 425905, t1 + wear);
		worn = QCPP_LOADF (m, game::at (G->vr_limb_corpse_dmg, xPiece));
	}
	float dmg = xDamage;
	int pops = qstr::empty.id ();
	if ((xPiece == 0.0f) && (worn >= hp))
	{
		if (qc::VR_Decap_Arm (m, xBy, xAt, vel, qk::QVR_DECAP_BLUNT) != 0.0f)
		{
			// (sure: past its health, whatever the pop chances)
			G->vr_decap_chance = 1000.0f;
			G->vr_decap_why = qstr::its_head_worn_through_by_impacts;
			pops = qstr::its_head_pops.id ();
		}
		dmg = qbi::max_ (dmg, E (m)->health + 1.0f);
	}
	else
	{
		t1 = worn >= hp;
		if ((((xPiece > 0.0f) && t1) && dmg >= E (m)->health) &&
		    qc::VR_Limb_Arm (m, xBy, xAt, vel, qk::QVR_DECAP_BLUNT, xPiece))
		{
			G->vr_decap_chance = 1000.0f;
			G->vr_decap_why = qstr::a_limb_worn_through_by_impacts;
			pops = qstr::the_limb_pops.id ();
		}
	}
	if (loud != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::ragimpact_s_health_g_s_1f, E (m)->classname.bits (), E (m)->health, xWhat, dmg));
		bi::dprint (bi::sprintf (qstr::to_its_s_worn_1f_of, piece, worn, hp, pops));
	}
	// (no kind: the ragdoll's own strike)
	qc::VR_Hit_BeginAs (qk::QVR_HITKIND_NONE, 0.0f);
	qc::T_Damage (m, G->world, xBy, dmg);
	qc::VR_Hit_End ();
}

// vr_ragimpact.qc:248
void VR_RagSmash (Ent m, glm::vec3 xAt, float xSpeed, float xExcess, glm::vec3 xInto)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagSmash);
	if (!qbi::cvar_hget (G->cvarh_vr_ragsmash) || (G->time < E (m)->vr_rsmash_next) ||
	    (xSpeed < qbi::cvar_hget (G->cvarh_vr_ragsmash_min_speed)))
	{
		return;
	}
	m.set (&qfields::vr_rsmash_next, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragsmash_cooldown)));
	float t = qbi::min_ (1.0f,
	                     qbi::max_ (0.0f,
	                                xExcess / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragsmash_full_speed))));
	float vol = qbi::min_ (4.0f, (0.25f + (0.75f * t)) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragsmash_volume)));
	G->vr_rsmash_vol = vol;
	G->vr_rsmash_t = t;
	if (vol > 0.0f)
	{
		qc::sound_pitch (m,
		                 qk::CHAN_AUTO,
		                 qstr::zombie_z_hit_wav,
		                 vol,
		                 qk::ATTN_NORM,
		                 (110.0f - (22.0f * t)) + (qc::crandom () * 4.0f));
		qc::sound_pitch (m,
		                 qk::CHAN_AUTO,
		                 qstr::demon_dland2_wav,
		                 vol * 0.600000024f,
		                 qk::ATTN_NORM,
		                 (104.0f - (14.0f * t)) + (qc::crandom () * 3.0f));
		G->vr_rsmash_sounds = G->vr_rsmash_sounds + 1.0f;
	}
	float t0 = 18.0f + (22.0f * t);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragsmash_decal_size);
	float size = qbi::rint (t0 * qbi::min_ (3.0f, qbi::max_ (0.0f, F (OFS_RETURN))));
	t0 = size >= 1.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Gore_Bleeds (m);
	}
	float bleeds = t0 && F (OFS_RETURN);
	glm::vec3 n = qbi::normalize (xInto);
	if (qveq (n, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		n = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	if (bleeds != 0.0f)
	{
		bi::particle2 (xAt + (n * 4.0f),
		               n * -7.0f,
		               qk::QVR_GORE_SMASH,
		               qbi::min_ (999.0f, size) + (1000.0f * qbi::rint (t * 10.0f)));
		G->vr_rsmash_bloods = G->vr_rsmash_bloods + 1.0f;
	}
	G->vr_rsmash_at = xAt;
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	if (G->vr_rimp_test || F (OFS_RETURN))
	{
		bi::dprint (bi::sprintf (qstr::ragsmash_s_at_v_out_v,
		                         E (m)->classname.bits (),
		                         xAt,
		                         n,
		                         xSpeed,
		                         xExcess,
		                         vol,
		                         bleeds != 0.0f ? size : 0.0f));
	}
}

// vr_ragimpact.qc:290
void VR_RagImpact_Hit (Ent m, glm::vec3 xAt, float xSpeed, float xMass, float xRaw, float xHeld, glm::vec3 xInto)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Hit);
	// (an armed humanoid's body met the level: its impact rule, whatever the damage)
	qc::VR_AG_FallTouch (m, xSpeed, xInto);
	if (qbi::cvar_hget (G->cvarh_vr_ragimpact) != 0.0f)
	{
		// (a worn backpack torn off by a hard landing: vr_wornpack.qc)
		qc::VR_WP_Impact (m, xAt, xSpeed);
	}
	float t0 = !qbi::cvar_hget (G->cvarh_vr_ragimpact) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
	float t1 = E (m)->vr_gib;
	if (t0 || t1 || !bi::isragdoll (m))
	{
		return;
	}
	int by = qc::VR_RagImpact_By (m).ofs ();
	if ((by == G->world.ofs ()) || (E (m)->health > 0.0f && (E (m)->vr_knockdown != 1.0f || !E (m)->takedamage)))
	{
		return;
	}
	G->vr_rsmash_strikes = G->vr_rsmash_strikes + 1.0f;
	G->vr_rsmash_fastest = qbi::max_ (G->vr_rsmash_fastest, xSpeed);
	float piece = qc::VR_RagImpact_Piece (m, xAt);
	// (the torso 0, the head 1, a limb its joint + 1)
	float slot = piece + 1.0f;
	float least = xHeld != 0.0f ? qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_ragimpact_held_speed))
	                            : qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_ragimpact_min_speed));
	t0 = qc::VR_RagImpact_Amount (xMass, xSpeed - least);
	float dmg = qc::VR_RagImpact_Scale (t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_mult)), piece);
	G->vr_rimp_last = dmg;
	if (dmg >= 0.5f)
	{
		// (its sound and blood: the body's own cooldown, not the piece's gap)
		qc::VR_RagSmash (m, xAt, xSpeed, xSpeed - least, xInto);
	}
	t0 = QCPP_LOADF (m, game::at (G->vr_rimp_next, slot));
	if ((G->time < t0) || (dmg < 0.5f))
	{
		return;
	}
	I (OFS_RETURN) = game::at (G->vr_rimp_next, slot);
	QSETF (m, I (OFS_RETURN), 426235, G->time + qk::VR_RIMP_GAP);
	float dent = qbi::cvar_hget (G->cvarh_vr_ragimpact_dent);
	if ((dent > 0.0f) && (dmg >= dent))
	{
		G->vr_rimp_dents = G->vr_rimp_dents + 1.0f;
		if (!(G->vr_rimp_test != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
		}
		if (G->vr_rimp_test || F (OFS_RETURN))
		{
			bi::dprint (
			    bi::sprintf (qstr::ragimpact_s_dented_at_its_s,
			                 E (m)->classname.bits (),
			                 piece == 0.0f ? qstr::head.id () : (piece > 0.0f ? qstr::limb.id () : qstr::torso.id ()),
			                 dmg,
			                 xInto));
		}
		qc::VR_Wound_Slam (m, xAt, xInto, dmg, xHeld);
	}
	bi::sprintf (qstr::struck_at_1f_m_s_1f, xSpeed, xRaw, xHeld != 0.0f ? qstr::held.id () : qstr::empty.id (), xMass);
	qc::VR_RagImpact_Deal (m, Ent (by), xAt, piece, dmg, -1.0f, game::Str (QI (F (OFS_RETURN))));
}

// vr_ragimpact.qc:346
glm::vec3 VR_RagImpact_StandingAt (Ent m, glm::vec3 xFeet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_StandingAt);
	glm::vec3 top = xFeet;
	top.x = qbi::min_ (E (m)->absmax.x, qbi::max_ (E (m)->absmin.x, top.x));
	top.y = qbi::min_ (E (m)->absmax.y, qbi::max_ (E (m)->absmin.y, top.y));
	top.z = E (m)->absmax.z;
	glm::vec3 at = top;
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		glm::vec3 from = k == 0.0f ? top : (top + E (m)->origin) * 0.5f;
		from.z = E (m)->absmax.z + 8.0f;
		// float f = hitmodel_segment(m, from, from - '0 0 1' * (m.size_z * 0.6 + 8), 2, HITCLASS_MELEE);
		float f = bi::hitmodel_segment (m,
		                                from,
		                                from - (glm::vec3 (0.0f, 0.0f, 1.0f) * ((E (m)->size.z * 0.600000024f) + 8.0f)),
		                                2.0f,
		                                2.0f);
		if (f >= 0.0f)
		{
			at = from - ((glm::vec3 (0.0f, 0.0f, 1.0f) * ((E (m)->size.z * 0.600000024f) + 8.0f)) * f);
			break;
		}
		k = k + 1.0f;
	}
	G->vr_rimp_piece = -1.0f;
	float t0 = qc::VR_Decap_Allowed (m);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_OnHead (m, at, glm::vec3 (0.0f, 0.0f, -1.0f));
	}
	if (t0 && F (OFS_RETURN))
	{
		G->vr_rimp_piece = 0.0f;
		return at;
	}
	if (qc::VR_Limb_Allowed (m) != 0.0f)
	{
		float bone = qc::VR_Limb_At (m, at);
		// vr_rimp_piece = (bone > 0 && bone < VR_LIMB_JOINTS) ? bone : -1;
		G->vr_rimp_piece = (bone > 0.0f) && (bone < 24.0f) ? bone : -1.0f;
	}
	return at;
}

// vr_ragimpact.qc:385
float VR_RagImpact_Underfoot (Ent m, glm::vec3 xFeet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Underfoot);
	int ternary_77518;
	float rank = 1000000.0f;
	float loud = G->vr_rimp_test;
	float i = 0.0f;
	while (frame.turn () && (i < 9.0f))
	{
		float row = qbi::floor (i / 3.0f);
		glm::vec3 v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * (row - 1.0f)) * qk::VR_RIMP_FOOT;
		glm::vec3 off = v0 + ((glm::vec3 (0.0f, 1.0f, 0.0f) * ((i - (row * 3.0f)) - 1.0f)) * qk::VR_RIMP_FOOT);
		// for(float z = -VR_RIMP_FOOT_LOW; z <= VR_RIMP_FOOT_HIGH; z = z + 8)
		float z = -6.0f;
		while (frame.turn () && (z <= qk::VR_RIMP_FOOT_HIGH))
		{
			glm::vec3 at = (xFeet + off) + (glm::vec3 (0.0f, 0.0f, 1.0f) * z);
			if (bi::ragdollbone (m, at, 2.0f) < 0.0f)
			{
			}
			else
			{
				float piece = qc::VR_RagImpact_Piece (m, at);
				float r = ((piece == 0.0f ? 0.0f : (piece > 0.0f ? 100.0f : 200.0f)) + qbi::vlen (off)) +
				          (z * 0.100000001f);
				if (r < rank)
				{
					rank = r;
					G->vr_rimp_piece = piece;
					G->vr_rimp_at = at;
				}
			}
			z = z + 8.0f;
		}
		i = i + 1.0f;
	}
	if (loud != 0.0f)
	{
		if (rank < 1000000.0f)
		{
			float t0 = bi::sprintf (qstr::piece_g_at_v, G->vr_rimp_piece, G->vr_rimp_at).bits ();
			ternary_77518 = QI (t0);
		}
		else
		{
			ternary_77518 = qstr::nothing_touched.id ();
		}
		bi::dprint (bi::sprintf (qstr::ragimpact_crush_s_under_your_feet, E (m)->classname.bits (), xFeet, ternary_77518));
	}
	return rank;
}

// vr_ragimpact.qc:423
float VR_RagImpact_Stomp (Ent m, Ent p, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Stomp);
	float t0 = (!qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp) || !qbi::cvar_hget (G->cvarh_vr_knockdown)) ||
	           E (m)->health <= 0.0f;
	float t1 = E (m)->vr_knockdown;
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
		t1 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !bi::canragdoll (m);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qc::VR_IsDummy (m);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	if (t0 || t1)
	{
		if (!(G->vr_rimp_test != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
		}
		if (G->vr_rimp_test || F (OFS_RETURN))
		{
			t0 = bi::isragdoll (m);
			bi::canragdoll (m);
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_cannot_be_knocked,
			                         E (m)->classname.bits (),
			                         E (m)->vr_knockdown,
			                         t0,
			                         F (OFS_RETURN)));
		}
		return 0.0f;
	}
	float need = qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_speed);
	float heavy = qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_heavy);
	float mass = qc::VR_Grapple_MonsterMass (m);
	if ((heavy > 0.0f) && (mass > heavy))
	{
		// (a cube root: a shambler about a storey higher than a grunt)
		need = need * bi::pow (mass / heavy, 0.333333343f);
	}
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	float loud = G->vr_rimp_test || F (OFS_RETURN);
	if (xSpeed < need)
	{
		if (loud != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_0f_kg_stands, E (m)->classname.bits (), mass, xSpeed, need));
		}
		return 0.0f;
	}
	// (a tough monster group's: by its Knockdown Chance)
	if (!QI (qc::VR_KD_SureRoll (m)))
	{
		if (loud != 0.0f)
		{
			float t90 = qc::VR_KD_Scale (m);
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_stands_its_group, E (m)->classname.bits (), t90));
		}
		return 0.0f;
	}
	glm::vec3 dir = E (p)->velocity;
	dir.z = 0.0f;
	if (qbi::vlen (dir) < 50.0f)
	{
		dir = E (m)->origin - E (p)->origin;
		dir.z = 0.0f;
	}
	if (qbi::vlen (dir) < 1.0f)
	{
		bi::makevectors (E (m)->angles);
		// (straight down on it: over backwards)
		dir = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward;
	}
	dir = qbi::normalize (dir);
	if (!qc::VR_Knockdown_MakeRoom (m) || !qc::VR_Knockdown_Start (m))
	{
		if (loud != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_no_ragdoll_no, E (m)->classname.bits ()));
		}
		return 0.0f;
	}
	bi::ragdollshovetopple (m, dir, 1.0f, 0.0f, 24.0f);
	float bounce = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_bounce));
	if (bounce > 0.0f)
	{
		QSETF (p, fld::velocity_z, 426628, qbi::max_ (E (p)->velocity.z, bounce));
		p.set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
	}
	if (loud != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::ragimpact_stomp_s_0f_kg_knocked,
		                         E (m)->classname.bits (),
		                         mass,
		                         E (m)->health,
		                         xSpeed,
		                         need,
		                         E (p)->velocity.z));
	}
	return 1.0f;
}

// vr_ragimpact.qc:507
void VR_RagImpact_CrushPush (Ent m, Ent p, glm::vec3 xAt, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_CrushPush);
	float v = qbi::min_ (qk::VR_RIMP_PUSH_MOST,
	                     xSpeed * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_push)));
	if (v < 1.0f || !bi::isragdoll (m))
	{
		return;
	}
	glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	glm::vec3 out = xAt - mid;
	out.z = 0.0f;
	if (qbi::vlen (out) < 4.0f)
	{
		out = E (p)->velocity;
		out.z = 0.0f;
	}
	if (qbi::vlen (out) < 1.0f)
	{
		bi::makevectors (E (p)->angles);
		out = G->v_forward;
		out.z = 0.0f;
	}
	out = qbi::normalize (out);
	float mass = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_mass));
	bi::physicspush (m, xAt, qbi::normalize (out - glm::vec3 (0.0f, 0.0f, 0.5f)) * v, mass);
	float flung = 0.0f;
	// for(float b = 0; b < VR_LIMB_JOINTS; b++)
	float b = 0.0f;
	while (frame.turn () && (b < 24.0f))
	{
		glm::vec3 at = bi::ragdollpoint (m, b, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		glm::vec3 away = at - xAt;
		away.z = 0.0f;
		float d = qbi::vlen (away);
		if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)) || (d < qk::VR_RIMP_PUSH_NEAR) || (d > qk::VR_RIMP_PUSH_FAR))
		{
			// float f = 1 - (d - VR_RIMP_PUSH_NEAR) / (VR_RIMP_PUSH_FAR - VR_RIMP_PUSH_NEAR);
		}
		else
		{
			float f = 1.0f - ((d - qk::VR_RIMP_PUSH_NEAR) / 50.0f);
			bi::physicspush (m,
			                 at,
			                 ((qbi::normalize ((qbi::normalize (away) * 0.600000024f) + glm::vec3 (0.0f, 0.0f, 1.0f)) * v) *
			                  qk::VR_RIMP_PUSH_BODY) *
			                     f,
			                 mass);
			flung = flung + 1.0f;
		}
		b = b + 1.0f;
	}
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	if (G->vr_rimp_test || F (OFS_RETURN))
	{
		bi::dprint (
		    bi::sprintf (qstr::ragimpact_crush_push_s_s_part, E (m)->classname.bits (), xAt, v, flung, v * qk::VR_RIMP_PUSH_BODY));
	}
}

// vr_ragimpact.qc:556
void VR_RagImpact_CrushSound (Ent m, float xPopped, float xSpeed, float xDamage, float xShare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_CrushSound);
	float vol;
	if (xPopped != 0.0f)
	{
		F (OFS_RETURN) = qbi::max_ (xDamage / 40.0f, xShare);
		vol = qbi::min_ (1.0f, qbi::max_ (0.699999988f, F (OFS_RETURN)));
		qc::sound (m, qk::CHAN_AUTO, qstr::player_udeath_wav, vol, qk::ATTN_NORM);
	}
	else
	{
		float least = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_speed);
		float t = qbi::min_ (1.0f,
		                     qbi::max_ (0.0f,
		                                (xSpeed - least) /
		                                    qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_pop) - least)));
		vol = 0.449999988f + (0.400000006f * t);
		qc::VR_SoundVaried (m, qk::CHAN_AUTO, qstr::fisthit_wav, vol, qk::ATTN_NORM);
		qc::sound (m, qk::CHAN_AUTO, qstr::demon_dland2_wav, vol * 0.600000024f, qk::ATTN_NORM);
	}
	if (!(G->vr_rimp_test != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	}
	if (G->vr_rimp_test || F (OFS_RETURN))
	{
		bi::dprint (bi::sprintf (qstr::ragimpact_crush_sound_s_volume_2f,
		                         xPopped != 0.0f ? qstr::gib_something_popped.id () : qstr::thud_nothing_popped.id (),
		                         vol));
	}
}

// vr_ragimpact.qc:585
float VR_RagImpact_Crush (Ent p, float xSpeed, float xOnGround)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagImpact_Crush);
	float t0, t1;
	float k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush));
	float least = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_speed);
	float crush = (k > 0.0f) && (xSpeed >= least);
	float stomp = qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp) &&
	              (xSpeed >= qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_speed));
	if ((!crush) && !stomp)
	{
		return 0.0f;
	}
	glm::vec3 feet = E (p)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (p)->mins.z);
	float standingCrush = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_standing);
	float standing = standingCrush || stomp;
	int best = G->world.ofs ();
	glm::vec3 bestAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	float bestDist = 1000000.0f;
	float bestPiece = -1.0f;
	RadiusList inRange (feet, 128.0f);
	int m = inRange.next ();
	while (frame.turn () && (m != G->world.ofs ()))
	{
		t0 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || !E (m)->takedamage || E (m)->vr_gib;
		t1 = m == p.ofs ();
		if (t0 || t1 || ((E (m)->health <= 0.0f) && !bi::isragdoll (Ent (m))))
		{
			// (a corpse: as a ragdoll only, its head and limbs worn as a weapon's hits wear them)
		}
		else
		{
			if (!QI (bi::isragdoll (Ent (m))))
			{
				if (!standing || (feet.z < (E (m)->absmax.z - 8.0f)) || (feet.z > (E (m)->absmax.z + 16.0f)) ||
				    (E (p)->absmax.x <= E (m)->absmin.x) || (E (p)->absmin.x >= E (m)->absmax.x) ||
				    (E (p)->absmax.y <= E (m)->absmin.y) || (E (p)->absmin.y >= E (m)->absmax.y))
				{
				}
				else
				{
					glm::vec3 sat = qc::VR_RagImpact_StandingAt (Ent (m), feet);
					if (qbi::vlen (sat - feet) < bestDist)
					{
						bestDist = qbi::vlen (sat - feet);
						best = m;
						bestAt = sat;
						bestPiece = G->vr_rimp_piece;
					}
				}
			}
			else if (!QI (crush))
			{
				// (a ragdoll is only crushed)
			}
			else
			{
				float rank = qc::VR_RagImpact_Underfoot (Ent (m), feet);
				if (rank < bestDist)
				{
					bestDist = rank;
					best = m;
					bestAt = G->vr_rimp_at;
					bestPiece = G->vr_rimp_piece;
				}
			}
		}
		m = inRange.next ();
	}
	if (best == G->world.ofs ())
	{
		if (G->vr_rimp_test && xOnGround)
		{
			bi::dprint (bi::sprintf (qstr::ragimpact_landed_at_0f_u_s, xSpeed));
		}
		return 0.0f;
	}
	float m2u = qbi::max_ (1.0f, qc::VRMetersToUnits ());
	float speed = xSpeed / m2u;
	float upright = !bi::isragdoll (Ent (best));
	float bigKg = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_big);
	float big = (bigKg > 0.0f) && (qc::VR_Grapple_MonsterMass (Ent (best)) > bigKg);
	if (big != 0.0f)
	{
		bestPiece = -1.0f;
	}
	float dmg = 0.0f;
	float share = 0.0f;
	if (crush && ((!upright) || standingCrush))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_mass);
		dmg = qc::VR_RagImpact_Scale (qc::VR_RagImpact_Amount (F (OFS_RETURN), speed - (least / m2u)) * k, bestPiece);
		float most = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_big_max);
		if (big && (most > 0.0f) && (E (best)->health > 0.0f))
		{
			dmg = qbi::min_ (dmg,
			                 qbi::max_ (1.0f,
			                            (E (best)->max_health > 0.0f ? E (best)->max_health : E (best)->health) * most));
		}
		float per = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_wear));
		float pop = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_pop);
		if ((bestPiece >= 0.0f) && (per > 0.0f))
		{
			float t = pop > least ? qbi::min_ (1.0f, qbi::max_ (0.0f, (xSpeed - least) / (pop - least))) : 1.0f;
			share = xSpeed >= pop ? 1.0f : qbi::min_ (1.0f, per + (((1.0f - per) * t) * t));
		}
	}
	float hit = 0.0f;
	if ((dmg >= 0.5f) || (share > 0.0f))
	{
		if (!QI (upright))
		{
			qc::VR_RagImpact_CrushPush (Ent (best), p, bestAt, xSpeed);
		}
		// (what comes off: a pop's gib sound)
		float came = (G->vr_decap_count + G->vr_limb_pops) + G->vr_limb_cuts;
		bi::sprintf (qstr::crushed_s_s_you_landing_at,
		             upright != 0.0f ? qstr::standing.id ()
		                             : (E (best)->health > 0.0f ? qstr::a_ragdoll.id () : qstr::a_corpse.id ()),
		             big != 0.0f ? qstr::big.id () : qstr::empty.id (),
		             speed,
		             share);
		qc::VR_RagImpact_Deal (Ent (best), p, bestAt, bestPiece, dmg, share, game::Str (QI (F (OFS_RETURN))));
		t0 = E (best)->vr_gib;
		t1 = (t0 != 0.0f) || (((G->vr_decap_count + G->vr_limb_pops) + G->vr_limb_cuts) > came);
		qc::VR_RagImpact_CrushSound (Ent (best), float (t0 || t1), xSpeed, dmg, share);
		hit = 1.0f;
	}
	if (((upright && stomp) && E (best)->health > 0.0f) && qc::VR_RagImpact_Stomp (Ent (best), p, xSpeed))
	{
		hit = 1.0f;
	}
	return hit;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
