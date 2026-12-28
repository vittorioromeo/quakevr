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
	float hand, ternary, t6, t16;
	int t1 = I (77504); // (read before written on a path: the VM's slot)
	int t0;
	// if(attacker.classname == "explo_box" || attacker.classname == "misc_explobox")
	t0 = QI (QCPP_SEQ (E (attacker)->classname, qstr::explo_box));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (attacker)->classname, qstr::misc_explobox));
	}
	if (QF (t0) || QF (t1))
	{
		// return "barrel";
		return qstr::barrel;
	}
	// if(inflictor != attacker && inflictor != world)
	if ((inflictor != attacker) && (inflictor != G->world))
	{
		// if(inflictor.classname == "thrown_weapon")
		if (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon))
		{
			// return sprintf("thrown %s", inflictor.netname);
			return bi::sprintf (qstr::thrown_s, E (inflictor)->netname.bits ());
		}
		// return VR_Dummy_ProjectileName(inflictor);
		return qc::VR_Dummy_ProjectileName (inflictor);
	}
	// float hand = hit_hand >= 0 ? hit_hand : cVR_MainHand;
	if (G->hit_hand >= 0.0f)
	{
		ternary = G->hit_hand;
	}
	else
	{
		ternary = qk::cVR_MainHand;
	}
	hand = ternary;
	// if(hit_kind == QVR_HITKIND_HEADBUTT) { return "headbutt"; }
	if (G->hit_kind == qk::QVR_HITKIND_HEADBUTT)
	{
		return qstr::headbutt;
	}
	// if(hit_kind == QVR_HITKIND_SHOVE)    { return "shove"; }
	if (G->hit_kind == qk::QVR_HITKIND_SHOVE)
	{
		return qstr::shove;
	}
	// if(hit_kind == QVR_HITKIND_BASH)     { return sprintf("%s bash", WeaponNameOf(VRGetEntWeapon(attacker, hand), VRGetEntWeaponFlags(attacker, hand))); }
	if (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		t6 = (E (attacker)->weapon * (hand != qk::cVR_OffHand)) + (E (attacker)->weapon2 * (hand == qk::cVR_OffHand));
		I (OFS_RETURN) = qc::WeaponNameOf (t6,
		                                   (E (attacker)->weaponflags * (hand != qk::cVR_OffHand)) +
		                                       (E (attacker)->weaponflags2 * (hand == qk::cVR_OffHand)))
		                     .id ();
		return bi::sprintf (qstr::s_bash, F (OFS_RETURN));
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)   { return "discharge"; }
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		return qstr::discharge;
	}
	// if(hit_kind == QVR_HITKIND_SHOT && hit_weapon != "") { return hit_weapon; }
	if ((G->hit_kind == qk::QVR_HITKIND_SHOT) && QCPP_SNE (G->hit_weapon, qstr::empty))
	{
		return G->hit_weapon;
	}
	// if(hit_kind == QVR_HITKIND_BLEED)    { return "bleeding"; }
	if (G->hit_kind == qk::QVR_HITKIND_BLEED)
	{
		return qstr::bleeding;
	}
	// return WeaponNameOf(VRGetEntWeapon(attacker, hand), VRGetEntWeaponFlags(attacker, hand));
	t16 = (E (attacker)->weapon * (hand != qk::cVR_OffHand)) + (E (attacker)->weapon2 * (hand == qk::cVR_OffHand));
	return qc::WeaponNameOf (t16,
	                         (E (attacker)->weaponflags * (hand != qk::cVR_OffHand)) +
	                             (E (attacker)->weaponflags2 * (hand == qk::cVR_OffHand)));
}

// vr_highlights.qc:43
float VR_Highlight_Kill (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Kill);
	float t1 = F (86266); // (read before written on a path: the VM's slot)
	float byBox, score, headshot, melee, t0;
	int tags, c;
	// vr_hl_what = "";
	G->vr_hl_what = qstr::empty;
	// if(!highlighting() || !(targ.flags & FL_MONSTER) || targ.health > 0)
	t0 = !bi::highlighting ();
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
	}
	if ((t0 || t1) || E (targ)->health > 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float byBox = (attacker.classname == "explo_box" || attacker.classname == "misc_explobox");
	byBox = QCPP_SEQ (E (attacker)->classname, qstr::explo_box) || QCPP_SEQ (E (attacker)->classname, qstr::misc_explobox);
	// if(!(attacker.flags & FL_CLIENT) && !byBox)
	if ((!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)) && (!byBox))
	{
		// return 0;
		return 0.0f;
	}
	// float score = 1;
	score = 1.0f;
	// string tags = "";
	tags = qstr::empty.id ();
	// float headshot = ((VR_Hit_On(targ) && hit_zone == VR_REGION_HEAD) ||
	t0 = qc::VR_Hit_On (targ);
	t1 = G->hit_zone == 1.0f;
	t0 = t0 && t1;
	if (!QI (t0))
	{
		// (VR_Hit_Pellets() > 0 && hit_pelparts_x > 0));
		t1 = qc::VR_Hit_Pellets () > 0.0f;
		t1 = t1 && (G->hit_pelparts.x > 0.0f);
	}
	headshot = t0 || t1;
	// if(headshot)
	if (headshot != 0.0f)
	{
		// score = score + 1.5;
		score = score + 1.5f;
		// tags = " headshot";
		tags = qstr::headshot.id ();
	}
	// float melee = (isVRMelee || hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_BASH ||
	t0 = (isVRMelee || (G->hit_kind == qk::QVR_HITKIND_MELEE)) || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// hit_kind == QVR_HITKIND_SHOVE || hit_kind == QVR_HITKIND_HEADBUTT);
	t0 = t0 || (G->hit_kind == qk::QVR_HITKIND_SHOVE);
	melee = t0 || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT);
	// if(hit_kind == QVR_HITKIND_HEADBUTT)
	if (G->hit_kind == qk::QVR_HITKIND_HEADBUTT)
	{
		// score = score + 2;
		score = score + 2.0f;
		// else if(melee)
	}
	else if (melee != 0.0f)
	{
		// score = score + 1;
		score = score + 1.0f;
		// tags = sprintf("%s melee", tags);
		tags = bi::sprintf (qstr::s_melee, tags).id ();
	}
	// if(inflictor.classname == "thrown_weapon")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon))
	{
		// score = score + 3;
		score = score + 3.0f;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		// tags = sprintf("%s blast", tags);
		tags = bi::sprintf (qstr::s_blast, tags).id ();
	}
	// if(byBox)
	if (byBox != 0.0f)
	{
		// score = score + 1;
		score = score + 1.0f;
	}
	// string c = targ.classname;
	c = E (targ)->classname.id ();
	// if(c == "monster_shambler" || c == "monster_super_shambler")
	if (QCPP_SEQ (c, qstr::monster_shambler) || QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		// score = score + 2;
		score = score + 2.0f;
		// else if(c == "monster_ogre" || c == "monster_demon1" || c == "monster_shalrath" || c == "monster_hell_knight" ||
	}
	else
	{
		t0 = QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_demon1);
		t0 = t0 || QCPP_SEQ (c, qstr::monster_shalrath);
		t0 = t0 || QCPP_SEQ (c, qstr::monster_hell_knight);
		// c == "monster_ranged_knight")
		if (t0 || QCPP_SEQ (c, qstr::monster_ranged_knight))
		{
			// score = score + 1;
			score = score + 1.0f;
		}
		// vr_hl_what = sprintf("%s%s", VR_Highlight_Weapon(inflictor, attacker), tags);
	}
	I (OFS_RETURN) = qc::VR_Highlight_Weapon (inflictor, attacker).id ();
	G->vr_hl_what = game::Str (bi::sprintf (qstr::s_s, F (OFS_RETURN), tags).id ());
	// return score;
	return score;
}

// vr_highlights.qc:104
void VR_Highlight_Killed (Ent targ, float xScore, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Killed);
	// if(xScore <= 0)
	if (xScore <= 0.0f)
	{
		// return;
		return;
	}
	// vr_hl_kills = vr_hl_kills + 1;
	G->vr_hl_kills = G->vr_hl_kills + 1.0f;
	// if(targ.vr_gib)
	if (E (targ)->vr_gib != 0.0f)
	{
		// highlight("gib", xScore + 2, targ, xWhat, 0);
		bi::highlight (qstr::gib, xScore + 2.0f, targ, xWhat, 0.0f);
		// };
		return;
	}
	// highlight("kill", xScore, targ, xWhat, 0);
	bi::highlight (qstr::kill, xScore, targ, xWhat, 0.0f);
	// };
}

// vr_highlights.qc:122
void VR_Highlight_CorpseGib (Ent c, Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_CorpseGib);
	float t0, t1;
	// if(highlighting() && (attacker.flags & FL_CLIENT))
	t0 = bi::highlighting ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		// highlight("corpsegib", 0, c, VR_Highlight_Weapon(inflictor, attacker), 0);
		bi::highlight (qstr::corpsegib, 0.0f, c, Str (QI (qc::VR_Highlight_Weapon (inflictor, attacker).bits ())), 0.0f);
	}
	// };
}

// vr_highlights.qc:131
void VR_Highlight_Parry (Ent p, Ent attacker, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Parry);
	float t6;
	int how, ternary;
	// if(!highlighting() || !(p.flags & FL_CLIENT))
	if (!bi::highlighting () || !(float)((int)E (p)->flags & (int)qk::FL_CLIENT))
	{
		// return;
		return;
	}
	// string how = "crossed arms";
	how = qstr::crossed_arms.id ();
	// if(hand >= 0)
	if (hand >= 0.0f)
	{
		// how = sprintf("%s, %s", WeaponNameOf(VRGetEntWeapon(p, hand), VRGetEntWeaponFlags(p, hand)), VR_Dummy_HandName(hand));
		t6 = (E (p)->weapon * (hand != qk::cVR_OffHand)) + (E (p)->weapon2 * (hand == qk::cVR_OffHand));
		t6 = qc::WeaponNameOf (t6,
		                       (E (p)->weaponflags * (hand != qk::cVR_OffHand)) +
		                           (E (p)->weaponflags2 * (hand == qk::cVR_OffHand)))
		         .bits ();
		I (OFS_RETURN) = qc::VR_Dummy_HandName (hand).id ();
		how = bi::sprintf (qstr::s_s_2, t6, F (OFS_RETURN)).id ();
	}
	// highlight(attacker.vr_eshove_striking ? "shoveparry" : "parry", 0, attacker, how, 0);
	if (E (attacker)->vr_eshove_striking != 0.0f)
	{
		ternary = qstr::shoveparry.id ();
	}
	else
	{
		ternary = qstr::parry.id ();
	}
	bi::highlight (Str (ternary), 0.0f, attacker, Str (how), 0.0f);
	// };
}

// vr_highlights.qc:146
void VR_Highlight_Counter (Ent self, Str xWhat, Ent xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Counter);
	// if(self.flags & FL_CLIENT)
	if ((float)((int)self->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// highlight("counter", 0, xOn, xWhat, 0);
		bi::highlight (qstr::counter, 0.0f, xOn, xWhat, 0.0f);
	}
	// };
}

// vr_highlights.qc:155
void VR_Highlight_GrenShot (Ent g_, Ent attacker, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_GrenShot);
	float ternary;
	// if(!highlighting() || !(attacker.flags & FL_CLIENT))
	if (!bi::highlighting () || !(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		// highlight("chain", 0, g, xHow, 0);
		bi::highlight (qstr::chain, 0.0f, g_, xHow, 0.0f);
		// return;
		return;
	}
	// highlight("shotgrenade", vlen(g.velocity) >= VR_GREN_FLYING ? 6 : 4, g, xHow, 0);
	if (qbi::vlen (E (g_)->velocity) >= qk::VR_GREN_FLYING)
	{
		ternary = 6.0f;
	}
	else
	{
		ternary = 4.0f;
	}
	bi::highlight (qstr::shotgrenade, ternary, g_, xHow, 0.0f);
	// };
}

// vr_highlights.qc:171
void VR_Highlight_Blast (Ent inflictor, Ent attacker, float xKills)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Blast);
	float box, ternary_77505, t0;
	int what, ternary;
	// if(!highlighting())
	t0 = bi::highlighting ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float box = (inflictor.classname == "explo_box");
	box = QCPP_SEQ (E (inflictor)->classname, qstr::explo_box);
	// if(!(attacker.flags & FL_CLIENT) && !box && xKills < 2)
	t0 = (!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)) && (!box);
	if (t0 && (xKills < 2.0f))
	{
		// return;
		return;
	}
	// string what = box ? "barrel" : VR_Dummy_ProjectileName(inflictor);
	if (box != 0.0f)
	{
		ternary = qstr::barrel.id ();
	}
	else
	{
		ternary = qc::VR_Dummy_ProjectileName (inflictor).id ();
	}
	what = ternary;
	// if(inflictor == attacker && !box)
	if ((inflictor == attacker) && (!box))
	{
		// what = "discharge";
		what = qstr::discharge.id ();
	}
	// if(xKills >= 2)
	if (xKills >= 2.0f)
	{
		// highlight("explosion", 2 + 1.5 * xKills, inflictor, sprintf("%s, %g kills", what, xKills), 0);
		t0 = 2.0f + (1.5f * xKills);
		bi::sprintf (qstr::s_g_kills, what, xKills);
		bi::highlight (qstr::explosion, t0, inflictor, Str (QI (F (OFS_RETURN))), 0.0f);
		// };
		return;
	}
	// else if(vr_hl_blast_depth > 0)
	if (G->vr_hl_blast_depth > 0.0f)
	{
		// highlight("chain", 0, inflictor, what, 0); // (a box another blast blew up)
		bi::highlight (qstr::chain, 0.0f, inflictor, Str (what), 0.0f);
		// };
		return;
	}
	// else if(box)
	if (box != 0.0f)
	{
		// highlight("barrel", xKills > 0 ? 3 : 0, inflictor, what, 0);
		if (xKills > 0.0f)
		{
			ternary_77505 = 3.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		bi::highlight (qstr::barrel, ternary_77505, inflictor, Str (what), 0.0f);
	}
	// };
}

// vr_highlights.qc:202
void VR_Highlight_AxeStick (Ent self, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_AxeStick);
	float t0, t1;
	// if(highlighting() && (self.vr_stick_by.flags & FL_CLIENT) && VR_AxeStick_InMonster(self))
	t0 = bi::highlighting ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->vr_stick_by)->flags & (int)qk::FL_CLIENT);
	}
	if ((t0 && t1) && qc::VR_AxeStick_InMonster (self))
	{
		// highlight("axestick", 0, other, sprintf("%s at %.0f u/s", self.netname, xSpeed), 0);
		bi::sprintf (qstr::s_at_0f_u_s, self->netname.bits (), xSpeed);
		bi::highlight (qstr::axestick, 0.0f, G->other, Str (QI (F (OFS_RETURN))), 0.0f);
	}
	// };
}

// vr_highlights.qc:217
void VR_Highlight_SwingFrame (Ent self, float xHooked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_SwingFrame);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float swinging, lasted, t0;
	// float swinging = (xHooked && !(self.flags & FL_ONGROUND) && vlen(self.velocity) > VR_HL_SWING_SPEED);
	t0 = xHooked != 0.0f;
	if (QI (t0))
	{
		t0 = !(float)((int)self->flags & (int)qk::FL_ONGROUND);
	}
	swinging = (xHooked && t0) && qbi::vlen (self->velocity) > qk::VR_HL_SWING_SPEED;
	// if(swinging)
	if (swinging != 0.0f)
	{
		// if(!self.vr_hl_swing_since)
		if (!QI (self->vr_hl_swing_since))
		{
			// self.vr_hl_swing_since = time;
			self.set (&qfields::vr_hl_swing_since, G->time);
		}
		// return;
		return;
	}
	// if(self.vr_hl_swing_since && time - self.vr_hl_swing_since >= VR_HL_SWING_TIME)
	t0 = self->vr_hl_swing_since;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (G->time - self->vr_hl_swing_since) >= qk::VR_HL_SWING_TIME;
	}
	if (t0 && t1)
	{
		// float lasted = time - self.vr_hl_swing_since;
		lasted = G->time - self->vr_hl_swing_since;
		// highlight("swing", 2 + min(3, lasted), world, sprintf("%.1f s", lasted), self.vr_hl_swing_since);
		t0 = 2.0f + qbi::min_ (3.0f, lasted);
		bi::sprintf (qstr::n1f_s, lasted);
		bi::highlight (qstr::swing, t0, G->world, Str (QI (F (OFS_RETURN))), self->vr_hl_swing_since);
	}
	// self.vr_hl_swing_since = 0;
	self.set (&qfields::vr_hl_swing_since, 0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Highlight_Weapon ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Highlight_Weapon (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1))).id ();
}
void VR_Highlight_Kill ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Highlight_Kill (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Highlight_Killed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_Killed (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Highlight_CorpseGib ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_CorpseGib (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Highlight_Parry ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_Parry (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Highlight_Counter ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_Counter (game::self (), Str (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Highlight_GrenShot ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_GrenShot (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Highlight_Blast ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_Blast (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Highlight_AxeStick ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_AxeStick (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Highlight_SwingFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Highlight_SwingFrame (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
