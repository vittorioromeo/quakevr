// vr_highlights.cpp -- the game code of QuakeC's vr_highlights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_highlights.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Highlight_Weapon = 4701;
constexpr int VR_Highlight_Kill = 4702;
constexpr int VR_Highlight_Killed = 4703;
constexpr int VR_Highlight_CorpseGib = 4704;
constexpr int VR_Highlight_Parry = 4705;
constexpr int VR_Highlight_Counter = 4706;
constexpr int VR_Highlight_GrenShot = 4707;
constexpr int VR_Highlight_Blast = 4708;
constexpr int VR_Highlight_AxeStick = 4709;
constexpr int VR_Highlight_SwingFrame = 4710;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axestick {61326}; // "axestick"
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm bleeding {61313}; // "bleeding"
constexpr game::StrImm chain {61322}; // "chain"
constexpr game::StrImm corpsegib {61319}; // "corpsegib"
constexpr game::StrImm counter {61321}; // "counter"
constexpr game::StrImm crossed_arms {54539}; // "crossed arms"
constexpr game::StrImm discharge {61201}; // "discharge"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm explosion {61324}; // "explosion"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm headbutt {61299}; // "headbutt"
constexpr game::StrImm headshot {61314}; // " headshot"
constexpr game::StrImm kill {61318}; // "kill"
constexpr game::StrImm misc_explobox {55114}; // "misc_explobox"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm n1f_s {61328}; // "%.1f s"
constexpr game::StrImm parry {53815}; // "parry"
constexpr game::StrImm s_at_0f_u_s {61327}; // "%s at %.0f u/s"
constexpr game::StrImm s_bash {61312}; // "%s bash"
constexpr game::StrImm s_blast {61316}; // "%s blast"
constexpr game::StrImm s_g_kills {61325}; // "%s, %g kills"
constexpr game::StrImm s_melee {61315}; // "%s melee"
constexpr game::StrImm s_s {61317}; // "%s%s"
constexpr game::StrImm s_s_2 {60272}; // "%s, %s"
constexpr game::StrImm shotgrenade {61323}; // "shotgrenade"
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm shoveparry {61320}; // "shoveparry"
constexpr game::StrImm swing {54501}; // "swing"
constexpr game::StrImm thrown_s {61189}; // "thrown %s"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_highlights.qc:17
Str VR_Highlight_Weapon (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Weapon);
	if (QCPP_SEQ (E (attacker)->classname, qstr::explo_box) || QCPP_SEQ (E (attacker)->classname, qstr::misc_explobox))
	{
		return qstr::barrel;
	}
	if ((inflictor != attacker) && (inflictor != G->world))
	{
		if (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon))
		{
			return bi::sprintf (qstr::thrown_s, E (inflictor)->netname.bits ());
		}
		return qc::VR_Dummy_ProjectileName (inflictor);
	}
	float hand = G->hit_hand >= 0.0f ? G->hit_hand : qk::cVR_MainHand;
	if (G->hit_kind == qk::QVR_HITKIND_HEADBUTT)
	{
		return qstr::headbutt;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SHOVE)
	{
		return qstr::shove;
	}
	if (G->hit_kind == qk::QVR_HITKIND_BASH)
	{
		float t6 = (E (attacker)->weapon * (hand != qk::cVR_OffHand)) + (E (attacker)->weapon2 * (hand == qk::cVR_OffHand));
		int t90 = qc::WeaponNameOf (t6,
		                            (E (attacker)->weaponflags * (hand != qk::cVR_OffHand)) +
		                                (E (attacker)->weaponflags2 * (hand == qk::cVR_OffHand)))
		              .id ();
		return bi::sprintf (qstr::s_bash, QF (t90));
	}
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		return qstr::discharge;
	}
	if ((G->hit_kind == qk::QVR_HITKIND_SHOT) && QCPP_SNE (G->hit_weapon, qstr::empty))
	{
		return G->hit_weapon;
	}
	if (G->hit_kind == qk::QVR_HITKIND_BLEED)
	{
		return qstr::bleeding;
	}
	float t16 = (E (attacker)->weapon * (hand != qk::cVR_OffHand)) + (E (attacker)->weapon2 * (hand == qk::cVR_OffHand));
	return qc::WeaponNameOf (t16,
	                         (E (attacker)->weaponflags * (hand != qk::cVR_OffHand)) +
	                             (E (attacker)->weaponflags2 * (hand == qk::cVR_OffHand)));
}

// vr_highlights.qc:43
float VR_Highlight_Kill (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Kill);
	G->vr_hl_what = qstr::empty;
	if ((!bi::highlighting () || !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER)) || E (targ)->health > 0.0f)
	{
		return 0.0f;
	}
	float byBox = QCPP_SEQ (E (attacker)->classname, qstr::explo_box) ||
	              QCPP_SEQ (E (attacker)->classname, qstr::misc_explobox);
	if ((!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)) && (!byBox))
	{
		return 0.0f;
	}
	float score = 1.0f;
	int tags = qstr::empty.id ();
	// float headshot = ((VR_Hit_On(targ) && hit_zone == VR_REGION_HEAD) ||
	float t0 = qc::VR_Hit_On (targ);
	float t1 = G->hit_zone == 1.0f;
	float headshot = (t0 && t1) || ((qc::VR_Hit_Pellets () > 0.0f) && (G->hit_pelparts.x > 0.0f));
	if (headshot != 0.0f)
	{
		score = score + 1.5f;
		tags = qstr::headshot.id ();
	}
	float melee = (isVRMelee || (G->hit_kind == qk::QVR_HITKIND_MELEE)) || (G->hit_kind == qk::QVR_HITKIND_BASH) ||
	              (G->hit_kind == qk::QVR_HITKIND_SHOVE) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT);
	if (G->hit_kind == qk::QVR_HITKIND_HEADBUTT)
	{
		score = score + 2.0f;
	}
	else if (melee != 0.0f)
	{
		score = score + 1.0f;
		tags = bi::sprintf (qstr::s_melee, tags).id ();
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon))
	{
		score = score + 3.0f;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		tags = bi::sprintf (qstr::s_blast, tags).id ();
	}
	if (byBox != 0.0f)
	{
		score = score + 1.0f;
	}
	int c = E (targ)->classname.id ();
	if (QCPP_SEQ (c, qstr::monster_shambler) || QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		score = score + 2.0f;
	}
	else
	{
		if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_demon1) || QCPP_SEQ (c, qstr::monster_shalrath) ||
		    QCPP_SEQ (c, qstr::monster_hell_knight) || QCPP_SEQ (c, qstr::monster_ranged_knight))
		{
			score = score + 1.0f;
		}
	}
	int t90 = qc::VR_Highlight_Weapon (inflictor, attacker).id ();
	G->vr_hl_what = game::Str (bi::sprintf (qstr::s_s, QF (t90), tags).id ());
	return score;
}

// vr_highlights.qc:104
void VR_Highlight_Killed (Ent targ, float xScore, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Killed);
	if (xScore <= 0.0f)
	{
		return;
	}
	G->vr_hl_kills = G->vr_hl_kills + 1.0f;
	if (E (targ)->vr_gib != 0.0f)
	{
		bi::highlight (qstr::gib, xScore + 2.0f, targ, xWhat, 0.0f);
		return;
	}
	bi::highlight (qstr::kill, xScore, targ, xWhat, 0.0f);
}

// vr_highlights.qc:122
void VR_Highlight_CorpseGib (Ent c, Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_CorpseGib);
	float t0 = bi::highlighting ();
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		bi::highlight (qstr::corpsegib, 0.0f, c, Str (QI (qc::VR_Highlight_Weapon (inflictor, attacker).bits ())), 0.0f);
	}
}

// vr_highlights.qc:131
void VR_Highlight_Parry (Ent p, Ent attacker, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Parry);
	if (!bi::highlighting () || !(float)((int)E (p)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	int how = qstr::crossed_arms.id ();
	if (hand >= 0.0f)
	{
		float t6 = (E (p)->weapon * (hand != qk::cVR_OffHand)) + (E (p)->weapon2 * (hand == qk::cVR_OffHand));
		t6 = qc::WeaponNameOf (t6,
		                       (E (p)->weaponflags * (hand != qk::cVR_OffHand)) +
		                           (E (p)->weaponflags2 * (hand == qk::cVR_OffHand)))
		         .bits ();
		int t90 = qc::VR_Dummy_HandName (hand).id ();
		how = bi::sprintf (qstr::s_s_2, t6, QF (t90)).id ();
	}
	bi::highlight (Str (E (attacker)->vr_eshove_striking != 0.0f ? qstr::shoveparry.id () : qstr::parry.id ()),
	               0.0f,
	               attacker,
	               Str (how),
	               0.0f);
}

// vr_highlights.qc:146
void VR_Highlight_Counter (Ent self, Str xWhat, Ent xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Counter);
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		bi::highlight (qstr::counter, 0.0f, xOn, xWhat, 0.0f);
	}
}

// vr_highlights.qc:155
void VR_Highlight_GrenShot (Ent g_, Ent attacker, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_GrenShot);
	float ternary;
	if (!bi::highlighting () || !(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		bi::highlight (qstr::chain, 0.0f, g_, xHow, 0.0f);
		return;
	}
	if (qbi::vlen (E (g_)->velocity) >= qk::VR_GREN_FLYING)
	{
		ternary = 6.0f;
	}
	else
	{
		ternary = 4.0f;
	}
	bi::highlight (qstr::shotgrenade, ternary, g_, xHow, 0.0f);
}

// vr_highlights.qc:171
void VR_Highlight_Blast (Ent inflictor, Ent attacker, float xKills)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Blast);
	if (!QI (bi::highlighting ()))
	{
		return;
	}
	float box = QCPP_SEQ (E (inflictor)->classname, qstr::explo_box);
	if ((!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)) && (!box) && (xKills < 2.0f))
	{
		return;
	}
	int what = box != 0.0f ? qstr::barrel.id () : qc::VR_Dummy_ProjectileName (inflictor).id ();
	if ((inflictor == attacker) && (!box))
	{
		what = qstr::discharge.id ();
	}
	if (xKills >= 2.0f)
	{
		float t0 = 2.0f + (1.5f * xKills);
		bi::sprintf (qstr::s_g_kills, what, xKills);
		bi::highlight (qstr::explosion, t0, inflictor, Str (QI (F (OFS_RETURN))), 0.0f);
		return;
	}
	if (G->vr_hl_blast_depth > 0.0f)
	{
		// (a box another blast blew up)
		bi::highlight (qstr::chain, 0.0f, inflictor, Str (what), 0.0f);
		return;
	}
	if (box != 0.0f)
	{
		bi::highlight (qstr::barrel, xKills > 0.0f ? 3.0f : 0.0f, inflictor, Str (what), 0.0f);
	}
}

// vr_highlights.qc:202
void VR_Highlight_AxeStick (Ent self, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_AxeStick);
	float t0 = bi::highlighting ();
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->vr_stick_by)->flags & (int)qk::FL_CLIENT);
	}
	if ((t0 && t1) && qc::VR_AxeStick_InMonster (self))
	{
		bi::sprintf (qstr::s_at_0f_u_s, self->netname.bits (), xSpeed);
		bi::highlight (qstr::axestick, 0.0f, G->other, Str (QI (F (OFS_RETURN))), 0.0f);
	}
}

// vr_highlights.qc:217
void VR_Highlight_SwingFrame (Ent self, float xHooked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_SwingFrame);
	float swinging = (xHooked && !(float)((int)self->flags & (int)qk::FL_ONGROUND)) &&
	                 qbi::vlen (self->velocity) > qk::VR_HL_SWING_SPEED;
	if (swinging != 0.0f)
	{
		if (!QI (self->vr_hl_swing_since))
		{
			self.set (&qfields::vr_hl_swing_since, G->time);
		}
		return;
	}
	if (self->vr_hl_swing_since && ((G->time - self->vr_hl_swing_since) >= qk::VR_HL_SWING_TIME))
	{
		float lasted = G->time - self->vr_hl_swing_since;
		float t0 = 2.0f + qbi::min_ (3.0f, lasted);
		bi::sprintf (qstr::n1f_s, lasted);
		bi::highlight (qstr::swing, t0, G->world, Str (QI (F (OFS_RETURN))), self->vr_hl_swing_since);
	}
	self.set (&qfields::vr_hl_swing_since, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
