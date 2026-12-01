// ad_misc_model.cpp -- the game code of QuakeC's ad/ad_misc_model.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_misc.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_misc_model.h"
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
constexpr int finalangle = 524;
constexpr int angles_y = 20;
constexpr int angles_x = 19;
constexpr int ad_framestart = 3544;
constexpr int skin = 31;
constexpr int ad_skinstart = 3546;
constexpr int waitmin = 537;
constexpr int ad_waitmin2 = 3087;
constexpr int ad_waitmin3 = 3088;
constexpr int origin_z = 12;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int pos1_y = 531;
constexpr int pos2_y = 534;
constexpr int finalangle_z = 526;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_misc_model_turning = 11222;
constexpr int ad_misc_model_findtarget = 11223;
constexpr int ad_misc_model_movetarget = 11224;
constexpr int ad_misc_model_loop = 11225;
constexpr int ad_misc_model_use = 11226;
constexpr int ad_misc_model_fade = 11227;
constexpr int ad_misc_model_loopreset = 11228;
constexpr int ad_misc_model_on = 11229;
constexpr int ad_misc_model_off = 11230;
constexpr int ad_misc_model_CheckRange = 11231;
constexpr int ad_misc_model_RandomRange = 11232;
constexpr int ad_misc_model = 11233;
constexpr int ad_misc_gtkmodel = 11234;
constexpr int ad_mapobject_custom = 11235;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_power_off_wav {68379}; // "ambience/power_off.wav"
constexpr game::StrImm ambience_power_on_wav {68378}; // "ambience/power_on.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm maps_ad_sepulcher_bsp {68493}; // "maps/ad_sepulcher.bsp"
constexpr game::StrImm misc_laseroff_wav {68376}; // "misc/laseroff.wav"
constexpr game::StrImm misc_laseron_wav {68377}; // "misc/laseron.wav"
constexpr game::StrImm missing_model_to_load_nl {68492}; // "......... Missing model to load\n"
constexpr game::StrImm nl {68491}; // "\n....... "
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm stuck_at {68097}; // " stuck at ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_misc_model.qc:74
float ad_misc_model_turning (float ad_curr_ang, float ad_ideal_ang, float ad_turn_speed)
{
	const FnFrame frame (fnum::ad_misc_model_turning);
	float ad_move_ang, ad_ret_ang;
	// ad_curr_ang = rint(ad_curr_ang);
	ad_curr_ang = qbi::rint (ad_curr_ang);
	// if (ad_curr_ang == 0) ad_curr_ang = 360;
	if (ad_curr_ang == 0.0f)
	{
		ad_curr_ang = 360.0f;
	}
	// ad_ideal_ang = rint(ad_ideal_ang);
	ad_ideal_ang = qbi::rint (ad_ideal_ang);
	// if (ad_ideal_ang == 0) ad_ideal_ang = 360;
	if (ad_ideal_ang == 0.0f)
	{
		ad_ideal_ang = 360.0f;
	}
	// if (ad_curr_ang == ad_ideal_ang) return ad_curr_ang;
	if (ad_curr_ang == ad_ideal_ang)
	{
		return ad_curr_ang;
	}
	// ad_move_ang = ad_ideal_ang - ad_curr_ang;
	ad_move_ang = ad_ideal_ang - ad_curr_ang;
	// if (ad_ideal_ang > ad_curr_ang) {
	if (ad_ideal_ang > ad_curr_ang)
	{
		// if (ad_move_ang >= 180) ad_move_ang = ad_move_ang - 360; }
		if (ad_move_ang >= 180.0f)
		{
			ad_move_ang = ad_move_ang - 360.0f;
		}
		// else {
		// if (ad_move_ang <= -180) ad_move_ang = ad_move_ang + 360; }
	}
	else if (ad_move_ang <= -180.0f)
	{
		ad_move_ang = ad_move_ang + 360.0f;
	}
	// if (ad_move_ang > 0) {
	if (ad_move_ang > 0.0f)
	{
		// if (ad_move_ang > ad_turn_speed) ad_move_ang = ad_turn_speed; }
		if (ad_move_ang > ad_turn_speed)
		{
			ad_move_ang = ad_turn_speed;
		}
		// else {
		// if (ad_move_ang < -ad_turn_speed) ad_move_ang = -ad_turn_speed; }
	}
	else if (ad_move_ang < (0.0f - ad_turn_speed))
	{
		ad_move_ang = 0.0f - ad_turn_speed;
	}
	// ad_ret_ang = ad_anglemod(ad_curr_ang + ad_move_ang);
	ad_ret_ang = qc::ad_anglemod (ad_curr_ang + ad_move_ang);
	// return (ad_ret_ang);
	return ad_ret_ang;
}

// ad/ad_misc_model.qc:111
void ad_misc_model_findtarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_findtarget);
	int t0;
	glm::vec3 v0;
	// if (self.target != "") {
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		// self.goalentity = find(world, targetname, self.target);
		self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->target));
		// if (self.goalentity.ad_classtype != ad_CT_PATHCORNER) self.target = "";
		if (E (self->goalentity)->ad_classtype != G->ad_PARTICLE_STYLE_BLASTBELT)
		{
			self.set (&qfields::target, qstr::empty);
			// else {
			// self.dest1 = self.goalentity.origin - self.origin;
		}
		else
		{
			v0 = E (self->goalentity)->origin - self->origin;
			self.set (&qfields::dest1, v0);
			// self.finalangle = ad_vectormod(vectoangles(self.dest1));
			self.set (&qfields::finalangle, qc::ad_vectormod (bi::vectoangles (self->dest1)));
			// self.t_length = vlen(self.dest1);
			self.set (&qfields::t_length, qbi::vlen (self->dest1));
			// self.t_width = self.ad_movespeed * self.speed;
			t0 = QI (self->ad_movespeed * self->speed);
			self.set (&qfields::t_width, QF (t0));
			// self.dest2 = (normalize(self.dest1) * self.t_length);
			v0 = qbi::normalize (self->dest1) * self->t_length;
			self.set (&qfields::dest2, v0);
			// self.ad_dest3 = self.dest2 / (self.t_length / self.t_width);
			v0 = self->dest2 * (1.0f / (self->t_length / self->t_width));
			self.set (&qfields::ad_dest3, v0);
			// self.count = 0;
			self.set (&qfields::count, 0.0f);
			// if (self.target == "") self.goalentity = world;
		}
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		self.set (&qfields::goalentity, G->world);
	}
	// };
}

// ad/ad_misc_model.qc:142
void ad_misc_model_movetarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_movetarget);
	const Ent self = game::self ();
	float t0;
	// if (self.count >= self.t_length) {
	if (self->count >= self->t_length)
	{
		// self.ad_nodebuginfo = ad_TRUE;
		self.set (&qfields::ad_nodebuginfo, G->TRUE_);
		// ad_trigger_strs(self.goalentity.ad_corner_event, self);
		qc::ad_trigger_strs (game::Str (QI (E (self->goalentity)->ad_corner_event.bits ())), G->self);
		// if (self.goalentity.ad_corner_speed > 0)
		if (E (self->goalentity)->ad_corner_speed > 0.0f)
		{
			// self.ad_movespeed = self.goalentity.ad_corner_speed;
			self.set (&qfields::ad_movespeed, E (self->goalentity)->ad_corner_speed);
		}
		// if (self.goalentity.wait < 0) self.ad_corner_pause = ad_TRUE;
		if (E (self->goalentity)->wait < 0.0f)
		{
			self.set (&qfields::ad_corner_pause, G->TRUE_);
			// else self.ad_corner_pause = ad_FALSE;
		}
		else
		{
			self.set (&qfields::ad_corner_pause, 0.0f);
			// self.target = self.goalentity.target;
		}
		self.set (&qfields::target, E (self->goalentity)->target);
		// ad_misc_model_findtarget();
		qc::ad_misc_model_findtarget (self);
		// };
		return;
	}
	// self.state = ad_STATE_ON;
	self.set (&qfields::state, G->TRUE_);
	// self.count = self.count + self.t_width;
	t0 = self->count + self->t_width;
	self.set (&qfields::count, t0);
	// self.origin = self.origin + self.ad_dest3;
	self.set (&qfields::origin, self->origin + self->ad_dest3);
	// setorigin(self, self.origin);
	bi::setorigin (G->self, self->origin);
	// if (self.ad_faceangle > 0) {
	if (self->ad_faceangle > 0.0f)
	{
		// self.angles_y = ad_misc_model_turning(self.angles_y, self.finalangle_y, self.yaw_speed);
		F (OFS_RETURN) = qc::ad_misc_model_turning (self->angles.y, self->finalangle.y, self->yaw_speed);
		QSETF (G->self, fld::angles_y, 529698, F (OFS_RETURN));
		// self.angles_x = ad_misc_model_turning(self.angles_x, self.finalangle_x, self.yaw_speed);
		F (OFS_RETURN) = qc::ad_misc_model_turning (self->angles.x, self->finalangle.x, self->yaw_speed);
		QSETF (G->self, fld::angles_x, 529704, F (OFS_RETURN));
	}
	// };
}

// ad/ad_misc_model.qc:182
void ad_misc_model_loop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_loop);
	const Ent self = game::self ();
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.pos1_z == ad_NEGATIVE && self.waitmin != 0) {
	t0 = self->pos1.z == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	if (QI (t0))
	{
		t1 = self->waitmin != 0.0f;
	}
	if (t0 && t1)
	{
		// self.frame = self.ad_framestart;
		self.set (&qfields::frame, self->ad_framestart);
		// self.ad_framestart = self.ad_framestart + self.lip;
		t0 = self->ad_framestart + self->lip;
		t1 = QF (QCPP_ADDRESS (G->self, fld::ad_framestart, 529725));
		QCPP_STOREP (QI (t1), QI (t0));
		// if (self.lip > 0 && self.ad_framestart > self.pos1_y)
		if (self->lip > 0.0f && self->ad_framestart > self->pos1.y)
		{
			// self.ad_framestart = self.pos1_x;
			self.set (&qfields::ad_framestart, self->pos1.x);
			// else if (self.lip < 0 && self.ad_framestart < self.pos1_x)
		}
		else
		{
			if (self->lip < 0.0f && self->ad_framestart < self->pos1.x)
			{
				// self.ad_framestart = self.pos1_y;
				self.set (&qfields::ad_framestart, self->pos1.y);
			}
			// if (self.ad_framestart < self.pos1_x || self.ad_framestart > self.pos1_y)
		}
		t1 = self->pos1.x;
		t0 = self->ad_framestart < t1;
		if (!QI (t0))
		{
			t1 = self->ad_framestart > self->pos1.y;
		}
		if (t0 || t1)
		{
			// self.ad_framestart = self.pos1_x;
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_framestart, 529760));
			QCPP_STOREP (QI (t1), QI (self->pos1.x));
		}
		// if (self.pos2_z == ad_NEGATIVE && self.ad_waitmin2 != 0) {
	}
	t0 = self->pos2.z == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	if (QI (t0))
	{
		t1 = self->ad_waitmin2 != 0.0f;
	}
	if (t0 && t1)
	{
		// self.skin = self.ad_skinstart;
		self.set (&qfields::skin, self->ad_skinstart);
		// self.ad_skinstart = self.ad_skinstart + self.lip;
		t0 = self->ad_skinstart + self->lip;
		t1 = QF (QCPP_ADDRESS (G->self, fld::ad_skinstart, 529775));
		QCPP_STOREP (QI (t1), QI (t0));
		// if (self.lip > 0 && self.ad_skinstart > self.pos2_y)
		if (self->lip > 0.0f && self->ad_skinstart > self->pos2.y)
		{
			// self.ad_skinstart = self.pos2_x;
			self.set (&qfields::ad_skinstart, self->pos2.x);
			// else if (self.lip < 0 && self.ad_skinstart < self.pos2_x)
		}
		else
		{
			if (self->lip < 0.0f && self->ad_skinstart < self->pos2.x)
			{
				// self.ad_skinstart = self.pos2_y;
				self.set (&qfields::ad_skinstart, self->pos2.y);
			}
			// if (self.ad_skinstart < self.pos2_x || self.ad_skinstart > self.pos2_y)
		}
		t1 = self->pos2.x;
		t0 = self->ad_skinstart < t1;
		if (!QI (t0))
		{
			t1 = self->ad_skinstart > self->pos2.y;
		}
		if (t0 || t1)
		{
			// self.ad_skinstart = self.pos2_x;
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_skinstart, 529810));
			QCPP_STOREP (QI (t1), QI (self->pos2.x));
		}
		// if (!ad_CheckZeroVector(self.ad_rotateangles) && self.ad_waitmin3 != 0) {
	}
	t0 = !qc::ad_CheckZeroVector (self->ad_rotateangles);
	if (QI (t0))
	{
		t1 = self->ad_waitmin3 != 0.0f;
	}
	if (t0 && t1)
	{
		// self.angles = self.angles + self.ad_rotateangles;
		QSETV3 (G->self, fld::angles_x, 529823, self->angles + self->ad_rotateangles);
		// self.angles = ad_vectormod(self.angles);
		QSETV (OFS_RETURN, qc::ad_vectormod (self->angles));
		QSETV3 (G->self, fld::angles_x, 529827, QV (OFS_RETURN));
	}
	// if (self.waitmin > 0) self.waitmin = self.waitmin - 1;
	if (self->waitmin > 0.0f)
	{
		t1 = QF (QCPP_ADDRESS (G->self, fld::waitmin, 529834));
		QCPP_STOREP (QI (t1), QI (self->waitmin - 1.0f));
	}
	// if (self.ad_waitmin2 > 0) self.ad_waitmin2 = self.ad_waitmin2 - 1;
	if (self->ad_waitmin2 > 0.0f)
	{
		t1 = QF (QCPP_ADDRESS (G->self, fld::ad_waitmin2, 529841));
		QCPP_STOREP (QI (t1), QI (self->ad_waitmin2 - 1.0f));
	}
	// if (self.ad_waitmin3 > 0) self.ad_waitmin3 = self.ad_waitmin3 - 1;
	if (self->ad_waitmin3 > 0.0f)
	{
		t1 = QF (QCPP_ADDRESS (G->self, fld::ad_waitmin3, 529848));
		QCPP_STOREP (QI (t1), QI (self->ad_waitmin3 - 1.0f));
	}
	// if (self.waitmin == 0 && self.ad_waitmin2 == 0 && self.ad_waitmin3 == 0)
	t0 = self->waitmin == 0.0f;
	if (QI (t0))
	{
		t1 = self->ad_waitmin2 == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->ad_waitmin3 == 0.0f;
	}
	if (t0 && t1)
	{
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.target != "" && self.ad_corner_pause == ad_FALSE) {
	t0 = QCPP_SNE (self->target, qstr::empty);
	if (QI (t0))
	{
		t1 = self->ad_corner_pause == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// if (!self.goalentity) ad_misc_model_findtarget();
		if (!self->goalentity)
		{
			qc::ad_misc_model_findtarget (self);
			// else ad_misc_model_movetarget();
		}
		else
		{
			qc::ad_misc_model_movetarget ();
			// if (self.ad_corner_pause == ad_FALSE) self.state = ad_STATE_ON;
		}
		if (self->ad_corner_pause == G->cVR_OffHand)
		{
			self.set (&qfields::state, G->TRUE_);
		}
		// if (self.state == ad_STATE_ON) {
	}
	if (self->state == G->TRUE_)
	{
		// self.think = ad_misc_model_loop;
		self.set (&qfields::think, G->ad_misc_model_loop);
		// self.nextthink = time + self.speed;
		self.set (&qfields::nextthink, G->time + self->speed);
	}
	// };
}

// ad/ad_misc_model.qc:250
void ad_misc_model_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_use);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_trigsound, t0;
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) {
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_STARTOFF);
		t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->TRUE_);
		game::self ().set (&qfields::spawnflags, t0);
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
		t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		game::self ().set (&qfields::spawnflags, t0);
		// ad_entity_state_on();
		qc::ad_entity_state_on ();
		// return;
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// ad_trigsound = ad_FALSE;
	ad_trigsound = G->cVR_OffHand;
	// self.ad_corner_pause = ad_FALSE;
	game::self ().set (&qfields::ad_corner_pause, 0.0f);
	// if (self.pos1_z == ad_NEGATIVE) {
	if (E (G->self)->pos1.z == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_frameloop == ad_MMLOOP_TOGGLE) {
		if (E (G->self)->ad_frameloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.state == ad_STATE_ON) {
			if (E (G->self)->state == G->TRUE_)
			{
				// self.waitmin = 0;
				game::self ().set (&qfields::waitmin, 0.0f);
				// if (self.noise2 != "")
				if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
				{
					// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
					qc::sound (G->self,
					           G->VR_ATT_DAGGER_,
					           game::Str (QI (E (G->self)->noise2.bits ())),
					           E (G->self)->volume,
					           G->TRUE_);
				}
				// else {
				// self.state = ad_STATE_ON; // Animation active
			}
			else
			{
				game::self ().set (&qfields::state, G->TRUE_);
				// self.waitmin = -1;  // Constant loop
				game::self ().set (&qfields::waitmin, -1.0f);
				// if (self.noise1 != "")
				if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
				{
					// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound (G->self,
					           G->VR_ATT_DAGGER_,
					           game::Str (QI (E (G->self)->noise1.bits ())),
					           E (G->self)->volume,
					           G->TRUE_);
				}
				// else if (self.ad_frameloop == ad_MMLOOP_CONSTANT) {
			}
		}
		else if (E (G->self)->ad_frameloop == G->cVR_OffHand)
		{
			// self.state = ad_STATE_ON; // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.waitmin = -1;  // Constant loop
			game::self ().set (&qfields::waitmin, -1.0f);
			// else if (self.ad_frameloop == ad_MMLOOP_TRIGGER) {
		}
		else if (E (G->self)->ad_frameloop == G->CONTENT_SOLID_)
		{
			// ad_trigsound = ad_TRUE;  // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON; // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.waitmin = 1;  // Loop once
			game::self ().set (&qfields::waitmin, 1.0f);
			// else if (self.ad_frameloop >= 1) {
		}
		else if (E (G->self)->ad_frameloop >= 1.0f)
		{
			// ad_trigsound = ad_TRUE;    // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON;   // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.waitmin = self.ad_frameloop; // Loop fixed amount
			t1 = QF (QCPP_ADDRESS (G->self, fld::waitmin, 529975));
			QCPP_STOREP (QI (t1), QI (E (G->self)->ad_frameloop));
		}
		// if (self.pos2_z == ad_NEGATIVE) {
	}
	if (E (G->self)->pos2.z == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (self.ad_skinloop == ad_MMLOOP_TOGGLE) {
		if (E (G->self)->ad_skinloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.state == ad_STATE_ON) {
			if (E (G->self)->state == G->TRUE_)
			{
				// self.ad_waitmin2 = 0;
				game::self ().set (&qfields::ad_waitmin2, 0.0f);
				// if (self.noise2 != "")
				if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
				{
					// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
					qc::sound (G->self,
					           G->VR_ATT_DAGGER_,
					           game::Str (QI (E (G->self)->noise2.bits ())),
					           E (G->self)->volume,
					           G->TRUE_);
				}
				// else {
				// self.state = ad_STATE_ON; // Animation active
			}
			else
			{
				game::self ().set (&qfields::state, G->TRUE_);
				// self.ad_waitmin2 = -1;  // Constant loop
				game::self ().set (&qfields::ad_waitmin2, -1.0f);
				// if (self.noise1 != "")
				if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
				{
					// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound (G->self,
					           G->VR_ATT_DAGGER_,
					           game::Str (QI (E (G->self)->noise1.bits ())),
					           E (G->self)->volume,
					           G->TRUE_);
				}
				// else if (self.ad_skinloop == ad_MMLOOP_CONSTANT) {
			}
		}
		else if (E (G->self)->ad_skinloop == G->cVR_OffHand)
		{
			// self.state = ad_STATE_ON; // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.ad_waitmin2 = -1;  // Constant loop
			game::self ().set (&qfields::ad_waitmin2, -1.0f);
			// else if (self.ad_skinloop == ad_MMLOOP_TRIGGER) {
		}
		else if (E (G->self)->ad_skinloop == G->CONTENT_SOLID_)
		{
			// ad_trigsound = ad_TRUE;  // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON; // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.ad_waitmin2 = 1;  // Loop once
			game::self ().set (&qfields::ad_waitmin2, 1.0f);
			// else if (self.ad_skinloop >= 1) {
		}
		else if (E (G->self)->ad_skinloop >= 1.0f)
		{
			// ad_trigsound = ad_TRUE;    // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON;   // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.ad_waitmin2 = self.ad_skinloop; // Loop fixed amount
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_waitmin2, 530036));
			QCPP_STOREP (QI (t1), QI (E (G->self)->ad_skinloop));
		}
		// else {
		// if (self.pos2_z > 0 && self.skin != self.pos2_z)
	}
	else
	{
		t0 = E (G->self)->pos2.z > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->self)->skin != E (G->self)->pos2.z;
		}
		if (t0 && t1)
		{
			// self.skin = self.pos2_z;
			t1 = QF (QCPP_ADDRESS (G->self, fld::skin, 530048));
			QCPP_STOREP (QI (t1), QI (E (G->self)->pos2.z));
		}
		// if (!ad_CheckZeroVector(self.ad_rotateangles)) {
	}
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_rotateangles);
	if (!QI (t0))
	{
		// if (self.ad_rotateloop == ad_MMLOOP_TOGGLE) {
		if (E (G->self)->ad_rotateloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			// if (self.state == ad_STATE_ON) {
			if (E (G->self)->state == G->TRUE_)
			{
				// self.ad_waitmin3 = 0;
				game::self ().set (&qfields::ad_waitmin3, 0.0f);
				// if (self.noise2 != "")
				if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
				{
					// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
					qc::sound (G->self,
					           G->VR_ATT_DAGGER_,
					           game::Str (QI (E (G->self)->noise2.bits ())),
					           E (G->self)->volume,
					           G->TRUE_);
				}
				// else {
				// self.state = ad_STATE_ON; // Animation active
			}
			else
			{
				game::self ().set (&qfields::state, G->TRUE_);
				// self.ad_waitmin3 = -1;  // Constant loop
				game::self ().set (&qfields::ad_waitmin3, -1.0f);
				// if (self.noise1 != "")
				if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
				{
					// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound (G->self,
					           G->VR_ATT_DAGGER_,
					           game::Str (QI (E (G->self)->noise1.bits ())),
					           E (G->self)->volume,
					           G->TRUE_);
				}
				// else if (self.ad_rotateloop == ad_MMLOOP_CONSTANT) {
			}
		}
		else if (E (G->self)->ad_rotateloop == G->cVR_OffHand)
		{
			// self.state = ad_STATE_ON; // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.ad_waitmin3 = -1;  // Constant loop
			game::self ().set (&qfields::ad_waitmin3, -1.0f);
			// else if (self.ad_rotateloop == ad_MMLOOP_TRIGGER) {
		}
		else if (E (G->self)->ad_rotateloop == G->CONTENT_SOLID_)
		{
			// ad_trigsound = ad_TRUE;  // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON; // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.ad_waitmin3 = 1;  // Loop once
			game::self ().set (&qfields::ad_waitmin3, 1.0f);
			// else if (self.ad_rotateloop >= 1) {
		}
		else if (E (G->self)->ad_rotateloop >= 1.0f)
		{
			// ad_trigsound = ad_TRUE;    // Check for trigger sound
			ad_trigsound = G->TRUE_;
			// self.state = ad_STATE_ON;   // Animation active
			game::self ().set (&qfields::state, G->TRUE_);
			// self.ad_waitmin3 = self.ad_rotateloop;// Loop fixed amount
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_waitmin3, 530110));
			QCPP_STOREP (QI (t1), QI (E (G->self)->ad_rotateloop));
		}
		// if (self.yaw_speed > 0 && self.state == ad_STATE_OFF)
	}
	if (E (G->self)->yaw_speed > 0.0f && E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		game::self ().set (&qfields::state, G->TRUE_);
	}
	// if (ad_trigsound == ad_TRUE && self.noise != "")
	if (ad_trigsound == G->TRUE_ && QCPP_SNE (E (G->self)->noise, qstr::empty))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, G->TRUE_);
	}
	// if (self.state == ad_STATE_ON) ad_misc_model_loop();
	if (E (G->self)->state == G->TRUE_)
	{
		qc::ad_misc_model_loop ();
	}
	// };
}

// ad/ad_misc_model.qc:404
void ad_misc_model_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_fade);
	int t1;
	// self.owner.alpha = (time - self.owner.ltime) / self.ad_alphastart;
	t1 = QI ((G->time - E (self->owner)->ltime) / self->ad_alphastart);
	self->owner.set (&qfields::alpha, QF (t1));
	// if (self.owner.alpha > 1) self.owner.alpha = 1;
	if (E (self->owner)->alpha > 1.0f)
	{
		self->owner.set (&qfields::alpha, 1.0f);
		// };
		return;
	}
	// else self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
}

// ad/ad_misc_model.qc:415
void ad_misc_model_loopreset (Ent self)
{
	const FnFrame frame (fnum::ad_misc_model_loopreset);
	// self.waitmin = self.ad_waitmin2 = self.ad_waitmin3 = 0;
	self.set (&qfields::ad_waitmin3, 0.0f);
	self.set (&qfields::ad_waitmin2, 0.0f);
	self.set (&qfields::waitmin, 0.0f);
	// };
}

// ad/ad_misc_model.qc:422
void ad_misc_model_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_on);
	float ad_checkanim, t0;
	// if (self.spawnflags & ad_MISC_MOVEMENT)
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// ad_spawn_marker(self.origin+'0 0 16', 3);
		qc::ad_spawn_marker (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), 3.0f);
	}
	// if (self.delay > 0) {
	if (E (G->self)->delay > 0.0f)
	{
		// self.think = ad_misc_model_on;
		game::self ().set (&qfields::think, G->ad_misc_model_on);
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		// self.delay = 0;
		game::self ().set (&qfields::delay, 0.0f);
		// return;
		return;
	}
	// if (self.ad_alphastart >= 1 && self.ad_attachment) {
	if ((E (G->self)->ad_alphastart >= 1.0f) && E (G->self)->ad_attachment.bits ())
	{
		// self.alpha = 0.01;  // Starting value (can't be zero)
		game::self ().set (&qfields::alpha, 0.00999999978f);
		// self.ad_attachment.think = ad_misc_model_fade;
		Ent (E (G->self)->ad_attachment).set (&qfields::think, G->ad_misc_model_fade);
		// self.ad_attachment.nextthink = time + 0.01;
		Ent (E (G->self)->ad_attachment).set (&qfields::nextthink, G->time + 0.00999999978f);
		// self.ad_attachment.ad_alphastart = self.ad_alphastart;
		Ent (E (G->self)->ad_attachment).set (&qfields::ad_alphastart, E (G->self)->ad_alphastart);
		// self.ltime = time;  // Setup local timer
		game::self ().set (&qfields::ltime, G->time);
		// self.ad_alphastart = 0; // Only ONCE
		game::self ().set (&qfields::ad_alphastart, 0.0f);
	}
	// self.ad_estate = ad_ESTATE_ON;
	game::self ().set (&qfields::ad_estate, G->TRUE_);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// if (self.spawnflags & ad_MISC_COLLISION) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.solid = ad_SOLID_BBOX;
		game::self ().set (&qfields::solid, G->VR_ATT_DAGGER_);
		// if (ad_CheckZeroVector(self.ad_bbmins)) {
		t0 = qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f;
		if (QI (t0))
		{
			// setsize (self, self.mins , self.maxs);
			bi::setsize (G->self, E (G->self)->mins, E (G->self)->maxs);
			// else setsize (self, self.ad_bbmins , self.ad_bbmaxs);
		}
		else
		{
			bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
			// else setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
	}
	else
	{
		bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// setorigin(self, self.oldorigin + self.view_ofs);
	}
	bi::setorigin (G->self, E (G->self)->oldorigin + E (G->self)->view_ofs);
	// if (self.spawnflags & ad_MISC_MOVEMENT) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_TRIGGER;
		game::self ().set (&qfields::solid, G->TRUE_);
		// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.origin_z = self.origin_z + 6;
		QSETF (G->self, fld::origin_z, 530258, E (G->self)->origin.z + 6.0f);
		// if (!droptofloor()) {
		t0 = bi::droptofloor ();
		if (!QI (t0))
		{
			// dprint ("\n\b[Model]\b "); dprint (self.mdl);
			// dprint (" stuck at ("); dprint (vtos(self.origin)); dprint (")\n");
			game::dprint (qstr::nl, E (G->self)->mdl, qstr::stuck_at, E (G->self)->origin, qstr::nl_2);
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// self.touch = ad_SUB_Null;
		game::self ().set (&qfields::touch, G->ad_SUB_Null);
		// self.oldorigin = self.origin;
		game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	}
	// ad_misc_model_loopreset();
	qc::ad_misc_model_loopreset (game::self ());
	// ad_checkanim = ad_FALSE;
	ad_checkanim = G->cVR_OffHand;
	// if (self.spawnflags & ad_MISC_MDLSETUP) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_MDLSETUP);
		t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		game::self ().set (&qfields::spawnflags, t0);
		// if (self.state == ad_STATE_ON) {
		if (E (G->self)->state == G->TRUE_)
		{
			// ad_checkanim = ad_TRUE;
			ad_checkanim = G->TRUE_;
			// if (self.ad_frameloop == ad_MMLOOP_TOGGLE) self.state = ad_STATE_OFF;
			if (E (G->self)->ad_frameloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
				// else if (self.ad_skinloop == ad_MMLOOP_TOGGLE) self.state = ad_STATE_OFF;
			}
			else if (E (G->self)->ad_skinloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
				// else if (self.ad_rotateloop == ad_MMLOOP_TOGGLE) self.state = ad_STATE_OFF;
			}
			else if (E (G->self)->ad_rotateloop == G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
			}
			// else if (self.aflag == ad_TRUE) ad_checkanim = ad_TRUE;
		}
	}
	else if (E (G->self)->aflag == G->TRUE_)
	{
		ad_checkanim = G->TRUE_;
	}
	// if (self.yaw_speed > 0) ad_checkanim = ad_TRUE;
	if (E (G->self)->yaw_speed > 0.0f)
	{
		ad_checkanim = G->TRUE_;
	}
	// if (ad_checkanim == ad_TRUE) ad_misc_model_use();
	if (ad_checkanim == G->TRUE_)
	{
		qc::ad_misc_model_use ();
		// };
		return;
	}
	// if (self.pos1_z < 0) self.frame = self.pos1_x;
	if (E (G->self)->pos1.z < 0.0f)
	{
		game::self ().set (&qfields::frame, E (G->self)->pos1.x);
		// else self.frame = self.pos1_z;
	}
	else
	{
		game::self ().set (&qfields::frame, E (G->self)->pos1.z);
		// if (self.pos2_z < 0) self.skin = self.pos2_x;
	}
	if (E (G->self)->pos2.z < 0.0f)
	{
		game::self ().set (&qfields::skin, E (G->self)->pos2.x);
		// };
		return;
	}
	// else self.skin = self.pos2_z;
	game::self ().set (&qfields::skin, E (G->self)->pos2.z);
	// };
}

// ad/ad_misc_model.qc:525
void ad_misc_model_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model_off);
	int t0;
	// self.ad_estate = ad_ESTATE_OFF;    // Switch off entity
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;     // Switch off animations
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_misc_model_loopreset();     // Reset loop counter
	qc::ad_misc_model_loopreset (self);
	// self.model = ad_string_null;    // hide bmodel surface
	self.set (&qfields::model, G->ad_string_null);
	// self.movetype = ad_MOVETYPE_NONE;   // Create baseline
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_MDLSETUP);
	t0 = QI (self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	self.set (&qfields::spawnflags, QF (t0));
	// };
}

// ad/ad_misc_model.qc:540
float ad_misc_model_CheckRange (float ad_minrange, float ad_maxrange, float ad_checker)
{
	const FnFrame frame (fnum::ad_misc_model_CheckRange);
	float ad_retrange;
	// if (ad_minrange == ad_maxrange) return ad_minrange;
	if (ad_minrange == ad_maxrange)
	{
		return ad_minrange;
	}
	// if (ad_maxrange < ad_minrange) return ad_maxrange;
	if (ad_maxrange < ad_minrange)
	{
		return ad_maxrange;
	}
	// if (ad_checker < ad_minrange) ad_retrange = ad_minrange;
	if (ad_checker < ad_minrange)
	{
		ad_retrange = ad_minrange;
		// return ad_retrange;
		return ad_retrange;
	}
	// else if (ad_checker > ad_maxrange) ad_retrange = ad_maxrange;
	if (ad_checker > ad_maxrange)
	{
		ad_retrange = ad_maxrange;
		// return ad_retrange;
		return ad_retrange;
	}
	// else ad_retrange = ad_checker;
	ad_retrange = ad_checker;
	// return ad_retrange;
	return ad_retrange;
}

// ad/ad_misc_model.qc:557
float ad_misc_model_RandomRange (float ad_minrange, float ad_maxrange)
{
	const FnFrame frame (fnum::ad_misc_model_RandomRange);
	float ad_fullrange, ad_retrange, t0;
	// if (ad_minrange == ad_maxrange) return ad_minrange;
	if (ad_minrange == ad_maxrange)
	{
		return ad_minrange;
	}
	// if (ad_maxrange < ad_minrange) return ad_maxrange;
	if (ad_maxrange < ad_minrange)
	{
		return ad_maxrange;
	}
	// ad_fullrange = ad_maxrange - ad_minrange;
	ad_fullrange = ad_maxrange - ad_minrange;
	// ad_retrange = ad_minrange + (random() * ad_fullrange);
	t0 = qbi::random () * ad_fullrange;
	ad_retrange = ad_minrange + t0;
	// ad_retrange = rint(fabs(ad_retrange));
	ad_retrange = qbi::rint (qbi::fabs (ad_retrange));
	// if (ad_retrange < ad_minrange) ad_retrange = ad_minrange;
	if (ad_retrange < ad_minrange)
	{
		ad_retrange = ad_minrange;
		// return ad_retrange;
		return ad_retrange;
	}
	// else if (ad_retrange > ad_maxrange) ad_retrange = ad_maxrange;
	if (ad_retrange > ad_maxrange)
	{
		ad_retrange = ad_maxrange;
	}
	// return ad_retrange;
	return ad_retrange;
}

// ad/ad_misc_model.qc:577
void ad_misc_model ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_model);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (!self.mdl) {
	if (QCPP_SNOT (E (G->self)->mdl))
	{
		// dprint("\b[MISCMDL]\b Missing model to load\n");
		bi::dprint (qstr::missing_model_to_load_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if (self.sounds == 0) self.sounds = 5;
	if (E (G->self)->sounds == 0.0f)
	{
		game::self ().set (&qfields::sounds, 5.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds (game::self ());
	// if (self.ad_locksounds == 1) {
	if (E (G->self)->ad_locksounds == 1.0f)
	{
		// self.noise1 = "misc/laseron.wav";
		game::self ().set (&qfields::noise1, qstr::misc_laseron_wav);
		// self.noise2 = "misc/laseroff.wav";
		game::self ().set (&qfields::noise2, qstr::misc_laseroff_wav);
		// else if (self.ad_locksounds == 2) {
	}
	else if (E (G->self)->ad_locksounds == 2.0f)
	{
		// self.noise1 = "ambience/power_on.wav";
		game::self ().set (&qfields::noise1, qstr::ambience_power_on_wav);
		// self.noise2 = "ambience/power_off.wav";
		game::self ().set (&qfields::noise2, qstr::ambience_power_off_wav);
	}
	// if (self.noise1 != "") precache_sound(self.noise1);
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	// if (self.noise2 != "") precache_sound(self.noise2);
	if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_MISCMODEL;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MISCMODEL);
	// self.ad_classgroup = ad_CG_MISCENT;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_PARTICLEEMIT);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// self.oldorigin = self.origin;  // Store for later
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// self.ad_estate = ad_ESTATE_OFF;
	game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.state == 0) self.state = ad_STATE_ON;
	if (E (G->self)->state == 0.0f)
	{
		game::self ().set (&qfields::state, G->TRUE_);
		// else self.state = ad_STATE_OFF;
	}
	else
	{
		game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
		// if (self.frame > 0) { self.pos1 = '0 0 0'; self.pos1_z = self.frame; }
	}
	if (E (G->self)->frame > 0.0f)
	{
		game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
		t1 = QCPP_ADDRESS (G->self, fld::pos1_z, 530483);
		QCPP_STOREP (t1, QI (E (G->self)->frame));
	}
	// if (self.skin > 0) { self.pos2 = '0 0 0'; self.pos2_z = self.skin; }
	if (E (G->self)->skin > 0.0f)
	{
		game::self ().set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 0.0f));
		t1 = QCPP_ADDRESS (G->self, fld::pos2_z, 530491);
		QCPP_STOREP (t1, QI (E (G->self)->skin));
	}
	// if (!ad_CheckZeroVector(self.mangle))
	t0 = QI (qc::ad_CheckZeroVector (E (G->self)->mangle));
	if (!t0)
	{
		// self.angles = self.mangle;
		QSETV3 (G->self, fld::angles_x, 530498, E (G->self)->mangle);
	}
	// if (self.angles_y < 0 || self.ideal_yaw > 0)
	t0 = QI (E (G->self)->angles.y < 0.0f);
	if (!t0)
	{
		t1 = QI (E (G->self)->ideal_yaw > 0.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// self.angles_y = rint(random()*360);
		F (OFS_RETURN) = qbi::rint (qbi::random () * 360.0f);
		QSETF (G->self, fld::angles_y, 530510, F (OFS_RETURN));
	}
	// self.mangle = self.angles;
	game::self ().set (&qfields::mangle, E (G->self)->angles);
	// if (world.model == "maps/ad_sepulcher.bsp") {
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_ad_sepulcher_bsp))
	{
		// if (ad_engine == ad_ENG_DPEXT && ad_ext_ftepart == ad_FALSE)
		if ((G->ad_engine == G->VR_ATT_DAGGER_) && (G->ad_ext_ftepart == G->cVR_OffHand))
		{
			// { remove(self); return; }
			bi::remove (G->self);
			return;
		}
		// if (ad_engine == ad_ENG_FITZ) { remove(self); return; }
		if (G->ad_engine == G->TRUE_)
		{
			bi::remove (G->self);
			return;
		}
		// if (self.spawnflags & ad_ENT_SPNSTATIC) {
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// setmodel (self, self.mdl);
		bi::setmodel (G->self, E (G->self)->mdl);
		// if (self.pos1_z < 0) self.frame = self.pos1_x;
		if (E (G->self)->pos1.z < 0.0f)
		{
			game::self ().set (&qfields::frame, E (G->self)->pos1.x);
			// else self.frame = self.pos1_z;
		}
		else
		{
			game::self ().set (&qfields::frame, E (G->self)->pos1.z);
			// if (self.pos2_z < 0) self.frame = self.pos2_x;
		}
		if (E (G->self)->pos2.z < 0.0f)
		{
			game::self ().set (&qfields::frame, E (G->self)->pos2.x);
			// else self.skin = self.pos2_z;
		}
		else
		{
			game::self ().set (&qfields::skin, E (G->self)->pos2.z);
			// makestatic(self);
		}
		bi::makestatic (G->self);
		// return;
		return;
	}
	// self.aflag = ad_FALSE;
	game::self ().set (&qfields::aflag, 0.0f);
	// if (self.pos1_x != self.pos1_y) {
	if (E (G->self)->pos1.x != E (G->self)->pos1.y)
	{
		// if (self.pos1_x > self.pos1_y) {
		if (E (G->self)->pos1.x > E (G->self)->pos1.y)
		{
			// self.ad_frame_box = self.pos1_x;
			game::self ().set (&qfields::ad_frame_box, E (G->self)->pos1.x);
			// self.pos1_x = self.pos1_y;
			QSETF (G->self, fld::pos1, 530574, E (G->self)->pos1.y);
			// self.pos1_y = self.ad_frame_box;
			QSETF (G->self, fld::pos1_y, 530577, E (G->self)->ad_frame_box);
		}
		// if (self.pos1_z == 0) {
		if (E (G->self)->pos1.z == 0.0f)
		{
			// if (self.pos1_x < 0) self.pos1_x = 0;
			if (E (G->self)->pos1.x < 0.0f)
			{
				QSETF (G->self, fld::pos1, 530585, 0.0f);
			}
			// self.pos1_z = ad_misc_model_RandomRange(self.pos1_x, self.pos1_y);
			F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos1.x, E (G->self)->pos1.y);
			QSETF (G->self, fld::pos1_z, 530590, F (OFS_RETURN));
			// else {
			// self.pos1_z = ad_NEGATIVE;
		}
		else
		{
			QSETF (G->self, fld::pos1_z, 530593, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// self.aflag = ad_TRUE;
			game::self ().set (&qfields::aflag, G->TRUE_);
			// if (self.ad_framestart == 0) self.ad_framestart = self.pos1_x;
			if (E (G->self)->ad_framestart == 0.0f)
			{
				game::self ().set (&qfields::ad_framestart, E (G->self)->pos1.x);
				// else if (self.ad_framestart < 0)
			}
			else if (E (G->self)->ad_framestart < 0.0f)
			{
				// self.ad_framestart = ad_misc_model_RandomRange(self.pos1_x, self.pos1_y);
				F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos1.x, E (G->self)->pos1.y);
				game::self ().set (&qfields::ad_framestart, F (OFS_RETURN));
				// else self.ad_framestart = ad_misc_model_CheckRange(self.pos1_x, self.pos1_y, self.ad_framestart);
			}
			else
			{
				F (OFS_RETURN) = qc::ad_misc_model_CheckRange (E (G->self)->pos1.x, E (G->self)->pos1.y, E (G->self)->ad_framestart);
				game::self ().set (&qfields::ad_framestart, F (OFS_RETURN));
				// else {
				// if (self.pos1_z < 1) self.pos1 = '0 0 0';
			}
		}
	}
	else if (E (G->self)->pos1.z < 1.0f)
	{
		game::self ().set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if (self.pos2_x != self.pos2_y) {
	if (E (G->self)->pos2.x != E (G->self)->pos2.y)
	{
		// if (self.pos2_x > self.pos2_y) {
		if (E (G->self)->pos2.x > E (G->self)->pos2.y)
		{
			// self.ad_frame_box = self.pos2_x;
			game::self ().set (&qfields::ad_frame_box, E (G->self)->pos2.x);
			// self.pos2_x = self.pos2_y;
			QSETF (G->self, fld::pos2, 530637, E (G->self)->pos2.y);
			// self.pos2_y = self.ad_frame_box;
			QSETF (G->self, fld::pos2_y, 530640, E (G->self)->ad_frame_box);
		}
		// if (self.pos2_z == 0) {
		if (E (G->self)->pos2.z == 0.0f)
		{
			// if (self.pos2_x < 0) self.pos2_x = 0;
			if (E (G->self)->pos2.x < 0.0f)
			{
				QSETF (G->self, fld::pos2, 530648, 0.0f);
			}
			// self.pos2_z = ad_misc_model_RandomRange(self.pos2_x, self.pos2_y);
			F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos2.x, E (G->self)->pos2.y);
			QSETF (G->self, fld::pos2_z, 530653, F (OFS_RETURN));
			// else {
			// self.pos2_z = ad_NEGATIVE;
		}
		else
		{
			QSETF (G->self, fld::pos2_z, 530656, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// self.aflag = ad_TRUE;
			game::self ().set (&qfields::aflag, G->TRUE_);
			// if (self.ad_skinstart == 0) self.ad_skinstart = self.pos2_x;
			if (E (G->self)->ad_skinstart == 0.0f)
			{
				game::self ().set (&qfields::ad_skinstart, E (G->self)->pos2.x);
				// else if (self.ad_skinstart < 0)
			}
			else if (E (G->self)->ad_skinstart < 0.0f)
			{
				// self.ad_skinstart = ad_misc_model_RandomRange(self.pos2_x, self.pos2_y);
				F (OFS_RETURN) = qc::ad_misc_model_RandomRange (E (G->self)->pos2.x, E (G->self)->pos2.y);
				game::self ().set (&qfields::ad_skinstart, F (OFS_RETURN));
				// else self.ad_skinstart = ad_misc_model_CheckRange(self.pos2_x, self.pos2_y, self.ad_skinstart);
			}
			else
			{
				F (OFS_RETURN) = qc::ad_misc_model_CheckRange (E (G->self)->pos2.x, E (G->self)->pos2.y, E (G->self)->ad_skinstart);
				game::self ().set (&qfields::ad_skinstart, F (OFS_RETURN));
				// else {
				// if (self.pos2_z < 1) self.pos2 = '0 0 0';
			}
		}
	}
	else if (E (G->self)->pos2.z < 1.0f)
	{
		game::self ().set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if (!ad_CheckZeroVector(self.ad_rotateangles)) self.aflag = ad_TRUE;
	t0 = QI (qc::ad_CheckZeroVector (E (G->self)->ad_rotateangles));
	if (!t0)
	{
		game::self ().set (&qfields::aflag, G->TRUE_);
	}
	// if (self.aflag == ad_TRUE) {
	if (E (G->self)->aflag == G->TRUE_)
	{
		// if (self.speed < 0.05) self.speed = 0.1;
		if (E (G->self)->speed < 0.0500000007f)
		{
			game::self ().set (&qfields::speed, 0.100000001f);
		}
		// if (self.lip <= -2) self.lip = -2;   // Randomly pick
		if (E (G->self)->lip <= -2.0f)
		{
			game::self ().set (&qfields::lip, -2.0f);
			// else if (self.lip >= 0) self.lip = ad_TRUE; // Def = forward (1)
		}
		else if (E (G->self)->lip >= 0.0f)
		{
			game::self ().set (&qfields::lip, G->TRUE_);
		}
		// if (self.lip == -2) {
		if (E (G->self)->lip == -2.0f)
		{
			// if (random() < 0.5) self.lip = ad_NEGATIVE;
			t0 = QI (qbi::random () < 0.5f);
			if (t0)
			{
				game::self ().set (&qfields::lip, G->MGH_HORDE_SQUAD_CAT_ERROR_);
				// else self.lip = ad_TRUE;
			}
			else
			{
				game::self ().set (&qfields::lip, G->TRUE_);
				// self.spawnflags = self.spawnflags | ad_MISC_MDLSETUP;
			}
		}
		game::self ().set (&qfields::spawnflags,
		                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// if (self.ad_frameloop < -2) self.ad_frameloop = ad_MMLOOP_CONSTANT;
		if (E (G->self)->ad_frameloop < -2.0f)
		{
			game::self ().set (&qfields::ad_frameloop, 0.0f);
			// else self.ad_frameloop = rint(self.ad_frameloop);
		}
		else
		{
			game::self ().set (&qfields::ad_frameloop, qbi::rint (E (G->self)->ad_frameloop));
			// if (self.ad_skinloop < -2) self.ad_skinloop = ad_MMLOOP_CONSTANT;
		}
		if (E (G->self)->ad_skinloop < -2.0f)
		{
			game::self ().set (&qfields::ad_skinloop, 0.0f);
			// else self.ad_skinloop = rint(self.ad_skinloop);
		}
		else
		{
			game::self ().set (&qfields::ad_skinloop, qbi::rint (E (G->self)->ad_skinloop));
			// if (self.ad_rotateloop < -2) self.ad_rotateloop = ad_MMLOOP_CONSTANT;
		}
		if (E (G->self)->ad_rotateloop < -2.0f)
		{
			game::self ().set (&qfields::ad_rotateloop, 0.0f);
			// else self.ad_rotateloop = rint(self.ad_rotateloop);
		}
		else
		{
			game::self ().set (&qfields::ad_rotateloop, qbi::rint (E (G->self)->ad_rotateloop));
			// self.frame = self.ad_framestart;
		}
		game::self ().set (&qfields::frame, E (G->self)->ad_framestart);
		// self.skin = self.ad_skinstart;
		game::self ().set (&qfields::skin, E (G->self)->ad_skinstart);
	}
	// if (self.target != "") {
	if (QI (QCPP_SNE (E (G->self)->target, qstr::empty)))
	{
		// if (self.yaw_speed < 1) self.yaw_speed = 15;
		if (E (G->self)->yaw_speed < 1.0f)
		{
			game::self ().set (&qfields::yaw_speed, 15.0f);
		}
		// if (self.ad_movespeed < 1) self.ad_movespeed = 50;
		if (E (G->self)->ad_movespeed < 1.0f)
		{
			game::self ().set (&qfields::ad_movespeed, 50.0f);
		}
		// self.delay = 0.1;
		game::self ().set (&qfields::delay, 0.100000001f);
		// if (self.speed < 0.05) self.speed = 0.1;
		if (E (G->self)->speed < 0.0500000007f)
		{
			game::self ().set (&qfields::speed, 0.100000001f);
		}
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MISC_MOVEMENT);
		t0 = QI (E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		game::self ().set (&qfields::spawnflags, QF (t0));
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_SPNSTATIC);
		t0 = QI (E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_));
		game::self ().set (&qfields::spawnflags, QF (t0));
		// else self.yaw_speed = 0;
	}
	else
	{
		game::self ().set (&qfields::yaw_speed, 0.0f);
		// if (self.spawnflags & ad_MISC_MOVEMENT) {
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_SPNSTATIC);
		t0 = QI (E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_));
		game::self ().set (&qfields::spawnflags, QF (t0));
		// if (self.delay <= 0) self.delay = 0.2;
		if (E (G->self)->delay <= 0.0f)
		{
			game::self ().set (&qfields::delay, 0.200000003f);
		}
		// if (self.spawnflags & ad_MISC_DROPTOFLOOR) {
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_TOSS;
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.solid = ad_SOLID_BBOX;
		game::self ().set (&qfields::solid, G->VR_ATT_DAGGER_);
		// setmodel(self, self.mdl);
		bi::setmodel (G->self, E (G->self)->mdl);
		// if (ad_CheckZeroVector(self.ad_bbmins)) {
		t0 = QI (qc::ad_CheckZeroVector (E (G->self)->ad_bbmins) != 0.0f);
		if (t0)
		{
			// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// else setsize (self, self.ad_bbmins , self.ad_bbmaxs);
		}
		else
		{
			bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
			// self.velocity = '0 0 0';
		}
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if (ad_CheckZeroVector(self.ad_facevector)) self.ad_facevector = '-90 0 0';
		t0 = QI (qc::ad_CheckZeroVector (E (G->self)->ad_facevector) != 0.0f);
		if (t0)
		{
			game::self ().set (&qfields::ad_facevector, glm::vec3 (-90.0f, 0.0f, 0.0f));
		}
		// traceline(self.origin, self.origin-'0 0 1024', ad_FALSE, self);
		bi::traceline (E (G->self)->origin, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 1024.0f), G->cVR_OffHand, G->self);
		// self.origin_z = self.origin_z + 6;
		QSETF (G->self, fld::origin_z, 530855, E (G->self)->origin.z + 6.0f);
		// droptofloor();
		bi::droptofloor ();
		// self.oldorigin = self.origin;
		game::self ().set (&qfields::oldorigin, E (G->self)->origin);
		// if (self.ad_normalangle > 0) {
		if (E (G->self)->ad_normalangle > 0.0f)
		{
			// self.finalangle = vectoangles(trace_plane_normal);
			bi::vectoangles (G->trace_plane_normal);
			QSETV3 (G->self, fld::finalangle, 530866, QV (OFS_RETURN));
			// self.finalangle_z = ad_anglemod(self.angles_y+180);
			F (OFS_RETURN) = qc::ad_anglemod (E (G->self)->angles.y + 180.0f);
			QSETF (G->self, fld::finalangle_z, 530871, F (OFS_RETURN));
			// self.finalangle_x = -self.finalangle_x;
			QSETF (G->self, fld::finalangle, 530875, 0.0f - E (G->self)->finalangle.x);
			// makevectors(self.finalangle);
			bi::makevectors (E (G->self)->finalangle);
			// self.angles = vectoangles(v_up);
			bi::vectoangles (G->v_up);
			QSETV3 (G->self, fld::angles_x, 530881, QV (OFS_RETURN));
		}
		// if (self.ad_alphastart >= 1) {
	}
	if (E (G->self)->ad_alphastart >= 1.0f)
	{
		// self.ad_attachment = spawn();
		game::self ().set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
		// self.ad_attachment.origin = self.origin;
		Ent (E (G->self)->ad_attachment).set (&qfields::origin, E (G->self)->origin);
		// self.alpha = 0.01;
		game::self ().set (&qfields::alpha, 0.00999999978f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// if (self.aflag == ad_TRUE) self.ad_estate_use = ad_misc_model_use;
	if (E (G->self)->aflag == G->TRUE_)
	{
		game::self ().set (&qfields::ad_estate_use, G->ad_misc_model_use);
	}
	// self.ad_estate_on = ad_misc_model_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_misc_model_on);
	// self.ad_estate_off = ad_misc_model_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_misc_model_off);
	// if (self.spawnflags & (ad_MISC_STARTOFF | ad_ENT_STARTOFF)) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)65.0f) != 0.0f)
	{
		qc::ad_entity_state_off ();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on ();
	// };
}

// ad/ad_misc_model.qc:854
void ad_misc_gtkmodel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_gtkmodel);
	// void() ad_misc_gtkmodel = { ad_misc_model(); };
	qc::ad_misc_model ();
}

// ad/ad_misc_model.qc:856
void ad_mapobject_custom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapobject_custom);
	// void() ad_mapobject_custom = { self.mdl = self.model; ad_misc_model(); };
	game::self ().set (&qfields::mdl, E (G->self)->model);
	qc::ad_misc_model ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_misc_model_turning ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_misc_model_turning (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_misc_model_findtarget ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_findtarget (game::self ());
	QCPP_DONEG ();
}
void ad_misc_model_movetarget ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_movetarget ();
	QCPP_DONEG ();
}
void ad_misc_model_loop ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_loop ();
	QCPP_DONEG ();
}
void ad_misc_model_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_use ();
	QCPP_DONEG ();
}
void ad_misc_model_fade ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_fade (game::self ());
	QCPP_DONEG ();
}
void ad_misc_model_loopreset ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_loopreset (game::self ());
	QCPP_DONEG ();
}
void ad_misc_model_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_on ();
	QCPP_DONEG ();
}
void ad_misc_model_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model_off (game::self ());
	QCPP_DONEG ();
}
void ad_misc_model_CheckRange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_misc_model_CheckRange (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_misc_model_RandomRange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_misc_model_RandomRange (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_misc_model ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_model ();
	QCPP_DONEG ();
}
void ad_misc_gtkmodel ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_gtkmodel ();
	QCPP_DONEG ();
}
void ad_mapobject_custom ()
{
	float* const qg = qcvm->globals;
	qc::ad_mapobject_custom ();
	QCPP_DONEG ();
}
} // namespace qct
