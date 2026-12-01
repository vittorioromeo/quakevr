// ad_ai_tether.cpp -- the game code of QuakeC's ad/ad_ai_tether.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "gview/ad/ad_ai_tether.h"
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
constexpr int ad_display_tethersystem = 10111;
constexpr int ad_setup_tethersystem = 10112;
constexpr int ad_check_tethersystem = 10113;
constexpr int ad_check_tethertimer = 10114;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm active_no_nl {67582}; // ") Active (NO)\n"
constexpr game::StrImm active_yes_nl {67581}; // ") Active (YES)\n"
constexpr game::StrImm class_ {67580}; // "Class ("
constexpr game::StrImm dist_max {67583}; // "Dist Max ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enemy {67585}; // ") Enemy ("
constexpr game::StrImm nl {67579}; // "...............\n"
constexpr game::StrImm nl_2 {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_3 {62831}; // ")\n"
constexpr game::StrImm nl_4 {53510}; // "\n"
constexpr game::StrImm no_range_attack_for {67589}; // "........ No range attack for "
constexpr game::StrImm pause {67588}; // ") Pause ("
constexpr game::StrImm tether {67584}; // ") Tether ("
constexpr game::StrImm turn {67587}; // ") Turn ("
constexpr game::StrImm wait_time {67586}; // "Wait time ("
} // namespace qstr
using game::FnFrame;
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_tether.qc:32
void ad_display_tethersystem (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_tethersystem);
	glm::vec3 ad_org;
	// if (ad_targ.ad_tethertarg) {
	if (E(ad_targ)->ad_tethertarg)
	{
		// if (ad_targ.ad_tethertarg.ad_bsporigin) ad_org = ad_bmodel_origin(ad_targ.ad_tethertarg);
		if (E(E(ad_targ)->ad_tethertarg)->ad_bsporigin != 0.0f)
		{
			ad_org = qc::ad_bmodel_origin(E(ad_targ)->ad_tethertarg);
			// else ad_org = ad_targ.ad_tethertarg.origin;
		}
		else
		{
			ad_org = E(E(ad_targ)->ad_tethertarg)->origin;
			// else ad_org = ad_targ.origin;
		}
	}
	else
	{
		ad_org = E(ad_targ)->origin;
		// self.ad_tetherdist = vlen(ad_targ.origin - ad_org);
	}
	self.set (&qfields::ad_tetherdist, qbi::vlen(E(ad_targ)->origin - ad_org));
	// if (ad_targ.enemy) ad_targ.ad_tetherenemy = vlen(ad_targ.enemy.origin - ad_org);
	if (E(ad_targ)->enemy)
	{
		ad_targ.set (&qfields::ad_tetherenemy, qbi::vlen(E(E(ad_targ)->enemy)->origin - ad_org));
		// else ad_targ.ad_tetherenemy = 0;
	}
	else
	{
		ad_targ.set (&qfields::ad_tetherenemy, 0.0f);
		// dprint("\b[Tether system]\b\n");
	}
	bi::dprint (qstr::nl);
	// dprint("--------------------------------------\n");
	bi::dprint (qstr::nl_2);
	// dprint("Class ("); dprint(ad_targ.classname);
	bi::dprint (qstr::class_);
	bi::dprint (E(ad_targ)->classname);
	// if (ad_targ.ad_tethered) dprint(") Active (YES)\n");
	if (E(ad_targ)->ad_tethered != 0.0f)
	{
		bi::dprint (qstr::active_yes_nl);
		// else dprint(") Active (NO)\n");
	}
	else
	{
		bi::dprint (qstr::active_no_nl);
		// dprint("Dist Max ("); dprint(ftos(ad_targ.ad_tetherrange));
	}
	bi::dprint (qstr::dist_max);
	bi::dprint (bi::ftos (E(ad_targ)->ad_tetherrange));
	// dprint(") Tether ("); dprint(ftos(ad_targ.ad_tetherdist));
	bi::dprint (qstr::tether);
	bi::dprint (bi::ftos (E(ad_targ)->ad_tetherdist));
	// dprint(") Enemy ("); dprint(ftos(ad_targ.ad_tetherenemy));
	bi::dprint (qstr::enemy);
	bi::dprint (bi::ftos (E(ad_targ)->ad_tetherenemy));
	// dprint(")\n");
	bi::dprint (qstr::nl_3);
	// dprint("Wait time ("); dprint(ftos(ad_targ.ad_tetherwait));
	bi::dprint (qstr::wait_time);
	bi::dprint (bi::ftos (E(ad_targ)->ad_tetherwait));
	// dprint(") Turn ("); dprint(ftos(ad_targ.ad_tetherturn));
	bi::dprint (qstr::turn);
	bi::dprint (bi::ftos (E(ad_targ)->ad_tetherturn));
	// dprint(") Pause ("); dprint(ftos(ad_targ.ad_tetherpause));
	bi::dprint (qstr::pause);
	bi::dprint (bi::ftos (E(ad_targ)->ad_tetherpause));
	// dprint(")\n");
	bi::dprint (qstr::nl_3);
	// dprint("--------------------------------------\n");
	bi::dprint (qstr::nl_2);
	// };
}

// ad/ad_ai_tether.qc:69
void ad_setup_tethersystem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_tethersystem);
	// if (self.ad_tethertarget != "") {
	if (QI(QCPP_SNE(self->ad_tethertarget, qstr::empty)))
	{
		// if (!self.ad_th_missile) {
		if (!self->ad_th_missile)
		{
			// dprint("\b[TETHER]\b No range attack for ");
			bi::dprint (qstr::no_range_attack_for);
			// dprint(self.ad_tethertarget);
			bi::dprint (self->ad_tethertarget);
			// dprint("\n");
			bi::dprint (qstr::nl_4);
			// self.ad_tethertarget = "";
			self.set (&qfields::ad_tethertarget, qstr::empty);
			// return;
			return;
		}
		// self.ad_tethertarg = find(world, targetname, self.ad_tethertarget);
		self.set (&qfields::ad_tethertarg, bi::find (G->world, fld::targetname, self->ad_tethertarget));
		// if (self.ad_tethertarg != world) {
		if (self->ad_tethertarg != G->world)
		{
			// self.ad_tethered = ad_TRUE;
			self.set (&qfields::ad_tethered, G->TRUE_);
			// self.ad_tetherlock = ad_FALSE;
			self.set (&qfields::ad_tetherlock, 0.0f);
			// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_TETHER_RADIUS;
			if (self->ad_tetherrange < 32.0f)
			{
				self.set (&qfields::ad_tetherrange, G->VR_GRENSHOT_KNOCK_MIN_);
			}
			// if (self.ad_tetherwait <= 0) self.ad_tetherwait = ad_TETHER_WAIT;
			if (self->ad_tetherwait <= 0.0f)
			{
				self.set (&qfields::ad_tetherwait, G->IID_LAVA_NAILGUN_);
			}
			// self.ad_tetherdist = self.ad_tetherenemy = 0;
			self.set (&qfields::ad_tetherenemy, 0.0f);
			self.set (&qfields::ad_tetherdist, 0.0f);
			// self.ad_tethertimer = ad_LARGE_TIMER;
			self.set (&qfields::ad_tethertimer, G->ad_LARGE_TIMER);
			// if (!self.ad_th_tether) self.ad_th_tether = self.ad_th_missile;
			if (!self->ad_th_tether)
			{
				self.set (&qfields::ad_th_tether, self->ad_th_missile);
			}
			// self.ad_tethertarget = "";
			self.set (&qfields::ad_tethertarget, qstr::empty);
		}
		// };
	}
}

// ad/ad_ai_tether.qc:109
float ad_check_tethersystem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_tethersystem);
	float t0;
	glm::vec3 ad_org;
	// if (self.ad_tethered == ad_FALSE) return ad_FALSE;
	if (self->ad_tethered == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_tethertarg.ad_bsporigin) ad_org = ad_bmodel_origin(self.ad_tethertarg);
	if (E(self->ad_tethertarg)->ad_bsporigin != 0.0f)
	{
		ad_org = qc::ad_bmodel_origin(self->ad_tethertarg);
		// else ad_org = self.ad_tethertarg.origin;
	}
	else
	{
		ad_org = E(self->ad_tethertarg)->origin;
		// self.ad_tetherdist = vlen(self.origin - ad_org);
	}
	F(OFS_RETURN) = qbi::vlen(self->origin - ad_org);
	self.set (&qfields::ad_tetherdist, F(OFS_RETURN));
	// if (self.enemy) self.ad_tetherenemy = vlen(self.enemy.origin - ad_org);
	if (self->enemy)
	{
		F(OFS_RETURN) = qbi::vlen(E(self->enemy)->origin - ad_org);
		self.set (&qfields::ad_tetherenemy, F(OFS_RETURN));
		// else self.ad_tetherenemy = 0;
	}
	else
	{
		self.set (&qfields::ad_tetherenemy, 0.0f);
		// self.ad_tetherlock = ad_FALSE;
	}
	self.set (&qfields::ad_tetherlock, 0.0f);
	// if (self.ad_tetherdist < self.ad_tetherrange) return ad_FALSE;
	if (self->ad_tetherdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	// if (ad_infront(self.ad_tethertarg) && ad_infront(self.enemy))
	t0 = qc::ad_infront(self, self->ad_tethertarg);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(self, self->enemy);
	}
	if (t0 && F(OFS_RETURN))
	{
		// return ad_FALSE;
		return 0.0f;
	}
	// if (ad_enemy_vis) return ad_TRUE;
	if (G->ad_enemy_vis != 0.0f)
	{
		return G->TRUE_;
	}
	// if (self.ad_passive_mode) {
	if (self->ad_passive_mode != 0.0f)
	{
		// self.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
		self.set (&qfields::ad_passive_state, G->AID_LAVA_NAILS_);
		// return ad_FALSE;
		return 0.0f;
	}
	// if (self.ad_tetherpause > 0) {
	if (self->ad_tetherpause > 0.0f)
	{
		// if (random() <= self.ad_tetherpause) return ad_TRUE;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) <= self->ad_tetherpause)
		{
			return G->TRUE_;
		}
		// self.ad_tetherfocus = self.enemy; // Save for later
	}
	self.set (&qfields::ad_tetherfocus, self->enemy);
	// self.enemy = self.goalentity = self.ad_movetarget = world;
	self.set (&qfields::ad_movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::enemy, G->world);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	self.set (&qfields::ad_attack_state, G->TRUE_);
	// self.think = self.ad_th_stand;  // Wait for enemy
	self.set (&qfields::think, self->ad_th_stand);
	// self.ad_tethertimer = time + self.ad_tetherwait;
	self.set (&qfields::ad_tethertimer, G->time + self->ad_tetherwait);
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_tether.qc:166
void ad_check_tethertimer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_tethertimer);
	float t0;
	// if (self.ad_tethered == ad_FALSE) return;  // System active?
	if (self->ad_tethered == G->cVR_OffHand)
	{
		return;
	}
	// if (!self.ad_tethertarg) return;   // No target active
	if (!self->ad_tethertarg)
	{
		return;
	}
	// if (self.enemy) return;     // In combat?
	if (self->enemy)
	{
		return;
	}
	// if (self.ad_tethertimer < time) {
	if (self->ad_tethertimer < G->time)
	{
		// self.ad_tetherlock = ad_FALSE;   // Make sure not set
		self.set (&qfields::ad_tetherlock, 0.0f);
		// self.goalentity = self.ad_movetarget = self.ad_tethertarg;
		t0 = self->ad_tethertarg.bits ();
		self.set (&qfields::ad_movetarget, Ent (QI(t0)));
		self.set (&qfields::goalentity, Ent (QI(t0)));
		// self.ad_tethertimer = ad_LARGE_TIMER;  // Timer no longer needed
		self.set (&qfields::ad_tethertimer, G->ad_LARGE_TIMER);
		// self.ad_pausetime = 0;     // Start walking
		self.set (&qfields::ad_pausetime, 0.0f);
		// };
		return;
	}
	// if (self.ad_tetherturn && self.ad_tetherfocus) {
	t0 = self->ad_tetherturn;
	if (t0 && self->ad_tetherfocus.bits ())
	{
		// self.ideal_yaw = vectoyaw(self.ad_tetherfocus.origin - self.origin);
		self.set (&qfields::ideal_yaw, bi::vectoyaw (E(self->ad_tetherfocus)->origin - self->origin));
		// ChangeYaw ();
		bi::ChangeYaw ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_display_tethersystem ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_tethersystem (game::self (), Ent (I(OFS_PARM0)));
	QCPP_DONEG();
}
void ad_setup_tethersystem ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_tethersystem (game::self ());
	QCPP_DONEG();
}
void ad_check_tethersystem ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_tethersystem (game::self ());
}
void ad_check_tethertimer ()
{
	float *const qg = qcvm->globals;
	qc::ad_check_tethertimer (game::self ());
	QCPP_DONEG();
}
} // namespace qct
