// ad_client_info.cpp -- the game code of QuakeC's ad/ad_client_info.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_info.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_info_null = 10437;
constexpr int ad_info_target = 10438;
constexpr int ad_info_skyroom = 10439;
constexpr int ad_info_notnull = 10440;
constexpr int ad_info_player_start = 10441;
constexpr int ad_info_player_startdev = 10442;
constexpr int ad_info_player_start2 = 10443;
constexpr int ad_info_player_coop = 10444;
constexpr int ad_info_player_deathmatch = 10445;
constexpr int ad_info_teleport_angle = 10446;
constexpr int ad_info_teleport_convert_updown = 10447;
constexpr int ad_info_teleport_destination = 10448;
constexpr int ad_info_teleportinstant_dest = 10449;
constexpr int ad_info_camera_destination = 10450;
constexpr int ad_info_intermission = 10451;
constexpr int ad_info_command_use = 10452;
constexpr int ad_info_command = 10453;
constexpr int ad_info_multispawn = 10454;
constexpr int ad_func_hordespawn = 10455;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm angletarget_is_missing_nl {67917}; // "........... angletarget is missing!\n"
constexpr game::StrImm dest_value_cannot_be_negative_nl {67922}; // "........... Dest value cannot be negative\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm message_cmd_missing_nl {67923}; // ".......... Message cmd missing!\n"
constexpr game::StrImm targetname_is_missing_nl {67921}; // "........... targetname is missing!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_info.qc:9
void ad_info_null (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_null);
	// void() ad_info_null = { remove(self); };
	bi::remove (self);
}

// ad/ad_client_info.qc:11
void ad_info_target ()
{
	const FnFrame frame (fnum::ad_info_target);
	// void() ad_info_target = {};
}

// ad/ad_client_info.qc:13
void ad_info_skyroom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skyroom);
	// void() ad_info_skyroom = { remove(self); };
	bi::remove (self);
}

// ad/ad_client_info.qc:17
void ad_info_notnull ()
{
	const FnFrame frame (fnum::ad_info_notnull);
	// void() ad_info_notnull = {};
}

// ad/ad_client_info.qc:31
void ad_info_player_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_start);
	// self.ad_classtype = ad_CT_SPAWNSP;
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNSP);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// };
}

// ad/ad_client_info.qc:48
void ad_info_player_startdev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_startdev);
	// self.ad_classtype = ad_CT_SPAWNSP;
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNSP);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// };
}

// ad/ad_client_info.qc:67
void ad_info_player_start2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_start2);
	// self.ad_classtype = ad_CT_SPAWNSP;
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNSP);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// };
}

// ad/ad_client_info.qc:85
void ad_info_player_coop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_coop);
	// self.ad_classtype = ad_CT_SPAWNCOOP;
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNCOOP);
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// };
}

// ad/ad_client_info.qc:106
void ad_info_player_deathmatch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_deathmatch);
	// self.ad_classtype = ad_CT_SPAWNDM;
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNDM);
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// };
}

// ad/ad_client_info.qc:129
void ad_info_teleport_angle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleport_angle);
	glm::vec3 v0;
	// self.ad_movetarget = find(world, targetname, self.ad_angletarget);
	self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_angletarget));
	// if (self.ad_movetarget) {
	if (self->ad_movetarget)
	{
		// if (self.ad_bsporigin) self.dest1 = ad_bmodel_origin(self);
		if (self->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::dest1, qc::ad_bmodel_origin (self));
			// else self.dest1 = self.origin;
		}
		else
		{
			self.set (&qfields::dest1, self->origin);
			// if (self.ad_movetarget.ad_bsporigin) self.dest2 = ad_bmodel_origin(self.ad_movetarget);
		}
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::dest2, qc::ad_bmodel_origin (self->ad_movetarget));
			// else self.dest2 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E (self->ad_movetarget)->origin;
			self.set (&qfields::dest2, v0);
			// self.dest1 = self.dest1 - self.view_ofs;
		}
		self.set (&qfields::dest1, self->dest1 - self->view_ofs);
		// self.movedir = normalize(self.dest2 - self.dest1);
		self.set (&qfields::movedir, qbi::normalize (self->dest2 - self->dest1));
		// self.mangle = vectoangles(self.movedir);
		self.set (&qfields::mangle, bi::vectoangles (self->movedir));
		// ad_spawn_arrow(self.dest1, self.mangle, ad_SPNMARK_YELLOW);
		qc::ad_spawn_arrow (self->dest1, self->mangle, qk::ad_SPNMARK_YELLOW);
		// };
		return;
	}
	// dprint("\b[INFO_TELE]\b angletarget is missing!\n");
	bi::dprint (qstr::angletarget_is_missing_nl);
	// if (self.ad_bsporigin) ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
	if (self->ad_bsporigin != 0.0f)
	{
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		// else ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
	}
	else
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// self.ad_angletarget = "";
	}
	self.set (&qfields::ad_angletarget, qstr::empty);
	// };
}

// ad/ad_client_info.qc:160
void ad_info_teleport_convert_updown (Ent self)
{
	const FnFrame frame (fnum::ad_info_teleport_convert_updown);
	// if (self.mangle == '0 -1 0') {
	if (qveq (self->mangle, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		// self.mangle = '270 0 0'; self.movedir = '0 0 1';
		self.set (&qfields::mangle, glm::vec3 (270.0f, 0.0f, 0.0f));
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
		// };
		return;
	}
	// else if (self.mangle == '0 -2 0') {
	if (qveq (self->mangle, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		// self.mangle = '90 0 0'; self.movedir = '0 0 -1';
		self.set (&qfields::mangle, glm::vec3 (90.0f, 0.0f, 0.0f));
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
	}
	// };
}

// ad/ad_client_info.qc:173
void ad_info_teleport_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleport_destination);
	int t0;
	// self.ad_classtype = ad_CT_MISCTELEPORT;
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCTELEPORT);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.mangle = self.angles; // Save for later
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';  // Don't need to be zero, previous code
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.view_ofs = '0 0 27'; // Z axis modifier for editor placement
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 27.0f));
	// self.origin = self.origin + self.view_ofs;
	self.set (&qfields::origin, self->origin + self->view_ofs);
	// ad_info_teleport_convert_updown();
	qc::ad_info_teleport_convert_updown (self);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[INFO_TELE]\b targetname is missing!\n");
		bi::dprint (qstr::targetname_is_missing_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// ad_entity_hide(self);
		qc::ad_entity_hide (self);
		// else if (self.ad_teledest < 0) {
	}
	else if (self->ad_teledest < 0.0f)
	{
		// dprint("\b[INFO_TELE]\b Dest value cannot be negative\n");
		bi::dprint (qstr::dest_value_cannot_be_negative_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// self.ad_teledest = 0;
		self.set (&qfields::ad_teledest, 0.0f);
	}
	// if (self.ad_angletarget != "") {
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = QI (G->time + 0.100000001f);
		t0 = QI (QF (t0) + qbi::random ());
		self.set (&qfields::nextthink, QF (t0));
		// self.think = ad_info_teleport_angle;
		self.set (&qfields::think, G->ad_info_teleport_angle);
	}
	// };
}

// ad/ad_client_info.qc:217
void ad_info_teleportinstant_dest (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleportinstant_dest);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MISCTELINSTANT;
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCTELINSTANT);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// self.mangle = self.angles; // Save for later
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';  // Zero'd to prevent bmodel twisting
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.view_ofs = '0 0 0'; // Z axis modifier for editor placement
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_info_teleport_convert_updown();
	qc::ad_info_teleport_convert_updown (self);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.mdl = self.model;  // Save model for later
	self.set (&qfields::mdl, self->model);
	// setmodel (self, self.mdl); // set size and link into world
	bi::setmodel (self, self->mdl);
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	self.set (&qfields::ad_bbmins, self->mins);
	// self.ad_bbmaxs = self.maxs;
	self.set (&qfields::ad_bbmaxs, self->maxs);
	// self.ad_bsporigin = ad_TRUE;
	self.set (&qfields::ad_bsporigin, 1.0f);
	// self.oldorigin = ad_bmodel_origin(self);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
	// setmodel(self, "");
	bi::setmodel (self, qstr::empty);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[INFO_TELE]\b targetname is missing!\n");
		bi::dprint (qstr::targetname_is_missing_nl);
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		// ad_entity_hide(self);
		qc::ad_entity_hide (self);
		// else if (self.ad_teledest < 0) {
	}
	else if (self->ad_teledest < 0.0f)
	{
		// dprint("\b[INFO_TELE]\b Dest value cannot be negative\n");
		bi::dprint (qstr::dest_value_cannot_be_negative_nl);
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		// self.ad_teledest = 0;
		self.set (&qfields::ad_teledest, 0.0f);
	}
	// if (self.ad_angletarget != "") {
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random ();
		self.set (&qfields::nextthink, t0);
		// self.think = ad_info_teleport_angle;
		self.set (&qfields::think, G->ad_info_teleport_angle);
	}
	// };
}

// ad/ad_client_info.qc:275
void ad_info_camera_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_camera_destination);
	// self.ad_classtype = ad_CT_MISCTELCAMERA;
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCTELCAMERA);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// };
}

// ad/ad_client_info.qc:298
void ad_info_intermission (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_intermission);
	int t0;
	// self.ad_classtype = ad_CT_CAMERA;
	self.set (&qfields::ad_classtype, qk::ad_CT_CAMERA);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, ad_MODEL_EMPTY);
	bi::setmodel (self, Str (G->ad_MODEL_EMPTY));
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.owner = self;
	self.set (&qfields::owner, self);
	// if (self.fog_density > 0) {
	if (self->fog_density > 0.0f)
	{
		// if (!self.speed) self.speed = 2;
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, 2.0f);
		}
		// if (self.fog_density > 1) self.fog_density = 1;
		if (self->fog_density > 1.0f)
		{
			self.set (&qfields::fog_density, 1.0f);
		}
		// if (ad_CheckZeroVector(self.ad_fog_colour)) self.ad_fog_colour = '0.1 0.1 0.1';
		t0 = QI (qc::ad_CheckZeroVector (self->ad_fog_colour) != 0.0f);
		if (!t0)
		{
			return;
		}
		self.set (&qfields::ad_fog_colour, glm::vec3 (0.100000001f, 0.100000001f, 0.100000001f));
		// };
		return;
	}
	// else self.fog_density = 0;
	self.set (&qfields::fog_density, 0.0f);
	// };
}

// ad/ad_client_info.qc:332
void ad_info_command_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command_use);
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (other.flags & ad_FL_CLIENT) self.enemy = other;
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::enemy, G->other);
		// else self.enemy = ad_client_ent;
	}
	else
	{
		self.set (&qfields::enemy, G->ad_client_ent);
		// self.ad_attack_finished = time + ad_LARGE_TIMER;
	}
	self.set (&qfields::ad_attack_finished, G->time + qk::ad_LARGE_TIMER);
	// stuffcmd(self.enemy, self.message);
	qc::stuffcmd (self->enemy, self->message);
	// };
}

// ad/ad_client_info.qc:343
void ad_info_command (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command);
	// if (self.message == "") {
	if (QCPP_SEQ (self->message, qstr::empty))
	{
		// dprint("\b[INFO_CMD]\b Message cmd missing!\n");
		bi::dprint (qstr::message_cmd_missing_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		// ad_entity_hide(self);
		qc::ad_entity_hide (self);
		// return;
		return;
	}
	// self.ad_classtype = ad_CT_CONTROL;
	self.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	// remove(self);
	bi::remove (self);
	// };
}

// ad/ad_client_info.qc:369
void ad_info_multispawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_multispawn);
	// void() ad_info_multispawn = { remove(self); }
	bi::remove (self);
}

// ad/ad_client_info.qc:370
void ad_func_hordespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_hordespawn);
	// void() ad_func_hordespawn = { ad_info_multispawn(); };
	qc::ad_info_multispawn (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_info_null ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_null (game::self ());
	QCPP_DONEG ();
}
void ad_info_target ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_target ();
	QCPP_DONEG ();
}
void ad_info_skyroom ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_skyroom (game::self ());
	QCPP_DONEG ();
}
void ad_info_notnull ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_notnull ();
	QCPP_DONEG ();
}
void ad_info_player_start ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_player_start (game::self ());
	QCPP_DONEG ();
}
void ad_info_player_startdev ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_player_startdev (game::self ());
	QCPP_DONEG ();
}
void ad_info_player_start2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_player_start2 (game::self ());
	QCPP_DONEG ();
}
void ad_info_player_coop ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_player_coop (game::self ());
	QCPP_DONEG ();
}
void ad_info_player_deathmatch ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_player_deathmatch (game::self ());
	QCPP_DONEG ();
}
void ad_info_teleport_angle ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_teleport_angle (game::self ());
	QCPP_DONEG ();
}
void ad_info_teleport_convert_updown ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_teleport_convert_updown (game::self ());
	QCPP_DONEG ();
}
void ad_info_teleport_destination ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_teleport_destination (game::self ());
	QCPP_DONEG ();
}
void ad_info_teleportinstant_dest ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_teleportinstant_dest (game::self ());
	QCPP_DONEG ();
}
void ad_info_camera_destination ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_camera_destination (game::self ());
	QCPP_DONEG ();
}
void ad_info_intermission ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_intermission (game::self ());
	QCPP_DONEG ();
}
void ad_info_command_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_command_use (game::self ());
	QCPP_DONEG ();
}
void ad_info_command ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_command (game::self ());
	QCPP_DONEG ();
}
void ad_info_multispawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_multispawn (game::self ());
	QCPP_DONEG ();
}
void ad_func_hordespawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_hordespawn (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
