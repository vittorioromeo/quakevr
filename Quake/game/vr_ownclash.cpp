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
	// if(xThing == VR_MTHING_SWORD || xThing == VR_MTHING_AXE || xThing == VR_MTHING_SAW)
	if ((xThing == qk::VR_MTHING_SWORD) || (xThing == qk::VR_MTHING_AXE) || (xThing == qk::VR_MTHING_SAW))
	{
		// return VR_CLASH_BLADE;
		return qk::VR_CLASH_BLADE;
	}
	// if(xThing == VR_MTHING_CROWBAR)
	if (xThing == qk::VR_MTHING_CROWBAR)
	{
		// return VR_CLASH_STEEL;
		return qk::VR_CLASH_STEEL;
	}
	// if(xThing == VR_MTHING_GUN)
	if (xThing == qk::VR_MTHING_GUN)
	{
		// return VR_CLASH_GUN;
		return qk::VR_CLASH_GUN;
	}
	// if(xThing == VR_MTHING_CLUB)
	if (xThing == qk::VR_MTHING_CLUB)
	{
		// return VR_CLASH_WOOD;
		return qk::VR_CLASH_WOOD;
	}
	// return VR_CLASH_HAND;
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
		// return VR_CLASH_BLADE;
		return qk::VR_CLASH_BLADE;
	}
	// if(xWid == WID_CROWBAR)
	if (xWid == WID_CROWBAR)
	{
		// return VR_CLASH_STEEL;
		return qk::VR_CLASH_STEEL;
	}
	// if(xWid < 0 || xWid == WID_FIST)
	if ((xWid < 0.0f) || (xWid == WID_FIST))
	{
		// return VR_CLASH_HAND;
		return qk::VR_CLASH_HAND;
	}
	// return VR_CLASH_GUN;
	return qk::VR_CLASH_GUN;
}

// vr_ownclash.qc:95
game::Str VR_Clash_MatName (float xMat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_MatName);
	// if(xMat == VR_CLASH_BLADE) { return "blade"; }
	if (xMat == qk::VR_CLASH_BLADE)
	{
		return qstr::blade;
	}
	// if(xMat == VR_CLASH_STEEL) { return "crowbar"; }
	if (xMat == qk::VR_CLASH_STEEL)
	{
		return qstr::crowbar;
	}
	// if(xMat == VR_CLASH_GUN) { return "gun"; }
	if (xMat == qk::VR_CLASH_GUN)
	{
		return qstr::gun;
	}
	// if(xMat == VR_CLASH_WOOD) { return "wood"; }
	if (xMat == qk::VR_CLASH_WOOD)
	{
		return qstr::wood;
	}
	// return "hand";
	return qstr::hand;
}

// vr_ownclash.qc:105
void VR_Clash_Row (float xA, float xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Row);
	// float lo = min(xA, xB);
	float lo = qbi::min_ (xA, xB);
	// float hi = max(xA, xB);
	float hi = qbi::max_ (xA, xB);
	// vr_clash_rtink = FALSE;
	G->vr_clash_rtink = 0.0f;
	// vr_clash_rmat = VR_MAT_METAL;
	G->vr_clash_rmat = 3.0f;
	// vr_clash_rslot = VR_IMPACT_SOUND;
	G->vr_clash_rslot = 0.0f;
	// if(hi == VR_CLASH_WOOD)
	if (hi == qk::VR_CLASH_WOOD)
	{
		// vr_clash_rsparks = 0; // a wooden thud
		G->vr_clash_rsparks = 0.0f;
		// vr_clash_rmat = VR_MAT_WOOD;
		G->vr_clash_rmat = 4.0f;
		// vr_clash_rkind = VR_HIT_BLOW;
		G->vr_clash_rkind = 5.0f;
		// vr_clash_rslot = VR_IMPACT_LAYER;
		G->vr_clash_rslot = 1.0f;
		// vr_clash_rvol = 0.8;
		G->vr_clash_rvol = 0.800000012f;
		// };
		return;
	}
	// else if(lo == VR_CLASH_HAND)
	if (lo == qk::VR_CLASH_HAND)
	{
		// vr_clash_rsparks = 0; // a hand on a weapon: the clank at half (VR_AG_BladeContact's, as it was)
		G->vr_clash_rsparks = 0.0f;
		// vr_clash_rkind = VR_HIT_BASH;
		G->vr_clash_rkind = 9.0f;
		// vr_clash_rvol = 0.5;
		G->vr_clash_rvol = 0.5f;
		// };
		return;
	}
	// else if(lo == VR_CLASH_BLADE && hi == VR_CLASH_BLADE)
	if ((lo == qk::VR_CLASH_BLADE) && (hi == qk::VR_CLASH_BLADE))
	{
		// vr_clash_rsparks = 1; // blade on blade: sparks, the clang, a tink
		G->vr_clash_rsparks = 1.0f;
		// vr_clash_rkind = VR_HIT_BLADE;
		G->vr_clash_rkind = 6.0f;
		// vr_clash_rvol = 1;
		G->vr_clash_rvol = 1.0f;
		// vr_clash_rtink = TRUE;
		G->vr_clash_rtink = 1.0f;
		// };
		return;
	}
	// else if(lo == VR_CLASH_BLADE && hi == VR_CLASH_STEEL)
	if ((lo == qk::VR_CLASH_BLADE) && (hi == qk::VR_CLASH_STEEL))
	{
		// vr_clash_rsparks = 0.7;
		G->vr_clash_rsparks = 0.699999988f;
		// vr_clash_rkind = VR_HIT_BLADE;
		G->vr_clash_rkind = 6.0f;
		// vr_clash_rvol = 0.9;
		G->vr_clash_rvol = 0.899999976f;
		// };
		return;
	}
	// else if(lo == VR_CLASH_STEEL && hi == VR_CLASH_STEEL)
	if ((lo == qk::VR_CLASH_STEEL) && (hi == qk::VR_CLASH_STEEL))
	{
		// vr_clash_rsparks = 0.5;
		G->vr_clash_rsparks = 0.5f;
		// vr_clash_rkind = VR_HIT_BASH;
		G->vr_clash_rkind = 9.0f;
		// vr_clash_rvol = 0.9;
		G->vr_clash_rvol = 0.899999976f;
		// };
		return;
	}
	// else if(hi == VR_CLASH_GUN && lo != VR_CLASH_GUN)
	if ((hi == qk::VR_CLASH_GUN) && (lo != qk::VR_CLASH_GUN))
	{
		// vr_clash_rsparks = 0.35; // a blade or the crowbar on a gun: fewer sparks, the clank
		G->vr_clash_rsparks = 0.349999994f;
		// vr_clash_rkind = VR_HIT_BASH;
		G->vr_clash_rkind = 9.0f;
		// vr_clash_rvol = 0.8;
		G->vr_clash_rvol = 0.800000012f;
		// };
		return;
	}
	// vr_clash_rsparks = 0; // gun on gun: a dull light metal knock (armour's), no sparks
	G->vr_clash_rsparks = 0.0f;
	// vr_clash_rmat = VR_MAT_ARMOUR;
	G->vr_clash_rmat = 6.0f;
	// vr_clash_rkind = VR_HIT_BLOW;
	G->vr_clash_rkind = 5.0f;
	// vr_clash_rslot = VR_IMPACT_OVER;
	G->vr_clash_rslot = 2.0f;
	// vr_clash_rvol = 0.8;
	G->vr_clash_rvol = 0.800000012f;
	// };
}

// vr_ownclash.qc:164
float VR_Clash_Fx (Ent xSrc, float xA, float xB, glm::vec3 xAt, glm::vec3 xDir, float xAmount, float xVol, float xMost)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Fx);
	// VR_Clash_Row(xA, xB);
	qc::VR_Clash_Row (xA, xB);
	// float left = xAmount * vr_clash_rsparks;
	float left = xAmount * G->vr_clash_rsparks;
	// float sent = 0;
	float sent = 0.0f;
	// for(i = 0; i < xMost && left > 0.5; i++)
	float i = 0.0f;
	while (frame.turn () && (i < xMost) && (left > 0.5f))
	{
		// float a = min(20, left);
		float a = qbi::min_ (20.0f, left);
		// vector d = xDir;
		glm::vec3 d = xDir;
		// if(i & 1)
		if ((float)((int)i & (int)1.0f) != 0.0f)
		{
			// d_x = -d_x;
			d.x = 0.0f - d.x;
			// d_y = -d_y;
			d.y = 0.0f - d.y;
		}
		// impact(VR_MAT_METAL, VR_HIT_BLOW, xAt, d, a);
		bi::impact (3.0f, 5.0f, xAt, d, a);
		// sent = sent + a;
		sent = sent + a;
		// left = left - a;
		left = left - a;
		// }
		i = i + 1.0f;
	}
	// vr_clash_snd = impactsound(vr_clash_rmat, vr_clash_rkind, vr_clash_rslot);
	G->vr_clash_snd = game::Str (bi::impactsound (G->vr_clash_rmat, G->vr_clash_rkind, G->vr_clash_rslot).id ());
	// float vol = min(1, xVol * vr_clash_rvol);
	float vol = qbi::min_ (1.0f, xVol * G->vr_clash_rvol);
	// if(vr_clash_snd != "" && vol > 0)
	if (QCPP_SNE (G->vr_clash_snd, qstr::empty) && (vol > 0.0f))
	{
		// sound(xSrc, CHAN_AUTO, vr_clash_snd, vol, ATTN_NORM);
		qc::sound (xSrc, qk::CHAN_AUTO, G->vr_clash_snd, vol, qk::ATTN_NORM);
	}
	// if(vr_clash_rtink && vol > 0)
	if (G->vr_clash_rtink && (vol > 0.0f))
	{
		// sound(xSrc, CHAN_AUTO, "weapons/tink1.wav", min(1, vol * 0.7), ATTN_NORM);
		qc::sound (xSrc, qk::CHAN_AUTO, qstr::weapons_tink1_wav, qbi::min_ (1.0f, vol * 0.699999988f), qk::ATTN_NORM);
	}
	// return sent;
	return sent;
}

// vr_ownclash.qc:197
float VR_Clash_On (float xMat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_On);
	// if(xMat == VR_CLASH_GUN)
	if (xMat == qk::VR_CLASH_GUN)
	{
		// return cvar_hget(cvarh_vr_clash_ranged) != 0;
		return float (qbi::cvar_hget (G->cvarh_vr_clash_ranged) != 0.0f);
	}
	// if(xMat == VR_CLASH_HAND)
	if (xMat == qk::VR_CLASH_HAND)
	{
		// return FALSE;
		return 0.0f;
	}
	// return cvar_hget(cvarh_vr_clash_melee) != 0;
	return float (qbi::cvar_hget (G->cvarh_vr_clash_melee) != 0.0f);
}

// vr_ownclash.qc:211
float VR_Clash_Radius (float xMat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Radius);
	float ternary;
	// return (xMat == VR_CLASH_GUN || xMat == VR_CLASH_WOOD) ? 2 : 1;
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
	// float r = VR_Clash_Radius(xMa) + VR_Clash_Radius(xMb);
	float t0 = qc::VR_Clash_Radius (xMa);
	float r = t0 + qc::VR_Clash_Radius (xMb);
	// if(VR_AG_SegDist(a0, a1, b0, b1) <= r * 0.5)
	if (qc::VR_AG_SegDist (a0, a1, b0, b1) <= (r * 0.5f))
	{
		// return FALSE; // (well within each other at the last pose already: resting crossed, or a scrape; no new meeting)
		F (OFS_RETURN) = 0.0f;
		return;
	}
	// vector pa = a0 + (a1 - a0) * vr_ag_seg_s; // (the nearest points at the last pose)
	glm::vec3 pa = a0 + ((a1 - a0) * G->vr_ag_seg_s);
	// vector pb = b0 + (b1 - b0) * vr_ag_seg_t;
	glm::vec3 pb = b0 + ((b1 - b0) * G->vr_ag_seg_t);
	// float way = max(max(vlen(c0 - a0), vlen(c1 - a1)), max(vlen(d0 - b0), vlen(d1 - b1)));
	float way = qbi::max_ (qbi::max_ (qbi::vlen (c0 - a0), qbi::vlen (c1 - a1)),
	                       qbi::max_ (qbi::vlen (d0 - b0), qbi::vlen (d1 - b1)));
	// float steps = min(VR_CLASH_STEPS, max(2, ceil(way)));
	float steps = qbi::min_ (qk::VR_CLASH_STEPS, qbi::max_ (2.0f, qbi::ceil (way)));
	// for(i = 1; i <= steps; i++)
	float i = 1.0f;
	while (frame.turn () && (i <= steps))
	{
		// float t = i / steps;
		float t = i / steps;
		// vector e0 = a0 + (c0 - a0) * t;
		glm::vec3 e0 = a0 + ((c0 - a0) * t);
		// vector e1 = a1 + (c1 - a1) * t;
		glm::vec3 e1 = a1 + ((c1 - a1) * t);
		// vector f0 = b0 + (d0 - b0) * t;
		glm::vec3 f0 = b0 + ((d0 - b0) * t);
		// vector f1 = b1 + (d1 - b1) * t;
		glm::vec3 f1 = b1 + ((d1 - b1) * t);
		// float gap = VR_AG_SegDist(e0, e1, f0, f1);
		float gap = qc::VR_AG_SegDist (e0, e1, f0, f1);
		// float s = vr_ag_seg_s;
		float s = G->vr_ag_seg_s;
		// float u = vr_ag_seg_t;
		float u = G->vr_ag_seg_t;
		// vector qa = e0 + (e1 - e0) * s;
		glm::vec3 qa = e0 + ((e1 - e0) * s);
		// vector qb = f0 + (f1 - f0) * u;
		glm::vec3 qb = f0 + ((f1 - f0) * u);
		// if(gap <= r)
		if (gap <= r)
		{
			// vector n = pb - pa;
			glm::vec3 n = pb - pa;
			// if(vlen(n) < 0.01)
			if (qbi::vlen (n) < 0.00999999978f)
			{
				// n = qb - qa;
				n = qb - qa;
			}
			// n = vlen(n) > 0.01 ? normalize(n) : '0 0 1';
			n = qbi::vlen (n) > 0.00999999978f ? qbi::normalize (n) : glm::vec3 (0.0f, 0.0f, 1.0f);
			// vector va = xDtA > 0 ? ((c0 + (c1 - c0) * s) - (a0 + (a1 - a0) * s)) * (1 / xDtA) : '0 0 0';
			if (xDtA > 0.0f)
			{
				ternary_77568 = ((c0 + ((c1 - c0) * s)) - (a0 + ((a1 - a0) * s))) * (1.0f / xDtA);
			}
			else
			{
				ternary_77568 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			glm::vec3 va = ternary_77568;
			// vector vb = xDtB > 0 ? ((d0 + (d1 - d0) * u) - (b0 + (b1 - b0) * u)) * (1 / xDtB) : '0 0 0';
			if (xDtB > 0.0f)
			{
				ternary_77574 = ((d0 + ((d1 - d0) * u)) - (b0 + ((b1 - b0) * u))) * (1.0f / xDtB);
			}
			else
			{
				ternary_77574 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			glm::vec3 vb = ternary_77574;
			// float speed = max(0, (va - vb) * n) / VRMetersToUnits(); // (closing: moving apart is none)
			t0 = qbi::max_ (0.0f, qdot (va - vb, n));
			float speed = t0 / qc::VRMetersToUnits ();
			// vector x = (qa + qb) * 0.5;
			glm::vec3 x = (qa + qb) * 0.5f;
			// float need = max(0, cvar_hget(cvarh_vr_clash_speed));
			float need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_speed));
			// if(speed < need)
			if (speed < need)
			{
				// vr_clash_slow = vr_clash_slow + 1;
				G->vr_clash_slow = G->vr_clash_slow + 1.0f;
				// if(cvar_hget(cvarh_developer))
				if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
				{
					// dprint(sprintf("clash: %s met %s at %v, %.2f m/s: under %.2f, none\n", VR_Clash_MatName(xMa),
					// VR_Clash_MatName(xMb), x, speed, need));
					t0 = qc::VR_Clash_MatName (xMa).bits ();
					bi::dprint (
					    bi::sprintf (qstr::clash_s_met_s_at_v, t0, qc::VR_Clash_MatName (xMb).bits (), x, speed, need));
				}
				// return FALSE;
				F (OFS_RETURN) = 0.0f;
				return;
			}
			// float k = min(2, speed / 4); // (1 at 4 m/s)
			float k = qbi::min_ (2.0f, speed / 4.0f);
			// vector dir = n + '0 0 0.5';
			glm::vec3 dir = n + glm::vec3 (0.0f, 0.0f, 0.5f);
			// float vol = (0.3 + 0.35 * k) * max(0, cvar_hget(cvarh_vr_clash_volume));
			float vol = (0.300000012f + (0.349999994f * k)) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_volume));
			// float amount = 20 * min(2, speed / 3) * max(0, cvar_hget(cvarh_vr_clash_sparks));
			float amount = (20.0f * qbi::min_ (2.0f, speed / 3.0f)) *
			               qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_sparks));
			// float sent = VR_Clash_Fx(self, xMa, xMb, x, dir, amount, vol, 4);
			float sent = qc::VR_Clash_Fx (G->self, xMa, xMb, x, dir, amount, vol, 4.0f);
			// vr_clash_n = vr_clash_n + 1;
			G->vr_clash_n = G->vr_clash_n + 1.0f;
			// if(sent > 0)
			if (sent > 0.0f)
			{
				// vr_clash_nsparks = vr_clash_nsparks + 1;
				G->vr_clash_nsparks = G->vr_clash_nsparks + 1.0f;
			}
			// if(vr_clash_rtink && vol > 0)
			if (G->vr_clash_rtink && (vol > 0.0f))
			{
				// vr_clash_ntinks = vr_clash_ntinks + 1;
				G->vr_clash_ntinks = G->vr_clash_ntinks + 1.0f;
			}
			// vr_clash_x = x;
			G->vr_clash_x = x;
			// vr_clash_spd = speed;
			G->vr_clash_spd = speed;
			// vr_clash_sparked = sent;
			G->vr_clash_sparked = sent;
			// vr_clash_vol = min(1, vol * vr_clash_rvol);
			G->vr_clash_vol = qbi::min_ (1.0f, vol * G->vr_clash_rvol);
			// float hk = max(0, cvar_hget(cvarh_vr_clash_haptics));
			float hk = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_haptics));
			// if(hk > 0)
			if (hk > 0.0f)
			{
				// float amp = min(1, (0.2 + 0.2 * k) * hk);
				float amp = qbi::min_ (1.0f, (0.200000003f + (0.200000003f * k)) * hk);
				// float freq = sent > 0 ? 160 : 80;
				float freq = sent > 0.0f ? 160.0f : 80.0f;
				// haptic(cVR_MainHand, 0, 0.08, freq, amp);
				bi::haptic (qk::cVR_MainHand, 0.0f, 0.0799999982f, freq, amp);
				// haptic(cVR_OffHand, 0, 0.08, freq, amp);
				bi::haptic (qk::cVR_OffHand, 0.0f, 0.0799999982f, freq, amp);
			}
			// if(cvar_hget(cvarh_developer))
			if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
			{
				// dprint(sprintf("clash: %s on %s at %v, %.2f m/s: sparks %.0f, ", VR_Clash_MatName(xMa),
				// VR_Clash_MatName(xMb), x, speed, sent));
				t0 = qc::VR_Clash_MatName (xMa).bits ();
				bi::dprint (bi::sprintf (qstr::clash_s_on_s_at_v, t0, qc::VR_Clash_MatName (xMb).bits (), x, speed, sent));
				// dprint(sprintf("sound %s (%.2f)%s\n", vr_clash_snd == "" ? "none" : vr_clash_snd, vr_clash_vol,
				// vr_clash_rtink ? " and a tink" : ""));
				bi::dprint (bi::sprintf (qstr::sound_s_2f_s_nl,
				                         QCPP_SEQ (G->vr_clash_snd, qstr::empty) ? qstr::none.id () : G->vr_clash_snd.id (),
				                         G->vr_clash_vol,
				                         G->vr_clash_rtink != 0.0f ? qstr::and_a_tink.id () : qstr::empty.id ()));
			}
			// return TRUE;
			F (OFS_RETURN) = 1.0f;
			return;
		}
		// pa = qa;
		pa = qa;
		// pb = qb;
		pb = qb;
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	F (OFS_RETURN) = 0.0f;
	return;
}

// vr_ownclash.qc:312
void VR_Clash_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Clash_Frame);
	glm::vec3 ternary_77530, ternary_77542;
	// if(!cvar_hget(cvarh_vr_clash_melee) && !cvar_hget(cvarh_vr_clash_ranged))
	if (!qbi::cvar_hget (G->cvarh_vr_clash_melee) && !qbi::cvar_hget (G->cvarh_vr_clash_ranged))
	{
		// return;
		return;
	}
	// if(self.health <= 0 || time < self.vr_clash_next || VRGet2HAiming(self))
	if ((self->health <= 0.0f || G->time < self->vr_clash_next) ||
	    !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)))
	{
		// return;
		return;
	}
	// entity b0 = VR_Blow(cVR_MainHand);
	int b0 = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	// entity b1 = VR_Blow(cVR_OffHand);
	int b1 = qc::VR_Blow (self, qk::cVR_OffHand).ofs ();
	// if(b0.mh_n < 2 || b1.mh_n < 2)
	if (E (b0)->mh_n < 2.0f || E (b1)->mh_n < 2.0f)
	{
		// return;
		return;
	}
	// float ma = VR_Clash_MatOf(b0.mh_thing);
	float ma = qc::VR_Clash_MatOf (E (b0)->mh_thing);
	// float mb = VR_Clash_MatOf(b1.mh_thing);
	float mb = qc::VR_Clash_MatOf (E (b1)->mh_thing);
	// if(!VR_Clash_On(ma) || !VR_Clash_On(mb))
	if (!qc::VR_Clash_On (ma) || !qc::VR_Clash_On (mb))
	{
		// return;
		return;
	}
	// if((b0.mh_fresh && b0.mh_dt <= 0) || (b1.mh_fresh && b1.mh_dt <= 0))
	float t0 = E (b0)->mh_fresh;
	if ((t0 && (t0 != 0.0f) && (E (b0)->mh_dt <= 0.0f)) || (E (b1)->mh_fresh && (E (b1)->mh_dt <= 0.0f)))
	{
		// return;
		return;
	}
	// float dt0 = b0.mh_fresh ? b0.mh_dt : 0;
	float dt0 = E (b0)->mh_fresh != 0.0f ? E (b0)->mh_dt : 0.0f;
	// float dt1 = b1.mh_fresh ? b1.mh_dt : 0;
	float dt1 = E (b1)->mh_fresh != 0.0f ? E (b1)->mh_dt : 0.0f;
	// if(dt0 <= 0 && dt1 <= 0)
	if ((dt0 <= 0.0f) && (dt1 <= 0.0f))
	{
		// return; // (neither moved)
		return;
	}
	// float n0 = b0.mh_n - 1;
	float n0 = E (b0)->mh_n - 1.0f;
	// float n1 = b1.mh_n - 1;
	float n1 = E (b1)->mh_n - 1.0f;
	// vector c0 = b0.mh_cp[0];
	glm::vec3 c0 = E (b0)->mh_cp_0_;
	// vector c1 = b0.mh_cp[n0];
	glm::vec3 c1 = QCPP_LOADV3 (b0, QI (F (g::mh_cp + game::arrayIndex (n0 * 3.0f, 27))));
	// vector d0 = b1.mh_cp[0];
	glm::vec3 d0 = E (b1)->mh_cp_0_;
	// vector d1 = b1.mh_cp[n1];
	glm::vec3 d1 = QCPP_LOADV3 (b1, QI (F (g::mh_cp + game::arrayIndex (n1 * 3.0f, 27))));
	// vector a0 = b0.mh_fresh ? b0.mh_pp[0] : c0;
	glm::vec3 a0 = E (b0)->mh_fresh != 0.0f ? E (b0)->mh_pp_0_ : c0;
	// vector a1 = b0.mh_fresh ? b0.mh_pp[n0] : c1;
	if (E (b0)->mh_fresh != 0.0f)
	{
		ternary_77530 = QCPP_LOADV3 (b0, QI (F (g::mh_pp + game::arrayIndex (n0 * 3.0f, 27))));
	}
	else
	{
		ternary_77530 = c1;
	}
	glm::vec3 a1 = ternary_77530;
	// vector e0 = b1.mh_fresh ? b1.mh_pp[0] : d0;
	glm::vec3 e0 = E (b1)->mh_fresh != 0.0f ? E (b1)->mh_pp_0_ : d0;
	// vector e1 = b1.mh_fresh ? b1.mh_pp[n1] : d1;
	if (E (b1)->mh_fresh != 0.0f)
	{
		ternary_77542 = QCPP_LOADV3 (b1, QI (F (g::mh_pp + game::arrayIndex (n1 * 3.0f, 27))));
	}
	else
	{
		ternary_77542 = d1;
	}
	glm::vec3 e1 = ternary_77542;
	// if(VR_Clash_Lines(a0, a1, c0, c1, e0, e1, d0, d1, dt0, dt1, ma, mb))
	F (54559) = dt0;
	F (54562) = dt1;
	F (54605) = ma;
	F (54608) = mb;
	if (QCALLF (qc::VR_Clash_Lines, a0, a1, c0, c1, e0, e1, d0, d1) != 0.0f)
	{
		// self.vr_clash_next = time + max(0, cvar_hget(cvarh_vr_clash_cooldown));
		self.set (&qfields::vr_clash_next, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_clash_cooldown)));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
