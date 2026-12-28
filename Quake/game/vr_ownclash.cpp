// vr_ownclash.cpp -- the game code of QuakeC's vr_ownclash.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ownclash.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
constexpr int mh_pp = 6507;
} // namespace g
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Clash_MatOf = 20259;
constexpr int VR_Clash_MatOfWid = 20260;
constexpr int VR_Clash_MatName = 20261;
constexpr int VR_Clash_Row = 20262;
constexpr int VR_Clash_Fx = 20263;
constexpr int VR_Clash_On = 20264;
constexpr int VR_Clash_Radius = 20265;
constexpr int VR_Clash_Lines = 20266;
constexpr int VR_Clash_Frame = 20267;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm and_a_tink {71899}; // " and a tink"
constexpr game::StrImm blade {71895}; // "blade"
constexpr game::StrImm clash_s_met_s_at_v {71896}; // "clash: %s met %s at %v, %.2f m/s: under %.2f, none\n"
constexpr game::StrImm clash_s_on_s_at_v {71897}; // "clash: %s on %s at %v, %.2f m/s: sparks %.0f, "
constexpr game::StrImm crowbar {57739}; // "crowbar"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gun {54508}; // "gun"
constexpr game::StrImm hand {57368}; // "hand"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm sound_s_2f_s_nl {71898}; // "sound %s (%.2f)%s\n"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm wood {54303}; // "wood"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ownclash.qc:56
float VR_Clash_MatOf (float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_MatOf);
	if ((xThing == qk::VR_MTHING_SWORD) || (xThing == qk::VR_MTHING_AXE) || (xThing == qk::VR_MTHING_SAW))
	{
		return qk::VR_CLASH_BLADE;
	}
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		return qk::VR_CLASH_STEEL;
	}
	if (xThing == qk::VR_MTHING_GUN)
	{
		return qk::VR_CLASH_GUN;
	}
	if (xThing == qk::VR_MTHING_CLUB)
	{
		return qk::VR_CLASH_WOOD;
	}
	return qk::VR_CLASH_HAND;
}

// vr_ownclash.qc:78
float VR_Clash_MatOfWid (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_MatOfWid);
	// if(xWid == WID_SWORD || xWid == WID_AXE || xWid == WID_MJOLNIR || xWid == WID_SUPERAXE || xWid == WID_CHAINSAW)
	if ((xWid == WID_SWORD) || (xWid == WID_AXE) || (xWid == WID_MJOLNIR) || (xWid == 18.0f) || (xWid == WID_CHAINSAW))
	{
		return qk::VR_CLASH_BLADE;
	}
	if (xWid == WID_CROWBAR)
	{
		return qk::VR_CLASH_STEEL;
	}
	if ((xWid < 0.0f) || (xWid == WID_FIST))
	{
		return qk::VR_CLASH_HAND;
	}
	return qk::VR_CLASH_GUN;
}

// vr_ownclash.qc:95
game::Str VR_Clash_MatName (float xMat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_MatName);
	if (xMat == qk::VR_CLASH_BLADE)
	{
		return qstr::blade;
	}
	if (xMat == qk::VR_CLASH_STEEL)
	{
		return qstr::crowbar;
	}
	if (xMat == qk::VR_CLASH_GUN)
	{
		return qstr::gun;
	}
	if (xMat == qk::VR_CLASH_WOOD)
	{
		return qstr::wood;
	}
	return qstr::hand;
}

// vr_ownclash.qc:105
void VR_Clash_Row (float xA, float xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Row);
	float lo = qbi::min_ (xA, xB);
	float hi = qbi::max_ (xA, xB);
	G->vr_clash_rtink = 0.0f;
	// vr_clash_rmat = VR_MAT_METAL;
	G->vr_clash_rmat = 3.0f;
	// vr_clash_rslot = VR_IMPACT_SOUND;
	G->vr_clash_rslot = 0.0f;
	if (hi == qk::VR_CLASH_WOOD)
	{
		// a wooden thud
		G->vr_clash_rsparks = 0.0f;
		// vr_clash_rmat = VR_MAT_WOOD;
		G->vr_clash_rmat = 4.0f;
		// vr_clash_rkind = VR_HIT_BLOW;
		G->vr_clash_rkind = 5.0f;
		// vr_clash_rslot = VR_IMPACT_LAYER;
		G->vr_clash_rslot = 1.0f;
		G->vr_clash_rvol = 0.800000012f;
		return;
	}
	if (lo == qk::VR_CLASH_HAND)
	{
		// a hand on a weapon: the clank at half (VR_AG_BladeContact's, as it was)
		G->vr_clash_rsparks = 0.0f;
		// vr_clash_rkind = VR_HIT_BASH;
		G->vr_clash_rkind = 9.0f;
		G->vr_clash_rvol = 0.5f;
		return;
	}
	if ((lo == qk::VR_CLASH_BLADE) && (hi == qk::VR_CLASH_BLADE))
	{
		// blade on blade: sparks, the clang, a tink
		G->vr_clash_rsparks = 1.0f;
		// vr_clash_rkind = VR_HIT_BLADE;
		G->vr_clash_rkind = 6.0f;
		G->vr_clash_rvol = 1.0f;
		G->vr_clash_rtink = 1.0f;
		return;
	}
	if ((lo == qk::VR_CLASH_BLADE) && (hi == qk::VR_CLASH_STEEL))
	{
		G->vr_clash_rsparks = 0.699999988f;
		// vr_clash_rkind = VR_HIT_BLADE;
		G->vr_clash_rkind = 6.0f;
		G->vr_clash_rvol = 0.899999976f;
		return;
	}
	if ((lo == qk::VR_CLASH_STEEL) && (hi == qk::VR_CLASH_STEEL))
	{
		G->vr_clash_rsparks = 0.5f;
		// vr_clash_rkind = VR_HIT_BASH;
		G->vr_clash_rkind = 9.0f;
		G->vr_clash_rvol = 0.899999976f;
		return;
	}
	if ((hi == qk::VR_CLASH_GUN) && (lo != qk::VR_CLASH_GUN))
	{
		// a blade or the crowbar on a gun: fewer sparks, the clank
		G->vr_clash_rsparks = 0.349999994f;
		// vr_clash_rkind = VR_HIT_BASH;
		G->vr_clash_rkind = 9.0f;
		G->vr_clash_rvol = 0.800000012f;
		return;
	}
	// gun on gun: a dull light metal knock (armour's), no sparks
	G->vr_clash_rsparks = 0.0f;
	// vr_clash_rmat = VR_MAT_ARMOUR;
	G->vr_clash_rmat = 6.0f;
	// vr_clash_rkind = VR_HIT_BLOW;
	G->vr_clash_rkind = 5.0f;
	// vr_clash_rslot = VR_IMPACT_OVER;
	G->vr_clash_rslot = 2.0f;
	G->vr_clash_rvol = 0.800000012f;
}

// vr_ownclash.qc:164
float VR_Clash_Fx (Ent xSrc, float xA, float xB, glm::vec3 xAt, glm::vec3 xDir, float xAmount, float xVol, float xMost)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Fx);
	qc::VR_Clash_Row (xA, xB);
	float left = xAmount * G->vr_clash_rsparks;
	float sent = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < xMost) && (left > 0.5f))
	{
		float a = qbi::min_ (20.0f, left);
		glm::vec3 d = xDir;
		if ((float)((int)i & (int)1.0f) != 0.0f)
		{
			d.x = 0.0f - d.x;
			d.y = 0.0f - d.y;
		}
		// impact(VR_MAT_METAL, VR_HIT_BLOW, xAt, d, a);
		bi::impact (3.0f, 5.0f, xAt, d, a);
		sent = sent + a;
		left = left - a;
		i = i + 1.0f;
	}
	G->vr_clash_snd = game::Str (bi::impactsound (G->vr_clash_rmat, G->vr_clash_rkind, G->vr_clash_rslot).id ());
	float vol = qbi::min_ (1.0f, xVol * G->vr_clash_rvol);
	if (QCPP_SNE (G->vr_clash_snd, qstr::empty) && (vol > 0.0f))
	{
		qc::sound (xSrc, qk::CHAN_AUTO, G->vr_clash_snd, vol, qk::ATTN_NORM);
	}
	if (G->vr_clash_rtink && (vol > 0.0f))
	{
		qc::sound (xSrc, qk::CHAN_AUTO, qstr::weapons_tink1_wav, qbi::min_ (1.0f, vol * 0.699999988f), qk::ATTN_NORM);
	}
	return sent;
}

// vr_ownclash.qc:197
float VR_Clash_On (float xMat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_On);
	if (xMat == qk::VR_CLASH_GUN)
	{
		return float (qbi::cvar_hget (G->cvarh_vr_clash_ranged) != 0.0f);
	}
	if (xMat == qk::VR_CLASH_HAND)
	{
		return 0.0f;
	}
	return float (qbi::cvar_hget (G->cvarh_vr_clash_melee) != 0.0f);
}

// vr_ownclash.qc:211
float VR_Clash_Radius (float xMat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Radius);
	float ternary;
	if ((xMat == qk::VR_CLASH_GUN) || (xMat == qk::VR_CLASH_WOOD))
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_ownclash.qc:221
void VR_Clash_Lines ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Lines);
	glm::vec3 a0 = QV (OFS_PARM0);
	glm::vec3 a1 = QV (OFS_PARM1);
	glm::vec3 c0 = QV (OFS_PARM2);
	glm::vec3 c1 = QV (OFS_PARM3);
	glm::vec3 b0 = QV (OFS_PARM4);
	glm::vec3 b1 = QV (OFS_PARM5);
	glm::vec3 d0 = QV (OFS_PARM6);
	glm::vec3 d1 = QV (OFS_PARM7);
	glm::vec3 ternary_77568, ternary_77574;
	// float xMa, float xMb) VR_Clash_Lines =
	float xDtA = F (54559);
	float xDtB = F (54562);
	float xMa = F (54605);
	float xMb = F (54608);
	float t0 = qc::VR_Clash_Radius (xMa);
	float r = t0 + qc::VR_Clash_Radius (xMb);
	if (qc::VR_AG_SegDist (a0, a1, b0, b1) <= (r * 0.5f))
	{
		// (well within each other at the last pose already: resting crossed, or a scrape; no new meeting)
		F (OFS_RETURN) = 0.0f;
		return;
	}
	// (the nearest points at the last pose)
	glm::vec3 pa = a0 + ((a1 - a0) * G->vr_ag_seg_s);
	glm::vec3 pb = b0 + ((b1 - b0) * G->vr_ag_seg_t);
	float way = qbi::max_ (qbi::max_ (qbi::vlen (c0 - a0), qbi::vlen (c1 - a1)),
	                       qbi::max_ (qbi::vlen (d0 - b0), qbi::vlen (d1 - b1)));
	float steps = qbi::min_ (qk::VR_CLASH_STEPS, qbi::max_ (2.0f, qbi::ceil (way)));
	float i = 1.0f;
	while (frame.turn () && (i <= steps))
	{
		float t = i / steps;
		glm::vec3 e0 = a0 + ((c0 - a0) * t);
		glm::vec3 e1 = a1 + ((c1 - a1) * t);
		glm::vec3 f0 = b0 + ((d0 - b0) * t);
		glm::vec3 f1 = b1 + ((d1 - b1) * t);
		float gap = qc::VR_AG_SegDist (e0, e1, f0, f1);
		float s = G->vr_ag_seg_s;
		float u = G->vr_ag_seg_t;
		glm::vec3 qa = e0 + ((e1 - e0) * s);
		glm::vec3 qb = f0 + ((f1 - f0) * u);
		if (gap <= r)
		{
			glm::vec3 n = pb - pa;
			if (qbi::vlen (n) < 0.00999999978f)
			{
				n = qb - qa;
			}
			n = qbi::vlen (n) > 0.00999999978f ? qbi::normalize (n) : glm::vec3 (0.0f, 0.0f, 1.0f);
			if (xDtA > 0.0f)
			{
				ternary_77568 = ((c0 + ((c1 - c0) * s)) - (a0 + ((a1 - a0) * s))) * (1.0f / xDtA);
			}
			else
			{
				ternary_77568 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			glm::vec3 va = ternary_77568;
			if (xDtB > 0.0f)
			{
				ternary_77574 = ((d0 + ((d1 - d0) * u)) - (b0 + ((b1 - b0) * u))) * (1.0f / xDtB);
			}
			else
			{
				ternary_77574 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			glm::vec3 vb = ternary_77574;
			// (closing: moving apart is none)
			t0 = qbi::max_ (0.0f, qdot (va - vb, n));
			float speed = t0 / qc::VRMetersToUnits ();
			glm::vec3 x = (qa + qb) * 0.5f;
			float need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_speed));
			if (speed < need)
			{
				G->vr_clash_slow = G->vr_clash_slow + 1.0f;
				if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
				{
					t0 = qc::VR_Clash_MatName (xMa).bits ();
					bi::dprint (
					    bi::sprintf (qstr::clash_s_met_s_at_v, t0, qc::VR_Clash_MatName (xMb).bits (), x, speed, need));
				}
				F (OFS_RETURN) = 0.0f;
				return;
			}
			// (1 at 4 m/s)
			float k = qbi::min_ (2.0f, speed / 4.0f);
			glm::vec3 dir = n + glm::vec3 (0.0f, 0.0f, 0.5f);
			float vol = (0.300000012f + (0.349999994f * k)) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_volume));
			float amount = (20.0f * qbi::min_ (2.0f, speed / 3.0f)) *
			               qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_sparks));
			float sent = qc::VR_Clash_Fx (G->self, xMa, xMb, x, dir, amount, vol, 4.0f);
			G->vr_clash_n = G->vr_clash_n + 1.0f;
			if (sent > 0.0f)
			{
				G->vr_clash_nsparks = G->vr_clash_nsparks + 1.0f;
			}
			if (G->vr_clash_rtink && (vol > 0.0f))
			{
				G->vr_clash_ntinks = G->vr_clash_ntinks + 1.0f;
			}
			G->vr_clash_x = x;
			G->vr_clash_spd = speed;
			G->vr_clash_sparked = sent;
			G->vr_clash_vol = qbi::min_ (1.0f, vol * G->vr_clash_rvol);
			float hk = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_haptics));
			if (hk > 0.0f)
			{
				float amp = qbi::min_ (1.0f, (0.200000003f + (0.200000003f * k)) * hk);
				float freq = sent > 0.0f ? 160.0f : 80.0f;
				bi::haptic (qk::cVR_MainHand, 0.0f, 0.0799999982f, freq, amp);
				bi::haptic (qk::cVR_OffHand, 0.0f, 0.0799999982f, freq, amp);
			}
			if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
			{
				t0 = qc::VR_Clash_MatName (xMa).bits ();
				bi::dprint (bi::sprintf (qstr::clash_s_on_s_at_v, t0, qc::VR_Clash_MatName (xMb).bits (), x, speed, sent));
				bi::dprint (bi::sprintf (qstr::sound_s_2f_s_nl,
				                         QCPP_SEQ (G->vr_clash_snd, qstr::empty) ? qstr::none.id () : G->vr_clash_snd.id (),
				                         G->vr_clash_vol,
				                         G->vr_clash_rtink != 0.0f ? qstr::and_a_tink.id () : qstr::empty.id ()));
			}
			F (OFS_RETURN) = 1.0f;
			return;
		}
		pa = qa;
		pb = qb;
		i = i + 1.0f;
	}
	F (OFS_RETURN) = 0.0f;
	return;
}

// vr_ownclash.qc:312
void VR_Clash_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Frame);
	glm::vec3 ternary_77530, ternary_77542;
	if (!qbi::cvar_hget (G->cvarh_vr_clash_melee) && !qbi::cvar_hget (G->cvarh_vr_clash_ranged))
	{
		return;
	}
	if ((self->health <= 0.0f || G->time < self->vr_clash_next) ||
	    !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)))
	{
		return;
	}
	int b0 = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	int b1 = qc::VR_Blow (self, qk::cVR_OffHand).ofs ();
	if (E (b0)->mh_n < 2.0f || E (b1)->mh_n < 2.0f)
	{
		return;
	}
	float ma = qc::VR_Clash_MatOf (E (b0)->mh_thing);
	float mb = qc::VR_Clash_MatOf (E (b1)->mh_thing);
	if (!qc::VR_Clash_On (ma) || !qc::VR_Clash_On (mb))
	{
		return;
	}
	float t0 = E (b0)->mh_fresh;
	if ((t0 && (t0 != 0.0f) && (E (b0)->mh_dt <= 0.0f)) || (E (b1)->mh_fresh && (E (b1)->mh_dt <= 0.0f)))
	{
		return;
	}
	float dt0 = E (b0)->mh_fresh != 0.0f ? E (b0)->mh_dt : 0.0f;
	float dt1 = E (b1)->mh_fresh != 0.0f ? E (b1)->mh_dt : 0.0f;
	if ((dt0 <= 0.0f) && (dt1 <= 0.0f))
	{
		// (neither moved)
		return;
	}
	float n0 = E (b0)->mh_n - 1.0f;
	float n1 = E (b1)->mh_n - 1.0f;
	glm::vec3 c0 = E (b0)->mh_cp_0_;
	glm::vec3 c1 = QCPP_LOADV3 (b0, QI (F (g::mh_cp + game::arrayIndex (n0 * 3.0f, 27))));
	glm::vec3 d0 = E (b1)->mh_cp_0_;
	glm::vec3 d1 = QCPP_LOADV3 (b1, QI (F (g::mh_cp + game::arrayIndex (n1 * 3.0f, 27))));
	glm::vec3 a0 = E (b0)->mh_fresh != 0.0f ? E (b0)->mh_pp_0_ : c0;
	if (E (b0)->mh_fresh != 0.0f)
	{
		ternary_77530 = QCPP_LOADV3 (b0, QI (F (g::mh_pp + game::arrayIndex (n0 * 3.0f, 27))));
	}
	else
	{
		ternary_77530 = c1;
	}
	glm::vec3 a1 = ternary_77530;
	glm::vec3 e0 = E (b1)->mh_fresh != 0.0f ? E (b1)->mh_pp_0_ : d0;
	if (E (b1)->mh_fresh != 0.0f)
	{
		ternary_77542 = QCPP_LOADV3 (b1, QI (F (g::mh_pp + game::arrayIndex (n1 * 3.0f, 27))));
	}
	else
	{
		ternary_77542 = d1;
	}
	glm::vec3 e1 = ternary_77542;
	F (54559) = dt0;
	F (54562) = dt1;
	F (54605) = ma;
	F (54608) = mb;
	if (QCALLF (qc::VR_Clash_Lines, a0, a1, c0, c1, e0, e1, d0, d1) != 0.0f)
	{
		self.set (&qfields::vr_clash_next, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_cooldown)));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
