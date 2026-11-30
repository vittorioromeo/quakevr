// ad_client_info.cpp -- the game code of QuakeC's ad/ad_client_info.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_client_info.qc:9
void ad_info_null ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_null, 2);
	// void() ad_info_null = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(491852, 1, 14); // remove
}

// ad/ad_client_info.qc:11
void ad_info_target ()
{
	const FnFrame frame (fnum::ad_info_target, 1);
	// void() ad_info_target = {};
}

// ad/ad_client_info.qc:13
void ad_info_skyroom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_skyroom, 2);
	// void() ad_info_skyroom = { remove(self); };
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(491856, 1, 14); // remove
}

// ad/ad_client_info.qc:17
void ad_info_notnull ()
{
	const FnFrame frame (fnum::ad_info_notnull, 1);
	// void() ad_info_notnull = {};
}

// ad/ad_client_info.qc:31
void ad_info_player_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_start, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_SPAWNSP;
	self.set (&qfields::ad_classtype, G->VR_SHOVE_MINSPEED_);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_client_info.qc:48
void ad_info_player_startdev ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_startdev, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_SPAWNSP;
	self.set (&qfields::ad_classtype, G->VR_SHOVE_MINSPEED_);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_client_info.qc:67
void ad_info_player_start2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_start2, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_SPAWNSP;
	self.set (&qfields::ad_classtype, G->VR_SHOVE_MINSPEED_);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_client_info.qc:85
void ad_info_player_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_coop, 6);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_SPAWNCOOP;
	self.set (&qfields::ad_classtype, G->BOT_PARRY_NEAR_);
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		self.set (&qfields::ad_estate, G->TRUE_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// };
}

// ad/ad_client_info.qc:106
void ad_info_player_deathmatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_player_deathmatch, 6);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_SPAWNDM;
	self.set (&qfields::ad_classtype, G->TOOCLOSE_CHARMER_DISTANCE_);
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		self.set (&qfields::ad_estate, G->TRUE_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// };
}

// ad/ad_client_info.qc:129
void ad_info_teleport_angle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleport_angle, 4);
	const Ent self = game::self ();
	glm::vec3 v0;
	// self.ad_movetarget = find(world, targetname, self.ad_angletarget);
	QBUILTIN(qb::find, G->world, fld::targetname, self->ad_angletarget.bits ());
	self.set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
	// if (self.ad_movetarget) {
	if (self->ad_movetarget)
	{
		// if (self.ad_bsporigin) self.dest1 = ad_bmodel_origin(self);
		if (self->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
			self.set (&qfields::dest1, QV(OFS_RETURN));
			// else self.dest1 = self.origin;
		}
		else
		{
			self.set (&qfields::dest1, self->origin);
			// if (self.ad_movetarget.ad_bsporigin) self.dest2 = ad_bmodel_origin(self.ad_movetarget);
		}
		if (E(self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(self->ad_movetarget.bits ())));
			self.set (&qfields::dest2, QV(OFS_RETURN));
			// else self.dest2 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E(self->ad_movetarget)->origin;
			self.set (&qfields::dest2, v0);
			// self.dest1 = self.dest1 - self.view_ofs;
		}
		self.set (&qfields::dest1, self->dest1 - self->view_ofs);
		// self.movedir = normalize(self.dest2 - self.dest1);
		QSETV(OFS_RETURN, qbi::normalize(self->dest2 - self->dest1));
		self.set (&qfields::movedir, QV(OFS_RETURN));
		// self.mangle = vectoangles(self.movedir);
		QBUILTIN(qb::vectoangles, self->movedir);
		self.set (&qfields::mangle, QV(OFS_RETURN));
		// ad_spawn_arrow(self.dest1, self.mangle, ad_SPNMARK_YELLOW);
		qc::ad_spawn_arrow(self->dest1, self->mangle, G->cVR_OffHand);
		// };
		return;
	}
	// dprint("\b[INFO_TELE]\b angletarget is missing!\n");
	QBUILTIN(qb::dprint, QSTR(67917, "........... angletarget is missing!\n"));
	// if (self.ad_bsporigin) ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
	if (self->ad_bsporigin != 0.0f)
	{
		qc::ad_spawn_marker(self->oldorigin, G->cVR_OffHand);
		// else ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
	}
	else
	{
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// self.ad_angletarget = "";
	}
	self.set (&qfields::ad_angletarget, game::Str (QSTR(53425, "")));
	// };
}

// ad/ad_client_info.qc:160
void ad_info_teleport_convert_updown ()
{
	const FnFrame frame (fnum::ad_info_teleport_convert_updown, 3);
	const Ent self = game::self ();
	// if (self.mangle == '0 -1 0') {
	if (qveq(self->mangle, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		// self.mangle = '270 0 0'; self.movedir = '0 0 1';
		self.set (&qfields::mangle, glm::vec3(270.0f, 0.0f, 0.0f));
		self.set (&qfields::movedir, glm::vec3(0.0f, 0.0f, 1.0f));
		// };
		return;
	}
	// else if (self.mangle == '0 -2 0') {
	if (qveq(self->mangle, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		// self.mangle = '90 0 0'; self.movedir = '0 0 -1';
		self.set (&qfields::mangle, glm::vec3(90.0f, 0.0f, 0.0f));
		self.set (&qfields::movedir, glm::vec3(0.0f, 0.0f, -1.0f));
	}
	// };
}

// ad/ad_client_info.qc:173
void ad_info_teleport_destination ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleport_destination, 17);
	const Ent self = game::self ();
	int t0;
	// self.ad_classtype = ad_CT_MISCTELEPORT;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCTELEPORT);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.mangle = self.angles; // Save for later
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';  // Don't need to be zero, previous code
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs = '0 0 27'; // Z axis modifier for editor placement
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 27.0f));
	// self.origin = self.origin + self.view_ofs;
	self.set (&qfields::origin, self->origin + self->view_ofs);
	// ad_info_teleport_convert_updown();
	qc::ad_info_teleport_convert_updown();
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[INFO_TELE]\b targetname is missing!\n");
		QBUILTIN(qb::dprint, QSTR(67921, "........... targetname is missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// else if (self.ad_teledest < 0) {
	}
	else if (self->ad_teledest < 0.0f)
	{
		// dprint("\b[INFO_TELE]\b Dest value cannot be negative\n");
		QBUILTIN(qb::dprint, QSTR(67922, "........... Dest value cannot be negative\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// self.ad_teledest = 0;
		self.set (&qfields::ad_teledest, 0.0f);
	}
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(self->ad_angletarget, QSTR(53425, ""))))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = QI(G->time + 0.100000001f);
		t0 = QI(QF(t0) + qbi::random());
		self.set (&qfields::nextthink, QF(t0));
		// self.think = ad_info_teleport_angle;
		self.set (&qfields::think, G->ad_info_teleport_angle);
	}
	// };
}

// ad/ad_client_info.qc:217
void ad_info_teleportinstant_dest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_teleportinstant_dest, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MISCTELINSTANT;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCTELINSTANT);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.mangle = self.angles; // Save for later
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';  // Zero'd to prevent bmodel twisting
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs = '0 0 0'; // Z axis modifier for editor placement
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_info_teleport_convert_updown();
	qc::ad_info_teleport_convert_updown();
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.mdl = self.model;  // Save model for later
	self.set (&qfields::mdl, self->model);
	// setmodel (self, self.mdl); // set size and link into world
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	self.set (&qfields::ad_bbmins, self->mins);
	// self.ad_bbmaxs = self.maxs;
	self.set (&qfields::ad_bbmaxs, self->maxs);
	// self.ad_bsporigin = ad_TRUE;
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
	self.set (&qfields::oldorigin, QV(OFS_RETURN));
	// setmodel(self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[INFO_TELE]\b targetname is missing!\n");
		QBUILTIN(qb::dprint, QSTR(67921, "........... targetname is missing!\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// else if (self.ad_teledest < 0) {
	}
	else if (self->ad_teledest < 0.0f)
	{
		// dprint("\b[INFO_TELE]\b Dest value cannot be negative\n");
		QBUILTIN(qb::dprint, QSTR(67922, "........... Dest value cannot be negative\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->oldorigin, G->cVR_OffHand);
		// self.ad_teledest = 0;
		self.set (&qfields::ad_teledest, 0.0f);
	}
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(self->ad_angletarget, QSTR(53425, ""))))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random();
		self.set (&qfields::nextthink, t0);
		// self.think = ad_info_teleport_angle;
		self.set (&qfields::think, G->ad_info_teleport_angle);
	}
	// };
}

// ad/ad_client_info.qc:275
void ad_info_camera_destination ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_camera_destination, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_MISCTELCAMERA;
	self.set (&qfields::ad_classtype, G->ad_CT_MISCTELCAMERA);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_client_info.qc:298
void ad_info_intermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_intermission, 8);
	const Ent self = game::self ();
	int t0;
	// self.ad_classtype = ad_CT_CAMERA;
	self.set (&qfields::ad_classtype, G->ad_SPEED_ROCSTEERDIS);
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
	// self.view_ofs = '0 0 0';
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.owner = self;
	self.set (&qfields::owner, G->self);
	// if (self.fog_density > 0) {
	if (self->fog_density > 0.0f)
	{
		// if (!self.speed) self.speed = 2;
		if (!QI(self->speed))
		{
			self.set (&qfields::speed, 2.0f);
		}
		// if (self.fog_density > 1) self.fog_density = 1;
		if (self->fog_density > 1.0f)
		{
			self.set (&qfields::fog_density, 1.0f);
		}
		// if (ad_CheckZeroVector(self.ad_fog_colour)) self.ad_fog_colour = '0.1 0.1 0.1';
		t0 = QI(qc::ad_CheckZeroVector(self->ad_fog_colour) != 0.0f);
		if (!t0) goto s492162;
		self.set (&qfields::ad_fog_colour, glm::vec3(0.100000001f, 0.100000001f, 0.100000001f));
		// };
		return;
	}
	// else self.fog_density = 0;
	self.set (&qfields::fog_density, 0.0f);
	// };
s492162:
}

// ad/ad_client_info.qc:332
void ad_info_command_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command_use, 3);
	const Ent self = game::self ();
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (other.flags & ad_FL_CLIENT) self.enemy = other;
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::enemy, G->other);
		// else self.enemy = ad_client_ent;
	}
	else
	{
		self.set (&qfields::enemy, G->ad_client_ent);
		// self.ad_attack_finished = time + ad_LARGE_TIMER;
	}
	self.set (&qfields::ad_attack_finished, G->time + G->ad_LARGE_TIMER);
	// stuffcmd(self.enemy, self.message);
	qc::stuffcmd(QI(self->enemy.bits ()), QI(self->message.bits ()));
	// };
}

// ad/ad_client_info.qc:343
void ad_info_command ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command, 3);
	const Ent self = game::self ();
	// if (self.message == "") {
	if (QCPP_SEQ(self->message, QSTR(53425, "")))
	{
		// dprint("\b[INFO_CMD]\b Message cmd missing!\n");
		QBUILTIN(qb::dprint, QSTR(67923, ".......... Message cmd missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// self.ad_classtype = ad_CT_CONTROL;
	self.set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// ad/ad_client_info.qc:369
void ad_info_multispawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_multispawn, 2);
	// void() ad_info_multispawn = { remove(self); }
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(492200, 1, 14); // remove
}

// ad/ad_client_info.qc:370
void ad_func_hordespawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_hordespawn, 1);
	// void() ad_func_hordespawn = { ad_info_multispawn(); };
	QCPP_CALL(492202, 0, qct::ad_info_multispawn);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_info_null ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_null ();
	QCPP_DONEG();
}
void ad_info_target ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_target ();
	QCPP_DONEG();
}
void ad_info_skyroom ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_skyroom ();
	QCPP_DONEG();
}
void ad_info_notnull ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_notnull ();
	QCPP_DONEG();
}
void ad_info_player_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_player_start ();
	QCPP_DONEG();
}
void ad_info_player_startdev ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_player_startdev ();
	QCPP_DONEG();
}
void ad_info_player_start2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_player_start2 ();
	QCPP_DONEG();
}
void ad_info_player_coop ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_player_coop ();
	QCPP_DONEG();
}
void ad_info_player_deathmatch ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_player_deathmatch ();
	QCPP_DONEG();
}
void ad_info_teleport_angle ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_teleport_angle ();
	QCPP_DONEG();
}
void ad_info_teleport_convert_updown ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_teleport_convert_updown ();
	QCPP_DONEG();
}
void ad_info_teleport_destination ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_teleport_destination ();
	QCPP_DONEG();
}
void ad_info_teleportinstant_dest ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_teleportinstant_dest ();
	QCPP_DONEG();
}
void ad_info_camera_destination ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_camera_destination ();
	QCPP_DONEG();
}
void ad_info_intermission ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_intermission ();
	QCPP_DONEG();
}
void ad_info_command_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_command_use ();
	QCPP_DONEG();
}
void ad_info_command ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_command ();
	QCPP_DONEG();
}
void ad_info_multispawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_multispawn ();
	QCPP_DONEG();
}
void ad_func_hordespawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_hordespawn ();
	QCPP_DONEG();
}
} // namespace qct
