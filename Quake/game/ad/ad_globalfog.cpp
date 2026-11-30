// ad_globalfog.cpp -- the game code of QuakeC's ad/ad_globalfog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_globalfog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_fog_currcol = 3163;
constexpr int ad_fog_diffcol = 3169;
constexpr int ad_fog_diffcol_y = 3170;
constexpr int ad_fog_diffcol_z = 3171;
constexpr int ad_fog_currcol_y = 3164;
constexpr int ad_fog_currcol_z = 3165;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_globalfog.qc:23
void ad_lftos (int ad_str_player, float ad_str_num, float ad_topbit, float ad_botbit, float ad_buffer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lftos, 4);
	[[maybe_unused]] float ad_str_remain;
	float ad_str_counter, ad_str_pow, ad_str_result, ad_str_first, t0;
	// ad_str_counter = ad_topbit;  // Upper number length
	ad_str_counter = ad_topbit;
	// ad_str_pow = ad_mathlib_powbit(ad_topbit,10);// Setup initial base 10 power for checking
	ad_str_pow = qc::ad_mathlib_powbit(ad_topbit, 10.0f);
	// ad_str_remain = ad_FALSE;   // Decimal point been done yet
	ad_str_remain = G->cVR_OffHand;
	// ad_str_first = ad_FALSE;   // First non-zero digit printed
	ad_str_first = G->cVR_OffHand;
	// if (ad_str_num < 0) {
	if (ad_str_num < 0.0f)
	{
		// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, "-");
		if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
		{
			qc::stuffcmd(ad_str_player, QSTR(58150, "-"));
			// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, "-");
		}
		else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint(ad_str_player, QSTR(58150, "-"));
			// else if (ad_buffer & ad_BUFFER_DPRINT) dprint("-");
		}
		else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(58150, "-"));
		}
		// ad_str_num = fabs(ad_str_num);
	}
	ad_str_num = qbi::fabs(ad_str_num);
	// if (ad_str_num > ad_str_pow)
	if (ad_str_num > ad_str_pow)
	{
		// ad_str_num = ad_str_num - (floor(ad_str_num / ad_str_pow) * ad_str_pow);
		t0 = qbi::floor(ad_str_num / ad_str_pow) * ad_str_pow;
		ad_str_num = ad_str_num - t0;
	}
	// while(ad_str_counter > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_str_counter > 0.0f)) break;
		// ad_str_pow = ad_str_pow / 10;
		ad_str_pow = ad_str_pow / 10.0f;
		// ad_str_result = floor((ad_str_num / ad_str_pow)+0.01);
		ad_str_result = qbi::floor((ad_str_num / ad_str_pow) + 0.00999999978f);
		// if (ad_str_result > 9) ad_str_result = 9;
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		// if (ad_str_result < 1) ad_str_result = 0;
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		// if (ad_str_counter > 1 && ad_str_result == 0 && ad_str_first == ad_FALSE) {
		t0 = (ad_str_counter > 1.0f) && (ad_str_result == 0.0f);
		if (t0 && (ad_str_first == G->cVR_OffHand))
		{
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, " ");
			if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
			{
				qc::stuffcmd(ad_str_player, QSTR(53739, " "));
				// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, " ");
			}
			else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				qc::sprint(ad_str_player, QSTR(53739, " "));
				// else if (ad_buffer & ad_BUFFER_DPRINT) dprint(" ");
			}
			else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(53739, " "));
			}
			// else if (ad_str_result > 0 || ad_str_first) {
		}
		else if ((ad_str_result > 0.0f) || ad_str_first)
		{
			// ad_str_first = ad_TRUE;
			ad_str_first = G->TRUE_;
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, ftos(ad_str_result));
			if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
			{
				QBUILTIN(qb::ftos, ad_str_result);
				qc::stuffcmd(ad_str_player, QI(F(OFS_RETURN)));
				// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, ftos(ad_str_result));
			}
			else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QBUILTIN(qb::ftos, ad_str_result);
				qc::sprint(ad_str_player, QI(F(OFS_RETURN)));
				// else if (ad_buffer & ad_BUFFER_DPRINT) dprint(ftos(ad_str_result));
			}
			else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_str_result));
			}
			// ad_str_num = ad_str_num - (ad_str_result * ad_str_pow);
		}
		ad_str_num = ad_str_num - (ad_str_result * ad_str_pow);
		// ad_str_counter = ad_str_counter - 1;
		ad_str_counter = ad_str_counter - 1.0f;
	}
	// }
	// if (ad_botbit <= 0) {
	if (ad_botbit <= 0.0f)
	{
		// if (!ad_str_first) {
		if (!QI(ad_str_first))
		{
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, "0");
			if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
			{
				qc::stuffcmd(ad_str_player, QSTR(53525, "0"));
				// return;
				return;
			}
			// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, "0");
			if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				qc::sprint(ad_str_player, QSTR(53525, "0"));
				// return;
				return;
			}
			// else if (ad_buffer & ad_BUFFER_DPRINT) dprint("0");
			if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(53525, "0"));
			}
			// return;
		}
		return;
	}
	// if (ad_str_counter < 1) {
	if (ad_str_counter < 1.0f)
	{
		// if (!ad_str_first) {
		if (!QI(ad_str_first))
		{
			// ad_str_first = ad_TRUE;
			ad_str_first = G->TRUE_;
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, "0.");
			if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
			{
				qc::stuffcmd(ad_str_player, QSTR(66950, "0."));
				// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, "0.");
			}
			else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				qc::sprint(ad_str_player, QSTR(66950, "0."));
				// else if (ad_buffer & ad_BUFFER_DPRINT) dprint("0.");
			}
			else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(66950, "0."));
			}
			// else {
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, ".");
		}
		else if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
		{
			qc::stuffcmd(ad_str_player, QSTR(58847, "."));
			// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, ".");
		}
		else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint(ad_str_player, QSTR(58847, "."));
			// else if (ad_buffer & ad_BUFFER_DPRINT) dprint(".");
		}
		else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(58847, "."));
		}
		// if (ad_botbit <1) ad_botbit=1;
		if (ad_botbit < 1.0f)
		{
			ad_botbit = 1.0f;
		}
		// ad_str_counter = ad_botbit;
		ad_str_counter = ad_botbit;
		// while (ad_botbit > 0) {
		for (;;)
		{
			frame.loop (2);
			if (!(ad_botbit > 0.0f)) break;
			// ad_str_num = ad_str_num * 10;
			ad_str_num = ad_str_num * 10.0f;
			// ad_botbit = ad_botbit -1;
			ad_botbit = ad_botbit + -1.0f;
		}
		// }
		// ad_str_pow = ad_mathlib_powbit(ad_str_counter,10);
		ad_str_pow = qc::ad_mathlib_powbit(ad_str_counter, 10.0f);
	}
	// while(ad_str_counter > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_str_counter > 0.0f)) break;
		// ad_str_pow = ad_str_pow / 10;
		ad_str_pow = ad_str_pow / 10.0f;
		// ad_str_result = floor((ad_str_num / ad_str_pow)+0.01);
		ad_str_result = qbi::floor((ad_str_num / ad_str_pow) + 0.00999999978f);
		// if (ad_str_result > 9) ad_str_result = 9;
		if (ad_str_result > 9.0f)
		{
			ad_str_result = 9.0f;
		}
		// if (ad_str_result < 1) ad_str_result = 0;
		if (ad_str_result < 1.0f)
		{
			ad_str_result = 0.0f;
		}
		// if (ad_str_result > 0 || ad_str_first) {
		if ((ad_str_result > 0.0f) || ad_str_first)
		{
			// ad_str_first = ad_TRUE;
			ad_str_first = G->TRUE_;
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, ftos(ad_str_result));
			if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
			{
				QBUILTIN(qb::ftos, ad_str_result);
				qc::stuffcmd(ad_str_player, QI(F(OFS_RETURN)));
				// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, ftos(ad_str_result));
			}
			else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QBUILTIN(qb::ftos, ad_str_result);
				qc::sprint(ad_str_player, QI(F(OFS_RETURN)));
				// else if (ad_buffer & ad_BUFFER_DPRINT) dprint(ftos(ad_str_result));
			}
			else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_str_result));
			}
			// ad_str_num = ad_str_num - (ad_str_result * ad_str_pow);
		}
		ad_str_num = ad_str_num - (ad_str_result * ad_str_pow);
		// ad_str_counter = ad_str_counter - 1;
		ad_str_counter = ad_str_counter - 1.0f;
	}
	// }
	// };
}

// ad/ad_globalfog.qc:149
float ad_fog_check_range (float ad_fogrange)
{
	const FnFrame frame (fnum::ad_fog_check_range, 2);
	// if (ad_fogrange < 0.01) return 0.01;
	if (ad_fogrange < 0.00999999978f)
	{
		return 0.00999999978f;
	}
	// if (ad_fogrange > 1) return 1;
	if (ad_fogrange > 1.0f)
	{
		return 1.0f;
	}
	// return fabs(ad_fogrange);
	return qbi::fabs(ad_fogrange);
}

// ad/ad_globalfog.qc:159
void ad_change_fog (int ad_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_change_fog, 1);
	bool t0;
	// if (!ad_fog_control) return;
	if (!G->ad_fog_control)
	{
		return;
	}
	// if (VR_AD_Fog(ad_client, ad_fog_control.ad_fog_currden, ad_fog_control.ad_fog_currcol)) return;
	t0 = qc::VR_AD_Fog(ad_client, E(G->ad_fog_control)->ad_fog_currden, E(G->ad_fog_control)->ad_fog_currcol) != 0.0f;
	if (t0)
	{
		return;
	}
	// stuffcmd(ad_client, "\n\n\nfog ");
	qc::stuffcmd(ad_client, QSTR(66951, "\n\n\nfog "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currden, 2,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currden, 2.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, " ");
	qc::stuffcmd(ad_client, QSTR(53739, " "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currcol_x, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currcol.x, 1.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, " ");
	qc::stuffcmd(ad_client, QSTR(53739, " "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currcol_y, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currcol.y, 1.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, " ");
	qc::stuffcmd(ad_client, QSTR(53739, " "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currcol_z, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currcol.z, 1.0f, 3.0f, G->TRUE_);
	// if (ad_ext_dpfog) {
	if (G->ad_ext_dpfog != 0.0f)
	{
		// stuffcmd(ad_client, " ");
		qc::stuffcmd(ad_client, QSTR(53739, " "));
		// stuffcmd(ad_client, ad_fog_control.ad_fog_dpextra);
		qc::stuffcmd(ad_client, QI(E(G->ad_fog_control)->ad_fog_dpextra.bits ()));
	}
	// stuffcmd(ad_client, "\n");
	qc::stuffcmd(ad_client, QSTR(53510, "\n"));
	// };
}

// ad/ad_globalfog.qc:194
void ad_fog_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fog_controller_think, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.state == ad_STATE_SETUP) {
	if (self->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_fog_difftime <= ad_FADEFOG_TIME) {
		if (self->ad_fog_difftime <= G->VR_MELEE_FREE_GRIP_)
		{
			// self.state = ad_STATE_OFF;
			self.set (&qfields::state, G->VR_ATT_DAGGER_);
			// self.ad_fog_currden = self.ad_fog_targden;
			self.set (&qfields::ad_fog_currden, self->ad_fog_targden);
			// self.ad_fog_currcol = self.ad_fog_targcol;
			self.set (&qfields::ad_fog_currcol, self->ad_fog_targcol);
			// ad_change_fog(self.owner);
			qc::ad_change_fog(QI(self->owner.bits ()));
			// else {
			// self.state = ad_STATE_ON;
		}
		else
		{
			self.set (&qfields::state, G->TRUE_);
			// self.ad_fog_steptime = self.ad_fog_difftime / ad_FADEFOG_TIME;
			self.set (&qfields::ad_fog_steptime, self->ad_fog_difftime / G->VR_MELEE_FREE_GRIP_);
			// self.ad_fog_difftime = self.ad_fog_steptime * ad_FADEFOG_TIME;
			self.set (&qfields::ad_fog_difftime, self->ad_fog_steptime * G->VR_MELEE_FREE_GRIP_);
			// self.ad_fog_diffden = self.ad_fog_targden - self.ad_fog_currden;
			t0 = self->ad_fog_targden - self->ad_fog_currden;
			self.set (&qfields::ad_fog_diffden, t0);
			// self.ad_fog_diffcol = self.ad_fog_targcol - self.ad_fog_currcol;
			self.set (&qfields::ad_fog_diffcol, self->ad_fog_targcol - self->ad_fog_currcol);
			// self.ad_fog_diffden = self.ad_fog_diffden / self.ad_fog_steptime;
			t0 = self->ad_fog_diffden / self->ad_fog_steptime;
			self.set (&qfields::ad_fog_diffden, t0);
			// self.ad_fog_diffcol_x = self.ad_fog_diffcol_x / self.ad_fog_steptime;
			t0 = self->ad_fog_diffcol.x / self->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffcol, 448083, t0);
			// self.ad_fog_diffcol_y = self.ad_fog_diffcol_y / self.ad_fog_steptime;
			t0 = self->ad_fog_diffcol.y / self->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffcol_y, 448088, t0);
			// self.ad_fog_diffcol_z = self.ad_fog_diffcol_z / self.ad_fog_steptime;
			t0 = self->ad_fog_diffcol.z / self->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffcol_z, 448093, t0);
			// else if (self.ad_fog_steptime < 0 && self.state != ad_STATE_OFF) {
		}
	}
	else
	{
		t0 = self->ad_fog_steptime < 0.0f;
		if (QI(t0))
		{
			t1 = QI(self->state != G->VR_ATT_DAGGER_);
		}
		if (t0 && QF(t1))
		{
			// self.state = ad_STATE_OFF;
			self.set (&qfields::state, G->VR_ATT_DAGGER_);
			// self.ad_fog_currden = self.ad_fog_targden;
			self.set (&qfields::ad_fog_currden, self->ad_fog_targden);
			// self.ad_fog_currcol = self.ad_fog_targcol;
			self.set (&qfields::ad_fog_currcol, self->ad_fog_targcol);
			// if (self.ad_fog_currden < 0) self.ad_fog_currden = 0;
			if (self->ad_fog_currden < 0.0f)
			{
				self.set (&qfields::ad_fog_currden, 0.0f);
			}
			// if (self.ad_fog_currden > 99) self.ad_fog_currden = 99;
			if (self->ad_fog_currden > 99.0f)
			{
				self.set (&qfields::ad_fog_currden, 99.0f);
			}
			// self.ad_fog_currcol_x = ad_fog_check_range(self.ad_fog_currcol_x);
			F(OFS_RETURN) = qc::ad_fog_check_range(self->ad_fog_currcol.x);
			QSETF(G->self, fld::ad_fog_currcol, 448123, F(OFS_RETURN));
			// self.ad_fog_currcol_y = ad_fog_check_range(self.ad_fog_currcol_y);
			F(OFS_RETURN) = qc::ad_fog_check_range(self->ad_fog_currcol.y);
			QSETF(G->self, fld::ad_fog_currcol_y, 448127, F(OFS_RETURN));
			// self.ad_fog_currcol_z = ad_fog_check_range(self.ad_fog_currcol_z);
			F(OFS_RETURN) = qc::ad_fog_check_range(self->ad_fog_currcol.z);
			QSETF(G->self, fld::ad_fog_currcol_z, 448131, F(OFS_RETURN));
			// ad_change_fog(self.owner);
			qc::ad_change_fog(QI(self->owner.bits ()));
			// else if (self.state == ad_STATE_ON) {
		}
		else if (self->state == G->TRUE_)
		{
			// self.ad_fog_steptime = self.ad_fog_steptime - 1;
			self.set (&qfields::ad_fog_steptime, self->ad_fog_steptime - 1.0f);
			// self.ad_fog_currden = self.ad_fog_currden + self.ad_fog_diffden;
			t0 = self->ad_fog_currden + self->ad_fog_diffden;
			self.set (&qfields::ad_fog_currden, t0);
			// self.ad_fog_currcol = self.ad_fog_currcol + self.ad_fog_diffcol;
			self.set (&qfields::ad_fog_currcol, self->ad_fog_currcol + self->ad_fog_diffcol);
			// ad_change_fog(self.owner);
			qc::ad_change_fog(QI(self->owner.bits ()));
		}
		// self.think = ad_fog_controller_think;
	}
	self.set (&qfields::think, G->ad_fog_controller_think);
	// self.nextthink = time + ad_FADEFOG_TIME;
	self.set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
	// };
}

// ad/ad_globalfog.qc:277
void ad_fade_fog (float ad_gf_den, glm::vec3 ad_gf_col, float ad_gf_time)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fade_fog, 1);
	// if (!ad_fog_control) return;
	if (!G->ad_fog_control)
	{
		return;
	}
	// if (ad_gf_den < 0) ad_gf_den = 0;
	if (ad_gf_den < 0.0f)
	{
		ad_gf_den = 0.0f;
	}
	// if (ad_gf_den > 99) ad_gf_den = 99;
	if (ad_gf_den > 99.0f)
	{
		ad_gf_den = 99.0f;
	}
	// ad_gf_col_x = ad_fog_check_range(ad_gf_col_x);
	ad_gf_col.x = qc::ad_fog_check_range(ad_gf_col.x);
	// ad_gf_col_y = ad_fog_check_range(ad_gf_col_y);
	ad_gf_col.y = qc::ad_fog_check_range(ad_gf_col.y);
	// ad_gf_col_z = ad_fog_check_range(ad_gf_col_z);
	ad_gf_col.z = qc::ad_fog_check_range(ad_gf_col.z);
	// ad_fog_control.ad_fog_targden = ad_gf_den;
	Ent (G->ad_fog_control).set (&qfields::ad_fog_targden, ad_gf_den);
	// ad_fog_control.ad_fog_targcol = ad_gf_col;
	Ent (G->ad_fog_control).set (&qfields::ad_fog_targcol, ad_gf_col);
	// ad_fog_control.ad_fog_difftime = ad_gf_time;
	Ent (G->ad_fog_control).set (&qfields::ad_fog_difftime, ad_gf_time);
	// ad_fog_control.state = ad_STATE_SETUP;
	Ent (G->ad_fog_control).set (&qfields::state, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// };
}

// ad/ad_globalfog.qc:303
void ad_setup_fog_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_fog_controller, 1);
	int t0;
	// if (!ad_fog_control) {
	if (!G->ad_fog_control)
	{
		// ad_fog_active = ad_FALSE;
		G->ad_fog_active = G->cVR_OffHand;
		// ad_fog_control = spawn();
		G->ad_fog_control = Ent (QBUILTINI(qb::spawn));
		// ad_fog_control.owner = self;    // Link back to client
		Ent (G->ad_fog_control).set (&qfields::owner, G->self);
		// ad_fog_control.ad_classtype = ad_CT_CONTROL;
		Ent (G->ad_fog_control).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
		// ad_fog_control.solid = ad_SOLID_NOT;   // No world interaction
		Ent (G->ad_fog_control).set (&qfields::solid, 0.0f);
		// ad_fog_control.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		Ent (G->ad_fog_control).set (&qfields::movetype, 0.0f);
		// setorigin(ad_fog_control, '0 0 0');
		QBUILTIN(qb::setorigin, G->ad_fog_control, glm::vec3(0.0f, 0.0f, 0.0f));
		// setsize(ad_fog_control, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_fog_control, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// if (world.fog_density <= 0) {
		if (E(G->world)->fog_density <= 0.0f)
		{
			// ad_fog_active = ad_FALSE;      // out of sync
			G->ad_fog_active = G->cVR_OffHand;
			// ad_fog_control.ad_fog_currden = ad_DEF_FOGDEN; // Bad default
			Ent (G->ad_fog_control).set (&qfields::ad_fog_currden, G->VR_MELEE_RELOAD_FROM_);
			// ad_fog_control.ad_fog_targden = ad_DEF_FOGDEN; // Target
			Ent (G->ad_fog_control).set (&qfields::ad_fog_targden, G->VR_MELEE_RELOAD_FROM_);
			// else {
			// ad_fog_active = ad_TRUE;     // engine and QC insync
		}
		else
		{
			G->ad_fog_active = G->TRUE_;
			// ad_fog_control.ad_fog_currden = world.fog_density;
			Ent (G->ad_fog_control).set (&qfields::ad_fog_currden, E(G->world)->fog_density);
			// ad_fog_control.ad_fog_targden = world.fog_density;
			Ent (G->ad_fog_control).set (&qfields::ad_fog_targden, E(G->world)->fog_density);
			// ad_fog_control.ad_fog_diffden = 0;   // Difference
		}
		Ent (G->ad_fog_control).set (&qfields::ad_fog_diffden, 0.0f);
		// if (ad_CheckZeroVector(world.ad_fog_colour)) {
		t0 = QI(qc::ad_CheckZeroVector(E(G->world)->ad_fog_colour) != 0.0f);
		if (t0)
		{
			// ad_fog_active = ad_FALSE;      // out of sync
			G->ad_fog_active = G->cVR_OffHand;
			// ad_fog_control.ad_fog_currcol = ad_DEF_FOGCOL; // Bad Default
			Ent (G->ad_fog_control).set (&qfields::ad_fog_currcol, G->ad_DEF_FOGCOL);
			// ad_fog_control.ad_fog_targcol = ad_DEF_FOGCOL; // Target
			Ent (G->ad_fog_control).set (&qfields::ad_fog_targcol, G->ad_DEF_FOGCOL);
			// else {
			// ad_fog_active = ad_TRUE;     // engine and QC insync
		}
		else
		{
			G->ad_fog_active = G->TRUE_;
			// ad_fog_control.ad_fog_currcol = world.ad_fog_colour;
			Ent (G->ad_fog_control).set (&qfields::ad_fog_currcol, E(G->world)->ad_fog_colour);
			// ad_fog_control.ad_fog_targcol = world.ad_fog_colour;
			Ent (G->ad_fog_control).set (&qfields::ad_fog_targcol, E(G->world)->ad_fog_colour);
			// ad_fog_control.ad_fog_diffcol = '0 0 0';  // Difference
		}
		Ent (G->ad_fog_control).set (&qfields::ad_fog_diffcol, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (world.ad_fog_dpextra == "") ad_fog_control.ad_fog_dpextra = ad_DEF_FOGEXT;
		if (QCPP_SEQ(E(G->world)->ad_fog_dpextra, QSTR(53425, "")))
		{
			Ent (G->ad_fog_control).set (&qfields::ad_fog_dpextra, game::Str (G->ad_DEF_FOGEXT));
			// else ad_fog_control.ad_fog_dpextra = world.ad_fog_dpextra;
		}
		else
		{
			Ent (G->ad_fog_control).set (&qfields::ad_fog_dpextra, E(G->world)->ad_fog_dpextra);
			// ad_fog_control.state = ad_STATE_OFF; // Not fading atm
		}
		Ent (G->ad_fog_control).set (&qfields::state, G->VR_ATT_DAGGER_);
		// ad_fog_control.ad_fog_difftime = 0; // fading fog time (seconds)
		Ent (G->ad_fog_control).set (&qfields::ad_fog_difftime, 0.0f);
		// ad_fog_control.ad_fog_steptime = 0; // How many steps to fade
		Ent (G->ad_fog_control).set (&qfields::ad_fog_steptime, 0.0f);
		// ad_fog_control.think = ad_fog_controller_think;
		Ent (G->ad_fog_control).set (&qfields::think, G->ad_fog_controller_think);
		// ad_fog_control.nextthink = time + ad_FADEFOG_TIME;
		Ent (G->ad_fog_control).set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
		// if (ad_fog_active) ad_change_fog(self);
		if (G->ad_fog_active != 0.0f)
		{
			qc::ad_change_fog(G->self.ofs ());
		}
		// };
	}
}

// ad/ad_globalfog.qc:369
void ad_change_skyfog (int ad_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_change_skyfog, 1);
	bool t0;
	// if (!ad_skyfog_control) return;
	if (!G->ad_skyfog_control)
	{
		return;
	}
	// if (VR_AD_SkyFog(ad_client, ad_skyfog_control.ad_skyfog_currden)) return;
	t0 = qc::VR_AD_SkyFog(ad_client, E(G->ad_skyfog_control)->ad_skyfog_currden) != 0.0f;
	if (t0)
	{
		return;
	}
	// stuffcmd(ad_client, "\n\n\nr_skyfog ");
	qc::stuffcmd(ad_client, QSTR(66952, "\n\n\nr_skyfog "));
	// ad_lftos(ad_client, ad_skyfog_control.ad_skyfog_currden, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_skyfog_control)->ad_skyfog_currden, 1.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, "\n");
	qc::stuffcmd(ad_client, QSTR(53510, "\n"));
	// };
}

// ad/ad_globalfog.qc:384
void ad_skyfog_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_skyfog_controller_think, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.state == ad_STATE_SETUP) {
	if (self->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_skyfog_difftime <= ad_FADEFOG_TIME) {
		if (self->ad_skyfog_difftime <= G->VR_MELEE_FREE_GRIP_)
		{
			// self.state = ad_STATE_OFF;
			self.set (&qfields::state, G->VR_ATT_DAGGER_);
			// self.ad_skyfog_currden = self.ad_skyfog_targden;
			self.set (&qfields::ad_skyfog_currden, self->ad_skyfog_targden);
			// ad_change_skyfog(self.owner);
			qc::ad_change_skyfog(QI(self->owner.bits ()));
			// else {
			// self.state = ad_STATE_ON;
		}
		else
		{
			self.set (&qfields::state, G->TRUE_);
			// self.ad_skyfog_steptime = self.ad_skyfog_difftime / ad_FADEFOG_TIME;
			self.set (&qfields::ad_skyfog_steptime, self->ad_skyfog_difftime / G->VR_MELEE_FREE_GRIP_);
			// self.ad_skyfog_difftime = self.ad_skyfog_steptime * ad_FADEFOG_TIME;
			self.set (&qfields::ad_skyfog_difftime, self->ad_skyfog_steptime * G->VR_MELEE_FREE_GRIP_);
			// self.ad_skyfog_diffden = self.ad_skyfog_targden - self.ad_skyfog_currden;
			t0 = self->ad_skyfog_targden - self->ad_skyfog_currden;
			self.set (&qfields::ad_skyfog_diffden, t0);
			// self.ad_skyfog_diffden = self.ad_skyfog_diffden / self.ad_skyfog_steptime;
			t0 = self->ad_skyfog_diffden / self->ad_skyfog_steptime;
			self.set (&qfields::ad_skyfog_diffden, t0);
			// else if (self.ad_skyfog_steptime < 0 && self.state != ad_STATE_OFF) {
		}
	}
	else
	{
		t0 = self->ad_skyfog_steptime < 0.0f;
		if (QI(t0))
		{
			t1 = QI(self->state != G->VR_ATT_DAGGER_);
		}
		if (t0 && QF(t1))
		{
			// self.state = ad_STATE_OFF;
			self.set (&qfields::state, G->VR_ATT_DAGGER_);
			// self.ad_skyfog_currden = self.ad_skyfog_targden;
			self.set (&qfields::ad_skyfog_currden, self->ad_skyfog_targden);
			// self.ad_skyfog_currden = ad_fog_check_range(self.ad_skyfog_currden);
			F(OFS_RETURN) = qc::ad_fog_check_range(self->ad_skyfog_currden);
			self.set (&qfields::ad_skyfog_currden, F(OFS_RETURN));
			// ad_change_skyfog(self.owner);
			qc::ad_change_skyfog(QI(self->owner.bits ()));
			// else if (self.state == ad_STATE_ON) {
		}
		else if (self->state == G->TRUE_)
		{
			// self.ad_skyfog_steptime = self.ad_skyfog_steptime - 1;
			self.set (&qfields::ad_skyfog_steptime, self->ad_skyfog_steptime - 1.0f);
			// self.ad_skyfog_currden = self.ad_skyfog_currden + self.ad_skyfog_diffden;
			t0 = self->ad_skyfog_currden + self->ad_skyfog_diffden;
			self.set (&qfields::ad_skyfog_currden, t0);
			// ad_change_skyfog(self.owner);
			qc::ad_change_skyfog(QI(self->owner.bits ()));
		}
		// self.think = ad_skyfog_controller_think;
	}
	self.set (&qfields::think, G->ad_skyfog_controller_think);
	// self.nextthink = time + ad_FADEFOG_TIME;
	self.set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
	// };
}

// ad/ad_globalfog.qc:433
void ad_fade_skyfog (float ad_gf_den, float ad_gf_time)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fade_skyfog, 1);
	// if (!ad_skyfog_control) return;
	if (!G->ad_skyfog_control)
	{
		return;
	}
	// ad_gf_den = ad_fog_check_range(ad_gf_den);
	ad_gf_den = qc::ad_fog_check_range(ad_gf_den);
	// ad_skyfog_control.ad_skyfog_targden = ad_gf_den;
	Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_targden, ad_gf_den);
	// ad_skyfog_control.ad_skyfog_difftime = ad_gf_time;
	Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_difftime, ad_gf_time);
	// ad_skyfog_control.state = ad_STATE_SETUP;
	Ent (G->ad_skyfog_control).set (&qfields::state, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// };
}

// ad/ad_globalfog.qc:452
void ad_setup_skyfog_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_skyfog_controller, 1);
	// if (!ad_skyfog_control) {
	if (!G->ad_skyfog_control)
	{
		// ad_skyfog_active = ad_FALSE;
		G->ad_skyfog_active = G->cVR_OffHand;
		// ad_skyfog_control = spawn();
		G->ad_skyfog_control = Ent (QBUILTINI(qb::spawn));
		// ad_skyfog_control.owner = self;    // Link back to client
		Ent (G->ad_skyfog_control).set (&qfields::owner, G->self);
		// ad_skyfog_control.ad_classtype = ad_CT_CONTROL;
		Ent (G->ad_skyfog_control).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
		// ad_skyfog_control.solid = ad_SOLID_NOT;   // No world interaction
		Ent (G->ad_skyfog_control).set (&qfields::solid, 0.0f);
		// ad_skyfog_control.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		Ent (G->ad_skyfog_control).set (&qfields::movetype, 0.0f);
		// setorigin(ad_skyfog_control, '0 0 0');
		QBUILTIN(qb::setorigin, G->ad_skyfog_control, glm::vec3(0.0f, 0.0f, 0.0f));
		// setsize(ad_skyfog_control, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_skyfog_control, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// if (world.ad_skyfog_density <= 0) {
		if (E(G->world)->ad_skyfog_density <= 0.0f)
		{
			// ad_skyfog_active = ad_FALSE;      // out of sync
			G->ad_skyfog_active = G->cVR_OffHand;
			// ad_skyfog_control.ad_skyfog_currden = ad_DEF_SKYFOGDEN; // Bad default
			Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_currden, G->cVR_Forcegrab_AfterFoe);
			// ad_skyfog_control.ad_skyfog_targden = ad_DEF_SKYFOGDEN; // Target
			Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_targden, G->cVR_Forcegrab_AfterFoe);
			// else {
			// ad_skyfog_active = ad_TRUE;     // engine and QC insync
		}
		else
		{
			G->ad_skyfog_active = G->TRUE_;
			// ad_skyfog_control.ad_skyfog_currden = world.ad_skyfog_density;
			Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_currden, E(G->world)->ad_skyfog_density);
			// ad_skyfog_control.ad_skyfog_targden = world.ad_skyfog_density;
			Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_targden, E(G->world)->ad_skyfog_density);
			// ad_skyfog_control.ad_skyfog_diffden = 0;   // Difference
		}
		Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_diffden, 0.0f);
		// ad_skyfog_control.state = ad_STATE_OFF; // Not fading atm
		Ent (G->ad_skyfog_control).set (&qfields::state, G->VR_ATT_DAGGER_);
		// ad_skyfog_control.ad_skyfog_difftime = 0; // fading sky fog time (seconds)
		Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_difftime, 0.0f);
		// ad_skyfog_control.ad_skyfog_steptime = 0; // How many steps to fade
		Ent (G->ad_skyfog_control).set (&qfields::ad_skyfog_steptime, 0.0f);
		// ad_skyfog_control.think = ad_skyfog_controller_think;
		Ent (G->ad_skyfog_control).set (&qfields::think, G->ad_skyfog_controller_think);
		// ad_skyfog_control.nextthink = time + ad_FADEFOG_TIME;
		Ent (G->ad_skyfog_control).set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
		// if (ad_skyfog_active) ad_change_skyfog(self);
		if (G->ad_skyfog_active != 0.0f)
		{
			qc::ad_change_skyfog(G->self.ofs ());
		}
		// };
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_lftos ()
{
	float *const qg = qcvm->globals;
	qc::ad_lftos (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void ad_fog_check_range ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_fog_check_range (F(OFS_PARM0));
}
void ad_change_fog ()
{
	float *const qg = qcvm->globals;
	qc::ad_change_fog (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_fog_controller_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_fog_controller_think ();
	QCPP_DONEG();
}
void ad_fade_fog ()
{
	float *const qg = qcvm->globals;
	qc::ad_fade_fog (F(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_setup_fog_controller ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_fog_controller ();
	QCPP_DONEG();
}
void ad_change_skyfog ()
{
	float *const qg = qcvm->globals;
	qc::ad_change_skyfog (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_skyfog_controller_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_skyfog_controller_think ();
	QCPP_DONEG();
}
void ad_fade_skyfog ()
{
	float *const qg = qcvm->globals;
	qc::ad_fade_skyfog (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_setup_skyfog_controller ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_skyfog_controller ();
	QCPP_DONEG();
}
} // namespace qct
