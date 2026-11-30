// vr_arena_banners.cpp -- the game code of QuakeC's vr_arena_banners.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "gview/vr_arena_banners.h"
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
constexpr int find = 17;
constexpr int worldtext_hsettext = 245;
constexpr int remove = 14;
constexpr int worldtext_hmake = 244;
constexpr int worldtext_hsetpos = 248;
constexpr int worldtext_hsetangles = 249;
constexpr int worldtext_hsethalign = 259;
constexpr int worldtext_hsetscale = 260;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ARENA_BannerSeconds = 20751;
constexpr int VR_ARENA_BannerShow = 20752;
constexpr int VR_ARENA_BannerValue = 20753;
constexpr int VR_ARENA_BannerText = 20754;
constexpr int VR_ARENA_BannerFrame = 20755;
constexpr int info_arena_banner = 20756;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_arena_banners.qc:39
float VR_ARENA_BannerSeconds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerSeconds, 2);
	float ternary;
	// if(ar_run_at <= 0) { return 0; }
	if (G->ar_run_at <= 0.0f)
	{
		return 0.0f;
	}
	// return floor((ar_run_end > 0 ? ar_run_end : time) - ar_run_at);
	if (G->ar_run_end > 0.0f)
	{
		ternary = G->ar_run_end;
	}
	else
	{
		ternary = G->time;
	}
	return qbi::floor(ternary - G->ar_run_at);
}

// vr_arena_banners.qc:46
float VR_ARENA_BannerShow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerShow, 2);
	float ternary, t0;
	// if(ar_down) { return AR_BANNER_SHOW_FELL; }
	if (G->ar_down != 0.0f)
	{
		return 3.0f;
	}
	// if(ar_preset_over) { return AR_BANNER_SHOW_CLEAR; }
	if (G->ar_preset_over != 0.0f)
	{
		return 4.0f;
	}
	// if(ar_mgr.think == VR_ARK_HoldThink) { return AR_BANNER_SHOW_PERK; }
	if (E(G->ar_mgr)->think == G->VR_ARK_HoldThink)
	{
		return 2.0f;
	}
	// return VR_ARENA_Between() ? AR_BANNER_SHOW_NEXT : AR_BANNER_SHOW_FOES;
	t0 = qc::VR_ARENA_Between() != 0.0f;
	if (QI(t0))
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_arena_banners.qc:56
float VR_ARENA_BannerValue (float xShow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerValue, 2);
	float t;
	// if(xShow == AR_BANNER_SHOW_FOES) { return ar_foes_left; }
	if (xShow == 0.0f)
	{
		return G->ar_foes_left;
	}
	// if(xShow != AR_BANNER_SHOW_NEXT) { return 0; }
	if (xShow != 1.0f)
	{
		return 0.0f;
	}
	// float t = max(ar_mgr.nextthink - time, 0);
	t = qbi::max_(E(G->ar_mgr)->nextthink - G->time, 0.0f);
	// if(ar_mgr.think == VR_ARENA_CountStart) { t = t + VR_ARENA_Opt_Countdown(); }
	if (E(G->ar_mgr)->think == G->VR_ARENA_CountStart)
	{
		t = t + qc::VR_ARENA_Opt_Countdown();
	}
	// if(ar_mgr.think == VR_ARENA_CountThink) { t = t + ar_count; }
	if (E(G->ar_mgr)->think == G->VR_ARENA_CountThink)
	{
		t = t + G->ar_count;
	}
	// return ceil(t);
	return qbi::ceil(t);
}

// vr_arena_banners.qc:67
int VR_ARENA_BannerText ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerText, 1);
	float show, ternary, t0;
	// float show = VR_ARENA_BannerShow();
	show = qc::VR_ARENA_BannerShow();
	// return sprintf("{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}", ar_wave, (ar_wave > 0 && VR_ARENA_IsBossWave(ar_wave)) ? 1 : 0, show,
	if (G->ar_wave > 0.0f && qc::VR_ARENA_IsBossWave(G->ar_wave))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
		// VR_ARENA_BannerValue(show), ar_plan_n, VR_ARENA_BannerSeconds(), ar_score);
	}
	t0 = qc::VR_ARENA_BannerValue(show);
	F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds();
	return QBUILTINI(qb::sprintf, QSTR(72401, "{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}"), G->ar_wave, ternary, show, t0, G->ar_plan_n, F(OFS_RETURN), G->ar_score);
}

// vr_arena_banners.qc:75
void VR_ARENA_BannerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerFrame, 2);
	float t1 = F(87669); // (read before written on a path: the VM's slot)
	float t2 = F(87679); // (read before written on a path: the VM's slot)
	float on, ternary, show, value, secs, t0;
	int text, ternary_77505, e;
	// if(ar_banner_n <= 0) { return; }
	if (G->ar_banner_n <= 0.0f)
	{
		return;
	}
	// if(ar_down || ar_preset_over) { if(ar_run_end <= 0) { ar_run_end = time; } }
	if (G->ar_down || G->ar_preset_over)
	{
		if (G->ar_run_end <= 0.0f)
		{
			G->ar_run_end = G->time;
		}
		// else { ar_run_end = 0; }
	}
	else
	{
		G->ar_run_end = 0.0f;
		// float on = cvar_hget(cvarh_vr_arena_banners) != 0 ? 2 : 1;
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_arena_banners) != 0.0f;
	if (QI(t0))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	on = ternary;
	// float show = VR_ARENA_BannerShow();
	show = qc::VR_ARENA_BannerShow();
	// float value = VR_ARENA_BannerValue(show);
	value = qc::VR_ARENA_BannerValue(show);
	// float secs = VR_ARENA_BannerSeconds();
	secs = qc::VR_ARENA_BannerSeconds();
	// if(on == ar_bn_on && (on == 1 || (ar_wave == ar_bn_wave && show == ar_bn_show && value == ar_bn_value &&
	t0 = on == G->ar_bn_on;
	if (QI(t0))
	{
		t1 = on == 1.0f;
		if (!QI(t1))
		{
			t2 = (G->ar_wave == G->ar_bn_wave) && (show == G->ar_bn_show);
			t2 = t2 && (value == G->ar_bn_value);
			// ar_plan_n == ar_bn_total && secs == ar_bn_secs && ar_score == ar_bn_score)))
			t2 = t2 && (G->ar_plan_n == G->ar_bn_total);
			t2 = t2 && (secs == G->ar_bn_secs);
			t2 = t2 && (G->ar_score == G->ar_bn_score);
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// ar_bn_on = on;
	G->ar_bn_on = on;
	// ar_bn_wave = ar_wave;
	G->ar_bn_wave = G->ar_wave;
	// ar_bn_show = show;
	G->ar_bn_show = show;
	// ar_bn_total = ar_plan_n;
	G->ar_bn_total = G->ar_plan_n;
	// ar_bn_value = value;
	G->ar_bn_value = value;
	// ar_bn_secs = secs;
	G->ar_bn_secs = secs;
	// ar_bn_score = ar_score;
	G->ar_bn_score = G->ar_score;
	// string text = on == 2 ? VR_ARENA_BannerText() : "";
	if (on == 2.0f)
	{
		t0 = QF(qc::VR_ARENA_BannerText());
		ternary_77505 = QI(t0);
	}
	else
	{
		ternary_77505 = QSTR(53425, "");
	}
	text = ternary_77505;
	// entity e = find(world, classname, "info_arena_banner");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(72402, "info_arena_banner"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// worldtext_hsettext(e.ar_banner_h, text);
		QBUILTIN(qb::worldtext_hsettext, E(e)->ar_banner_h, text);
		// e = find(e, classname, "info_arena_banner");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(72402, "info_arena_banner"));
	}
	// }
	// }
}

/*QUAKED info_arena_banner (0 .8 .8) (-16 -16 -16) (16 16 16)
A Survival Arena board: the run's wave, foes left, time and score, live, while the arena runs in this map. The origin is
the middle of the board's face (its depth goes behind it: keep 5.6 x its scale clear). "angle" the way it faces.
"worldtext_scale": units a pixel of its 250 x 40 face (default 2.2: 550 by 88, with its bezel 566 by 104). With no arena
running here it does nothing.
*/
// vr_arena_banners.qc:115
void info_arena_banner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_arena_banner, 1);
	const Ent self = game::self ();
	float ternary;
	// if(!ar_mgr) { remove(self); return; }
	if (!G->ar_mgr)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.ar_banner_h = worldtext_hmake();
	QBUILTIN(qb::worldtext_hmake);
	self.set (&qfields::ar_banner_h, F(OFS_RETURN));
	// worldtext_hsetpos(self.ar_banner_h, self.origin);
	QBUILTIN(qb::worldtext_hsetpos, self->ar_banner_h, self->origin);
	// worldtext_hsetangles(self.ar_banner_h, self.angles + '0 180 0');
	QBUILTIN(qb::worldtext_hsetangles, self->ar_banner_h, self->angles + glm::vec3(0.0f, 180.0f, 0.0f));
	// worldtext_hsethalign(self.ar_banner_h, 1);
	QBUILTIN(qb::worldtext_hsethalign, self->ar_banner_h, 1.0f);
	// worldtext_hsetscale(self.ar_banner_h, self.worldtext_scale != 0 ? self.worldtext_scale : AR_BANNER_SCALE);
	if (self->worldtext_scale != 0.0f)
	{
		ternary = self->worldtext_scale;
	}
	else
	{
		ternary = 2.20000005f;
	}
	QBUILTIN(qb::worldtext_hsetscale, self->ar_banner_h, ternary);
	// ar_banner_n = ar_banner_n + 1;
	G->ar_banner_n = G->ar_banner_n + 1.0f;
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ARENA_BannerSeconds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARENA_BannerSeconds ();
}
void VR_ARENA_BannerShow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARENA_BannerShow ();
}
void VR_ARENA_BannerValue ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARENA_BannerValue (F(OFS_PARM0));
}
void VR_ARENA_BannerText ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ARENA_BannerText ();
}
void VR_ARENA_BannerFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARENA_BannerFrame ();
	QCPP_DONEG();
}
void info_arena_banner ()
{
	float *const qg = qcvm->globals;
	qc::info_arena_banner ();
	QCPP_DONEG();
}
} // namespace qct
