// vr_arena_banners.cpp -- the game code of QuakeC's vr_arena_banners.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "gview/vr_arena_banners.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ARENA_BannerSeconds = 20751;
constexpr int VR_ARENA_BannerShow = 20752;
constexpr int VR_ARENA_BannerValue = 20753;
constexpr int VR_ARENA_BannerText = 20754;
constexpr int VR_ARENA_BannerFrame = 20755;
constexpr int info_arena_banner = 20756;
constexpr int VR_ARENA_CountThink = 20667;
constexpr int VR_ARENA_CountStart = 20669;
constexpr int VR_ARK_HoldThink = 20714;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm arena_0f_0f_0f_0f_0f {72401}; // "{arena:%.0f %.0f %.0f %.0f %.0f %.0f %.0f}"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_arena_banner {72402}; // "info_arena_banner"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_arena_banners.qc:39
float VR_ARENA_BannerSeconds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerSeconds);
	float ternary;
	if (G->ar_run_at <= 0.0f)
	{
		return 0.0f;
	}
	if (G->ar_run_end > 0.0f)
	{
		ternary = G->ar_run_end;
	}
	else
	{
		ternary = G->time;
	}
	return qbi::floor (ternary - G->ar_run_at);
}

// vr_arena_banners.qc:46
float VR_ARENA_BannerShow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerShow);
	float ternary;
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
	if (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARK_HoldThink))
	{
		return 2.0f;
	}
	// return VR_ARENA_Between() ? AR_BANNER_SHOW_NEXT : AR_BANNER_SHOW_FOES;
	if (qc::VR_ARENA_Between () != 0.0f)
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
	const FnFrame frame (fnum::VR_ARENA_BannerValue);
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
	float t = qbi::max_ (E (G->ar_mgr)->nextthink - G->time, 0.0f);
	if (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARENA_CountStart))
	{
		t = t + qc::VR_ARENA_Opt_Countdown ();
	}
	if (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARENA_CountThink))
	{
		t = t + G->ar_count;
	}
	return qbi::ceil (t);
}

// vr_arena_banners.qc:67
Str VR_ARENA_BannerText ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerText);
	float show = qc::VR_ARENA_BannerShow ();
	float ternary = G->ar_wave > 0.0f && qc::VR_ARENA_IsBossWave (G->ar_wave) ? 1.0f : 0.0f;
	float t0 = qc::VR_ARENA_BannerValue (show);
	float t90 = qc::VR_ARENA_BannerSeconds ();
	return bi::sprintf (qstr::arena_0f_0f_0f_0f_0f, G->ar_wave, ternary, show, t0, G->ar_plan_n, t90, G->ar_score);
}

// vr_arena_banners.qc:75
void VR_ARENA_BannerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BannerFrame);
	int ternary_77505;
	if (G->ar_banner_n <= 0.0f)
	{
		return;
	}
	if (G->ar_down || G->ar_preset_over)
	{
		if (G->ar_run_end <= 0.0f)
		{
			G->ar_run_end = G->time;
		}
	}
	else
	{
		G->ar_run_end = 0.0f;
	}
	float on = qbi::cvar_hget (G->cvarh_vr_arena_banners) != 0.0f ? 2.0f : 1.0f;
	float show = qc::VR_ARENA_BannerShow ();
	float value = qc::VR_ARENA_BannerValue (show);
	float secs = qc::VR_ARENA_BannerSeconds ();
	if ((on == G->ar_bn_on) &&
	    ((on == 1.0f) || ((G->ar_wave == G->ar_bn_wave) && (show == G->ar_bn_show) && (value == G->ar_bn_value) &&
	                      (G->ar_plan_n == G->ar_bn_total) && (secs == G->ar_bn_secs) && (G->ar_score == G->ar_bn_score))))
	{
		return;
	}
	G->ar_bn_on = on;
	G->ar_bn_wave = G->ar_wave;
	G->ar_bn_show = show;
	G->ar_bn_total = G->ar_plan_n;
	G->ar_bn_value = value;
	G->ar_bn_secs = secs;
	G->ar_bn_score = G->ar_score;
	if (on == 2.0f)
	{
		float t0 = qc::VR_ARENA_BannerText ().bits ();
		ternary_77505 = QI (t0);
	}
	else
	{
		ternary_77505 = qstr::empty.id ();
	}
	int text = ternary_77505;
	int e = bi::find (G->world, fld::classname, qstr::info_arena_banner).ofs ();
	while (frame.turn () && e)
	{
		bi::worldtext_hsettext (E (e)->ar_banner_h, Str (text));
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_banner).ofs ();
	}
}

/*QUAKED info_arena_banner (0 .8 .8) (-16 -16 -16) (16 16 16)
A Survival Arena board: the run's wave, foes left, time and score, live, while the arena runs in this map. The origin is
the middle of the board's face (its depth goes behind it: keep 5.6 x its scale clear). "angle" the way it faces.
"worldtext_scale": units a pixel of its 250 x 40 face (default 2.2: 550 by 88, with its bezel 566 by 104). With no arena
running here it does nothing.
*/
// vr_arena_banners.qc:115
void info_arena_banner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_arena_banner);
	float ternary;
	if (!G->ar_mgr)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::ar_banner_h, bi::worldtext_hmake ());
	bi::worldtext_hsetpos (self->ar_banner_h, self->origin);
	bi::worldtext_hsetangles (self->ar_banner_h, self->angles + glm::vec3 (0.0f, 180.0f, 0.0f));
	bi::worldtext_hsethalign (self->ar_banner_h, 1.0f);
	// worldtext_hsetscale(self.ar_banner_h, self.worldtext_scale != 0 ? self.worldtext_scale : AR_BANNER_SCALE);
	if (self->worldtext_scale != 0.0f)
	{
		ternary = self->worldtext_scale;
	}
	else
	{
		ternary = 2.20000005f;
	}
	bi::worldtext_hsetscale (self->ar_banner_h, ternary);
	G->ar_banner_n = G->ar_banner_n + 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
