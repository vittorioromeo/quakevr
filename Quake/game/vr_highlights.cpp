// vr_highlights.cpp -- the game code of QuakeC's vr_highlights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int sprintf = 65;
constexpr int highlighting = 274;
constexpr int highlight = 275;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_highlights.qc:17
int VR_Highlight_Weapon (int inflictor, int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Weapon, 3);
	float hand, ternary, t6, t16;
	int t1 = I(77504); // (read before written on a path: the VM's slot)
	int t0;
	// if(attacker.classname == "explo_box" || attacker.classname == "misc_explobox")
	t0 = QI(QCPP_SEQ(E(attacker)->classname, QSTR(55113, "explo_box")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(attacker)->classname, QSTR(55114, "misc_explobox")));
	}
	if (QF(t0) || QF(t1))
	{
		// return "barrel";
		return QSTR(61311, "barrel");
	}
	// if(inflictor != attacker && inflictor != world)
	if ((inflictor != attacker) && (inflictor != G->world.ofs ()))
	{
		// if(inflictor.classname == "thrown_weapon")
		if (QCPP_SEQ(E(inflictor)->classname, QSTR(53762, "thrown_weapon")))
		{
			// return sprintf("thrown %s", inflictor.netname);
			return QBUILTINI(qb::sprintf, QSTR(61189, "thrown %s"), E(inflictor)->netname.bits ());
		}
		// return VR_Dummy_ProjectileName(inflictor);
		return qc::VR_Dummy_ProjectileName(inflictor);
	}
	// float hand = hit_hand >= 0 ? hit_hand : cVR_MainHand;
	if (G->hit_hand >= 0.0f)
	{
		ternary = G->hit_hand;
	}
	else
	{
		ternary = G->TRUE_;
	}
	hand = ternary;
	// if(hit_kind == QVR_HITKIND_HEADBUTT) { return "headbutt"; }
	if (G->hit_kind == G->VR_ATT_DAGGER_)
	{
		return QSTR(61299, "headbutt");
	}
	// if(hit_kind == QVR_HITKIND_SHOVE)    { return "shove"; }
	if (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QSTR(54550, "shove");
	}
	// if(hit_kind == QVR_HITKIND_BASH)     { return sprintf("%s bash", WeaponNameOf(VRGetEntWeapon(attacker, hand), VRGetEntWeaponFlags(attacker, hand))); }
	if (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		t6 = (E(attacker)->weapon * (hand != G->cVR_OffHand)) + (E(attacker)->weapon2 * (hand == G->cVR_OffHand));
		I(OFS_RETURN) = qc::WeaponNameOf(t6, (E(attacker)->weaponflags * (hand != G->cVR_OffHand)) + (E(attacker)->weaponflags2 * (hand == G->cVR_OffHand)));
		return QBUILTINI(qb::sprintf, QSTR(61312, "%s bash"), F(OFS_RETURN));
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)   { return "discharge"; }
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QSTR(61201, "discharge");
	}
	// if(hit_kind == QVR_HITKIND_SHOT && hit_weapon != "") { return hit_weapon; }
	if ((G->hit_kind == G->AID_LAVA_NAILS_) && QCPP_SNE(G->hit_weapon, QSTR(53425, "")))
	{
		return G->hit_weapon.id ();
	}
	// if(hit_kind == QVR_HITKIND_BLEED)    { return "bleeding"; }
	if (G->hit_kind == G->AID_PLASMA_)
	{
		return QSTR(61313, "bleeding");
	}
	// return WeaponNameOf(VRGetEntWeapon(attacker, hand), VRGetEntWeaponFlags(attacker, hand));
	t16 = (E(attacker)->weapon * (hand != G->cVR_OffHand)) + (E(attacker)->weapon2 * (hand == G->cVR_OffHand));
	return qc::WeaponNameOf(t16, (E(attacker)->weaponflags * (hand != G->cVR_OffHand)) + (E(attacker)->weaponflags2 * (hand == G->cVR_OffHand)));
}

// vr_highlights.qc:43
float VR_Highlight_Kill (int targ, int inflictor, int attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Kill, 2);
	float t1 = F(86266); // (read before written on a path: the VM's slot)
	float byBox, score, headshot, melee, t0;
	int tags, c;
	// vr_hl_what = "";
	G->vr_hl_what = game::Str (QSTR(53425, ""));
	// if(!highlighting() || !(targ.flags & FL_MONSTER) || targ.health > 0)
	t0 = !QBUILTINF(qb::highlighting);
	if (!QI(t0))
	{
		t1 = !(float)((int)E(targ)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || E(targ)->health > 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float byBox = (attacker.classname == "explo_box" || attacker.classname == "misc_explobox");
	byBox = QCPP_SEQ(E(attacker)->classname, QSTR(55113, "explo_box")) || QCPP_SEQ(E(attacker)->classname, QSTR(55114, "misc_explobox"));
	// if(!(attacker.flags & FL_CLIENT) && !byBox)
	if ((!(float)((int)E(attacker)->flags & (int)G->FL_CLIENT_)) && (!byBox))
	{
		// return 0;
		return 0.0f;
	}
	// float score = 1;
	score = 1.0f;
	// string tags = "";
	tags = QSTR(53425, "");
	// float headshot = ((VR_Hit_On(targ) && hit_zone == VR_REGION_HEAD) ||
	t0 = qc::VR_Hit_On(targ);
	t1 = G->hit_zone == 1.0f;
	t0 = t0 && t1;
	if (!QI(t0))
	{
		// (VR_Hit_Pellets() > 0 && hit_pelparts_x > 0));
		t1 = qc::VR_Hit_Pellets() > 0.0f;
		t1 = t1 && (G->hit_pelparts.x > 0.0f);
	}
	headshot = t0 || t1;
	// if(headshot)
	if (headshot != 0.0f)
	{
		// score = score + 1.5;
		score = score + 1.5f;
		// tags = " headshot";
		tags = QSTR(61314, " headshot");
	}
	// float melee = (isVRMelee || hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_BASH ||
	t0 = (isVRMelee || (G->hit_kind == G->TRUE_)) || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// hit_kind == QVR_HITKIND_SHOVE || hit_kind == QVR_HITKIND_HEADBUTT);
	t0 = t0 || (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	melee = t0 || (G->hit_kind == G->VR_ATT_DAGGER_);
	// if(hit_kind == QVR_HITKIND_HEADBUTT)
	if (G->hit_kind == G->VR_ATT_DAGGER_)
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
		tags = QBUILTINI(qb::sprintf, QSTR(61315, "%s melee"), tags);
	}
	// if(inflictor.classname == "thrown_weapon")
	if (QCPP_SEQ(E(inflictor)->classname, QSTR(53762, "thrown_weapon")))
	{
		// score = score + 3;
		score = score + 3.0f;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// tags = sprintf("%s blast", tags);
		tags = QBUILTINI(qb::sprintf, QSTR(61316, "%s blast"), tags);
	}
	// if(byBox)
	if (byBox != 0.0f)
	{
		// score = score + 1;
		score = score + 1.0f;
	}
	// string c = targ.classname;
	c = E(targ)->classname.id ();
	// if(c == "monster_shambler" || c == "monster_super_shambler")
	if (QCPP_SEQ(c, QSTR(53630, "monster_shambler")) || QCPP_SEQ(c, QSTR(53773, "monster_super_shambler")))
	{
		// score = score + 2;
		score = score + 2.0f;
		// else if(c == "monster_ogre" || c == "monster_demon1" || c == "monster_shalrath" || c == "monster_hell_knight" ||
	}
	else
	{
		t0 = QCPP_SEQ(c, QSTR(53624, "monster_ogre")) || QCPP_SEQ(c, QSTR(53520, "monster_demon1"));
		t0 = t0 || QCPP_SEQ(c, QSTR(53653, "monster_shalrath"));
		t0 = t0 || QCPP_SEQ(c, QSTR(53638, "monster_hell_knight"));
		// c == "monster_ranged_knight")
		if (t0 || QCPP_SEQ(c, QSTR(53640, "monster_ranged_knight")))
		{
			// score = score + 1;
			score = score + 1.0f;
		}
		// vr_hl_what = sprintf("%s%s", VR_Highlight_Weapon(inflictor, attacker), tags);
	}
	I(OFS_RETURN) = qc::VR_Highlight_Weapon(inflictor, attacker);
	G->vr_hl_what = game::Str (QBUILTINI(qb::sprintf, QSTR(61317, "%s%s"), F(OFS_RETURN), tags));
	// return score;
	return score;
}

// vr_highlights.qc:104
void VR_Highlight_Killed (int targ, float xScore, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Killed, 2);
	// if(xScore <= 0)
	if (xScore <= 0.0f)
	{
		// return;
		return;
	}
	// vr_hl_kills = vr_hl_kills + 1;
	G->vr_hl_kills = G->vr_hl_kills + 1.0f;
	// if(targ.vr_gib)
	if (E(targ)->vr_gib != 0.0f)
	{
		// highlight("gib", xScore + 2, targ, xWhat, 0);
		QBUILTIN(qb::highlight, QSTR(54301, "gib"), xScore + 2.0f, targ, xWhat, 0.0f);
		// };
		return;
	}
	// highlight("kill", xScore, targ, xWhat, 0);
	QBUILTIN(qb::highlight, QSTR(61318, "kill"), xScore, targ, xWhat, 0.0f);
	// };
}

// vr_highlights.qc:122
void VR_Highlight_CorpseGib (int c, int inflictor, int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_CorpseGib, 1);
	float t0, t1;
	// if(highlighting() && (attacker.flags & FL_CLIENT))
	t0 = QBUILTINF(qb::highlighting);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// highlight("corpsegib", 0, c, VR_Highlight_Weapon(inflictor, attacker), 0);
		I(OFS_RETURN) = qc::VR_Highlight_Weapon(inflictor, attacker);
		QBUILTIN(qb::highlight, QSTR(61319, "corpsegib"), 0.0f, c, F(OFS_RETURN), 0.0f);
	}
	// };
}

// vr_highlights.qc:131
void VR_Highlight_Parry (int p, int attacker, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Parry, 1);
	float t6;
	int how, ternary;
	// if(!highlighting() || !(p.flags & FL_CLIENT))
	if (!QBUILTINF(qb::highlighting) || !(float)((int)E(p)->flags & (int)G->FL_CLIENT_))
	{
		// return;
		return;
	}
	// string how = "crossed arms";
	how = QSTR(54539, "crossed arms");
	// if(hand >= 0)
	if (hand >= 0.0f)
	{
		// how = sprintf("%s, %s", WeaponNameOf(VRGetEntWeapon(p, hand), VRGetEntWeaponFlags(p, hand)), VR_Dummy_HandName(hand));
		t6 = (E(p)->weapon * (hand != G->cVR_OffHand)) + (E(p)->weapon2 * (hand == G->cVR_OffHand));
		I(OFS_RETURN) = qc::WeaponNameOf(t6, (E(p)->weaponflags * (hand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (hand == G->cVR_OffHand)));
		t6 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_Dummy_HandName(hand);
		how = QBUILTINI(qb::sprintf, QSTR(60272, "%s, %s"), t6, F(OFS_RETURN));
	}
	// highlight(attacker.vr_eshove_striking ? "shoveparry" : "parry", 0, attacker, how, 0);
	if (E(attacker)->vr_eshove_striking != 0.0f)
	{
		ternary = QSTR(61320, "shoveparry");
	}
	else
	{
		ternary = QSTR(53815, "parry");
	}
	QBUILTIN(qb::highlight, ternary, 0.0f, attacker, how, 0.0f);
	// };
}

// vr_highlights.qc:146
void VR_Highlight_Counter (int xWhat, int xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Counter, 4);
	const Ent self = game::self ();
	// if(self.flags & FL_CLIENT)
	if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// highlight("counter", 0, xOn, xWhat, 0);
		QBUILTIN(qb::highlight, QSTR(61321, "counter"), 0.0f, xOn, xWhat, 0.0f);
	}
	// };
}

// vr_highlights.qc:155
void VR_Highlight_GrenShot (int g_, int attacker, int xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_GrenShot, 1);
	float ternary;
	// if(!highlighting() || !(attacker.flags & FL_CLIENT))
	if (!QBUILTINF(qb::highlighting) || !(float)((int)E(attacker)->flags & (int)G->FL_CLIENT_))
	{
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// highlight("chain", 0, g, xHow, 0);
		QBUILTIN(qb::highlight, QSTR(61322, "chain"), 0.0f, g_, xHow, 0.0f);
		// return;
		return;
	}
	// highlight("shotgrenade", vlen(g.velocity) >= VR_GREN_FLYING ? 6 : 4, g, xHow, 0);
	if (qbi::vlen(E(g_)->velocity) >= G->MIN_CHARMER_DISTANCE_)
	{
		ternary = 6.0f;
	}
	else
	{
		ternary = 4.0f;
	}
	QBUILTIN(qb::highlight, QSTR(61323, "shotgrenade"), ternary, g_, xHow, 0.0f);
	// };
}

// vr_highlights.qc:171
void VR_Highlight_Blast (int inflictor, int attacker, float xKills)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_Blast, 1);
	float box, ternary_77505, t0;
	int what, ternary;
	// if(!highlighting())
	t0 = QBUILTINF(qb::highlighting);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// float box = (inflictor.classname == "explo_box");
	box = QCPP_SEQ(E(inflictor)->classname, QSTR(55113, "explo_box"));
	// if(!(attacker.flags & FL_CLIENT) && !box && xKills < 2)
	t0 = (!(float)((int)E(attacker)->flags & (int)G->FL_CLIENT_)) && (!box);
	if (t0 && (xKills < 2.0f))
	{
		// return;
		return;
	}
	// string what = box ? "barrel" : VR_Dummy_ProjectileName(inflictor);
	if (box != 0.0f)
	{
		ternary = QSTR(61311, "barrel");
	}
	else
	{
		ternary = qc::VR_Dummy_ProjectileName(inflictor);
	}
	what = ternary;
	// if(inflictor == attacker && !box)
	if ((inflictor == attacker) && (!box))
	{
		// what = "discharge";
		what = QSTR(61201, "discharge");
	}
	// if(xKills >= 2)
	if (xKills >= 2.0f)
	{
		// highlight("explosion", 2 + 1.5 * xKills, inflictor, sprintf("%s, %g kills", what, xKills), 0);
		t0 = 2.0f + (1.5f * xKills);
		QBUILTIN(qb::sprintf, QSTR(61325, "%s, %g kills"), what, xKills);
		QBUILTIN(qb::highlight, QSTR(61324, "explosion"), t0, inflictor, F(OFS_RETURN), 0.0f);
		// };
		return;
	}
	// else if(vr_hl_blast_depth > 0)
	if (G->vr_hl_blast_depth > 0.0f)
	{
		// highlight("chain", 0, inflictor, what, 0); // (a box another blast blew up)
		QBUILTIN(qb::highlight, QSTR(61322, "chain"), 0.0f, inflictor, what, 0.0f);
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
		QBUILTIN(qb::highlight, QSTR(61311, "barrel"), ternary_77505, inflictor, what, 0.0f);
	}
	// };
}

// vr_highlights.qc:202
void VR_Highlight_AxeStick (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_AxeStick, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if(highlighting() && (self.vr_stick_by.flags & FL_CLIENT) && VR_AxeStick_InMonster(self))
	t0 = QBUILTINF(qb::highlighting);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(self->vr_stick_by)->flags & (int)G->FL_CLIENT_);
	}
	if ((t0 && t1) && qc::VR_AxeStick_InMonster(G->self.ofs ()))
	{
		// highlight("axestick", 0, other, sprintf("%s at %.0f u/s", self.netname, xSpeed), 0);
		QBUILTIN(qb::sprintf, QSTR(61327, "%s at %.0f u/s"), self->netname.bits (), xSpeed);
		QBUILTIN(qb::highlight, QSTR(61326, "axestick"), 0.0f, G->other, F(OFS_RETURN), 0.0f);
	}
	// };
}

// vr_highlights.qc:217
void VR_Highlight_SwingFrame (float xHooked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Highlight_SwingFrame, 2);
	const Ent self = game::self ();
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float swinging, lasted, t0;
	// float swinging = (xHooked && !(self.flags & FL_ONGROUND) && vlen(self.velocity) > VR_HL_SWING_SPEED);
	t0 = xHooked != 0.0f;
	if (QI(t0))
	{
		t0 = !(float)((int)self->flags & (int)G->FL_ONGROUND_);
	}
	swinging = (xHooked && t0) && qbi::vlen(self->velocity) > G->VR_THROW_MISSILE_SPEED_;
	// if(swinging)
	if (swinging != 0.0f)
	{
		// if(!self.vr_hl_swing_since)
		if (!QI(self->vr_hl_swing_since))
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
	if (QI(t1))
	{
		t1 = (G->time - self->vr_hl_swing_since) >= G->VR_MELEE_POMMEL_SWORD_;
	}
	if (t0 && t1)
	{
		// float lasted = time - self.vr_hl_swing_since;
		lasted = G->time - self->vr_hl_swing_since;
		// highlight("swing", 2 + min(3, lasted), world, sprintf("%.1f s", lasted), self.vr_hl_swing_since);
		t0 = 2.0f + qbi::min_(3.0f, lasted);
		QBUILTIN(qb::sprintf, QSTR(61328, "%.1f s"), lasted);
		QBUILTIN(qb::highlight, QSTR(54501, "swing"), t0, G->world, F(OFS_RETURN), self->vr_hl_swing_since);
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
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Highlight_Weapon (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Highlight_Kill ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Highlight_Kill (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void VR_Highlight_Killed ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_Killed (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Highlight_CorpseGib ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_CorpseGib (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Highlight_Parry ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_Parry (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Highlight_Counter ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_Counter (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Highlight_GrenShot ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_GrenShot (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Highlight_Blast ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_Blast (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Highlight_AxeStick ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_AxeStick (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Highlight_SwingFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Highlight_SwingFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
