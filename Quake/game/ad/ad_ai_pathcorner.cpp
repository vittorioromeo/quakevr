// ad_ai_pathcorner.cpp -- the game code of QuakeC's ad/ad_ai_pathcorner.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_ai_pathcorner.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int angles = 19;
constexpr int targetname = 91;
constexpr int spawnflags = 89;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int ad_corner_pause = 3308;
constexpr int ad_corner_switch = 3307;
constexpr int speed = 470;
constexpr int lip = 528;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_path_corner_spawnarrow = 10115;
constexpr int ad_path_corner_updatearrow = 10116;
constexpr int ad_path_corner_setuparrow = 10117;
constexpr int ad_path_corner_setuptargets = 10118;
constexpr int ad_path_corner_use = 10119;
constexpr int ad_path_corner_stop = 10120;
constexpr int ad_path_corner_touch = 10121;
constexpr int ad_path_corner = 10122;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm corner {67592}; // "Corner ("
constexpr game::StrImm deadend_found_nl {67591}; // ") - Deadend found\n"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {67590}; // "............. ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_targetname_nl {67594}; // "............. Missing targetname!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm route {67593}; // ") Route ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_ai_pathcorner.qc:61
Ent ad_path_corner_spawnarrow (Str ad_arrowmdl, glm::vec3 ad_arroworg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_spawnarrow);
	int ad_arrow = bi::spawn ().ofs ();
	Ent (ad_arrow).set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
	Ent (ad_arrow).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (ad_arrow).set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (Ent (ad_arrow), ad_arrowmdl);
	bi::setorigin (Ent (ad_arrow), ad_arroworg);
	bi::setsize (Ent (ad_arrow), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		Ent (ad_arrow).set (&qfields::effects, E (ad_arrow)->effects + qk::ad_EF_NOSHADOW);
	}
	return Ent (ad_arrow);
}

// ad/ad_ai_pathcorner.qc:86
void ad_path_corner_updatearrow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_updatearrow);
	if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET2) && (self->state == qk::ad_STATE_ROUTE2))
	{
		if (self->ad_attachment)
		{
			self->ad_attachment.set (&qfields::skin, qk::ad_ARROW_GREENL);
			self->ad_attachment.set (&qfields::alpha, self->alpha);
		}
		if (self->ad_attachment2)
		{
			self->ad_attachment2.set (&qfields::skin, qk::ad_ARROW_WHITE);
			self->ad_attachment2.set (&qfields::alpha, self->alpha * qk::ad_ARROW_PRIMARY);
		}
		// if (self.ad_attachment3) { self.ad_attachment3.skin = ad_ARROW_GREEND; self.ad_attachment3.alpha = self.alpha; }
		if (self->ad_attachment3)
		{
			self->ad_attachment3.set (&qfields::skin, 0.0f);
			self->ad_attachment3.set (&qfields::alpha, self->alpha);
		}
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK) && (self->state == qk::ad_STATE_ROUTE3))
		{
			// if (self.ad_attachment) { self.ad_attachment.skin = ad_ARROW_GREEND; self.ad_attachment.alpha = self.alpha; }
			if (self->ad_attachment)
			{
				self->ad_attachment.set (&qfields::skin, 0.0f);
				self->ad_attachment.set (&qfields::alpha, self->alpha);
			}
			if (self->ad_attachment2)
			{
				self->ad_attachment2.set (&qfields::skin, qk::ad_ARROW_GREENL);
				self->ad_attachment2.set (&qfields::alpha, self->alpha);
			}
			if (self->ad_attachment3)
			{
				self->ad_attachment3.set (&qfields::skin, qk::ad_ARROW_WHITE);
				self->ad_attachment3.set (&qfields::alpha, self->alpha * qk::ad_ARROW_PRIMARY);
			}
		}
		else
		{
			if (self->ad_attachment)
			{
				self->ad_attachment.set (&qfields::skin, qk::ad_ARROW_WHITE);
				self->ad_attachment.set (&qfields::alpha, self->alpha * qk::ad_ARROW_PRIMARY);
			}
			if (self->ad_attachment2)
			{
				self->ad_attachment2.set (&qfields::skin, qk::ad_ARROW_GREENL);
				self->ad_attachment2.set (&qfields::alpha, self->alpha);
			}
			// if (self.ad_attachment3) { self.ad_attachment3.skin = ad_ARROW_GREEND; self.ad_attachment3.alpha = self.alpha; }
			if (self->ad_attachment3)
			{
				self->ad_attachment3.set (&qfields::skin, 0.0f);
				self->ad_attachment3.set (&qfields::alpha, self->alpha);
			}
		}
	}
	if ((!(float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET1)) && self->ad_attachment.bits ())
	{
		self->ad_attachment.set (&qfields::skin, qk::ad_ARROW_RED);
		self->ad_attachment.set (&qfields::alpha, self->alpha);
	}
	if ((!(float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET2)) && self->ad_attachment2.bits ())
	{
		self->ad_attachment2.set (&qfields::skin, qk::ad_ARROW_RED);
		self->ad_attachment2.set (&qfields::alpha, self->alpha);
	}
	if ((!(float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK)) && self->ad_attachment3.bits ())
	{
		self->ad_attachment3.set (&qfields::skin, qk::ad_ARROW_RED);
		self->ad_attachment3.set (&qfields::alpha, self->alpha);
	}
}

// ad/ad_ai_pathcorner.qc:117
void ad_path_corner_setuparrow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_setuparrow);
	float t0;
	glm::vec3 v0;
	if (qc::ad_query_configflag (qk::ad_SVR_DEVHELPER) != 0.0f)
	{
		return;
	}
	if (!QI (self->alpha))
	{
		self.set (&qfields::alpha, 0.349999994f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK) != 0.0f)
	{
		self.set (&qfields::ad_attachment3,
		          qc::ad_path_corner_spawnarrow (self->mdl, self->oldorigin + glm::vec3 (0.0f, 0.0f, -8.0f)));
		self.set (&qfields::movedir, qbi::normalize (E (self->ad_movetarget3)->oldorigin - self->oldorigin));
		t0 = self->ad_attachment3.bits ();
		bi::vectoangles (self->movedir);
		QSETV3 (QI (t0), fld::angles, 468143, QV (OFS_RETURN));
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET1) != 0.0f)
		{
			self.set (&qfields::ad_oldenemy, self->ad_movetarget);
		}
		else
		{
			self.set (&qfields::ad_oldenemy, self);
		}
		self.set (&qfields::ad_attachment3,
		          qc::ad_path_corner_spawnarrow (self->mdl, self->oldorigin + glm::vec3 (0.0f, 0.0f, -8.0f)));
		self.set (&qfields::movedir, qbi::normalize (E (self->ad_oldenemy)->oldorigin - self->oldorigin));
		t0 = self->ad_attachment3.bits ();
		bi::vectoangles (self->movedir);
		QSETV3 (QI (t0), fld::angles, 468173, QV (OFS_RETURN));
		bi::makevectors (self->movedir);
		t0 = self->ad_attachment3.bits ();
		v0 = E (self->ad_attachment3)->angles;
		v0 = v0 + bi::vectoangles (G->v_up);
		Ent (QI (t0)).set (&qfields::angles, v0);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET1) != 0.0f)
	{
		self.set (&qfields::ad_attachment, qc::ad_path_corner_spawnarrow (self->ad_headmdl, self->oldorigin));
		self.set (&qfields::movedir, qbi::normalize (E (self->ad_movetarget)->oldorigin - self->oldorigin));
		t0 = self->ad_attachment.bits ();
		bi::vectoangles (self->movedir);
		QSETV3 (QI (t0), fld::angles, 468204, QV (OFS_RETURN));
	}
	else
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK) != 0.0f)
		{
			self.set (&qfields::ad_oldenemy, self->ad_movetarget3);
		}
		else
		{
			self.set (&qfields::ad_oldenemy, self);
		}
		self.set (&qfields::ad_attachment, qc::ad_path_corner_spawnarrow (self->ad_headmdl, self->oldorigin));
		self.set (&qfields::movedir, qbi::normalize (E (self->ad_oldenemy)->oldorigin - self->oldorigin));
		t0 = self->ad_attachment.bits ();
		bi::vectoangles (self->movedir);
		QSETV3 (QI (t0), fld::angles, 468232, QV (OFS_RETURN));
		bi::makevectors (self->movedir);
		t0 = self->ad_attachment.bits ();
		v0 = E (self->ad_attachment)->angles;
		v0 = v0 + bi::vectoangles (G->v_up);
		Ent (QI (t0)).set (&qfields::angles, v0);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET2) != 0.0f)
	{
		self.set (&qfields::ad_attachment2, qc::ad_path_corner_spawnarrow (self->ad_headmdl, self->oldorigin));
		self.set (&qfields::movedir, qbi::normalize (E (self->ad_movetarget2)->oldorigin - self->oldorigin));
		t0 = self->ad_attachment2.bits ();
		bi::vectoangles (self->movedir);
		QSETV3 (QI (t0), fld::angles, 468263, QV (OFS_RETURN));
	}
	qc::ad_path_corner_updatearrow (self);
}

// ad/ad_ai_pathcorner.qc:176
void ad_path_corner_setuptargets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_setuptargets);
	int ad_fdest, t0;
	self.set (&qfields::ad_movetarget3, G->world);
	self.set (&qfields::ad_movetarget2, G->world);
	self.set (&qfields::ad_movetarget, G->world);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		ad_fdest = bi::find (G->world, fld::targetname, self->target).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_fdest)
				break;
			if (E (ad_fdest)->ad_classtype == qk::ad_CT_PATHCORNER)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_TARGET1));
				self.set (&qfields::ad_movetarget, Ent (ad_fdest));
				// Exit loop
				ad_fdest = G->world.ofs ();
				continue;
			}
			ad_fdest = bi::find (Ent (ad_fdest), fld::targetname, self->target).ofs ();
		}
	}
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		ad_fdest = bi::find (G->world, fld::targetname, self->ad_target2).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_fdest)
				break;
			if (E (ad_fdest)->ad_classtype == qk::ad_CT_PATHCORNER)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_TARGET2));
				self.set (&qfields::ad_movetarget2, Ent (ad_fdest));
				// Exit loop
				ad_fdest = G->world.ofs ();
				continue;
			}
			ad_fdest = bi::find (Ent (ad_fdest), fld::targetname, self->ad_target2).ofs ();
		}
	}
	if (QI (QCPP_SNE (self->ad_targetback, qstr::empty)))
	{
		ad_fdest = bi::find (G->world, fld::targetname, self->ad_targetback).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_fdest)
				goto s468378;
			if (E (ad_fdest)->ad_classtype == qk::ad_CT_PATHCORNER)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_BACKLINK));
				self.set (&qfields::ad_movetarget3, Ent (ad_fdest));
				// Exit loop
				ad_fdest = G->world.ofs ();
				continue;
			}
			ad_fdest = bi::find (Ent (ad_fdest), fld::targetname, self->ad_targetback).ofs ();
		}
	}
	self.set (&qfields::ad_targetback, self->targetname);
	ad_fdest = bi::find (G->world, fld::target, self->ad_targetback).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!ad_fdest)
			break;
		if (E (ad_fdest)->ad_classtype == qk::ad_CT_PATHCORNER)
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_BACKLINK));
			self.set (&qfields::ad_movetarget3, Ent (ad_fdest));
			// Exit loop
			ad_fdest = G->world.ofs ();
			continue;
		}
		ad_fdest = bi::find (Ent (ad_fdest), fld::target, self->ad_targetback).ofs ();
	}
s468378:
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK)))
	{
		ad_fdest = bi::find (G->world, fld::ad_target2, self->ad_targetback).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_fdest)
				break;
			if (E (ad_fdest)->ad_classtype == qk::ad_CT_PATHCORNER)
			{
				self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_BACKLINK));
				self.set (&qfields::ad_movetarget3, Ent (ad_fdest));
				// Exit loop
				ad_fdest = G->world.ofs ();
				continue;
			}
			ad_fdest = bi::find (Ent (ad_fdest), fld::ad_target2, self->ad_targetback).ofs ();
		}
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK)))
	{
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->targetname, qstr::deadend_found_nl);
		if (self->ad_movetarget)
		{
			self.set (&qfields::ad_movetarget3, self->ad_movetarget);
		}
		else
		{
			self.set (&qfields::ad_movetarget3, self);
		}
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_DEADEND));
	}
	if (G->ad_developer > 0.0f)
	{
		t0 = QI (G->time + 0.5f);
		t0 = QI (QF (t0) + qbi::random ());
		self.set (&qfields::nextthink, QF (t0));
		self.set (&qfields::think, game::Fn (fnum::ad_path_corner_setuparrow));
	}
}

// ad/ad_ai_pathcorner.qc:288
void ad_path_corner_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_use);
	if (E (G->other)->ad_corner_pause != 0.0f)
	{
		QSETF (self, fld::ad_corner_pause, 468439, E (G->other)->ad_corner_pause);
		if (self->ad_corner_pause == 2.0f)
		{
			if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_NOPAUSE) != 0.0f)
			{
				self.set (&qfields::ad_corner_pause, 1.0f);
			}
			else
			{
				self.set (&qfields::ad_corner_pause, -1.0f);
			}
		}
		if (self->ad_corner_pause > 0.0f)
		{
			if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_NOPAUSE) != 0.0f)
			{
				QSETF (self, fld::spawnflags, 468462, self->spawnflags - qk::ad_PATHC_NOPAUSE);
			}
			self.set (&qfields::wait, -1.0f);
		}
		else if (self->ad_corner_pause < 0.0f)
		{
			QSETF (self, fld::spawnflags, 468472, (float)((int)self->spawnflags | (int)qk::ad_PATHC_NOPAUSE));
			self.set (&qfields::wait, 0.0f);
		}
	}
	if (E (G->other)->ad_corner_switch != 0.0f)
	{
		QSETF (self, fld::ad_corner_switch, 468480, E (G->other)->ad_corner_switch);
		if (self->ad_corner_switch == 2.0f)
		{
			if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_REVERSE) != 0.0f)
			{
				self.set (&qfields::ad_corner_switch, -1.0f);
			}
			else
			{
				self.set (&qfields::ad_corner_switch, 1.0f);
			}
		}
		if (self->ad_corner_switch > 0.0f)
		{
			QSETF (self, fld::spawnflags, 468499, (float)((int)self->spawnflags | (int)qk::ad_PATHC_REVERSE));
		}
		else if (self->ad_corner_switch < 0.0f)
		{
			if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_REVERSE) != 0.0f)
			{
				QSETF (self, fld::spawnflags, 468511, self->spawnflags - qk::ad_PATHC_REVERSE);
			}
		}
	}
	if (E (G->other)->ad_corner_speed > 0.0f)
	{
		QSETF (self, fld::speed, 468517, E (G->other)->ad_corner_speed);
	}
	if (E (G->other)->ad_corner_route != 0.0f)
	{
		if ((E (G->other)->ad_corner_route == qk::ad_STATE_ROUTE1) &&
		    (float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET1))
		{
			self.set (&qfields::state, qk::ad_STATE_ROUTE1);
			// else if (other.ad_corner_route == ad_STATE_ROUTE2 &&
		}
		else
		{
			if ((E (G->other)->ad_corner_route == qk::ad_STATE_ROUTE2) &&
			    (float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET2))
			{
				self.set (&qfields::state, qk::ad_STATE_ROUTE2);
				// else if (other.ad_corner_route == ad_STATE_ROUTE3 &&
			}
			else
			{
				if ((E (G->other)->ad_corner_route == qk::ad_STATE_ROUTE3) &&
				    (float)((int)self->spawnflags & (int)qk::ad_PATHC_BACKLINK))
				{
					self.set (&qfields::state, qk::ad_STATE_ROUTE3);
				}
				else if (E (G->other)->ad_corner_route == qk::ad_STATE_EXACT)
				{
					self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_EXACT));
					self.set (&qfields::state, qk::ad_STATE_ROUTE1);
				}
				else if (E (G->other)->ad_corner_route == qk::ad_STATE_RANDOM)
				{
					if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_EXACT) != 0.0f)
					{
						self.set (&qfields::spawnflags, self->spawnflags - qk::ad_PATHC_EXACT);
					}
					self.set (&qfields::state, qk::ad_STATE_ROUTE1);
				}
			}
		}
		bi::dprint (qstr::corner);
		bi::dprint (self->targetname);
		bi::dprint (qstr::route);
		bi::dprint (bi::ftos (self->state));
		bi::dprint (qstr::nl);
	}
	else
	{
		float t0 = (float)((int)self->spawnflags & (int)qk::ad_PATHC_EXACT);
		int t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)self->spawnflags & (int)qk::ad_PATHC_TARGET2));
		}
		if (t0 && QF (t1))
		{
			if (self->state == qk::ad_STATE_ROUTE1)
			{
				self.set (&qfields::state, qk::ad_STATE_ROUTE2);
			}
			else
			{
				self.set (&qfields::state, qk::ad_STATE_ROUTE1);
			}
		}
	}
	if (G->ad_developer > 0.0f)
	{
		qc::ad_path_corner_updatearrow (self);
	}
}

// ad/ad_ai_pathcorner.qc:374
void ad_path_corner_stop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_stop);
	G->other.set (&qfields::ad_movetarget, G->world);
	G->other.set (&qfields::goalentity, G->world);
	G->other.set (&qfields::ad_pausetime, G->time + qk::ad_LARGE_TIMER);
	G->other.set (&qfields::think, E (G->other)->ad_th_stand);
	G->other.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_ai_pathcorner.qc:383
void ad_path_corner_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner_touch);
	if (qc::VR_Rules_PathCornerTouch () != 0.0f)
	{
		return;
	}
	// ONLY Monsters can use path corners
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	// Dead things don't need path guidance
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// In combat, no time to follow paths
	if (E (G->other)->enemy)
	{
		return;
	}
	// Suppose to follow this corner?
	if (E (G->other)->ad_movetarget != G->self)
	{
		return;
	}
	if ((E (G->other)->ad_classtype == qk::ad_CT_MONOGRE) || (E (G->other)->ad_classtype == qk::ad_CT_MONHOGRE))
	{
		if (qbi::random () > 0.5f)
		{
			qc::sound (G->other, qk::CHAN_VOICE, qstr::ogre_ogdrag_wav, 1.0f, qk::ATTN_IDLE);
		}
	}
	if (E (G->self)->ad_corner_event.id ())
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_corner_event.bits ())), G->other);
	}
	if (E (G->self)->ad_corner_pstate != 0.0f)
	{
		switch (qcpp_case (E (G->self)->ad_corner_pstate))
		{
			case -1:
				qc::ad_change_passivestate (G->other, 0.0f);
				break;
			case 1:
				qc::ad_change_passivestate (G->other, 1.0f);
				break;
			case 2:
				qc::ad_change_passivestate (G->other, 2.0f);
				break;
		}
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PATHC_DEADEND) != 0.0f)
	{
		qc::ad_path_corner_stop ();
	}
	if (!QI ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PATHC_TARGET1)))
	{
		qc::ad_path_corner_setuptargets (game::self ());
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PATHC_TARGET1) != 0.0f)
	{
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PATHC_TARGET2) != 0.0f)
		{
			if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_PATHC_EXACT) != 0.0f)
			{
				if (E (G->self)->state == qk::ad_STATE_ROUTE1)
				{
					G->other.set (&qfields::goalentity, E (G->self)->ad_movetarget);
				}
				else
				{
					G->other.set (&qfields::goalentity, E (G->self)->ad_movetarget2);
				}
			}
		}
		else
		{
			G->other.set (&qfields::goalentity, E (G->self)->ad_movetarget);
		}
		G->other.set (&qfields::ad_movetarget, E (G->other)->goalentity);
		if (E (G->self)->wait < 0.0f)
		{
			qc::ad_path_corner_stop ();
			return;
		}
		if (E (G->self)->wait > 0.0f)
		{
			G->other.set (&qfields::ad_pausetime, (G->time + E (G->self)->wait) + (qbi::random () * E (G->self)->delay));
			G->other.set (&qfields::think, E (G->other)->ad_th_stand);
			G->other.set (&qfields::nextthink, G->time + 0.0500000007f);
			return;
		}
		bi::vectoyaw (E (E (G->other)->goalentity)->origin - E (G->other)->origin);
		G->other.set (&qfields::ideal_yaw, F (OFS_RETURN));
		G->other.set (&qfields::ad_pausetime, 0.0f);
		return;
	}
	qc::ad_path_corner_stop ();
}

// ad/ad_ai_pathcorner.qc:451
void ad_path_corner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_path_corner);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_targetname_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (G->ad_developer > 0.0f)
	{
		// Top of Arrow (forward)
		self.set (&qfields::ad_headmdl, game::Str (G->ad_MODEL_CORNER1));
		// Bottom of Arrow (backward)
		self.set (&qfields::mdl, game::Str (G->ad_MODEL_CORNER2));
		bi::precache_model (self->ad_headmdl);
		bi::precache_model (self->mdl);
	}
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, 0.0f);
	}
	if (self->delay <= 0.0f)
	{
		self.set (&qfields::delay, 0.0f);
	}
	QSETF (self, fld::spawnflags, 468792, (float)((int)self->spawnflags & (int)qk::ad_PATHC_RESET));
	self.set (&qfields::ad_movetarget3, G->world);
	self.set (&qfields::ad_movetarget2, G->world);
	self.set (&qfields::ad_movetarget, G->world);
	// always touchable
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// Does not move
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// Self identification
	self.set (&qfields::ad_classtype, qk::ad_CT_PATHCORNER);
	// Size of trigger
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -16.0f), glm::vec3 (8.0f, 8.0f, 16.0f));
	// Useable by monsters
	self.set (&qfields::touch, game::Fn (fnum::ad_path_corner_touch));
	// Used by trigger events
	self.set (&qfields::use, game::Fn (fnum::ad_path_corner_use));
	if ((float)((int)self->spawnflags & (int)qk::ad_PATHC_EXACT) != 0.0f)
	{
		if ((self->state < qk::ad_STATE_ROUTE1) || (self->state > qk::ad_STATE_ROUTE3))
		{
			self.set (&qfields::state, qk::ad_STATE_ROUTE1);
		}
	}
	else
	{
		self.set (&qfields::state, qk::ad_STATE_ROUTE1);
	}
	if ((self->state == qk::ad_STATE_ROUTE2) && QCPP_SEQ (self->ad_target2, qstr::empty))
	{
		self.set (&qfields::state, qk::ad_STATE_ROUTE1);
	}
	self.set (&qfields::oldorigin, self->origin);
	if (bi::pointcontents (self->oldorigin) == qk::CONTENT_SOLID)
	{
		self.set (&qfields::lip, 8.0f);
		while (frame.turn () && (self->lip > 0.0f))
		{
			QSETF (self, fld::lip, 468853, self->lip - 1.0f);
			self.set (&qfields::oldorigin, self->oldorigin + glm::vec3 (0.0f, 0.0f, 8.0f));
			bi::pointcontents (self->oldorigin);
			if (!(F (OFS_RETURN) != qk::CONTENT_SOLID))
				continue;
			self.set (&qfields::lip, -1.0f);
		}
	}
	if (self->lip != -1.0f)
	{
		self.set (&qfields::oldorigin, self->origin);
	}
	if ((self->ad_corner_speed > 0.0f) && (self->speed == 0.0f))
	{
		self.set (&qfields::speed, self->ad_corner_speed);
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_PATHC_DEADEND));
	}
	self.set (&qfields::think, game::Fn (fnum::ad_path_corner_setuptargets));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
