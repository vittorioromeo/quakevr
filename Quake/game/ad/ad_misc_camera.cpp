// ad_misc_camera.cpp -- the game code of QuakeC's ad/ad_misc_camera.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
constexpr int ad_entity_state_use = 9790;
constexpr int ad_player_stand1 = 10647;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm absmax {68534}; // "absmax"
constexpr game::StrImm absmin {68533}; // "absmin"
constexpr game::StrImm angleblend {68513}; // "angleblend"
constexpr game::StrImm angles {68511}; // "angles"
constexpr game::StrImm angletarget {68510}; // "angletarget"
constexpr game::StrImm cam_txt {68502}; // "_cam.txt"
constexpr game::StrImm cinematics_don_t_work_in_coop {68497}; // "Cinematics don't work in COOP!\n"
constexpr game::StrImm classname {68505}; // "classname"
constexpr game::StrImm classtype {68531}; // "classtype"
constexpr game::StrImm controltarget {68524}; // "controltarget"
constexpr game::StrImm crosshair {68495}; // "crosshair"
constexpr game::StrImm deathtarget {68515}; // "deathtarget"
constexpr game::StrImm dot {58847}; // "."
constexpr game::StrImm dquote {68499}; // "\""
constexpr game::StrImm dquote_space_dquote {68500}; // "\" \""
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm estate {68532}; // "estate"
constexpr game::StrImm focalpoint {68512}; // "focalpoint"
constexpr game::StrImm maxs {68536}; // "maxs"
constexpr game::StrImm message {68526}; // "message"
constexpr game::StrImm message2 {68527}; // "message2"
constexpr game::StrImm mins {68535}; // "mins"
constexpr game::StrImm misc_camera {68503}; // "misc_camera"
constexpr game::StrImm model {57634}; // "model"
constexpr game::StrImm modeltarget {68516}; // "modeltarget"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n120 {68496}; // "120"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {68501}; // "\"\n"
constexpr game::StrImm nl_3 {68504}; // "{\n"
constexpr game::StrImm nl_4 {68538}; // "}\n"
constexpr game::StrImm no_focalpoint_entity_defined_nl {68498}; // ".......... No focalpoint entity defined!\n"
constexpr game::StrImm nodebuginfo {68530}; // "nodebuginfo"
constexpr game::StrImm noise {68529}; // "noise"
constexpr game::StrImm origin {68506}; // "origin"
constexpr game::StrImm pos1 {68518}; // "pos1"
constexpr game::StrImm pos2 {68519}; // "pos2"
constexpr game::StrImm returntarget {68517}; // "returntarget"
constexpr game::StrImm sighttarget {68523}; // "sighttarget"
constexpr game::StrImm size {54730}; // "size"
constexpr game::StrImm slash {67454}; // "/"
constexpr game::StrImm sounds {68528}; // "sounds"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm spawnflags {68507}; // "spawnflags"
constexpr game::StrImm target {68509}; // "target"
constexpr game::StrImm target2 {68514}; // "target2"
constexpr game::StrImm targetname {68508}; // "targetname"
constexpr game::StrImm v_cshift {67775}; // "v_cshift "
constexpr game::StrImm viewsize {68494}; // "viewsize"
constexpr game::StrImm volume {68537}; // "volume"
constexpr game::StrImm wait {68525}; // "wait"
constexpr game::StrImm waitmin {68520}; // "waitmin"
constexpr game::StrImm waitmin2 {68521}; // "waitmin2"
constexpr game::StrImm waitmin3 {68522}; // "waitmin3"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_misc_camera.qc:65
void ad_camera_controller_cshift (Ent ad_targ, glm::vec3 ad_cs_col, float ad_cs_den)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_controller_cshift);
	if (qc::VR_AD_Tint (ad_targ, ad_cs_col, ad_cs_den, 1.0f) != 0.0f)
	{
		return;
	}
	qc::stuffcmd (ad_targ, qstr::v_cshift);
	qc::stuffcmd (ad_targ, Str (QI (bi::ftos (qbi::rint (ad_cs_col.x)).bits ())));
	qc::stuffcmd (ad_targ, qstr::space);
	qc::stuffcmd (ad_targ, Str (QI (bi::ftos (qbi::rint (ad_cs_col.y)).bits ())));
	qc::stuffcmd (ad_targ, qstr::space);
	qc::stuffcmd (ad_targ, Str (QI (bi::ftos (qbi::rint (ad_cs_col.z)).bits ())));
	qc::stuffcmd (ad_targ, qstr::space);
	qc::stuffcmd (ad_targ, Str (QI (bi::ftos (qbi::rint (ad_cs_den)).bits ())));
	qc::stuffcmd (ad_targ, qstr::nl);
}

// ad/ad_misc_camera.qc:76
void ad_camera_tracking_finish (Ent self)
{
	const FnFrame frame (fnum::ad_camera_tracking_finish);
	self.set (&qfields::ad_attack_finished, 0.0f);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_misc_camera.qc:83
void ad_camera_reset_buttons (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_reset_buttons);
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ad_targ.set (&qfields::button2, 0.0f);
		ad_targ.set (&qfields::button1, 0.0f);
		ad_targ.set (&qfields::button0, 0.0f);
	}
}

// ad/ad_misc_camera.qc:91
float ad_camera_check_buttons (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_check_buttons);
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (E (ad_targ)->button0 || E (ad_targ)->button1 || E (ad_targ)->button2)
		{
			return 1.0f;
		}
	}
	return 0.0f;
}

// ad/ad_misc_camera.qc:102
void ad_camera_check_skip (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_check_skip);
	if (G->ad_cam_exit == qk::ad_CINECAM_SKIP_ACTIVE)
	{
		if (qc::ad_camera_check_buttons (ad_targ) != 0.0f)
		{
			qc::ad_camera_reset_buttons (ad_targ);
			G->ad_cam_exit = qk::ad_CINECAM_SKIP_DONE;
		}
	}
}

// ad/ad_misc_camera.qc:117
float ad_camera_check_anglezero (float ad_cam_angle1, float ad_cam_angle2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_check_anglezero);
	float ad_cam_anglelarge = qc::ad_mathlib_max (ad_cam_angle1, ad_cam_angle2);
	float ad_cam_anglesmall = qc::ad_mathlib_min (ad_cam_angle1, ad_cam_angle2);
	float ad_cam_angledist = ad_cam_anglelarge - ad_cam_anglesmall;
	float ad_cam_anglewrap = (360.0f - ad_cam_anglelarge) + ad_cam_anglesmall;
	if (ad_cam_anglewrap < ad_cam_angledist)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_misc_camera.qc:140
float ad_bezier_axis (float ad_baxis_start, float ad_baxis_control, float ad_baxis_end, float ad_baxis_time)
{
	const FnFrame frame (fnum::ad_bezier_axis);
	float ad_baxis_1 = ((1.0f - ad_baxis_time) * (1.0f - ad_baxis_time)) * ad_baxis_start;
	float ad_baxis_2 = ((2.0f * ad_baxis_time) * (1.0f - ad_baxis_time)) * ad_baxis_control;
	float ad_baxis_3 = (ad_baxis_time * ad_baxis_time) * ad_baxis_end;
	float ad_baxis_return = (ad_baxis_1 + ad_baxis_2) + ad_baxis_3;
	return ad_baxis_return;
}

// ad/ad_misc_camera.qc:154
glm::vec3 ad_bezier_curve (glm::vec3 ad_bez_start, glm::vec3 ad_bez_control, glm::vec3 ad_bez_end, float ad_bez_timemax, float ad_bez_timeleft)
{
	const FnFrame frame (fnum::ad_bezier_curve);
	glm::vec3 ad_bez_result;
	float ad_bez_time = ad_bez_timeleft / ad_bez_timemax;
	if (ad_bez_time <= 0.0f)
	{
		ad_bez_time = 0.0f;
	}
	if (ad_bez_time >= 1.0f)
	{
		ad_bez_time = 1.0f;
	}
	ad_bez_result.x = qc::ad_bezier_axis (ad_bez_start.x, ad_bez_control.x, ad_bez_end.x, ad_bez_time);
	ad_bez_result.y = qc::ad_bezier_axis (ad_bez_start.y, ad_bez_control.y, ad_bez_end.y, ad_bez_time);
	ad_bez_result.z = qc::ad_bezier_axis (ad_bez_start.z, ad_bez_control.z, ad_bez_end.z, ad_bez_time);
	return ad_bez_result;
}

// ad/ad_misc_camera.qc:177
void ad_misc_camera_bezier_debug (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_bezier_debug);
	if (self->ad_nodebuginfo == 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_attachment2, bi::find (G->world, fld::targetname, self->ad_controltarget));
	self.set (&qfields::ad_attachment3, bi::find (G->world, fld::targetname, self->target));
	qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_RED);
	qc::ad_spawn_marker (E (self->ad_attachment2)->origin, qk::ad_SPNMARK_GREEN);
	qc::ad_spawn_marker (E (self->ad_attachment3)->origin, qk::ad_SPNMARK_RED);
	self.set (&qfields::cnt, 0.100000001f);
	while (frame.turn () && (self->cnt < 1.0f))
	{
		self.set (&qfields::finalangle,
		          qc::ad_bezier_curve (self->origin,
		                               E (self->ad_attachment2)->origin,
		                               E (self->ad_attachment3)->origin,
		                               1.0f,
		                               self->cnt));
		qc::ad_spawn_marker (self->finalangle, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::cnt, self->cnt + 0.100000001f);
	}
}

// ad/ad_misc_camera.qc:206
void ad_camera_controller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_controller_think);
	const Ent self = game::self ();
	int t1;
	self.set (&qfields::think, game::Fn (fnum::ad_camera_controller_think));
	// self.nextthink = time + ad_CINECAM_CONTIME;
	QSETF (G->self, fld::nextthink, 531126, G->time + 0.0500000007f);
	if (G->ad_cam_active == qk::ad_CINECAM_SETUP)
	{
		if (E (G->ad_cam_focus)->ad_classtype != qk::ad_CT_MISCCAM)
		{
			G->ad_cam_active = qk::ad_CINECAM_OFF;
		}
		else if (!QI ((float)((int)E (G->ad_cam_client)->flags & (int)qk::FL_CLIENT)))
		{
			G->ad_cam_active = qk::ad_CINECAM_OFF;
		}
		else
		{
			G->ad_cam_active = qk::ad_CINECAM_STARTUP;
		}
	}
	if (G->ad_cam_active == qk::ad_CINECAM_STARTUP)
	{
		G->ad_cinematic_running = 1.0f;
		// No angle update
		G->ad_cam_locked = 0.0f;
		// No movement tracking
		G->ad_cam_movement = 0.0f;
		// The invisible man
		G->ad_cam_fakeplay = 0.0f;
		// Reset angles
		G->ad_cam_angle = glm::vec3 (0.0f, 0.0f, 0.0f);
		// Reset angle smoothing
		G->ad_cam_lastanglevalid = 0.0f;
		self.set (&qfields::ad_attachment2, G->world);
		self.set (&qfields::ad_attachment, G->world);
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_PLAYER) != 0.0f)
		{
			G->ad_cam_fakeplay = 1.0f;
			if (QI (QCPP_SNE (E (G->ad_cam_focus)->ad_modeltarget, qstr::empty)))
			{
				self.set (&qfields::ad_attachment,
				          bi::find (G->world, fld::targetname, E (G->ad_cam_focus)->ad_modeltarget));
				if (self->ad_attachment)
				{
					if ((G->ad_developer > 0.0f) && !self->ad_nodebuginfo)
					{
						qc::ad_spawn_marker (E (self->ad_attachment)->origin, qk::ad_SPNMARK_RED);
					}
					if (E (self->ad_attachment)->ad_classtype == qk::ad_CT_MISCTELEPORT)
					{
						self->ad_attachment.set (&qfields::origin,
						                         E (self->ad_attachment)->origin - glm::vec3 (0.0f, 0.0f, 27.0f));
						QSETV3 (self->ad_attachment, fld::angles, 531192, E (self->ad_attachment)->mangle);
					}
				}
			}
		}
		if (QI (QCPP_SNE (E (G->ad_cam_focus)->ad_returntarget, qstr::empty)))
		{
			self.set (&qfields::ad_attachment2, bi::find (G->world, fld::targetname, E (G->ad_cam_focus)->ad_returntarget));
			if (self->ad_attachment2)
			{
				if ((G->ad_developer > 0.0f) && !self->ad_nodebuginfo)
				{
					qc::ad_spawn_marker (E (self->ad_attachment2)->origin, qk::ad_SPNMARK_RED);
				}
				if (E (self->ad_attachment2)->ad_classtype == qk::ad_CT_MISCTELEPORT)
				{
					self->ad_attachment2.set (&qfields::origin,
					                          E (self->ad_attachment2)->origin - glm::vec3 (0.0f, 0.0f, 27.0f));
					self->ad_attachment2.set (&qfields::angles, E (self->ad_attachment2)->mangle);
				}
			}
		}
		if (QCPP_SEQ (E (G->ad_cam_focus)->ad_deathtarget, qstr::empty))
		{
			self.set (&qfields::ad_deathtarget, qstr::empty);
		}
		else
		{
			self.set (&qfields::ad_deathtarget, E (G->ad_cam_focus)->ad_deathtarget);
		}
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_SKIPABLE) != 0.0f)
		{
			// Chck for button inputs
			G->ad_cam_exit = qk::ad_CINECAM_SKIP_ACTIVE;
			// No skip function
		}
		else
		{
			G->ad_cam_exit = qk::ad_CINECAM_SKIP_OFF;
		}
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_FIXEDANGLE) != 0.0f)
		{
			// Read first camera
			G->ad_cam_fixangle = qk::ad_CINECAM_FIXANGLE_ACTIVE;
			// Reset everytime
		}
		else
		{
			G->ad_cam_fixangle = qk::ad_CINECAM_FIXANGLE_OFF;
		}
		G->ad_cam_hudsize = bi::cvar (qstr::viewsize);
		G->ad_cam_crosshair = bi::cvar (qstr::crosshair);
		// Model/entity location
		self.set (&qfields::ad_pos4, E (G->ad_cam_client)->origin);
		// Origin offset
		self.set (&qfields::ad_pos5, E (G->ad_cam_client)->view_ofs);
		// Movement (Not used)
		self.set (&qfields::ad_pos6, E (G->ad_cam_client)->velocity);
		// Model angle
		self.set (&qfields::finalangle, E (G->ad_cam_client)->angles);
		// Viewing angle
		self.set (&qfields::ad_finaldest, E (G->ad_cam_client)->v_angle);
		// Current weapon
		self.set (&qfields::weapon, E (G->ad_cam_client)->weapon);
		self.set (&qfields::currentammo, E (G->ad_cam_client)->currentammo);
		self.set (&qfields::weaponmodel, E (G->ad_cam_client)->weaponmodel);
		QSETF (G->self, fld::weaponframe, 531284, E (G->ad_cam_client)->weaponframe);
		G->ad_cam_client.set (&qfields::takedamage, qk::DAMAGE_NO);
		G->ad_cam_client.set (&qfields::solid, qk::SOLID_NOT);
		G->ad_cam_client.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setsize (G->ad_cam_client, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_cam_client.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->ad_cam_client.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->ad_cam_sequence = qk::ad_CINECAM_SEQ_FIRST;
		if (G->ad_cam_startup != 0.0f)
		{
			G->ad_cam_active = qk::ad_CINECAM_NEXTCAM;
		}
		else
		{
			G->ad_cam_active = qk::ad_CINECAM_FADEOUT;
		}
	}
	if (G->ad_cam_active == qk::ad_CINECAM_MESSAGE)
	{
		if (G->ad_cam_exit != qk::ad_CINECAM_SKIP_DONE)
		{
			if (E (G->ad_cam_focus)->wait < 0.0f)
			{
				self.set (&qfields::ad_attack_finished, -1.0f);
			}
			else if (E (G->ad_cam_focus)->wait == 0.0f)
			{
				self.set (&qfields::ad_attack_finished, 0.0f);
			}
			else
			{
				QSETF (G->self, fld::ad_attack_finished, 531324, G->time + E (G->ad_cam_focus)->wait);
			}
			if (E (G->ad_cam_focus)->message.id ())
			{
				qc::ad_centerprint (G->ad_cam_client, Str (QI (E (G->ad_cam_focus)->message.bits ())));
				qc::sound (G->ad_cam_client, qk::CHAN_VOICE, Str (QI (E (G->ad_cam_focus)->noise.bits ())), 1.0f, qk::ATTN_NORM);
			}
		}
		self.set (&qfields::ad_pain_finished, 0.0f);
		G->ad_cam_active = qk::ad_CINECAM_WAIT;
	}
	if (G->ad_cam_active == qk::ad_CINECAM_WAIT)
	{
		if (G->ad_cam_exit == qk::ad_CINECAM_SKIP_DONE)
		{
			G->ad_cam_active = qk::ad_CINECAM_NEXTCAM;
			G->ad_cam_sequence = qk::ad_CINECAM_SEQ_LAST;
		}
		else
		{
			if (self->ad_attack_finished == -1.0f)
			{
				if (qc::ad_camera_check_buttons (G->ad_cam_client) != 0.0f)
				{
					qc::ad_camera_reset_buttons (G->ad_cam_client);
					self.set (&qfields::ad_pain_finished, 1.0f);
				}
			}
			else if (self->ad_attack_finished < G->time)
			{
				self.set (&qfields::ad_pain_finished, 1.0f);
			}
			else
			{
				qc::ad_camera_check_skip (G->ad_cam_client);
			}
			if (self->ad_pain_finished != 0.0f)
			{
				G->ad_cam_active = qk::ad_CINECAM_FADEOUT;
				self.set (&qfields::ad_pain_finished, 0.0f);
				if (QCPP_SEQ (E (G->ad_cam_focus)->target, qstr::empty))
				{
					G->ad_cam_sequence = qk::ad_CINECAM_SEQ_LAST;
				}
				else
				{
					self.set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->ad_cam_focus)->target));
					if (E (self->enemy)->ad_classtype == qk::ad_CT_MISCCAM)
					{
						t1 = QCPP_ADDRESS (self->enemy, fld::ad_movetarget3, 531389);
						QCPP_STOREP (t1, G->ad_cam_focus);
						G->ad_cam_focus = self->enemy;
					}
					else
					{
						G->ad_cam_sequence = qk::ad_CINECAM_SEQ_LAST;
					}
				}
			}
		}
	}
	if (G->ad_cam_active == qk::ad_CINECAM_FADEOUT)
	{
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_FADEOUT) != 0.0f)
		{
			// self.lip = ad_CINECAM_MAXSHIFT / (ad_cam_focus.waitmin / ad_CINECAM_CONTIME);
			QSETF (G->self, fld::lip, 531403, qk::ad_CINECAM_MAXSHIFT / (E (G->ad_cam_focus)->waitmin / 0.0500000007f));
			// Fade In background
			G->ad_cam_colour = E (G->ad_cam_focus)->pos1;
			// Initial density
			self.set (&qfields::count, qk::ad_CINECAM_MINSHIFT);
			// Fade direction
			self.set (&qfields::cnt, qk::ad_CINECAM_FADEUP);
			// Next function
			self.set (&qfields::state, qk::ad_CINECAM_NEXTCAM);
			// Start fade process
			G->ad_cam_active = qk::ad_CINECAM_FADE;
		}
		else
		{
			G->ad_cam_active = qk::ad_CINECAM_NEXTCAM;
		}
	}
	if (G->ad_cam_active == qk::ad_CINECAM_NEXTCAM)
	{
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_FADEIN) != 0.0f)
		{
			qc::ad_camera_controller_cshift (G->ad_cam_client, E (G->ad_cam_focus)->pos1, qk::ad_CINECAM_MAXSHIFT);
		}
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_ENDCAMERA) != 0.0f)
		{
			G->ad_cam_sequence = qk::ad_CINECAM_SEQ_LAST;
		}
		if (G->ad_cam_sequence == qk::ad_CINECAM_SEQ_LAST)
		{
			bi::cvar_set (qstr::viewsize, Str (QI (bi::ftos (G->ad_cam_hudsize).bits ())));
			bi::cvar_set (qstr::crosshair, Str (QI (bi::ftos (G->ad_cam_crosshair).bits ())));
			G->ad_cam_player.set (&qfields::state, 0.0f);
			bi::setmodel (G->ad_cam_player, Str (G->ad_MODEL_EMPTY));
			bi::setsize (G->ad_cam_player, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			G->ad_cam_player.set (&qfields::frame, 0.0f);
			bi::setmodel (G->ad_cam_client, Str (G->ad_MODEL_PLAYER));
			G->ad_modelindex_player = E (G->ad_cam_client)->modelindex;
			bi::setsize (G->ad_cam_client, E (G->ad_cam_client)->ad_bbmins, E (G->ad_cam_client)->ad_bbmaxs);
			G->ad_cam_client.set (&qfields::solid, qk::SOLID_SLIDEBOX);
			G->ad_cam_client.set (&qfields::movetype, qk::MOVETYPE_WALK);
			if (self->ad_attachment2)
			{
				self.set (&qfields::dest2, E (self->ad_attachment2)->origin);
				self.set (&qfields::ad_dest3, E (self->ad_attachment2)->angles);
			}
			else
			{
				self.set (&qfields::dest2, self->ad_pos4);
				self.set (&qfields::ad_dest3, self->ad_finaldest);
			}
			bi::setorigin (G->ad_cam_client, self->dest2);
			G->ad_cam_client.set (&qfields::view_ofs, self->ad_pos5);
			G->ad_cam_client.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->ad_cam_client.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->ad_cam_client.set (&qfields::weapon, self->weapon);
			G->ad_cam_client.set (&qfields::currentammo, self->currentammo);
			G->ad_cam_client.set (&qfields::weaponmodel, self->weaponmodel);
			QSETF (G->ad_cam_client, fld::weaponframe, 531502, self->weaponframe);
			G->ad_cam_angle = self->ad_dest3;
			G->ad_cam_client.set (&qfields::v_angle, G->ad_cam_angle);
			G->ad_cam_client.set (&qfields::angles, G->ad_cam_angle);
			// No drunk camera angles
			QSETF (G->ad_cam_client, fld::angles_z, 531509, 0.0f);
			G->ad_cam_client.set (&qfields::fixangle, 1.0f);
			G->ad_cam_locked = 0.0f;
			G->ad_cam_movement = 0.0f;
			G->ad_cam_bezier = 0.0f;
		}
		else
		{
			bi::setorigin (G->ad_cam_client, E (G->ad_cam_focus)->origin);
			G->ad_cam_client.set (&qfields::view_ofs, E (G->ad_cam_focus)->view_ofs);
			if ((E (G->ad_cam_focus)->ad_angleblend <= 0.0f) || (E (G->ad_cam_focus)->ad_angleblend >= 1.0f))
			{
				// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
				G->ad_cam_focus.set (&qfields::ad_angleblend, 0.0299999993f);
			}
			G->ad_cam_locked = 1.0f;
			if (QI (QCPP_SNE (E (G->ad_cam_focus)->ad_controltarget, qstr::empty)))
			{
				self.set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->ad_cam_focus)->ad_controltarget));
				self.set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, E (G->ad_cam_focus)->target));
				t1 = self->ad_oldenemy.ofs ();
				if (self->enemy.bits () && QF (t1))
				{
					if (G->ad_developer > 0.0f)
					{
						bi::setmodel (G->ad_cam_track, Str (G->ad_MODEL_BROKEN));
						bi::setsize (G->ad_cam_track, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
					}
					G->ad_cam_track.set (&qfields::origin, E (G->ad_cam_focus)->origin);
					if ((E (G->ad_cam_focus)->ad_waitmin3 <= 0.100000001f) ||
					    qveq (E (self->enemy)->origin, E (G->ad_cam_focus)->origin))
					{
						bi::setorigin (G->ad_cam_client, E (G->ad_cam_focus)->origin);
						G->ad_cam_movement = 0.0f;
					}
					else
					{
						bi::setorigin (G->ad_cam_track, E (G->ad_cam_focus)->origin);
						G->ad_cam_track.set (&qfields::angles, E (G->ad_cam_focus)->angles);
						G->ad_cam_track.set (&qfields::ad_pos4, E (G->ad_cam_focus)->origin);
						G->ad_cam_track.set (&qfields::ad_pos5, E (self->enemy)->origin);
						G->ad_cam_track.set (&qfields::ad_pos6, E (self->ad_oldenemy)->origin);
						G->ad_cam_track.set (&qfields::wait, E (G->ad_cam_focus)->ad_waitmin3);
						G->ad_cam_track.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
						G->ad_cam_track.set (&qfields::ad_attack_finished, G->time + E (G->ad_cam_track)->wait);
						G->ad_cam_track.set (&qfields::think, game::Fn (fnum::ad_camera_tracking_finish));
						QSETF (G->ad_cam_track, fld::nextthink, 531608, G->time + E (G->ad_cam_track)->wait);
						G->ad_cam_movement = 1.0f;
						G->ad_cam_bezier = 1.0f;
					}
				}
			}
			else if (QI (QCPP_SNE (E (G->ad_cam_focus)->ad_sighttarget, qstr::empty)))
			{
				self.set (&qfields::enemy, bi::find (G->world, fld::targetname, E (G->ad_cam_focus)->ad_sighttarget));
				if (self->enemy)
				{
					if (G->ad_developer > 0.0f)
					{
						bi::setmodel (G->ad_cam_track, Str (G->ad_MODEL_BROKEN));
						bi::setsize (G->ad_cam_track, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
					}
					if ((E (G->ad_cam_focus)->ad_waitmin3 <= 0.100000001f) ||
					    qveq (E (self->enemy)->origin, E (G->ad_cam_focus)->origin))
					{
						bi::setorigin (G->ad_cam_client, E (G->ad_cam_focus)->origin);
						G->ad_cam_movement = 0.0f;
					}
					else
					{
						bi::setorigin (G->ad_cam_track, E (G->ad_cam_focus)->origin);
						G->ad_cam_track.set (&qfields::angles, E (G->ad_cam_focus)->angles);
						G->ad_cam_track.set (&qfields::enemy, self->enemy);
						G->ad_cam_track.set (&qfields::pos1,
						                     E (E (G->ad_cam_track)->enemy)->origin - E (G->ad_cam_focus)->origin);
						G->ad_cam_track.set (&qfields::velocity,
						                     E (G->ad_cam_track)->pos1 * (1.0f / E (G->ad_cam_focus)->ad_waitmin3));
						G->ad_cam_track.set (&qfields::ad_attack_finished, G->time + E (G->ad_cam_focus)->ad_waitmin3);
						G->ad_cam_track.set (&qfields::think, game::Fn (fnum::ad_camera_tracking_finish));
						QSETF (G->ad_cam_track, fld::nextthink, 531676, G->time + E (G->ad_cam_focus)->ad_waitmin3);
						G->ad_cam_movement = 1.0f;
						G->ad_cam_bezier = 0.0f;
					}
				}
			}
			if (G->ad_cam_fixangle != qk::ad_CINECAM_FIXANGLE_DONE)
			{
				if (G->ad_cam_fixangle == qk::ad_CINECAM_FIXANGLE_ACTIVE)
				{
					G->ad_cam_fixangle = qk::ad_CINECAM_FIXANGLE_DONE;
				}
				if (QI (QCPP_SNE (E (G->ad_cam_focus)->ad_angletarget, qstr::empty)))
				{
					qc::ad_TargetMovedir (self, G->ad_cam_focus, 1.0f);
					if (self->ad_movetarget)
					{
						bi::vectoangles (self->movedir);
						QSETV3 (G->ad_cam_focus, fld::angles, 531695, QV (OFS_RETURN));
						if (!E (G->ad_cam_focus)->ad_cam_debugarrow && !self->ad_nodebuginfo)
						{
							qc::ad_spawn_arrow (E (G->ad_cam_focus)->origin, E (G->ad_cam_focus)->angles, 3.0f);
							G->ad_cam_focus.set (&qfields::ad_cam_debugarrow, 1.0f);
						}
						QSETF (G->ad_cam_focus, fld::angles, 531712, 0.0f - E (G->ad_cam_focus)->angles.x);
					}
					else
					{
						G->ad_cam_focus.set (&qfields::ad_focalpoint, 0.0f);
					}
				}
				G->ad_cam_angle = E (G->ad_cam_focus)->angles;
			}
			if (G->ad_cam_sequence == qk::ad_CINECAM_SEQ_FIRST)
			{
				// Move forward in seq
				G->ad_cam_sequence = qk::ad_CINECAM_SEQ_ACTIVE;
				// Hide HUD
				bi::cvar_set (qstr::viewsize, qstr::n120);
				// No crosshair
				bi::cvar_set (qstr::crosshair, qstr::n0);
				// Empty model
				bi::setmodel (G->ad_cam_client, Str (G->ad_MODEL_EMPTY));
				// reset frame
				G->ad_cam_client.set (&qfields::frame, 0.0f);
				// Remove weapon
				G->ad_cam_client.set (&qfields::weaponmodel, qstr::empty);
				G->ad_cam_client.set (&qfields::weaponframe, 0.0f);
				if (G->ad_cam_fakeplay != 0.0f)
				{
					if (self->ad_attachment)
					{
						self.set (&qfields::dest2, E (self->ad_attachment)->origin);
						self.set (&qfields::ad_dest3, E (self->ad_attachment)->angles);
					}
					else
					{
						self.set (&qfields::dest2, self->ad_pos4);
						self.set (&qfields::ad_dest3, self->finalangle);
					}
					G->ad_cam_player.set (&qfields::solid, qk::SOLID_NOT);
					G->ad_cam_player.set (&qfields::movetype, qk::MOVETYPE_NONE);
					bi::setorigin (G->ad_cam_player, self->dest2);
					bi::setmodel (G->ad_cam_player, Str (G->ad_MODEL_PLAYER));
					bi::setsize (G->ad_cam_player, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
					G->ad_cam_player.set (&qfields::angles, self->ad_dest3);
					G->ad_cam_player.set (&qfields::fixangle, 1.0f);
					G->ad_cam_player.set (&qfields::state, 1.0f);
					G->ad_cam_player.set (&qfields::frame, 12.0f);
					G->ad_cam_player.set (&qfields::ad_walkframe, 12.0f);
					G->ad_cam_player.set (&qfields::think, E (G->ad_cam_player)->ad_th_altstand);
					QSETF (G->ad_cam_player, fld::nextthink, 531784, G->time + 0.100000001f);
				}
			}
		}
		if ((G->ad_cam_sequence != qk::ad_CINECAM_SEQ_LAST) && QCPP_SNE (E (G->ad_cam_focus)->ad_target2, qstr::empty))
		{
			qc::ad_trigger_strs (Str (QI (E (G->ad_cam_focus)->ad_target2.bits ())), G->ad_cam_client);
		}
		G->ad_cam_active = qk::ad_CINECAM_FADEIN;
	}
	if (G->ad_cam_active == qk::ad_CINECAM_FADEIN)
	{
		if ((float)((int)E (G->ad_cam_focus)->spawnflags & (int)qk::ad_CINECAM_FUNC_FADEIN) != 0.0f)
		{
			// self.lip = ad_CINECAM_MAXSHIFT / (ad_cam_focus.ad_waitmin2 / ad_CINECAM_CONTIME);
			self.set (&qfields::lip, qk::ad_CINECAM_MAXSHIFT / (E (G->ad_cam_focus)->ad_waitmin2 / 0.0500000007f));
			// Fade In background
			G->ad_cam_colour = E (G->ad_cam_focus)->pos2;
			// Initial density
			self.set (&qfields::count, qk::ad_CINECAM_MAXSHIFT);
			// Fade direction
			self.set (&qfields::cnt, qk::ad_CINECAM_FADEDOWN);
			if (G->ad_cam_sequence == qk::ad_CINECAM_SEQ_LAST)
			{
				self.set (&qfields::state, qk::ad_CINECAM_EXIT);
				// Next function
			}
			else
			{
				self.set (&qfields::state, qk::ad_CINECAM_MESSAGE);
				// Start fade process
			}
			G->ad_cam_active = qk::ad_CINECAM_FADE;
		}
		else
		{
			qc::ad_camera_controller_cshift (G->ad_cam_client, E (G->ad_cam_focus)->pos2, qk::ad_CINECAM_MINSHIFT);
			if (G->ad_cam_sequence == qk::ad_CINECAM_SEQ_LAST)
			{
				G->ad_cam_active = qk::ad_CINECAM_EXIT;
			}
			else
			{
				G->ad_cam_active = qk::ad_CINECAM_MESSAGE;
			}
		}
	}
	if (G->ad_cam_active == qk::ad_CINECAM_EXIT)
	{
		G->ad_cam_client.set (&qfields::takedamage, qk::DAMAGE_AIM);
		qc::ad_camera_reset_buttons (G->ad_cam_client);
		G->ad_cam_client.set (&qfields::ad_attack_finished, G->time + 0.100000001f);
		G->ad_cam_client.set (&qfields::ad_air_finished, G->time + qk::ad_WATER_AIR);
		G->ad_cam_client.set (&qfields::flags,
		                      E (G->ad_cam_client)->flags - (float)((int)E (G->ad_cam_client)->flags & (int)qk::FL_ONGROUND));
		G->ad_cinematic_running = 0.0f;
		G->ad_cam_active = qk::ad_CINECAM_OFF;
		if (QI (QCPP_SNE (self->ad_deathtarget, qstr::empty)))
		{
			qc::ad_trigger_strs (self->ad_deathtarget, G->ad_cam_client);
		}
		G->ad_cam_client.set (&qfields::think, game::Fn (fnum::ad_player_stand1));
		G->ad_cam_client.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	if (G->ad_cam_active == qk::ad_CINECAM_FADE)
	{
		qc::ad_camera_check_skip (G->ad_cam_client);
		if (G->ad_cam_exit == qk::ad_CINECAM_SKIP_DONE)
		{
			if (self->cnt == qk::ad_CINECAM_FADEUP)
			{
				self.set (&qfields::count, qk::ad_CINECAM_MAXSHIFT);
			}
			else
			{
				self.set (&qfields::count, qk::ad_CINECAM_MINSHIFT);
			}
		}
		if (self->cnt == qk::ad_CINECAM_FADEUP)
		{
			self.set (&qfields::count, self->count + self->lip);
		}
		else
		{
			self.set (&qfields::count, self->count - self->lip);
		}
		if (self->count >= qk::ad_CINECAM_MAXSHIFT)
		{
			self.set (&qfields::count, qk::ad_CINECAM_MAXSHIFT);
			G->ad_cam_active = self->state;
		}
		else if (self->count <= qk::ad_CINECAM_MINSHIFT)
		{
			self.set (&qfields::count, qk::ad_CINECAM_MINSHIFT);
			G->ad_cam_active = self->state;
		}
		qc::ad_camera_controller_cshift (G->ad_cam_client, G->ad_cam_colour, self->count);
	}
}

// ad/ad_misc_camera.qc:774
void ad_camera_player_animate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_player_animate);
	if (!QI (self->state))
	{
		return;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe > 16.0f)
	{
		self.set (&qfields::ad_walkframe, 12.0f);
	}
	self.set (&qfields::frame, self->ad_walkframe);
	self.set (&qfields::think, game::Fn (fnum::ad_camera_player_animate));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_misc_camera.qc:788
void ad_camera_controller_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_camera_controller_setup);
	if (!G->ad_cam_control)
	{
		G->ad_cam_active = qk::ad_CINECAM_OFF;
		// Create an entity
		G->ad_cam_control = Ent (bi::spawn ().ofs ());
		// Link back to client
		G->ad_cam_control.set (&qfields::owner, self);
		G->ad_cam_control.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
		// No world interaction
		G->ad_cam_control.set (&qfields::solid, qk::SOLID_NOT);
		// Static item, no movement
		G->ad_cam_control.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (G->ad_cam_control, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setmodel (G->ad_cam_control, Str (G->ad_MODEL_EMPTY));
		bi::setsize (G->ad_cam_control, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_cam_player = Ent (bi::spawn ().ofs ());
		G->ad_cam_player.set (&qfields::state, 0.0f);
		G->ad_cam_player.set (&qfields::solid, qk::SOLID_NOT);
		G->ad_cam_player.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (G->ad_cam_player, E (G->ad_cam_control)->origin);
		bi::setmodel (G->ad_cam_player, Str (G->ad_MODEL_EMPTY));
		bi::setsize (G->ad_cam_player, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_cam_player.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->ad_cam_player.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->ad_cam_player.set (&qfields::ad_th_altstand, game::Fn (fnum::ad_camera_player_animate));
		G->ad_cam_track = Ent (bi::spawn ().ofs ());
		G->ad_cam_track.set (&qfields::owner, G->ad_cam_control);
		G->ad_cam_track.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
		G->ad_cam_track.set (&qfields::solid, qk::SOLID_NOT);
		G->ad_cam_track.set (&qfields::movetype, qk::MOVETYPE_FLY);
		bi::setorigin (G->ad_cam_track, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setmodel (G->ad_cam_track, Str (G->ad_MODEL_EMPTY));
		bi::setsize (G->ad_cam_track, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->ad_cam_track.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->ad_cam_control.set (&qfields::think, game::Fn (fnum::ad_camera_controller_think));
		// ad_cam_control.nextthink = time + ad_CINECAM_CONTIME;
		G->ad_cam_control.set (&qfields::nextthink, G->time + 0.0500000007f);
	}
}

// ad/ad_misc_camera.qc:890
void ad_misc_camera_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_use);
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, G->world);
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::enemy, G->other);
	}
	else if ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::enemy, G->ad_activator);
	}
	if (!self->enemy)
	{
		return;
	}
	if (E (self->enemy)->health < 1.0f)
	{
		return;
	}
	if (G->coop > 0.0f)
	{
		qc::ad_centerprint (self->enemy, self->ad_message2);
		qc::sound (self->enemy, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
		return;
	}
	G->ad_cam_focus = self;
	G->ad_cam_client = self->enemy;
	G->ad_cam_active = qk::ad_CINECAM_SETUP;
}

// ad/ad_misc_camera.qc:923
float ad_misc_camera_colrange (float ad_cc_value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_colrange);
	if (ad_cc_value < 0.0f)
	{
		return 0.0f;
	}
	if (ad_cc_value > qk::ad_CINECAM_MAXSHIFT)
	{
		return qk::ad_CINECAM_MAXSHIFT;
	}
	return ad_cc_value;
}

// ad/ad_misc_camera.qc:932
void ad_misc_camera_colcheck (glm::vec3 ad_cc_check)
{
	const FnFrame frame (fnum::ad_misc_camera_colcheck);
	ad_cc_check.x = qc::ad_misc_camera_colrange (ad_cc_check.x);
	ad_cc_check.y = qc::ad_misc_camera_colrange (ad_cc_check.y);
	ad_cc_check.z = qc::ad_misc_camera_colrange (ad_cc_check.z);
}

// ad/ad_misc_camera.qc:941
void ad_misc_camera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCCAM);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, Str (G->ad_MODEL_EMPTY));
	self.set (&qfields::owner, self);
	// DEF=talktalk
	if (self->sounds < 1.0f)
	{
		self.set (&qfields::sounds, 2.0f);
	}
	qc::ad_trigger_bmodel_sounds (self);
	if (self->waitmin < 0.100000001f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	if (self->ad_waitmin2 < 0.100000001f)
	{
		self.set (&qfields::ad_waitmin2, 1.0f);
	}
	qc::ad_misc_camera_colcheck (self->pos1);
	qc::ad_misc_camera_colcheck (self->pos2);
	if (self->ad_waitmin3 < 0.100000001f)
	{
		self.set (&qfields::ad_waitmin3, 2.0f);
	}
	if (QCPP_SEQ (self->ad_message2, qstr::empty))
	{
		self.set (&qfields::ad_message2, qstr::cinematics_don_t_work_in_coop);
	}
	if (QI (QCPP_SNE (self->ad_controltarget, qstr::empty)))
	{
		if (QCPP_SEQ (self->ad_angletarget, qstr::empty))
		{
			self.set (&qfields::ad_angletarget, self->target);
			self.set (&qfields::ad_focalpoint, 1.0f);
		}
	}
	if (QCPP_SEQ (self->ad_angletarget, qstr::empty) && self->ad_focalpoint)
	{
		bi::dprint (qstr::no_focalpoint_entity_defined_nl);
		self.set (&qfields::ad_focalpoint, 0.0f);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::use, game::Fn (fnum::ad_misc_camera_use));
	qc::ad_camera_controller_setup (self);
	if (QCPP_SNE (self->ad_controltarget, qstr::empty) && !self->ad_nodebuginfo)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_misc_camera_bezier_debug));
		self.set (&qfields::nextthink, G->time + 0.200000003f);
	}
}

// ad/ad_misc_camera.qc:1014
void ad_misc_camera_str (float ad_filehandle, Str ad_entkey, Str ad_entval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_str);
	if (QCPP_SEQ (ad_entval, qstr::empty))
	{
		return;
	}
	int ad_expstr = bi::ad_strcat (qstr::dquote, ad_entkey, qstr::dquote_space_dquote, ad_entval, qstr::nl_2).id ();
	bi::ad_fputs (ad_filehandle, ad_expstr);
}

// ad/ad_misc_camera.qc:1023
void ad_misc_camera_float (float ad_filehandle, Str ad_entkey, float ad_entval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_float);
	if (ad_entval == 0.0f)
	{
		return;
	}
	qc::ad_misc_camera_str (ad_filehandle, ad_entkey, Str (QI (bi::ftos (ad_entval).bits ())));
}

// ad/ad_misc_camera.qc:1030
void ad_misc_camera_vec (float ad_filehandle, Str ad_entkey, glm::vec3 ad_entval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_vec);
	F (OFS_RETURN) = qc::ad_CheckZeroVector (ad_entval);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	float t0 = bi::ftos (ad_entval.x).bits ();
	float t1 = bi::ftos (ad_entval.y).bits ();
	bi::ftos (ad_entval.z);
	int ad_expstr = bi::ad_strcat (Str (QI (t0)), qstr::space, Str (QI (t1)), qstr::space, Str (QI (F (OFS_RETURN)))).id ();
	qc::ad_misc_camera_str (ad_filehandle, ad_entkey, Str (ad_expstr));
}

// ad/ad_misc_camera.qc:1039
void ad_misc_camera_filewrite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_camera_filewrite);
	// Check for advanced engines
	if (!QI (G->ad_ext_active))
	{
		return;
	}
	// Check for Frik file system
	if (!QI (G->ad_ext_frikfile))
	{
		return;
	}
	// Check for advanced string functions
	if (!QI (G->ad_ext_ftestrings))
	{
		return;
	}
	// Check for map name
	if (QCPP_SEQ (E (G->world)->model, qstr::empty))
	{
		return;
	}
	int ad_camfile = E (G->world)->model.id ();
	float ad_camfilelen = bi::strlen (Str (ad_camfile));
	float ad_charpos = bi::strstrofs (Str (ad_camfile), qstr::slash, 0.0f);
	if (ad_charpos > 0.0f)
	{
		ad_camfile = bi::substring (Str (ad_camfile), ad_charpos + 1.0f, ad_camfilelen).id ();
	}
	ad_camfilelen = bi::strlen (Str (ad_camfile));
	ad_charpos = bi::strstrofs (Str (ad_camfile), qstr::dot, 0.0f);
	if (ad_charpos > 0.0f)
	{
		ad_camfile = bi::substring (Str (ad_camfile), 0.0f, ad_charpos).id ();
	}
	ad_camfile = bi::ad_strcat (Str (ad_camfile), qstr::cam_txt).id ();
	float ad_camfh = bi::ad_fopen (Str (ad_camfile), qk::ad_FILE_WRITE);
	int ad_cament = bi::find (G->world, fld::classname, qstr::misc_camera).ofs ();
	while (frame.turn () && ad_cament)
	{
		bi::ad_fputs (ad_camfh, qstr::nl_3.id ());
		qc::ad_misc_camera_str (ad_camfh, qstr::classname, E (ad_cament)->classname);
		qc::ad_misc_camera_vec (ad_camfh, qstr::origin, E (ad_cament)->origin);
		qc::ad_misc_camera_float (ad_camfh, qstr::spawnflags, E (ad_cament)->spawnflags);
		qc::ad_misc_camera_str (ad_camfh, qstr::targetname, E (ad_cament)->targetname);
		qc::ad_misc_camera_str (ad_camfh, qstr::target, E (ad_cament)->target);
		qc::ad_misc_camera_str (ad_camfh, qstr::angletarget, E (ad_cament)->ad_angletarget);
		qc::ad_misc_camera_vec (ad_camfh, qstr::angles, E (ad_cament)->angles);
		qc::ad_misc_camera_float (ad_camfh, qstr::focalpoint, E (ad_cament)->ad_focalpoint);
		qc::ad_misc_camera_float (ad_camfh, qstr::angleblend, E (ad_cament)->ad_angleblend);
		qc::ad_misc_camera_str (ad_camfh, qstr::target2, E (ad_cament)->ad_target2);
		qc::ad_misc_camera_str (ad_camfh, qstr::deathtarget, E (ad_cament)->ad_deathtarget);
		qc::ad_misc_camera_str (ad_camfh, qstr::modeltarget, E (ad_cament)->ad_modeltarget);
		qc::ad_misc_camera_str (ad_camfh, qstr::returntarget, E (ad_cament)->ad_returntarget);
		qc::ad_misc_camera_vec (ad_camfh, qstr::pos1, E (ad_cament)->pos1);
		qc::ad_misc_camera_vec (ad_camfh, qstr::pos2, E (ad_cament)->pos2);
		qc::ad_misc_camera_float (ad_camfh, qstr::waitmin, E (ad_cament)->waitmin);
		qc::ad_misc_camera_float (ad_camfh, qstr::waitmin2, E (ad_cament)->ad_waitmin2);
		qc::ad_misc_camera_float (ad_camfh, qstr::waitmin3, E (ad_cament)->ad_waitmin3);
		qc::ad_misc_camera_str (ad_camfh, qstr::sighttarget, E (ad_cament)->ad_sighttarget);
		qc::ad_misc_camera_str (ad_camfh, qstr::controltarget, E (ad_cament)->ad_controltarget);
		qc::ad_misc_camera_float (ad_camfh, qstr::wait, E (ad_cament)->wait);
		qc::ad_misc_camera_str (ad_camfh, qstr::message, E (ad_cament)->message);
		qc::ad_misc_camera_str (ad_camfh, qstr::message2, E (ad_cament)->ad_message2);
		qc::ad_misc_camera_float (ad_camfh, qstr::sounds, E (ad_cament)->sounds);
		qc::ad_misc_camera_str (ad_camfh, qstr::noise, E (ad_cament)->noise);
		qc::ad_misc_camera_float (ad_camfh, qstr::nodebuginfo, E (ad_cament)->ad_nodebuginfo);
		qc::ad_misc_camera_float (ad_camfh, qstr::classtype, E (ad_cament)->ad_classtype);
		qc::ad_misc_camera_float (ad_camfh, qstr::estate, E (ad_cament)->ad_estate);
		qc::ad_misc_camera_str (ad_camfh, qstr::model, E (ad_cament)->model);
		qc::ad_misc_camera_vec (ad_camfh, qstr::absmin, E (ad_cament)->absmin);
		qc::ad_misc_camera_vec (ad_camfh, qstr::absmax, E (ad_cament)->absmax);
		qc::ad_misc_camera_vec (ad_camfh, qstr::mins, E (ad_cament)->mins);
		qc::ad_misc_camera_vec (ad_camfh, qstr::maxs, E (ad_cament)->maxs);
		qc::ad_misc_camera_vec (ad_camfh, qstr::size, E (ad_cament)->size);
		qc::ad_misc_camera_str (ad_camfh, qstr::noise, E (ad_cament)->noise);
		qc::ad_misc_camera_float (ad_camfh, qstr::volume, E (ad_cament)->volume);
		bi::ad_fputs (ad_camfh, qstr::nl_4.id ());
		ad_cament = bi::find (Ent (ad_cament), fld::classname, qstr::misc_camera).ofs ();
	}
	bi::ad_fclose (ad_camfh);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
