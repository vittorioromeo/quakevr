// ad_ai_pathcorner.cpp -- the game code of QuakeC's ad/ad_ai_pathcorner.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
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
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int effects = 32;
constexpr int skin = 31;
constexpr int alpha = 662;
constexpr int ad_attachment3 = 3259;
constexpr int movedir = 96;
constexpr int angles = 19;
constexpr int ad_oldenemy = 3030;
constexpr int ad_attachment = 3257;
constexpr int ad_attachment2 = 3258;
constexpr int ad_movetarget3 = 3314;
constexpr int ad_movetarget2 = 3313;
constexpr int ad_movetarget = 3064;
constexpr int targetname = 91;
constexpr int spawnflags = 89;
constexpr int ad_targetback = 3312;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int ad_corner_pause = 3308;
constexpr int wait = 511;
constexpr int ad_corner_switch = 3307;
constexpr int speed = 470;
constexpr int state = 529;
constexpr int goalentity = 88;
constexpr int ad_pausetime = 3063;
constexpr int ideal_yaw = 85;
constexpr int ad_headmdl = 3242;
constexpr int mdl = 496;
constexpr int delay = 512;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int oldorigin = 13;
constexpr int lip = 528;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int vectoyaw = 12;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int pointcontents = 36;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_pathcorner.qc:61
int ad_path_corner_spawnarrow (int ad_arrowmdl, glm::vec3 ad_arroworg)
{
	QCPP_ENTERF(10115, 1);
	int ad_arrow;
	// ad_arrow = spawn();
	ad_arrow = QBUILTINI(qb::spawn);
	// ad_arrow.ad_classtype = ad_CT_ATTACHMENT;
	QSETF(ad_arrow, fld::ad_classtype, 467948, G->VR_WZ_REACH_);
	// ad_arrow.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_arrow, fld::movetype, 467950, 0.0f);
	// ad_arrow.solid = ad_SOLID_NOT;
	QSETF(ad_arrow, fld::solid, 467952, 0.0f);
	// setmodel(ad_arrow, ad_arrowmdl);
	QBUILTIN(qb::setmodel, ad_arrow, ad_arrowmdl);
	// setorigin(ad_arrow, ad_arroworg);
	QBUILTIN(qb::setorigin, ad_arrow, ad_arroworg);
	// setsize(ad_arrow, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_arrow, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_engine == ad_ENG_DPEXT) ad_arrow.effects = ad_arrow.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(ad_arrow, fld::effects, 467968, E(ad_arrow)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// return ad_arrow;
	return QRET(ad_arrow);
}

// ad/ad_ai_pathcorner.qc:86
void ad_path_corner_updatearrow ()
{
	QCPP_ENTERF(10116, 4);
	float t0, t1;
	// if (self.spawnflags & ad_PATHC_TARGET2 && self.state == ad_STATE_ROUTE2) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->state == G->VR_ATT_DAGGER_;
	}
	if (t0 && t1)
	{
		// if (self.ad_attachment) { self.ad_attachment.skin = ad_ARROW_GREENL; self.ad_attachment.alpha = self.alpha; }
		if (E(G->self)->ad_attachment)
		{
			QSETF(E(G->self)->ad_attachment, fld::skin, 467982, G->VR_ATT_DAGGER_);
			QSETF(E(G->self)->ad_attachment, fld::alpha, 467986, E(G->self)->alpha);
		}
		// if (self.ad_attachment2) { self.ad_attachment2.skin = ad_ARROW_WHITE; self.ad_attachment2.alpha = self.alpha*ad_ARROW_PRIMARY; }
		if (E(G->self)->ad_attachment2)
		{
			QSETF(E(G->self)->ad_attachment2, fld::skin, 467991, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			QSETF(E(G->self)->ad_attachment2, fld::alpha, 467996, E(G->self)->alpha * G->VR_MELEE_GUN_LAND_);
		}
		// if (self.ad_attachment3) { self.ad_attachment3.skin = ad_ARROW_GREEND; self.ad_attachment3.alpha = self.alpha; }
		if (E(G->self)->ad_attachment3)
		{
			QSETF(E(G->self)->ad_attachment3, fld::skin, 468001, 0.0f);
			QSETF(E(G->self)->ad_attachment3, fld::alpha, 468005, E(G->self)->alpha);
		}
		// else if (self.spawnflags & ad_PATHC_BACKLINK && self.state == ad_STATE_ROUTE3) {
	}
	else
	{
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		if (t0 && t1)
		{
			// if (self.ad_attachment) { self.ad_attachment.skin = ad_ARROW_GREEND; self.ad_attachment.alpha = self.alpha; }
			if (E(G->self)->ad_attachment)
			{
				QSETF(E(G->self)->ad_attachment, fld::skin, 468019, 0.0f);
				QSETF(E(G->self)->ad_attachment, fld::alpha, 468023, E(G->self)->alpha);
			}
			// if (self.ad_attachment2) { self.ad_attachment2.skin = ad_ARROW_GREENL; self.ad_attachment2.alpha = self.alpha; }
			if (E(G->self)->ad_attachment2)
			{
				QSETF(E(G->self)->ad_attachment2, fld::skin, 468028, G->VR_ATT_DAGGER_);
				QSETF(E(G->self)->ad_attachment2, fld::alpha, 468032, E(G->self)->alpha);
			}
			// if (self.ad_attachment3) { self.ad_attachment3.skin = ad_ARROW_WHITE; self.ad_attachment3.alpha = self.alpha*ad_ARROW_PRIMARY; }
			if (E(G->self)->ad_attachment3)
			{
				QSETF(E(G->self)->ad_attachment3, fld::skin, 468037, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				QSETF(E(G->self)->ad_attachment3, fld::alpha, 468042, E(G->self)->alpha * G->VR_MELEE_GUN_LAND_);
			}
			// else {
			// if (self.ad_attachment) { self.ad_attachment.skin = ad_ARROW_WHITE; self.ad_attachment.alpha = self.alpha*ad_ARROW_PRIMARY; }
		}
		else
		{
			if (E(G->self)->ad_attachment)
			{
				QSETF(E(G->self)->ad_attachment, fld::skin, 468048, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				QSETF(E(G->self)->ad_attachment, fld::alpha, 468053, E(G->self)->alpha * G->VR_MELEE_GUN_LAND_);
			}
			// if (self.ad_attachment2) { self.ad_attachment2.skin = ad_ARROW_GREENL; self.ad_attachment2.alpha = self.alpha; }
			if (E(G->self)->ad_attachment2)
			{
				QSETF(E(G->self)->ad_attachment2, fld::skin, 468058, G->VR_ATT_DAGGER_);
				QSETF(E(G->self)->ad_attachment2, fld::alpha, 468062, E(G->self)->alpha);
			}
			// if (self.ad_attachment3) { self.ad_attachment3.skin = ad_ARROW_GREEND; self.ad_attachment3.alpha = self.alpha; }
			if (E(G->self)->ad_attachment3)
			{
				QSETF(E(G->self)->ad_attachment3, fld::skin, 468067, 0.0f);
				QSETF(E(G->self)->ad_attachment3, fld::alpha, 468071, E(G->self)->alpha);
			}
			// if (!(self.spawnflags & ad_PATHC_TARGET1) && self.ad_attachment) {
		}
	}
	if ((!(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)) && QF(E(G->self)->ad_attachment))
	{
		// self.ad_attachment.skin = ad_ARROW_RED; self.ad_attachment.alpha = self.alpha; }
		QSETF(E(G->self)->ad_attachment, fld::skin, 468080, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QSETF(E(G->self)->ad_attachment, fld::alpha, 468084, E(G->self)->alpha);
	}
	// if (!(self.spawnflags & ad_PATHC_TARGET2) && self.ad_attachment2) {
	if ((!(float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_)) && QF(E(G->self)->ad_attachment2))
	{
		// self.ad_attachment2.skin = ad_ARROW_RED; self.ad_attachment2.alpha = self.alpha; }
		QSETF(E(G->self)->ad_attachment2, fld::skin, 468093, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QSETF(E(G->self)->ad_attachment2, fld::alpha, 468097, E(G->self)->alpha);
	}
	// if (!(self.spawnflags & ad_PATHC_BACKLINK) && self.ad_attachment3) {
	if ((!(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)) && QF(E(G->self)->ad_attachment3))
	{
		// self.ad_attachment3.skin = ad_ARROW_RED; self.ad_attachment3.alpha = self.alpha; }
		QSETF(E(G->self)->ad_attachment3, fld::skin, 468106, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QSETF(E(G->self)->ad_attachment3, fld::alpha, 468110, E(G->self)->alpha);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_pathcorner.qc:117
void ad_path_corner_setuparrow ()
{
	QCPP_ENTERF(10117, 2);
	float t0;
	glm::vec3 v0;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.alpha) self.alpha = 0.35;
	if (!QI(E(G->self)->alpha))
	{
		QSETF(G->self, fld::alpha, 468120, 0.349999994f);
	}
	// if (self.spawnflags & ad_PATHC_BACKLINK) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.ad_attachment3 = ad_path_corner_spawnarrow( self.mdl, self.oldorigin+'0 0 -8');
		I(OFS_RETURN) = qc::ad_path_corner_spawnarrow(QI(QF(E(G->self)->mdl)), E(G->self)->oldorigin + glm::vec3(0.0f, 0.0f, -8.0f));
		QSETI(G->self, fld::ad_attachment3, 468131, I(OFS_RETURN));
		// self.movedir = normalize(self.ad_movetarget3.oldorigin - self.oldorigin);
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->ad_movetarget3)->oldorigin - E(G->self)->oldorigin));
		QSETV3(G->self, fld::movedir, 468138, QV(OFS_RETURN));
		// self.ad_attachment3.angles = vectoangles(self.movedir);
		t0 = QF(E(G->self)->ad_attachment3);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(QI(t0), fld::angles, 468143, QV(OFS_RETURN));
		// else {
		// if (self.spawnflags & ad_PATHC_TARGET1) self.ad_oldenemy = self.ad_movetarget;
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QSETI(G->self, fld::ad_oldenemy, 468151, E(G->self)->ad_movetarget);
			// else self.ad_oldenemy = self;
		}
		else
		{
			QSETI(G->self, fld::ad_oldenemy, 468154, G->self);
			// self.ad_attachment3 = ad_path_corner_spawnarrow( self.mdl, self.oldorigin+'0 0 -8');
		}
		I(OFS_RETURN) = qc::ad_path_corner_spawnarrow(QI(QF(E(G->self)->mdl)), E(G->self)->oldorigin + glm::vec3(0.0f, 0.0f, -8.0f));
		QSETI(G->self, fld::ad_attachment3, 468161, I(OFS_RETURN));
		// self.movedir = normalize(self.ad_oldenemy.oldorigin - self.oldorigin);
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->ad_oldenemy)->oldorigin - E(G->self)->oldorigin));
		QSETV3(G->self, fld::movedir, 468168, QV(OFS_RETURN));
		// self.ad_attachment3.angles = vectoangles(self.movedir);
		t0 = QF(E(G->self)->ad_attachment3);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(QI(t0), fld::angles, 468173, QV(OFS_RETURN));
		// makevectors(self.movedir);
		QBUILTIN(qb::makevectors, E(G->self)->movedir);
		// self.ad_attachment3.angles = self.ad_attachment3.angles + vectoangles(v_up);
		t0 = QF(E(G->self)->ad_attachment3);
		v0 = E(E(G->self)->ad_attachment3)->angles;
		v0 = v0 + QBUILTINV(qb::vectoangles, G->v_up);
		QSETV3(QI(t0), fld::angles, 468183, v0);
		// if (self.spawnflags & ad_PATHC_TARGET1) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// self.ad_attachment = ad_path_corner_spawnarrow( self.ad_headmdl, self.oldorigin);
		I(OFS_RETURN) = qc::ad_path_corner_spawnarrow(QI(QF(E(G->self)->ad_headmdl)), E(G->self)->oldorigin);
		QSETI(G->self, fld::ad_attachment, 468192, I(OFS_RETURN));
		// self.movedir = normalize(self.ad_movetarget.oldorigin - self.oldorigin);
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->ad_movetarget)->oldorigin - E(G->self)->oldorigin));
		QSETV3(G->self, fld::movedir, 468199, QV(OFS_RETURN));
		// self.ad_attachment.angles = vectoangles(self.movedir);
		t0 = QF(E(G->self)->ad_attachment);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(QI(t0), fld::angles, 468204, QV(OFS_RETURN));
		// else {
		// if (self.spawnflags & ad_PATHC_BACKLINK) self.ad_oldenemy = self.ad_movetarget3;
	}
	else
	{
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QSETI(G->self, fld::ad_oldenemy, 468212, E(G->self)->ad_movetarget3);
			// else self.ad_oldenemy = self;
		}
		else
		{
			QSETI(G->self, fld::ad_oldenemy, 468215, G->self);
			// self.ad_attachment = ad_path_corner_spawnarrow( self.ad_headmdl, self.oldorigin);
		}
		I(OFS_RETURN) = qc::ad_path_corner_spawnarrow(QI(QF(E(G->self)->ad_headmdl)), E(G->self)->oldorigin);
		QSETI(G->self, fld::ad_attachment, 468220, I(OFS_RETURN));
		// self.movedir = normalize(self.ad_oldenemy.oldorigin - self.oldorigin);
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->ad_oldenemy)->oldorigin - E(G->self)->oldorigin));
		QSETV3(G->self, fld::movedir, 468227, QV(OFS_RETURN));
		// self.ad_attachment.angles = vectoangles(self.movedir);
		t0 = QF(E(G->self)->ad_attachment);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(QI(t0), fld::angles, 468232, QV(OFS_RETURN));
		// makevectors(self.movedir);
		QBUILTIN(qb::makevectors, E(G->self)->movedir);
		// self.ad_attachment.angles = self.ad_attachment.angles + vectoangles(v_up);
		t0 = QF(E(G->self)->ad_attachment);
		v0 = E(E(G->self)->ad_attachment)->angles;
		v0 = v0 + QBUILTINV(qb::vectoangles, G->v_up);
		QSETV3(QI(t0), fld::angles, 468242, v0);
		// if (self.spawnflags & ad_PATHC_TARGET2) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.ad_attachment2 = ad_path_corner_spawnarrow( self.ad_headmdl, self.oldorigin);
		I(OFS_RETURN) = qc::ad_path_corner_spawnarrow(QI(QF(E(G->self)->ad_headmdl)), E(G->self)->oldorigin);
		QSETI(G->self, fld::ad_attachment2, 468251, I(OFS_RETURN));
		// self.movedir = normalize(self.ad_movetarget2.oldorigin - self.oldorigin);
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->ad_movetarget2)->oldorigin - E(G->self)->oldorigin));
		QSETV3(G->self, fld::movedir, 468258, QV(OFS_RETURN));
		// self.ad_attachment2.angles = vectoangles(self.movedir);
		t0 = QF(E(G->self)->ad_attachment2);
		QBUILTIN(qb::vectoangles, E(G->self)->movedir);
		QSETV3(QI(t0), fld::angles, 468263, QV(OFS_RETURN));
	}
	// ad_path_corner_updatearrow();
	qc::ad_path_corner_updatearrow();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_pathcorner.qc:176
void ad_path_corner_setuptargets ()
{
	QCPP_ENTERF(10118, 9);
	int ad_fdest, t0;
	// self.ad_movetarget = self.ad_movetarget2 = self.ad_movetarget3 = world;
	QSETI(G->self, fld::ad_movetarget3, 468267, G->world);
	QSETI(G->self, fld::ad_movetarget2, 468269, G->world);
	QSETI(G->self, fld::ad_movetarget, 468271, G->world);
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// ad_fdest = find (world, targetname, self.target);
		ad_fdest = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// while(ad_fdest) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_fdest) break;
			// if (ad_fdest.ad_classtype == ad_CT_PATHCORNER) {
			if (E(ad_fdest)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.spawnflags = self.spawnflags | ad_PATHC_TARGET1;
				QSETF(G->self, fld::spawnflags, 468287, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
				// self.ad_movetarget = ad_fdest;
				QSETI(G->self, fld::ad_movetarget, 468289, ad_fdest);
				// ad_fdest = world; // Exit loop
				ad_fdest = G->world;
				// else ad_fdest = find(ad_fdest, targetname, self.target);
				continue;
			}
			ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::targetname, QF(E(G->self)->target));
		}
		// }
	}
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// ad_fdest = find (world, targetname, self.ad_target2);
		ad_fdest = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		// while(ad_fdest) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_fdest) break;
			// if (ad_fdest.ad_classtype == ad_CT_PATHCORNER) {
			if (E(ad_fdest)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.spawnflags = self.spawnflags | ad_PATHC_TARGET2;
				QSETF(G->self, fld::spawnflags, 468313, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
				// self.ad_movetarget2 = ad_fdest;
				QSETI(G->self, fld::ad_movetarget2, 468315, ad_fdest);
				// ad_fdest = world; // Exit loop
				ad_fdest = G->world;
				// else ad_fdest = find(ad_fdest, targetname, self.ad_target2);
				continue;
			}
			ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::targetname, QF(E(G->self)->ad_target2));
		}
		// }
	}
	// if (self.ad_targetback != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_targetback, QSTR(53425, ""))))
	{
		// ad_fdest = find (world, targetname, self.ad_targetback);
		ad_fdest = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_targetback));
		// while(ad_fdest) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_fdest) goto s468378;
			// if (ad_fdest.ad_classtype == ad_CT_PATHCORNER) {
			if (E(ad_fdest)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.spawnflags = self.spawnflags | ad_PATHC_BACKLINK;
				QSETF(G->self, fld::spawnflags, 468339, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
				// self.ad_movetarget3 = ad_fdest;
				QSETI(G->self, fld::ad_movetarget3, 468341, ad_fdest);
				// ad_fdest = world; // Exit loop
				ad_fdest = G->world;
				// else ad_fdest = find(ad_fdest, targetname, self.ad_targetback);
				continue;
			}
			ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::targetname, QF(E(G->self)->ad_targetback));
		}
		// }
	}
	// self.ad_targetback = self.targetname;
	QSETI(G->self, fld::ad_targetback, 468353, E(G->self)->targetname);
	// ad_fdest = find (world, target, self.ad_targetback);
	ad_fdest = QBUILTINI(qb::find, G->world, fld::target, QF(E(G->self)->ad_targetback));
	// while(ad_fdest) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_fdest) break;
		// if (ad_fdest.ad_classtype == ad_CT_PATHCORNER) {
		if (E(ad_fdest)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
		{
			// self.spawnflags = self.spawnflags | ad_PATHC_BACKLINK;
			QSETF(G->self, fld::spawnflags, 468366, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// self.ad_movetarget3 = ad_fdest;
			QSETI(G->self, fld::ad_movetarget3, 468368, ad_fdest);
			// ad_fdest = world; // Exit loop
			ad_fdest = G->world;
			// else ad_fdest = find(ad_fdest, target, self.ad_targetback);
			continue;
		}
		ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::target, QF(E(G->self)->ad_targetback));
	}
	// }
	// if ( !(self.spawnflags & ad_PATHC_BACKLINK) ) {
s468378:
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		// ad_fdest = find (world, ad_target2, self.ad_targetback);
		ad_fdest = QBUILTINI(qb::find, G->world, fld::ad_target2, QF(E(G->self)->ad_targetback));
		// while(ad_fdest) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_fdest) break;
			// if (ad_fdest.ad_classtype == ad_CT_PATHCORNER) {
			if (E(ad_fdest)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
			{
				// self.spawnflags = self.spawnflags | ad_PATHC_BACKLINK;
				QSETF(G->self, fld::spawnflags, 468392, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
				// self.ad_movetarget3 = ad_fdest;
				QSETI(G->self, fld::ad_movetarget3, 468394, ad_fdest);
				// ad_fdest = world; // Exit loop
				ad_fdest = G->world;
				// else ad_fdest = find(ad_fdest, ad_target2, self.ad_targetback);
				continue;
			}
			ad_fdest = QBUILTINI(qb::find, ad_fdest, fld::ad_target2, QF(E(G->self)->ad_targetback));
		}
		// }
	}
	// if ( !(self.spawnflags & ad_PATHC_BACKLINK) ) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		// dprint("\b[PATH_CORNER]\b ("); dprint(self.targetname);
		QBUILTIN(qb::dprint, QSTR(67590, "............. ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->targetname));
		// dprint(") - Deadend found\n");
		QBUILTIN(qb::dprint, QSTR(67591, ") - Deadend found\n"));
		// if (self.ad_movetarget) self.ad_movetarget3 = self.ad_movetarget;
		if (E(G->self)->ad_movetarget)
		{
			QSETI(G->self, fld::ad_movetarget3, 468416, E(G->self)->ad_movetarget);
			// else self.ad_movetarget3 = self;
		}
		else
		{
			QSETI(G->self, fld::ad_movetarget3, 468419, G->self);
			// self.spawnflags = self.spawnflags | ad_PATHC_DEADEND;
		}
		QSETF(G->self, fld::spawnflags, 468423, (float)((int)E(G->self)->spawnflags | (int)G->VR_HANDGUARD_MAIN_));
	}
	// if (ad_developer > 0) {
	if (G->ad_developer > 0.0f)
	{
		// self.nextthink = time + 0.5 + random();
		t0 = QI(G->time + 0.5f);
		t0 = QI(QF(t0) + qbi::random());
		QSETF(G->self, fld::nextthink, 468430, QF(t0));
		// self.think = ad_path_corner_setuparrow;
		QSETI(G->self, fld::think, 468432, G->ad_path_corner_setuparrow);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_pathcorner.qc:288
void ad_path_corner_use ()
{
	QCPP_ENTERF(10119, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (other.ad_corner_pause) {
	if (E(G->other)->ad_corner_pause != 0.0f)
	{
		// self.ad_corner_pause = other.ad_corner_pause;
		t1 = QCPP_ADDRESS(G->self, fld::ad_corner_pause, 468439);
		QCPP_STOREP(t1, QI(E(G->other)->ad_corner_pause));
		// if (self.ad_corner_pause == 2) {
		if (E(G->self)->ad_corner_pause == 2.0f)
		{
			// if (self.spawnflags & ad_PATHC_NOPAUSE) self.ad_corner_pause = 1;
			if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
			{
				QSETF(G->self, fld::ad_corner_pause, 468448, 1.0f);
				// else self.ad_corner_pause = -1;
			}
			else
			{
				QSETF(G->self, fld::ad_corner_pause, 468451, -1.0f);
				// if (self.ad_corner_pause > 0) {
			}
		}
		if (E(G->self)->ad_corner_pause > 0.0f)
		{
			// if (self.spawnflags & ad_PATHC_NOPAUSE)
			if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// self.spawnflags = self.spawnflags - ad_PATHC_NOPAUSE;
				t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 468462);
				QCPP_STOREP(t1, QI(E(G->self)->spawnflags - G->FL_CLIENT_));
			}
			// self.wait = -1;
			QSETF(G->self, fld::wait, 468464, -1.0f);
			// else if (self.ad_corner_pause < 0) {
		}
		else if (E(G->self)->ad_corner_pause < 0.0f)
		{
			// self.spawnflags = self.spawnflags | ad_PATHC_NOPAUSE;
			t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 468472);
			QCPP_STOREP(t1, QI((float)((int)E(G->self)->spawnflags | (int)G->FL_CLIENT_)));
			// self.wait = 0;
			QSETF(G->self, fld::wait, 468474, 0.0f);
		}
		// if (other.ad_corner_switch) {
	}
	if (E(G->other)->ad_corner_switch != 0.0f)
	{
		// self.ad_corner_switch = other.ad_corner_switch;
		t1 = QCPP_ADDRESS(G->self, fld::ad_corner_switch, 468480);
		QCPP_STOREP(t1, QI(E(G->other)->ad_corner_switch));
		// if (self.ad_corner_switch == 2) {
		if (E(G->self)->ad_corner_switch == 2.0f)
		{
			// if (self.spawnflags & ad_PATHC_REVERSE) self.ad_corner_switch = -1;
			if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				QSETF(G->self, fld::ad_corner_switch, 468489, -1.0f);
				// else self.ad_corner_switch = 1;
			}
			else
			{
				QSETF(G->self, fld::ad_corner_switch, 468492, 1.0f);
				// if (self.ad_corner_switch > 0) {
			}
		}
		if (E(G->self)->ad_corner_switch > 0.0f)
		{
			// self.spawnflags = self.spawnflags | ad_PATHC_REVERSE;
			t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 468499);
			QCPP_STOREP(t1, QI((float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
			// else if (self.ad_corner_switch < 0) {
		}
		else if (E(G->self)->ad_corner_switch < 0.0f)
		{
			// if (self.spawnflags & ad_PATHC_REVERSE)
			if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
			{
				// self.spawnflags = self.spawnflags - ad_PATHC_REVERSE;
				t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 468511);
				QCPP_STOREP(t1, QI(E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
			}
			// if (other.ad_corner_speed > 0) self.speed = other.ad_corner_speed;
		}
	}
	if (E(G->other)->ad_corner_speed > 0.0f)
	{
		t1 = QCPP_ADDRESS(G->self, fld::speed, 468517);
		QCPP_STOREP(t1, QI(E(G->other)->ad_corner_speed));
	}
	// if (other.ad_corner_route) {
	if (E(G->other)->ad_corner_route != 0.0f)
	{
		// if (other.ad_corner_route == ad_STATE_ROUTE1 &&
		t0 = E(G->other)->ad_corner_route == G->TRUE_;
		if (QI(t0))
		{
			// self.spawnflags & ad_PATHC_TARGET1) self.state = ad_STATE_ROUTE1;
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		if (t0 && QF(t1))
		{
			QSETF(G->self, fld::state, 468529, G->TRUE_);
			// else if (other.ad_corner_route == ad_STATE_ROUTE2 &&
		}
		else
		{
			t0 = E(G->other)->ad_corner_route == G->VR_ATT_DAGGER_;
			if (QI(t0))
			{
				// self.spawnflags & ad_PATHC_TARGET2) self.state = ad_STATE_ROUTE2;
				t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
			}
			if (t0 && QF(t1))
			{
				QSETF(G->self, fld::state, 468539, G->VR_ATT_DAGGER_);
				// else if (other.ad_corner_route == ad_STATE_ROUTE3 &&
			}
			else
			{
				t0 = E(G->other)->ad_corner_route == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				if (QI(t0))
				{
					// self.spawnflags & ad_PATHC_BACKLINK) self.state = ad_STATE_ROUTE3;
					t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
				}
				if (t0 && QF(t1))
				{
					QSETF(G->self, fld::state, 468549, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// else if (other.ad_corner_route == ad_STATE_EXACT) {
				}
				else if (E(G->other)->ad_corner_route == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					// self.spawnflags = self.spawnflags | ad_PATHC_EXACT;
					QSETF(G->self, fld::spawnflags, 468557, (float)((int)E(G->self)->spawnflags | (int)G->TRUE_));
					// self.state = ad_STATE_ROUTE1;
					QSETF(G->self, fld::state, 468559, G->TRUE_);
					// else if (other.ad_corner_route == ad_STATE_RANDOM) {
				}
				else if (E(G->other)->ad_corner_route == G->AID_LAVA_NAILS_)
				{
					// if (self.spawnflags & ad_PATHC_EXACT)
					if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						// self.spawnflags = self.spawnflags - ad_PATHC_EXACT;
						QSETF(G->self, fld::spawnflags, 468571, E(G->self)->spawnflags - G->TRUE_);
					}
					// self.state = ad_STATE_ROUTE1;
					QSETF(G->self, fld::state, 468573, G->TRUE_);
				}
				// dprint("Corner ("); dprint(self.targetname);
			}
		}
		QBUILTIN(qb::dprint, QSTR(67592, "Corner ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->targetname));
		// dprint(") Route ("); dprint(ftos(self.state));
		QBUILTIN(qb::dprint, QSTR(67593, ") Route ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->state));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// else {
		// if (self.spawnflags & ad_PATHC_EXACT && self.spawnflags & ad_PATHC_TARGET2) {
	}
	else
	{
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
		}
		if (t0 && QF(t1))
		{
			// if (self.state == ad_STATE_ROUTE1) self.state = ad_STATE_ROUTE2;
			if (E(G->self)->state == G->TRUE_)
			{
				QSETF(G->self, fld::state, 468599, G->VR_ATT_DAGGER_);
				// else self.state = ad_STATE_ROUTE1;
			}
			else
			{
				QSETF(G->self, fld::state, 468602, G->TRUE_);
				// if (ad_developer > 0) ad_path_corner_updatearrow();
			}
		}
	}
	if (G->ad_developer > 0.0f)
	{
		qc::ad_path_corner_updatearrow();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_pathcorner.qc:374
void ad_path_corner_stop ()
{
	QCPP_ENTERF(10120, 14);
	// other.goalentity = other.ad_movetarget = world;
	QSETI(G->other, fld::ad_movetarget, 468608, G->world);
	QSETI(G->other, fld::goalentity, 468610, G->world);
	// other.ad_pausetime = time + ad_LARGE_TIMER;
	QSETF(G->other, fld::ad_pausetime, 468613, G->time + G->ad_LARGE_TIMER);
	// other.think = other.ad_th_stand;
	QSETI(G->other, fld::think, 468616, E(G->other)->ad_th_stand);
	// other.nextthink = time + 0.05;
	QSETF(G->other, fld::nextthink, 468619, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_pathcorner.qc:383
void ad_path_corner_touch ()
{
	QCPP_ENTERF(10121, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (VR_Rules_PathCornerTouch()) return;
	t0 = qc::VR_Rules_PathCornerTouch() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!(other.flags & ad_FL_MONSTER)) return; // ONLY Monsters can use path corners
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1) return;    // Dead things don't need path guidance
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.enemy) return;     // In combat, no time to follow paths
	if (E(G->other)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_movetarget != self) return;  // Suppose to follow this corner?
	if (E(G->other)->ad_movetarget != G->self)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_MONOGRE || other.ad_classtype == ad_CT_MONHOGRE)
	t0 = E(G->other)->ad_classtype == G->ad_CT_MONOGRE;
	if (!QI(t0))
	{
		t1 = E(G->other)->ad_classtype == G->ad_CT_MONHOGRE;
	}
	if (t0 || t1)
	{
		// if (random() > 0.5) sound (other, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->other, G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.ad_corner_event) ad_trigger_strs(self.ad_corner_event,other);
	}
	if (E(G->self)->ad_corner_event)
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_corner_event)), G->other);
	}
	// if (self.ad_corner_pstate != 0) {
	if (E(G->self)->ad_corner_pstate != 0.0f)
	{
		// if (self.ad_corner_pstate == -1) ad_change_passivestate(other,0);
		switch (qcpp_case(E(G->self)->ad_corner_pstate))
		{
		case -1:
			qc::ad_change_passivestate(G->other, 0.0f);
			// else if (self.ad_corner_pstate == 1) ad_change_passivestate(other,1);
			break;
		case 1:
			qc::ad_change_passivestate(G->other, 1.0f);
			// else if (self.ad_corner_pstate == 2) ad_change_passivestate(other,2);
			break;
		case 2:
			qc::ad_change_passivestate(G->other, 2.0f);
			break;
		}
		// if (self.spawnflags & ad_PATHC_DEADEND) ad_path_corner_stop();
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		qc::ad_path_corner_stop();
	}
	// if ( !(self.spawnflags & ad_PATHC_TARGET1) ) ad_path_corner_setuptargets();
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		qc::ad_path_corner_setuptargets();
	}
	// if (self.spawnflags & ad_PATHC_TARGET1) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.spawnflags & ad_PATHC_TARGET2) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (self.spawnflags & ad_PATHC_EXACT) {
			if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				// if (self.state == ad_STATE_ROUTE1) other.goalentity = self.ad_movetarget;
				if (E(G->self)->state == G->TRUE_)
				{
					QSETI(G->other, fld::goalentity, 468710, E(G->self)->ad_movetarget);
					// else other.goalentity = self.ad_movetarget2;
				}
				else
				{
					QSETI(G->other, fld::goalentity, 468714, E(G->self)->ad_movetarget2);
					// else {
					// else other.goalentity = self.ad_movetarget;
				}
			}
		}
		else
		{
			QSETI(G->other, fld::goalentity, 468719, E(G->self)->ad_movetarget);
			// other.ad_movetarget = other.goalentity;
		}
		QSETI(G->other, fld::ad_movetarget, 468722, E(G->other)->goalentity);
		// if (self.wait < 0) ad_path_corner_stop();
		if (E(G->self)->wait < 0.0f)
		{
			qc::ad_path_corner_stop();
			// else if (self.wait > 0) {
			goto s468758;
		}
		if (E(G->self)->wait > 0.0f)
		{
			// other.ad_pausetime = time + self.wait + random()*self.delay;
			t0 = G->time + E(G->self)->wait;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->delay);
			QSETF(G->other, fld::ad_pausetime, 468738, t0);
			// other.think = other.ad_th_stand;
			QSETI(G->other, fld::think, 468741, E(G->other)->ad_th_stand);
			// other.nextthink = time + 0.05;
			QSETF(G->other, fld::nextthink, 468744, G->time + 0.0500000007f);
			// else {
			goto s468758;
		}
		// other.ideal_yaw = vectoyaw(other.goalentity.origin - other.origin);
		QBUILTIN(qb::vectoyaw, E(E(G->other)->goalentity)->origin - E(G->other)->origin);
		QSETF(G->other, fld::ideal_yaw, 468752, F(OFS_RETURN));
		// other.ad_pausetime = 0;
		QSETF(G->other, fld::ad_pausetime, 468754, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_path_corner_stop();
	qc::ad_path_corner_stop();
	// };
s468758:
	QCPP_LEAVE(); return;
}

// ad/ad_ai_pathcorner.qc:451
void ad_path_corner ()
{
	QCPP_ENTERF(10122, 3);
	int t0, t1;
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[PATH_CORNER]\b Missing targetname!\n");
		QBUILTIN(qb::dprint, QSTR(67594, "............. Missing targetname!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_developer > 0) {
	if (G->ad_developer > 0.0f)
	{
		// self.ad_headmdl = ad_MODEL_CORNER1; // Top of Arrow (forward)
		QSETI(G->self, fld::ad_headmdl, 468772, G->ad_MODEL_CORNER1);
		// self.mdl = ad_MODEL_CORNER2;  // Bottom of Arrow (backward)
		QSETI(G->self, fld::mdl, 468774, G->ad_MODEL_CORNER2);
		// precache_model(self.ad_headmdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
		// precache_model(self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	}
	// if (self.wait == 0) self.wait = 0;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::wait, 468783, 0.0f);
	}
	// if (self.delay <= 0) self.delay = 0;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 468788, 0.0f);
	}
	// self.spawnflags = self.spawnflags & ad_PATHC_RESET;
	t1 = QCPP_ADDRESS(G->self, fld::spawnflags, 468792);
	QCPP_STOREP(t1, QI((float)((int)E(G->self)->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_)));
	// self.ad_movetarget = self.ad_movetarget2 = self.ad_movetarget3 = world;
	QSETI(G->self, fld::ad_movetarget3, 468794, G->world);
	QSETI(G->self, fld::ad_movetarget2, 468796, G->world);
	QSETI(G->self, fld::ad_movetarget, 468798, G->world);
	// self.solid = ad_SOLID_TRIGGER;    // always touchable
	QSETF(G->self, fld::solid, 468800, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;   // Does not move
	QSETF(G->self, fld::movetype, 468802, 0.0f);
	// self.ad_classtype = ad_CT_PATHCORNER;   // Self identification
	QSETF(G->self, fld::ad_classtype, 468804, G->ad_PARTICLE_STYLE_BLASTBELT);
	// setsize (self, '-8 -8 -16', '8 8 16'); // Size of trigger
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -16.0f), glm::vec3(8.0f, 8.0f, 16.0f));
	// self.touch = ad_path_corner_touch;   // Useable by monsters
	QSETI(G->self, fld::touch, 468810, G->ad_path_corner_touch);
	// self.use = ad_path_corner_use;    // Used by trigger events
	QSETI(G->self, fld::use, 468812, G->ad_path_corner_use);
	// if (self.spawnflags & ad_PATHC_EXACT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.state < ad_STATE_ROUTE1 || self.state > ad_STATE_ROUTE3)
		t0 = QI(E(G->self)->state < G->TRUE_);
		if (!t0)
		{
			t1 = QI(E(G->self)->state > G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		if (QF(t0) || QF(t1))
		{
			// self.state = ad_STATE_ROUTE1;
			QSETF(G->self, fld::state, 468825, G->TRUE_);
		}
		// else self.state = ad_STATE_ROUTE1;
	}
	else
	{
		QSETF(G->self, fld::state, 468828, G->TRUE_);
		// if (self.state == ad_STATE_ROUTE2 && self.ad_target2 == "") self.state = ad_STATE_ROUTE1;
	}
	t0 = QI(E(G->self)->state == G->VR_ATT_DAGGER_);
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->ad_target2, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		QSETF(G->self, fld::state, 468837, G->TRUE_);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 468840, E(G->self)->origin);
	// if (pointcontents(self.oldorigin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, E(G->self)->oldorigin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.lip = 8;
		QSETF(G->self, fld::lip, 468846, 8.0f);
		// while (self.lip > 0) {
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->lip > 0.0f)) break;
			// self.lip = self.lip - 1;
			t1 = QCPP_ADDRESS(G->self, fld::lip, 468853);
			QCPP_STOREP(t1, QI(E(G->self)->lip - 1.0f));
			// self.oldorigin = self.oldorigin + '0 0 8';
			QSETV3(G->self, fld::oldorigin, 468857, E(G->self)->oldorigin + glm::vec3(0.0f, 0.0f, 8.0f));
			// if (pointcontents(self.oldorigin) != ad_CONTENT_SOLID)
			QBUILTIN(qb::pointcontents, E(G->self)->oldorigin);
			if (!(F(OFS_RETURN) != G->CONTENT_SOLID_)) continue;
			// self.lip = -1;
			QSETF(G->self, fld::lip, 468863, -1.0f);
		}
		// }
	}
	// if (self.lip != -1) self.oldorigin = self.origin;
	if (E(G->self)->lip != -1.0f)
	{
		QSETV3(G->self, fld::oldorigin, 468870, E(G->self)->origin);
	}
	// if (self.ad_corner_speed > 0 && self.speed == 0)
	t0 = QI(E(G->self)->ad_corner_speed > 0.0f);
	if (t0)
	{
		t1 = QI(E(G->self)->speed == 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// self.speed = self.ad_corner_speed;
		QSETF(G->self, fld::speed, 468880, E(G->self)->ad_corner_speed);
	}
	// if (self.target == "") self.spawnflags = self.spawnflags | ad_PATHC_DEADEND;
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		QSETF(G->self, fld::spawnflags, 468887, (float)((int)E(G->self)->spawnflags | (int)G->VR_HANDGUARD_MAIN_));
	}
	// self.think = ad_path_corner_setuptargets;
	QSETI(G->self, fld::think, 468889, G->ad_path_corner_setuptargets);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 468892, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_path_corner_spawnarrow ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_path_corner_spawnarrow (I(OFS_PARM0), QV(OFS_PARM1));
}
void ad_path_corner_updatearrow ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner_updatearrow ();
	QCPP_DONEG();
}
void ad_path_corner_setuparrow ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner_setuparrow ();
	QCPP_DONEG();
}
void ad_path_corner_setuptargets ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner_setuptargets ();
	QCPP_DONEG();
}
void ad_path_corner_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner_use ();
	QCPP_DONEG();
}
void ad_path_corner_stop ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner_stop ();
	QCPP_DONEG();
}
void ad_path_corner_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner_touch ();
	QCPP_DONEG();
}
void ad_path_corner ()
{
	float *const qg = qcvm->globals;
	qc::ad_path_corner ();
	QCPP_DONEG();
}
} // namespace qct
