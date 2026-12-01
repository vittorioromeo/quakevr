// ad_func_trains.cpp -- the game code of QuakeC's ad/ad_func_trains.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func_trains.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_direction = 3305;
constexpr int goalentity = 88;
constexpr int target = 90;
constexpr int targetname = 91;
constexpr int ad_finaldest = 3068;
constexpr int ad_movetarget = 3064;
constexpr int movedir = 96;
constexpr int movedir_y = 97;
constexpr int movedir_z = 98;
constexpr int finalangle = 524;
constexpr int spawnflags = 89;
constexpr int ad_dest0 = 3052;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_train_stop = 11105;
constexpr int ad_func_train_origin = 11106;
constexpr int ad_func_train_pause = 11107;
constexpr int ad_func_train_next = 11108;
constexpr int ad_func_train_resume = 11109;
constexpr int ad_func_train_use = 11110;
constexpr int ad_func_train_touch = 11111;
constexpr int ad_func_train_startcorner = 11112;
constexpr int ad_func_train_bmodel_on = 11113;
constexpr int ad_func_train_on = 11114;
constexpr int ad_func_train_off = 11115;
constexpr int ad_func_train_disable = 11116;
constexpr int ad_func_train_reset = 11117;
constexpr int ad_func_train_blocked = 11118;
constexpr int ad_func_train_setup = 11119;
constexpr int ad_func_train = 11120;
constexpr int ad_train_wait = 11121;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_be_bmodel_and_model_nl {68424}; // "............ Cannot be bmodel AND model!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm going_nowhere_without_target_nl {68428}; // "............ going nowhere without target!\n"
constexpr game::StrImm maps_e2m7_bsp {68425}; // "maps/e2m7.bsp"
constexpr game::StrImm maps_e3m3_bsp {68426}; // "maps/e3m3.bsp"
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm plats_train1_wav {56768}; // "plats/train1.wav"
constexpr game::StrImm plats_train2_wav {56767}; // "plats/train2.wav"
constexpr game::StrImm start_on_off_both_active_nl {68427}; // "............ Start on + off both active!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_trains.qc:46
void ad_func_train_stop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_stop);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if ( self.sounds > 0 && self.noise != "" )
	t0 = self->sounds > 0.0f;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (self->noise, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
	}
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_func_trains.qc:56
glm::vec3 ad_func_train_origin (Ent self, Ent ad_targ)
{
	const FnFrame frame (fnum::ad_func_train_origin);
	glm::vec3 ad_org;
	// if (self.ad_bsporigin) ad_org = ad_targ.origin - self.mins;
	if (self->ad_bsporigin != 0.0f)
	{
		ad_org = E (ad_targ)->origin - self->mins;
		// return ad_org;
		return ad_org;
	}
	// else ad_org = ad_targ.origin;
	ad_org = E (ad_targ)->origin;
	// return ad_org;
	return ad_org;
}

// ad/ad_func_trains.qc:65
void ad_func_train_pause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_pause);
	float t0;
	int t1;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E (G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (self.ad_faceangle > 0) self.angles = self.finalangle;
	if (E (G->self)->ad_faceangle > 0.0f)
	{
		game::self ().set (&qfields::angles, E (G->self)->finalangle);
	}
	// self.wait = self.ad_movetarget.wait;
	game::self ().set (&qfields::wait, E (E (G->self)->ad_movetarget)->wait);
	// self.delay = self.ad_movetarget.delay;
	game::self ().set (&qfields::delay, E (E (G->self)->ad_movetarget)->delay);
	// if (self.ad_movetarget.ad_corner_event)
	if (E (E (G->self)->ad_movetarget)->ad_corner_event.id ())
	{
		// ad_trigger_strs(self.ad_movetarget.ad_corner_event, self);
		qc::ad_trigger_strs (game::Str (QI (E (E (G->self)->ad_movetarget)->ad_corner_event.bits ())), G->self);
	}
	// if (self.ad_movetarget.spawnflags & ad_PATHC_DEADEND ||
	t0 = (float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		// self.ad_movetarget.spawnflags & ad_PATHC_REVERSE) {
		t1 = QI ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (t0 || QF (t1))
	{
		// self.ad_direction = 1 - self.ad_direction;
		t1 = QCPP_ADDRESS (G->self, fld::ad_direction, 524525);
		QCPP_STOREP (t1, QI (1.0f - E (G->self)->ad_direction));
	}
	// if (!self.ad_bsporigin) self.ltime = time;
	if (!QI (E (G->self)->ad_bsporigin))
	{
		game::self ().set (&qfields::ltime, G->time);
	}
	// if (self.state == ad_STATE_OFF || self.wait < 0) ad_func_train_stop();
	t0 = E (G->self)->state == G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->wait < 0.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_func_train_stop (game::self ());
		// };
		return;
	}
	// else if (self.ad_movetarget.spawnflags & ad_PATHC_NOPAUSE) self.ad_estate_fire();
	if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_fire);
		// };
		return;
	}
	// if (self.wait > 0 ) {
	if (E (G->self)->wait > 0.0f)
	{
		// self.nextthink = self.ltime + self.wait + (self.delay * random());
		t0 = E (G->self)->ltime + E (G->self)->wait;
		t1 = QI (E (G->self)->delay);
		t1 = QI (QF (t1) * qbi::random ());
		t0 = t0 + QF (t1);
		game::self ().set (&qfields::nextthink, t0);
		// if ( self.sounds > 0 ) sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		if (E (G->self)->sounds > 0.0f)
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, G->TRUE_);
		}
		// self.velocity = self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// else self.nextthink = self.ltime + 0.1;
	}
	else
	{
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
		// self.think = self.ad_estate_fire;
	}
	game::self ().set (&qfields::think, E (G->self)->ad_estate_fire);
	// };
}

// ad/ad_func_trains.qc:121
void ad_func_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_next);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.ad_estate & ad_ESTATE_DISABLE) ad_func_train_stop();
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_func_train_stop (game::self ());
		// else if (self.ad_estate & ad_ESTATE_OFF) return;
	}
	else
	{
		if ((float)((int)E (G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			return;
		}
		// else if (self.state == ad_STATE_OFF) return;
		if (E (G->self)->state == G->VR_ATT_DAGGER_)
		{
			return;
		}
		// if ( self.ad_movetarget.spawnflags & ad_PATHC_TARGET2) {
	}
	if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_movetarget.spawnflags & ad_PATHC_EXACT) {
		if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// if (self.ad_movetarget.state == ad_STATE_ROUTE2) {
			if (E (E (G->self)->ad_movetarget)->state == G->VR_ATT_DAGGER_)
			{
				// self.goalentity = self.ad_movetarget.ad_movetarget2;
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524613);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget2);
				// self.ad_direction = 0;
				game::self ().set (&qfields::ad_direction, 0.0f);
				// else if (self.ad_movetarget.state == ad_STATE_ROUTE3) {
			}
			else if (E (E (G->self)->ad_movetarget)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.goalentity = self.ad_movetarget.ad_movetarget3;
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524624);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget3);
				// self.ad_direction = 1;
				game::self ().set (&qfields::ad_direction, 1.0f);
				// else {
				// self.goalentity = self.ad_movetarget.ad_movetarget;
			}
			else
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524631);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
				// self.ad_direction = 0;
				game::self ().set (&qfields::ad_direction, 0.0f);
				// else {
				// if (self.ad_direction) {
			}
		}
		else if (E (G->self)->ad_direction != 0.0f)
		{
			// self.goalentity = self.ad_movetarget.ad_movetarget3;
			t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524641);
			QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget3);
			// if (random() < 0.5) {
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				// self.ad_direction = 0;
				game::self ().set (&qfields::ad_direction, 0.0f);
				// if (self.ad_movelast == self.ad_movetarget.ad_movetarget)
				if (E (G->self)->ad_movelast == E (E (G->self)->ad_movetarget)->ad_movetarget)
				{
					// self.goalentity = self.ad_movetarget.ad_movetarget2;
					t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524655);
					QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget2);
					// else if (self.ad_movelast == self.ad_movetarget.ad_movetarget2)
				}
				else
				{
					t1 = E (E (G->self)->ad_movetarget)->ad_movetarget2.ofs ();
					if (E (G->self)->ad_movelast.ofs () == t1)
					{
						// self.goalentity = self.ad_movetarget.ad_movetarget;
						t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524665);
						QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
					}
					// else {
					// self.goalentity = self.ad_movetarget.ad_movetarget;
				}
			}
		}
		else
		{
			t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524670);
			QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
			// if (random() < 0.5) self.goalentity = self.ad_movetarget.ad_movetarget2;
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524677);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget2);
			}
			// else {
			// if (self.ad_direction) {
		}
	}
	else
	{
		if (E (G->self)->ad_direction != 0.0f)
		{
			// if (self.ad_movetarget.spawnflags & ad_PATHC_BACKLINK)
			if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// self.goalentity = self.ad_movetarget.ad_movetarget3;
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524690);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget3);
				// else {
				goto s524758;
			}
			// self.ad_oldenemy = find (world, target, self.ad_movetarget.targetname);
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					goto s524758;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.goalentity = self.ad_oldenemy;
					t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524707);
					QCPP_STOREP (t1, E (G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					game::self ().set (&qfields::ad_oldenemy, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, target, self.ad_movetarget.targetname);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			}
			// }
		}
		// if (self.ad_movetarget.spawnflags & ad_PATHC_TARGET1)
		if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// self.goalentity = self.ad_movetarget.ad_movetarget;
			t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524728);
			QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
			// else {
			// self.ad_oldenemy = find (world, targetname, self.ad_movetarget.target);
		}
		else
		{
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					break;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.goalentity = self.ad_oldenemy;
					t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524745);
					QCPP_STOREP (t1, E (G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					game::self ().set (&qfields::ad_oldenemy, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, targetname, self.ad_movetarget.target);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			}
			// }
			// if (!self.goalentity) ad_func_train_stop();
		}
	}
s524758:
	if (!E (G->self)->goalentity)
	{
		qc::ad_func_train_stop (game::self ());
		// };
		return;
	}
	// if ( self.sounds > 0 && self.noise1 != "") sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	t0 = E (G->self)->sounds > 0.0f;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->self)->noise1, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, G->TRUE_);
	}
	// self.ad_finaldest = ad_func_train_origin(self.goalentity);
	QSETV (OFS_RETURN, qc::ad_func_train_origin (game::self (), Ent (QI (E (G->self)->goalentity.bits ()))));
	QSETV3 (G->self, fld::ad_finaldest, 524777, QV (OFS_RETURN));
	// if (self.ad_movetarget.speed > 0) self.distance = self.ad_movetarget.speed;
	if (E (E (G->self)->ad_movetarget)->speed > 0.0f)
	{
		game::self ().set (&qfields::distance, E (E (G->self)->ad_movetarget)->speed);
		// else self.distance = self.speed;
	}
	else
	{
		game::self ().set (&qfields::distance, E (G->self)->speed);
		// self.ad_movelast = self.ad_movetarget;
	}
	game::self ().set (&qfields::ad_movelast, E (G->self)->ad_movetarget);
	// self.ad_movetarget = self.goalentity;
	t1 = QCPP_ADDRESS (G->self, fld::ad_movetarget, 524795);
	QCPP_STOREP (t1, E (G->self)->goalentity);
	// if (self.ad_classtype == ad_CT_SAWBLADE) {
	if (E (G->self)->ad_classtype == G->ad_CT_SAWBLADE)
	{
		// self.movedir = normalize(self.ad_movetarget.origin - self.ad_movelast.origin);
		v0 = E (E (G->self)->ad_movetarget)->origin;
		QSETV (OFS_RETURN, qbi::normalize (v0 - E (E (G->self)->ad_movelast)->origin));
		QSETV3 (G->self, fld::movedir, 524806, QV (OFS_RETURN));
		// self.movedir_x = rint(self.movedir_x);
		F (OFS_RETURN) = qbi::rint (E (G->self)->movedir.x);
		QSETF (G->self, fld::movedir, 524810, F (OFS_RETURN));
		// self.movedir_y = rint(self.movedir_y);
		F (OFS_RETURN) = qbi::rint (E (G->self)->movedir.y);
		QSETF (G->self, fld::movedir_y, 524814, F (OFS_RETURN));
		// self.movedir_z = rint(self.movedir_z);
		F (OFS_RETURN) = qbi::rint (E (G->self)->movedir.z);
		QSETF (G->self, fld::movedir_z, 524818, F (OFS_RETURN));
		// if (self.movedir_x > 0 || self.movedir_y > 0 || self.movedir_z > 0)
		t0 = E (G->self)->movedir.x > 0.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->movedir.y > 0.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->movedir.z > 0.0f);
		}
		if (t0 || QF (t1))
		{
			// self.avelocity = -self.v_angle;
			game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f) - E (G->self)->v_angle);
			// else self.avelocity = self.v_angle;
		}
		else
		{
			game::self ().set (&qfields::avelocity, E (G->self)->v_angle);
			// if (!self.ad_bsporigin) self.ltime = time;
		}
	}
	if (!QI (E (G->self)->ad_bsporigin))
	{
		game::self ().set (&qfields::ltime, G->time);
	}
	// if (self.ad_faceangle > 0) {
	if (E (G->self)->ad_faceangle > 0.0f)
	{
		// self.ad_facetarget = world;
		game::self ().set (&qfields::ad_facetarget, G->world);
		// if (self.ad_direction) {
		if (E (G->self)->ad_direction != 0.0f)
		{
			// if (self.ad_movetarget.spawnflags & ad_PATHC_BACKLINK)
			if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// self.ad_facetarget = self.ad_movetarget.ad_movetarget3;
				game::self ().set (&qfields::ad_facetarget, E (E (G->self)->ad_movetarget)->ad_movetarget3);
				// else {
				goto s524926;
			}
			// self.ad_oldenemy = find (world, target, self.ad_movetarget.targetname);
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					goto s524926;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.ad_facetarget = self.ad_oldenemy;
					game::self ().set (&qfields::ad_facetarget, E (G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					game::self ().set (&qfields::ad_oldenemy, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, target, self.ad_movetarget.targetname);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			}
			// }
		}
		// if (self.ad_movetarget.spawnflags & ad_PATHC_TARGET1)
		if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// self.ad_facetarget = self.ad_movetarget.ad_movetarget;
			game::self ().set (&qfields::ad_facetarget, E (E (G->self)->ad_movetarget)->ad_movetarget);
			// else {
			// self.ad_oldenemy = find (world, targetname, self.ad_movetarget.target);
		}
		else
		{
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			// while(self.ad_oldenemy) {
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					break;
				// if (self.ad_oldenemy.ad_classtype == ad_CT_PATHCORNER) {
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
				{
					// self.ad_facetarget = self.ad_oldenemy;
					game::self ().set (&qfields::ad_facetarget, E (G->self)->ad_oldenemy);
					// self.ad_oldenemy = world;
					game::self ().set (&qfields::ad_oldenemy, G->world);
					// else self.ad_oldenemy = find(self.ad_oldenemy, targetname, self.ad_movetarget.target);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			}
			// }
			// if (self.ad_facetarget) {
		}
	s524926:
		if (E (G->self)->ad_facetarget)
		{
			// self.ad_facevector = self.ad_facetarget.origin - self.ad_movetarget.origin;
			v0 = E (E (G->self)->ad_facetarget)->origin;
			v0 = v0 - E (E (G->self)->ad_movetarget)->origin;
			game::self ().set (&qfields::ad_facevector, v0);
			// self.finalangle = vectoangles(self.ad_facevector);
			bi::vectoangles (E (G->self)->ad_facevector);
			QSETV3 (G->self, fld::finalangle, 524937, QV (OFS_RETURN));
			// else {
			// self.ad_facevector = self.ad_movetarget.origin - self.origin;
		}
		else
		{
			v0 = E (E (G->self)->ad_movetarget)->origin - E (G->self)->origin;
			game::self ().set (&qfields::ad_facevector, v0);
			// self.finalangle = vectoangles(self.ad_facevector);
			bi::vectoangles (E (G->self)->ad_facevector);
			QSETV3 (G->self, fld::finalangle, 524948, QV (OFS_RETURN));
			// if (self.ad_movetarget.spawnflags & ad_PATHC_INSTANT) {
		}
	}
	if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// setorigin (self, self.ad_finaldest);
		bi::setorigin (G->self, E (G->self)->ad_finaldest);
		// ad_func_train_pause();
		qc::ad_func_train_pause ();
		// };
		return;
	}
	// ad_SUB_CalcMove (self.ad_finaldest, self.distance, ad_func_train_pause);
	qc::ad_SUB_CalcMove (game::self (), E (G->self)->ad_finaldest, E (G->self)->distance, G->ad_func_train_pause);
	// };
}

// ad/ad_func_trains.qc:336
void ad_func_train_resume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_resume);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_pc_dist;
	int t0;
	// if (self.goalentity.ad_classtype != ad_CT_PATHCORNER) self.ad_estate_fire();
	if (E (E (G->self)->goalentity)->ad_classtype != G->ad_PARTICLE_STYLE_BLASTBELT)
	{
		QCALLD (E (G->self)->ad_estate_fire);
	}
	// ad_pc_dist = fabs(vlen(self.ad_finaldest - self.origin));
	ad_pc_dist = qbi::fabs (qbi::vlen (E (G->self)->ad_finaldest - E (G->self)->origin));
	// if (ad_pc_dist > 0) {
	if (ad_pc_dist > 0.0f)
	{
		// if ( self.sounds > 0) sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
		if (E (G->self)->sounds > 0.0f)
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, G->TRUE_);
		}
		// if (self.ad_classtype == ad_CT_SAWBLADE) {
		if (E (G->self)->ad_classtype == G->ad_CT_SAWBLADE)
		{
			// if (self.movedir_x > 0 || self.movedir_y > 0 || self.movedir_z > 0)
			t0 = QI (E (G->self)->movedir.x > 0.0f);
			if (!t0)
			{
				t1 = E (G->self)->movedir.y > 0.0f;
			}
			t0 = QI (QF (t0) || t1);
			if (!t0)
			{
				t1 = E (G->self)->movedir.z > 0.0f;
			}
			if (QF (t0) || t1)
			{
				// self.avelocity = -self.v_angle;
				game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f) - E (G->self)->v_angle);
				// else self.avelocity = self.v_angle;
			}
			else
			{
				game::self ().set (&qfields::avelocity, E (G->self)->v_angle);
				// if (self.distance < 1) self.distance = self.speed;
			}
		}
		if (E (G->self)->distance < 1.0f)
		{
			game::self ().set (&qfields::distance, E (G->self)->speed);
		}
		// if (!self.ad_bsporigin) self.ltime = time;
		if (!QI (E (G->self)->ad_bsporigin))
		{
			game::self ().set (&qfields::ltime, G->time);
		}
		// ad_SUB_CalcMove (self.ad_finaldest, self.distance, ad_func_train_pause);
		qc::ad_SUB_CalcMove (game::self (), E (G->self)->ad_finaldest, E (G->self)->distance, G->ad_func_train_pause);
		// };
		return;
	}
	// else self.ad_estate_fire();
	QCALLD (E (G->self)->ad_estate_fire);
	// };
}

// ad/ad_func_trains.qc:363
void ad_func_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_use);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (!self.ad_movestart) return;
	if (!E (G->self)->ad_movestart)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		game::self ().set (&qfields::state, G->TRUE_);
		// self.ad_estate_fire();
		QCALLD (E (G->self)->ad_estate_fire);
	}
	// };
}

// ad/ad_func_trains.qc:379
void ad_func_train_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_touch);
	// if (self.ad_estate & ad_ESTATE_OFF) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// if (other.health < 1 || other.takedamage == ad_DAMAGE_NO) return;
	if (E (G->other)->health < 1.0f || E (G->other)->takedamage == G->cVR_OffHand)
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_finished = time + 0.5;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	// if (other.flags & ad_FL_MONSTER)
	if ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_T_Damage (other, self, self, other.max_health + 100, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->other)->max_health + 100.0f, G->TRUE_);
		// else
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->TRUE_);
		// ad_SpawnMeatSpray ( other, other, 250);
	}
	qc::ad_SpawnMeatSpray (G->other, G->other, 250.0f);
	// };
}

// ad/ad_func_trains.qc:399
void ad_func_train_startcorner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_startcorner);
	const Ent self = game::self ();
	// if (!self.ad_movestart) self.ad_movestart = find(world, targetname, self.target);
	if (!self->ad_movestart)
	{
		self.set (&qfields::ad_movestart, bi::find (G->world, fld::targetname, self->target));
	}
	// if (self.ad_movestart) {
	if (self->ad_movestart)
	{
		// self.ad_finaldest = ad_func_train_origin(self.ad_movestart);
		self.set (&qfields::ad_finaldest, qc::ad_func_train_origin (self, self->ad_movestart));
		// setorigin (self, self.ad_finaldest);
		bi::setorigin (G->self, self->ad_finaldest);
		// self.ad_movetarget = self.ad_movestart;
		self.set (&qfields::ad_movetarget, self->ad_movestart);
		// if (self.ad_direction) self.ad_movelast = self.ad_movestart.ad_movetarget;
		if (self->ad_direction != 0.0f)
		{
			self.set (&qfields::ad_movelast, E (self->ad_movestart)->ad_movetarget);
			// else self.ad_movelast = self.ad_movestart.ad_movetarget3;
		}
		else
		{
			self.set (&qfields::ad_movelast, E (self->ad_movestart)->ad_movetarget3);
			// if (!self.ad_movelast) self.ad_movelast = self.ad_movestart;
		}
		if (!self->ad_movelast)
		{
			self.set (&qfields::ad_movelast, self->ad_movestart);
		}
		// if (self.ad_movetarget.ad_corner_event)
		if (!E (self->ad_movetarget)->ad_corner_event.id ())
		{
			return;
		}
		// ad_trigger_strs(self.ad_movetarget.ad_corner_event, self);
		qc::ad_trigger_strs (game::Str (QI (E (self->ad_movetarget)->ad_corner_event.bits ())), G->self);
		// };
		return;
	}
	// setorigin (self, self.ad_dest0);
	bi::setorigin (G->self, self->ad_dest0);
	// self.ad_movetarget = self.ad_movelast = self;
	self.set (&qfields::ad_movelast, G->self);
	self.set (&qfields::ad_movetarget, G->self);
	// };
}

// ad/ad_func_trains.qc:430
void ad_func_train_bmodel_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_bmodel_on);
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_TRAIN_NONSOLID) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_PUSH;   // Bmodel interaction
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = ad_SOLID_TRIGGER;    // No blocking collision
		self.set (&qfields::solid, G->TRUE_);
		// else if (self.spawnflags & ad_TRAIN_MODEL) {
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_NOCLIP;  // Free movement
		self.set (&qfields::movetype, G->FL_CLIENT_);
		// if (self.spawnflags & ad_TRAIN_TOUCH)  // Check for touch damage
		if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// self.solid = ad_SOLID_TRIGGER;
			self.set (&qfields::solid, G->TRUE_);
			// else self.solid = ad_SOLID_NOT;   // No world interaction
		}
		else
		{
			self.set (&qfields::solid, 0.0f);
			// else {
			// self.movetype = ad_MOVETYPE_PUSH;   // Bmodel interaction
		}
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;     // blocking collision
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.ad_estate = ad_ESTATE_ON;     // Switch on entity
	}
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.state = ad_STATE_ON;      // Start train functions
	self.set (&qfields::state, G->TRUE_);
	// setmodel (self, self.mdl);     // Show bmodel/model
	bi::setmodel (self, self->mdl);
	// setsize (self, self.mins , self.maxs);  // Use defined size above
	bi::setsize (self, self->mins, self->maxs);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM); // Stop any sound
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// self.velocity = self.avelocity = '0 0 0'; // reset velocity/rotation
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_func_trains.qc:462
void ad_func_train_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_on);
	// ad_func_train_bmodel_on();
	qc::ad_func_train_bmodel_on (game::self ());
	// self.ad_estate_fire();
	QCALLD (E (G->self)->ad_estate_fire);
	// }
}

// ad/ad_func_trains.qc:469
void ad_func_train_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_off);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;   // Switch off entity
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;    // Stop train functions
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;  // Switch off movement
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;    // No world interaction
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");    // Remove any bmodel/model
	bi::setmodel (self, qstr::empty);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM); // Stop any sound
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_EMPTY), 1.0f, G->TRUE_);
	// setorigin(self, self.ad_finaldest); // Instantly move to final destionation
	bi::setorigin (self, self->ad_finaldest);
	// self.velocity = self.avelocity = '0 0 0'; // reset velocity/rotation
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.think = ad_SUB_Null;    // Stop any future thinking
	self.set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_func_trains.qc:486
void ad_func_train_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_disable);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_func_trains.qc:493
void ad_func_train_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_reset);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// ad_func_train_startcorner(); // Reset train back to first corner
	qc::ad_func_train_startcorner ();
	// self.ad_estate = ad_ESTATE_OFF; // Switch off entity (make sure on func works)
	game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;  // Stop train functions
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();   // Switch train back on (reset location)
	QCALLD (E (G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;  // Stop any future thinking
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_func_trains.qc:506
void ad_func_train_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_blocked);
	// VR_AD_ShaftBlocked(other);
	qc::VR_AD_ShaftBlocked (G->other);
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_finished = time + 0.5;
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->TRUE_);
	// };
}

// ad/ad_func_trains.qc:516
void ad_func_train_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_setup);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_func_train_bmodel_on();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_func_train_bmodel_on (self);
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF (QCPP_ADDRESS (G->self, fld::spawnflags, 525275));
	QCPP_STOREP (QI (t1), QI (t0));
	// self.ad_estate_on = ad_func_train_on;  // Reset train on function
	self.set (&qfields::ad_estate_on, G->ad_func_train_on);
	// self.ad_estate_use = ad_func_train_use; // Switch ON train only, no toggle
	self.set (&qfields::ad_estate_use, G->ad_func_train_use);
	// self.ad_estate_fire = ad_func_train_next; // Move train to next path corner
	self.set (&qfields::ad_estate_fire, G->ad_func_train_next);
	// self.state = ad_STATE_OFF;    // Train is OFF, waiting
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// if (self.solid == ad_SOLID_TRIGGER && self.spawnflags & ad_TRAIN_TOUCH)
	if (self->solid == G->TRUE_ && (float)((int)self->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.touch = ad_func_train_touch;
		self.set (&qfields::touch, G->ad_func_train_touch);
	}
	// ad_func_train_startcorner();
	qc::ad_func_train_startcorner ();
	// if (self.ad_movestart) {
	if (self->ad_movestart)
	{
		// if (self.targetname == "" || self.spawnflags & ad_TRAIN_STARTON) {
		if (QCPP_SEQ (self->targetname, qstr::empty) || (float)((int)self->spawnflags & (int)G->TRUE_))
		{
			// self.nextthink = self.ltime + 0.1;
			self.set (&qfields::nextthink, self->ltime + 0.100000001f);
			// self.think = self.ad_estate_use;
			self.set (&qfields::think, self->ad_estate_use);
		}
		// };
	}
}

// ad/ad_func_trains.qc:546
void ad_func_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train);
	float t0, t1;
	// if (self.sounds == 0) {
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 0:
			// self.noise = ad_SOUND_EMPTY;
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			// self.noise1 = ad_SOUND_EMPTY;
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
			// else if (self.sounds == 1) {
			break;
		case 1:
			// self.noise = ("plats/train2.wav");
			game::self ().set (&qfields::noise, qstr::plats_train2_wav);
			// self.noise1 = ("plats/train1.wav");
			game::self ().set (&qfields::noise1, qstr::plats_train1_wav);
			// else if (self.sounds == 11) {
			break;
		case 11:
			// self.noise = "plats/plat2.wav";
			game::self ().set (&qfields::noise, qstr::plats_plat2_wav);
			// self.noise1 = "plats/plat1.wav";
			game::self ().set (&qfields::noise1, qstr::plats_plat1_wav);
			// else if (self.sounds == 12) {
			break;
		case 12:
			// self.noise = "plats/medplat2.wav";
			game::self ().set (&qfields::noise, qstr::plats_medplat2_wav);
			// self.noise1 = "plats/medplat1.wav";
			game::self ().set (&qfields::noise1, qstr::plats_medplat1_wav);
			// else {
			// if (self.noise == "") self.noise = ad_SOUND_EMPTY;
			break;
		default:
			if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			}
			// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
			if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
			{
				game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
			}
			// precache_sound (self.noise);
			break;
	}
	bi::precache_sound (E (G->self)->noise);
	// precache_sound (self.noise1);
	bi::precache_sound (E (G->self)->noise1);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	// self.ad_classtype = ad_CT_FUNCTRAIN;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCTRAIN);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	game::self ().set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.state = ad_STATE_OFF;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (self.speed < 1) self.speed = 100;
	if (E (G->self)->speed < 1.0f)
	{
		game::self ().set (&qfields::speed, 100.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 2.0f);
	}
	// if (self.spawnflags & ad_TRAIN_NONSOLID && self.spawnflags & ad_TRAIN_MODEL) {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && t1)
	{
		// dprint("\b[FUNC_TRAIN]\b Cannot be bmodel AND model!\n");
		bi::dprint (qstr::cannot_be_bmodel_and_model_nl);
		// self.spawnflags = self.spawnflags - ad_TRAIN_MODEL;
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if ( self.spawnflags & ad_TRAIN_MODEL ) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// setmodel (self, self.model);   // Setup bmodel for origin
		bi::setmodel (G->self, E (G->self)->model);
		// self.ad_dest0 = ad_bmodel_origin(self);  // Calculate reset location
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::ad_dest0, 525400, QV (OFS_RETURN));
		// self.ad_finaldest = self.ad_dest0;   // Save reset location
		game::self ().set (&qfields::ad_finaldest, E (G->self)->ad_dest0);
		// setmodel(self, "");      // no longer need bmodel
		bi::setmodel (G->self, qstr::empty);
		// setorigin(self, self.ad_finaldest);  // Move entity to world origin
		bi::setorigin (G->self, E (G->self)->ad_finaldest);
		// if (self.mdl) precache_model(self.mdl); // Any custom model defined?
		if (E (G->self)->mdl.id ())
		{
			bi::precache_model (E (G->self)->mdl);
			// else self.mdl = ad_MODEL_BROKEN;   // Use default empty model
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
			// self.ad_bsporigin = ad_FALSE;     // Not bmodel anymore
		}
		game::self ().set (&qfields::ad_bsporigin, 0.0f);
		// if (self.ad_faceangle < 0) self.ad_faceangle = ad_TRUE; // fix errors
		if (E (G->self)->ad_faceangle < 0.0f)
		{
			game::self ().set (&qfields::ad_faceangle, G->TRUE_);
		}
		// else {
		// self.mdl = self.model;     // Save bmodel for later
	}
	else
	{
		game::self ().set (&qfields::mdl, E (G->self)->model);
		// self.ad_bsporigin = ad_TRUE;     // bmodel origin active
		game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
		// self.ad_finaldest = self.ad_dest0 = '0 0 0'; // reset/current origin
		game::self ().set (&qfields::ad_dest0, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::ad_finaldest, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.blocked = ad_func_train_blocked;  // bmodel collision/block
		game::self ().set (&qfields::blocked, G->ad_func_train_blocked);
		// self.ad_faceangle = ad_FALSE;     // Does not work with bmodels
		game::self ().set (&qfields::ad_faceangle, 0.0f);
		// if (world.model == "maps/e2m7.bsp") self.spawnflags = 0;
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_e2m7_bsp))
	{
		game::self ().set (&qfields::spawnflags, 0.0f);
		// else if (world.model == "maps/e3m3.bsp") self.spawnflags = 0;
	}
	else if (QCPP_SEQ (E (G->world)->model, qstr::maps_e3m3_bsp))
	{
		game::self ().set (&qfields::spawnflags, 0.0f);
	}
	// if (self.spawnflags & ad_TRAIN_STARTON && self.spawnflags & ad_ENT_STARTOFF) {
	t0 = (float)((int)E (G->self)->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		// dprint("\b[FUNC_TRAIN]\b Start on + off both active!\n");
		bi::dprint (qstr::start_on_off_both_active_nl);
	}
	// if (self.spawnflags & ad_TRAIN_REVERSE) self.ad_direction = 1;
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_direction, 1.0f);
		// else self.ad_direction = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_direction, 0.0f);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_train_bmodel_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_train_bmodel_on);
	// self.ad_estate_off = ad_func_train_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_train_off);
	// self.ad_estate_reset = ad_func_train_reset;
	game::self ().set (&qfields::ad_estate_reset, G->ad_func_train_reset);
	// self.ad_estate_disable = ad_func_train_disable;
	game::self ().set (&qfields::ad_estate_disable, G->ad_func_train_disable);
	// if (self.target == "") {
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		// dprint("\b[FUNC_TRAIN]\b going nowhere without target!\n");
		bi::dprint (qstr::going_nowhere_without_target_nl);
		// self.ad_estate_on();
		QCALLD (E (G->self)->ad_estate_on);
		// return;
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.ad_estate_use = ad_func_train_setup;
		game::self ().set (&qfields::ad_estate_use, G->ad_func_train_setup);
		// self.ad_estate_on = ad_func_train_setup;
		game::self ().set (&qfields::ad_estate_on, G->ad_func_train_setup);
		// self.ad_estate_off();
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// self.ad_estate_use = ad_func_train_setup;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_train_setup);
	// self.ad_estate_on = ad_func_train_setup;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_train_setup);
	// ad_func_train_bmodel_on();
	qc::ad_func_train_bmodel_on (game::self ());
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// self.nextthink = self.ltime + 0.1;
	game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
	// self.think = ad_func_train_setup;
	game::self ().set (&qfields::think, G->ad_func_train_setup);
	// };
}

// ad/ad_func_trains.qc:687
void ad_train_wait ()
{
	const FnFrame frame (fnum::ad_train_wait);
	// void() ad_train_wait = {};
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_train_stop ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_stop (game::self ());
	QCPP_DONEG ();
}
void ad_func_train_origin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_func_train_origin (game::self (), Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void ad_func_train_pause ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_pause ();
	QCPP_DONEG ();
}
void ad_func_train_next ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_next ();
	QCPP_DONEG ();
}
void ad_func_train_resume ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_resume ();
	QCPP_DONEG ();
}
void ad_func_train_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_use ();
	QCPP_DONEG ();
}
void ad_func_train_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_touch ();
	QCPP_DONEG ();
}
void ad_func_train_startcorner ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_startcorner ();
	QCPP_DONEG ();
}
void ad_func_train_bmodel_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_bmodel_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_train_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_on ();
	QCPP_DONEG ();
}
void ad_func_train_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_train_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_disable (game::self ());
	QCPP_DONEG ();
}
void ad_func_train_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_reset ();
	QCPP_DONEG ();
}
void ad_func_train_blocked ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_blocked ();
	QCPP_DONEG ();
}
void ad_func_train_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train_setup ();
	QCPP_DONEG ();
}
void ad_func_train ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_train ();
	QCPP_DONEG ();
}
void ad_train_wait ()
{
	float* const qg = qcvm->globals;
	qc::ad_train_wait ();
	QCPP_DONEG ();
}
} // namespace qct
