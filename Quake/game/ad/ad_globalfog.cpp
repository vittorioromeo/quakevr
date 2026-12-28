// ad_globalfog.cpp -- the game code of QuakeC's ad/ad_globalfog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_globalfog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int ad_fog_currcol = 3163;
constexpr int ad_fog_diffcol = 3169;
constexpr int ad_fog_diffcol_y = 3170;
constexpr int ad_fog_diffcol_z = 3171;
constexpr int ad_fog_currcol_y = 3164;
constexpr int ad_fog_currcol_z = 3165;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_lftos = 9833;
constexpr int ad_fog_check_range = 9834;
constexpr int ad_change_fog = 9835;
constexpr int ad_fog_controller_think = 9836;
constexpr int ad_fade_fog = 9837;
constexpr int ad_setup_fog_controller = 9838;
constexpr int ad_change_skyfog = 9839;
constexpr int ad_skyfog_controller_think = 9840;
constexpr int ad_fade_skyfog = 9841;
constexpr int ad_setup_skyfog_controller = 9842;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dot {58847}; // "."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_2 {66950}; // "0."
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_nl_nl_fog {66951}; // "\n\n\nfog "
constexpr game::StrImm nl_nl_nl_r_skyfog {66952}; // "\n\n\nr_skyfog "
constexpr game::StrImm space {53739}; // " "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_globalfog.qc:23
void ad_lftos (Ent ad_str_player, float ad_str_num, float ad_topbit, float ad_botbit, float ad_buffer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lftos);
	[[maybe_unused]] float ad_str_remain;
	float ad_str_result;
	// Upper number length
	float ad_str_counter = ad_topbit;
	// Setup initial base 10 power for checking
	float ad_str_pow = qc::ad_mathlib_powbit (ad_topbit, 10.0f);
	// Decimal point been done yet
	ad_str_remain = 0.0f;
	// First non-zero digit printed
	float ad_str_first = 0.0f;
	if (ad_str_num < 0.0f)
	{
		if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
		{
			qc::stuffcmd (ad_str_player, qstr::dash);
		}
		else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
		{
			qc::sprint (ad_str_player, qstr::dash);
		}
		else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
		{
			bi::dprint (qstr::dash);
		}
	}
	ad_str_num = qbi::fabs (ad_str_num);
	if (ad_str_num > ad_str_pow)
	{
		ad_str_num = ad_str_num - (qbi::floor (ad_str_num / ad_str_pow) * ad_str_pow);
	}
	while (frame.turn () && (ad_str_counter > 0.0f))
	{
		ad_str_pow = ad_str_pow / 10.0f;
		ad_str_result = qbi::floor ((ad_str_num / ad_str_pow) + 0.00999999978f);
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		if ((ad_str_counter > 1.0f) && (ad_str_result == 0.0f) && (ad_str_first == 0.0f))
		{
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
			{
				qc::stuffcmd (ad_str_player, qstr::space);
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
			{
				qc::sprint (ad_str_player, qstr::space);
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
			{
				bi::dprint (qstr::space);
			}
		}
		else if ((ad_str_result > 0.0f) || ad_str_first)
		{
			ad_str_first = 1.0f;
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
			{
				qc::stuffcmd (ad_str_player, game::Str (QI (bi::ftos (ad_str_result).bits ())));
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
			{
				qc::sprint (ad_str_player, game::Str (QI (bi::ftos (ad_str_result).bits ())));
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
			{
				game::dprint (ad_str_result);
			}
		}
		ad_str_num = ad_str_num - (ad_str_result * ad_str_pow);
		ad_str_counter = ad_str_counter - 1.0f;
	}
	if (ad_botbit <= 0.0f)
	{
		if (!QI (ad_str_first))
		{
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
			{
				qc::stuffcmd (ad_str_player, qstr::n0);
				return;
			}
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
			{
				qc::sprint (ad_str_player, qstr::n0);
				return;
			}
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
			{
				bi::dprint (qstr::n0);
			}
		}
		return;
	}
	if (ad_str_counter < 1.0f)
	{
		if (!QI (ad_str_first))
		{
			ad_str_first = 1.0f;
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
			{
				qc::stuffcmd (ad_str_player, qstr::n0_2);
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
			{
				qc::sprint (ad_str_player, qstr::n0_2);
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
			{
				bi::dprint (qstr::n0_2);
			}
		}
		else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
		{
			qc::stuffcmd (ad_str_player, qstr::dot);
		}
		else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
		{
			qc::sprint (ad_str_player, qstr::dot);
		}
		else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
		{
			bi::dprint (qstr::dot);
		}
		if (ad_botbit < 1.0f)
		{
			ad_botbit = 1.0f;
		}
		ad_str_counter = ad_botbit;
		while (frame.turn () && (ad_botbit > 0.0f))
		{
			ad_str_num = ad_str_num * 10.0f;
			ad_botbit = ad_botbit + -1.0f;
		}
		ad_str_pow = qc::ad_mathlib_powbit (ad_str_counter, 10.0f);
	}
	while (frame.turn () && (ad_str_counter > 0.0f))
	{
		ad_str_pow = ad_str_pow / 10.0f;
		ad_str_result = qbi::floor ((ad_str_num / ad_str_pow) + 0.00999999978f);
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		if ((ad_str_result > 0.0f) || ad_str_first)
		{
			ad_str_first = 1.0f;
			if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_STUFFCMD) != 0.0f)
			{
				qc::stuffcmd (ad_str_player, game::Str (QI (bi::ftos (ad_str_result).bits ())));
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_SPRINT) != 0.0f)
			{
				qc::sprint (ad_str_player, game::Str (QI (bi::ftos (ad_str_result).bits ())));
			}
			else if ((float)((int)ad_buffer & (int)qk::ad_BUFFER_DPRINT) != 0.0f)
			{
				game::dprint (ad_str_result);
			}
		}
		ad_str_num = ad_str_num - (ad_str_result * ad_str_pow);
		ad_str_counter = ad_str_counter - 1.0f;
	}
}

// ad/ad_globalfog.qc:149
float ad_fog_check_range (float ad_fogrange)
{
	const FnFrame frame (fnum::ad_fog_check_range);
	if (ad_fogrange < 0.00999999978f)
	{
		return 0.00999999978f;
	}
	if (ad_fogrange > 1.0f)
	{
		return 1.0f;
	}
	return qbi::fabs (ad_fogrange);
}

// ad/ad_globalfog.qc:159
void ad_change_fog (Ent ad_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_change_fog);
	if (!G->ad_fog_control)
	{
		return;
	}
	if (qc::VR_AD_Fog (ad_client, E (G->ad_fog_control)->ad_fog_currden, E (G->ad_fog_control)->ad_fog_currcol) != 0.0f)
	{
		return;
	}
	qc::stuffcmd (ad_client, qstr::nl_nl_nl_fog);
	qc::ad_lftos (ad_client, E (G->ad_fog_control)->ad_fog_currden, 2.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
	qc::stuffcmd (ad_client, qstr::space);
	qc::ad_lftos (ad_client, E (G->ad_fog_control)->ad_fog_currcol.x, 1.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
	qc::stuffcmd (ad_client, qstr::space);
	qc::ad_lftos (ad_client, E (G->ad_fog_control)->ad_fog_currcol.y, 1.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
	qc::stuffcmd (ad_client, qstr::space);
	qc::ad_lftos (ad_client, E (G->ad_fog_control)->ad_fog_currcol.z, 1.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
	if (G->ad_ext_dpfog != 0.0f)
	{
		qc::stuffcmd (ad_client, qstr::space);
		qc::stuffcmd (ad_client, game::Str (QI (E (G->ad_fog_control)->ad_fog_dpextra.bits ())));
	}
	qc::stuffcmd (ad_client, qstr::nl);
}

// ad/ad_globalfog.qc:194
void ad_fog_controller_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fog_controller_think);
	if (self->state == qk::ad_STATE_SETUP)
	{
		// if (self.ad_fog_difftime <= ad_FADEFOG_TIME) {
		if (self->ad_fog_difftime <= 0.0500000007f)
		{
			self.set (&qfields::state, qk::ad_STATE_OFF);
			self.set (&qfields::ad_fog_currden, self->ad_fog_targden);
			self.set (&qfields::ad_fog_currcol, self->ad_fog_targcol);
			qc::ad_change_fog (self->owner);
		}
		else
		{
			self.set (&qfields::state, qk::ad_STATE_ON);
			// self.ad_fog_steptime = self.ad_fog_difftime / ad_FADEFOG_TIME;
			self.set (&qfields::ad_fog_steptime, self->ad_fog_difftime / 0.0500000007f);
			// self.ad_fog_difftime = self.ad_fog_steptime * ad_FADEFOG_TIME;
			self.set (&qfields::ad_fog_difftime, self->ad_fog_steptime * 0.0500000007f);
			self.set (&qfields::ad_fog_diffden, self->ad_fog_targden - self->ad_fog_currden);
			self.set (&qfields::ad_fog_diffcol, self->ad_fog_targcol - self->ad_fog_currcol);
			self.set (&qfields::ad_fog_diffden, self->ad_fog_diffden / self->ad_fog_steptime);
			QSETF (self, fld::ad_fog_diffcol, 448083, self->ad_fog_diffcol.x / self->ad_fog_steptime);
			QSETF (self, fld::ad_fog_diffcol_y, 448088, self->ad_fog_diffcol.y / self->ad_fog_steptime);
			QSETF (self, fld::ad_fog_diffcol_z, 448093, self->ad_fog_diffcol.z / self->ad_fog_steptime);
		}
	}
	else
	{
		if ((self->ad_fog_steptime < 0.0f) && (self->state != qk::ad_STATE_OFF))
		{
			self.set (&qfields::state, qk::ad_STATE_OFF);
			self.set (&qfields::ad_fog_currden, self->ad_fog_targden);
			self.set (&qfields::ad_fog_currcol, self->ad_fog_targcol);
			if (self->ad_fog_currden < 0.0f)
			{
				self.set (&qfields::ad_fog_currden, 0.0f);
			}
			if (self->ad_fog_currden > 99.0f)
			{
				self.set (&qfields::ad_fog_currden, 99.0f);
			}
			QSETF (self, fld::ad_fog_currcol, 448123, qc::ad_fog_check_range (self->ad_fog_currcol.x));
			QSETF (self, fld::ad_fog_currcol_y, 448127, qc::ad_fog_check_range (self->ad_fog_currcol.y));
			QSETF (self, fld::ad_fog_currcol_z, 448131, qc::ad_fog_check_range (self->ad_fog_currcol.z));
			qc::ad_change_fog (self->owner);
		}
		else if (self->state == qk::ad_STATE_ON)
		{
			self.set (&qfields::ad_fog_steptime, self->ad_fog_steptime - 1.0f);
			self.set (&qfields::ad_fog_currden, self->ad_fog_currden + self->ad_fog_diffden);
			self.set (&qfields::ad_fog_currcol, self->ad_fog_currcol + self->ad_fog_diffcol);
			qc::ad_change_fog (self->owner);
		}
	}
	self.set (&qfields::think, game::Fn (fnum::ad_fog_controller_think));
	// self.nextthink = time + ad_FADEFOG_TIME;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_globalfog.qc:277
void ad_fade_fog (float ad_gf_den, glm::vec3 ad_gf_col, float ad_gf_time)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fade_fog);
	if (!G->ad_fog_control)
	{
		return;
	}
	if (ad_gf_den < 0.0f)
	{
		ad_gf_den = 0.0f;
	}
	if (ad_gf_den > 99.0f)
	{
		ad_gf_den = 99.0f;
	}
	ad_gf_col.x = qc::ad_fog_check_range (ad_gf_col.x);
	ad_gf_col.y = qc::ad_fog_check_range (ad_gf_col.y);
	ad_gf_col.z = qc::ad_fog_check_range (ad_gf_col.z);
	G->ad_fog_control.set (&qfields::ad_fog_targden, ad_gf_den);
	G->ad_fog_control.set (&qfields::ad_fog_targcol, ad_gf_col);
	G->ad_fog_control.set (&qfields::ad_fog_difftime, ad_gf_time);
	G->ad_fog_control.set (&qfields::state, qk::ad_STATE_SETUP);
}

// ad/ad_globalfog.qc:303
void ad_setup_fog_controller (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_fog_controller);
	if (!G->ad_fog_control)
	{
		G->ad_fog_active = 0.0f;
		G->ad_fog_control = Ent (bi::spawn ().ofs ());
		// Link back to client
		G->ad_fog_control.set (&qfields::owner, self);
		G->ad_fog_control.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
		// No world interaction
		G->ad_fog_control.set (&qfields::solid, qk::SOLID_NOT);
		// Static item, no movement
		G->ad_fog_control.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (G->ad_fog_control, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setsize (G->ad_fog_control, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		if (E (G->world)->fog_density <= 0.0f)
		{
			// out of sync
			G->ad_fog_active = 0.0f;
			// Bad default
			G->ad_fog_control.set (&qfields::ad_fog_currden, qk::ad_DEF_FOGDEN);
			// Target
			G->ad_fog_control.set (&qfields::ad_fog_targden, qk::ad_DEF_FOGDEN);
			// engine and QC insync
		}
		else
		{
			G->ad_fog_active = 1.0f;
			G->ad_fog_control.set (&qfields::ad_fog_currden, E (G->world)->fog_density);
			G->ad_fog_control.set (&qfields::ad_fog_targden, E (G->world)->fog_density);
			// Difference
		}
		G->ad_fog_control.set (&qfields::ad_fog_diffden, 0.0f);
		if (qc::ad_CheckZeroVector (E (G->world)->ad_fog_colour) != 0.0f)
		{
			// out of sync
			G->ad_fog_active = 0.0f;
			// Bad Default
			G->ad_fog_control.set (&qfields::ad_fog_currcol, qk::ad_DEF_FOGCOL);
			// Target
			G->ad_fog_control.set (&qfields::ad_fog_targcol, qk::ad_DEF_FOGCOL);
			// engine and QC insync
		}
		else
		{
			G->ad_fog_active = 1.0f;
			G->ad_fog_control.set (&qfields::ad_fog_currcol, E (G->world)->ad_fog_colour);
			G->ad_fog_control.set (&qfields::ad_fog_targcol, E (G->world)->ad_fog_colour);
			// Difference
		}
		G->ad_fog_control.set (&qfields::ad_fog_diffcol, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QCPP_SEQ (E (G->world)->ad_fog_dpextra, qstr::empty))
		{
			G->ad_fog_control.set (&qfields::ad_fog_dpextra, game::Str (G->ad_DEF_FOGEXT));
		}
		else
		{
			G->ad_fog_control.set (&qfields::ad_fog_dpextra, E (G->world)->ad_fog_dpextra);
			// Not fading atm
		}
		G->ad_fog_control.set (&qfields::state, qk::ad_STATE_OFF);
		// fading fog time (seconds)
		G->ad_fog_control.set (&qfields::ad_fog_difftime, 0.0f);
		// How many steps to fade
		G->ad_fog_control.set (&qfields::ad_fog_steptime, 0.0f);
		G->ad_fog_control.set (&qfields::think, game::Fn (fnum::ad_fog_controller_think));
		// ad_fog_control.nextthink = time + ad_FADEFOG_TIME;
		G->ad_fog_control.set (&qfields::nextthink, G->time + 0.0500000007f);
		if (G->ad_fog_active != 0.0f)
		{
			qc::ad_change_fog (self);
		}
	}
}

// ad/ad_globalfog.qc:369
void ad_change_skyfog (Ent ad_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_change_skyfog);
	if (!G->ad_skyfog_control)
	{
		return;
	}
	if (qc::VR_AD_SkyFog (ad_client, E (G->ad_skyfog_control)->ad_skyfog_currden) != 0.0f)
	{
		return;
	}
	qc::stuffcmd (ad_client, qstr::nl_nl_nl_r_skyfog);
	qc::ad_lftos (ad_client, E (G->ad_skyfog_control)->ad_skyfog_currden, 1.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
	qc::stuffcmd (ad_client, qstr::nl);
}

// ad/ad_globalfog.qc:384
void ad_skyfog_controller_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skyfog_controller_think);
	if (self->state == qk::ad_STATE_SETUP)
	{
		// if (self.ad_skyfog_difftime <= ad_FADEFOG_TIME) {
		if (self->ad_skyfog_difftime <= 0.0500000007f)
		{
			self.set (&qfields::state, qk::ad_STATE_OFF);
			self.set (&qfields::ad_skyfog_currden, self->ad_skyfog_targden);
			qc::ad_change_skyfog (self->owner);
		}
		else
		{
			self.set (&qfields::state, qk::ad_STATE_ON);
			// self.ad_skyfog_steptime = self.ad_skyfog_difftime / ad_FADEFOG_TIME;
			self.set (&qfields::ad_skyfog_steptime, self->ad_skyfog_difftime / 0.0500000007f);
			// self.ad_skyfog_difftime = self.ad_skyfog_steptime * ad_FADEFOG_TIME;
			self.set (&qfields::ad_skyfog_difftime, self->ad_skyfog_steptime * 0.0500000007f);
			self.set (&qfields::ad_skyfog_diffden, self->ad_skyfog_targden - self->ad_skyfog_currden);
			self.set (&qfields::ad_skyfog_diffden, self->ad_skyfog_diffden / self->ad_skyfog_steptime);
		}
	}
	else
	{
		if ((self->ad_skyfog_steptime < 0.0f) && (self->state != qk::ad_STATE_OFF))
		{
			self.set (&qfields::state, qk::ad_STATE_OFF);
			self.set (&qfields::ad_skyfog_currden, self->ad_skyfog_targden);
			self.set (&qfields::ad_skyfog_currden, qc::ad_fog_check_range (self->ad_skyfog_currden));
			qc::ad_change_skyfog (self->owner);
		}
		else if (self->state == qk::ad_STATE_ON)
		{
			self.set (&qfields::ad_skyfog_steptime, self->ad_skyfog_steptime - 1.0f);
			self.set (&qfields::ad_skyfog_currden, self->ad_skyfog_currden + self->ad_skyfog_diffden);
			qc::ad_change_skyfog (self->owner);
		}
	}
	self.set (&qfields::think, game::Fn (fnum::ad_skyfog_controller_think));
	// self.nextthink = time + ad_FADEFOG_TIME;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_globalfog.qc:433
void ad_fade_skyfog (float ad_gf_den, float ad_gf_time)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fade_skyfog);
	if (!G->ad_skyfog_control)
	{
		return;
	}
	ad_gf_den = qc::ad_fog_check_range (ad_gf_den);
	G->ad_skyfog_control.set (&qfields::ad_skyfog_targden, ad_gf_den);
	G->ad_skyfog_control.set (&qfields::ad_skyfog_difftime, ad_gf_time);
	G->ad_skyfog_control.set (&qfields::state, qk::ad_STATE_SETUP);
}

// ad/ad_globalfog.qc:452
void ad_setup_skyfog_controller (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_skyfog_controller);
	if (!G->ad_skyfog_control)
	{
		G->ad_skyfog_active = 0.0f;
		G->ad_skyfog_control = Ent (bi::spawn ().ofs ());
		// Link back to client
		G->ad_skyfog_control.set (&qfields::owner, self);
		G->ad_skyfog_control.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
		// No world interaction
		G->ad_skyfog_control.set (&qfields::solid, qk::SOLID_NOT);
		// Static item, no movement
		G->ad_skyfog_control.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (G->ad_skyfog_control, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setsize (G->ad_skyfog_control, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		if (E (G->world)->ad_skyfog_density <= 0.0f)
		{
			// out of sync
			G->ad_skyfog_active = 0.0f;
			// Bad default
			G->ad_skyfog_control.set (&qfields::ad_skyfog_currden, qk::ad_DEF_SKYFOGDEN);
			// Target
			G->ad_skyfog_control.set (&qfields::ad_skyfog_targden, qk::ad_DEF_SKYFOGDEN);
			// engine and QC insync
		}
		else
		{
			G->ad_skyfog_active = 1.0f;
			G->ad_skyfog_control.set (&qfields::ad_skyfog_currden, E (G->world)->ad_skyfog_density);
			G->ad_skyfog_control.set (&qfields::ad_skyfog_targden, E (G->world)->ad_skyfog_density);
			// Difference
		}
		G->ad_skyfog_control.set (&qfields::ad_skyfog_diffden, 0.0f);
		// Not fading atm
		G->ad_skyfog_control.set (&qfields::state, qk::ad_STATE_OFF);
		// fading sky fog time (seconds)
		G->ad_skyfog_control.set (&qfields::ad_skyfog_difftime, 0.0f);
		// How many steps to fade
		G->ad_skyfog_control.set (&qfields::ad_skyfog_steptime, 0.0f);
		G->ad_skyfog_control.set (&qfields::think, game::Fn (fnum::ad_skyfog_controller_think));
		// ad_skyfog_control.nextthink = time + ad_FADEFOG_TIME;
		G->ad_skyfog_control.set (&qfields::nextthink, G->time + 0.0500000007f);
		if (G->ad_skyfog_active != 0.0f)
		{
			qc::ad_change_skyfog (self);
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
