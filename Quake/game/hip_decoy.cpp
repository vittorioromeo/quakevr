// hip_decoy.cpp -- the game code of QuakeC's hip_decoy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/vr_util.h"
#include "gview/hip_decoy.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int decoy_stand1 = 6503;
constexpr int decoy_stand1_pain = 6504;
constexpr int decoy_walk1 = 6505;
constexpr int setup_decoy = 6506;
constexpr int monster_decoy = 6507;
constexpr int become_decoy = 6508;
constexpr int monster_use = 2451;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm misc_foot1_wav {56775}; // "misc/foot1.wav"
constexpr game::StrImm misc_foot2_wav {56777}; // "misc/foot2.wav"
constexpr game::StrImm misc_foot3_wav {56779}; // "misc/foot3.wav"
constexpr game::StrImm misc_foot4_wav {56781}; // "misc/foot4.wav"
constexpr game::StrImm misc_foot5_wav {56782}; // "misc/foot5.wav"
constexpr game::StrImm misc_foot6_wav {56783}; // "misc/foot6.wav"
constexpr game::StrImm misc_foot7_wav {56784}; // "misc/foot7.wav"
constexpr game::StrImm monster_can_t_find_target_at {56751}; // "Monster can't find target at "
constexpr game::StrImm monster_decoy {53626}; // "monster_decoy"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_decoy.qc:30
static void decoy_stand1_act (Ent)
{
	QCPP_VM ();
	// void()   decoy_stand1 =[  $axstnd1,   decoy_stand1  ]
	bi::ChangeYaw ();
	if (E (G->self)->walkframe >= 5.0f)
	{
		game::self ().set (&qfields::walkframe, 0.0f);
	}
	// self.frame = $stand1 + self.walkframe;
	game::self ().set (&qfields::frame, 12.0f + E (G->self)->walkframe);
	game::self ().set (&qfields::walkframe, E (G->self)->walkframe + 1.0f);
	if (G->time > E (G->self)->pausetime)
	{
		QCALLD (E (G->self)->th_walk);
	}
}

// hip_decoy.qc:42
void decoy_stand1_pain (Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::decoy_stand1_pain);
	game::playFrame (game::Fn (fnum::decoy_stand1));
}

// hip_decoy.qc:46
static void decoy_walk1_act (Ent self)
{
	QCPP_VM ();
	// void()   decoy_walk1 =[  $rockrun1,  decoy_walk1  ]
	bi::movetogoal (12.0f);
	self.set (&qfields::weaponframe, 0.0f);
	if (self->walkframe == 6.0f)
	{
		self.set (&qfields::walkframe, 0.0f);
	}
	if ((self->walkframe == 2.0f) || (self->walkframe == 5.0f))
	{
		float r = qbi::random ();
		if (r < 0.140000001f)
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot1_wav, 0.5f, qk::ATTN_NORM);
		}
		else if (r < 0.289999992f)
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot2_wav, 0.5f, qk::ATTN_NORM);
		}
		else if (r < 0.430000007f)
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot3_wav, 0.5f, qk::ATTN_NORM);
		}
		else if (r < 0.579999983f)
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot4_wav, 0.5f, qk::ATTN_NORM);
		}
		else if (r < 0.720000029f)
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot5_wav, 0.5f, qk::ATTN_NORM);
		}
		else if (r < 0.860000014f)
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot6_wav, 0.5f, qk::ATTN_NORM);
		}
		else
		{
			qc::VR_SoundVaried (self, qk::CHAN_AUTO, qstr::misc_foot7_wav, 0.5f, qk::ATTN_NORM);
		}
	}
	self.set (&qfields::frame, self->frame + self->walkframe);
	self.set (&qfields::walkframe, self->walkframe + 1.0f);
}

// hip_decoy.qc:81
void setup_decoy (Ent decoy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setup_decoy);
	decoy.set (&qfields::classname, qstr::monster_decoy);
	bi::setmodel (decoy, qstr::progs_player_mdl);
	bi::setsize (decoy, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	decoy.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	decoy.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	decoy.set (&qfields::movetype, qk::MOVETYPE_STEP);
	decoy.set (&qfields::health, 3000000.0f);
	decoy.set (&qfields::th_stand, game::Fn (fnum::decoy_stand1));
	decoy.set (&qfields::th_walk, game::Fn (fnum::decoy_walk1));
	decoy.set (&qfields::th_run, game::Fn (fnum::decoy_walk1));
	decoy.set (&qfields::th_missile, game::Fn (fnum::decoy_stand1));
	decoy.set (&qfields::th_pain, game::Fn (fnum::decoy_stand1_pain));
	decoy.set (&qfields::th_die, game::Fn (fnum::decoy_stand1));
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	decoy.set (&qfields::colormap, E (pl)->colormap);
}

/*QUAKED monster_decoy (1 0 0) (-16 -16 -24) (16 16 40)
*/
// hip_decoy.qc:108
void monster_decoy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_decoy);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	qc::setup_decoy (self);
	qc::walkmonster_start (self);
	G->total_monsters = G->total_monsters - 1.0f;
}

// hip_decoy.qc:122
void become_decoy (game::Str targ, glm::vec3 orig)
{
	QCPP_VM ();
	const FnFrame frame (fnum::become_decoy);
	G->hipdecoy = bi::spawn ();
	int decoy = I (OFS_RETURN);
	const SelfScope selfScope {Ent (decoy)};
	qc::setup_decoy (Ent (decoy));
	bi::setorigin (Ent (decoy), orig);
	Ent (decoy).set (&qfields::origin, orig);
	Ent (decoy).set (&qfields::target, targ);
	Ent (decoy).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (decoy).set (&qfields::ideal_yaw, qdot (E (decoy)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	if (!QI (E (decoy)->yaw_speed))
	{
		Ent (decoy).set (&qfields::yaw_speed, 20.0f);
	}
	Ent (decoy).set (&qfields::use, game::Fn (fnum::monster_use));
	Ent (decoy).set (&qfields::flags, (float)((int)E (decoy)->flags | (int)qk::FL_MONSTER));
	if (QI (QCPP_SNE (E (decoy)->target, I (616))))
	{
		Ent (decoy).set (&qfields::movetarget, bi::find (G->world, fld::targetname, E (decoy)->target));
		Ent (decoy).set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		Ent (decoy).set (&qfields::ideal_yaw, bi::vectoyaw (E (E (decoy)->goalentity)->origin - E (decoy)->origin));
		if (!E (decoy)->movetarget)
		{
			bi::dprint (qstr::monster_can_t_find_target_at);
			bi::dprint (bi::vtos (E (decoy)->origin));
			bi::dprint (qstr::nl);
		}
		if (QCPP_SEQ (E (E (decoy)->movetarget)->classname, qstr::path_corner))
		{
			QCALLD (E (decoy)->th_walk);
		}
		else
		{
			Ent (decoy).set (&qfields::pausetime, 100000000.0f);
		}
		QCALLD (E (decoy)->th_stand);
	}
	else
	{
		Ent (decoy).set (&qfields::pausetime, 100000000.0f);
		QCALLD (E (decoy)->th_stand);
	}
	Ent (decoy).set (&qfields::nextthink, E (decoy)->nextthink + (qbi::random () * 0.5f));
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_hip_decoy[] = {
	// hip_decoy.qc:30
	{fnum::decoy_stand1, 17, fnum::decoy_stand1, decoy_stand1_act}, // $axstnd1

	// hip_decoy.qc:46
	{fnum::decoy_walk1, 6, fnum::decoy_walk1, decoy_walk1_act}, // $rockrun1
};
// clang-format on
extern const game::FrameTable hip_decoy_frames {frames_hip_decoy, (int)Q_COUNTOF (frames_hip_decoy)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
