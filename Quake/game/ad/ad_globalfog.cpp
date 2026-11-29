// ad_globalfog.cpp -- the game code of QuakeC's ad/ad_globalfog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int state = 529;
constexpr int ad_fog_currden = 3160;
constexpr int ad_fog_currcol = 3163;
constexpr int ad_fog_steptime = 3173;
constexpr int ad_fog_difftime = 3172;
constexpr int ad_fog_diffden = 3162;
constexpr int ad_fog_diffcol = 3169;
constexpr int ad_fog_diffcol_y = 3170;
constexpr int ad_fog_diffcol_z = 3171;
constexpr int ad_fog_currcol_y = 3164;
constexpr int ad_fog_currcol_z = 3165;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_fog_targden = 3161;
constexpr int ad_fog_targcol = 3166;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_fog_dpextra = 3159;
constexpr int ad_skyfog_currden = 3175;
constexpr int ad_skyfog_steptime = 3179;
constexpr int ad_skyfog_difftime = 3178;
constexpr int ad_skyfog_diffden = 3177;
constexpr int ad_skyfog_targden = 3176;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_globalfog.qc:23
void ad_lftos (int ad_str_player, float ad_str_num, float ad_topbit, float ad_botbit, float ad_buffer)
{
	QCPP_ENTERF(9833, 4);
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
			qc::stuffcmd(ad_str_player, QSTR(58143, "-"));
			// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, "-");
		}
		else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint(ad_str_player, QSTR(58143, "-"));
			// else if (ad_buffer & ad_BUFFER_DPRINT) dprint("-");
		}
		else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(58143, "-"));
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
		QCPP_LOOP(2);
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
				qc::stuffcmd(ad_str_player, QSTR(53732, " "));
				// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, " ");
			}
			else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				qc::sprint(ad_str_player, QSTR(53732, " "));
				// else if (ad_buffer & ad_BUFFER_DPRINT) dprint(" ");
			}
			else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(53732, " "));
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
				qc::stuffcmd(ad_str_player, QSTR(53518, "0"));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, "0");
			if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				qc::sprint(ad_str_player, QSTR(53518, "0"));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (ad_buffer & ad_BUFFER_DPRINT) dprint("0");
			if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(53518, "0"));
			}
			// return;
		}
		QCPP_LEAVE(); return;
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
				qc::stuffcmd(ad_str_player, QSTR(66943, "0."));
				// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, "0.");
			}
			else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				qc::sprint(ad_str_player, QSTR(66943, "0."));
				// else if (ad_buffer & ad_BUFFER_DPRINT) dprint("0.");
			}
			else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QBUILTIN(qb::dprint, QSTR(66943, "0."));
			}
			// else {
			// if (ad_buffer & ad_BUFFER_STUFFCMD) stuffcmd(ad_str_player, ".");
		}
		else if ((float)((int)ad_buffer & (int)G->TRUE_) != 0.0f)
		{
			qc::stuffcmd(ad_str_player, QSTR(58840, "."));
			// else if (ad_buffer & ad_BUFFER_SPRINT) sprint(ad_str_player, ".");
		}
		else if ((float)((int)ad_buffer & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint(ad_str_player, QSTR(58840, "."));
			// else if (ad_buffer & ad_BUFFER_DPRINT) dprint(".");
		}
		else if ((float)((int)ad_buffer & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(58840, "."));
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
			QCPP_LOOP(2);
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
		QCPP_LOOP(2);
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
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:149
float ad_fog_check_range (float ad_fogrange)
{
	QCPP_ENTERF(9834, 2);
	// if (ad_fogrange < 0.01) return 0.01;
	if (ad_fogrange < 0.00999999978f)
	{
		return QRET(0.00999999978f);
	}
	// if (ad_fogrange > 1) return 1;
	if (ad_fogrange > 1.0f)
	{
		return QRET(1.0f);
	}
	// return fabs(ad_fogrange);
	return QRET(qbi::fabs(ad_fogrange));
}

// ad/ad_globalfog.qc:159
void ad_change_fog (int ad_client)
{
	QCPP_ENTERF(9835, 1);
	bool t0;
	// if (!ad_fog_control) return;
	if (!G->ad_fog_control)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_AD_Fog(ad_client, ad_fog_control.ad_fog_currden, ad_fog_control.ad_fog_currcol)) return;
	t0 = qc::VR_AD_Fog(ad_client, E(G->ad_fog_control)->ad_fog_currden, E(G->ad_fog_control)->ad_fog_currcol) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// stuffcmd(ad_client, "\n\n\nfog ");
	qc::stuffcmd(ad_client, QSTR(66944, "\n\n\nfog "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currden, 2,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currden, 2.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, " ");
	qc::stuffcmd(ad_client, QSTR(53732, " "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currcol_x, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currcol.x, 1.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, " ");
	qc::stuffcmd(ad_client, QSTR(53732, " "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currcol_y, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currcol.y, 1.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, " ");
	qc::stuffcmd(ad_client, QSTR(53732, " "));
	// ad_lftos(ad_client, ad_fog_control.ad_fog_currcol_z, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_fog_control)->ad_fog_currcol.z, 1.0f, 3.0f, G->TRUE_);
	// if (ad_ext_dpfog) {
	if (G->ad_ext_dpfog != 0.0f)
	{
		// stuffcmd(ad_client, " ");
		qc::stuffcmd(ad_client, QSTR(53732, " "));
		// stuffcmd(ad_client, ad_fog_control.ad_fog_dpextra);
		qc::stuffcmd(ad_client, QI(QF(E(G->ad_fog_control)->ad_fog_dpextra)));
	}
	// stuffcmd(ad_client, "\n");
	qc::stuffcmd(ad_client, QSTR(53503, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:194
void ad_fog_controller_think ()
{
	QCPP_ENTERF(9836, 3);
	float t0;
	int t1 = I(86457); // (read before written on a path: the VM's slot)
	// if (self.state == ad_STATE_SETUP) {
	if (E(G->self)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_fog_difftime <= ad_FADEFOG_TIME) {
		if (E(G->self)->ad_fog_difftime <= G->VR_MELEE_FREE_GRIP_)
		{
			// self.state = ad_STATE_OFF;
			QSETF(G->self, fld::state, 448035, G->VR_ATT_DAGGER_);
			// self.ad_fog_currden = self.ad_fog_targden;
			QSETF(G->self, fld::ad_fog_currden, 448038, E(G->self)->ad_fog_targden);
			// self.ad_fog_currcol = self.ad_fog_targcol;
			QSETV3(G->self, fld::ad_fog_currcol, 448041, E(G->self)->ad_fog_targcol);
			// ad_change_fog(self.owner);
			qc::ad_change_fog(QI(QF(E(G->self)->owner)));
			// else {
			// self.state = ad_STATE_ON;
		}
		else
		{
			QSETF(G->self, fld::state, 448046, G->TRUE_);
			// self.ad_fog_steptime = self.ad_fog_difftime / ad_FADEFOG_TIME;
			QSETF(G->self, fld::ad_fog_steptime, 448050, E(G->self)->ad_fog_difftime / G->VR_MELEE_FREE_GRIP_);
			// self.ad_fog_difftime = self.ad_fog_steptime * ad_FADEFOG_TIME;
			QSETF(G->self, fld::ad_fog_difftime, 448054, E(G->self)->ad_fog_steptime * G->VR_MELEE_FREE_GRIP_);
			// self.ad_fog_diffden = self.ad_fog_targden - self.ad_fog_currden;
			t0 = E(G->self)->ad_fog_targden - E(G->self)->ad_fog_currden;
			QSETF(G->self, fld::ad_fog_diffden, 448059, t0);
			// self.ad_fog_diffcol = self.ad_fog_targcol - self.ad_fog_currcol;
			QSETV3(G->self, fld::ad_fog_diffcol, 448064, E(G->self)->ad_fog_targcol - E(G->self)->ad_fog_currcol);
			// self.ad_fog_diffden = self.ad_fog_diffden / self.ad_fog_steptime;
			t0 = E(G->self)->ad_fog_diffden / E(G->self)->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffden, 448069, t0);
			// self.ad_fog_diffcol_x = self.ad_fog_diffcol_x / self.ad_fog_steptime;
			t0 = E(G->self)->ad_fog_diffcol.x / E(G->self)->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffcol, 448074, t0);
			// self.ad_fog_diffcol_y = self.ad_fog_diffcol_y / self.ad_fog_steptime;
			t0 = E(G->self)->ad_fog_diffcol.y / E(G->self)->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffcol_y, 448079, t0);
			// self.ad_fog_diffcol_z = self.ad_fog_diffcol_z / self.ad_fog_steptime;
			t0 = E(G->self)->ad_fog_diffcol.z / E(G->self)->ad_fog_steptime;
			QSETF(G->self, fld::ad_fog_diffcol_z, 448084, t0);
			// else if (self.ad_fog_steptime < 0 && self.state != ad_STATE_OFF) {
		}
	}
	else
	{
		t0 = E(G->self)->ad_fog_steptime < 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->state != G->VR_ATT_DAGGER_);
		}
		if (t0 && QF(t1))
		{
			// self.state = ad_STATE_OFF;
			QSETF(G->self, fld::state, 448094, G->VR_ATT_DAGGER_);
			// self.ad_fog_currden = self.ad_fog_targden;
			QSETF(G->self, fld::ad_fog_currden, 448097, E(G->self)->ad_fog_targden);
			// self.ad_fog_currcol = self.ad_fog_targcol;
			QSETV3(G->self, fld::ad_fog_currcol, 448100, E(G->self)->ad_fog_targcol);
			// if (self.ad_fog_currden < 0) self.ad_fog_currden = 0;
			if (E(G->self)->ad_fog_currden < 0.0f)
			{
				QSETF(G->self, fld::ad_fog_currden, 448105, 0.0f);
			}
			// if (self.ad_fog_currden > 99) self.ad_fog_currden = 99;
			if (E(G->self)->ad_fog_currden > 99.0f)
			{
				QSETF(G->self, fld::ad_fog_currden, 448110, 99.0f);
			}
			// self.ad_fog_currcol_x = ad_fog_check_range(self.ad_fog_currcol_x);
			F(OFS_RETURN) = qc::ad_fog_check_range(E(G->self)->ad_fog_currcol.x);
			QSETF(G->self, fld::ad_fog_currcol, 448114, F(OFS_RETURN));
			// self.ad_fog_currcol_y = ad_fog_check_range(self.ad_fog_currcol_y);
			F(OFS_RETURN) = qc::ad_fog_check_range(E(G->self)->ad_fog_currcol.y);
			QSETF(G->self, fld::ad_fog_currcol_y, 448118, F(OFS_RETURN));
			// self.ad_fog_currcol_z = ad_fog_check_range(self.ad_fog_currcol_z);
			F(OFS_RETURN) = qc::ad_fog_check_range(E(G->self)->ad_fog_currcol.z);
			QSETF(G->self, fld::ad_fog_currcol_z, 448122, F(OFS_RETURN));
			// ad_change_fog(self.owner);
			qc::ad_change_fog(QI(QF(E(G->self)->owner)));
			// else if (self.state == ad_STATE_ON) {
		}
		else if (E(G->self)->state == G->TRUE_)
		{
			// self.ad_fog_steptime = self.ad_fog_steptime - 1;
			QSETF(G->self, fld::ad_fog_steptime, 448132, E(G->self)->ad_fog_steptime - 1.0f);
			// self.ad_fog_currden = self.ad_fog_currden + self.ad_fog_diffden;
			t0 = E(G->self)->ad_fog_currden + E(G->self)->ad_fog_diffden;
			QSETF(G->self, fld::ad_fog_currden, 448137, t0);
			// self.ad_fog_currcol = self.ad_fog_currcol + self.ad_fog_diffcol;
			QSETV3(G->self, fld::ad_fog_currcol, 448142, E(G->self)->ad_fog_currcol + E(G->self)->ad_fog_diffcol);
			// ad_change_fog(self.owner);
			qc::ad_change_fog(QI(QF(E(G->self)->owner)));
		}
		// self.think = ad_fog_controller_think;
	}
	QSETI(G->self, fld::think, 448146, G->ad_fog_controller_think);
	// self.nextthink = time + ad_FADEFOG_TIME;
	QSETF(G->self, fld::nextthink, 448149, G->time + G->VR_MELEE_FREE_GRIP_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:277
void ad_fade_fog (float ad_gf_den, glm::vec3 ad_gf_col, float ad_gf_time)
{
	QCPP_ENTERF(9837, 1);
	// if (!ad_fog_control) return;
	if (!G->ad_fog_control)
	{
		QCPP_LEAVE(); return;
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
	QSETF(G->ad_fog_control, fld::ad_fog_targden, 448169, ad_gf_den);
	// ad_fog_control.ad_fog_targcol = ad_gf_col;
	QSETV3(G->ad_fog_control, fld::ad_fog_targcol, 448171, ad_gf_col);
	// ad_fog_control.ad_fog_difftime = ad_gf_time;
	QSETF(G->ad_fog_control, fld::ad_fog_difftime, 448173, ad_gf_time);
	// ad_fog_control.state = ad_STATE_SETUP;
	QSETF(G->ad_fog_control, fld::state, 448175, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:303
void ad_setup_fog_controller ()
{
	QCPP_ENTERF(9838, 1);
	int t0;
	// if (!ad_fog_control) {
	if (!G->ad_fog_control)
	{
		// ad_fog_active = ad_FALSE;
		G->ad_fog_active = G->cVR_OffHand;
		// ad_fog_control = spawn();
		G->ad_fog_control = QBUILTINI(qb::spawn);
		// ad_fog_control.owner = self;    // Link back to client
		QSETI(G->ad_fog_control, fld::owner, 448182, G->self);
		// ad_fog_control.ad_classtype = ad_CT_CONTROL;
		QSETF(G->ad_fog_control, fld::ad_classtype, 448184, G->MIN_CHARMER_DISTANCE_);
		// ad_fog_control.solid = ad_SOLID_NOT;   // No world interaction
		QSETF(G->ad_fog_control, fld::solid, 448186, 0.0f);
		// ad_fog_control.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		QSETF(G->ad_fog_control, fld::movetype, 448188, 0.0f);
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
			QSETF(G->ad_fog_control, fld::ad_fog_currden, 448201, G->VR_MELEE_RELOAD_FROM_);
			// ad_fog_control.ad_fog_targden = ad_DEF_FOGDEN; // Target
			QSETF(G->ad_fog_control, fld::ad_fog_targden, 448203, G->VR_MELEE_RELOAD_FROM_);
			// else {
			// ad_fog_active = ad_TRUE;     // engine and QC insync
		}
		else
		{
			G->ad_fog_active = G->TRUE_;
			// ad_fog_control.ad_fog_currden = world.fog_density;
			QSETF(G->ad_fog_control, fld::ad_fog_currden, 448208, E(G->world)->fog_density);
			// ad_fog_control.ad_fog_targden = world.fog_density;
			QSETF(G->ad_fog_control, fld::ad_fog_targden, 448211, E(G->world)->fog_density);
			// ad_fog_control.ad_fog_diffden = 0;   // Difference
		}
		QSETF(G->ad_fog_control, fld::ad_fog_diffden, 448213, 0.0f);
		// if (ad_CheckZeroVector(world.ad_fog_colour)) {
		t0 = QI(qc::ad_CheckZeroVector(E(G->world)->ad_fog_colour) != 0.0f);
		if (t0)
		{
			// ad_fog_active = ad_FALSE;      // out of sync
			G->ad_fog_active = G->cVR_OffHand;
			// ad_fog_control.ad_fog_currcol = ad_DEF_FOGCOL; // Bad Default
			QSETV3(G->ad_fog_control, fld::ad_fog_currcol, 448220, G->ad_DEF_FOGCOL);
			// ad_fog_control.ad_fog_targcol = ad_DEF_FOGCOL; // Target
			QSETV3(G->ad_fog_control, fld::ad_fog_targcol, 448222, G->ad_DEF_FOGCOL);
			// else {
			// ad_fog_active = ad_TRUE;     // engine and QC insync
		}
		else
		{
			G->ad_fog_active = G->TRUE_;
			// ad_fog_control.ad_fog_currcol = world.ad_fog_colour;
			QSETV3(G->ad_fog_control, fld::ad_fog_currcol, 448227, E(G->world)->ad_fog_colour);
			// ad_fog_control.ad_fog_targcol = world.ad_fog_colour;
			QSETV3(G->ad_fog_control, fld::ad_fog_targcol, 448230, E(G->world)->ad_fog_colour);
			// ad_fog_control.ad_fog_diffcol = '0 0 0';  // Difference
		}
		QSETV3(G->ad_fog_control, fld::ad_fog_diffcol, 448232, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (world.ad_fog_dpextra == "") ad_fog_control.ad_fog_dpextra = ad_DEF_FOGEXT;
		if (QCPP_SEQ(E(G->world)->ad_fog_dpextra, QSTR(53418, "")))
		{
			QSETI(G->ad_fog_control, fld::ad_fog_dpextra, 448237, G->ad_DEF_FOGEXT);
			// else ad_fog_control.ad_fog_dpextra = world.ad_fog_dpextra;
		}
		else
		{
			QSETI(G->ad_fog_control, fld::ad_fog_dpextra, 448241, E(G->world)->ad_fog_dpextra);
			// ad_fog_control.state = ad_STATE_OFF; // Not fading atm
		}
		QSETF(G->ad_fog_control, fld::state, 448243, G->VR_ATT_DAGGER_);
		// ad_fog_control.ad_fog_difftime = 0; // fading fog time (seconds)
		QSETF(G->ad_fog_control, fld::ad_fog_difftime, 448245, 0.0f);
		// ad_fog_control.ad_fog_steptime = 0; // How many steps to fade
		QSETF(G->ad_fog_control, fld::ad_fog_steptime, 448247, 0.0f);
		// ad_fog_control.think = ad_fog_controller_think;
		QSETI(G->ad_fog_control, fld::think, 448249, G->ad_fog_controller_think);
		// ad_fog_control.nextthink = time + ad_FADEFOG_TIME;
		QSETF(G->ad_fog_control, fld::nextthink, 448252, G->time + G->VR_MELEE_FREE_GRIP_);
		// if (ad_fog_active) ad_change_fog(self);
		if (G->ad_fog_active != 0.0f)
		{
			qc::ad_change_fog(G->self);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:369
void ad_change_skyfog (int ad_client)
{
	QCPP_ENTERF(9839, 1);
	bool t0;
	// if (!ad_skyfog_control) return;
	if (!G->ad_skyfog_control)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_AD_SkyFog(ad_client, ad_skyfog_control.ad_skyfog_currden)) return;
	t0 = qc::VR_AD_SkyFog(ad_client, E(G->ad_skyfog_control)->ad_skyfog_currden) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// stuffcmd(ad_client, "\n\n\nr_skyfog ");
	qc::stuffcmd(ad_client, QSTR(66945, "\n\n\nr_skyfog "));
	// ad_lftos(ad_client, ad_skyfog_control.ad_skyfog_currden, 1,3, ad_BUFFER_STUFFCMD);
	qc::ad_lftos(ad_client, E(G->ad_skyfog_control)->ad_skyfog_currden, 1.0f, 3.0f, G->TRUE_);
	// stuffcmd(ad_client, "\n");
	qc::stuffcmd(ad_client, QSTR(53503, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:384
void ad_skyfog_controller_think ()
{
	QCPP_ENTERF(9840, 3);
	float t0;
	int t1 = I(86457); // (read before written on a path: the VM's slot)
	// if (self.state == ad_STATE_SETUP) {
	if (E(G->self)->state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_skyfog_difftime <= ad_FADEFOG_TIME) {
		if (E(G->self)->ad_skyfog_difftime <= G->VR_MELEE_FREE_GRIP_)
		{
			// self.state = ad_STATE_OFF;
			QSETF(G->self, fld::state, 448286, G->VR_ATT_DAGGER_);
			// self.ad_skyfog_currden = self.ad_skyfog_targden;
			QSETF(G->self, fld::ad_skyfog_currden, 448289, E(G->self)->ad_skyfog_targden);
			// ad_change_skyfog(self.owner);
			qc::ad_change_skyfog(QI(QF(E(G->self)->owner)));
			// else {
			// self.state = ad_STATE_ON;
		}
		else
		{
			QSETF(G->self, fld::state, 448294, G->TRUE_);
			// self.ad_skyfog_steptime = self.ad_skyfog_difftime / ad_FADEFOG_TIME;
			QSETF(G->self, fld::ad_skyfog_steptime, 448298, E(G->self)->ad_skyfog_difftime / G->VR_MELEE_FREE_GRIP_);
			// self.ad_skyfog_difftime = self.ad_skyfog_steptime * ad_FADEFOG_TIME;
			QSETF(G->self, fld::ad_skyfog_difftime, 448302, E(G->self)->ad_skyfog_steptime * G->VR_MELEE_FREE_GRIP_);
			// self.ad_skyfog_diffden = self.ad_skyfog_targden - self.ad_skyfog_currden;
			t0 = E(G->self)->ad_skyfog_targden - E(G->self)->ad_skyfog_currden;
			QSETF(G->self, fld::ad_skyfog_diffden, 448307, t0);
			// self.ad_skyfog_diffden = self.ad_skyfog_diffden / self.ad_skyfog_steptime;
			t0 = E(G->self)->ad_skyfog_diffden / E(G->self)->ad_skyfog_steptime;
			QSETF(G->self, fld::ad_skyfog_diffden, 448312, t0);
			// else if (self.ad_skyfog_steptime < 0 && self.state != ad_STATE_OFF) {
		}
	}
	else
	{
		t0 = E(G->self)->ad_skyfog_steptime < 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->state != G->VR_ATT_DAGGER_);
		}
		if (t0 && QF(t1))
		{
			// self.state = ad_STATE_OFF;
			QSETF(G->self, fld::state, 448322, G->VR_ATT_DAGGER_);
			// self.ad_skyfog_currden = self.ad_skyfog_targden;
			QSETF(G->self, fld::ad_skyfog_currden, 448325, E(G->self)->ad_skyfog_targden);
			// self.ad_skyfog_currden = ad_fog_check_range(self.ad_skyfog_currden);
			F(OFS_RETURN) = qc::ad_fog_check_range(E(G->self)->ad_skyfog_currden);
			QSETF(G->self, fld::ad_skyfog_currden, 448329, F(OFS_RETURN));
			// ad_change_skyfog(self.owner);
			qc::ad_change_skyfog(QI(QF(E(G->self)->owner)));
			// else if (self.state == ad_STATE_ON) {
		}
		else if (E(G->self)->state == G->TRUE_)
		{
			// self.ad_skyfog_steptime = self.ad_skyfog_steptime - 1;
			QSETF(G->self, fld::ad_skyfog_steptime, 448339, E(G->self)->ad_skyfog_steptime - 1.0f);
			// self.ad_skyfog_currden = self.ad_skyfog_currden + self.ad_skyfog_diffden;
			t0 = E(G->self)->ad_skyfog_currden + E(G->self)->ad_skyfog_diffden;
			QSETF(G->self, fld::ad_skyfog_currden, 448344, t0);
			// ad_change_skyfog(self.owner);
			qc::ad_change_skyfog(QI(QF(E(G->self)->owner)));
		}
		// self.think = ad_skyfog_controller_think;
	}
	QSETI(G->self, fld::think, 448348, G->ad_skyfog_controller_think);
	// self.nextthink = time + ad_FADEFOG_TIME;
	QSETF(G->self, fld::nextthink, 448351, G->time + G->VR_MELEE_FREE_GRIP_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:433
void ad_fade_skyfog (float ad_gf_den, float ad_gf_time)
{
	QCPP_ENTERF(9841, 1);
	// if (!ad_skyfog_control) return;
	if (!G->ad_skyfog_control)
	{
		QCPP_LEAVE(); return;
	}
	// ad_gf_den = ad_fog_check_range(ad_gf_den);
	ad_gf_den = qc::ad_fog_check_range(ad_gf_den);
	// ad_skyfog_control.ad_skyfog_targden = ad_gf_den;
	QSETF(G->ad_skyfog_control, fld::ad_skyfog_targden, 448359, ad_gf_den);
	// ad_skyfog_control.ad_skyfog_difftime = ad_gf_time;
	QSETF(G->ad_skyfog_control, fld::ad_skyfog_difftime, 448361, ad_gf_time);
	// ad_skyfog_control.state = ad_STATE_SETUP;
	QSETF(G->ad_skyfog_control, fld::state, 448363, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_globalfog.qc:452
void ad_setup_skyfog_controller ()
{
	QCPP_ENTERF(9842, 1);
	// if (!ad_skyfog_control) {
	if (!G->ad_skyfog_control)
	{
		// ad_skyfog_active = ad_FALSE;
		G->ad_skyfog_active = G->cVR_OffHand;
		// ad_skyfog_control = spawn();
		G->ad_skyfog_control = QBUILTINI(qb::spawn);
		// ad_skyfog_control.owner = self;    // Link back to client
		QSETI(G->ad_skyfog_control, fld::owner, 448370, G->self);
		// ad_skyfog_control.ad_classtype = ad_CT_CONTROL;
		QSETF(G->ad_skyfog_control, fld::ad_classtype, 448372, G->MIN_CHARMER_DISTANCE_);
		// ad_skyfog_control.solid = ad_SOLID_NOT;   // No world interaction
		QSETF(G->ad_skyfog_control, fld::solid, 448374, 0.0f);
		// ad_skyfog_control.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		QSETF(G->ad_skyfog_control, fld::movetype, 448376, 0.0f);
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
			QSETF(G->ad_skyfog_control, fld::ad_skyfog_currden, 448389, G->cVR_Forcegrab_AfterFoe);
			// ad_skyfog_control.ad_skyfog_targden = ad_DEF_SKYFOGDEN; // Target
			QSETF(G->ad_skyfog_control, fld::ad_skyfog_targden, 448391, G->cVR_Forcegrab_AfterFoe);
			// else {
			// ad_skyfog_active = ad_TRUE;     // engine and QC insync
		}
		else
		{
			G->ad_skyfog_active = G->TRUE_;
			// ad_skyfog_control.ad_skyfog_currden = world.ad_skyfog_density;
			QSETF(G->ad_skyfog_control, fld::ad_skyfog_currden, 448396, E(G->world)->ad_skyfog_density);
			// ad_skyfog_control.ad_skyfog_targden = world.ad_skyfog_density;
			QSETF(G->ad_skyfog_control, fld::ad_skyfog_targden, 448399, E(G->world)->ad_skyfog_density);
			// ad_skyfog_control.ad_skyfog_diffden = 0;   // Difference
		}
		QSETF(G->ad_skyfog_control, fld::ad_skyfog_diffden, 448401, 0.0f);
		// ad_skyfog_control.state = ad_STATE_OFF; // Not fading atm
		QSETF(G->ad_skyfog_control, fld::state, 448403, G->VR_ATT_DAGGER_);
		// ad_skyfog_control.ad_skyfog_difftime = 0; // fading sky fog time (seconds)
		QSETF(G->ad_skyfog_control, fld::ad_skyfog_difftime, 448405, 0.0f);
		// ad_skyfog_control.ad_skyfog_steptime = 0; // How many steps to fade
		QSETF(G->ad_skyfog_control, fld::ad_skyfog_steptime, 448407, 0.0f);
		// ad_skyfog_control.think = ad_skyfog_controller_think;
		QSETI(G->ad_skyfog_control, fld::think, 448409, G->ad_skyfog_controller_think);
		// ad_skyfog_control.nextthink = time + ad_FADEFOG_TIME;
		QSETF(G->ad_skyfog_control, fld::nextthink, 448412, G->time + G->VR_MELEE_FREE_GRIP_);
		// if (ad_skyfog_active) ad_change_skyfog(self);
		if (G->ad_skyfog_active != 0.0f)
		{
			qc::ad_change_skyfog(G->self);
		}
		// };
	}
	QCPP_LEAVE(); return;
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
