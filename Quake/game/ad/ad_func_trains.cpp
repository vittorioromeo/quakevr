// ad_func_trains.cpp -- the game code of QuakeC's ad/ad_func_trains.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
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
	if ((self->sounds > 0.0f) && QCPP_SNE (self->noise, qstr::empty))
	{
		qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
	}
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_func_trains.qc:56
glm::vec3 ad_func_train_origin (Ent self, Ent ad_targ)
{
	const FnFrame frame (fnum::ad_func_train_origin);
	glm::vec3 ad_org;
	if (self->ad_bsporigin != 0.0f)
	{
		ad_org = E (ad_targ)->origin - self->mins;
		return ad_org;
	}
	ad_org = E (ad_targ)->origin;
	return ad_org;
}

// ad/ad_func_trains.qc:65
void ad_func_train_pause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_pause);
	if (E (G->self)->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (E (G->self)->ad_faceangle > 0.0f)
	{
		game::self ().set (&qfields::angles, E (G->self)->finalangle);
	}
	game::self ().set (&qfields::wait, E (E (G->self)->ad_movetarget)->wait);
	game::self ().set (&qfields::delay, E (E (G->self)->ad_movetarget)->delay);
	if (E (E (G->self)->ad_movetarget)->ad_corner_event.id ())
	{
		qc::ad_trigger_strs (game::Str (QI (E (E (G->self)->ad_movetarget)->ad_corner_event.bits ())), G->self);
	}
	float t0 = (float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_DEADEND);
	int t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_REVERSE));
	}
	if (t0 || QF (t1))
	{
		QSETF (G->self, fld::ad_direction, 524525, 1.0f - E (G->self)->ad_direction);
	}
	if (!QI (E (G->self)->ad_bsporigin))
	{
		game::self ().set (&qfields::ltime, G->time);
	}
	if ((E (G->self)->state == qk::ad_STATE_OFF) || (E (G->self)->wait < 0.0f))
	{
		qc::ad_func_train_stop (game::self ());
		return;
	}
	if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_NOPAUSE) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_fire);
		return;
	}
	if (E (G->self)->wait > 0.0f)
	{
		game::self ().set (&qfields::nextthink,
		                   (E (G->self)->ltime + E (G->self)->wait) + (E (G->self)->delay * qbi::random ()));
		if (E (G->self)->sounds > 0.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
		}
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else
	{
		game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
	}
	game::self ().set (&qfields::think, E (G->self)->ad_estate_fire);
}

// ad/ad_func_trains.qc:121
void ad_func_train_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_next);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_DISABLE) != 0.0f)
	{
		qc::ad_func_train_stop (game::self ());
	}
	else
	{
		if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_OFF) != 0.0f)
		{
			return;
		}
		if (E (G->self)->state == qk::ad_STATE_OFF)
		{
			return;
		}
	}
	if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_TARGET2) != 0.0f)
	{
		if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_EXACT) != 0.0f)
		{
			if (E (E (G->self)->ad_movetarget)->state == qk::ad_STATE_ROUTE2)
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524613);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget2);
				game::self ().set (&qfields::ad_direction, 0.0f);
			}
			else if (E (E (G->self)->ad_movetarget)->state == qk::ad_STATE_ROUTE3)
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524624);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget3);
				game::self ().set (&qfields::ad_direction, 1.0f);
			}
			else
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524631);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
				game::self ().set (&qfields::ad_direction, 0.0f);
			}
		}
		else if (E (G->self)->ad_direction != 0.0f)
		{
			t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524641);
			QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget3);
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				game::self ().set (&qfields::ad_direction, 0.0f);
				if (E (G->self)->ad_movelast == E (E (G->self)->ad_movetarget)->ad_movetarget)
				{
					t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524655);
					QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget2);
				}
				else
				{
					t1 = E (E (G->self)->ad_movetarget)->ad_movetarget2.ofs ();
					if (E (G->self)->ad_movelast.ofs () == t1)
					{
						t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524665);
						QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
					}
				}
			}
		}
		else
		{
			t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524670);
			QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524677);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget2);
			}
		}
	}
	else
	{
		if (E (G->self)->ad_direction != 0.0f)
		{
			if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_BACKLINK) != 0.0f)
			{
				t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524690);
				QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget3);
				goto s524758;
			}
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					goto s524758;
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == qk::ad_CT_PATHCORNER)
				{
					t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524707);
					QCPP_STOREP (t1, E (G->self)->ad_oldenemy);
					game::self ().set (&qfields::ad_oldenemy, G->world);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			}
		}
		if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_TARGET1) != 0.0f)
		{
			t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524728);
			QCPP_STOREP (t1, E (E (G->self)->ad_movetarget)->ad_movetarget);
		}
		else
		{
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					break;
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == qk::ad_CT_PATHCORNER)
				{
					t1 = QCPP_ADDRESS (G->self, fld::goalentity, 524745);
					QCPP_STOREP (t1, E (G->self)->ad_oldenemy);
					game::self ().set (&qfields::ad_oldenemy, G->world);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			}
		}
	}
s524758:
	if (!E (G->self)->goalentity)
	{
		qc::ad_func_train_stop (game::self ());
		return;
	}
	t0 = E (G->self)->sounds > 0.0f;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->self)->noise1, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	QSETV (OFS_RETURN, qc::ad_func_train_origin (game::self (), Ent (QI (E (G->self)->goalentity.bits ()))));
	QSETV3 (G->self, fld::ad_finaldest, 524777, QV (OFS_RETURN));
	if (E (E (G->self)->ad_movetarget)->speed > 0.0f)
	{
		game::self ().set (&qfields::distance, E (E (G->self)->ad_movetarget)->speed);
	}
	else
	{
		game::self ().set (&qfields::distance, E (G->self)->speed);
	}
	game::self ().set (&qfields::ad_movelast, E (G->self)->ad_movetarget);
	t1 = QCPP_ADDRESS (G->self, fld::ad_movetarget, 524795);
	QCPP_STOREP (t1, E (G->self)->goalentity);
	if (E (G->self)->ad_classtype == qk::ad_CT_SAWBLADE)
	{
		v0 = E (E (G->self)->ad_movetarget)->origin;
		QSETV (OFS_RETURN, qbi::normalize (v0 - E (E (G->self)->ad_movelast)->origin));
		QSETV3 (G->self, fld::movedir, 524806, QV (OFS_RETURN));
		F (OFS_RETURN) = qbi::rint (E (G->self)->movedir.x);
		QSETF (G->self, fld::movedir, 524810, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::rint (E (G->self)->movedir.y);
		QSETF (G->self, fld::movedir_y, 524814, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::rint (E (G->self)->movedir.z);
		QSETF (G->self, fld::movedir_z, 524818, F (OFS_RETURN));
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
			game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f) - E (G->self)->v_angle);
		}
		else
		{
			game::self ().set (&qfields::avelocity, E (G->self)->v_angle);
		}
	}
	if (!QI (E (G->self)->ad_bsporigin))
	{
		game::self ().set (&qfields::ltime, G->time);
	}
	if (E (G->self)->ad_faceangle > 0.0f)
	{
		game::self ().set (&qfields::ad_facetarget, G->world);
		if (E (G->self)->ad_direction != 0.0f)
		{
			if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_BACKLINK) != 0.0f)
			{
				game::self ().set (&qfields::ad_facetarget, E (E (G->self)->ad_movetarget)->ad_movetarget3);
				goto s524926;
			}
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					goto s524926;
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == qk::ad_CT_PATHCORNER)
				{
					game::self ().set (&qfields::ad_facetarget, E (G->self)->ad_oldenemy);
					game::self ().set (&qfields::ad_oldenemy, G->world);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::target, E (E (G->self)->ad_movetarget)->targetname));
			}
		}
		if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_TARGET1) != 0.0f)
		{
			game::self ().set (&qfields::ad_facetarget, E (E (G->self)->ad_movetarget)->ad_movetarget);
		}
		else
		{
			game::self ().set (&qfields::ad_oldenemy,
			                   bi::find (G->world, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_oldenemy)
					break;
				if (E (E (G->self)->ad_oldenemy)->ad_classtype == qk::ad_CT_PATHCORNER)
				{
					game::self ().set (&qfields::ad_facetarget, E (G->self)->ad_oldenemy);
					game::self ().set (&qfields::ad_oldenemy, G->world);
					continue;
				}
				game::self ().set (&qfields::ad_oldenemy,
				                   bi::find (E (G->self)->ad_oldenemy, fld::targetname, E (E (G->self)->ad_movetarget)->target));
			}
		}
	s524926:
		if (E (G->self)->ad_facetarget)
		{
			v0 = E (E (G->self)->ad_facetarget)->origin;
			v0 = v0 - E (E (G->self)->ad_movetarget)->origin;
			game::self ().set (&qfields::ad_facevector, v0);
			bi::vectoangles (E (G->self)->ad_facevector);
			QSETV3 (G->self, fld::finalangle, 524937, QV (OFS_RETURN));
		}
		else
		{
			v0 = E (E (G->self)->ad_movetarget)->origin - E (G->self)->origin;
			game::self ().set (&qfields::ad_facevector, v0);
			bi::vectoangles (E (G->self)->ad_facevector);
			QSETV3 (G->self, fld::finalangle, 524948, QV (OFS_RETURN));
		}
	}
	if ((float)((int)E (E (G->self)->ad_movetarget)->spawnflags & (int)qk::ad_PATHC_INSTANT) != 0.0f)
	{
		bi::setorigin (G->self, E (G->self)->ad_finaldest);
		qc::ad_func_train_pause ();
		return;
	}
	qc::ad_SUB_CalcMove (game::self (), E (G->self)->ad_finaldest, E (G->self)->distance, game::Fn (fnum::ad_func_train_pause));
}

// ad/ad_func_trains.qc:336
void ad_func_train_resume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_resume);
	if (E (E (G->self)->goalentity)->ad_classtype != qk::ad_CT_PATHCORNER)
	{
		QCALLD (E (G->self)->ad_estate_fire);
	}
	float ad_pc_dist = qbi::fabs (qbi::vlen (E (G->self)->ad_finaldest - E (G->self)->origin));
	if (ad_pc_dist > 0.0f)
	{
		if (E (G->self)->sounds > 0.0f)
		{
			qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, qk::ATTN_NORM);
		}
		if (E (G->self)->ad_classtype == qk::ad_CT_SAWBLADE)
		{
			if ((E (G->self)->movedir.x > 0.0f) || (E (G->self)->movedir.y > 0.0f) || (E (G->self)->movedir.z > 0.0f))
			{
				game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f) - E (G->self)->v_angle);
			}
			else
			{
				game::self ().set (&qfields::avelocity, E (G->self)->v_angle);
			}
		}
		if (E (G->self)->distance < 1.0f)
		{
			game::self ().set (&qfields::distance, E (G->self)->speed);
		}
		if (!QI (E (G->self)->ad_bsporigin))
		{
			game::self ().set (&qfields::ltime, G->time);
		}
		qc::ad_SUB_CalcMove (game::self (),
		                     E (G->self)->ad_finaldest,
		                     E (G->self)->distance,
		                     game::Fn (fnum::ad_func_train_pause));
		return;
	}
	QCALLD (E (G->self)->ad_estate_fire);
}

// ad/ad_func_trains.qc:363
void ad_func_train_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!E (G->self)->ad_movestart)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		game::self ().set (&qfields::state, qk::ad_STATE_ON);
		QCALLD (E (G->self)->ad_estate_fire);
	}
}

// ad/ad_func_trains.qc:379
void ad_func_train_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_OFF) != 0.0f)
	{
		return;
	}
	if (E (G->other)->health < 1.0f || E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->other)->max_health + 100.0f, qk::ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
	}
	qc::ad_SpawnMeatSpray (G->other, G->other, 250.0f);
}

// ad/ad_func_trains.qc:399
void ad_func_train_startcorner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_startcorner);
	const Ent self = game::self ();
	if (!self->ad_movestart)
	{
		self.set (&qfields::ad_movestart, bi::find (G->world, fld::targetname, self->target));
	}
	if (self->ad_movestart)
	{
		self.set (&qfields::ad_finaldest, qc::ad_func_train_origin (self, self->ad_movestart));
		bi::setorigin (G->self, self->ad_finaldest);
		self.set (&qfields::ad_movetarget, self->ad_movestart);
		if (self->ad_direction != 0.0f)
		{
			self.set (&qfields::ad_movelast, E (self->ad_movestart)->ad_movetarget);
		}
		else
		{
			self.set (&qfields::ad_movelast, E (self->ad_movestart)->ad_movetarget3);
		}
		if (!self->ad_movelast)
		{
			self.set (&qfields::ad_movelast, self->ad_movestart);
		}
		if (!E (self->ad_movetarget)->ad_corner_event.id ())
		{
			return;
		}
		qc::ad_trigger_strs (game::Str (QI (E (self->ad_movetarget)->ad_corner_event.bits ())), G->self);
		return;
	}
	bi::setorigin (G->self, self->ad_dest0);
	self.set (&qfields::ad_movelast, G->self);
	self.set (&qfields::ad_movetarget, G->self);
}

// ad/ad_func_trains.qc:430
void ad_func_train_bmodel_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_bmodel_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_TRAIN_NONSOLID) != 0.0f)
	{
		// Bmodel interaction
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		// No blocking collision
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
	}
	else if ((float)((int)self->spawnflags & (int)qk::ad_TRAIN_MODEL) != 0.0f)
	{
		// Free movement
		self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		// Check for touch damage
		if ((float)((int)self->spawnflags & (int)qk::ad_TRAIN_TOUCH) != 0.0f)
		{
			self.set (&qfields::solid, qk::SOLID_TRIGGER);
			// No world interaction
		}
		else
		{
			self.set (&qfields::solid, qk::SOLID_NOT);
			// Bmodel interaction
		}
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		// blocking collision
		self.set (&qfields::solid, qk::SOLID_BSP);
		// Switch on entity
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// Start train functions
	self.set (&qfields::state, qk::ad_STATE_ON);
	// Show bmodel/model
	bi::setmodel (self, self->mdl);
	// Use defined size above
	bi::setsize (self, self->mins, self->maxs);
	// Stop any sound
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	// reset velocity/rotation
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_func_trains.qc:462
void ad_func_train_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_on);
	qc::ad_func_train_bmodel_on (game::self ());
	QCALLD (E (G->self)->ad_estate_fire);
}

// ad/ad_func_trains.qc:469
void ad_func_train_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	// Switch off entity
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// Stop train functions
	self.set (&qfields::state, qk::ad_STATE_OFF);
	// Switch off movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// No world interaction
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Remove any bmodel/model
	bi::setmodel (self, qstr::empty);
	// Stop any sound
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_NORM);
	// Instantly move to final destionation
	bi::setorigin (self, self->ad_finaldest);
	// reset velocity/rotation
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Stop any future thinking
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_func_trains.qc:486
void ad_func_train_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_disable);
	self.set (&qfields::state, qk::ad_STATE_OFF);
}

// ad/ad_func_trains.qc:493
void ad_func_train_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_reset);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		return;
	}
	// Reset train back to first corner
	qc::ad_func_train_startcorner ();
	// Switch off entity (make sure on func works)
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// Stop train functions
	game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	// Switch train back on (reset location)
	QCALLD (E (G->self)->ad_estate_on);
	// Stop any future thinking
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_func_trains.qc:506
void ad_func_train_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_blocked);
	qc::VR_AD_ShaftBlocked (G->other);
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + 0.5f);
	qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
}

// ad/ad_func_trains.qc:516
void ad_func_train_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train_setup);
	const Ent self = game::self ();
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_func_train_bmodel_on (self);
	}
	QSETF (G->self, fld::spawnflags, 525275, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	// Reset train on function
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_train_on));
	// Switch ON train only, no toggle
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_train_use));
	// Move train to next path corner
	self.set (&qfields::ad_estate_fire, game::Fn (fnum::ad_func_train_next));
	// Train is OFF, waiting
	self.set (&qfields::state, qk::ad_STATE_OFF);
	if (self->solid == qk::SOLID_TRIGGER && (float)((int)self->spawnflags & (int)qk::ad_TRAIN_TOUCH))
	{
		self.set (&qfields::touch, game::Fn (fnum::ad_func_train_touch));
	}
	qc::ad_func_train_startcorner ();
	if (self->ad_movestart)
	{
		if (QCPP_SEQ (self->targetname, qstr::empty) || (float)((int)self->spawnflags & (int)qk::ad_TRAIN_STARTON))
		{
			self.set (&qfields::nextthink, self->ltime + 0.100000001f);
			self.set (&qfields::think, self->ad_estate_use);
		}
	}
}

// ad/ad_func_trains.qc:546
void ad_func_train ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_train);
	switch (qcpp_case (E (G->self)->sounds))
	{
		case 0:
			game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
			break;
		case 1:
			game::self ().set (&qfields::noise, qstr::plats_train2_wav);
			game::self ().set (&qfields::noise1, qstr::plats_train1_wav);
			break;
		case 11:
			game::self ().set (&qfields::noise, qstr::plats_plat2_wav);
			game::self ().set (&qfields::noise1, qstr::plats_plat1_wav);
			break;
		case 12:
			game::self ().set (&qfields::noise, qstr::plats_medplat2_wav);
			game::self ().set (&qfields::noise1, qstr::plats_medplat1_wav);
			break;
		default:
			if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
			{
				game::self ().set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			}
			if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
			{
				game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
			}
			break;
	}
	bi::precache_sound (E (G->self)->noise);
	bi::precache_sound (E (G->self)->noise1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCTRAIN);
	game::self ().set (&qfields::ad_classgroup, qk::ad_CG_FUNCMOVER);
	game::self ().set (&qfields::state, qk::ad_STATE_OFF);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (E (G->self)->speed < 1.0f)
	{
		game::self ().set (&qfields::speed, 100.0f);
	}
	if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 2.0f);
	}
	float t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAIN_NONSOLID);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAIN_MODEL);
	}
	if (t0 && t1)
	{
		bi::dprint (qstr::cannot_be_bmodel_and_model_nl);
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - qk::ad_TRAIN_MODEL);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAIN_MODEL) != 0.0f)
	{
		// Setup bmodel for origin
		bi::setmodel (G->self, E (G->self)->model);
		// Calculate reset location
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::ad_dest0, 525400, QV (OFS_RETURN));
		// Save reset location
		game::self ().set (&qfields::ad_finaldest, E (G->self)->ad_dest0);
		// no longer need bmodel
		bi::setmodel (G->self, qstr::empty);
		// Move entity to world origin
		bi::setorigin (G->self, E (G->self)->ad_finaldest);
		// Any custom model defined?
		if (E (G->self)->mdl.id ())
		{
			bi::precache_model (E (G->self)->mdl);
			// Use default empty model
		}
		else
		{
			game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
			// Not bmodel anymore
		}
		game::self ().set (&qfields::ad_bsporigin, 0.0f);
		// fix errors
		if (E (G->self)->ad_faceangle < 0.0f)
		{
			game::self ().set (&qfields::ad_faceangle, 1.0f);
		}
		// Save bmodel for later
	}
	else
	{
		game::self ().set (&qfields::mdl, E (G->self)->model);
		// bmodel origin active
		game::self ().set (&qfields::ad_bsporigin, 1.0f);
		// reset/current origin
		game::self ().set (&qfields::ad_dest0, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::ad_finaldest, glm::vec3 (0.0f, 0.0f, 0.0f));
		// bmodel collision/block
		game::self ().set (&qfields::blocked, game::Fn (fnum::ad_func_train_blocked));
		// Does not work with bmodels
		game::self ().set (&qfields::ad_faceangle, 0.0f);
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_e2m7_bsp))
	{
		game::self ().set (&qfields::spawnflags, 0.0f);
	}
	else if (QCPP_SEQ (E (G->world)->model, qstr::maps_e3m3_bsp))
	{
		game::self ().set (&qfields::spawnflags, 0.0f);
	}
	t0 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAIN_STARTON);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF);
	}
	if (t0 && t1)
	{
		bi::dprint (qstr::start_on_off_both_active_nl);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_TRAIN_REVERSE) != 0.0f)
	{
		game::self ().set (&qfields::ad_direction, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::ad_direction, 0.0f);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_train_bmodel_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_train_off));
	game::self ().set (&qfields::ad_estate_reset, game::Fn (fnum::ad_func_train_reset));
	game::self ().set (&qfields::ad_estate_disable, game::Fn (fnum::ad_func_train_disable));
	if (QCPP_SEQ (E (G->self)->target, qstr::empty))
	{
		bi::dprint (qstr::going_nowhere_without_target_nl);
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_train_setup));
		game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_train_setup));
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_train_setup));
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_train_setup));
	qc::ad_func_train_bmodel_on (game::self ());
	game::self ().set (&qfields::ltime, G->time);
	game::self ().set (&qfields::nextthink, E (G->self)->ltime + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_train_setup));
}

// ad/ad_func_trains.qc:687
void ad_train_wait ()
{
	const FnFrame frame (fnum::ad_train_wait);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
