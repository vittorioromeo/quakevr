// ad_client_info.cpp -- the game code of QuakeC's ad/ad_client_info.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_classtype = 3226;
constexpr int ad_estate = 3338;
constexpr int use = 43;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int movedir = 96;
constexpr int mangle = 497;
constexpr int ad_angletarget = 3525;
constexpr int angles = 19;
constexpr int view_ofs = 62;
constexpr int origin = 10;
constexpr int ad_teledest = 3236;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int mdl = 496;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bsporigin = 3191;
constexpr int oldorigin = 13;
constexpr int owner = 95;
constexpr int speed = 470;
constexpr int fog_density = 1964;
constexpr int ad_fog_colour = 3156;
constexpr int enemy = 75;
constexpr int ad_attack_finished = 3034;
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
} // namespace

namespace qc
{

// ad/ad_client_info.qc:9
void ad_info_null ()
{
	QCPP_ENTERF(10437, 2);
	// void() ad_info_null = { remove(self); };
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(491852, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:11
void ad_info_target ()
{
	QCPP_ENTERF(10438, 1);
	// void() ad_info_target = {};
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:13
void ad_info_skyroom ()
{
	QCPP_ENTERF(10439, 2);
	// void() ad_info_skyroom = { remove(self); };
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(491856, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:17
void ad_info_notnull ()
{
	QCPP_ENTERF(10440, 1);
	// void() ad_info_notnull = {};
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:31
void ad_info_player_start ()
{
	QCPP_ENTERF(10441, 5);
	// self.ad_classtype = ad_CT_SPAWNSP;
	QSETF(G->self, fld::ad_classtype, 491859, G->VR_SHOVE_MINSPEED_);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 491861, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:48
void ad_info_player_startdev ()
{
	QCPP_ENTERF(10442, 5);
	// self.ad_classtype = ad_CT_SPAWNSP;
	QSETF(G->self, fld::ad_classtype, 491864, G->VR_SHOVE_MINSPEED_);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 491866, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:67
void ad_info_player_start2 ()
{
	QCPP_ENTERF(10443, 5);
	// self.ad_classtype = ad_CT_SPAWNSP;
	QSETF(G->self, fld::ad_classtype, 491869, G->VR_SHOVE_MINSPEED_);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 491871, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:85
void ad_info_player_coop ()
{
	QCPP_ENTERF(10444, 6);
	// self.ad_classtype = ad_CT_SPAWNCOOP;
	QSETF(G->self, fld::ad_classtype, 491874, G->BOT_PARRY_NEAR_);
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 491880, G->VR_ATT_DAGGER_);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		QSETF(G->self, fld::ad_estate, 491883, G->TRUE_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 491888, G->ad_entity_state_use);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:106
void ad_info_player_deathmatch ()
{
	QCPP_ENTERF(10445, 6);
	// self.ad_classtype = ad_CT_SPAWNDM;
	QSETF(G->self, fld::ad_classtype, 491891, G->TOOCLOSE_CHARMER_DISTANCE_);
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) self.ad_estate = ad_ESTATE_OFF;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 491897, G->VR_ATT_DAGGER_);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		QSETF(G->self, fld::ad_estate, 491900, G->TRUE_);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 491905, G->ad_entity_state_use);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:129
void ad_info_teleport_angle ()
{
	QCPP_ENTERF(10446, 4);
	glm::vec3 v0;
	// self.ad_movetarget = find(world, targetname, self.ad_angletarget);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_angletarget));
	QSETI(G->self, fld::ad_movetarget, 491912, I(OFS_RETURN));
	// if (self.ad_movetarget) {
	if (E(G->self)->ad_movetarget)
	{
		// if (self.ad_bsporigin) self.dest1 = ad_bmodel_origin(self);
		if (E(G->self)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
			QSETV3(G->self, fld::dest1, 491921, QV(OFS_RETURN));
			// else self.dest1 = self.origin;
		}
		else
		{
			QSETV3(G->self, fld::dest1, 491925, E(G->self)->origin);
			// if (self.ad_movetarget.ad_bsporigin) self.dest2 = ad_bmodel_origin(self.ad_movetarget);
		}
		if (E(E(G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_movetarget))));
			QSETV3(G->self, fld::dest2, 491933, QV(OFS_RETURN));
			// else self.dest2 = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E(E(G->self)->ad_movetarget)->origin;
			QSETV3(G->self, fld::dest2, 491938, v0);
			// self.dest1 = self.dest1 - self.view_ofs;
		}
		QSETV3(G->self, fld::dest1, 491943, E(G->self)->dest1 - E(G->self)->view_ofs);
		// self.movedir = normalize(self.dest2 - self.dest1);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->dest2 - E(G->self)->dest1));
		QSETV3(G->self, fld::movedir, 491949, QV(OFS_RETURN));
		// self.mangle = vectoangles(self.movedir);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(G->self, fld::mangle, 491953, QV(OFS_RETURN));
		// ad_spawn_arrow(self.dest1, self.mangle, ad_SPNMARK_YELLOW);
		qc::ad_spawn_arrow(E(G->self)->dest1, E(G->self)->mangle, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// dprint("\b[INFO_TELE]\b angletarget is missing!\n");
	QBUILTIN(qb::dprint, QSTR(67917, "........... angletarget is missing!\n"));
	// if (self.ad_bsporigin) ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
	if (E(G->self)->ad_bsporigin != 0.0f)
	{
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// else ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
	}
	else
	{
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// self.ad_angletarget = "";
	}
	QSETI(G->self, fld::ad_angletarget, 491972, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:160
void ad_info_teleport_convert_updown ()
{
	QCPP_ENTERF(10447, 3);
	// if (self.mangle == '0 -1 0') {
	if (qveq(E(G->self)->mangle, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		// self.mangle = '270 0 0'; self.movedir = '0 0 1';
		QSETV3(G->self, fld::mangle, 491978, glm::vec3(270.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::movedir, 491980, glm::vec3(0.0f, 0.0f, 1.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.mangle == '0 -2 0') {
	if (qveq(E(G->self)->mangle, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		// self.mangle = '90 0 0'; self.movedir = '0 0 -1';
		QSETV3(G->self, fld::mangle, 491986, glm::vec3(90.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::movedir, 491988, glm::vec3(0.0f, 0.0f, -1.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:173
void ad_info_teleport_destination ()
{
	QCPP_ENTERF(10448, 17);
	int t0;
	// self.ad_classtype = ad_CT_MISCTELEPORT;
	QSETF(G->self, fld::ad_classtype, 491991, G->ad_CT_MISCTELEPORT);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 491993, G->TRUE_);
	// self.mangle = self.angles; // Save for later
	QSETV3(G->self, fld::mangle, 491996, E(G->self)->angles);
	// self.angles = '0 0 0';  // Don't need to be zero, previous code
	QSETV3(G->self, fld::angles, 491998, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs = '0 0 27'; // Z axis modifier for editor placement
	QSETV3(G->self, fld::view_ofs, 492000, glm::vec3(0.0f, 0.0f, 27.0f));
	// self.origin = self.origin + self.view_ofs;
	QSETV3(G->self, fld::origin, 492005, E(G->self)->origin + E(G->self)->view_ofs);
	// ad_info_teleport_convert_updown();
	qc::ad_info_teleport_convert_updown();
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[INFO_TELE]\b targetname is missing!\n");
		QBUILTIN(qb::dprint, QSTR(67921, "........... targetname is missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// else if (self.ad_teledest < 0) {
	}
	else if (E(G->self)->ad_teledest < 0.0f)
	{
		// dprint("\b[INFO_TELE]\b Dest value cannot be negative\n");
		QBUILTIN(qb::dprint, QSTR(67922, "........... Dest value cannot be negative\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// self.ad_teledest = 0;
		QSETF(G->self, fld::ad_teledest, 492027, 0.0f);
	}
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = QI(G->time + 0.100000001f);
		t0 = QI(QF(t0) + qbi::random());
		QSETF(G->self, fld::nextthink, 492035, QF(t0));
		// self.think = ad_info_teleport_angle;
		QSETI(G->self, fld::think, 492037, G->ad_info_teleport_angle);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:217
void ad_info_teleportinstant_dest ()
{
	QCPP_ENTERF(10449, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MISCTELINSTANT;
	QSETF(G->self, fld::ad_classtype, 492044, G->ad_CT_MISCTELINSTANT);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 492046, G->TRUE_);
	// self.mangle = self.angles; // Save for later
	QSETV3(G->self, fld::mangle, 492049, E(G->self)->angles);
	// self.angles = '0 0 0';  // Zero'd to prevent bmodel twisting
	QSETV3(G->self, fld::angles, 492051, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs = '0 0 0'; // Z axis modifier for editor placement
	QSETV3(G->self, fld::view_ofs, 492053, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_info_teleport_convert_updown();
	qc::ad_info_teleport_convert_updown();
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 492056, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 492058, 0.0f);
	// self.mdl = self.model;  // Save model for later
	QSETI(G->self, fld::mdl, 492061, E(G->self)->model);
	// setmodel (self, self.mdl); // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	QSETV3(G->self, fld::ad_bbmins, 492067, E(G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	QSETV3(G->self, fld::ad_bbmaxs, 492070, E(G->self)->maxs);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 492072, G->TRUE_);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 492076, QV(OFS_RETURN));
	// setmodel(self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[INFO_TELE]\b targetname is missing!\n");
		QBUILTIN(qb::dprint, QSTR(67921, "........... targetname is missing!\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// else if (self.ad_teledest < 0) {
	}
	else if (E(G->self)->ad_teledest < 0.0f)
	{
		// dprint("\b[INFO_TELE]\b Dest value cannot be negative\n");
		QBUILTIN(qb::dprint, QSTR(67922, "........... Dest value cannot be negative\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// self.ad_teledest = 0;
		QSETF(G->self, fld::ad_teledest, 492104, 0.0f);
	}
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		// self.nextthink = time + 0.1 + random();
		t0 = G->time + 0.100000001f;
		t0 = t0 + qbi::random();
		QSETF(G->self, fld::nextthink, 492112, t0);
		// self.think = ad_info_teleport_angle;
		QSETI(G->self, fld::think, 492114, G->ad_info_teleport_angle);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:275
void ad_info_camera_destination ()
{
	QCPP_ENTERF(10450, 5);
	// self.ad_classtype = ad_CT_MISCTELCAMERA;
	QSETF(G->self, fld::ad_classtype, 492117, G->ad_CT_MISCTELCAMERA);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 492119, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:298
void ad_info_intermission ()
{
	QCPP_ENTERF(10451, 8);
	int t0;
	// self.ad_classtype = ad_CT_CAMERA;
	QSETF(G->self, fld::ad_classtype, 492122, G->ad_SPEED_ROCSTEERDIS);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 492124, G->TRUE_);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 492130, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 492132, 0.0f);
	// setmodel(self, ad_MODEL_EMPTY);
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_EMPTY);
	// self.view_ofs = '0 0 0';
	QSETV3(G->self, fld::view_ofs, 492137, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.owner = self;
	QSETI(G->self, fld::owner, 492139, G->self);
	// if (self.fog_density > 0) {
	if (E(G->self)->fog_density > 0.0f)
	{
		// if (!self.speed) self.speed = 2;
		if (!QI(E(G->self)->speed))
		{
			QSETF(G->self, fld::speed, 492146, 2.0f);
		}
		// if (self.fog_density > 1) self.fog_density = 1;
		if (E(G->self)->fog_density > 1.0f)
		{
			QSETF(G->self, fld::fog_density, 492151, 1.0f);
		}
		// if (ad_CheckZeroVector(self.ad_fog_colour)) self.ad_fog_colour = '0.1 0.1 0.1';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_fog_colour) != 0.0f);
		if (!t0) goto s492162;
		QSETV3(G->self, fld::ad_fog_colour, 492157, glm::vec3(0.100000001f, 0.100000001f, 0.100000001f));
		// };
		QCPP_LEAVE(); return;
	}
	// else self.fog_density = 0;
	QSETF(G->self, fld::fog_density, 492160, 0.0f);
	// };
s492162:
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:332
void ad_info_command_use ()
{
	QCPP_ENTERF(10452, 3);
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.flags & ad_FL_CLIENT) self.enemy = other;
	if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::enemy, 492171, G->other);
		// else self.enemy = ad_client_ent;
	}
	else
	{
		QSETI(G->self, fld::enemy, 492174, G->ad_client_ent);
		// self.ad_attack_finished = time + ad_LARGE_TIMER;
	}
	QSETF(G->self, fld::ad_attack_finished, 492177, G->time + G->ad_LARGE_TIMER);
	// stuffcmd(self.enemy, self.message);
	qc::stuffcmd(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->message)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:343
void ad_info_command ()
{
	QCPP_ENTERF(10453, 3);
	// if (self.message == "") {
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		// dprint("\b[INFO_CMD]\b Message cmd missing!\n");
		QBUILTIN(qb::dprint, QSTR(67923, ".......... Message cmd missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_CONTROL;
	QSETF(G->self, fld::ad_classtype, 492194, G->MIN_CHARMER_DISTANCE_);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:369
void ad_info_multispawn ()
{
	QCPP_ENTERF(10454, 2);
	// void() ad_info_multispawn = { remove(self); }
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(492200, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// ad/ad_client_info.qc:370
void ad_func_hordespawn ()
{
	QCPP_ENTERF(10455, 1);
	// void() ad_func_hordespawn = { ad_info_multispawn(); };
	QCPP_CALL(492202, 0, qct::ad_info_multispawn);
	QCPP_LEAVE(); return;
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
