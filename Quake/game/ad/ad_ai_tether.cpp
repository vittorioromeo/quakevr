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
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_display_tethersystem = 10111;
constexpr int ad_setup_tethersystem = 10112;
constexpr int ad_check_tethersystem = 10113;
constexpr int ad_check_tethertimer = 10114;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_ai_tether.qc:32
void ad_display_tethersystem (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_tethersystem, 2);
	const Ent self = game::self ();
	glm::vec3 ad_org;
	// if (ad_targ.ad_tethertarg) {
	if (E(ad_targ)->ad_tethertarg)
	{
		// if (ad_targ.ad_tethertarg.ad_bsporigin) ad_org = ad_bmodel_origin(ad_targ.ad_tethertarg);
		if (E(E(ad_targ)->ad_tethertarg)->ad_bsporigin != 0.0f)
		{
			ad_org = qc::ad_bmodel_origin(QI(E(ad_targ)->ad_tethertarg.bits ()));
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
	F(OFS_RETURN) = qbi::vlen(E(ad_targ)->origin - ad_org);
	self.set (&qfields::ad_tetherdist, F(OFS_RETURN));
	// if (ad_targ.enemy) ad_targ.ad_tetherenemy = vlen(ad_targ.enemy.origin - ad_org);
	if (E(ad_targ)->enemy)
	{
		F(OFS_RETURN) = qbi::vlen(E(E(ad_targ)->enemy)->origin - ad_org);
		Ent (ad_targ).set (&qfields::ad_tetherenemy, F(OFS_RETURN));
		// else ad_targ.ad_tetherenemy = 0;
	}
	else
	{
		Ent (ad_targ).set (&qfields::ad_tetherenemy, 0.0f);
		// dprint("\b[Tether system]\b\n");
	}
	QBUILTIN(qb::dprint, QSTR(67579, "...............\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// dprint("Class ("); dprint(ad_targ.classname);
	QBUILTIN(qb::dprint, QSTR(67580, "Class ("));
	QBUILTIN(qb::dprint, E(ad_targ)->classname.bits ());
	// if (ad_targ.ad_tethered) dprint(") Active (YES)\n");
	if (E(ad_targ)->ad_tethered != 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67581, ") Active (YES)\n"));
		// else dprint(") Active (NO)\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67582, ") Active (NO)\n"));
		// dprint("Dist Max ("); dprint(ftos(ad_targ.ad_tetherrange));
	}
	QBUILTIN(qb::dprint, QSTR(67583, "Dist Max ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_tetherrange));
	// dprint(") Tether ("); dprint(ftos(ad_targ.ad_tetherdist));
	QBUILTIN(qb::dprint, QSTR(67584, ") Tether ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_tetherdist));
	// dprint(") Enemy ("); dprint(ftos(ad_targ.ad_tetherenemy));
	QBUILTIN(qb::dprint, QSTR(67585, ") Enemy ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_tetherenemy));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// dprint("Wait time ("); dprint(ftos(ad_targ.ad_tetherwait));
	QBUILTIN(qb::dprint, QSTR(67586, "Wait time ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_tetherwait));
	// dprint(") Turn ("); dprint(ftos(ad_targ.ad_tetherturn));
	QBUILTIN(qb::dprint, QSTR(67587, ") Turn ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_tetherturn));
	// dprint(") Pause ("); dprint(ftos(ad_targ.ad_tetherpause));
	QBUILTIN(qb::dprint, QSTR(67588, ") Pause ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_targ)->ad_tetherpause));
	// dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// };
}

// ad/ad_ai_tether.qc:69
void ad_setup_tethersystem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_tethersystem, 3);
	const Ent self = game::self ();
	// if (self.ad_tethertarget != "") {
	if (QI(QCPP_SNE(self->ad_tethertarget, QSTR(53425, ""))))
	{
		// if (!self.ad_th_missile) {
		if (!self->ad_th_missile)
		{
			// dprint("\b[TETHER]\b No range attack for ");
			QBUILTIN(qb::dprint, QSTR(67589, "........ No range attack for "));
			// dprint(self.ad_tethertarget);
			QBUILTIN(qb::dprint, self->ad_tethertarget.bits ());
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// self.ad_tethertarget = "";
			self.set (&qfields::ad_tethertarget, game::Str (QSTR(53425, "")));
			// return;
			return;
		}
		// self.ad_tethertarg = find(world, targetname, self.ad_tethertarget);
		QBUILTIN(qb::find, G->world, fld::targetname, self->ad_tethertarget.bits ());
		self.set (&qfields::ad_tethertarg, Ent (I(OFS_RETURN)));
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
			self.set (&qfields::ad_tethertarget, game::Str (QSTR(53425, "")));
		}
		// };
	}
}

// ad/ad_ai_tether.qc:109
float ad_check_tethersystem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_tethersystem, 3);
	const Ent self = game::self ();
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
		ad_org = qc::ad_bmodel_origin(QI(self->ad_tethertarg.bits ()));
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
	t0 = qc::ad_infront(QI(self->ad_tethertarg.bits ()));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(self->enemy.bits ()));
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
void ad_check_tethertimer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_tethertimer, 3);
	const Ent self = game::self ();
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
		QBUILTIN(qb::vectoyaw, E(self->ad_tetherfocus)->origin - self->origin);
		self.set (&qfields::ideal_yaw, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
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
	qc::ad_display_tethersystem (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_setup_tethersystem ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_tethersystem ();
	QCPP_DONEG();
}
void ad_check_tethersystem ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_tethersystem ();
}
void ad_check_tethertimer ()
{
	float *const qg = qcvm->globals;
	qc::ad_check_tethertimer ();
	QCPP_DONEG();
}
} // namespace qct
