// vr_axestick.cpp -- the game code of QuakeC's vr_axestick.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_axestick.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_stick_owed = 2413;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int ragdolllimbs = 184;
constexpr int ragdolllimb = 183;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int particle2 = 67;
constexpr int bladewound = 295;
constexpr int setorigin = 3;
constexpr int haptic = 71;
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int atan2 = 64;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Blade_Jumped = 3697;
constexpr int VR_AxeStick_IsStuck = 3698;
constexpr int VR_AxeStick_Tugging = 3699;
constexpr int VR_AxeStick_TuggedBy = 3700;
constexpr int VR_AxeStick_EndTug = 3701;
constexpr int VR_AxeStick_InMonster = 3702;
constexpr int VR_AxeStick_Kept = 3703;
constexpr int VR_AxeStick_On = 3704;
constexpr int VR_AxeStick_LooseIn = 3705;
constexpr int VR_Throw_PointFirst = 3706;
constexpr int VR_AxeStick_Stuck = 3707;
constexpr int VR_AxeStick_WoundRun = 3708;
constexpr int VR_AxeStick_Free = 3709;
constexpr int VR_AxeStick_PulledOut = 3710;
constexpr int VR_AxeStick_Fall = 3711;
constexpr int VR_AxeStick_Tug = 3712;
constexpr int VR_AxeStick_BoneCut = 3713;
constexpr int VR_AxeStick_Think = 3714;
constexpr int VR_AxeStick_Plate = 3715;
constexpr int VR_AxeStick_CutPrepare = 3716;
constexpr int VR_AxeStick_CutDone = 3717;
constexpr int VR_AxeStick_Turn = 3718;
constexpr int VR_AxeStick_Angles = 3719;
constexpr int VR_AxeStick_Nearest = 3720;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_axestick.qc:32
float VR_Blade_Jumped (glm::vec3 xWas, glm::vec3 xNow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Blade_Jumped, 2);
	// return vlen(xNow - xWas) > VR_BLADE_JUMP;
	F(OFS_RETURN) = qbi::vlen(xNow - xWas);
	return F(OFS_RETURN) > G->QVR_VRBITS0_OFFHAND_RELOADING_;
}

// vr_axestick.qc:56
float VR_AxeStick_IsStuck (int e)
{
	const FnFrame frame (fnum::VR_AxeStick_IsStuck, 3);
	// return e.vr_stick_kind > 0;
	return E(e)->vr_stick_kind > 0.0f;
}

// vr_axestick.qc:61
float VR_AxeStick_Tugging (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Tugging, 3);
	float t1 = F(83301); // (read before written on a path: the VM's slot)
	float t0;
	// return e.vr_stick_kind > 0 && e.vr_stick_tug > 0;
	t0 = E(e)->vr_stick_kind > 0.0f;
	if (QI(t0))
	{
		t1 = E(e)->vr_stick_tug > 0.0f;
	}
	return t0 && t1;
}

// vr_axestick.qc:67
float VR_AxeStick_TuggedBy (int e, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_TuggedBy, 2);
	float t0, t1;
	// return VR_AxeStick_Tugging(e) && e.vr_stick_tugger == xPlayer && e.vr_stick_tughand == xHand;
	t0 = qc::VR_AxeStick_Tugging(e);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->vr_stick_tugger.ofs () == xPlayer;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->vr_stick_tughand == xHand;
	}
	return t0 && t1;
}

// vr_axestick.qc:73
void VR_AxeStick_EndTug (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_EndTug, 3);
	float t0;
	int t1 = I(83301); // (read before written on a path: the VM's slot)
	// if(e.vr_stick_tug > 0 && e.vr_stick_tugger != world)
	t0 = E(e)->vr_stick_tug > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(e)->vr_stick_tugger != G->world);
	}
	if (t0 && QF(t1))
	{
		// VR_Hand_Unbusy(e.vr_stick_tugger, e.vr_stick_tughand, VR_HOLD_TUG, "axe tug over");
		qc::VR_Hand_Unbusy(QI(E(e)->vr_stick_tugger.bits ()), E(e)->vr_stick_tughand, G->MOVETYPE_BOUNCE_, QSTR(58309, "axe tug over"));
	}
	// e.vr_stick_tug = 0;
	Ent (e).set (&qfields::vr_stick_tug, 0.0f);
	// };
}

// vr_axestick.qc:82
float VR_AxeStick_InMonster (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_InMonster, 3);
	float t1 = F(83301); // (read before written on a path: the VM's slot)
	float t0;
	// return e.vr_stick_kind == AXESTICK_MODEL || e.vr_stick_kind == AXESTICK_MONSTERBOX;
	t0 = E(e)->vr_stick_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (!QI(t0))
	{
		t1 = E(e)->vr_stick_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	return t0 || t1;
}

// vr_axestick.qc:88
float VR_AxeStick_Kept (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Kept, 2);
	float t0;
	// return VR_AxeStick_IsStuck(e) && cvar_hget(cvarh_vr_embed);
	t0 = qc::VR_AxeStick_IsStuck(e);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed);
	}
	return t0 && F(OFS_RETURN);
}

// vr_axestick.qc:94
float VR_AxeStick_On (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_On, 3);
	float t0, t1;
	// if(e.vr_stick_embed == AXESTICK_POINT)
	if (E(e)->vr_stick_embed == G->TRUE_)
	{
		// return cvar_hget(cvarh_vr_embed);
		return qbi::cvar_hget(G->cvarh_vr_embed);
	}
	// return cvar_hget(cvarh_vr_axestick) && (e.weapon == WID_AXE || cvar_hget(cvarh_vr_embed));
	t0 = qbi::cvar_hget(G->cvarh_vr_axestick);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->weapon == 2.0f || qbi::cvar_hget(G->cvarh_vr_embed);
	}
	return t0 && t1;
}

// vr_axestick.qc:104
float VR_AxeStick_LooseIn (int m, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_LooseIn, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_embed) || xBone < 0)
	t0 = !qbi::cvar_hget(G->cvarh_vr_embed);
	if (t0 || (xBone < 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// return (ragdolllimbs(m, 1) & VR_AgArmor_Bit(xBone)) == 0;
	QBUILTIN(qb::ragdolllimbs, m, 1.0f);
	t0 = F(OFS_RETURN);
	t0 = (float)((int)t0 & (int)qc::VR_AgArmor_Bit(xBone));
	return t0 == 0.0f;
}

// vr_axestick.qc:116
float VR_Throw_PointFirst (int w, int xHost)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_PointFirst, 3);
	float t1 = F(83301); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 rel, line, v0;
	// if(w.classname != "thrown_weapon" || VR_Attach_Embed(w.model, w.weaponinst) != AXESTICK_POINT)
	t0 = QI(QCPP_SNE(E(w)->classname, QSTR(53762, "thrown_weapon")));
	if (!t0)
	{
		F(OFS_RETURN) = qc::VR_Attach_Embed(QI(E(w)->model.bits ()), QI(E(w)->weaponinst.bits ()));
		t1 = F(OFS_RETURN) != G->TRUE_;
	}
	if (QF(t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector rel = w.velocity - xHost.velocity;
	rel = E(w)->velocity - E(xHost)->velocity;
	// vector line = weaponmuzzle(w) - w.origin;
	QSETV(OFS_RETURN, qc::weaponmuzzle(w));
	line = QV(OFS_RETURN) - E(w)->origin;
	// if(vlen(rel) < 1 || vlen(line) < 1)
	t0 = QI(qbi::vlen(rel) < 1.0f);
	if (!t0)
	{
		t1 = qbi::vlen(line) < 1.0f;
	}
	if (QF(t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return (normalize(rel) * normalize(line)) >= cos(cvar_hget(cvarh_vr_embed_sword_angle) * 0.01745329252);
	QSETV(OFS_RETURN, qbi::normalize(rel));
	v0 = QV(OFS_RETURN);
	t0 = QI(qdot(v0, qbi::normalize(line)));
	t0 = QI(QF(t0) >= qbi::cos(qbi::cvar_hget(G->cvarh_vr_embed_sword_angle) * 0.0174532924f));
	return QF(t0);
}

// vr_axestick.qc:136
void VR_AxeStick_Stuck (float xKind, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Stuck, 9);
	float ternary, deep, fell, t0;
	int decapped, blade, host, ternary_77507, ternary_77508, t1;
	// self.vr_stick_model = other.modelindex;
	game::self ().set (&qfields::vr_stick_model, E(G->other)->modelindex);
	// self.vr_stick_lost = 0;
	game::self ().set (&qfields::vr_stick_lost, 0.0f);
	// self.vr_stick_bone = (xKind == AXESTICK_MODEL || xKind == AXESTICK_MONSTERBOX) ? ragdolllimb(other, self.vr_stick_at) : -1;
	if ((xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		t0 = QBUILTINF(qb::ragdolllimb, G->other, E(G->self)->vr_stick_at);
		ternary = t0;
	}
	else
	{
		ternary = -1.0f;
	}
	game::self ().set (&qfields::vr_stick_bone, ternary);
	// self.vr_stick_loose = VR_AxeStick_LooseIn(other, self.vr_stick_bone);
	F(OFS_RETURN) = qc::VR_AxeStick_LooseIn(G->other.ofs (), E(G->self)->vr_stick_bone);
	game::self ().set (&qfields::vr_stick_loose, F(OFS_RETURN));
	// entity decapped = world;
	decapped = G->world.ofs ();
	// if((xKind == AXESTICK_MODEL || xKind == AXESTICK_MONSTERBOX) && self.vr_stick_embed != AXESTICK_POINT && !vr_embed_stabbing &&
	t1 = QI(xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t0 = (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(G->self)->vr_stick_embed != G->TRUE_);
	}
	t0 = t0 && QF(t1);
	t0 = t0 && (!G->vr_embed_stabbing);
	if (QI(t0))
	{
		// VR_Dismember_Thrown(other, self))
		F(OFS_RETURN) = qc::VR_Dismember_Thrown(G->other.ofs (), G->self.ofs ());
	}
	if (t0 && F(OFS_RETURN))
	{
		// decapped = other;
		decapped = G->other.ofs ();
	}
	// if(other != world && other.takedamage && self.throwhit == QVR_THROWHIT_NEVER_HIT &&
	t1 = QI(E(G->other)->takedamage);
	t0 = (G->other != G->world) && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(G->self)->throwhit == G->cVR_OffHand);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// !GetThrownWeaponDisappearOnHit(self))
		t1 = QI(!qc::GetThrownWeaponDisappearOnHit(G->self.ofs ()));
	}
	if (t0 && QF(t1))
	{
		// vr_throw_bladestuck = TRUE; // (blade first: it kills whole unless Quad, combat.qc VR_Gib_Overkill)
		G->vr_throw_bladestuck = G->TRUE_;
		// forcegrabbable_touch();
		qc::forcegrabbable_touch();
		// vr_throw_bladestuck = FALSE;
		G->vr_throw_bladestuck = G->cVR_OffHand;
	}
	// if((xKind == AXESTICK_MODEL || xKind == AXESTICK_MONSTERBOX) && self.vr_stick_embed == AXESTICK_POINT && !vr_embed_stabbing &&
	t1 = QI(xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t0 = (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(G->self)->vr_stick_embed == G->TRUE_);
	}
	t0 = t0 && QF(t1);
	t1 = QI(!G->vr_embed_stabbing);
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		// self.vr_throw_kill > 0 && time - self.vr_throw_kill < 0.5)
		t1 = QI(E(G->self)->vr_throw_kill > 0.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI((G->time - E(G->self)->vr_throw_kill) < 0.5f);
	}
	if (t0 && QF(t1))
	{
		// float deep = max(1, self.vr_stick_bladelen) * max(0, min(100, cvar_hget(cvarh_vr_embed_throw_kill_depth))) * 0.01;
		t0 = qbi::max_(1.0f, E(G->self)->vr_stick_bladelen);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_throw_kill_depth);
		t0 = t0 * qbi::max_(0.0f, qbi::min_(100.0f, F(OFS_RETURN)));
		deep = t0 * 0.00999999978f;
		// self.vr_stick_slide = max(self.vr_stick_slide, deep - self.vr_stick_depth);
		F(OFS_RETURN) = qbi::max_(E(G->self)->vr_stick_slide, deep - E(G->self)->vr_stick_depth);
		game::self ().set (&qfields::vr_stick_slide, F(OFS_RETURN));
		// self.vr_stick_depth + self.vr_stick_slide, self.vr_stick_depth, self.vr_stick_bladelen));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58310, "axestick: %s killed %s: %.1f units in (%.1f by its speed, th..."), E(G->self)->netname.bits (), E(G->other)->classname.bits (), E(G->self)->vr_stick_depth + E(G->self)->vr_stick_slide, E(G->self)->vr_stick_depth, E(G->self)->vr_stick_bladelen));
	}
	// if(decapped != world)
	if (decapped != G->world.ofs ())
	{
		// VR_Decap_After(decapped);
		qc::VR_Decap_After(decapped);
	}
	// if(xKind == AXESTICK_LEVEL && other != world && other.touch && other.solid == SOLID_BSP)
	t0 = (xKind == G->TRUE_) && (G->other != G->world);
	t1 = E(G->other)->touch.num ();
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && QF(t1))
	{
		// entity blade = self, host = other;
		blade = G->self.ofs ();
		host = G->other.ofs ();
		// self = host;
		G->self = Ent (host);
		// other = blade;
		G->other = Ent (blade);
		// self.touch();
		QCALLD(E(G->self)->touch);
		// self = blade;
		G->self = Ent (blade);
		// other = host;
		G->other = Ent (host);
	}
	// self.throwhit = QVR_THROWHIT_HIT;
	game::self ().set (&qfields::throwhit, G->TRUE_);
	// self.vr_stick_by = VR_Throw_Thrower(self); // (its owner; past vr_throw_self_grace who threw it)
	I(OFS_RETURN) = qc::VR_Throw_Thrower(G->self.ofs ());
	game::self ().set (&qfields::vr_stick_by, Ent (I(OFS_RETURN)));
	// self.vr_stick_next = time + AXESTICK_BLEED_TICK;
	game::self ().set (&qfields::vr_stick_next, G->time + G->cVR_Forcegrab_AfterFoe);
	// self.vr_stick_owed = 0;
	game::self ().set (&qfields::vr_stick_owed, 0.0f);
	// self.vr_stick_tug = 0;
	game::self ().set (&qfields::vr_stick_tug, 0.0f);
	// float fell = (self.vr_stick_kind == AXESTICK_OUT);
	fell = E(G->self)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	// if(!fell)
	if (!QI(fell))
	{
		// self.movetype = MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.solid = SOLID_NOT_BUT_TOUCHABLE; // (a hand's grip, a force grab)
		game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.vr_spin = '0 0 0';
		game::self ().set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, t0);
	}
	// if(!vr_embed_stabbing)
	if (!QI(G->vr_embed_stabbing))
	{
		// VR_Highlight_AxeStick(xSpeed);
		qc::VR_Highlight_AxeStick(xSpeed);
	}
	// if(VR_AxeStick_InMonster(self))
	t0 = qc::VR_AxeStick_InMonster(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// VR_SoundVaried(self, CHAN_AUTO, "vr/blade_flesh_in.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(55829, "vr/blade_flesh_in.wav"), 1.0f, G->TRUE_);
		// SpawnBlood(self.vr_stick_at, self.vr_stick_dir * -60, 12);
		qc::SpawnBlood(E(G->self)->vr_stick_at, E(G->self)->vr_stick_dir * -60.0f, 12.0f);
		// else
		// VR_SoundVaried(self, CHAN_AUTO, "player/axhit2.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(53747, "player/axhit2.wav"), 1.0f, G->TRUE_);
		// particle2(self.vr_stick_at, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 12);
		QBUILTIN(qb::particle2, E(G->self)->vr_stick_at, glm::vec3(0.0f, 0.0f, 0.0f), G->cVR_OffHand, 12.0f);
		// if(cvar_hget(cvarh_vr_debug_axestick))
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("axestick: %s %s %s (kind %g) at %.0f u/s, thrown by %s\n", self.netname, fell ? "struck, and fell out of" :
		if (fell != 0.0f)
		{
			ternary_77507 = QSTR(58312, "struck, and fell out of");
			// "stuck in", other == world ? "the level" : other.classname, xKind, xSpeed, self.vr_stick_by.classname));
		}
		else
		{
			ternary_77507 = QSTR(58313, "stuck in");
		}
		if (G->other == G->world)
		{
			ternary_77508 = QSTR(54288, "the level");
		}
		else
		{
			ternary_77508 = E(G->other)->classname.id ();
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58311, "axestick: %s %s %s (kind %g) at %.0f u/s, thrown by %s\n"), E(G->self)->netname.bits (), ternary_77507, ternary_77508, xKind, xSpeed, E(E(G->self)->vr_stick_by)->classname.bits ()));
	}
	// };
}

// vr_axestick.qc:228
void VR_AxeStick_WoundRun (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_WoundRun, 3);
	float t1 = F(77503); // (read before written on a path: the VM's slot)
	float strength, t0;
	int h;
	// entity h = e.vr_stick_ent;
	h = E(e)->vr_stick_ent.ofs ();
	// float strength = cvar_hget(cvarh_vr_embed_wound_stream);
	strength = qbi::cvar_hget(G->cvarh_vr_embed_wound_stream);
	// if(strength > 0 && cvar_hget(cvarh_vr_embed) && VR_AxeStick_InMonster(e) && h.health > 0 && (!VR_Dummy_Clean(h) || cvar_hget(cvarh_vr_dummy_streams)))
	t0 = (strength > 0.0f && qbi::cvar_hget(G->cvarh_vr_embed)) && qc::VR_AxeStick_InMonster(e);
	if (QI(t0))
	{
		t1 = E(h)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !qc::VR_Dummy_Clean(h) || qbi::cvar_hget(G->cvarh_vr_dummy_streams);
	}
	if (t0 && t1)
	{
		// if(time >= e.vr_stick_runs)
		if (!(G->time >= E(e)->vr_stick_runs)) goto s249916;
		// e.vr_stick_runs = time + 0.25;
		Ent (e).set (&qfields::vr_stick_runs, G->time + 0.25f);
		// bladewound(e, h, e.vr_stick_at, e.vr_stick_dir, strength);
		QBUILTIN(qb::bladewound, e, h, E(e)->vr_stick_at, E(e)->vr_stick_dir, strength);
		// vr_embed_woundruns = vr_embed_woundruns + 1;
		G->vr_embed_woundruns = G->vr_embed_woundruns + 1.0f;
		// };
		return;
	}
	// else if(e.vr_stick_runs)
	if (E(e)->vr_stick_runs != 0.0f)
	{
		// e.vr_stick_runs = 0;
		Ent (e).set (&qfields::vr_stick_runs, 0.0f);
		// bladewound(e, world, '0 0 0', '0 0 0', 0);
		QBUILTIN(qb::bladewound, e, G->world, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
	}
	// };
s249916:
}

// vr_axestick.qc:249
void VR_AxeStick_Free (int e, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Free, 3);
	float t0;
	// if(e.vr_stick_runs)
	if (E(e)->vr_stick_runs != 0.0f)
	{
		// e.vr_stick_runs = 0;
		Ent (e).set (&qfields::vr_stick_runs, 0.0f);
		// bladewound(e, world, '0 0 0', '0 0 0', 0);
		QBUILTIN(qb::bladewound, e, G->world, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
	}
	// e.vr_stick_kind = AXESTICK_OUT;
	Ent (e).set (&qfields::vr_stick_kind, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// e.vr_stick_ent = world;
	Ent (e).set (&qfields::vr_stick_ent, G->world);
	// e.vr_stick_ofs = '0 0 0'; // (the engine's; named here so that the compiler keeps them)
	Ent (e).set (&qfields::vr_stick_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_stick_ang = '0 0 0';
	Ent (e).set (&qfields::vr_stick_ang, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_stick_anchor = '0 0 0';
	Ent (e).set (&qfields::vr_stick_anchor, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_stick_edge = 0;
	Ent (e).set (&qfields::vr_stick_edge, 0.0f);
	// e.vr_stick_vel = '0 0 0';
	Ent (e).set (&qfields::vr_stick_vel, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_stick_spin = '0 0 0';
	Ent (e).set (&qfields::vr_stick_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.vr_stick_wiggle = 0;
	Ent (e).set (&qfields::vr_stick_wiggle, 0.0f);
	// e.vr_stick_embed = 0;
	Ent (e).set (&qfields::vr_stick_embed, 0.0f);
	// e.vr_stick_depth = 0;
	Ent (e).set (&qfields::vr_stick_depth, 0.0f);
	// e.vr_stick_sag = 0;
	Ent (e).set (&qfields::vr_stick_sag, 0.0f);
	// e.vr_stick_sagv = 0;
	Ent (e).set (&qfields::vr_stick_sagv, 0.0f);
	// VR_AxeStick_EndTug(e);
	qc::VR_AxeStick_EndTug(e);
	// e.movetype = MOVETYPE_TOSS;
	Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (e).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// e.throwhit = QVR_THROWHIT_HIT; // (no blow when it lands)
	Ent (e).set (&qfields::throwhit, G->TRUE_);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t0 = E(e)->flags - (float)((int)E(e)->flags & (int)G->FL_ONGROUND_);
	Ent (e).set (&qfields::flags, t0);
	// e.velocity = xVel;
	Ent (e).set (&qfields::velocity, xVel);
	// e.vr_spin = '0 0 0';
	Ent (e).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(e, e.origin);
	QBUILTIN(qb::setorigin, e, E(e)->origin);
	// };
}

// vr_axestick.qc:280
void VR_AxeStick_PulledOut (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_PulledOut, 2);
	float t0;
	int ternary;
	// if(VR_AxeStick_InMonster(e))
	t0 = qc::VR_AxeStick_InMonster(e) != 0.0f;
	if (QI(t0))
	{
		// SpawnBlood(e.vr_stick_at, e.vr_stick_dir * -120, 20);
		qc::SpawnBlood(E(e)->vr_stick_at, E(e)->vr_stick_dir * -120.0f, 20.0f);
		// VR_SoundVaried(e, CHAN_AUTO, "vr/blade_flesh_out.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried(e, G->cVR_OffHand, QSTR(58314, "vr/blade_flesh_out.wav"), 1.0f, G->TRUE_);
		// else
		// particle2(e.vr_stick_at, e.vr_stick_dir * -20, QVR_PARTICLE_PRESET_BULLETPUFF, 8);
	}
	else
	{
		QBUILTIN(qb::particle2, E(e)->vr_stick_at, E(e)->vr_stick_dir * -20.0f, G->cVR_OffHand, 8.0f);
		// if(cvar_hget(cvarh_vr_debug_axestick))
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("axestick: %s pulled out of %s\n", e.netname, e.vr_stick_ent == world ? "the level" :
		if (E(e)->vr_stick_ent == G->world)
		{
			ternary = QSTR(54288, "the level");
			// e.vr_stick_ent.classname));
		}
		else
		{
			ternary = E(E(e)->vr_stick_ent)->classname.id ();
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58315, "axestick: %s pulled out of %s\n"), E(e)->netname.bits (), ternary));
	}
	// };
}

// vr_axestick.qc:299
void VR_AxeStick_Fall (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Fall, 2);
	int h, ternary;
	glm::vec3 v;
	bool t0;
	// if(VR_Embed_Held(e))
	t0 = qc::VR_Embed_Held(e) != 0.0f;
	if (t0)
	{
		// VR_Embed_Free(e, "what it is in let go of it"); // (the hand has it back)
		qc::VR_Embed_Free(e, QSTR(58316, "what it is in let go of it"));
		// return;
		return;
	}
	// entity h = e.vr_stick_ent;
	h = E(e)->vr_stick_ent.ofs ();
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("axestick: %s falls out of %s (its health %g)\n", e.netname, h == world ? "the level" : h.classname,
		if (h == G->world.ofs ())
		{
			ternary = QSTR(54288, "the level");
		}
		else
		{
			ternary = E(h)->classname.id ();
			// h.health));
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58317, "axestick: %s falls out of %s (its health %g)\n"), E(e)->netname.bits (), ternary, E(h)->health));
	}
	// vector v = '0 0 0';
	v = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(h != world && h.modelindex == e.vr_stick_model)
	if (h != G->world.ofs () && E(h)->modelindex == E(e)->vr_stick_model)
	{
		// v = h.velocity;
		v = E(h)->velocity;
	}
	// setorigin(e, e.origin - e.vr_stick_dir * 2); // (its edge out of the surface)
	QBUILTIN(qb::setorigin, e, E(e)->origin - (E(e)->vr_stick_dir * 2.0f));
	// VR_AxeStick_Free(e, v - e.vr_stick_dir * 40);
	qc::VR_AxeStick_Free(e, v - (E(e)->vr_stick_dir * 40.0f));
	// };
}

// vr_axestick.qc:322
void VR_AxeStick_Tug (int e, int xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Tug, 4);
	int t0;
	// e.vr_stick_tugstart = time;
	Ent (e).set (&qfields::vr_stick_tugstart, G->time);
	// e.vr_stick_tug = time + max(0, cvar_hget(cvarh_vr_axestick_tug));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_axestick_tug);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	Ent (e).set (&qfields::vr_stick_tug, G->time + F(OFS_RETURN));
	// e.vr_stick_tugger = xPlayer;
	Ent (e).set (&qfields::vr_stick_tugger, Ent (xPlayer));
	// e.vr_stick_tughand = xHand;
	Ent (e).set (&qfields::vr_stick_tughand, xHand);
	// VR_Hand_Busy(xPlayer, xHand, VR_HOLD_TUG, e, "axe tug");
	qc::VR_Hand_Busy(xPlayer, xHand, G->MOVETYPE_BOUNCE_, e, QSTR(58318, "axe tug"));
	// haptic(xHand, 0.0, max(0.05, e.vr_stick_tug - time), 40, 0.8);
	F(OFS_RETURN) = qbi::max_(0.0500000007f, E(e)->vr_stick_tug - G->time);
	QBUILTIN(qb::haptic, xHand, 0.0f, F(OFS_RETURN), 40.0f, 0.800000012f);
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("axestick: %s tugged by a force grab (%.2f s)\n", e.netname, e.vr_stick_tug - time));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58319, "axestick: %s tugged by a force grab (%.2f s)\n"), E(e)->netname.bits (), E(e)->vr_stick_tug - G->time));
	}
	// };
}

// vr_axestick.qc:339
float VR_AxeStick_BoneCut (int m, float xBone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_BoneCut, 4);
	float t0, t1;
	// if(m == world || xBone < 0)
	if ((m == G->world.ofs ()) || (xBone < 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(ragdolllimbs(m, 2) & VR_AgArmor_Bit(xBone))
	QBUILTIN(qb::ragdolllimbs, m, 2.0f);
	t0 = F(OFS_RETURN);
	t0 = (float)((int)t0 & (int)qc::VR_AgArmor_Bit(xBone));
	if (t0 != 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return m.vr_headless && (ragdolllimbs(m, 1) & VR_AgArmor_Bit(xBone));
	t0 = E(m)->vr_headless;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		QBUILTIN(qb::ragdolllimbs, m, 1.0f);
		t1 = F(OFS_RETURN);
		t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit(xBone));
	}
	return t0 && t1;
}

// vr_axestick.qc:352
void VR_AxeStick_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Think, 3);
	float t1 = F(77510); // (read before written on a path: the VM's slot)
	float t2 = F(83302); // (read before written on a path: the VM's slot)
	float t3 = F(83303); // (read before written on a path: the VM's slot)
	float k, hand, rate, dmg, before, t0;
	int h, axe, p, by, pain;
	glm::vec3 v0;
	// entity h = self.vr_stick_ent;
	h = E(G->self)->vr_stick_ent.ofs ();
	// if(!VR_AxeStick_On(self) ||
	t0 = !qc::VR_AxeStick_On(G->self.ofs ());
	if (!QI(t0))
	{
		// (h != world && (h.modelindex != self.vr_stick_model || h.model == string_null)) ||
		t1 = h != G->world.ofs ();
		if (QI(t1))
		{
			t3 = E(G->self)->vr_stick_model;
			t2 = E(h)->modelindex != t3 || QCPP_SEQ(E(h)->model, G->string_null);
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// ((self.vr_stick_lost > 0) && (time - self.vr_stick_lost >= VR_STICK_LOST_GRACE)) ||
		t1 = E(G->self)->vr_stick_lost > 0.0f;
		if (QI(t1))
		{
			t2 = (G->time - E(G->self)->vr_stick_lost) >= G->VR_SWISH_LEAST_;
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (self.vr_stick_kind == AXESTICK_PROP && h.classname == "vr_crate_broken") ||
		t1 = E(G->self)->vr_stick_kind == G->VR_ATT_DAGGER_;
		if (QI(t1))
		{
			t2 = QCPP_SEQ(E(h)->classname, QSTR(55118, "vr_crate_broken"));
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (cvar_hget(cvarh_vr_embed) && VR_AxeStick_InMonster(self) && VR_AxeStick_BoneCut(h, self.vr_stick_bone)) ||
		t1 = qbi::cvar_hget(G->cvarh_vr_embed);
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			F(OFS_RETURN) = qc::VR_AxeStick_InMonster(G->self.ofs ());
		}
		t1 = (t1 && F(OFS_RETURN)) && qc::VR_AxeStick_BoneCut(h, E(G->self)->vr_stick_bone);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// (!cvar_hget(cvarh_vr_embed) && VR_AxeStick_InMonster(self) && (h.health <= 0 || h.solid == SOLID_NOT)))
		t1 = (!qbi::cvar_hget(G->cvarh_vr_embed) && qc::VR_AxeStick_InMonster(G->self.ofs ())) && (E(h)->health <= 0.0f || E(h)->solid == G->cVR_OffHand);
	}
	if (t0 || t1)
	{
		// VR_AxeStick_Fall(self);
		qc::VR_AxeStick_Fall(G->self.ofs ());
		// return;
		return;
	}
	// if(VR_Embed_Held(self) && VR_Embed_HoldThink())
	t0 = qc::VR_Embed_Held(G->self.ofs ());
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		F(OFS_RETURN) = qc::VR_Embed_HoldThink();
	}
	if (t0 && F(OFS_RETURN))
	{
		// return; // (out, in the hand)
		return;
	}
	// VR_AxeStick_WoundRun(self);
	qc::VR_AxeStick_WoundRun(G->self.ofs ());
	// if(self.vr_stick_tug)
	if (E(G->self)->vr_stick_tug != 0.0f)
	{
		// if(time < self.vr_stick_tug)
		if (G->time < E(G->self)->vr_stick_tug)
		{
			// float k = (time - self.vr_stick_tugstart) / max(0.01, self.vr_stick_tug - self.vr_stick_tugstart);
			t0 = G->time - E(G->self)->vr_stick_tugstart;
			k = t0 / qbi::max_(0.00999999978f, E(G->self)->vr_stick_tug - E(G->self)->vr_stick_tugstart);
			// self.vr_stick_wiggle = sin((time - self.vr_stick_tugstart) * 75) * (3 + 7 * k);
			F(OFS_RETURN) = qbi::sin((G->time - E(G->self)->vr_stick_tugstart) * 75.0f);
			game::self ().set (&qfields::vr_stick_wiggle, F(OFS_RETURN) * (3.0f + (7.0f * k)));
			// return;
			return;
		}
		// entity axe = self;
		axe = G->self.ofs ();
		// entity p = self.vr_stick_tugger;
		p = E(G->self)->vr_stick_tugger.ofs ();
		// float hand = self.vr_stick_tughand;
		hand = E(G->self)->vr_stick_tughand;
		// VR_AxeStick_PulledOut(axe);
		qc::VR_AxeStick_PulledOut(axe);
		// VR_AxeStick_Free(axe, '0 0 0');
		qc::VR_AxeStick_Free(axe, glm::vec3(0.0f, 0.0f, 0.0f));
		// if(p.classname == "player" && p.health > 0 && VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED))
		if ((QCPP_SEQ(E(p)->classname, QSTR(53483, "player")) && E(p)->health > 0.0f) && qc::VR_Hand_Free(p, hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
		{
			// self = p;
			G->self = Ent (p);
			// VR_Forcegrab_Launch(axe, hand);
			qc::VR_Forcegrab_Launch(axe, hand);
			// VR_Forcegrab_SetPulled(hand, axe);
			qc::VR_Forcegrab_SetPulled(hand, axe);
			// self = axe;
			G->self = Ent (axe);
		}
		// return;
		return;
	}
	// float rate = cvar_hget(cvarh_vr_axestick_bleed);
	rate = qbi::cvar_hget(G->cvarh_vr_axestick_bleed);
	// if(VR_AxeStick_InMonster(self) && h.health > 0 && time >= self.vr_stick_next)
	t0 = qc::VR_AxeStick_InMonster(G->self.ofs ());
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(h)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = G->time >= E(G->self)->vr_stick_next;
	}
	if (t0 && t1)
	{
		// self.vr_stick_next = max(self.vr_stick_next + AXESTICK_BLEED_TICK, time); // (its cadence kept: the rate exact)
		F(OFS_RETURN) = qbi::max_(E(G->self)->vr_stick_next + G->cVR_Forcegrab_AfterFoe, G->time);
		game::self ().set (&qfields::vr_stick_next, F(OFS_RETURN));
		// self.vr_stick_owed = self.vr_stick_owed + max(0, rate) * AXESTICK_BLEED_TICK;
		t0 = E(G->self)->vr_stick_owed;
		t0 = t0 + (qbi::max_(0.0f, rate) * G->cVR_Forcegrab_AfterFoe);
		game::self ().set (&qfields::vr_stick_owed, t0);
		// float dmg = floor(self.vr_stick_owed);
		dmg = qbi::floor(E(G->self)->vr_stick_owed);
		// if(dmg >= 1 && h.takedamage)
		if ((dmg >= 1.0f) && E(h)->takedamage)
		{
			// self.vr_stick_owed = self.vr_stick_owed - dmg;
			t1 = QF(QCPP_ADDRESS(G->self, fld::vr_stick_owed, 250311));
			QCPP_STOREP(QI(t1), QI(E(G->self)->vr_stick_owed - dmg));
			// SpawnBlood(self.vr_stick_at - self.vr_stick_dir * 2, self.vr_stick_dir * -40 - '0 0 20', rate * 2);
			v0 = E(G->self)->vr_stick_at - (E(G->self)->vr_stick_dir * 2.0f);
			qc::SpawnBlood(v0, (E(G->self)->vr_stick_dir * -40.0f) - glm::vec3(0.0f, 0.0f, 20.0f), rate * 2.0f);
			// entity by = self.vr_stick_by;
			by = E(G->self)->vr_stick_by.ofs ();
			// if(by == world || by.classname != "player")
			if (by == G->world.ofs () || QCPP_SNE(E(by)->classname, QSTR(53483, "player")))
			{
				// by = self; // (the thrower gone)
				by = G->self.ofs ();
			}
			// float before = h.health;
			before = E(h)->health;
			// void(entity attacker, float damage) pain = h.th_pain;
			pain = E(h)->th_pain.num ();
			// h.th_pain = SUB_NullPain;
			Ent (h).set (&qfields::th_pain, G->SUB_NullPain);
			// VR_Hit_Begin(QVR_HITKIND_BLEED, -1, self.vr_stick_at, self.vr_stick_dir);
			qc::VR_Hit_Begin(G->AID_PLASMA_, -1.0f, E(G->self)->vr_stick_at, E(G->self)->vr_stick_dir);
			// T_Damage(h, self, by, dmg);
			qc::T_Damage(h, G->self.ofs (), by, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End();
			// if(h.th_pain == SUB_NullPain)
			if (E(h)->th_pain == G->SUB_NullPain)
			{
				// h.th_pain = pain;
				Ent (h).set (&qfields::th_pain, game::Fn (pain));
			}
			// if(cvar_hget(cvarh_vr_debug_axestick))
			t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
			if (QI(t0))
			{
				// h.classname, time, before, h.health, rate, by.classname));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58320, "axestick: %s bleeds %s at %.2f s: health %g -> %g (%g a seco..."), E(G->self)->netname.bits (), E(h)->classname.bits (), G->time, before, E(h)->health, rate, E(by)->classname.bits ()));
			}
			// };
		}
	}
}

// vr_axestick.qc:442
float VR_AxeStick_Plate (glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Plate, 3);
	const Ent self = game::self ();
	float t1 = F(83301); // (read before written on a path: the VM's slot)
	float piece, t0;
	// if(other.vr_ar_type <= 0 || !other.vr_ar_mask)
	if (E(G->other)->vr_ar_type <= 0.0f || !E(G->other)->vr_ar_mask)
	{
		// return FALSE;
		return 0.0f;
	}
	// float piece = VR_AgArmor_PieceAt(other, xAt); // (QVR_ARMOR_PIECE_AT: a blade has no shot's line)
	piece = qc::VR_AgArmor_PieceAt(G->other.ofs (), xAt);
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("axestick: %s at %s's piece %g\n", self.netname, other.classname, piece));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58321, "axestick: %s at %s's piece %g\n"), self->netname.bits (), E(G->other)->classname.bits (), piece));
	}
	// if(piece < 0 || piece >= VR_AR_SLOTS || !VR_AgArmor_On(other, piece))
	t1 = piece >= G->VR_GRAB_AMMO_POUCH_;
	if (((piece < 0.0f) || t1) || !qc::VR_AgArmor_On(G->other.ofs (), piece))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AgArmor_HitFx(other, xAt, xDir * -1, 10);
	qc::VR_AgArmor_HitFx(G->other.ofs (), xAt, xDir * -1.0f, 10.0f);
	// VR_SoundVaried(self, CHAN_AUTO, "player/axhit2.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->self.ofs (), G->cVR_OffHand, QSTR(53747, "player/axhit2.wav"), 1.0f, G->TRUE_);
	// if(cvar_hget(cvarh_vr_debug_axestick))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("axestick: %s rings off %s's plate %g\n", self.netname, other.classname, piece));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58322, "axestick: %s rings off %s's plate %g\n"), self->netname.bits (), E(G->other)->classname.bits (), piece));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_axestick.qc:468
void VR_AxeStick_CutPrepare (int e, float xTakes)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_CutPrepare, 2);
	float t0;
	int w;
	// if(!cvar_hget(cvarh_vr_embed))
	t0 = qbi::cvar_hget(G->cvarh_vr_embed);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
	w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(w.vr_stick_ent == e && VR_AxeStick_InMonster(w))
		t0 = E(w)->vr_stick_ent.ofs () == e;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_AxeStick_InMonster(w);
		}
		if (t0 && F(OFS_RETURN))
		{
			// if(w.vr_stick_bone >= 0 && (xTakes & VR_AgArmor_Bit(w.vr_stick_bone)))
			if (E(w)->vr_stick_bone >= 0.0f && (float)((int)xTakes & (int)qc::VR_AgArmor_Bit(E(w)->vr_stick_bone)))
			{
				// w.vr_stick_cutmark = time;
				Ent (w).set (&qfields::vr_stick_cutmark, G->time);
			}
			// if(cvar_hget(cvarh_vr_debug_axestick))
			t0 = qbi::cvar_hget(G->cvarh_vr_debug_axestick) != 0.0f;
			if (QI(t0))
			{
				// dprint(sprintf("axestick: %s on bone %g, the cut takes %g\n", w.netname, w.vr_stick_bone, xTakes));
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58323, "axestick: %s on bone %g, the cut takes %g\n"), E(w)->netname.bits (), E(w)->vr_stick_bone, xTakes));
			}
			// }
		}
		w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// };
}

// vr_axestick.qc:490
void VR_AxeStick_CutDone (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_CutDone, 4);
	float t1 = F(83301); // (read before written on a path: the VM's slot)
	int w, t0;
	// e.vr_stick_cutat = time; // (a hand's blow that cut it went through: VR_Embed_Try)
	Ent (e).set (&qfields::vr_stick_cutat, G->time);
	// if(!cvar_hget(cvarh_vr_embed))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_embed));
	if (!t0)
	{
		// return;
		return;
	}
	// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
	w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!w) break;
		// if(w.vr_stick_ent == e && VR_AxeStick_InMonster(w) && w.vr_stick_cutmark == time)
		t0 = QI(E(w)->vr_stick_ent.ofs () == e);
		if (t0)
		{
			F(OFS_RETURN) = qc::VR_AxeStick_InMonster(w);
		}
		t0 = QI(QF(t0) && F(OFS_RETURN));
		if (t0)
		{
			t1 = E(w)->vr_stick_cutmark == G->time;
		}
		if (QF(t0) && t1)
		{
			// VR_AxeStick_Fall(w);
			qc::VR_AxeStick_Fall(w);
		}
		// }
		w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// };
}

// vr_axestick.qc:507
glm::vec3 VR_AxeStick_Turn (glm::vec3 v, glm::vec3 k, float deg)
{
	const FnFrame frame (fnum::VR_AxeStick_Turn, 2);
	float c, s;
	glm::vec3 kv, v0;
	// float c = cos(deg * (3.14159265 / 180));
	c = qbi::cos(deg * 0.0174532924f);
	// float s = sin(deg * (3.14159265 / 180));
	s = qbi::sin(deg * 0.0174532924f);
	// kv_x = k_y * v_z - k_z * v_y;
	kv.x = (k.y * v.z) - (k.z * v.y);
	// kv_y = k_z * v_x - k_x * v_z;
	kv.y = (k.z * v.x) - (k.x * v.z);
	// kv_z = k_x * v_y - k_y * v_x;
	kv.z = (k.x * v.y) - (k.y * v.x);
	// return v * c + kv * s + k * ((k * v) * (1 - c));
	v0 = (v * c) + (kv * s);
	return v0 + (k * (qdot(k, v) * (1.0f - c)));
}

// vr_axestick.qc:519
glm::vec3 VR_AxeStick_Angles (glm::vec3 fw, glm::vec3 up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Angles, 2);
	float roll;
	glm::vec3 a, c;
	// vector a = vectoangles(fw);
	a = QBUILTINV(qb::vectoangles, fw);
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// a_z = 0;
	a.z = 0.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// c_x = v_up_y * up_z - v_up_z * up_y;
	c.x = (G->v_up.y * up.z) - (G->v_up.z * up.y);
	// c_y = v_up_z * up_x - v_up_x * up_z;
	c.y = (G->v_up.z * up.x) - (G->v_up.x * up.z);
	// c_z = v_up_x * up_y - v_up_y * up_x;
	c.z = (G->v_up.x * up.y) - (G->v_up.y * up.x);
	// float roll = atan2(c * fw, v_up * up) * (180 / 3.14159265);
	roll = QBUILTINF(qb::atan2, qdot(c, fw), qdot(G->v_up, up)) * 57.2957764f;
	// a_z = roll;
	a.z = roll;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// if(v_up * up < 0.999)
	if (qdot(G->v_up, up) < 0.999000013f)
	{
		// a_z = -roll; // (the other way round)
		a.z = 0.0f - roll;
	}
	// return a;
	return a;
}

// vr_axestick.qc:540
int VR_AxeStick_Nearest (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AxeStick_Nearest, 6);
	float bestDist, t0;
	int best, e;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(VR_AxeStick_IsStuck(e) && vlen(e.origin - xAt) < bestDist)
		t0 = qc::VR_AxeStick_IsStuck(e);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = qbi::vlen(E(e)->origin - xAt) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - xAt);
			bestDist = qbi::vlen(E(e)->origin - xAt);
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// return best;
	return best;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Blade_Jumped ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Blade_Jumped (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_AxeStick_IsStuck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_IsStuck (I(OFS_PARM0));
}
void VR_AxeStick_Tugging ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_Tugging (I(OFS_PARM0));
}
void VR_AxeStick_TuggedBy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_TuggedBy (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_AxeStick_EndTug ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_EndTug (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AxeStick_InMonster ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_InMonster (I(OFS_PARM0));
}
void VR_AxeStick_Kept ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_Kept (I(OFS_PARM0));
}
void VR_AxeStick_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_On (I(OFS_PARM0));
}
void VR_AxeStick_LooseIn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_LooseIn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Throw_PointFirst ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Throw_PointFirst (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_AxeStick_Stuck ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_Stuck (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AxeStick_WoundRun ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_WoundRun (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AxeStick_Free ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_Free (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AxeStick_PulledOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_PulledOut (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AxeStick_Fall ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_Fall (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AxeStick_Tug ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_Tug (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AxeStick_BoneCut ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_BoneCut (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_AxeStick_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_Think ();
	QCPP_DONEG();
}
void VR_AxeStick_Plate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AxeStick_Plate (QV(OFS_PARM0), QV(OFS_PARM1));
}
void VR_AxeStick_CutPrepare ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_CutPrepare (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AxeStick_CutDone ()
{
	float *const qg = qcvm->globals;
	qc::VR_AxeStick_CutDone (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AxeStick_Turn ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AxeStick_Turn (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_AxeStick_Angles ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AxeStick_Angles (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_AxeStick_Nearest ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AxeStick_Nearest (QV(OFS_PARM0));
}
} // namespace qct
