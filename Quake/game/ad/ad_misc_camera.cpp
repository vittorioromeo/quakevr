// ad_misc_camera.cpp -- the game code of QuakeC's ad/ad_misc_camera.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_finished = 3034;
constexpr int velocity = 16;
constexpr int button2 = 67;
constexpr int button1 = 66;
constexpr int button0 = 65;
constexpr int targetname = 91;
constexpr int ad_attachment2 = 3258;
constexpr int ad_attachment3 = 3259;
constexpr int cnt = 519;
constexpr int finalangle = 524;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_attachment = 3257;
constexpr int origin = 10;
constexpr int angles = 19;
constexpr int ad_deathtarget = 3524;
constexpr int ad_pos4 = 3078;
constexpr int ad_pos5 = 3081;
constexpr int ad_pos6 = 3084;
constexpr int ad_finaldest = 3068;
constexpr int weapon = 50;
constexpr int currentammo = 53;
constexpr int weaponmodel = 51;
constexpr int weaponframe = 52;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int avelocity = 22;
constexpr int ad_pain_finished = 3035;
constexpr int enemy = 75;
constexpr int ad_movetarget3 = 3314;
constexpr int lip = 528;
constexpr int count = 527;
constexpr int state = 529;
constexpr int frame = 30;
constexpr int dest2 = 508;
constexpr int ad_dest3 = 3055;
constexpr int view_ofs = 62;
constexpr int v_angle = 70;
constexpr int angles_z = 21;
constexpr int fixangle = 69;
constexpr int ad_angleblend = 3187;
constexpr int ad_oldenemy = 3030;
constexpr int wait = 511;
constexpr int pos1 = 530;
constexpr int ad_cam_debugarrow = 3181;
constexpr int ad_focalpoint = 3185;
constexpr int ad_walkframe = 3033;
constexpr int ad_air_finished = 3049;
constexpr int flags = 76;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int ad_th_altstand = 3388;
constexpr int ad_estate = 3338;
constexpr int sounds = 100;
constexpr int waitmin = 537;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int ad_message2 = 3217;
constexpr int ad_angletarget = 3525;
constexpr int use = 43;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int cvar = 38;
constexpr int setsize = 5;
constexpr int cvar_set = 49;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int spawn = 13;
constexpr int remove = 14;
constexpr int dprint = 22;
constexpr int ad_strcat = 9678;
constexpr int ad_fputs = 9672;
constexpr int strlen = 60;
constexpr int strstrofs = 9680;
constexpr int substring = 62;
constexpr int ad_fopen = 9671;
constexpr int ad_fclose = 9670;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_misc_camera.qc:65
void ad_camera_controller_cshift (int ad_targ, glm::vec3 ad_cs_col, float ad_cs_den)
{
	QCPP_ENTERF(11236, 5);
	bool t0;
	// if (VR_AD_Tint(ad_targ, ad_cs_col, ad_cs_den, 1)) return;
	t0 = qc::VR_AD_Tint(ad_targ, ad_cs_col, ad_cs_den, 1.0f) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// stuffcmd(ad_targ, "v_cshift ");
	qc::stuffcmd(ad_targ, QSTR(67775, "v_cshift "));
	// stuffcmd(ad_targ, ftos(rint(ad_cs_col_x))); stuffcmd(ad_targ, " ");
	QBUILTIN(qb::ftos, qbi::rint(ad_cs_col.x));
	qc::stuffcmd(ad_targ, QI(F(OFS_RETURN)));
	qc::stuffcmd(ad_targ, QSTR(53739, " "));
	// stuffcmd(ad_targ, ftos(rint(ad_cs_col_y))); stuffcmd(ad_targ, " ");
	QBUILTIN(qb::ftos, qbi::rint(ad_cs_col.y));
	qc::stuffcmd(ad_targ, QI(F(OFS_RETURN)));
	qc::stuffcmd(ad_targ, QSTR(53739, " "));
	// stuffcmd(ad_targ, ftos(rint(ad_cs_col_z))); stuffcmd(ad_targ, " ");
	QBUILTIN(qb::ftos, qbi::rint(ad_cs_col.z));
	qc::stuffcmd(ad_targ, QI(F(OFS_RETURN)));
	qc::stuffcmd(ad_targ, QSTR(53739, " "));
	// stuffcmd(ad_targ, ftos(rint(ad_cs_den))); stuffcmd(ad_targ, "\n");
	QBUILTIN(qb::ftos, qbi::rint(ad_cs_den));
	qc::stuffcmd(ad_targ, QI(F(OFS_RETURN)));
	qc::stuffcmd(ad_targ, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:76
void ad_camera_tracking_finish ()
{
	QCPP_ENTERF(11237, 5);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 530979, 0.0f);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 530981, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:83
void ad_camera_reset_buttons (int ad_targ)
{
	QCPP_ENTERF(11238, 4);
	// if (ad_targ.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// ad_targ.button0 = ad_targ.button1 = ad_targ.button2 = 0;
		QSETF(ad_targ, fld::button2, 530988, 0.0f);
		QSETF(ad_targ, fld::button1, 530990, 0.0f);
		QSETF(ad_targ, fld::button0, 530992, 0.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:91
float ad_camera_check_buttons (int ad_targ)
{
	QCPP_ENTERF(11239, 4);
	float t0;
	// if (ad_targ.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_targ.button0 || ad_targ.button1 || ad_targ.button2) return ad_TRUE;
		t0 = E(ad_targ)->button0;
		t0 = t0 || E(ad_targ)->button1;
		if (t0 || E(ad_targ)->button2)
		{
			return QRET(G->TRUE_);
		}
		// return ad_FALSE;
	}
	return QRET(0.0f);
}

// ad/ad_misc_camera.qc:102
void ad_camera_check_skip (int ad_targ)
{
	QCPP_ENTERF(11240, 2);
	bool t0;
	// if (ad_cam_exit == ad_CINECAM_SKIP_ACTIVE) {
	if (G->ad_cam_exit == G->TRUE_)
	{
		// if (ad_camera_check_buttons(ad_targ)) {
		t0 = qc::ad_camera_check_buttons(ad_targ) != 0.0f;
		if (t0)
		{
			// ad_camera_reset_buttons(ad_targ);
			qc::ad_camera_reset_buttons(ad_targ);
			// ad_cam_exit = ad_CINECAM_SKIP_DONE;
			G->ad_cam_exit = G->VR_ATT_DAGGER_;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:117
float ad_camera_check_anglezero (float ad_cam_angle1, float ad_cam_angle2)
{
	QCPP_ENTERF(11241, 3);
	float ad_cam_anglesmall, ad_cam_anglelarge, ad_cam_angledist, ad_cam_anglewrap;
	// ad_cam_anglelarge = ad_mathlib_max(ad_cam_angle1, ad_cam_angle2);
	ad_cam_anglelarge = qc::ad_mathlib_max(ad_cam_angle1, ad_cam_angle2);
	// ad_cam_anglesmall = ad_mathlib_min(ad_cam_angle1, ad_cam_angle2);
	ad_cam_anglesmall = qc::ad_mathlib_min(ad_cam_angle1, ad_cam_angle2);
	// ad_cam_angledist = ad_cam_anglelarge - ad_cam_anglesmall;
	ad_cam_angledist = ad_cam_anglelarge - ad_cam_anglesmall;
	// ad_cam_anglewrap = (360 - ad_cam_anglelarge) + ad_cam_anglesmall;
	ad_cam_anglewrap = (360.0f - ad_cam_anglelarge) + ad_cam_anglesmall;
	// if (ad_cam_anglewrap < ad_cam_angledist) return ad_TRUE;
	if (ad_cam_anglewrap < ad_cam_angledist)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_misc_camera.qc:140
float ad_bezier_axis (float ad_baxis_start, float ad_baxis_control, float ad_baxis_end, float ad_baxis_time)
{
	QCPP_ENTERF(11242, 13);
	float ad_baxis_1, ad_baxis_2, ad_baxis_3, ad_baxis_return;
	// ad_baxis_1 = ((1 - ad_baxis_time) * (1 - ad_baxis_time)) * ad_baxis_start;
	ad_baxis_1 = ((1.0f - ad_baxis_time) * (1.0f - ad_baxis_time)) * ad_baxis_start;
	// ad_baxis_2 = ((2 * ad_baxis_time) * (1 - ad_baxis_time)) * ad_baxis_control;
	ad_baxis_2 = ((2.0f * ad_baxis_time) * (1.0f - ad_baxis_time)) * ad_baxis_control;
	// ad_baxis_3 = (ad_baxis_time * ad_baxis_time) * ad_baxis_end;
	ad_baxis_3 = (ad_baxis_time * ad_baxis_time) * ad_baxis_end;
	// ad_baxis_return = ad_baxis_1 + ad_baxis_2 + ad_baxis_3;
	ad_baxis_return = (ad_baxis_1 + ad_baxis_2) + ad_baxis_3;
	// return ad_baxis_return;
	return QRET(ad_baxis_return);
}

// ad/ad_misc_camera.qc:154
glm::vec3 ad_bezier_curve (glm::vec3 ad_bez_start, glm::vec3 ad_bez_control, glm::vec3 ad_bez_end, float ad_bez_timemax, float ad_bez_timeleft)
{
	QCPP_ENTERF(11243, 3);
	float ad_bez_time;
	glm::vec3 ad_bez_result;
	// ad_bez_time = ad_bez_timeleft / ad_bez_timemax;
	ad_bez_time = ad_bez_timeleft / ad_bez_timemax;
	// if (ad_bez_time <= 0) ad_bez_time = 0;
	if (ad_bez_time <= 0.0f)
	{
		ad_bez_time = 0.0f;
	}
	// if (ad_bez_time >= 1) ad_bez_time = 1;
	if (ad_bez_time >= 1.0f)
	{
		ad_bez_time = 1.0f;
	}
	// ad_bez_result_x = ad_bezier_axis(ad_bez_start_x, ad_bez_control_x, ad_bez_end_x, ad_bez_time);
	ad_bez_result.x = qc::ad_bezier_axis(ad_bez_start.x, ad_bez_control.x, ad_bez_end.x, ad_bez_time);
	// ad_bez_result_y = ad_bezier_axis(ad_bez_start_y, ad_bez_control_y, ad_bez_end_y, ad_bez_time);
	ad_bez_result.y = qc::ad_bezier_axis(ad_bez_start.y, ad_bez_control.y, ad_bez_end.y, ad_bez_time);
	// ad_bez_result_z = ad_bezier_axis(ad_bez_start_z, ad_bez_control_z, ad_bez_end_z, ad_bez_time);
	ad_bez_result.z = qc::ad_bezier_axis(ad_bez_start.z, ad_bez_control.z, ad_bez_end.z, ad_bez_time);
	// return ad_bez_result;
	return QRET(ad_bez_result);
}

// ad/ad_misc_camera.qc:177
void ad_misc_camera_bezier_debug ()
{
	QCPP_ENTERF(11244, 3);
	// if (self.ad_nodebuginfo == ad_TRUE) return;
	if (E(G->self)->ad_nodebuginfo == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attachment2 = find(world, targetname, self.ad_controltarget);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_controltarget));
	QSETI(G->self, fld::ad_attachment2, 531080, I(OFS_RETURN));
	// self.ad_attachment3 = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::ad_attachment3, 531086, I(OFS_RETURN));
	// ad_spawn_marker(self.origin, ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(G->self)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_spawn_marker(self.ad_attachment2.origin, ad_SPNMARK_GREEN);
	qc::ad_spawn_marker(E(E(G->self)->ad_attachment2)->origin, G->VR_ATT_DAGGER_);
	// ad_spawn_marker(self.ad_attachment3.origin, ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(E(G->self)->ad_attachment3)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cnt = 0.1;
	QSETF(G->self, fld::cnt, 531099, 0.100000001f);
	// while (self.cnt < 1) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->cnt < 1.0f)) break;
		// self.finalangle = ad_bezier_curve(self.origin, self.ad_attachment2.origin, self.ad_attachment3.origin, 1, self.cnt);
		QSETV(OFS_RETURN, qc::ad_bezier_curve(E(G->self)->origin, E(E(G->self)->ad_attachment2)->origin, E(E(G->self)->ad_attachment3)->origin, 1.0f, E(G->self)->cnt));
		QSETV3(G->self, fld::finalangle, 531112, QV(OFS_RETURN));
		// ad_spawn_marker(self.finalangle, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->finalangle, G->cVR_OffHand);
		// self.cnt = self.cnt + 0.1;
		QSETF(G->self, fld::cnt, 531119, E(G->self)->cnt + 0.100000001f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:206
void ad_camera_controller_think ()
{
	QCPP_ENTERF(11245, 7);
	int t0, t1;
	glm::vec3 v0;
	// self.think = ad_camera_controller_think;
	QSETI(G->self, fld::think, 531123, G->ad_camera_controller_think);
	// self.nextthink = time + ad_CINECAM_CONTIME;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 531126);
	QCPP_STOREP(t1, QI(G->time + G->VR_MELEE_FREE_GRIP_));
	// if (ad_cam_active == ad_CINECAM_SETUP) {
	if (G->ad_cam_active == G->TRUE_)
	{
		// if (ad_cam_focus.ad_classtype != ad_CT_MISCCAM) ad_cam_active = ad_CINECAM_OFF;
		if (E(G->ad_cam_focus)->ad_classtype != G->ad_CT_MISCCAM)
		{
			G->ad_cam_active = G->cVR_OffHand;
			// else if (!(ad_cam_client.flags & ad_FL_CLIENT)) ad_cam_active = ad_CINECAM_OFF;
		}
		else if (!QI((float)((int)E(G->ad_cam_client)->flags & (int)G->FL_CLIENT_)))
		{
			G->ad_cam_active = G->cVR_OffHand;
			// else ad_cam_active = ad_CINECAM_STARTUP;
		}
		else
		{
			G->ad_cam_active = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// if (ad_cam_active == ad_CINECAM_STARTUP) {
		}
	}
	if (G->ad_cam_active == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// ad_cinematic_running = ad_TRUE;
		G->ad_cinematic_running = G->TRUE_;
		// ad_cam_locked = ad_FALSE;  // No angle update
		G->ad_cam_locked = G->cVR_OffHand;
		// ad_cam_movement = ad_FALSE; // No movement tracking
		G->ad_cam_movement = G->cVR_OffHand;
		// ad_cam_fakeplay = ad_FALSE; // The invisible man
		G->ad_cam_fakeplay = G->cVR_OffHand;
		// ad_cam_angle = '0 0 0'; // Reset angles
		G->ad_cam_angle = glm::vec3(0.0f, 0.0f, 0.0f);
		// ad_cam_lastanglevalid = ad_FALSE; // Reset angle smoothing
		G->ad_cam_lastanglevalid = G->cVR_OffHand;
		// self.ad_attachment = self.ad_attachment2 = world;
		QSETI(G->self, fld::ad_attachment2, 531149, G->world);
		QSETI(G->self, fld::ad_attachment, 531151, G->world);
		// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_PLAYER) {
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_cam_fakeplay = ad_TRUE;
			G->ad_cam_fakeplay = G->TRUE_;
			// if (ad_cam_focus.ad_modeltarget != "") {
			if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_modeltarget, QSTR(53425, ""))))
			{
				// self.ad_attachment = find(world, targetname, ad_cam_focus.ad_modeltarget);
				QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->ad_cam_focus)->ad_modeltarget));
				QSETI(G->self, fld::ad_attachment, 531165, I(OFS_RETURN));
				// if (self.ad_attachment) {
				if (E(G->self)->ad_attachment)
				{
					// if (ad_developer > 0 && !self.ad_nodebuginfo)
					t0 = QI(G->ad_developer > 0.0f);
					if (t0)
					{
						t1 = QI(!E(G->self)->ad_nodebuginfo);
					}
					if (QF(t0) && QF(t1))
					{
						// ad_spawn_marker(self.ad_attachment.origin, ad_SPNMARK_RED);
						qc::ad_spawn_marker(E(E(G->self)->ad_attachment)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					}
					// if (self.ad_attachment.ad_classtype == ad_CT_MISCTELEPORT) {
					if (E(E(G->self)->ad_attachment)->ad_classtype == G->ad_CT_MISCTELEPORT)
					{
						// self.ad_attachment.origin = self.ad_attachment.origin - '0 0 27';
						v0 = E(E(G->self)->ad_attachment)->origin - glm::vec3(0.0f, 0.0f, 27.0f);
						QSETV3(E(G->self)->ad_attachment, fld::origin, 531187, v0);
						// self.ad_attachment.angles = self.ad_attachment.mangle;
						v0 = E(E(G->self)->ad_attachment)->mangle;
						t1 = QCPP_ADDRESS(E(G->self)->ad_attachment, fld::angles, 531192);
						QCPP_STOREPV3(t1, v0);
					}
					// if (ad_cam_focus.ad_returntarget != "") {
				}
			}
		}
		if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_returntarget, QSTR(53425, ""))))
		{
			// self.ad_attachment2 = find(world, targetname, ad_cam_focus.ad_returntarget);
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->ad_cam_focus)->ad_returntarget));
			QSETI(G->self, fld::ad_attachment2, 531201, I(OFS_RETURN));
			// if (self.ad_attachment2) {
			if (E(G->self)->ad_attachment2)
			{
				// if (ad_developer > 0 && !self.ad_nodebuginfo)
				t0 = QI(G->ad_developer > 0.0f);
				if (t0)
				{
					t1 = QI(!E(G->self)->ad_nodebuginfo);
				}
				if (QF(t0) && QF(t1))
				{
					// ad_spawn_marker(self.ad_attachment2.origin, ad_SPNMARK_RED);
					qc::ad_spawn_marker(E(E(G->self)->ad_attachment2)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				// if (self.ad_attachment2.ad_classtype == ad_CT_MISCTELEPORT) {
				if (E(E(G->self)->ad_attachment2)->ad_classtype == G->ad_CT_MISCTELEPORT)
				{
					// self.ad_attachment2.origin = self.ad_attachment2.origin - '0 0 27';
					v0 = E(E(G->self)->ad_attachment2)->origin - glm::vec3(0.0f, 0.0f, 27.0f);
					QSETV3(E(G->self)->ad_attachment2, fld::origin, 531223, v0);
					// self.ad_attachment2.angles = self.ad_attachment2.mangle;
					v0 = E(E(G->self)->ad_attachment2)->mangle;
					QSETV3(E(G->self)->ad_attachment2, fld::angles, 531228, v0);
				}
				// if (ad_cam_focus.ad_deathtarget == "") self.ad_deathtarget = "";
			}
		}
		if (QCPP_SEQ(E(G->ad_cam_focus)->ad_deathtarget, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_deathtarget, 531233, QSTR(53425, ""));
			// else self.ad_deathtarget = ad_cam_focus.ad_deathtarget;
		}
		else
		{
			QSETI(G->self, fld::ad_deathtarget, 531237, E(G->ad_cam_focus)->ad_deathtarget);
			// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_SKIPABLE)
		}
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_cam_exit = ad_CINECAM_SKIP_ACTIVE;  // Chck for button inputs
			G->ad_cam_exit = G->TRUE_;
			// else ad_cam_exit = ad_CINECAM_SKIP_OFF;  // No skip function
		}
		else
		{
			G->ad_cam_exit = G->cVR_OffHand;
			// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_FIXEDANGLE)
		}
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// ad_cam_fixangle = ad_CINECAM_FIXANGLE_ACTIVE; // Read first camera
			G->ad_cam_fixangle = G->TRUE_;
			// else ad_cam_fixangle = ad_CINECAM_FIXANGLE_OFF; // Reset everytime
		}
		else
		{
			G->ad_cam_fixangle = G->cVR_OffHand;
			// ad_cam_hudsize = cvar("viewsize");
		}
		G->ad_cam_hudsize = QBUILTINF(qb::cvar, QSTR(68494, "viewsize"));
		// ad_cam_crosshair = cvar("crosshair");
		G->ad_cam_crosshair = QBUILTINF(qb::cvar, QSTR(68495, "crosshair"));
		// self.ad_pos4 = ad_cam_client.origin;   // Model/entity location
		QSETV3(G->self, fld::ad_pos4, 531260, E(G->ad_cam_client)->origin);
		// self.ad_pos5 = ad_cam_client.view_ofs;  // Origin offset
		QSETV3(G->self, fld::ad_pos5, 531263, E(G->ad_cam_client)->view_ofs);
		// self.ad_pos6 = ad_cam_client.velocity;  // Movement (Not used)
		QSETV3(G->self, fld::ad_pos6, 531266, E(G->ad_cam_client)->velocity);
		// self.finalangle = ad_cam_client.angles; // Model angle
		QSETV3(G->self, fld::finalangle, 531269, E(G->ad_cam_client)->angles);
		// self.ad_finaldest = ad_cam_client.v_angle; // Viewing angle
		QSETV3(G->self, fld::ad_finaldest, 531272, E(G->ad_cam_client)->v_angle);
		// self.weapon = ad_cam_client.weapon;  // Current weapon
		QSETF(G->self, fld::weapon, 531275, E(G->ad_cam_client)->weapon);
		// self.currentammo = ad_cam_client.currentammo;
		QSETF(G->self, fld::currentammo, 531278, E(G->ad_cam_client)->currentammo);
		// self.weaponmodel = ad_cam_client.weaponmodel;
		QSETI(G->self, fld::weaponmodel, 531281, E(G->ad_cam_client)->weaponmodel);
		// self.weaponframe = ad_cam_client.weaponframe;
		t1 = QCPP_ADDRESS(G->self, fld::weaponframe, 531284);
		QCPP_STOREP(t1, QI(E(G->ad_cam_client)->weaponframe));
		// ad_cam_client.takedamage = ad_DAMAGE_NO;
		QSETF(G->ad_cam_client, fld::takedamage, 531286, 0.0f);
		// ad_cam_client.solid = ad_SOLID_NOT;
		QSETF(G->ad_cam_client, fld::solid, 531288, 0.0f);
		// ad_cam_client.movetype = ad_MOVETYPE_NONE;
		QSETF(G->ad_cam_client, fld::movetype, 531290, 0.0f);
		// setsize(ad_cam_client, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_client, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_client.velocity = ad_cam_client.avelocity = '0 0 0';
		QSETV3(G->ad_cam_client, fld::avelocity, 531296, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->ad_cam_client, fld::velocity, 531298, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_sequence = ad_CINECAM_SEQ_FIRST;
		G->ad_cam_sequence = G->TRUE_;
		// if (ad_cam_startup) ad_cam_active = ad_CINECAM_NEXTCAM;
		if (G->ad_cam_startup != 0.0f)
		{
			G->ad_cam_active = G->FL_CLIENT_;
			// else ad_cam_active = ad_CINECAM_FADEOUT;
		}
		else
		{
			G->ad_cam_active = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			// if (ad_cam_active == ad_CINECAM_MESSAGE) {
		}
	}
	if (G->ad_cam_active == G->VR_GRAB_GRENADE_POUCH_)
	{
		// if (ad_cam_exit != ad_CINECAM_SKIP_DONE) {
		if (G->ad_cam_exit != G->VR_ATT_DAGGER_)
		{
			// if (ad_cam_focus.wait < 0) self.ad_attack_finished = -1;
			if (E(G->ad_cam_focus)->wait < 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 531313, -1.0f);
				// else if (ad_cam_focus.wait == 0) self.ad_attack_finished = 0;
			}
			else if (E(G->ad_cam_focus)->wait == 0.0f)
			{
				QSETF(G->self, fld::ad_attack_finished, 531319, 0.0f);
				// else self.ad_attack_finished = time + ad_cam_focus.wait;
			}
			else
			{
				t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 531324);
				QCPP_STOREP(t1, QI(G->time + E(G->ad_cam_focus)->wait));
				// if (ad_cam_focus.message) {
			}
			if (E(G->ad_cam_focus)->message)
			{
				// ad_centerprint(ad_cam_client, ad_cam_focus.message);
				qc::ad_centerprint(G->ad_cam_client, QI(QF(E(G->ad_cam_focus)->message)));
				// sound (ad_cam_client, ad_CHAN_VOICE, ad_cam_focus.noise, 1, ad_ATTN_NORM);
				qc::sound(G->ad_cam_client, G->VR_ATT_DAGGER_, QI(QF(E(G->ad_cam_focus)->noise)), 1.0f, G->TRUE_);
			}
			// self.ad_pain_finished = ad_FALSE;
		}
		QSETF(G->self, fld::ad_pain_finished, 531337, 0.0f);
		// ad_cam_active = ad_CINECAM_WAIT;
		G->ad_cam_active = G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	// if (ad_cam_active == ad_CINECAM_WAIT) {
	if (G->ad_cam_active == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// if (ad_cam_exit == ad_CINECAM_SKIP_DONE) {
		if (G->ad_cam_exit == G->VR_ATT_DAGGER_)
		{
			// ad_cam_active = ad_CINECAM_NEXTCAM;
			G->ad_cam_active = G->FL_CLIENT_;
			// ad_cam_sequence = ad_CINECAM_SEQ_LAST;
			G->ad_cam_sequence = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// else {
			// if (self.ad_attack_finished == -1) {
		}
		else
		{
			if (E(G->self)->ad_attack_finished == -1.0f)
			{
				// if (ad_camera_check_buttons(ad_cam_client)) {
				t0 = QI(qc::ad_camera_check_buttons(G->ad_cam_client) != 0.0f);
				if (t0)
				{
					// ad_camera_reset_buttons(ad_cam_client);
					qc::ad_camera_reset_buttons(G->ad_cam_client);
					// self.ad_pain_finished = ad_TRUE;
					QSETF(G->self, fld::ad_pain_finished, 531356, G->TRUE_);
				}
				// else if (self.ad_attack_finished < time) self.ad_pain_finished = ad_TRUE;
			}
			else if (E(G->self)->ad_attack_finished < G->time)
			{
				QSETF(G->self, fld::ad_pain_finished, 531362, G->TRUE_);
				// else ad_camera_check_skip(ad_cam_client);
			}
			else
			{
				qc::ad_camera_check_skip(G->ad_cam_client);
				// if (self.ad_pain_finished) {
			}
			if (E(G->self)->ad_pain_finished != 0.0f)
			{
				// ad_cam_active = ad_CINECAM_FADEOUT;
				G->ad_cam_active = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				// self.ad_pain_finished = ad_FALSE;
				QSETF(G->self, fld::ad_pain_finished, 531371, 0.0f);
				// if (ad_cam_focus.target == "") {
				if (QCPP_SEQ(E(G->ad_cam_focus)->target, QSTR(53425, "")))
				{
					// ad_cam_sequence = ad_CINECAM_SEQ_LAST;
					G->ad_cam_sequence = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
					// else {
					// self.enemy = find(world, targetname, ad_cam_focus.target);
				}
				else
				{
					QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->ad_cam_focus)->target));
					QSETI(G->self, fld::enemy, 531382, I(OFS_RETURN));
					// if (self.enemy.ad_classtype == ad_CT_MISCCAM) {
					if (E(E(G->self)->enemy)->ad_classtype == G->ad_CT_MISCCAM)
					{
						// self.enemy.ad_movetarget3 = ad_cam_focus;
						t1 = QCPP_ADDRESS(E(G->self)->enemy, fld::ad_movetarget3, 531389);
						QCPP_STOREP(t1, G->ad_cam_focus);
						// ad_cam_focus = self.enemy;
						G->ad_cam_focus = E(G->self)->enemy;
						// else ad_cam_sequence = ad_CINECAM_SEQ_LAST;
					}
					else
					{
						G->ad_cam_sequence = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
						// if (ad_cam_active == ad_CINECAM_FADEOUT) {
					}
				}
			}
		}
	}
	if (G->ad_cam_active == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_FADEOUT) {
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.lip = ad_CINECAM_MAXSHIFT / (ad_cam_focus.waitmin / ad_CINECAM_CONTIME);
			t1 = QCPP_ADDRESS(G->self, fld::lip, 531403);
			QCPP_STOREP(t1, QI(G->ad_SVR_RUNEFLAG / (E(G->ad_cam_focus)->waitmin / G->VR_MELEE_FREE_GRIP_)));
			// ad_cam_colour = ad_cam_focus.pos1;  // Fade In background
			G->ad_cam_colour = E(G->ad_cam_focus)->pos1;
			// self.count = ad_CINECAM_MINSHIFT;  // Initial density
			QSETF(G->self, fld::count, 531406, 0.0f);
			// self.cnt = ad_CINECAM_FADEUP;   // Fade direction
			QSETF(G->self, fld::cnt, 531408, G->TRUE_);
			// self.state = ad_CINECAM_NEXTCAM;  // Next function
			QSETF(G->self, fld::state, 531410, G->FL_CLIENT_);
			// ad_cam_active = ad_CINECAM_FADE;   // Start fade process
			G->ad_cam_active = G->IID_ROCKETS_;
			// else ad_cam_active = ad_CINECAM_NEXTCAM;
		}
		else
		{
			G->ad_cam_active = G->FL_CLIENT_;
			// if (ad_cam_active == ad_CINECAM_NEXTCAM) {
		}
	}
	if (G->ad_cam_active == G->FL_CLIENT_)
	{
		// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_FADEIN)
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_camera_controller_cshift(ad_cam_client, ad_cam_focus.pos1, ad_CINECAM_MAXSHIFT);
			qc::ad_camera_controller_cshift(G->ad_cam_client, E(G->ad_cam_focus)->pos1, G->ad_SVR_RUNEFLAG);
		}
		// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_ENDCAMERA)
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// ad_cam_sequence = ad_CINECAM_SEQ_LAST;
			G->ad_cam_sequence = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		// if (ad_cam_sequence == ad_CINECAM_SEQ_LAST) {
		if (G->ad_cam_sequence == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// cvar_set("viewsize", ftos(ad_cam_hudsize));
			QBUILTIN(qb::ftos, G->ad_cam_hudsize);
			QBUILTIN(qb::cvar_set, QSTR(68494, "viewsize"), F(OFS_RETURN));
			// cvar_set("crosshair", ftos(ad_cam_crosshair));
			QBUILTIN(qb::ftos, G->ad_cam_crosshair);
			QBUILTIN(qb::cvar_set, QSTR(68495, "crosshair"), F(OFS_RETURN));
			// ad_cam_player.state = ad_FALSE;
			QSETF(G->ad_cam_player, fld::state, 531442, 0.0f);
			// setmodel(ad_cam_player, ad_MODEL_EMPTY);
			QBUILTIN(qb::setmodel, G->ad_cam_player, G->ad_MODEL_EMPTY);
			// setsize(ad_cam_player, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->ad_cam_player, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// ad_cam_player.frame = 0;
			QSETF(G->ad_cam_player, fld::frame, 531451, 0.0f);
			// setmodel (ad_cam_client, ad_MODEL_PLAYER);
			QBUILTIN(qb::setmodel, G->ad_cam_client, G->ad_MODEL_PLAYER);
			// ad_modelindex_player = ad_cam_client.modelindex;
			G->ad_modelindex_player = E(G->ad_cam_client)->modelindex;
			// setsize (ad_cam_client, ad_cam_client.ad_bbmins, ad_cam_client.ad_bbmaxs);
			QBUILTIN(qb::setsize, G->ad_cam_client, E(G->ad_cam_client)->ad_bbmins, E(G->ad_cam_client)->ad_bbmaxs);
			// ad_cam_client.solid = ad_SOLID_SLIDEBOX;
			QSETF(G->ad_cam_client, fld::solid, 531461, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_cam_client.movetype = ad_MOVETYPE_WALK;
			QSETF(G->ad_cam_client, fld::movetype, 531463, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// if (self.ad_attachment2) {
			if (E(G->self)->ad_attachment2)
			{
				// self.dest2 = self.ad_attachment2.origin;
				v0 = E(E(G->self)->ad_attachment2)->origin;
				QSETV3(G->self, fld::dest2, 531469, v0);
				// self.ad_dest3 = self.ad_attachment2.angles;
				v0 = E(E(G->self)->ad_attachment2)->angles;
				QSETV3(G->self, fld::ad_dest3, 531473, v0);
				// else {
				// self.dest2 = self.ad_pos4;
			}
			else
			{
				QSETV3(G->self, fld::dest2, 531477, E(G->self)->ad_pos4);
				// self.ad_dest3 = self.ad_finaldest;
				QSETV3(G->self, fld::ad_dest3, 531480, E(G->self)->ad_finaldest);
				// setorigin(ad_cam_client, self.dest2);
			}
			QBUILTIN(qb::setorigin, G->ad_cam_client, E(G->self)->dest2);
			// ad_cam_client.view_ofs = self.ad_pos5;
			QSETV3(G->ad_cam_client, fld::view_ofs, 531486, E(G->self)->ad_pos5);
			// ad_cam_client.velocity = ad_cam_client.avelocity = '0 0 0';
			QSETV3(G->ad_cam_client, fld::avelocity, 531488, glm::vec3(0.0f, 0.0f, 0.0f));
			QSETV3(G->ad_cam_client, fld::velocity, 531490, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_cam_client.weapon = self.weapon;
			QSETF(G->ad_cam_client, fld::weapon, 531493, E(G->self)->weapon);
			// ad_cam_client.currentammo = self.currentammo;
			QSETF(G->ad_cam_client, fld::currentammo, 531496, E(G->self)->currentammo);
			// ad_cam_client.weaponmodel = self.weaponmodel;
			QSETI(G->ad_cam_client, fld::weaponmodel, 531499, E(G->self)->weaponmodel);
			// ad_cam_client.weaponframe = self.weaponframe;
			t1 = QCPP_ADDRESS(G->ad_cam_client, fld::weaponframe, 531502);
			QCPP_STOREP(t1, QI(E(G->self)->weaponframe));
			// ad_cam_angle = self.ad_dest3;
			G->ad_cam_angle = E(G->self)->ad_dest3;
			// ad_cam_client.angles = ad_cam_client.v_angle = ad_cam_angle;
			QSETV3(G->ad_cam_client, fld::v_angle, 531505, G->ad_cam_angle);
			QSETV3(G->ad_cam_client, fld::angles, 531507, G->ad_cam_angle);
			// ad_cam_client.angles_z = 0; // No drunk camera angles
			QSETF(G->ad_cam_client, fld::angles_z, 531509, 0.0f);
			// ad_cam_client.fixangle = ad_TRUE;
			QSETF(G->ad_cam_client, fld::fixangle, 531511, G->TRUE_);
			// ad_cam_locked = ad_FALSE;
			G->ad_cam_locked = G->cVR_OffHand;
			// ad_cam_movement = ad_FALSE;
			G->ad_cam_movement = G->cVR_OffHand;
			// ad_cam_bezier = ad_FALSE;
			G->ad_cam_bezier = G->cVR_OffHand;
			// else {
			// setorigin(ad_cam_client, ad_cam_focus.origin);
		}
		else
		{
			QBUILTIN(qb::setorigin, G->ad_cam_client, E(G->ad_cam_focus)->origin);
			// ad_cam_client.view_ofs = ad_cam_focus.view_ofs;
			QSETV3(G->ad_cam_client, fld::view_ofs, 531521, E(G->ad_cam_focus)->view_ofs);
			// if (ad_cam_focus.ad_angleblend <= 0 || ad_cam_focus.ad_angleblend >= 1)
			t0 = QI(E(G->ad_cam_focus)->ad_angleblend <= 0.0f);
			if (!t0)
			{
				t1 = QI(E(G->ad_cam_focus)->ad_angleblend >= 1.0f);
			}
			if (QF(t0) || QF(t1))
			{
				// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
				QSETF(G->ad_cam_focus, fld::ad_angleblend, 531530, G->ad_CINECAM_ANGLEBLEND);
			}
			// ad_cam_locked = ad_TRUE;
			G->ad_cam_locked = G->TRUE_;
			// if (ad_cam_focus.ad_controltarget != "") {
			if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_controltarget, QSTR(53425, ""))))
			{
				// self.enemy = find(world, targetname, ad_cam_focus.ad_controltarget);
				QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->ad_cam_focus)->ad_controltarget));
				QSETI(G->self, fld::enemy, 531540, I(OFS_RETURN));
				// self.ad_oldenemy = find(world, targetname, ad_cam_focus.target);
				QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->ad_cam_focus)->target));
				QSETI(G->self, fld::ad_oldenemy, 531546, I(OFS_RETURN));
				// if (self.enemy && self.ad_oldenemy) {
				t1 = E(G->self)->ad_oldenemy;
				if (QF(E(G->self)->enemy) && QF(t1))
				{
					// if (ad_developer > 0) {
					if (G->ad_developer > 0.0f)
					{
						// setmodel(ad_cam_track, ad_MODEL_BROKEN);
						QBUILTIN(qb::setmodel, G->ad_cam_track, G->ad_MODEL_BROKEN);
						// setsize(ad_cam_track, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
						QBUILTIN(qb::setsize, G->ad_cam_track, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
					}
					// ad_cam_track.origin = ad_cam_focus.origin;
					QSETV3(G->ad_cam_track, fld::origin, 531562, E(G->ad_cam_focus)->origin);
					// if (ad_cam_focus.ad_waitmin3 <= 0.1 || self.enemy.origin == ad_cam_focus.origin) {
					t0 = QI(E(G->ad_cam_focus)->ad_waitmin3 <= 0.100000001f);
					if (!t0)
					{
						t1 = QI(qveq(E(E(G->self)->enemy)->origin, E(G->ad_cam_focus)->origin));
					}
					if (QF(t0) || QF(t1))
					{
						// setorigin(ad_cam_client, ad_cam_focus.origin);
						QBUILTIN(qb::setorigin, G->ad_cam_client, E(G->ad_cam_focus)->origin);
						// ad_cam_movement = ad_FALSE;
						G->ad_cam_movement = G->cVR_OffHand;
						// else {
						// setorigin(ad_cam_track, ad_cam_focus.origin);
					}
					else
					{
						QBUILTIN(qb::setorigin, G->ad_cam_track, E(G->ad_cam_focus)->origin);
						// ad_cam_track.angles = ad_cam_focus.angles;
						QSETV3(G->ad_cam_track, fld::angles, 531582, E(G->ad_cam_focus)->angles);
						// ad_cam_track.ad_pos4 = ad_cam_focus.origin;
						QSETV3(G->ad_cam_track, fld::ad_pos4, 531585, E(G->ad_cam_focus)->origin);
						// ad_cam_track.ad_pos5 = self.enemy.origin;
						v0 = E(E(G->self)->enemy)->origin;
						QSETV3(G->ad_cam_track, fld::ad_pos5, 531589, v0);
						// ad_cam_track.ad_pos6 = self.ad_oldenemy.origin;
						v0 = E(E(G->self)->ad_oldenemy)->origin;
						QSETV3(G->ad_cam_track, fld::ad_pos6, 531593, v0);
						// ad_cam_track.wait = ad_cam_focus.ad_waitmin3;
						QSETF(G->ad_cam_track, fld::wait, 531596, E(G->ad_cam_focus)->ad_waitmin3);
						// ad_cam_track.velocity = '0 0 0';
						QSETV3(G->ad_cam_track, fld::velocity, 531598, glm::vec3(0.0f, 0.0f, 0.0f));
						// ad_cam_track.ad_attack_finished = time + ad_cam_track.wait;
						QSETF(G->ad_cam_track, fld::ad_attack_finished, 531602, G->time + E(G->ad_cam_track)->wait);
						// ad_cam_track.think = ad_camera_tracking_finish;
						QSETI(G->ad_cam_track, fld::think, 531604, G->ad_camera_tracking_finish);
						// ad_cam_track.nextthink = time + ad_cam_track.wait;
						t1 = QCPP_ADDRESS(G->ad_cam_track, fld::nextthink, 531608);
						QCPP_STOREP(t1, QI(G->time + E(G->ad_cam_track)->wait));
						// ad_cam_movement = ad_TRUE;
						G->ad_cam_movement = G->TRUE_;
						// ad_cam_bezier = ad_TRUE;
						G->ad_cam_bezier = G->TRUE_;
						// else if (ad_cam_focus.ad_sighttarget != "") {
					}
				}
			}
			else if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_sighttarget, QSTR(53425, ""))))
			{
				// self.enemy = find(world, targetname, ad_cam_focus.ad_sighttarget);
				QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->ad_cam_focus)->ad_sighttarget));
				QSETI(G->self, fld::enemy, 531620, I(OFS_RETURN));
				// if (self.enemy) {
				if (E(G->self)->enemy)
				{
					// if (ad_developer > 0) {
					if (G->ad_developer > 0.0f)
					{
						// setmodel(ad_cam_track, ad_MODEL_BROKEN);
						QBUILTIN(qb::setmodel, G->ad_cam_track, G->ad_MODEL_BROKEN);
						// setsize(ad_cam_track, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
						QBUILTIN(qb::setsize, G->ad_cam_track, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
					}
					// if (ad_cam_focus.ad_waitmin3 <= 0.1 || self.enemy.origin == ad_cam_focus.origin) {
					t0 = QI(E(G->ad_cam_focus)->ad_waitmin3 <= 0.100000001f);
					if (!t0)
					{
						t1 = QI(qveq(E(E(G->self)->enemy)->origin, E(G->ad_cam_focus)->origin));
					}
					if (QF(t0) || QF(t1))
					{
						// setorigin(ad_cam_client, ad_cam_focus.origin);
						QBUILTIN(qb::setorigin, G->ad_cam_client, E(G->ad_cam_focus)->origin);
						// ad_cam_movement = ad_FALSE;
						G->ad_cam_movement = G->cVR_OffHand;
						// else {
						// setorigin(ad_cam_track, ad_cam_focus.origin);
					}
					else
					{
						QBUILTIN(qb::setorigin, G->ad_cam_track, E(G->ad_cam_focus)->origin);
						// ad_cam_track.angles = ad_cam_focus.angles;
						QSETV3(G->ad_cam_track, fld::angles, 531651, E(G->ad_cam_focus)->angles);
						// ad_cam_track.enemy = self.enemy;
						QSETI(G->ad_cam_track, fld::enemy, 531654, E(G->self)->enemy);
						// ad_cam_track.pos1 = ad_cam_track.enemy.origin - ad_cam_focus.origin;
						v0 = E(E(G->ad_cam_track)->enemy)->origin - E(G->ad_cam_focus)->origin;
						QSETV3(G->ad_cam_track, fld::pos1, 531660, v0);
						// ad_cam_track.velocity = ad_cam_track.pos1 * (1 / ad_cam_focus.ad_waitmin3);
						v0 = E(G->ad_cam_track)->pos1 * (1.0f / E(G->ad_cam_focus)->ad_waitmin3);
						QSETV3(G->ad_cam_track, fld::velocity, 531666, v0);
						// ad_cam_track.ad_attack_finished = time + ad_cam_focus.ad_waitmin3;
						QSETF(G->ad_cam_track, fld::ad_attack_finished, 531670, G->time + E(G->ad_cam_focus)->ad_waitmin3);
						// ad_cam_track.think = ad_camera_tracking_finish;
						QSETI(G->ad_cam_track, fld::think, 531672, G->ad_camera_tracking_finish);
						// ad_cam_track.nextthink = time + ad_cam_focus.ad_waitmin3;
						t1 = QCPP_ADDRESS(G->ad_cam_track, fld::nextthink, 531676);
						QCPP_STOREP(t1, QI(G->time + E(G->ad_cam_focus)->ad_waitmin3));
						// ad_cam_movement = ad_TRUE;
						G->ad_cam_movement = G->TRUE_;
						// ad_cam_bezier = ad_FALSE;
						G->ad_cam_bezier = G->cVR_OffHand;
						// if (ad_cam_fixangle != ad_CINECAM_FIXANGLE_DONE) {
					}
				}
			}
			if (G->ad_cam_fixangle != G->VR_ATT_DAGGER_)
			{
				// if (ad_cam_fixangle == ad_CINECAM_FIXANGLE_ACTIVE)
				if (G->ad_cam_fixangle == G->TRUE_)
				{
					// ad_cam_fixangle = ad_CINECAM_FIXANGLE_DONE;
					G->ad_cam_fixangle = G->VR_ATT_DAGGER_;
				}
				// if (ad_cam_focus.ad_angletarget != "") {
				if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_angletarget, QSTR(53425, ""))))
				{
					// ad_TargetMovedir(ad_cam_focus, ad_TRUE);
					qc::ad_TargetMovedir(G->ad_cam_focus, G->TRUE_);
					// if (self.ad_movetarget) {
					if (E(G->self)->ad_movetarget)
					{
						// ad_cam_focus.angles = vectoangles(self.movedir);
						QBUILTIN(qb::vectoangles, E(G->self)->movedir);
						QSETV3(G->ad_cam_focus, fld::angles, 531695, QV(OFS_RETURN));
						// if (!ad_cam_focus.ad_cam_debugarrow && !self.ad_nodebuginfo) {
						t0 = QI(!E(G->ad_cam_focus)->ad_cam_debugarrow);
						if (t0)
						{
							t1 = QI(!E(G->self)->ad_nodebuginfo);
						}
						if (QF(t0) && QF(t1))
						{
							// ad_spawn_arrow(ad_cam_focus.origin, ad_cam_focus.angles, 3);
							qc::ad_spawn_arrow(E(G->ad_cam_focus)->origin, E(G->ad_cam_focus)->angles, 3.0f);
							// ad_cam_focus.ad_cam_debugarrow = ad_TRUE;
							QSETF(G->ad_cam_focus, fld::ad_cam_debugarrow, 531708, G->TRUE_);
						}
						// ad_cam_focus.angles_x = -ad_cam_focus.angles_x;
						t1 = QCPP_ADDRESS(G->ad_cam_focus, fld::angles, 531712);
						QCPP_STOREP(t1, QI(0.0f - E(G->ad_cam_focus)->angles.x));
						// else ad_cam_focus.ad_focalpoint = 0;
					}
					else
					{
						QSETF(G->ad_cam_focus, fld::ad_focalpoint, 531715, 0.0f);
						// ad_cam_angle = ad_cam_focus.angles;
					}
				}
				G->ad_cam_angle = E(G->ad_cam_focus)->angles;
			}
			// if (ad_cam_sequence == ad_CINECAM_SEQ_FIRST) {
			if (G->ad_cam_sequence == G->TRUE_)
			{
				// ad_cam_sequence = ad_CINECAM_SEQ_ACTIVE; // Move forward in seq
				G->ad_cam_sequence = G->VR_ATT_DAGGER_;
				// cvar_set("viewsize", "120");  // Hide HUD
				QBUILTIN(qb::cvar_set, QSTR(68494, "viewsize"), QSTR(68496, "120"));
				// cvar_set("crosshair", "0");   // No crosshair
				QBUILTIN(qb::cvar_set, QSTR(68495, "crosshair"), QSTR(53525, "0"));
				// setmodel(ad_cam_client, ad_MODEL_EMPTY); // Empty model
				QBUILTIN(qb::setmodel, G->ad_cam_client, G->ad_MODEL_EMPTY);
				// ad_cam_client.frame = 0;    // reset frame
				QSETF(G->ad_cam_client, fld::frame, 531730, 0.0f);
				// ad_cam_client.weaponmodel = "";  // Remove weapon
				QSETI(G->ad_cam_client, fld::weaponmodel, 531732, QSTR(53425, ""));
				// ad_cam_client.weaponframe = 0;
				QSETF(G->ad_cam_client, fld::weaponframe, 531734, 0.0f);
				// if (ad_cam_fakeplay) {
				if (G->ad_cam_fakeplay != 0.0f)
				{
					// if (self.ad_attachment) {
					if (E(G->self)->ad_attachment)
					{
						// self.dest2 = self.ad_attachment.origin;
						v0 = E(E(G->self)->ad_attachment)->origin;
						QSETV3(G->self, fld::dest2, 531742, v0);
						// self.ad_dest3 = self.ad_attachment.angles;
						v0 = E(E(G->self)->ad_attachment)->angles;
						QSETV3(G->self, fld::ad_dest3, 531746, v0);
						// else {
						// self.dest2 = self.ad_pos4;
					}
					else
					{
						QSETV3(G->self, fld::dest2, 531750, E(G->self)->ad_pos4);
						// self.ad_dest3 = self.finalangle;
						QSETV3(G->self, fld::ad_dest3, 531753, E(G->self)->finalangle);
						// ad_cam_player.solid = ad_SOLID_NOT;
					}
					QSETF(G->ad_cam_player, fld::solid, 531755, 0.0f);
					// ad_cam_player.movetype = ad_MOVETYPE_NONE;
					QSETF(G->ad_cam_player, fld::movetype, 531757, 0.0f);
					// setorigin(ad_cam_player, self.dest2);
					QBUILTIN(qb::setorigin, G->ad_cam_player, E(G->self)->dest2);
					// setmodel(ad_cam_player, ad_MODEL_PLAYER);
					QBUILTIN(qb::setmodel, G->ad_cam_player, G->ad_MODEL_PLAYER);
					// setsize(ad_cam_player, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
					QBUILTIN(qb::setsize, G->ad_cam_player, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
					// ad_cam_player.angles = self.ad_dest3;
					QSETV3(G->ad_cam_player, fld::angles, 531770, E(G->self)->ad_dest3);
					// ad_cam_player.fixangle = ad_TRUE;
					QSETF(G->ad_cam_player, fld::fixangle, 531772, G->TRUE_);
					// ad_cam_player.state = ad_TRUE;
					QSETF(G->ad_cam_player, fld::state, 531774, G->TRUE_);
					// ad_cam_player.ad_walkframe = ad_cam_player.frame = 12;
					QSETF(G->ad_cam_player, fld::frame, 531776, 12.0f);
					QSETF(G->ad_cam_player, fld::ad_walkframe, 531778, 12.0f);
					// ad_cam_player.think = ad_cam_player.ad_th_altstand;
					QSETI(G->ad_cam_player, fld::think, 531781, E(G->ad_cam_player)->ad_th_altstand);
					// ad_cam_player.nextthink = time + 0.1;
					t1 = QCPP_ADDRESS(G->ad_cam_player, fld::nextthink, 531784);
					QCPP_STOREP(t1, QI(G->time + 0.100000001f));
				}
				// if (ad_cam_sequence != ad_CINECAM_SEQ_LAST && ad_cam_focus.ad_target2 != "")
			}
		}
		t0 = QI(G->ad_cam_sequence != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (t0)
		{
			t1 = QI(QCPP_SNE(E(G->ad_cam_focus)->ad_target2, QSTR(53425, "")));
		}
		if (QF(t0) && QF(t1))
		{
			// ad_trigger_strs(ad_cam_focus.ad_target2, ad_cam_client);
			qc::ad_trigger_strs(QI(QF(E(G->ad_cam_focus)->ad_target2)), G->ad_cam_client);
		}
		// ad_cam_active = ad_CINECAM_FADEIN;
		G->ad_cam_active = G->MOVETYPE_BOUNCE_;
	}
	// if (ad_cam_active == ad_CINECAM_FADEIN) {
	if (G->ad_cam_active == G->MOVETYPE_BOUNCE_)
	{
		// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_FADEIN) {
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.lip = ad_CINECAM_MAXSHIFT / (ad_cam_focus.ad_waitmin2 / ad_CINECAM_CONTIME);
			QSETF(G->self, fld::lip, 531805, G->ad_SVR_RUNEFLAG / (E(G->ad_cam_focus)->ad_waitmin2 / G->VR_MELEE_FREE_GRIP_));
			// ad_cam_colour = ad_cam_focus.pos2; // Fade In background
			G->ad_cam_colour = E(G->ad_cam_focus)->pos2;
			// self.count = ad_CINECAM_MAXSHIFT; // Initial density
			QSETF(G->self, fld::count, 531808, G->ad_SVR_RUNEFLAG);
			// self.cnt = ad_CINECAM_FADEDOWN; // Fade direction
			QSETF(G->self, fld::cnt, 531810, G->VR_ATT_DAGGER_);
			// if (ad_cam_sequence == ad_CINECAM_SEQ_LAST) self.state = ad_CINECAM_EXIT;
			if (G->ad_cam_sequence == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				QSETF(G->self, fld::state, 531814, G->VR_MELEE_JUMP_);
				// else self.state = ad_CINECAM_MESSAGE; // Next function
			}
			else
			{
				QSETF(G->self, fld::state, 531817, G->VR_GRAB_GRENADE_POUCH_);
				// ad_cam_active = ad_CINECAM_FADE;  // Start fade process
			}
			G->ad_cam_active = G->IID_ROCKETS_;
			// else {
			// ad_camera_controller_cshift(ad_cam_client, ad_cam_focus.pos2, ad_CINECAM_MINSHIFT);
		}
		else
		{
			qc::ad_camera_controller_cshift(G->ad_cam_client, E(G->ad_cam_focus)->pos2, G->cVR_OffHand);
			// if (ad_cam_sequence == ad_CINECAM_SEQ_LAST) ad_cam_active = ad_CINECAM_EXIT;
			if (G->ad_cam_sequence == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				G->ad_cam_active = G->VR_MELEE_JUMP_;
				// else ad_cam_active = ad_CINECAM_MESSAGE;
			}
			else
			{
				G->ad_cam_active = G->VR_GRAB_GRENADE_POUCH_;
				// if (ad_cam_active == ad_CINECAM_EXIT) {
			}
		}
	}
	if (G->ad_cam_active == G->VR_MELEE_JUMP_)
	{
		// ad_cam_client.takedamage = ad_DAMAGE_AIM;
		QSETF(G->ad_cam_client, fld::takedamage, 531832, G->VR_ATT_DAGGER_);
		// ad_camera_reset_buttons(ad_cam_client);
		qc::ad_camera_reset_buttons(G->ad_cam_client);
		// ad_cam_client.ad_attack_finished = time + 0.1;
		QSETF(G->ad_cam_client, fld::ad_attack_finished, 531837, G->time + 0.100000001f);
		// ad_cam_client.ad_air_finished = time + ad_WATER_AIR;
		QSETF(G->ad_cam_client, fld::ad_air_finished, 531840, G->time + G->IID_EMPATHY_SHIELDS_);
		// ad_cam_client.flags = ad_cam_client.flags - (ad_cam_client.flags & ad_FL_ONGROUND);
		t0 = QI(E(G->ad_cam_client)->flags - (float)((int)E(G->ad_cam_client)->flags & (int)G->FL_ONGROUND_));
		QSETF(G->ad_cam_client, fld::flags, 531846, QF(t0));
		// ad_cinematic_running = ad_FALSE;
		G->ad_cinematic_running = G->cVR_OffHand;
		// ad_cam_active = ad_CINECAM_OFF;
		G->ad_cam_active = G->cVR_OffHand;
		// if (self.ad_deathtarget != "")
		if (QI(QCPP_SNE(E(G->self)->ad_deathtarget, QSTR(53425, ""))))
		{
			// ad_trigger_strs(self.ad_deathtarget, ad_cam_client);
			qc::ad_trigger_strs(QI(QF(E(G->self)->ad_deathtarget)), G->ad_cam_client);
		}
		// ad_cam_client.think = ad_player_stand1;
		QSETI(G->ad_cam_client, fld::think, 531856, G->ad_player_stand1);
		// ad_cam_client.nextthink = time + 0.1;
		QSETF(G->ad_cam_client, fld::nextthink, 531859, G->time + 0.100000001f);
	}
	// if (ad_cam_active == ad_CINECAM_FADE) {
	if (G->ad_cam_active == G->IID_ROCKETS_)
	{
		// ad_camera_check_skip(ad_cam_client);
		qc::ad_camera_check_skip(G->ad_cam_client);
		// if (ad_cam_exit == ad_CINECAM_SKIP_DONE) {
		if (G->ad_cam_exit == G->VR_ATT_DAGGER_)
		{
			// if (self.cnt == ad_CINECAM_FADEUP) self.count = ad_CINECAM_MAXSHIFT;
			if (E(G->self)->cnt == G->TRUE_)
			{
				QSETF(G->self, fld::count, 531870, G->ad_SVR_RUNEFLAG);
				// else self.count = ad_CINECAM_MINSHIFT;
			}
			else
			{
				QSETF(G->self, fld::count, 531873, 0.0f);
				// if (self.cnt == ad_CINECAM_FADEUP) self.count = self.count + self.lip;
			}
		}
		if (E(G->self)->cnt == G->TRUE_)
		{
			t0 = QI(E(G->self)->count + E(G->self)->lip);
			QSETF(G->self, fld::count, 531881, QF(t0));
			// else self.count = self.count - self.lip;
		}
		else
		{
			t0 = QI(E(G->self)->count - E(G->self)->lip);
			QSETF(G->self, fld::count, 531887, QF(t0));
			// if (self.count >= ad_CINECAM_MAXSHIFT) {
		}
		if (E(G->self)->count >= G->ad_SVR_RUNEFLAG)
		{
			// self.count = ad_CINECAM_MAXSHIFT;
			QSETF(G->self, fld::count, 531892, G->ad_SVR_RUNEFLAG);
			// ad_cam_active = self.state;
			G->ad_cam_active = E(G->self)->state;
			// else if (self.count <= ad_CINECAM_MINSHIFT) {
		}
		else if (E(G->self)->count <= G->cVR_OffHand)
		{
			// self.count = ad_CINECAM_MINSHIFT;
			QSETF(G->self, fld::count, 531899, 0.0f);
			// ad_cam_active = self.state;
			G->ad_cam_active = E(G->self)->state;
		}
		// ad_camera_controller_cshift(ad_cam_client, ad_cam_colour, self.count);
		qc::ad_camera_controller_cshift(G->ad_cam_client, G->ad_cam_colour, E(G->self)->count);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:774
void ad_camera_player_animate ()
{
	QCPP_ENTERF(11246, 2);
	// if (!self.state) return;
	if (!QI(E(G->self)->state))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	QSETF(G->self, fld::ad_walkframe, 531912, E(G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 16) self.ad_walkframe = 12;
	if (E(G->self)->ad_walkframe > 16.0f)
	{
		QSETF(G->self, fld::ad_walkframe, 531917, 12.0f);
	}
	// self.frame = self.ad_walkframe;
	QSETF(G->self, fld::frame, 531920, E(G->self)->ad_walkframe);
	// self.think = ad_camera_player_animate;
	QSETI(G->self, fld::think, 531922, G->ad_camera_player_animate);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 531925, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:788
void ad_camera_controller_setup ()
{
	QCPP_ENTERF(11247, 1);
	// if (!ad_cam_control) {
	if (!G->ad_cam_control)
	{
		// ad_cam_active = ad_CINECAM_OFF;
		G->ad_cam_active = G->cVR_OffHand;
		// ad_cam_control = spawn();     // Create an entity
		G->ad_cam_control = QBUILTINI(qb::spawn);
		// ad_cam_control.owner = self;    // Link back to client
		QSETI(G->ad_cam_control, fld::owner, 531932, G->self);
		// ad_cam_control.ad_classtype = ad_CT_CONTROL;
		QSETF(G->ad_cam_control, fld::ad_classtype, 531934, G->MIN_CHARMER_DISTANCE_);
		// ad_cam_control.solid = ad_SOLID_NOT;   // No world interaction
		QSETF(G->ad_cam_control, fld::solid, 531936, 0.0f);
		// ad_cam_control.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		QSETF(G->ad_cam_control, fld::movetype, 531938, 0.0f);
		// setorigin(ad_cam_control, '0 0 0');
		QBUILTIN(qb::setorigin, G->ad_cam_control, glm::vec3(0.0f, 0.0f, 0.0f));
		// setmodel(ad_cam_control, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, G->ad_cam_control, G->ad_MODEL_EMPTY);
		// setsize(ad_cam_control, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_control, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_player = spawn();
		G->ad_cam_player = QBUILTINI(qb::spawn);
		// ad_cam_player.state = ad_FALSE;
		QSETF(G->ad_cam_player, fld::state, 531952, 0.0f);
		// ad_cam_player.solid = ad_SOLID_NOT;
		QSETF(G->ad_cam_player, fld::solid, 531954, 0.0f);
		// ad_cam_player.movetype = ad_MOVETYPE_NONE;
		QSETF(G->ad_cam_player, fld::movetype, 531956, 0.0f);
		// setorigin(ad_cam_player, ad_cam_control.origin);
		QBUILTIN(qb::setorigin, G->ad_cam_player, E(G->ad_cam_control)->origin);
		// setmodel(ad_cam_player, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, G->ad_cam_player, G->ad_MODEL_EMPTY);
		// setsize(ad_cam_player, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_player, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_player.angles = '0 0 0';
		QSETV3(G->ad_cam_player, fld::angles, 531968, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_player.view_ofs = '0 0 0';
		QSETV3(G->ad_cam_player, fld::view_ofs, 531970, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_player.ad_th_altstand = ad_camera_player_animate;
		QSETI(G->ad_cam_player, fld::ad_th_altstand, 531972, G->ad_camera_player_animate);
		// ad_cam_track = spawn();
		G->ad_cam_track = QBUILTINI(qb::spawn);
		// ad_cam_track.owner = ad_cam_control;
		QSETI(G->ad_cam_track, fld::owner, 531976, G->ad_cam_control);
		// ad_cam_track.ad_classtype = ad_CT_CONTROL;
		QSETF(G->ad_cam_track, fld::ad_classtype, 531978, G->MIN_CHARMER_DISTANCE_);
		// ad_cam_track.solid = ad_SOLID_NOT;
		QSETF(G->ad_cam_track, fld::solid, 531980, 0.0f);
		// ad_cam_track.movetype = ad_MOVETYPE_FLY;
		QSETF(G->ad_cam_track, fld::movetype, 531982, G->AID_LAVA_NAILS_);
		// setorigin(ad_cam_track, '0 0 0');
		QBUILTIN(qb::setorigin, G->ad_cam_track, glm::vec3(0.0f, 0.0f, 0.0f));
		// setmodel(ad_cam_track, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, G->ad_cam_track, G->ad_MODEL_EMPTY);
		// setsize(ad_cam_track, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_track, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_track.velocity = '0 0 0';
		QSETV3(G->ad_cam_track, fld::velocity, 531994, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_control.think = ad_camera_controller_think;
		QSETI(G->ad_cam_control, fld::think, 531996, G->ad_camera_controller_think);
		// ad_cam_control.nextthink = time + ad_CINECAM_CONTIME;
		QSETF(G->ad_cam_control, fld::nextthink, 531999, G->time + G->VR_MELEE_FREE_GRIP_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:890
void ad_misc_camera_use ()
{
	QCPP_ENTERF(11248, 2);
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 532008, G->world);
	// if (other.flags & ad_FL_CLIENT) self.enemy = other;
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 532014, G->other);
		// else if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	}
	else if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 532021, G->ad_activator);
	}
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.health < 1) return;
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// ad_centerprint(self.enemy, self.ad_message2);
		qc::ad_centerprint(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->ad_message2)));
		// sound (self.enemy, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
		qc::sound(QI(QF(E(G->self)->enemy)), G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_cam_focus = self;
	G->ad_cam_focus = G->self;
	// ad_cam_client = self.enemy;
	G->ad_cam_client = E(G->self)->enemy;
	// ad_cam_active = ad_CINECAM_SETUP;
	G->ad_cam_active = G->TRUE_;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:923
float ad_misc_camera_colrange (float ad_cc_value)
{
	QCPP_ENTERF(11249, 2);
	// if (ad_cc_value < 0) return 0;
	if (ad_cc_value < 0.0f)
	{
		return QRET(0.0f);
	}
	// else if (ad_cc_value > ad_CINECAM_MAXSHIFT) return ad_CINECAM_MAXSHIFT;
	if (ad_cc_value > G->ad_SVR_RUNEFLAG)
	{
		return QRET(G->ad_SVR_RUNEFLAG);
	}
	// else return ad_cc_value;
	return QRET(ad_cc_value);
}

// ad/ad_misc_camera.qc:932
void ad_misc_camera_colcheck (glm::vec3 ad_cc_check)
{
	QCPP_ENTERF(11250, 2);
	// ad_cc_check_x = ad_misc_camera_colrange(ad_cc_check_x);
	ad_cc_check.x = qc::ad_misc_camera_colrange(ad_cc_check.x);
	// ad_cc_check_y = ad_misc_camera_colrange(ad_cc_check_y);
	ad_cc_check.y = qc::ad_misc_camera_colrange(ad_cc_check.y);
	// ad_cc_check_z = ad_misc_camera_colrange(ad_cc_check_z);
	ad_cc_check.z = qc::ad_misc_camera_colrange(ad_cc_check.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:941
void ad_misc_camera ()
{
	QCPP_ENTERF(11251, 2);
	float t0;
	int t1;
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MISCCAM;
	QSETF(G->self, fld::ad_classtype, 532069, G->ad_CT_MISCCAM);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 532071, G->TRUE_);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 532077, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 532079, 0.0f);
	// setmodel(self, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_EMPTY);
	// self.owner = self;
	QSETI(G->self, fld::owner, 532084, G->self);
	// if (self.sounds < 1) self.sounds = 2; // DEF=talktalk
	if (E(G->self)->sounds < 1.0f)
	{
		QSETF(G->self, fld::sounds, 532089, 2.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.waitmin < 0.1) self.waitmin = 1;
	if (E(G->self)->waitmin < 0.100000001f)
	{
		QSETF(G->self, fld::waitmin, 532095, 1.0f);
	}
	// if (self.ad_waitmin2 < 0.1) self.ad_waitmin2 = 1;
	if (E(G->self)->ad_waitmin2 < 0.100000001f)
	{
		QSETF(G->self, fld::ad_waitmin2, 532100, 1.0f);
	}
	// ad_misc_camera_colcheck(self.pos1);
	qc::ad_misc_camera_colcheck(E(G->self)->pos1);
	// ad_misc_camera_colcheck(self.pos2);
	qc::ad_misc_camera_colcheck(E(G->self)->pos2);
	// if (self.ad_waitmin3 < 0.1) self.ad_waitmin3 = 2;
	if (E(G->self)->ad_waitmin3 < 0.100000001f)
	{
		QSETF(G->self, fld::ad_waitmin3, 532109, 2.0f);
	}
	// if (self.ad_message2 == "") self.ad_message2 = "Cinematics don't work in COOP!\n";
	if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::ad_message2, 532114, QSTR(68497, "Cinematics don't work in COOP!\n"));
	}
	// if (self.ad_controltarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_controltarget, QSTR(53425, ""))))
	{
		// if (self.ad_angletarget == "") {
		if (QCPP_SEQ(E(G->self)->ad_angletarget, QSTR(53425, "")))
		{
			// self.ad_angletarget = self.target;
			QSETI(G->self, fld::ad_angletarget, 532123, E(G->self)->target);
			// self.ad_focalpoint = ad_TRUE;
			QSETF(G->self, fld::ad_focalpoint, 532125, G->TRUE_);
		}
		// if (self.ad_angletarget == "" && self.ad_focalpoint) {
	}
	t1 = QI(E(G->self)->ad_focalpoint);
	if (QCPP_SEQ(E(G->self)->ad_angletarget, QSTR(53425, "")) && QF(t1))
	{
		// dprint("\b[MISC_CAM]\b No focalpoint entity defined!\n");
		QBUILTIN(qb::dprint, QSTR(68498, ".......... No focalpoint entity defined!\n"));
		// self.ad_focalpoint = 0;
		QSETF(G->self, fld::ad_focalpoint, 532134, 0.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 532139, G->ad_entity_state_use);
	}
	// self.use = ad_misc_camera_use;
	QSETI(G->self, fld::use, 532141, G->ad_misc_camera_use);
	// ad_camera_controller_setup();
	qc::ad_camera_controller_setup();
	// if (self.ad_controltarget != "" && !self.ad_nodebuginfo) {
	t0 = QCPP_SNE(E(G->self)->ad_controltarget, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = QI(!E(G->self)->ad_nodebuginfo);
	}
	if (t0 && QF(t1))
	{
		// self.think = ad_misc_camera_bezier_debug;
		QSETI(G->self, fld::think, 532151, G->ad_misc_camera_bezier_debug);
		// self.nextthink = time + 0.2;
		QSETF(G->self, fld::nextthink, 532154, G->time + 0.200000003f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:1014
void ad_misc_camera_str (float ad_filehandle, int ad_entkey, int ad_entval)
{
	QCPP_ENTERF(11252, 2);
	int ad_expstr;
	// if (ad_entval == "") return;
	if (QCPP_SEQ(ad_entval, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// ad_expstr = ad_strcat("\"", ad_entkey, "\" \"", ad_entval, "\"\n");
	ad_expstr = QBUILTINI(qb::ad_strcat, QSTR(68499, "\""), ad_entkey, QSTR(68500, "\" \""), ad_entval, QSTR(68501, "\"\n"));
	// ad_fputs(ad_filehandle, ad_expstr);
	QBUILTIN(qb::ad_fputs, ad_filehandle, ad_expstr);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:1023
void ad_misc_camera_float (float ad_filehandle, int ad_entkey, float ad_entval)
{
	QCPP_ENTERF(11253, 2);
	// if (ad_entval == 0) return;
	if (ad_entval == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_misc_camera_str(ad_filehandle, ad_entkey, ftos(ad_entval));
	QBUILTIN(qb::ftos, ad_entval);
	qc::ad_misc_camera_str(ad_filehandle, ad_entkey, QI(F(OFS_RETURN)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:1030
void ad_misc_camera_vec (float ad_filehandle, int ad_entkey, glm::vec3 ad_entval)
{
	QCPP_ENTERF(11254, 2);
	float t0, t1;
	int ad_expstr;
	// if (ad_CheckZeroVector(ad_entval) == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_CheckZeroVector(ad_entval);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_expstr = ad_strcat(ftos(ad_entval_x), " ", ftos(ad_entval_y), " ", ftos(ad_entval_z));
	QBUILTIN(qb::ftos, ad_entval.x);
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::ftos, ad_entval.y);
	t1 = F(OFS_RETURN);
	QBUILTIN(qb::ftos, ad_entval.z);
	ad_expstr = QBUILTINI(qb::ad_strcat, t0, QSTR(53739, " "), t1, QSTR(53739, " "), F(OFS_RETURN));
	// ad_misc_camera_str(ad_filehandle, ad_entkey, ad_expstr);
	qc::ad_misc_camera_str(ad_filehandle, ad_entkey, ad_expstr);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_misc_camera.qc:1039
void ad_misc_camera_filewrite ()
{
	QCPP_ENTERF(11255, 1);
	float ad_camfilelen, ad_charpos, ad_camfh;
	int ad_camfile, ad_cament;
	// if (!ad_ext_active) return;  // Check for advanced engines
	if (!QI(G->ad_ext_active))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_ext_frikfile) return;  // Check for Frik file system
	if (!QI(G->ad_ext_frikfile))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_ext_ftestrings) return; // Check for advanced string functions
	if (!QI(G->ad_ext_ftestrings))
	{
		QCPP_LEAVE(); return;
	}
	// if (world.model == "") return; // Check for map name
	if (QCPP_SEQ(E(G->world)->model, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// ad_camfile = world.model;
	ad_camfile = E(G->world)->model;
	// ad_camfilelen = strlen(ad_camfile);
	ad_camfilelen = QBUILTINF(qb::strlen, ad_camfile);
	// ad_charpos = strstrofs(ad_camfile, "/", 0);
	ad_charpos = QBUILTINF(qb::strstrofs, ad_camfile, QSTR(67454, "/"), 0.0f);
	// if (ad_charpos > 0) ad_camfile = substring(ad_camfile, ad_charpos+1, ad_camfilelen);
	if (ad_charpos > 0.0f)
	{
		ad_camfile = QBUILTINI(qb::substring, ad_camfile, ad_charpos + 1.0f, ad_camfilelen);
	}
	// ad_camfilelen = strlen(ad_camfile);
	ad_camfilelen = QBUILTINF(qb::strlen, ad_camfile);
	// ad_charpos = strstrofs(ad_camfile, ".", 0);
	ad_charpos = QBUILTINF(qb::strstrofs, ad_camfile, QSTR(58847, "."), 0.0f);
	// if (ad_charpos > 0) ad_camfile = substring(ad_camfile, 0, ad_charpos);
	if (ad_charpos > 0.0f)
	{
		ad_camfile = QBUILTINI(qb::substring, ad_camfile, 0.0f, ad_charpos);
	}
	// ad_camfile = ad_strcat(ad_camfile, "_cam.txt");
	ad_camfile = QBUILTINI(qb::ad_strcat, ad_camfile, QSTR(68502, "_cam.txt"));
	// ad_camfh = ad_fopen(ad_camfile, ad_FILE_WRITE);
	ad_camfh = QBUILTINF(qb::ad_fopen, ad_camfile, G->VR_ATT_DAGGER_);
	// ad_cament = find(world, classname, "misc_camera");
	ad_cament = QBUILTINI(qb::find, G->world, fld::classname, QSTR(68503, "misc_camera"));
	// while(ad_cament) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_cament) break;
		// ad_fputs(ad_camfh, "{\n");
		QBUILTIN(qb::ad_fputs, ad_camfh, QSTR(68504, "{\n"));
		// ad_misc_camera_str(ad_camfh, "classname", ad_cament.classname);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68505, "classname"), QI(QF(E(ad_cament)->classname)));
		// ad_misc_camera_vec(ad_camfh, "origin", ad_cament.origin);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68506, "origin"), E(ad_cament)->origin);
		// ad_misc_camera_float(ad_camfh, "spawnflags", ad_cament.spawnflags);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68507, "spawnflags"), E(ad_cament)->spawnflags);
		// ad_misc_camera_str(ad_camfh, "targetname", ad_cament.targetname);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68508, "targetname"), QI(QF(E(ad_cament)->targetname)));
		// ad_misc_camera_str(ad_camfh, "target", ad_cament.target);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68509, "target"), QI(QF(E(ad_cament)->target)));
		// ad_misc_camera_str(ad_camfh, "angletarget", ad_cament.ad_angletarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68510, "angletarget"), QI(QF(E(ad_cament)->ad_angletarget)));
		// ad_misc_camera_vec(ad_camfh, "angles", ad_cament.angles);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68511, "angles"), E(ad_cament)->angles);
		// ad_misc_camera_float(ad_camfh, "focalpoint", ad_cament.ad_focalpoint);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68512, "focalpoint"), E(ad_cament)->ad_focalpoint);
		// ad_misc_camera_float(ad_camfh, "angleblend", ad_cament.ad_angleblend);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68513, "angleblend"), E(ad_cament)->ad_angleblend);
		// ad_misc_camera_str(ad_camfh, "target2", ad_cament.ad_target2);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68514, "target2"), QI(QF(E(ad_cament)->ad_target2)));
		// ad_misc_camera_str(ad_camfh, "deathtarget", ad_cament.ad_deathtarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68515, "deathtarget"), QI(QF(E(ad_cament)->ad_deathtarget)));
		// ad_misc_camera_str(ad_camfh, "modeltarget", ad_cament.ad_modeltarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68516, "modeltarget"), QI(QF(E(ad_cament)->ad_modeltarget)));
		// ad_misc_camera_str(ad_camfh, "returntarget", ad_cament.ad_returntarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68517, "returntarget"), QI(QF(E(ad_cament)->ad_returntarget)));
		// ad_misc_camera_vec(ad_camfh, "pos1", ad_cament.pos1);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68518, "pos1"), E(ad_cament)->pos1);
		// ad_misc_camera_vec(ad_camfh, "pos2", ad_cament.pos2);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68519, "pos2"), E(ad_cament)->pos2);
		// ad_misc_camera_float(ad_camfh, "waitmin", ad_cament.waitmin);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68520, "waitmin"), E(ad_cament)->waitmin);
		// ad_misc_camera_float(ad_camfh, "waitmin2", ad_cament.ad_waitmin2);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68521, "waitmin2"), E(ad_cament)->ad_waitmin2);
		// ad_misc_camera_float(ad_camfh, "waitmin3", ad_cament.ad_waitmin3);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68522, "waitmin3"), E(ad_cament)->ad_waitmin3);
		// ad_misc_camera_str(ad_camfh, "sighttarget", ad_cament.ad_sighttarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68523, "sighttarget"), QI(QF(E(ad_cament)->ad_sighttarget)));
		// ad_misc_camera_str(ad_camfh, "controltarget", ad_cament.ad_controltarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68524, "controltarget"), QI(QF(E(ad_cament)->ad_controltarget)));
		// ad_misc_camera_float(ad_camfh, "wait", ad_cament.wait);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68525, "wait"), E(ad_cament)->wait);
		// ad_misc_camera_str(ad_camfh, "message", ad_cament.message);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68526, "message"), QI(QF(E(ad_cament)->message)));
		// ad_misc_camera_str(ad_camfh, "message2", ad_cament.ad_message2);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68527, "message2"), QI(QF(E(ad_cament)->ad_message2)));
		// ad_misc_camera_float(ad_camfh, "sounds", ad_cament.sounds);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68528, "sounds"), E(ad_cament)->sounds);
		// ad_misc_camera_str(ad_camfh, "noise", ad_cament.noise);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68529, "noise"), QI(QF(E(ad_cament)->noise)));
		// ad_misc_camera_float(ad_camfh, "nodebuginfo", ad_cament.ad_nodebuginfo);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68530, "nodebuginfo"), E(ad_cament)->ad_nodebuginfo);
		// ad_misc_camera_float(ad_camfh, "classtype", ad_cament.ad_classtype);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68531, "classtype"), E(ad_cament)->ad_classtype);
		// ad_misc_camera_float(ad_camfh, "estate", ad_cament.ad_estate);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68532, "estate"), E(ad_cament)->ad_estate);
		// ad_misc_camera_str(ad_camfh, "model", ad_cament.model);
		qc::ad_misc_camera_str(ad_camfh, QSTR(57634, "model"), QI(QF(E(ad_cament)->model)));
		// ad_misc_camera_vec(ad_camfh, "absmin", ad_cament.absmin);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68533, "absmin"), E(ad_cament)->absmin);
		// ad_misc_camera_vec(ad_camfh, "absmax", ad_cament.absmax);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68534, "absmax"), E(ad_cament)->absmax);
		// ad_misc_camera_vec(ad_camfh, "mins", ad_cament.mins);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68535, "mins"), E(ad_cament)->mins);
		// ad_misc_camera_vec(ad_camfh, "maxs", ad_cament.maxs);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68536, "maxs"), E(ad_cament)->maxs);
		// ad_misc_camera_vec(ad_camfh, "size", ad_cament.size);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(54730, "size"), E(ad_cament)->size);
		// ad_misc_camera_str(ad_camfh, "noise", ad_cament.noise);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68529, "noise"), QI(QF(E(ad_cament)->noise)));
		// ad_misc_camera_float(ad_camfh, "volume", ad_cament.volume);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68537, "volume"), E(ad_cament)->volume);
		// ad_fputs(ad_camfh, "}\n");
		QBUILTIN(qb::ad_fputs, ad_camfh, QSTR(68538, "}\n"));
		// ad_cament = find(ad_cament, classname, "misc_camera");
		ad_cament = QBUILTINI(qb::find, ad_cament, fld::classname, QSTR(68503, "misc_camera"));
	}
	// }
	// ad_fclose(ad_camfh);
	QBUILTIN(qb::ad_fclose, ad_camfh);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_camera_controller_cshift ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_controller_cshift (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_camera_tracking_finish ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_tracking_finish ();
	QCPP_DONEG();
}
void ad_camera_reset_buttons ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_reset_buttons (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_camera_check_buttons ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_camera_check_buttons (I(OFS_PARM0));
}
void ad_camera_check_skip ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_check_skip (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_camera_check_anglezero ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_camera_check_anglezero (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_bezier_axis ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_bezier_axis (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void ad_bezier_curve ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_bezier_curve (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QSETV(OFS_RETURN, r);
}
void ad_misc_camera_bezier_debug ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_bezier_debug ();
	QCPP_DONEG();
}
void ad_camera_controller_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_controller_think ();
	QCPP_DONEG();
}
void ad_camera_player_animate ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_player_animate ();
	QCPP_DONEG();
}
void ad_camera_controller_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_camera_controller_setup ();
	QCPP_DONEG();
}
void ad_misc_camera_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_use ();
	QCPP_DONEG();
}
void ad_misc_camera_colrange ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_misc_camera_colrange (F(OFS_PARM0));
}
void ad_misc_camera_colcheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_colcheck (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_misc_camera ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera ();
	QCPP_DONEG();
}
void ad_misc_camera_str ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_str (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void ad_misc_camera_float ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_float (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_misc_camera_vec ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_vec (F(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void ad_misc_camera_filewrite ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_camera_filewrite ();
	QCPP_DONEG();
}
} // namespace qct
