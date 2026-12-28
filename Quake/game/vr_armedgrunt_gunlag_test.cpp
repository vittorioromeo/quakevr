// vr_armedgrunt_gunlag_test.cpp -- the game code of QuakeC's vr_armedgrunt_gunlag_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_gunlag_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int attack_finished = 475;
constexpr int think = 44;
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGL_PhaseName = 21259;
constexpr int VR_AGL_Way = 21260;
constexpr int VR_AGL_Step = 21261;
constexpr int VR_AGL_Spawn = 21262;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm backwards {73881}; // "backwards"
constexpr game::StrImm forward {73880}; // "forward"
constexpr game::StrImm gunlag_s_its_hand_drawn_on {73885}; // "gunlag: %s: its hand drawn on the spot"
constexpr game::StrImm gunlag_s_s_its_gun_stays {73886}; // "gunlag: %s %s: its gun stays with it (%.1f off, most %g)"
constexpr game::StrImm gunlag_s_s_s_biggest_frame {73884}; // "gunlag: %s %s: %s, biggest frame step %.2f (%g frames)"
constexpr game::StrImm hand_from_head_1f_1f_1f {73883}; // "hand from head %.1f %.1f %.1f, off %.1f %.1f %.1f, way %.1f"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm on_the_spot {73879}; // "on the spot"
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm vr_agl_prey {73882}; // "vr_agl_prey"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_gunlag_test.qc:34
game::Str VR_AGL_PhaseName (float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_PhaseName);
	if (xPhase == 0.0f)
	{
		return qstr::on_the_spot;
	}
	if (xPhase == 1.0f)
	{
		return qstr::forward;
	}
	if (xPhase == 2.0f)
	{
		return qstr::right;
	}
	if (xPhase == 3.0f)
	{
		return qstr::backwards;
	}
	return qstr::left;
}

// vr_armedgrunt_gunlag_test.qc:43
glm::vec3 VR_AGL_Way (float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_Way);
	if (xPhase == 1.0f)
	{
		return G->vr_agl_fw;
	}
	if (xPhase == 2.0f)
	{
		return G->vr_agl_right;
	}
	if (xPhase == 3.0f)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_agl_fw;
	}
	if (xPhase == 4.0f)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_agl_right;
	}
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_armedgrunt_gunlag_test.qc:53
void VR_AGL_Step (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_Step);
	qc::VR_AM_Anim (self, qk::VR_AM_A_RUN, G->vr_agl_i, game::Fn (fnum::VR_AGL_Step));
	G->vr_agl_i = qc::mod (G->vr_agl_i + 1.0f, 8.0f);
	// setorigin(self, self.origin + VR_AGL_Way(vr_agl_phase) * (VR_AGL_SPEED * 0.1));
	glm::vec3 v0 = self->origin;
	glm::vec3 v1 = qc::VR_AGL_Way (G->vr_agl_phase) * 12.0f;
	bi::setorigin (self, v0 + v1);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_ONGROUND));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_armedgrunt_gunlag_test.qc:62
void VR_AGL_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_Spawn);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	G->vr_agl_view = G->v_forward;
	// (its facing across your view: you see its side)
	G->vr_agl_fw = G->v_right;
	G->vr_agl_right = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward;
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	if (G->vr_agl_kind == 0.0f)
	{
		G->vr_agl_home = E (p)->origin + (G->vr_agl_view * 160.0f);
	}
	bi::setorigin (G->self, G->vr_agl_home);
	bi::vectoyaw (G->vr_agl_fw);
	QSETF (G->self, fld::angles_y, 743207, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, WID_NAILPISTOL);
	qc::VR_AM_Spawn (G->vr_agl_kind);
	G->vr_agt_grunt = G->self;
	G->self = Ent (oldself);
	G->vr_agt_step = 1.0f;
	G->vr_agl_t0 = G->time;
}

// vr_armedgrunt_gunlag_test.qc:85
void VR_AGL_Frame ()
{
	QCPP_ENTERF (21263);
	float t9 = F (87718); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGPT_Clear ();
		QSETF (p, fld::flags, 743225, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_agl_kind = 0.0f;
		G->vr_agl_prey = Ent (bi::spawn ().ofs ());
		QSETI (G->vr_agl_prey, fld::classname, 743230, qstr::vr_agl_prey.id ());
		qc::VR_AGL_Spawn ();
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if ((G->time - G->vr_agl_t0) < 1.0f)
		{
			// (its spawn's drop, its weapon in its hand)
			QCPP_LEAVE ();
			return;
		}
		QSETI (g_, fld::enemy, 743240, G->vr_agl_prey);
		// (its AI off from here: it may have turned to you meanwhile)
		bi::vectoyaw (G->vr_agl_fw);
		QSETF (g_, fld::angles_y, 743244, F (OFS_RETURN));
		QSETF (g_, fld::attack_finished, 743247, G->time + 1000.0f);
		G->vr_agl_i = 0.0f;
		QSETI (g_, fld::think, 743250, game::Fn (fnum::VR_AGL_Step));
		QSETF (g_, fld::nextthink, 743253, G->time + 0.100000001f);
		G->vr_agl_phase = 0.0f;
		G->vr_agl_shot = 0.0f;
		G->vr_agl_t0 = G->time;
		G->vr_agl_n = 0.0f;
		G->vr_agl_sum = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->vr_agl_jump = 0.0f;
		G->vr_agt_step = 2.0f;
		QCPP_LEAVE ();
		return;
	}
	bi::setorigin (G->vr_agl_prey, E (g_)->origin + (G->vr_agl_fw * 600.0f));
	glm::vec3 camera = G->vr_agl_home - (G->vr_agl_view * 80.0f);
	camera.z = E (p)->origin.z;
	bi::setorigin (Ent (p), camera);
	QSETV3 (p, fld::velocity, 743275, glm::vec3 (0.0f, 0.0f, 0.0f));
	float t = G->time - G->vr_agl_t0;
	// if(cvar_hget(cvarh_scratch1) == 1 && (t >= VR_AGL_PHASE_SECS * 0.5) && !vr_agl_shot)
	if ((qbi::cvar_hget (G->cvarh_scratch1) == 1.0f) && (t >= 0.800000012f) && (!G->vr_agl_shot))
	{
		// (its side at its place, as it crosses it)
		G->vr_agl_shot = 1.0f;
		bi::localcmd (qstr::screenshot_nl);
	}
	if (t >= qk::VR_AGL_SETTLE)
	{
		glm::vec3 rel = bi::weapondrawnpose (Ent (g_), 0.0f, 29.0f);
		if (qvne (rel, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			G->vr_agl_sum = G->vr_agl_sum + rel;
			G->vr_agl_n = G->vr_agl_n + 1.0f;
			if (G->vr_agl_n > 1.0f)
			{
				G->vr_agl_jump = qbi::max_ (G->vr_agl_jump, qbi::vlen (rel - G->vr_agl_last));
			}
			G->vr_agl_last = rel;
		}
	}
	if (t < qk::VR_AGL_PHASE_SECS)
	{
		QCPP_LEAVE ();
		return;
	}
	glm::vec3 mean = G->vr_agl_n != 0.0f ? G->vr_agl_sum * (1.0f / G->vr_agl_n) : glm::vec3 (0.0f, 0.0f, 0.0f);
	if (G->vr_agl_phase == 0.0f)
	{
		G->vr_agl_base = mean;
	}
	glm::vec3 off = mean - G->vr_agl_base;
	glm::vec3 wayM = glm::vec3 (0.0f, 0.0f, 0.0f);
	switch (qcpp_case (G->vr_agl_phase))
	{
		case 1:
			wayM = glm::vec3 (1.0f, 0.0f, 0.0f);
			break;
		case 2:
			wayM = glm::vec3 (0.0f, -1.0f, 0.0f);
			break;
		case 3:
			wayM = glm::vec3 (-1.0f, 0.0f, 0.0f);
			break;
		case 4:
			wayM = glm::vec3 (0.0f, 1.0f, 0.0f);
			break;
	}
	float along = qdot (off, wayM);
	int numbers = bi::sprintf (qstr::hand_from_head_1f_1f_1f, mean.x, mean.y, mean.z, off.x, off.y, off.z, along).id ();
	float t0 = qc::VR_AM_UiKindName (G->vr_agl_kind).bits ();
	int t90 = qc::VR_AGL_PhaseName (G->vr_agl_phase).id ();
	qc::VR_AGT_Print (game::Str (
	    QI (bi::sprintf (qstr::gunlag_s_s_s_biggest_frame, t0, QF (t90), numbers, G->vr_agl_jump, G->vr_agl_n).bits ())));
	if (G->vr_agl_phase == 0.0f)
	{
		I (OFS_RETURN) = qc::VR_AM_UiKindName (G->vr_agl_kind).id ();
		bi::sprintf (qstr::gunlag_s_its_hand_drawn_on, F (OFS_RETURN));
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (G->vr_agl_n > 40.0f));
	}
	else
	{
		t0 = qc::VR_AM_UiKindName (G->vr_agl_kind).bits ();
		int t1 = QI (qc::VR_AGL_PhaseName (G->vr_agl_phase).bits ());
		F (OFS_RETURN) = qbi::vlen (off);
		bi::sprintf (qstr::gunlag_s_s_its_gun_stays, t0, t1, F (OFS_RETURN), qk::VR_AGL_MOST);
		t0 = G->vr_agl_n > 40.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t9 = qbi::vlen (off) <= qk::VR_AGL_MOST;
		}
		qc::VR_AGT_Check (game::Str (t1), float (t0 && t9));
	}
	G->vr_agl_phase = G->vr_agl_phase + 1.0f;
	G->vr_agl_shot = 0.0f;
	G->vr_agl_t0 = G->time;
	G->vr_agl_n = 0.0f;
	G->vr_agl_sum = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_agl_jump = 0.0f;
	if (G->vr_agl_phase < qk::VR_AGL_PHASES)
	{
		// setorigin(g, vr_agl_home - VR_AGL_Way(vr_agl_phase) * (VR_AGL_SPEED * VR_AGL_PHASE_SECS * 0.5));
		glm::vec3 v0 = qc::VR_AGL_Way (G->vr_agl_phase) * 96.0f;
		bi::setorigin (Ent (g_), G->vr_agl_home - v0);
		QCPP_LEAVE ();
		return;
	}
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agl_kind = G->vr_agl_kind + 1.0f;
	if (G->vr_agl_kind < qk::VR_AM_COUNT)
	{
		qc::VR_AGL_Spawn ();
		QCPP_LEAVE ();
		return;
	}
	bi::remove (G->vr_agl_prey);
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
