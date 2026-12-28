// ad_ai_tether.cpp -- the game code of QuakeC's ad/ad_ai_tether.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "gview/ad/ad_ai_tether.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_display_tethersystem = 10111;
constexpr int ad_setup_tethersystem = 10112;
constexpr int ad_check_tethersystem = 10113;
constexpr int ad_check_tethertimer = 10114;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm active_no_nl {67582}; // ") Active (NO)\n"
constexpr game::StrImm active_yes_nl {67581}; // ") Active (YES)\n"
constexpr game::StrImm class_ {67580}; // "Class ("
constexpr game::StrImm dist_max {67583}; // "Dist Max ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enemy {67585}; // ") Enemy ("
constexpr game::StrImm nl {67579}; // "...............\n"
constexpr game::StrImm nl_2 {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_3 {62831}; // ")\n"
constexpr game::StrImm nl_4 {53510}; // "\n"
constexpr game::StrImm no_range_attack_for {67589}; // "........ No range attack for "
constexpr game::StrImm pause {67588}; // ") Pause ("
constexpr game::StrImm tether {67584}; // ") Tether ("
constexpr game::StrImm turn {67587}; // ") Turn ("
constexpr game::StrImm wait_time {67586}; // "Wait time ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_tether.qc:32
void ad_display_tethersystem (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_tethersystem);
	glm::vec3 ad_org;
	if (E (ad_targ)->ad_tethertarg)
	{
		if (E (E (ad_targ)->ad_tethertarg)->ad_bsporigin != 0.0f)
		{
			ad_org = qc::ad_bmodel_origin (E (ad_targ)->ad_tethertarg);
		}
		else
		{
			ad_org = E (E (ad_targ)->ad_tethertarg)->origin;
		}
	}
	else
	{
		ad_org = E (ad_targ)->origin;
	}
	self.set (&qfields::ad_tetherdist, qbi::vlen (E (ad_targ)->origin - ad_org));
	if (E (ad_targ)->enemy)
	{
		ad_targ.set (&qfields::ad_tetherenemy, qbi::vlen (E (E (ad_targ)->enemy)->origin - ad_org));
	}
	else
	{
		ad_targ.set (&qfields::ad_tetherenemy, 0.0f);
	}
	game::dprint (qstr::nl, qstr::nl_2, qstr::class_, E (ad_targ)->classname);
	if (E (ad_targ)->ad_tethered != 0.0f)
	{
		bi::dprint (qstr::active_yes_nl);
	}
	else
	{
		bi::dprint (qstr::active_no_nl);
	}
	game::dprint (qstr::dist_max,
	              E (ad_targ)->ad_tetherrange,
	              qstr::tether,
	              E (ad_targ)->ad_tetherdist,
	              qstr::enemy,
	              E (ad_targ)->ad_tetherenemy,
	              qstr::nl_3,
	              qstr::wait_time,
	              E (ad_targ)->ad_tetherwait,
	              qstr::turn,
	              E (ad_targ)->ad_tetherturn,
	              qstr::pause,
	              E (ad_targ)->ad_tetherpause,
	              qstr::nl_3,
	              qstr::nl_2);
}

// ad/ad_ai_tether.qc:69
void ad_setup_tethersystem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_tethersystem);
	if (QI (QCPP_SNE (self->ad_tethertarget, qstr::empty)))
	{
		if (!self->ad_th_missile)
		{
			game::dprint (qstr::no_range_attack_for, self->ad_tethertarget, qstr::nl_4);
			self.set (&qfields::ad_tethertarget, qstr::empty);
			return;
		}
		self.set (&qfields::ad_tethertarg, bi::find (G->world, fld::targetname, self->ad_tethertarget));
		if (self->ad_tethertarg != G->world)
		{
			self.set (&qfields::ad_tethered, 1.0f);
			self.set (&qfields::ad_tetherlock, 0.0f);
			if (self->ad_tetherrange < 32.0f)
			{
				self.set (&qfields::ad_tetherrange, qk::ad_TETHER_RADIUS);
			}
			if (self->ad_tetherwait <= 0.0f)
			{
				self.set (&qfields::ad_tetherwait, qk::ad_TETHER_WAIT);
			}
			self.set (&qfields::ad_tetherenemy, 0.0f);
			self.set (&qfields::ad_tetherdist, 0.0f);
			self.set (&qfields::ad_tethertimer, qk::ad_LARGE_TIMER);
			if (!self->ad_th_tether)
			{
				self.set (&qfields::ad_th_tether, self->ad_th_missile);
			}
			self.set (&qfields::ad_tethertarget, qstr::empty);
		}
	}
}

// ad/ad_ai_tether.qc:109
float ad_check_tethersystem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_tethersystem);
	glm::vec3 ad_org;
	if (self->ad_tethered == 0.0f)
	{
		return 0.0f;
	}
	if (E (self->ad_tethertarg)->ad_bsporigin != 0.0f)
	{
		ad_org = qc::ad_bmodel_origin (self->ad_tethertarg);
	}
	else
	{
		ad_org = E (self->ad_tethertarg)->origin;
	}
	F (OFS_RETURN) = qbi::vlen (self->origin - ad_org);
	self.set (&qfields::ad_tetherdist, F (OFS_RETURN));
	if (self->enemy)
	{
		F (OFS_RETURN) = qbi::vlen (E (self->enemy)->origin - ad_org);
		self.set (&qfields::ad_tetherenemy, F (OFS_RETURN));
	}
	else
	{
		self.set (&qfields::ad_tetherenemy, 0.0f);
	}
	self.set (&qfields::ad_tetherlock, 0.0f);
	if (self->ad_tetherdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	float t0 = qc::ad_infront (self, self->ad_tethertarg);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (self, self->enemy);
	}
	if (t0 && F (OFS_RETURN))
	{
		return 0.0f;
	}
	if (G->ad_enemy_vis != 0.0f)
	{
		return 1.0f;
	}
	if (self->ad_passive_mode != 0.0f)
	{
		self.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_RESET);
		return 0.0f;
	}
	if (self->ad_tetherpause > 0.0f)
	{
		if (qbi::random () <= self->ad_tetherpause)
		{
			return 1.0f;
		}
		// Save for later
	}
	self.set (&qfields::ad_tetherfocus, self->enemy);
	self.set (&qfields::ad_movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::enemy, G->world);
	self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	// Wait for enemy
	self.set (&qfields::think, self->ad_th_stand);
	self.set (&qfields::ad_tethertimer, G->time + self->ad_tetherwait);
	return 0.0f;
}

// ad/ad_ai_tether.qc:166
void ad_check_tethertimer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_tethertimer);
	// System active?
	if (self->ad_tethered == 0.0f)
	{
		return;
	}
	// No target active
	if (!self->ad_tethertarg)
	{
		return;
	}
	// In combat?
	if (self->enemy)
	{
		return;
	}
	if (self->ad_tethertimer < G->time)
	{
		// Make sure not set
		self.set (&qfields::ad_tetherlock, 0.0f);
		float t0 = self->ad_tethertarg.bits ();
		self.set (&qfields::ad_movetarget, Ent (QI (t0)));
		self.set (&qfields::goalentity, Ent (QI (t0)));
		// Timer no longer needed
		self.set (&qfields::ad_tethertimer, qk::ad_LARGE_TIMER);
		// Start walking
		self.set (&qfields::ad_pausetime, 0.0f);
		return;
	}
	if (self->ad_tetherturn && self->ad_tetherfocus.bits ())
	{
		self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->ad_tetherfocus)->origin - self->origin));
		bi::ChangeYaw ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
