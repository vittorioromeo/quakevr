// ad_misc_camera.cpp -- the game code of QuakeC's ad/ad_misc_camera.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_misc_camera.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_finished = 3034;
constexpr int targetname = 91;
constexpr int nextthink = 46;
constexpr int angles = 19;
constexpr int weaponframe = 52;
constexpr int ad_movetarget3 = 3314;
constexpr int lip = 528;
constexpr int angles_z = 21;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_camera_controller_cshift = 11236;
constexpr int ad_camera_tracking_finish = 11237;
constexpr int ad_camera_reset_buttons = 11238;
constexpr int ad_camera_check_buttons = 11239;
constexpr int ad_camera_check_skip = 11240;
constexpr int ad_camera_check_anglezero = 11241;
constexpr int ad_bezier_axis = 11242;
constexpr int ad_bezier_curve = 11243;
constexpr int ad_misc_camera_bezier_debug = 11244;
constexpr int ad_camera_controller_think = 11245;
constexpr int ad_camera_player_animate = 11246;
constexpr int ad_camera_controller_setup = 11247;
constexpr int ad_misc_camera_use = 11248;
constexpr int ad_misc_camera_colrange = 11249;
constexpr int ad_misc_camera_colcheck = 11250;
constexpr int ad_misc_camera = 11251;
constexpr int ad_misc_camera_str = 11252;
constexpr int ad_misc_camera_float = 11253;
constexpr int ad_misc_camera_vec = 11254;
constexpr int ad_misc_camera_filewrite = 11255;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_misc_camera.qc:65
void ad_camera_controller_cshift (int ad_targ, glm::vec3 ad_cs_col, float ad_cs_den)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_controller_cshift, 5);
	bool t0;
	// if (VR_AD_Tint(ad_targ, ad_cs_col, ad_cs_den, 1)) return;
	t0 = qc::VR_AD_Tint(ad_targ, ad_cs_col, ad_cs_den, 1.0f) != 0.0f;
	if (t0)
	{
		return;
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
}

// ad/ad_misc_camera.qc:76
void ad_camera_tracking_finish ()
{
	const FnFrame frame (fnum::ad_camera_tracking_finish, 5);
	const Ent self = game::self ();
	// self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_misc_camera.qc:83
void ad_camera_reset_buttons (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_reset_buttons, 4);
	// if (ad_targ.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// ad_targ.button0 = ad_targ.button1 = ad_targ.button2 = 0;
		Ent (ad_targ).set (&qfields::button2, 0.0f);
		Ent (ad_targ).set (&qfields::button1, 0.0f);
		Ent (ad_targ).set (&qfields::button0, 0.0f);
	}
	// };
}

// ad/ad_misc_camera.qc:91
float ad_camera_check_buttons (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_check_buttons, 4);
	float t0;
	// if (ad_targ.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_targ.button0 || ad_targ.button1 || ad_targ.button2) return ad_TRUE;
		t0 = E(ad_targ)->button0;
		t0 = t0 || E(ad_targ)->button1;
		if (t0 || E(ad_targ)->button2)
		{
			return G->TRUE_;
		}
		// return ad_FALSE;
	}
	return 0.0f;
}

// ad/ad_misc_camera.qc:102
void ad_camera_check_skip (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_check_skip, 2);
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
}

// ad/ad_misc_camera.qc:117
float ad_camera_check_anglezero (float ad_cam_angle1, float ad_cam_angle2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_check_anglezero, 3);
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
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_misc_camera.qc:140
float ad_bezier_axis (float ad_baxis_start, float ad_baxis_control, float ad_baxis_end, float ad_baxis_time)
{
	const FnFrame frame (fnum::ad_bezier_axis, 13);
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
	return ad_baxis_return;
}

// ad/ad_misc_camera.qc:154
glm::vec3 ad_bezier_curve (glm::vec3 ad_bez_start, glm::vec3 ad_bez_control, glm::vec3 ad_bez_end, float ad_bez_timemax, float ad_bez_timeleft)
{
	const FnFrame frame (fnum::ad_bezier_curve, 3);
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
	return ad_bez_result;
}

// ad/ad_misc_camera.qc:177
void ad_misc_camera_bezier_debug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_bezier_debug, 3);
	const Ent self = game::self ();
	// if (self.ad_nodebuginfo == ad_TRUE) return;
	if (self->ad_nodebuginfo == G->TRUE_)
	{
		return;
	}
	// self.ad_attachment2 = find(world, targetname, self.ad_controltarget);
	QBUILTIN(qb::find, G->world, fld::targetname, self->ad_controltarget.bits ());
	self.set (&qfields::ad_attachment2, Ent (I(OFS_RETURN)));
	// self.ad_attachment3 = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
	self.set (&qfields::ad_attachment3, Ent (I(OFS_RETURN)));
	// ad_spawn_marker(self.origin, ad_SPNMARK_RED);
	qc::ad_spawn_marker(self->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_spawn_marker(self.ad_attachment2.origin, ad_SPNMARK_GREEN);
	qc::ad_spawn_marker(E(self->ad_attachment2)->origin, G->VR_ATT_DAGGER_);
	// ad_spawn_marker(self.ad_attachment3.origin, ad_SPNMARK_RED);
	qc::ad_spawn_marker(E(self->ad_attachment3)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cnt = 0.1;
	self.set (&qfields::cnt, 0.100000001f);
	// while (self.cnt < 1) {
	for (;;)
	{
		frame.loop (3);
		if (!(self->cnt < 1.0f)) break;
		// self.finalangle = ad_bezier_curve(self.origin, self.ad_attachment2.origin, self.ad_attachment3.origin, 1, self.cnt);
		QSETV(OFS_RETURN, qc::ad_bezier_curve(self->origin, E(self->ad_attachment2)->origin, E(self->ad_attachment3)->origin, 1.0f, self->cnt));
		self.set (&qfields::finalangle, QV(OFS_RETURN));
		// ad_spawn_marker(self.finalangle, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->finalangle, G->cVR_OffHand);
		// self.cnt = self.cnt + 0.1;
		self.set (&qfields::cnt, self->cnt + 0.100000001f);
	}
	// }
	// };
}

// ad/ad_misc_camera.qc:206
void ad_camera_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_controller_think, 7);
	const Ent self = game::self ();
	int t0, t1;
	glm::vec3 v0;
	// self.think = ad_camera_controller_think;
	self.set (&qfields::think, G->ad_camera_controller_think);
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
		self.set (&qfields::ad_attachment2, G->world);
		self.set (&qfields::ad_attachment, G->world);
		// if (ad_cam_focus.spawnflags & ad_CINECAM_FUNC_PLAYER) {
		if ((float)((int)E(G->ad_cam_focus)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_cam_fakeplay = ad_TRUE;
			G->ad_cam_fakeplay = G->TRUE_;
			// if (ad_cam_focus.ad_modeltarget != "") {
			if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_modeltarget, QSTR(53425, ""))))
			{
				// self.ad_attachment = find(world, targetname, ad_cam_focus.ad_modeltarget);
				QBUILTIN(qb::find, G->world, fld::targetname, E(G->ad_cam_focus)->ad_modeltarget.bits ());
				self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
				// if (self.ad_attachment) {
				if (self->ad_attachment)
				{
					// if (ad_developer > 0 && !self.ad_nodebuginfo)
					t0 = QI(G->ad_developer > 0.0f);
					if (t0)
					{
						t1 = QI(!self->ad_nodebuginfo);
					}
					if (QF(t0) && QF(t1))
					{
						// ad_spawn_marker(self.ad_attachment.origin, ad_SPNMARK_RED);
						qc::ad_spawn_marker(E(self->ad_attachment)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					}
					// if (self.ad_attachment.ad_classtype == ad_CT_MISCTELEPORT) {
					if (E(self->ad_attachment)->ad_classtype == G->ad_CT_MISCTELEPORT)
					{
						// self.ad_attachment.origin = self.ad_attachment.origin - '0 0 27';
						v0 = E(self->ad_attachment)->origin - glm::vec3(0.0f, 0.0f, 27.0f);
						Ent (self->ad_attachment).set (&qfields::origin, v0);
						// self.ad_attachment.angles = self.ad_attachment.mangle;
						v0 = E(self->ad_attachment)->mangle;
						t1 = QCPP_ADDRESS(self->ad_attachment, fld::angles, 531192);
						QCPP_STOREPV3(t1, v0);
					}
					// if (ad_cam_focus.ad_returntarget != "") {
				}
			}
		}
		if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_returntarget, QSTR(53425, ""))))
		{
			// self.ad_attachment2 = find(world, targetname, ad_cam_focus.ad_returntarget);
			QBUILTIN(qb::find, G->world, fld::targetname, E(G->ad_cam_focus)->ad_returntarget.bits ());
			self.set (&qfields::ad_attachment2, Ent (I(OFS_RETURN)));
			// if (self.ad_attachment2) {
			if (self->ad_attachment2)
			{
				// if (ad_developer > 0 && !self.ad_nodebuginfo)
				t0 = QI(G->ad_developer > 0.0f);
				if (t0)
				{
					t1 = QI(!self->ad_nodebuginfo);
				}
				if (QF(t0) && QF(t1))
				{
					// ad_spawn_marker(self.ad_attachment2.origin, ad_SPNMARK_RED);
					qc::ad_spawn_marker(E(self->ad_attachment2)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				// if (self.ad_attachment2.ad_classtype == ad_CT_MISCTELEPORT) {
				if (E(self->ad_attachment2)->ad_classtype == G->ad_CT_MISCTELEPORT)
				{
					// self.ad_attachment2.origin = self.ad_attachment2.origin - '0 0 27';
					v0 = E(self->ad_attachment2)->origin - glm::vec3(0.0f, 0.0f, 27.0f);
					Ent (self->ad_attachment2).set (&qfields::origin, v0);
					// self.ad_attachment2.angles = self.ad_attachment2.mangle;
					v0 = E(self->ad_attachment2)->mangle;
					Ent (self->ad_attachment2).set (&qfields::angles, v0);
				}
				// if (ad_cam_focus.ad_deathtarget == "") self.ad_deathtarget = "";
			}
		}
		if (QCPP_SEQ(E(G->ad_cam_focus)->ad_deathtarget, QSTR(53425, "")))
		{
			self.set (&qfields::ad_deathtarget, game::Str (QSTR(53425, "")));
			// else self.ad_deathtarget = ad_cam_focus.ad_deathtarget;
		}
		else
		{
			self.set (&qfields::ad_deathtarget, E(G->ad_cam_focus)->ad_deathtarget);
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
		self.set (&qfields::ad_pos4, E(G->ad_cam_client)->origin);
		// self.ad_pos5 = ad_cam_client.view_ofs;  // Origin offset
		self.set (&qfields::ad_pos5, E(G->ad_cam_client)->view_ofs);
		// self.ad_pos6 = ad_cam_client.velocity;  // Movement (Not used)
		self.set (&qfields::ad_pos6, E(G->ad_cam_client)->velocity);
		// self.finalangle = ad_cam_client.angles; // Model angle
		self.set (&qfields::finalangle, E(G->ad_cam_client)->angles);
		// self.ad_finaldest = ad_cam_client.v_angle; // Viewing angle
		self.set (&qfields::ad_finaldest, E(G->ad_cam_client)->v_angle);
		// self.weapon = ad_cam_client.weapon;  // Current weapon
		self.set (&qfields::weapon, E(G->ad_cam_client)->weapon);
		// self.currentammo = ad_cam_client.currentammo;
		self.set (&qfields::currentammo, E(G->ad_cam_client)->currentammo);
		// self.weaponmodel = ad_cam_client.weaponmodel;
		self.set (&qfields::weaponmodel, E(G->ad_cam_client)->weaponmodel);
		// self.weaponframe = ad_cam_client.weaponframe;
		t1 = QCPP_ADDRESS(G->self, fld::weaponframe, 531284);
		QCPP_STOREP(t1, QI(E(G->ad_cam_client)->weaponframe));
		// ad_cam_client.takedamage = ad_DAMAGE_NO;
		Ent (G->ad_cam_client).set (&qfields::takedamage, 0.0f);
		// ad_cam_client.solid = ad_SOLID_NOT;
		Ent (G->ad_cam_client).set (&qfields::solid, 0.0f);
		// ad_cam_client.movetype = ad_MOVETYPE_NONE;
		Ent (G->ad_cam_client).set (&qfields::movetype, 0.0f);
		// setsize(ad_cam_client, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_client, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_client.velocity = ad_cam_client.avelocity = '0 0 0';
		Ent (G->ad_cam_client).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
		Ent (G->ad_cam_client).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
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
				self.set (&qfields::ad_attack_finished, -1.0f);
				// else if (ad_cam_focus.wait == 0) self.ad_attack_finished = 0;
			}
			else if (E(G->ad_cam_focus)->wait == 0.0f)
			{
				self.set (&qfields::ad_attack_finished, 0.0f);
				// else self.ad_attack_finished = time + ad_cam_focus.wait;
			}
			else
			{
				t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 531324);
				QCPP_STOREP(t1, QI(G->time + E(G->ad_cam_focus)->wait));
				// if (ad_cam_focus.message) {
			}
			if (E(G->ad_cam_focus)->message.id ())
			{
				// ad_centerprint(ad_cam_client, ad_cam_focus.message);
				qc::ad_centerprint(G->ad_cam_client.ofs (), QI(E(G->ad_cam_focus)->message.bits ()));
				// sound (ad_cam_client, ad_CHAN_VOICE, ad_cam_focus.noise, 1, ad_ATTN_NORM);
				qc::sound(G->ad_cam_client.ofs (), G->VR_ATT_DAGGER_, QI(E(G->ad_cam_focus)->noise.bits ()), 1.0f, G->TRUE_);
			}
			// self.ad_pain_finished = ad_FALSE;
		}
		self.set (&qfields::ad_pain_finished, 0.0f);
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
			if (self->ad_attack_finished == -1.0f)
			{
				// if (ad_camera_check_buttons(ad_cam_client)) {
				t0 = QI(qc::ad_camera_check_buttons(G->ad_cam_client.ofs ()) != 0.0f);
				if (t0)
				{
					// ad_camera_reset_buttons(ad_cam_client);
					qc::ad_camera_reset_buttons(G->ad_cam_client.ofs ());
					// self.ad_pain_finished = ad_TRUE;
					self.set (&qfields::ad_pain_finished, G->TRUE_);
				}
				// else if (self.ad_attack_finished < time) self.ad_pain_finished = ad_TRUE;
			}
			else if (self->ad_attack_finished < G->time)
			{
				self.set (&qfields::ad_pain_finished, G->TRUE_);
				// else ad_camera_check_skip(ad_cam_client);
			}
			else
			{
				qc::ad_camera_check_skip(G->ad_cam_client.ofs ());
				// if (self.ad_pain_finished) {
			}
			if (self->ad_pain_finished != 0.0f)
			{
				// ad_cam_active = ad_CINECAM_FADEOUT;
				G->ad_cam_active = G->QVR_HS_RIGHT_HIP_HOLSTER_;
				// self.ad_pain_finished = ad_FALSE;
				self.set (&qfields::ad_pain_finished, 0.0f);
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
					QBUILTIN(qb::find, G->world, fld::targetname, E(G->ad_cam_focus)->target.bits ());
					self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
					// if (self.enemy.ad_classtype == ad_CT_MISCCAM) {
					if (E(self->enemy)->ad_classtype == G->ad_CT_MISCCAM)
					{
						// self.enemy.ad_movetarget3 = ad_cam_focus;
						t1 = QCPP_ADDRESS(self->enemy, fld::ad_movetarget3, 531389);
						QCPP_STOREP(t1, G->ad_cam_focus);
						// ad_cam_focus = self.enemy;
						G->ad_cam_focus = self->enemy;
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
			self.set (&qfields::count, 0.0f);
			// self.cnt = ad_CINECAM_FADEUP;   // Fade direction
			self.set (&qfields::cnt, G->TRUE_);
			// self.state = ad_CINECAM_NEXTCAM;  // Next function
			self.set (&qfields::state, G->FL_CLIENT_);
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
			qc::ad_camera_controller_cshift(G->ad_cam_client.ofs (), E(G->ad_cam_focus)->pos1, G->ad_SVR_RUNEFLAG);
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
			Ent (G->ad_cam_player).set (&qfields::state, 0.0f);
			// setmodel(ad_cam_player, ad_MODEL_EMPTY);
			QBUILTIN(qb::setmodel, G->ad_cam_player, G->ad_MODEL_EMPTY);
			// setsize(ad_cam_player, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->ad_cam_player, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// ad_cam_player.frame = 0;
			Ent (G->ad_cam_player).set (&qfields::frame, 0.0f);
			// setmodel (ad_cam_client, ad_MODEL_PLAYER);
			QBUILTIN(qb::setmodel, G->ad_cam_client, G->ad_MODEL_PLAYER);
			// ad_modelindex_player = ad_cam_client.modelindex;
			G->ad_modelindex_player = E(G->ad_cam_client)->modelindex;
			// setsize (ad_cam_client, ad_cam_client.ad_bbmins, ad_cam_client.ad_bbmaxs);
			QBUILTIN(qb::setsize, G->ad_cam_client, E(G->ad_cam_client)->ad_bbmins, E(G->ad_cam_client)->ad_bbmaxs);
			// ad_cam_client.solid = ad_SOLID_SLIDEBOX;
			Ent (G->ad_cam_client).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_cam_client.movetype = ad_MOVETYPE_WALK;
			Ent (G->ad_cam_client).set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// if (self.ad_attachment2) {
			if (self->ad_attachment2)
			{
				// self.dest2 = self.ad_attachment2.origin;
				v0 = E(self->ad_attachment2)->origin;
				self.set (&qfields::dest2, v0);
				// self.ad_dest3 = self.ad_attachment2.angles;
				v0 = E(self->ad_attachment2)->angles;
				self.set (&qfields::ad_dest3, v0);
				// else {
				// self.dest2 = self.ad_pos4;
			}
			else
			{
				self.set (&qfields::dest2, self->ad_pos4);
				// self.ad_dest3 = self.ad_finaldest;
				self.set (&qfields::ad_dest3, self->ad_finaldest);
				// setorigin(ad_cam_client, self.dest2);
			}
			QBUILTIN(qb::setorigin, G->ad_cam_client, self->dest2);
			// ad_cam_client.view_ofs = self.ad_pos5;
			Ent (G->ad_cam_client).set (&qfields::view_ofs, self->ad_pos5);
			// ad_cam_client.velocity = ad_cam_client.avelocity = '0 0 0';
			Ent (G->ad_cam_client).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
			Ent (G->ad_cam_client).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// ad_cam_client.weapon = self.weapon;
			Ent (G->ad_cam_client).set (&qfields::weapon, self->weapon);
			// ad_cam_client.currentammo = self.currentammo;
			Ent (G->ad_cam_client).set (&qfields::currentammo, self->currentammo);
			// ad_cam_client.weaponmodel = self.weaponmodel;
			Ent (G->ad_cam_client).set (&qfields::weaponmodel, self->weaponmodel);
			// ad_cam_client.weaponframe = self.weaponframe;
			t1 = QCPP_ADDRESS(G->ad_cam_client, fld::weaponframe, 531502);
			QCPP_STOREP(t1, QI(self->weaponframe));
			// ad_cam_angle = self.ad_dest3;
			G->ad_cam_angle = self->ad_dest3;
			// ad_cam_client.angles = ad_cam_client.v_angle = ad_cam_angle;
			Ent (G->ad_cam_client).set (&qfields::v_angle, G->ad_cam_angle);
			Ent (G->ad_cam_client).set (&qfields::angles, G->ad_cam_angle);
			// ad_cam_client.angles_z = 0; // No drunk camera angles
			QSETF(G->ad_cam_client, fld::angles_z, 531509, 0.0f);
			// ad_cam_client.fixangle = ad_TRUE;
			Ent (G->ad_cam_client).set (&qfields::fixangle, G->TRUE_);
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
			Ent (G->ad_cam_client).set (&qfields::view_ofs, E(G->ad_cam_focus)->view_ofs);
			// if (ad_cam_focus.ad_angleblend <= 0 || ad_cam_focus.ad_angleblend >= 1)
			t0 = QI(E(G->ad_cam_focus)->ad_angleblend <= 0.0f);
			if (!t0)
			{
				t1 = QI(E(G->ad_cam_focus)->ad_angleblend >= 1.0f);
			}
			if (QF(t0) || QF(t1))
			{
				// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
				Ent (G->ad_cam_focus).set (&qfields::ad_angleblend, G->ad_CINECAM_ANGLEBLEND);
			}
			// ad_cam_locked = ad_TRUE;
			G->ad_cam_locked = G->TRUE_;
			// if (ad_cam_focus.ad_controltarget != "") {
			if (QI(QCPP_SNE(E(G->ad_cam_focus)->ad_controltarget, QSTR(53425, ""))))
			{
				// self.enemy = find(world, targetname, ad_cam_focus.ad_controltarget);
				QBUILTIN(qb::find, G->world, fld::targetname, E(G->ad_cam_focus)->ad_controltarget.bits ());
				self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
				// self.ad_oldenemy = find(world, targetname, ad_cam_focus.target);
				QBUILTIN(qb::find, G->world, fld::targetname, E(G->ad_cam_focus)->target.bits ());
				self.set (&qfields::ad_oldenemy, Ent (I(OFS_RETURN)));
				// if (self.enemy && self.ad_oldenemy) {
				t1 = self->ad_oldenemy.ofs ();
				if (self->enemy.bits () && QF(t1))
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
					Ent (G->ad_cam_track).set (&qfields::origin, E(G->ad_cam_focus)->origin);
					// if (ad_cam_focus.ad_waitmin3 <= 0.1 || self.enemy.origin == ad_cam_focus.origin) {
					t0 = QI(E(G->ad_cam_focus)->ad_waitmin3 <= 0.100000001f);
					if (!t0)
					{
						t1 = QI(qveq(E(self->enemy)->origin, E(G->ad_cam_focus)->origin));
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
						Ent (G->ad_cam_track).set (&qfields::angles, E(G->ad_cam_focus)->angles);
						// ad_cam_track.ad_pos4 = ad_cam_focus.origin;
						Ent (G->ad_cam_track).set (&qfields::ad_pos4, E(G->ad_cam_focus)->origin);
						// ad_cam_track.ad_pos5 = self.enemy.origin;
						v0 = E(self->enemy)->origin;
						Ent (G->ad_cam_track).set (&qfields::ad_pos5, v0);
						// ad_cam_track.ad_pos6 = self.ad_oldenemy.origin;
						v0 = E(self->ad_oldenemy)->origin;
						Ent (G->ad_cam_track).set (&qfields::ad_pos6, v0);
						// ad_cam_track.wait = ad_cam_focus.ad_waitmin3;
						Ent (G->ad_cam_track).set (&qfields::wait, E(G->ad_cam_focus)->ad_waitmin3);
						// ad_cam_track.velocity = '0 0 0';
						Ent (G->ad_cam_track).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
						// ad_cam_track.ad_attack_finished = time + ad_cam_track.wait;
						Ent (G->ad_cam_track).set (&qfields::ad_attack_finished, G->time + E(G->ad_cam_track)->wait);
						// ad_cam_track.think = ad_camera_tracking_finish;
						Ent (G->ad_cam_track).set (&qfields::think, G->ad_camera_tracking_finish);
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
				QBUILTIN(qb::find, G->world, fld::targetname, E(G->ad_cam_focus)->ad_sighttarget.bits ());
				self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
				// if (self.enemy) {
				if (self->enemy)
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
						t1 = QI(qveq(E(self->enemy)->origin, E(G->ad_cam_focus)->origin));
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
						Ent (G->ad_cam_track).set (&qfields::angles, E(G->ad_cam_focus)->angles);
						// ad_cam_track.enemy = self.enemy;
						Ent (G->ad_cam_track).set (&qfields::enemy, self->enemy);
						// ad_cam_track.pos1 = ad_cam_track.enemy.origin - ad_cam_focus.origin;
						v0 = E(E(G->ad_cam_track)->enemy)->origin - E(G->ad_cam_focus)->origin;
						Ent (G->ad_cam_track).set (&qfields::pos1, v0);
						// ad_cam_track.velocity = ad_cam_track.pos1 * (1 / ad_cam_focus.ad_waitmin3);
						v0 = E(G->ad_cam_track)->pos1 * (1.0f / E(G->ad_cam_focus)->ad_waitmin3);
						Ent (G->ad_cam_track).set (&qfields::velocity, v0);
						// ad_cam_track.ad_attack_finished = time + ad_cam_focus.ad_waitmin3;
						Ent (G->ad_cam_track).set (&qfields::ad_attack_finished, G->time + E(G->ad_cam_focus)->ad_waitmin3);
						// ad_cam_track.think = ad_camera_tracking_finish;
						Ent (G->ad_cam_track).set (&qfields::think, G->ad_camera_tracking_finish);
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
					qc::ad_TargetMovedir(G->ad_cam_focus.ofs (), G->TRUE_);
					// if (self.ad_movetarget) {
					if (self->ad_movetarget)
					{
						// ad_cam_focus.angles = vectoangles(self.movedir);
						QBUILTIN(qb::vectoangles, self->movedir);
						QSETV3(G->ad_cam_focus, fld::angles, 531695, QV(OFS_RETURN));
						// if (!ad_cam_focus.ad_cam_debugarrow && !self.ad_nodebuginfo) {
						t0 = QI(!E(G->ad_cam_focus)->ad_cam_debugarrow);
						if (t0)
						{
							t1 = QI(!self->ad_nodebuginfo);
						}
						if (QF(t0) && QF(t1))
						{
							// ad_spawn_arrow(ad_cam_focus.origin, ad_cam_focus.angles, 3);
							qc::ad_spawn_arrow(E(G->ad_cam_focus)->origin, E(G->ad_cam_focus)->angles, 3.0f);
							// ad_cam_focus.ad_cam_debugarrow = ad_TRUE;
							Ent (G->ad_cam_focus).set (&qfields::ad_cam_debugarrow, G->TRUE_);
						}
						// ad_cam_focus.angles_x = -ad_cam_focus.angles_x;
						t1 = QCPP_ADDRESS(G->ad_cam_focus, fld::angles, 531712);
						QCPP_STOREP(t1, QI(0.0f - E(G->ad_cam_focus)->angles.x));
						// else ad_cam_focus.ad_focalpoint = 0;
					}
					else
					{
						Ent (G->ad_cam_focus).set (&qfields::ad_focalpoint, 0.0f);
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
				Ent (G->ad_cam_client).set (&qfields::frame, 0.0f);
				// ad_cam_client.weaponmodel = "";  // Remove weapon
				Ent (G->ad_cam_client).set (&qfields::weaponmodel, game::Str (QSTR(53425, "")));
				// ad_cam_client.weaponframe = 0;
				Ent (G->ad_cam_client).set (&qfields::weaponframe, 0.0f);
				// if (ad_cam_fakeplay) {
				if (G->ad_cam_fakeplay != 0.0f)
				{
					// if (self.ad_attachment) {
					if (self->ad_attachment)
					{
						// self.dest2 = self.ad_attachment.origin;
						v0 = E(self->ad_attachment)->origin;
						self.set (&qfields::dest2, v0);
						// self.ad_dest3 = self.ad_attachment.angles;
						v0 = E(self->ad_attachment)->angles;
						self.set (&qfields::ad_dest3, v0);
						// else {
						// self.dest2 = self.ad_pos4;
					}
					else
					{
						self.set (&qfields::dest2, self->ad_pos4);
						// self.ad_dest3 = self.finalangle;
						self.set (&qfields::ad_dest3, self->finalangle);
						// ad_cam_player.solid = ad_SOLID_NOT;
					}
					Ent (G->ad_cam_player).set (&qfields::solid, 0.0f);
					// ad_cam_player.movetype = ad_MOVETYPE_NONE;
					Ent (G->ad_cam_player).set (&qfields::movetype, 0.0f);
					// setorigin(ad_cam_player, self.dest2);
					QBUILTIN(qb::setorigin, G->ad_cam_player, self->dest2);
					// setmodel(ad_cam_player, ad_MODEL_PLAYER);
					QBUILTIN(qb::setmodel, G->ad_cam_player, G->ad_MODEL_PLAYER);
					// setsize(ad_cam_player, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
					QBUILTIN(qb::setsize, G->ad_cam_player, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
					// ad_cam_player.angles = self.ad_dest3;
					Ent (G->ad_cam_player).set (&qfields::angles, self->ad_dest3);
					// ad_cam_player.fixangle = ad_TRUE;
					Ent (G->ad_cam_player).set (&qfields::fixangle, G->TRUE_);
					// ad_cam_player.state = ad_TRUE;
					Ent (G->ad_cam_player).set (&qfields::state, G->TRUE_);
					// ad_cam_player.ad_walkframe = ad_cam_player.frame = 12;
					Ent (G->ad_cam_player).set (&qfields::frame, 12.0f);
					Ent (G->ad_cam_player).set (&qfields::ad_walkframe, 12.0f);
					// ad_cam_player.think = ad_cam_player.ad_th_altstand;
					Ent (G->ad_cam_player).set (&qfields::think, E(G->ad_cam_player)->ad_th_altstand);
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
			qc::ad_trigger_strs(QI(E(G->ad_cam_focus)->ad_target2.bits ()), G->ad_cam_client.ofs ());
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
			self.set (&qfields::lip, G->ad_SVR_RUNEFLAG / (E(G->ad_cam_focus)->ad_waitmin2 / G->VR_MELEE_FREE_GRIP_));
			// ad_cam_colour = ad_cam_focus.pos2; // Fade In background
			G->ad_cam_colour = E(G->ad_cam_focus)->pos2;
			// self.count = ad_CINECAM_MAXSHIFT; // Initial density
			self.set (&qfields::count, G->ad_SVR_RUNEFLAG);
			// self.cnt = ad_CINECAM_FADEDOWN; // Fade direction
			self.set (&qfields::cnt, G->VR_ATT_DAGGER_);
			// if (ad_cam_sequence == ad_CINECAM_SEQ_LAST) self.state = ad_CINECAM_EXIT;
			if (G->ad_cam_sequence == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				self.set (&qfields::state, G->VR_MELEE_JUMP_);
				// else self.state = ad_CINECAM_MESSAGE; // Next function
			}
			else
			{
				self.set (&qfields::state, G->VR_GRAB_GRENADE_POUCH_);
				// ad_cam_active = ad_CINECAM_FADE;  // Start fade process
			}
			G->ad_cam_active = G->IID_ROCKETS_;
			// else {
			// ad_camera_controller_cshift(ad_cam_client, ad_cam_focus.pos2, ad_CINECAM_MINSHIFT);
		}
		else
		{
			qc::ad_camera_controller_cshift(G->ad_cam_client.ofs (), E(G->ad_cam_focus)->pos2, G->cVR_OffHand);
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
		Ent (G->ad_cam_client).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// ad_camera_reset_buttons(ad_cam_client);
		qc::ad_camera_reset_buttons(G->ad_cam_client.ofs ());
		// ad_cam_client.ad_attack_finished = time + 0.1;
		Ent (G->ad_cam_client).set (&qfields::ad_attack_finished, G->time + 0.100000001f);
		// ad_cam_client.ad_air_finished = time + ad_WATER_AIR;
		Ent (G->ad_cam_client).set (&qfields::ad_air_finished, G->time + G->IID_EMPATHY_SHIELDS_);
		// ad_cam_client.flags = ad_cam_client.flags - (ad_cam_client.flags & ad_FL_ONGROUND);
		t0 = QI(E(G->ad_cam_client)->flags - (float)((int)E(G->ad_cam_client)->flags & (int)G->FL_ONGROUND_));
		Ent (G->ad_cam_client).set (&qfields::flags, QF(t0));
		// ad_cinematic_running = ad_FALSE;
		G->ad_cinematic_running = G->cVR_OffHand;
		// ad_cam_active = ad_CINECAM_OFF;
		G->ad_cam_active = G->cVR_OffHand;
		// if (self.ad_deathtarget != "")
		if (QI(QCPP_SNE(self->ad_deathtarget, QSTR(53425, ""))))
		{
			// ad_trigger_strs(self.ad_deathtarget, ad_cam_client);
			qc::ad_trigger_strs(QI(self->ad_deathtarget.bits ()), G->ad_cam_client.ofs ());
		}
		// ad_cam_client.think = ad_player_stand1;
		Ent (G->ad_cam_client).set (&qfields::think, G->ad_player_stand1);
		// ad_cam_client.nextthink = time + 0.1;
		Ent (G->ad_cam_client).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// if (ad_cam_active == ad_CINECAM_FADE) {
	if (G->ad_cam_active == G->IID_ROCKETS_)
	{
		// ad_camera_check_skip(ad_cam_client);
		qc::ad_camera_check_skip(G->ad_cam_client.ofs ());
		// if (ad_cam_exit == ad_CINECAM_SKIP_DONE) {
		if (G->ad_cam_exit == G->VR_ATT_DAGGER_)
		{
			// if (self.cnt == ad_CINECAM_FADEUP) self.count = ad_CINECAM_MAXSHIFT;
			if (self->cnt == G->TRUE_)
			{
				self.set (&qfields::count, G->ad_SVR_RUNEFLAG);
				// else self.count = ad_CINECAM_MINSHIFT;
			}
			else
			{
				self.set (&qfields::count, 0.0f);
				// if (self.cnt == ad_CINECAM_FADEUP) self.count = self.count + self.lip;
			}
		}
		if (self->cnt == G->TRUE_)
		{
			t0 = QI(self->count + self->lip);
			self.set (&qfields::count, QF(t0));
			// else self.count = self.count - self.lip;
		}
		else
		{
			t0 = QI(self->count - self->lip);
			self.set (&qfields::count, QF(t0));
			// if (self.count >= ad_CINECAM_MAXSHIFT) {
		}
		if (self->count >= G->ad_SVR_RUNEFLAG)
		{
			// self.count = ad_CINECAM_MAXSHIFT;
			self.set (&qfields::count, G->ad_SVR_RUNEFLAG);
			// ad_cam_active = self.state;
			G->ad_cam_active = self->state;
			// else if (self.count <= ad_CINECAM_MINSHIFT) {
		}
		else if (self->count <= G->cVR_OffHand)
		{
			// self.count = ad_CINECAM_MINSHIFT;
			self.set (&qfields::count, 0.0f);
			// ad_cam_active = self.state;
			G->ad_cam_active = self->state;
		}
		// ad_camera_controller_cshift(ad_cam_client, ad_cam_colour, self.count);
		qc::ad_camera_controller_cshift(G->ad_cam_client.ofs (), G->ad_cam_colour, self->count);
	}
	// };
}

// ad/ad_misc_camera.qc:774
void ad_camera_player_animate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_player_animate, 2);
	const Ent self = game::self ();
	// if (!self.state) return;
	if (!QI(self->state))
	{
		return;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 16) self.ad_walkframe = 12;
	if (self->ad_walkframe > 16.0f)
	{
		self.set (&qfields::ad_walkframe, 12.0f);
	}
	// self.frame = self.ad_walkframe;
	self.set (&qfields::frame, self->ad_walkframe);
	// self.think = ad_camera_player_animate;
	self.set (&qfields::think, G->ad_camera_player_animate);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_misc_camera.qc:788
void ad_camera_controller_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_controller_setup, 1);
	// if (!ad_cam_control) {
	if (!G->ad_cam_control)
	{
		// ad_cam_active = ad_CINECAM_OFF;
		G->ad_cam_active = G->cVR_OffHand;
		// ad_cam_control = spawn();     // Create an entity
		G->ad_cam_control = Ent (QBUILTINI(qb::spawn));
		// ad_cam_control.owner = self;    // Link back to client
		Ent (G->ad_cam_control).set (&qfields::owner, G->self);
		// ad_cam_control.ad_classtype = ad_CT_CONTROL;
		Ent (G->ad_cam_control).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
		// ad_cam_control.solid = ad_SOLID_NOT;   // No world interaction
		Ent (G->ad_cam_control).set (&qfields::solid, 0.0f);
		// ad_cam_control.movetype = ad_MOVETYPE_NONE; // Static item, no movement
		Ent (G->ad_cam_control).set (&qfields::movetype, 0.0f);
		// setorigin(ad_cam_control, '0 0 0');
		QBUILTIN(qb::setorigin, G->ad_cam_control, glm::vec3(0.0f, 0.0f, 0.0f));
		// setmodel(ad_cam_control, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, G->ad_cam_control, G->ad_MODEL_EMPTY);
		// setsize(ad_cam_control, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_control, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_player = spawn();
		G->ad_cam_player = Ent (QBUILTINI(qb::spawn));
		// ad_cam_player.state = ad_FALSE;
		Ent (G->ad_cam_player).set (&qfields::state, 0.0f);
		// ad_cam_player.solid = ad_SOLID_NOT;
		Ent (G->ad_cam_player).set (&qfields::solid, 0.0f);
		// ad_cam_player.movetype = ad_MOVETYPE_NONE;
		Ent (G->ad_cam_player).set (&qfields::movetype, 0.0f);
		// setorigin(ad_cam_player, ad_cam_control.origin);
		QBUILTIN(qb::setorigin, G->ad_cam_player, E(G->ad_cam_control)->origin);
		// setmodel(ad_cam_player, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, G->ad_cam_player, G->ad_MODEL_EMPTY);
		// setsize(ad_cam_player, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_player, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_player.angles = '0 0 0';
		Ent (G->ad_cam_player).set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_player.view_ofs = '0 0 0';
		Ent (G->ad_cam_player).set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_player.ad_th_altstand = ad_camera_player_animate;
		Ent (G->ad_cam_player).set (&qfields::ad_th_altstand, G->ad_camera_player_animate);
		// ad_cam_track = spawn();
		G->ad_cam_track = Ent (QBUILTINI(qb::spawn));
		// ad_cam_track.owner = ad_cam_control;
		Ent (G->ad_cam_track).set (&qfields::owner, G->ad_cam_control);
		// ad_cam_track.ad_classtype = ad_CT_CONTROL;
		Ent (G->ad_cam_track).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
		// ad_cam_track.solid = ad_SOLID_NOT;
		Ent (G->ad_cam_track).set (&qfields::solid, 0.0f);
		// ad_cam_track.movetype = ad_MOVETYPE_FLY;
		Ent (G->ad_cam_track).set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// setorigin(ad_cam_track, '0 0 0');
		QBUILTIN(qb::setorigin, G->ad_cam_track, glm::vec3(0.0f, 0.0f, 0.0f));
		// setmodel(ad_cam_track, ad_MODEL_EMPTY);
		QBUILTIN(qb::setmodel, G->ad_cam_track, G->ad_MODEL_EMPTY);
		// setsize(ad_cam_track, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_cam_track, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_cam_track.velocity = '0 0 0';
		Ent (G->ad_cam_track).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// ad_cam_control.think = ad_camera_controller_think;
		Ent (G->ad_cam_control).set (&qfields::think, G->ad_camera_controller_think);
		// ad_cam_control.nextthink = time + ad_CINECAM_CONTIME;
		Ent (G->ad_cam_control).set (&qfields::nextthink, G->time + G->VR_MELEE_FREE_GRIP_);
	}
	// };
}

// ad/ad_misc_camera.qc:890
void ad_misc_camera_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_use, 2);
	const Ent self = game::self ();
	// if (ad_intermission_running > 0) return;
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) return;
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// if (other.flags & ad_FL_CLIENT) self.enemy = other;
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->other);
		// else if (ad_activator.flags & ad_FL_CLIENT) self.enemy = ad_activator;
	}
	else if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.enemy.health < 1) return;
	if (E(self->enemy)->health < 1.0f)
	{
		return;
	}
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// ad_centerprint(self.enemy, self.ad_message2);
		qc::ad_centerprint(QI(self->enemy.bits ()), QI(self->ad_message2.bits ()));
		// sound (self.enemy, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
		qc::sound(QI(self->enemy.bits ()), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// ad_cam_focus = self;
	G->ad_cam_focus = G->self;
	// ad_cam_client = self.enemy;
	G->ad_cam_client = self->enemy;
	// ad_cam_active = ad_CINECAM_SETUP;
	G->ad_cam_active = G->TRUE_;
	// };
}

// ad/ad_misc_camera.qc:923
float ad_misc_camera_colrange (float ad_cc_value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_colrange, 2);
	// if (ad_cc_value < 0) return 0;
	if (ad_cc_value < 0.0f)
	{
		return 0.0f;
	}
	// else if (ad_cc_value > ad_CINECAM_MAXSHIFT) return ad_CINECAM_MAXSHIFT;
	if (ad_cc_value > G->ad_SVR_RUNEFLAG)
	{
		return G->ad_SVR_RUNEFLAG;
	}
	// else return ad_cc_value;
	return ad_cc_value;
}

// ad/ad_misc_camera.qc:932
void ad_misc_camera_colcheck (glm::vec3 ad_cc_check)
{
	const FnFrame frame (fnum::ad_misc_camera_colcheck, 2);
	// ad_cc_check_x = ad_misc_camera_colrange(ad_cc_check_x);
	ad_cc_check.x = qc::ad_misc_camera_colrange(ad_cc_check.x);
	// ad_cc_check_y = ad_misc_camera_colrange(ad_cc_check_y);
	ad_cc_check.y = qc::ad_misc_camera_colrange(ad_cc_check.y);
	// ad_cc_check_z = ad_misc_camera_colrange(ad_cc_check_z);
	ad_cc_check.z = qc::ad_misc_camera_colrange(ad_cc_check.z);
	// };
}

// ad/ad_misc_camera.qc:941
void ad_misc_camera ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera, 2);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.ad_classtype = ad_CT_MISCCAM;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCCAM);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_EMPTY);
	// self.owner = self;
	self.set (&qfields::owner, G->self);
	// if (self.sounds < 1) self.sounds = 2; // DEF=talktalk
	if (self->sounds < 1.0f)
	{
		self.set (&qfields::sounds, 2.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.waitmin < 0.1) self.waitmin = 1;
	if (self->waitmin < 0.100000001f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	// if (self.ad_waitmin2 < 0.1) self.ad_waitmin2 = 1;
	if (self->ad_waitmin2 < 0.100000001f)
	{
		self.set (&qfields::ad_waitmin2, 1.0f);
	}
	// ad_misc_camera_colcheck(self.pos1);
	qc::ad_misc_camera_colcheck(self->pos1);
	// ad_misc_camera_colcheck(self.pos2);
	qc::ad_misc_camera_colcheck(self->pos2);
	// if (self.ad_waitmin3 < 0.1) self.ad_waitmin3 = 2;
	if (self->ad_waitmin3 < 0.100000001f)
	{
		self.set (&qfields::ad_waitmin3, 2.0f);
	}
	// if (self.ad_message2 == "") self.ad_message2 = "Cinematics don't work in COOP!\n";
	if (QCPP_SEQ(self->ad_message2, QSTR(53425, "")))
	{
		self.set (&qfields::ad_message2, game::Str (QSTR(68497, "Cinematics don't work in COOP!\n")));
	}
	// if (self.ad_controltarget != "") {
	if (QI(QCPP_SNE(self->ad_controltarget, QSTR(53425, ""))))
	{
		// if (self.ad_angletarget == "") {
		if (QCPP_SEQ(self->ad_angletarget, QSTR(53425, "")))
		{
			// self.ad_angletarget = self.target;
			self.set (&qfields::ad_angletarget, self->target);
			// self.ad_focalpoint = ad_TRUE;
			self.set (&qfields::ad_focalpoint, G->TRUE_);
		}
		// if (self.ad_angletarget == "" && self.ad_focalpoint) {
	}
	t1 = QI(self->ad_focalpoint);
	if (QCPP_SEQ(self->ad_angletarget, QSTR(53425, "")) && QF(t1))
	{
		// dprint("\b[MISC_CAM]\b No focalpoint entity defined!\n");
		QBUILTIN(qb::dprint, QSTR(68498, ".......... No focalpoint entity defined!\n"));
		// self.ad_focalpoint = 0;
		self.set (&qfields::ad_focalpoint, 0.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.use = ad_misc_camera_use;
	self.set (&qfields::use, G->ad_misc_camera_use);
	// ad_camera_controller_setup();
	qc::ad_camera_controller_setup();
	// if (self.ad_controltarget != "" && !self.ad_nodebuginfo) {
	t0 = QCPP_SNE(self->ad_controltarget, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = QI(!self->ad_nodebuginfo);
	}
	if (t0 && QF(t1))
	{
		// self.think = ad_misc_camera_bezier_debug;
		self.set (&qfields::think, G->ad_misc_camera_bezier_debug);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
	}
	// };
}

// ad/ad_misc_camera.qc:1014
void ad_misc_camera_str (float ad_filehandle, int ad_entkey, int ad_entval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_str, 2);
	int ad_expstr;
	// if (ad_entval == "") return;
	if (QCPP_SEQ(ad_entval, QSTR(53425, "")))
	{
		return;
	}
	// ad_expstr = ad_strcat("\"", ad_entkey, "\" \"", ad_entval, "\"\n");
	ad_expstr = QBUILTINI(qb::ad_strcat, QSTR(68499, "\""), ad_entkey, QSTR(68500, "\" \""), ad_entval, QSTR(68501, "\"\n"));
	// ad_fputs(ad_filehandle, ad_expstr);
	QBUILTIN(qb::ad_fputs, ad_filehandle, ad_expstr);
	// };
}

// ad/ad_misc_camera.qc:1023
void ad_misc_camera_float (float ad_filehandle, int ad_entkey, float ad_entval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_float, 2);
	// if (ad_entval == 0) return;
	if (ad_entval == 0.0f)
	{
		return;
	}
	// ad_misc_camera_str(ad_filehandle, ad_entkey, ftos(ad_entval));
	QBUILTIN(qb::ftos, ad_entval);
	qc::ad_misc_camera_str(ad_filehandle, ad_entkey, QI(F(OFS_RETURN)));
	// };
}

// ad/ad_misc_camera.qc:1030
void ad_misc_camera_vec (float ad_filehandle, int ad_entkey, glm::vec3 ad_entval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_vec, 2);
	float t0, t1;
	int ad_expstr;
	// if (ad_CheckZeroVector(ad_entval) == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_CheckZeroVector(ad_entval);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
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
}

// ad/ad_misc_camera.qc:1039
void ad_misc_camera_filewrite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_filewrite, 1);
	float ad_camfilelen, ad_charpos, ad_camfh;
	int ad_camfile, ad_cament;
	// if (!ad_ext_active) return;  // Check for advanced engines
	if (!QI(G->ad_ext_active))
	{
		return;
	}
	// if (!ad_ext_frikfile) return;  // Check for Frik file system
	if (!QI(G->ad_ext_frikfile))
	{
		return;
	}
	// if (!ad_ext_ftestrings) return; // Check for advanced string functions
	if (!QI(G->ad_ext_ftestrings))
	{
		return;
	}
	// if (world.model == "") return; // Check for map name
	if (QCPP_SEQ(E(G->world)->model, QSTR(53425, "")))
	{
		return;
	}
	// ad_camfile = world.model;
	ad_camfile = E(G->world)->model.id ();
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
		frame.loop (1);
		if (!ad_cament) break;
		// ad_fputs(ad_camfh, "{\n");
		QBUILTIN(qb::ad_fputs, ad_camfh, QSTR(68504, "{\n"));
		// ad_misc_camera_str(ad_camfh, "classname", ad_cament.classname);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68505, "classname"), QI(E(ad_cament)->classname.bits ()));
		// ad_misc_camera_vec(ad_camfh, "origin", ad_cament.origin);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68506, "origin"), E(ad_cament)->origin);
		// ad_misc_camera_float(ad_camfh, "spawnflags", ad_cament.spawnflags);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68507, "spawnflags"), E(ad_cament)->spawnflags);
		// ad_misc_camera_str(ad_camfh, "targetname", ad_cament.targetname);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68508, "targetname"), QI(E(ad_cament)->targetname.bits ()));
		// ad_misc_camera_str(ad_camfh, "target", ad_cament.target);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68509, "target"), QI(E(ad_cament)->target.bits ()));
		// ad_misc_camera_str(ad_camfh, "angletarget", ad_cament.ad_angletarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68510, "angletarget"), QI(E(ad_cament)->ad_angletarget.bits ()));
		// ad_misc_camera_vec(ad_camfh, "angles", ad_cament.angles);
		qc::ad_misc_camera_vec(ad_camfh, QSTR(68511, "angles"), E(ad_cament)->angles);
		// ad_misc_camera_float(ad_camfh, "focalpoint", ad_cament.ad_focalpoint);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68512, "focalpoint"), E(ad_cament)->ad_focalpoint);
		// ad_misc_camera_float(ad_camfh, "angleblend", ad_cament.ad_angleblend);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68513, "angleblend"), E(ad_cament)->ad_angleblend);
		// ad_misc_camera_str(ad_camfh, "target2", ad_cament.ad_target2);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68514, "target2"), QI(E(ad_cament)->ad_target2.bits ()));
		// ad_misc_camera_str(ad_camfh, "deathtarget", ad_cament.ad_deathtarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68515, "deathtarget"), QI(E(ad_cament)->ad_deathtarget.bits ()));
		// ad_misc_camera_str(ad_camfh, "modeltarget", ad_cament.ad_modeltarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68516, "modeltarget"), QI(E(ad_cament)->ad_modeltarget.bits ()));
		// ad_misc_camera_str(ad_camfh, "returntarget", ad_cament.ad_returntarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68517, "returntarget"), QI(E(ad_cament)->ad_returntarget.bits ()));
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
		qc::ad_misc_camera_str(ad_camfh, QSTR(68523, "sighttarget"), QI(E(ad_cament)->ad_sighttarget.bits ()));
		// ad_misc_camera_str(ad_camfh, "controltarget", ad_cament.ad_controltarget);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68524, "controltarget"), QI(E(ad_cament)->ad_controltarget.bits ()));
		// ad_misc_camera_float(ad_camfh, "wait", ad_cament.wait);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68525, "wait"), E(ad_cament)->wait);
		// ad_misc_camera_str(ad_camfh, "message", ad_cament.message);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68526, "message"), QI(E(ad_cament)->message.bits ()));
		// ad_misc_camera_str(ad_camfh, "message2", ad_cament.ad_message2);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68527, "message2"), QI(E(ad_cament)->ad_message2.bits ()));
		// ad_misc_camera_float(ad_camfh, "sounds", ad_cament.sounds);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68528, "sounds"), E(ad_cament)->sounds);
		// ad_misc_camera_str(ad_camfh, "noise", ad_cament.noise);
		qc::ad_misc_camera_str(ad_camfh, QSTR(68529, "noise"), QI(E(ad_cament)->noise.bits ()));
		// ad_misc_camera_float(ad_camfh, "nodebuginfo", ad_cament.ad_nodebuginfo);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68530, "nodebuginfo"), E(ad_cament)->ad_nodebuginfo);
		// ad_misc_camera_float(ad_camfh, "classtype", ad_cament.ad_classtype);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68531, "classtype"), E(ad_cament)->ad_classtype);
		// ad_misc_camera_float(ad_camfh, "estate", ad_cament.ad_estate);
		qc::ad_misc_camera_float(ad_camfh, QSTR(68532, "estate"), E(ad_cament)->ad_estate);
		// ad_misc_camera_str(ad_camfh, "model", ad_cament.model);
		qc::ad_misc_camera_str(ad_camfh, QSTR(57634, "model"), QI(E(ad_cament)->model.bits ()));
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
		qc::ad_misc_camera_str(ad_camfh, QSTR(68529, "noise"), QI(E(ad_cament)->noise.bits ()));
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
