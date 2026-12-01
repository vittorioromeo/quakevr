// vr_armedgrunt_gunlag_test.cpp -- the game code of QuakeC's vr_armedgrunt_gunlag_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_gunlag_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// if(xPhase == 0) { return "on the spot"; }
	if (xPhase == 0.0f)
	{
		return qstr::on_the_spot;
	}
	// if(xPhase == 1) { return "forward"; }
	if (xPhase == 1.0f)
	{
		return qstr::forward;
	}
	// if(xPhase == 2) { return "right"; }
	if (xPhase == 2.0f)
	{
		return qstr::right;
	}
	// if(xPhase == 3) { return "backwards"; }
	if (xPhase == 3.0f)
	{
		return qstr::backwards;
	}
	// return "left";
	return qstr::left;
}

// vr_armedgrunt_gunlag_test.qc:43
glm::vec3 VR_AGL_Way (float xPhase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_Way);
	// if(xPhase == 1) { return vr_agl_fw; }
	if (xPhase == 1.0f)
	{
		return G->vr_agl_fw;
	}
	// if(xPhase == 2) { return vr_agl_right; }
	if (xPhase == 2.0f)
	{
		return G->vr_agl_right;
	}
	// if(xPhase == 3) { return -vr_agl_fw; }
	if (xPhase == 3.0f)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_agl_fw;
	}
	// if(xPhase == 4) { return -vr_agl_right; }
	if (xPhase == 4.0f)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_agl_right;
	}
	// return '0 0 0';
	return glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_armedgrunt_gunlag_test.qc:53
void VR_AGL_Step (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_Step);
	glm::vec3 v0, v1;
	// VR_AM_Anim(VR_AM_A_RUN, vr_agl_i, VR_AGL_Step);
	qc::VR_AM_Anim (self, G->cVR_OffHand, G->vr_agl_i, G->VR_AGL_Step);
	// vr_agl_i = (vr_agl_i + 1) % 8;
	G->vr_agl_i = qc::mod (G->vr_agl_i + 1.0f, 8.0f);
	// setorigin(self, self.origin + VR_AGL_Way(vr_agl_phase) * (VR_AGL_SPEED * 0.1));
	v0 = self->origin;
	v1 = qc::VR_AGL_Way (G->vr_agl_phase) * 12.0f;
	bi::setorigin (self, v0 + v1);
	// self.flags = self.flags | FL_ONGROUND;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_ONGROUND_));
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_armedgrunt_gunlag_test.qc:62
void VR_AGL_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGL_Spawn);
	int p, oldself;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vr_agl_view = v_forward;
	G->vr_agl_view = G->v_forward;
	// vr_agl_fw = v_right; // (its facing across your view: you see its side)
	G->vr_agl_fw = G->v_right;
	// vr_agl_right = -v_forward;
	G->vr_agl_right = glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// if(vr_agl_kind == 0)
	if (G->vr_agl_kind == 0.0f)
	{
		// vr_agl_home = p.origin + vr_agl_view * 160;
		G->vr_agl_home = E (p)->origin + (G->vr_agl_view * 160.0f);
	}
	// setorigin(self, vr_agl_home);
	bi::setorigin (G->self, G->vr_agl_home);
	// self.angles_y = vectoyaw(vr_agl_fw);
	bi::vectoyaw (G->vr_agl_fw);
	QSETF (G->self, fld::angles_y, 743207, F (OFS_RETURN));
	// self.weapon = WID_NAILPISTOL;
	game::self ().set (&qfields::weapon, 29.0f);
	// VR_AM_Spawn(vr_agl_kind);
	qc::VR_AM_Spawn (G->vr_agl_kind);
	// vr_agt_grunt = self;
	G->vr_agt_grunt = G->self;
	// self = oldself;
	G->self = Ent (oldself);
	// vr_agt_step = 1;
	G->vr_agt_step = 1.0f;
	// vr_agl_t0 = time;
	G->vr_agl_t0 = G->time;
	// };
}

// vr_armedgrunt_gunlag_test.qc:85
void VR_AGL_Frame ()
{
	QCPP_ENTERF (21263);
	float t9 = F (87718); // (read before written on a path: the VM's slot)
	float t, along, t0;
	int p, g_, numbers, t1;
	glm::vec3 camera, rel, mean, ternary, off, wayM, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags | FL_NOTARGET;
		QSETF (p, fld::flags, 743225, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agl_kind = 0;
		G->vr_agl_kind = 0.0f;
		// vr_agl_prey = spawn();
		G->vr_agl_prey = Ent (bi::spawn ().ofs ());
		// vr_agl_prey.classname = "vr_agl_prey";
		QSETI (G->vr_agl_prey, fld::classname, 743230, qstr::vr_agl_prey.id ());
		// VR_AGL_Spawn();
		qc::VR_AGL_Spawn ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time - vr_agl_t0 < 1)
		if ((G->time - G->vr_agl_t0) < 1.0f)
		{
			// return; // (its spawn's drop, its weapon in its hand)
			QCPP_LEAVE ();
			return;
		}
		// g.enemy = vr_agl_prey;
		QSETI (g_, fld::enemy, 743240, G->vr_agl_prey);
		// g.angles_y = vectoyaw(vr_agl_fw); // (its AI off from here: it may have turned to you meanwhile)
		bi::vectoyaw (G->vr_agl_fw);
		QSETF (g_, fld::angles_y, 743244, F (OFS_RETURN));
		// g.attack_finished = time + 1000;
		QSETF (g_, fld::attack_finished, 743247, G->time + 1000.0f);
		// vr_agl_i = 0;
		G->vr_agl_i = 0.0f;
		// g.think = VR_AGL_Step;
		QSETI (g_, fld::think, 743250, G->VR_AGL_Step);
		// g.nextthink = time + 0.1;
		QSETF (g_, fld::nextthink, 743253, G->time + 0.100000001f);
		// vr_agl_phase = 0;
		G->vr_agl_phase = 0.0f;
		// vr_agl_shot = FALSE;
		G->vr_agl_shot = G->cVR_OffHand;
		// vr_agl_t0 = time;
		G->vr_agl_t0 = G->time;
		// vr_agl_n = 0;
		G->vr_agl_n = 0.0f;
		// vr_agl_sum = '0 0 0';
		G->vr_agl_sum = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vr_agl_jump = 0;
		G->vr_agl_jump = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// setorigin(vr_agl_prey, g.origin + vr_agl_fw * 600);
	bi::setorigin (G->vr_agl_prey, E (g_)->origin + (G->vr_agl_fw * 600.0f));
	// vector camera = vr_agl_home - vr_agl_view * 80;
	camera = G->vr_agl_home - (G->vr_agl_view * 80.0f);
	// camera_z = p.origin_z;
	camera.z = E (p)->origin.z;
	// setorigin(p, camera);
	bi::setorigin (Ent (p), camera);
	// p.velocity = '0 0 0';
	QSETV3 (p, fld::velocity, 743275, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float t = time - vr_agl_t0;
	t = G->time - G->vr_agl_t0;
	// if(cvar_hget(cvarh_scratch1) == 1 && (t >= VR_AGL_PHASE_SECS * 0.5) && !vr_agl_shot)
	t0 = qbi::cvar_hget (G->cvarh_scratch1) == 1.0f;
	t0 = t0 && (t >= 0.800000012f);
	if (t0 && (!G->vr_agl_shot))
	{
		// vr_agl_shot = TRUE; // (its side at its place, as it crosses it)
		G->vr_agl_shot = G->TRUE_;
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
	}
	// if(t >= VR_AGL_SETTLE)
	if (t >= G->cVR_Forcegrab_AfterFoe)
	{
		// vector rel = weapondrawnpose(g, 0, 29);
		rel = bi::weapondrawnpose (Ent (g_), 0.0f, 29.0f);
		// if(rel != '0 0 0')
		if (qvne (rel, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// vr_agl_sum = vr_agl_sum + rel;
			G->vr_agl_sum = G->vr_agl_sum + rel;
			// vr_agl_n = vr_agl_n + 1;
			G->vr_agl_n = G->vr_agl_n + 1.0f;
			// if(vr_agl_n > 1)
			if (G->vr_agl_n > 1.0f)
			{
				// vr_agl_jump = max(vr_agl_jump, vlen(rel - vr_agl_last));
				G->vr_agl_jump = qbi::max_ (G->vr_agl_jump, qbi::vlen (rel - G->vr_agl_last));
			}
			// vr_agl_last = rel;
			G->vr_agl_last = rel;
		}
		// if(t < VR_AGL_PHASE_SECS)
	}
	if (t < G->VR_AGL_PHASE_SECS_)
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// vector mean = vr_agl_n ? vr_agl_sum * (1 / vr_agl_n) : '0 0 0';
	if (G->vr_agl_n != 0.0f)
	{
		ternary = G->vr_agl_sum * (1.0f / G->vr_agl_n);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	mean = ternary;
	// if(vr_agl_phase == 0)
	if (G->vr_agl_phase == 0.0f)
	{
		// vr_agl_base = mean;
		G->vr_agl_base = mean;
	}
	// vector off = mean - vr_agl_base;
	off = mean - G->vr_agl_base;
	// vector wayM = '0 0 0';
	wayM = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(vr_agl_phase == 1) { wayM = '1 0 0'; }
	switch (qcpp_case (G->vr_agl_phase))
	{
		case 1:
			wayM = glm::vec3 (1.0f, 0.0f, 0.0f);
			// else if(vr_agl_phase == 2) { wayM = '0 -1 0'; }
			break;
		case 2:
			wayM = glm::vec3 (0.0f, -1.0f, 0.0f);
			// else if(vr_agl_phase == 3) { wayM = '-1 0 0'; }
			break;
		case 3:
			wayM = glm::vec3 (-1.0f, 0.0f, 0.0f);
			// else if(vr_agl_phase == 4) { wayM = '0 1 0'; }
			break;
		case 4:
			wayM = glm::vec3 (0.0f, 1.0f, 0.0f);
			break;
	}
	// float along = off * wayM;
	along = qdot (off, wayM);
	// off_z, along);
	numbers = bi::sprintf (qstr::hand_from_head_1f_1f_1f, mean.x, mean.y, mean.z, off.x, off.y, off.z, along).id ();
	// VR_AGT_Print(sprintf("gunlag: %s %s: %s, biggest frame step %.2f (%g frames)", VR_AM_UiKindName(vr_agl_kind),
	// VR_AGL_PhaseName(vr_agl_phase), numbers, vr_agl_jump, vr_agl_n));
	t0 = qc::VR_AM_UiKindName (G->vr_agl_kind).bits ();
	I (OFS_RETURN) = qc::VR_AGL_PhaseName (G->vr_agl_phase).id ();
	qc::VR_AGT_Print (game::Str (QI (
	    bi::sprintf (qstr::gunlag_s_s_s_biggest_frame, t0, F (OFS_RETURN), numbers, G->vr_agl_jump, G->vr_agl_n).bits ())));
	// if(vr_agl_phase == 0)
	if (G->vr_agl_phase == 0.0f)
	{
		// VR_AGT_Check(sprintf("gunlag: %s: its hand drawn on the spot", VR_AM_UiKindName(vr_agl_kind)), vr_agl_n > 40);
		I (OFS_RETURN) = qc::VR_AM_UiKindName (G->vr_agl_kind).id ();
		bi::sprintf (qstr::gunlag_s_its_hand_drawn_on, F (OFS_RETURN));
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (G->vr_agl_n > 40.0f));
		// else
		// VR_AGT_Check(sprintf("gunlag: %s %s: its gun stays with it (%.1f off, most %g)", VR_AM_UiKindName(vr_agl_kind),
	}
	else
	{
		// VR_AGL_PhaseName(vr_agl_phase), vlen(off), VR_AGL_MOST), (vr_agl_n > 40) && (vlen(off) <= VR_AGL_MOST));
		t0 = qc::VR_AM_UiKindName (G->vr_agl_kind).bits ();
		t1 = QI (qc::VR_AGL_PhaseName (G->vr_agl_phase).bits ());
		F (OFS_RETURN) = qbi::vlen (off);
		bi::sprintf (qstr::gunlag_s_s_its_gun_stays, t0, t1, F (OFS_RETURN), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t0 = G->vr_agl_n > 40.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t9 = qbi::vlen (off) <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		qc::VR_AGT_Check (game::Str (t1), float (t0 && t9));
		// vr_agl_phase = vr_agl_phase + 1;
	}
	G->vr_agl_phase = G->vr_agl_phase + 1.0f;
	// vr_agl_shot = FALSE;
	G->vr_agl_shot = G->cVR_OffHand;
	// vr_agl_t0 = time;
	G->vr_agl_t0 = G->time;
	// vr_agl_n = 0;
	G->vr_agl_n = 0.0f;
	// vr_agl_sum = '0 0 0';
	G->vr_agl_sum = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_agl_jump = 0;
	G->vr_agl_jump = 0.0f;
	// if(vr_agl_phase < VR_AGL_PHASES)
	if (G->vr_agl_phase < G->AID_LAVA_NAILS_)
	{
		// setorigin(g, vr_agl_home - VR_AGL_Way(vr_agl_phase) * (VR_AGL_SPEED * VR_AGL_PHASE_SECS * 0.5));
		v0 = qc::VR_AGL_Way (G->vr_agl_phase) * 96.0f;
		bi::setorigin (Ent (g_), G->vr_agl_home - v0);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agl_kind = vr_agl_kind + 1;
	G->vr_agl_kind = G->vr_agl_kind + 1.0f;
	// if(vr_agl_kind < VR_AM_COUNT)
	if (G->vr_agl_kind < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_AGL_Spawn();
		qc::VR_AGL_Spawn ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// remove(vr_agl_prey);
	bi::remove (G->vr_agl_prey);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGL_PhaseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGL_PhaseName (F (OFS_PARM0)).id ();
}
void VR_AGL_Way ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGL_Way (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AGL_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGL_Step (game::self ());
	QCPP_DONEG ();
}
void VR_AGL_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGL_Spawn ();
	QCPP_DONEG ();
}
void VR_AGL_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGL_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
