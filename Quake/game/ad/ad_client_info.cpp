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
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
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
constexpr int ad_entity_state_use = 9790;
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
	bi::remove (self);
}

// ad/ad_client_info.qc:11
void ad_info_target ()
{
	const FnFrame frame (fnum::ad_info_target);
}

// ad/ad_client_info.qc:13
void ad_info_skyroom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skyroom);
	bi::remove (self);
}

// ad/ad_client_info.qc:17
void ad_info_notnull ()
{
	const FnFrame frame (fnum::ad_info_notnull);
}

// ad/ad_client_info.qc:31
void ad_info_player_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_start);
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNSP);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_client_info.qc:48
void ad_info_player_startdev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_startdev);
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNSP);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_client_info.qc:67
void ad_info_player_start2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_start2);
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNSP);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_client_info.qc:85
void ad_info_player_coop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_coop);
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNCOOP);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
	else
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
}

// ad/ad_client_info.qc:106
void ad_info_player_deathmatch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_deathmatch);
	self.set (&qfields::ad_classtype, qk::ad_CT_SPAWNDM);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_DELAY) != 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
	else
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
}

// ad/ad_client_info.qc:129
void ad_info_teleport_angle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleport_angle);
	self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_angletarget));
	if (self->ad_movetarget)
	{
		if (self->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::dest1, qc::ad_bmodel_origin (self));
		}
		else
		{
			self.set (&qfields::dest1, self->origin);
		}
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			self.set (&qfields::dest2, qc::ad_bmodel_origin (self->ad_movetarget));
		}
		else
		{
			glm::vec3 v0 = E (self->ad_movetarget)->origin;
			self.set (&qfields::dest2, v0);
		}
		self.set (&qfields::dest1, self->dest1 - self->view_ofs);
		self.set (&qfields::movedir, qbi::normalize (self->dest2 - self->dest1));
		self.set (&qfields::mangle, bi::vectoangles (self->movedir));
		qc::ad_spawn_arrow (self->dest1, self->mangle, qk::ad_SPNMARK_YELLOW);
		return;
	}
	bi::dprint (qstr::angletarget_is_missing_nl);
	if (self->ad_bsporigin != 0.0f)
	{
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
	}
	else
	{
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
	}
	self.set (&qfields::ad_angletarget, qstr::empty);
}

// ad/ad_client_info.qc:160
void ad_info_teleport_convert_updown (Ent self)
{
	const FnFrame frame (fnum::ad_info_teleport_convert_updown);
	if (qveq (self->mangle, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::mangle, glm::vec3 (270.0f, 0.0f, 0.0f));
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
		return;
	}
	if (qveq (self->mangle, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::mangle, glm::vec3 (90.0f, 0.0f, 0.0f));
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
	}
}

// ad/ad_client_info.qc:173
void ad_info_teleport_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleport_destination);
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCTELEPORT);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// Save for later
	self.set (&qfields::mangle, self->angles);
	// Don't need to be zero, previous code
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Z axis modifier for editor placement
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 27.0f));
	self.set (&qfields::origin, self->origin + self->view_ofs);
	qc::ad_info_teleport_convert_updown (self);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_is_missing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
	}
	else if (self->ad_teledest < 0.0f)
	{
		bi::dprint (qstr::dest_value_cannot_be_negative_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::ad_teledest, 0.0f);
	}
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_info_teleport_angle));
	}
}

// ad/ad_client_info.qc:217
void ad_info_teleportinstant_dest (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleportinstant_dest);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCTELINSTANT);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// Save for later
	self.set (&qfields::mangle, self->angles);
	// Zero'd to prevent bmodel twisting
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Z axis modifier for editor placement
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::ad_info_teleport_convert_updown (self);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Save model for later
	self.set (&qfields::mdl, self->model);
	// set size and link into world
	bi::setmodel (self, self->mdl);
	// Save bmodel bounds for later
	self.set (&qfields::ad_bbmins, self->mins);
	self.set (&qfields::ad_bbmaxs, self->maxs);
	self.set (&qfields::ad_bsporigin, 1.0f);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
	bi::setmodel (self, qstr::empty);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_is_missing_nl);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
	}
	else if (self->ad_teledest < 0.0f)
	{
		bi::dprint (qstr::dest_value_cannot_be_negative_nl);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::ad_teledest, 0.0f);
	}
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		self.set (&qfields::nextthink, (G->time + 0.100000001f) + qbi::random ());
		self.set (&qfields::think, game::Fn (fnum::ad_info_teleport_angle));
	}
}

// ad/ad_client_info.qc:275
void ad_info_camera_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_camera_destination);
	self.set (&qfields::ad_classtype, qk::ad_CT_MISCTELCAMERA);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// ad/ad_client_info.qc:298
void ad_info_intermission (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_intermission);
	self.set (&qfields::ad_classtype, qk::ad_CT_CAMERA);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, Str (G->ad_MODEL_EMPTY));
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::owner, self);
	if (self->fog_density > 0.0f)
	{
		if (!QI (self->speed))
		{
			self.set (&qfields::speed, 2.0f);
		}
		if (self->fog_density > 1.0f)
		{
			self.set (&qfields::fog_density, 1.0f);
		}
		if (!(qc::ad_CheckZeroVector (self->ad_fog_colour) != 0.0f))
		{
			return;
		}
		self.set (&qfields::ad_fog_colour, glm::vec3 (0.100000001f, 0.100000001f, 0.100000001f));
		return;
	}
	self.set (&qfields::fog_density, 0.0f);
}

// ad/ad_client_info.qc:332
void ad_info_command_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command_use);
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		self.set (&qfields::enemy, G->other);
	}
	else
	{
		self.set (&qfields::enemy, G->ad_client_ent);
	}
	self.set (&qfields::ad_attack_finished, G->time + qk::ad_LARGE_TIMER);
	qc::stuffcmd (self->enemy, self->message);
}

// ad/ad_client_info.qc:343
void ad_info_command (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command);
	if (QCPP_SEQ (self->message, qstr::empty))
	{
		bi::dprint (qstr::message_cmd_missing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	bi::remove (self);
}

// ad/ad_client_info.qc:369
void ad_info_multispawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_multispawn);
	bi::remove (self);
}

// ad/ad_client_info.qc:370
void ad_func_hordespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_hordespawn);
	qc::ad_info_multispawn (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
