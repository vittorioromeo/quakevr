// ad_ai_tether.cpp -- the game code of QuakeC's ad/ad_ai_tether.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_tetherdist = 3847;
constexpr int ad_tetherenemy = 3848;
constexpr int ad_tethertarget = 3842;
constexpr int targetname = 91;
constexpr int ad_tethertarg = 3843;
constexpr int ad_tethered = 3845;
constexpr int ad_tetherlock = 3090;
constexpr int ad_tetherrange = 3846;
constexpr int ad_tetherwait = 3849;
constexpr int ad_tethertimer = 3850;
constexpr int ad_th_tether = 3844;
constexpr int ad_passive_state = 3835;
constexpr int ad_tetherfocus = 3853;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int enemy = 75;
constexpr int ad_attack_state = 3032;
constexpr int think = 44;
constexpr int ad_pausetime = 3063;
constexpr int ideal_yaw = 85;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int vectoyaw = 12;
constexpr int ChangeYaw = 43;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_tether.qc:32
void ad_display_tethersystem (int ad_targ)
{
	QCPP_ENTERF(10111, 2);
	glm::vec3 ad_org;
	// if (ad_targ.ad_tethertarg) {
	if (E(ad_targ)->ad_tethertarg)
	{
		// if (ad_targ.ad_tethertarg.ad_bsporigin) ad_org = ad_bmodel_origin(ad_targ.ad_tethertarg);
		if (E(E(ad_targ)->ad_tethertarg)->ad_bsporigin != 0.0f)
		{
			ad_org = qc::ad_bmodel_origin(QI(QF(E(ad_targ)->ad_tethertarg)));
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
	QSETF(G->self, fld::ad_tetherdist, 467701, F(OFS_RETURN));
	// if (ad_targ.enemy) ad_targ.ad_tetherenemy = vlen(ad_targ.enemy.origin - ad_org);
	if (E(ad_targ)->enemy)
	{
		F(OFS_RETURN) = qbi::vlen(E(E(ad_targ)->enemy)->origin - ad_org);
		QSETF(ad_targ, fld::ad_tetherenemy, 467709, F(OFS_RETURN));
		// else ad_targ.ad_tetherenemy = 0;
	}
	else
	{
		QSETF(ad_targ, fld::ad_tetherenemy, 467712, 0.0f);
		// dprint("\b[Tether system]\b\n");
	}
	QBUILTIN(qb::dprint, QSTR(67579, "...............\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// dprint("Class ("); dprint(ad_targ.classname);
	QBUILTIN(qb::dprint, QSTR(67580, "Class ("));
	QBUILTIN(qb::dprint, QF(E(ad_targ)->classname));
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
	QCPP_LEAVE(); return;
}

// ad/ad_ai_tether.qc:69
void ad_setup_tethersystem ()
{
	QCPP_ENTERF(10112, 3);
	// if (self.ad_tethertarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_tethertarget, QSTR(53425, ""))))
	{
		// if (!self.ad_th_missile) {
		if (!E(G->self)->ad_th_missile)
		{
			// dprint("\b[TETHER]\b No range attack for ");
			QBUILTIN(qb::dprint, QSTR(67589, "........ No range attack for "));
			// dprint(self.ad_tethertarget);
			QBUILTIN(qb::dprint, QF(E(G->self)->ad_tethertarget));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// self.ad_tethertarget = "";
			QSETI(G->self, fld::ad_tethertarget, 467784, QSTR(53425, ""));
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_tethertarg = find(world, targetname, self.ad_tethertarget);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_tethertarget));
		QSETI(G->self, fld::ad_tethertarg, 467791, I(OFS_RETURN));
		// if (self.ad_tethertarg != world) {
		if (E(G->self)->ad_tethertarg != G->world)
		{
			// self.ad_tethered = ad_TRUE;
			QSETF(G->self, fld::ad_tethered, 467796, G->TRUE_);
			// self.ad_tetherlock = ad_FALSE;
			QSETF(G->self, fld::ad_tetherlock, 467798, 0.0f);
			// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_TETHER_RADIUS;
			if (E(G->self)->ad_tetherrange < 32.0f)
			{
				QSETF(G->self, fld::ad_tetherrange, 467803, G->VR_GRENSHOT_KNOCK_MIN_);
			}
			// if (self.ad_tetherwait <= 0) self.ad_tetherwait = ad_TETHER_WAIT;
			if (E(G->self)->ad_tetherwait <= 0.0f)
			{
				QSETF(G->self, fld::ad_tetherwait, 467808, G->IID_LAVA_NAILGUN_);
			}
			// self.ad_tetherdist = self.ad_tetherenemy = 0;
			QSETF(G->self, fld::ad_tetherenemy, 467810, 0.0f);
			QSETF(G->self, fld::ad_tetherdist, 467812, 0.0f);
			// self.ad_tethertimer = ad_LARGE_TIMER;
			QSETF(G->self, fld::ad_tethertimer, 467814, G->ad_LARGE_TIMER);
			// if (!self.ad_th_tether) self.ad_th_tether = self.ad_th_missile;
			if (!E(G->self)->ad_th_tether)
			{
				QSETI(G->self, fld::ad_th_tether, 467819, E(G->self)->ad_th_missile);
			}
			// self.ad_tethertarget = "";
			QSETI(G->self, fld::ad_tethertarget, 467821, QSTR(53425, ""));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_tether.qc:109
float ad_check_tethersystem ()
{
	QCPP_ENTERF(10113, 3);
	float t0;
	glm::vec3 ad_org;
	// if (self.ad_tethered == ad_FALSE) return ad_FALSE;
	if (E(G->self)->ad_tethered == G->cVR_OffHand)
	{
		return QRET(0.0f);
	}
	// if (self.ad_tethertarg.ad_bsporigin) ad_org = ad_bmodel_origin(self.ad_tethertarg);
	if (E(E(G->self)->ad_tethertarg)->ad_bsporigin != 0.0f)
	{
		ad_org = qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_tethertarg)));
		// else ad_org = self.ad_tethertarg.origin;
	}
	else
	{
		ad_org = E(E(G->self)->ad_tethertarg)->origin;
		// self.ad_tetherdist = vlen(self.origin - ad_org);
	}
	F(OFS_RETURN) = qbi::vlen(E(G->self)->origin - ad_org);
	QSETF(G->self, fld::ad_tetherdist, 467841, F(OFS_RETURN));
	// if (self.enemy) self.ad_tetherenemy = vlen(self.enemy.origin - ad_org);
	if (E(G->self)->enemy)
	{
		F(OFS_RETURN) = qbi::vlen(E(E(G->self)->enemy)->origin - ad_org);
		QSETF(G->self, fld::ad_tetherenemy, 467849, F(OFS_RETURN));
		// else self.ad_tetherenemy = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_tetherenemy, 467852, 0.0f);
		// self.ad_tetherlock = ad_FALSE;
	}
	QSETF(G->self, fld::ad_tetherlock, 467854, 0.0f);
	// if (self.ad_tetherdist < self.ad_tetherrange) return ad_FALSE;
	if (E(G->self)->ad_tetherdist < E(G->self)->ad_tetherrange)
	{
		return QRET(0.0f);
	}
	// if (ad_infront(self.ad_tethertarg) && ad_infront(self.enemy))
	t0 = qc::ad_infront(QI(QF(E(G->self)->ad_tethertarg)));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_infront(QI(QF(E(G->self)->enemy)));
	}
	if (t0 && F(OFS_RETURN))
	{
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// if (ad_enemy_vis) return ad_TRUE;
	if (G->ad_enemy_vis != 0.0f)
	{
		return QRET(G->TRUE_);
	}
	// if (self.ad_passive_mode) {
	if (E(G->self)->ad_passive_mode != 0.0f)
	{
		// self.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
		QSETF(G->self, fld::ad_passive_state, 467877, G->AID_LAVA_NAILS_);
		// return ad_FALSE;
		return QRET(0.0f);
	}
	// if (self.ad_tetherpause > 0) {
	if (E(G->self)->ad_tetherpause > 0.0f)
	{
		// if (random() <= self.ad_tetherpause) return ad_TRUE;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) <= E(G->self)->ad_tetherpause)
		{
			return QRET(G->TRUE_);
		}
		// self.ad_tetherfocus = self.enemy; // Save for later
	}
	QSETI(G->self, fld::ad_tetherfocus, 467889, E(G->self)->enemy);
	// self.enemy = self.goalentity = self.ad_movetarget = world;
	QSETI(G->self, fld::ad_movetarget, 467891, G->world);
	QSETI(G->self, fld::goalentity, 467893, G->world);
	QSETI(G->self, fld::enemy, 467895, G->world);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	QSETF(G->self, fld::ad_attack_state, 467897, G->TRUE_);
	// self.think = self.ad_th_stand;  // Wait for enemy
	QSETI(G->self, fld::think, 467900, E(G->self)->ad_th_stand);
	// self.ad_tethertimer = time + self.ad_tetherwait;
	QSETF(G->self, fld::ad_tethertimer, 467904, G->time + E(G->self)->ad_tetherwait);
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_tether.qc:166
void ad_check_tethertimer ()
{
	QCPP_ENTERF(10114, 3);
	float t0;
	// if (self.ad_tethered == ad_FALSE) return;  // System active?
	if (E(G->self)->ad_tethered == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_tethertarg) return;   // No target active
	if (!E(G->self)->ad_tethertarg)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy) return;     // In combat?
	if (E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_tethertimer < time) {
	if (E(G->self)->ad_tethertimer < G->time)
	{
		// self.ad_tetherlock = ad_FALSE;   // Make sure not set
		QSETF(G->self, fld::ad_tetherlock, 467920, 0.0f);
		// self.goalentity = self.ad_movetarget = self.ad_tethertarg;
		t0 = QF(E(G->self)->ad_tethertarg);
		QSETI(G->self, fld::ad_movetarget, 467923, QI(t0));
		QSETI(G->self, fld::goalentity, 467925, QI(t0));
		// self.ad_tethertimer = ad_LARGE_TIMER;  // Timer no longer needed
		QSETF(G->self, fld::ad_tethertimer, 467927, G->ad_LARGE_TIMER);
		// self.ad_pausetime = 0;     // Start walking
		QSETF(G->self, fld::ad_pausetime, 467929, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_tetherturn && self.ad_tetherfocus) {
	t0 = E(G->self)->ad_tetherturn;
	if (t0 && QF(E(G->self)->ad_tetherfocus))
	{
		// self.ideal_yaw = vectoyaw(self.ad_tetherfocus.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(E(G->self)->ad_tetherfocus)->origin - E(G->self)->origin);
		QSETF(G->self, fld::ideal_yaw, 467942, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
	}
	// };
	QCPP_LEAVE(); return;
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
