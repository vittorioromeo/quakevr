// ad_player.cpp -- the game code of QuakeC's ad/ad_player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "game_texts.h"
#include "decls/ad_player.h"
#include "decls/ad.h"
#include "gview/ad/ad_player.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_player.qc:67
float ad_frame_pause ()
{
	QCPP_FN (ad_frame_pause);
	if ((G->ad_intermission_running > 0.0f) || (G->ad_cinematic_running > 0.0f))
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_player.qc:111
static void ad_player_stand1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_player_stand1 =[ $axstnd1, ad_player_stand1 ] {
	if (qc::ad_frame_pause () != 0.0f)
	{
		return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	if (self->velocity.x || self->velocity.y)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
		game::playFrame (game::Fn (fnum::ad_player_run), self);
		return;
	}
	if (self->weapon == qk::IT_AXE)
	{
		if (self->ad_walkframe >= 12.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $axstnd1 + self.ad_walkframe;
		self.set (&qfields::frame, 17.0f + self->ad_walkframe);
	}
	else
	{
		if (self->ad_walkframe >= 5.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $stand1 + self.ad_walkframe;
		self.set (&qfields::frame, 12.0f + self->ad_walkframe);
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
}

// ad/ad_player.qc:134
static void ad_player_run_act (Ent self)
{
	QCPP_VM ();
	// void() ad_player_run =[ $rockrun1, ad_player_run ] {
	if (qc::ad_frame_pause () != 0.0f)
	{
		return;
	}
	// self.weaponframe = ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	if (!self->velocity.x && !self->velocity.y)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
		game::playFrame (game::Fn (fnum::ad_player_stand1), self);
		return;
	}
	if (self->weapon == qk::IT_AXE)
	{
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $axrun1 + self.ad_walkframe;
		QSETF (self, fld::frame, 507493, self->ad_walkframe);
	}
	else
	{
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		QSETF (self, fld::frame, 507504, self->frame + self->ad_walkframe);
	}
	if (((self->ad_walkframe == 2.0f) || (self->ad_walkframe == 5.0f)) && (float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		self.set (&qfields::cnt, qbi::fabs (self->velocity.x + self->velocity.y));
		if (self->cnt > 50.0f)
		{
			qc::ad_monster_footstep (self, 0.0f);
		}
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
}

// ad/ad_player.qc:167
static void ad_player_run_nofeet_act (Ent self)
{
	QCPP_VM ();
	// void() ad_player_run_nofeet =[ $rockrun1, ad_player_run ] {
	if (qc::ad_frame_pause () != 0.0f)
	{
		return;
	}
	// self.weaponframe = ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	if (!self->velocity.x && !self->velocity.y)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
		game::playFrame (game::Fn (fnum::ad_player_stand1), self);
		return;
	}
	if (self->weapon == qk::IT_AXE)
	{
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $axrun1 + self.ad_walkframe;
		self.set (&qfields::frame, self->ad_walkframe);
	}
	else
	{
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		self.set (&qfields::frame, self->frame + self->ad_walkframe);
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
}

// ad/ad_player.qc:194
void ad_remoteplayer_run (Ent ad_targ)
{
	QCPP_FN (ad_remoteplayer_run);
	const SelfScope selfScope (ad_targ);
	game::playFrame (game::Fn (fnum::ad_player_run_nofeet));
}

// ad/ad_player.qc:698
void ad_set_suicide_frame (Ent self)
{
	QCPP_FN (ad_set_suicide_frame);
	// already gibbed
	if (self->ad_gibbed == 1.0f)
	{
		return;
	}
	// self.frame = $deatha11;
	self.set (&qfields::frame, 60.0f);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::deadflag, qk::DEAD_DEAD);
	self.set (&qfields::nextthink, -1.0f);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_player[] = {
	// ad/ad_player.qc:111
	{fnum::ad_player_stand1, 17, fnum::ad_player_stand1, ad_player_stand1_act}, // $axstnd1

	// ad/ad_player.qc:134
	{fnum::ad_player_run, 6, fnum::ad_player_run, ad_player_run_act}, // $rockrun1

	// ad/ad_player.qc:167
	{fnum::ad_player_run_nofeet, 6, fnum::ad_player_run, ad_player_run_nofeet_act}, // $rockrun1

};
// clang-format on
extern const game::FrameTable ad_player_frames {frames_ad_player, (int)Q_COUNTOF (frames_ad_player)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
