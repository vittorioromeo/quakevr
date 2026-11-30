// ad_part_manage.cpp -- the game code of QuakeC's ad/ad_part_manage.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_pemit_tcount = 3710;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int origin = 10;
constexpr int ad_part_active = 3711;
constexpr int owner = 95;
constexpr int flags = 76;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int gravity = 2784;
constexpr int ad_entchain = 3703;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int effects = 32;
constexpr int cnt = 519;
constexpr int count = 527;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int waitmin = 537;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int ftos = 23;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_part_manage.qc:104
void ad_finish_particle ()
{
	QCPP_ENTERF(10024, 3);
	// if (self.ad_classtype != ad_CT_PARTICLE) {
	if (E(G->self)->ad_classtype != G->GH_HOLD_SPEED_)
	{
		// dprint("\b[PARTICLE_RETURN]\b This is not a particle!?!\n");
		QBUILTIN(qb::dprint, QSTR(67449, "................. This is not a particle!?!\n"));
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_pemit_tcount > 0)
	if (E(E(G->self)->owner)->ad_pemit_tcount > 0.0f)
	{
		// self.owner.ad_pemit_tcount = self.owner.ad_pemit_tcount - 1;
		QSETF(E(G->self)->owner, fld::ad_pemit_tcount, 459477, E(E(G->self)->owner)->ad_pemit_tcount - 1.0f);
	}
	// self.velocity = ad_VEC_ORIGIN;  // no more movement
	QSETV3(G->self, fld::velocity, 459479, G->VEC_ORIGIN_);
	// self.avelocity = ad_VEC_ORIGIN;
	QSETV3(G->self, fld::avelocity, 459481, G->VEC_ORIGIN_);
	// self.origin = ad_VEC_ORIGIN;
	QSETV3(G->self, fld::origin, 459483, G->VEC_ORIGIN_);
	// self.ad_part_active = ad_FALSE;  // Finished with particle
	QSETF(G->self, fld::ad_part_active, 459485, 0.0f);
	// setmodel(self, "");    // Remove from world
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.owner = world;    // No owner anymore
	QSETI(G->self, fld::owner, 459490, G->world);
	// self.skin = self.frame = self.flags = ad_FALSE;
	QSETF(G->self, fld::flags, 459492, 0.0f);
	QSETF(G->self, fld::frame, 459494, 0.0f);
	QSETF(G->self, fld::skin, 459496, 0.0f);
	// self.gravity = 1;
	QSETF(G->self, fld::gravity, 459498, 1.0f);
	// if (ad_part_total > 1) ad_part_total = ad_part_total - 1;
	if (G->ad_part_total > 1.0f)
	{
		G->ad_part_total = G->ad_part_total - 1.0f;
	}
	// if (ad_part_free.ad_classtype != ad_CT_PARTICLE) {
	if (E(G->ad_part_free)->ad_classtype != G->GH_HOLD_SPEED_)
	{
		// dprint("\b[PARTICLE_RETURN]\b Current free particle is wrong classtype!!\n");
		QBUILTIN(qb::dprint, QSTR(67450, "................. Current free particle is wrong classtype!!..."));
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_entchain = ad_part_free.ad_entchain;  // link new particle forward in chain
	QSETI(G->self, fld::ad_entchain, 459510, E(G->ad_part_free)->ad_entchain);
	// ad_part_free.ad_entchain = self;    // link free particle to new particle
	QSETI(G->ad_part_free, fld::ad_entchain, 459512, G->self);
	// if (ad_part_debug == 2) {
	if (G->ad_part_debug == 2.0f)
	{
		// dprint("Return Free ("); dprint(ftos(ad_part_free.cnt));
		QBUILTIN(qb::dprint, QSTR(67451, "Return Free ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->ad_part_free)->cnt));
		// dprint(") Next ("); dprint(ftos(ad_part_free.ad_entchain.cnt));
		QBUILTIN(qb::dprint, QSTR(67452, ") Next ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(E(G->ad_part_free)->ad_entchain)->cnt));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_manage.qc:145
int ad_fetch_particle ()
{
	QCPP_ENTERF(10025, 4);
	int ad_tpart_ret;
	// ad_tpart_ret = world;  // Default - no particle returned
	ad_tpart_ret = G->world;
	// if (ad_part_control.count < ad_PARTICLE_BUFFER) return ad_tpart_ret;
	if (E(G->ad_part_control)->count < G->VR_HANDGUARD_MAIN_)
	{
		return QRET(ad_tpart_ret);
	}
	// if (ad_part_debug == 1) {
	if (G->ad_part_debug == 1.0f)
	{
		// sprint(ad_client_ent, "CREATE Particle ("); sprint(ad_client_ent, ftos(ad_part_total));
		qc::sprint(G->ad_client_ent, QSTR(67453, "CREATE Particle ("));
		QBUILTIN(qb::ftos, G->ad_part_total);
		qc::sprint(G->ad_client_ent, QI(F(OFS_RETURN)));
		// sprint(ad_client_ent, "/"); sprint(ad_client_ent, ftos(ad_part_max));
		qc::sprint(G->ad_client_ent, QSTR(67454, "/"));
		QBUILTIN(qb::ftos, G->ad_part_max);
		qc::sprint(G->ad_client_ent, QI(F(OFS_RETURN)));
		// sprint(ad_client_ent, ")\n");
		qc::sprint(G->ad_client_ent, QSTR(62831, ")\n"));
	}
	// if (ad_part_total >= ad_part_max - 1) {
	if (G->ad_part_total >= (G->ad_part_max - 1.0f))
	{
		// if (ad_part_message < time) {
		if (!(G->ad_part_message < G->time)) goto s459637;
		// dprint("\b[PARTICLE]\b current limit ("); dprint(ftos(ad_part_max));
		QBUILTIN(qb::dprint, QSTR(67455, ".......... current limit ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_part_max));
		// dprint(") too low!\n");
		QBUILTIN(qb::dprint, QSTR(67456, ") too low!\n"));
		// ad_part_message = time + 5; // interval console spam
		G->ad_part_message = G->time + 5.0f;
		// return (ad_tpart_ret);
		return QRET(ad_tpart_ret);
	}
	// if (ad_part_free.ad_classtype != ad_CT_PARTICLE) {
	if (E(G->ad_part_free)->ad_classtype != G->GH_HOLD_SPEED_)
	{
		// dprint("\b[PARTICLE_FETCH]\b Current free particle is wrong classtype!!\n");
		QBUILTIN(qb::dprint, QSTR(67457, "................ Current free particle is wrong classtype!!\n"));
		// return (ad_tpart_ret);
		return QRET(ad_tpart_ret);
	}
	// else if (ad_part_free.ad_entchain.ad_classtype != ad_CT_PARTICLE) {
	if (E(E(G->ad_part_free)->ad_entchain)->ad_classtype != G->GH_HOLD_SPEED_)
	{
		// dprint("\b[PARTICLE_FETCH]\b Next free particle is wrong classtype!!\n");
		QBUILTIN(qb::dprint, QSTR(67458, "................ Next free particle is wrong classtype!!\n"));
		// dprint("Free ("); dprint(ftos(ad_part_free.cnt));
		QBUILTIN(qb::dprint, QSTR(67459, "Free ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->ad_part_free)->cnt));
		// dprint(") Ctype ("); dprint(ftos(ad_part_free.ad_classtype));
		QBUILTIN(qb::dprint, QSTR(67460, ") Ctype ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->ad_part_free)->ad_classtype));
		// dprint(") Next ("); dprint(ftos(ad_part_free.ad_entchain.cnt));
		QBUILTIN(qb::dprint, QSTR(67452, ") Next ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(E(G->ad_part_free)->ad_entchain)->cnt));
		// dprint(") Ctype ("); dprint(ftos(ad_part_free.ad_entchain.ad_classtype));
		QBUILTIN(qb::dprint, QSTR(67460, ") Ctype ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(E(G->ad_part_free)->ad_entchain)->ad_classtype));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// return (ad_tpart_ret);
		return QRET(ad_tpart_ret);
	}
	// ad_tpart_ret = ad_part_free.ad_entchain;    // return next free particle
	ad_tpart_ret = E(G->ad_part_free)->ad_entchain;
	// ad_part_free.ad_entchain = ad_tpart_ret.ad_entchain; // Skip forward in the chain
	QSETI(G->ad_part_free, fld::ad_entchain, 459616, E(ad_tpart_ret)->ad_entchain);
	// ad_part_total = ad_part_total + 1;
	G->ad_part_total = G->ad_part_total + 1.0f;
	// ad_tpart_ret.ad_part_active = ad_TRUE;
	QSETF(ad_tpart_ret, fld::ad_part_active, 459619, G->TRUE_);
	// if (ad_part_debug == 2) {
	if (G->ad_part_debug == 2.0f)
	{
		// dprint("Fetch Free ("); dprint(ftos(ad_part_free.cnt));
		QBUILTIN(qb::dprint, QSTR(67461, "Fetch Free ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->ad_part_free)->cnt));
		// dprint(") return ("); dprint(ftos(ad_tpart_ret.cnt));
		QBUILTIN(qb::dprint, QSTR(67462, ") return ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_tpart_ret)->cnt));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// return (ad_tpart_ret);
s459637:
	return QRET(ad_tpart_ret);
}

// ad/ad_part_manage.qc:202
void ad_generate_particlechain ()
{
	QCPP_ENTERF(10026, 8);
	float ad_pcount;
	int ad_part_prev, ad_part_first;
	// ad_part_first = ad_part_prev = ad_part = world;
	G->ad_part = G->world;
	ad_part_prev = G->world;
	ad_part_first = G->world;
	// ad_pcount = 0;
	ad_pcount = 0.0f;
	// if (self.count + 1 < ad_part_max) {
	if ((E(G->self)->count + 1.0f) < G->ad_part_max)
	{
		// dprint("\b[PCHAIN]\b Part bank (");
		QBUILTIN(qb::dprint, QSTR(67463, "........ Part bank ("));
		// dprint(ftos(self.count)); dprint(" / ");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->count));
		QBUILTIN(qb::dprint, QSTR(66996, " / "));
		// dprint(ftos(ad_part_max)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_part_max));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// while (ad_pcount < ad_PARTICLE_BANK) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(ad_pcount < G->QVR_VRBITS0_OFFHAND_RELOADING_)) break;
			// ad_part = spawn();
			G->ad_part = QBUILTINI(qb::spawn);
			// ad_part.solid = ad_SOLID_NOT;
			QSETF(G->ad_part, fld::solid, 459664, 0.0f);
			// ad_part.owner = world;
			QSETI(G->ad_part, fld::owner, 459666, G->world);
			// ad_part.ad_part_active = ad_FALSE;
			QSETF(G->ad_part, fld::ad_part_active, 459668, 0.0f);
			// ad_part.classname = "particle";
			QSETI(G->ad_part, fld::classname, 459670, QSTR(67464, "particle"));
			// ad_part.ad_classtype = ad_CT_PARTICLE;
			QSETF(G->ad_part, fld::ad_classtype, 459672, G->GH_HOLD_SPEED_);
			// if (ad_engine == ad_ENG_DPEXT) ad_part.effects = ad_part.effects + ad_EF_NOSHADOW;
			if (G->ad_engine == G->VR_ATT_DAGGER_)
			{
				QSETF(G->ad_part, fld::effects, 459678, E(G->ad_part)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			}
			// ad_part.cnt = self.count + ad_pcount;
			QSETF(G->ad_part, fld::cnt, 459682, E(G->self)->count + ad_pcount);
			// ad_pcount = ad_pcount + 1;  // Increase loop
			ad_pcount = ad_pcount + 1.0f;
			// if (ad_part_prev.ad_classtype != ad_CT_PARTICLE)
			if (E(ad_part_prev)->ad_classtype != G->GH_HOLD_SPEED_)
			{
				// ad_part_first = ad_part;   // NEW CHAIN - setup all entity pointers
				ad_part_first = G->ad_part;
				// else ad_part_prev.ad_entchain = ad_part; // EXISTING CHAIN - Link particles together
			}
			else
			{
				QSETI(ad_part_prev, fld::ad_entchain, 459690, G->ad_part);
				// ad_part_prev = ad_part;    // Setup previous particle in chain
			}
			ad_part_prev = G->ad_part;
		}
		// }
		// self.count = self.count + ad_PARTICLE_BANK;
		QSETF(G->self, fld::count, 459696, E(G->self)->count + G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (ad_part_start.ad_classtype != ad_CT_PARTICLE) {
		if (E(G->ad_part_start)->ad_classtype != G->GH_HOLD_SPEED_)
		{
			// ad_part_start = ad_part.ad_entchain = ad_part_first;
			QSETI(G->ad_part, fld::ad_entchain, 459701, ad_part_first);
			G->ad_part_start = ad_part_first;
			// ad_part_free = ad_part_first.ad_entchain;  // Move forward 1
			G->ad_part_free = E(ad_part_first)->ad_entchain;
			// ad_part_end = ad_part;
			G->ad_part_end = G->ad_part;
			// else {
			// ad_part_end.ad_entchain = ad_part_first;   // Link end and first of new bank together
		}
		else
		{
			QSETI(G->ad_part_end, fld::ad_entchain, 459707, ad_part_first);
			// ad_part.ad_entchain = ad_part_start;    // Link current and start together
			QSETI(G->ad_part, fld::ad_entchain, 459709, G->ad_part_start);
			// ad_part_end = ad_part;      // Move end of bank forward
			G->ad_part_end = G->ad_part;
			// if (self.count + 1 < ad_part_max) {
		}
	}
	if ((E(G->self)->count + 1.0f) < G->ad_part_max)
	{
		// self.think = ad_generate_particlechain;
		QSETI(G->self, fld::think, 459716, G->ad_generate_particlechain);
		// self.nextthink = time + 0.2;
		QSETF(G->self, fld::nextthink, 459719, G->time + 0.200000003f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.waitmin = ad_FALSE;
	QSETF(G->self, fld::waitmin, 459722, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_manage.qc:274
void ad_setup_particlechain ()
{
	QCPP_ENTERF(10027, 1);
	// ad_setup_particleprecache();
	qc::ad_setup_particleprecache();
	// if (ad_part_control.ad_classtype != ad_CT_PARTICLECONT) {
	if (E(G->ad_part_control)->ad_classtype != G->ad_CG_TEMPENT)
	{
		// ad_part_control = spawn();
		G->ad_part_control = QBUILTINI(qb::spawn);
		// ad_part_control.solid = ad_SOLID_NOT;
		QSETF(G->ad_part_control, fld::solid, 459731, 0.0f);
		// ad_part_control.ad_classtype = ad_CT_PARTICLECONT;
		QSETF(G->ad_part_control, fld::ad_classtype, 459733, G->ad_CG_TEMPENT);
		// dprint("\b[PCHAIN]\b Creating controller\n");
		QBUILTIN(qb::dprint, QSTR(67465, "........ Creating controller\n"));
		// ad_part_free = ad_part_end = ad_part_start = world;
		G->ad_part_start = G->world;
		G->ad_part_end = G->world;
		G->ad_part_free = G->world;
		// ad_part_total = ad_part_control.count = 0;
		QSETF(G->ad_part_control, fld::count, 459740, 0.0f);
		G->ad_part_total = 0.0f;
		// ad_part_control.waitmin = ad_TRUE;
		QSETF(G->ad_part_control, fld::waitmin, 459743, G->TRUE_);
	}
	// ad_part_control.think = ad_generate_particlechain;
	QSETI(G->ad_part_control, fld::think, 459745, G->ad_generate_particlechain);
	// ad_part_control.nextthink = time + 0.3;
	QSETF(G->ad_part_control, fld::nextthink, 459748, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_manage.qc:297
void ad_extend_particlechain ()
{
	QCPP_ENTERF(10028, 3);
	float ad_new_part_max = F(77155); // (read before written on a path: the VM's slot)
	// if (ad_part_control.ad_classtype != ad_CT_PARTICLECONT) return;
	if (E(G->ad_part_control)->ad_classtype != G->ad_CG_TEMPENT)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_part_control.waitmin) return;
	if (E(G->ad_part_control)->waitmin != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_part_max < ad_PARTICLE_MAXENTS) ad_new_part_max = ad_PARTICLE_MAXENTS;
	if (G->ad_part_max < G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		ad_new_part_max = G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_;
	}
	// if (world.ad_particlemax > 0) {
	if (E(G->world)->ad_particlemax > 0.0f)
	{
		// if (ad_new_part_max < world.ad_particlemax)
		if (ad_new_part_max < E(G->world)->ad_particlemax)
		{
			// ad_new_part_max = world.ad_particlemax;
			ad_new_part_max = E(G->world)->ad_particlemax;
		}
		// if (ad_part_max > ad_new_part_max) return;
	}
	if (G->ad_part_max > ad_new_part_max)
	{
		QCPP_LEAVE(); return;
	}
	// else ad_part_max = ad_new_part_max;
	G->ad_part_max = ad_new_part_max;
	// dprint("\b[WORLD]\b New max particles (");
	QBUILTIN(qb::dprint, QSTR(67466, "....... New max particles ("));
	// dprint(ftos(ad_part_max)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_part_max));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// ad_part_control.think = ad_generate_particlechain;
	QSETI(G->ad_part_control, fld::think, 459781, G->ad_generate_particlechain);
	// ad_part_control.nextthink = time + 0.3;
	QSETF(G->ad_part_control, fld::nextthink, 459784, G->time + 0.300000012f);
	// ad_part_control.waitmin = ad_TRUE;
	QSETF(G->ad_part_control, fld::waitmin, 459786, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_part_manage.qc:584
void ad_setup_particleprecache ()
{
	QCPP_ENTERF(10029, 2);
	// precache_model (ad_PART_TORCH1);   // Embers - Red/Yellow
	I(OFS_PARM0) = G->ad_PART_TORCH1;
	QCPP_BUILTIN(459790, 1, 19); // precache_model
	// precache_model (ad_PART_TORCH2);   // Embers - Red/Yellow
	I(OFS_PARM0) = G->ad_PART_TORCH2;
	QCPP_BUILTIN(459792, 1, 19); // precache_model
	// precache_model (ad_PART_BOOKRUNE1);  // Celtic Book Runes
	I(OFS_PARM0) = G->ad_PART_BOOKRUNE1;
	QCPP_BUILTIN(459794, 1, 19); // precache_model
	// precache_model (ad_PART_BOOKRUNE2);  // Celtic Book Runes
	I(OFS_PARM0) = G->ad_PART_BOOKRUNE2;
	QCPP_BUILTIN(459796, 1, 19); // precache_model
	// precache_model (ad_PART_BUBBLE_BLUE);  // Bubbles - Blue
	I(OFS_PARM0) = G->ad_PART_BUBBLE_BLUE;
	QCPP_BUILTIN(459798, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_BLUE);  // Dots - Medium Blue
	I(OFS_PARM0) = G->ad_PART_DOTMED_BLUE;
	QCPP_BUILTIN(459800, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_BLUE);  // Dots - Small Blue
	I(OFS_PARM0) = G->ad_PART_DOTSML_BLUE;
	QCPP_BUILTIN(459802, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_DBLUE);  // Dots - Medium Dark Blue
	I(OFS_PARM0) = G->ad_PART_DOTMED_DBLUE;
	QCPP_BUILTIN(459804, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_DBLUE);  // Dots - Small Dark Blue
	I(OFS_PARM0) = G->ad_PART_DOTSML_DBLUE;
	QCPP_BUILTIN(459806, 1, 19); // precache_model
	// precache_model (ad_PART_BUBBLE_YELLOW); // Bubbles - Yellow
	I(OFS_PARM0) = G->ad_PART_BUBBLE_YELLOW;
	QCPP_BUILTIN(459808, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_YELLOW); // Dots - Medium Yellow
	I(OFS_PARM0) = G->ad_PART_DOTMED_YELLOW;
	QCPP_BUILTIN(459810, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_YELLOW); // Dots - Small Yellow
	I(OFS_PARM0) = G->ad_PART_DOTSML_YELLOW;
	QCPP_BUILTIN(459812, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_GOLD);  // Dots - Small Gold
	I(OFS_PARM0) = G->ad_PART_DOTSML_GOLD;
	QCPP_BUILTIN(459814, 1, 19); // precache_model
	// precache_model (ad_PART_BUBBLE_RED);  // Bubbles - Red
	I(OFS_PARM0) = G->ad_PART_BUBBLE_RED;
	QCPP_BUILTIN(459816, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_RED);  // Dots - Medium Red
	I(OFS_PARM0) = G->ad_PART_DOTMED_RED;
	QCPP_BUILTIN(459818, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_RED);  // Dots - Small Red
	I(OFS_PARM0) = G->ad_PART_DOTSML_RED;
	QCPP_BUILTIN(459820, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_GREEN);  // Dots - Medium Green
	I(OFS_PARM0) = G->ad_PART_DOTMED_GREEN;
	QCPP_BUILTIN(459822, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_GREEN);  // Dots - Small Green
	I(OFS_PARM0) = G->ad_PART_DOTSML_GREEN;
	QCPP_BUILTIN(459824, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_LGREEN); // Dots - Medium Light Green
	I(OFS_PARM0) = G->ad_PART_DOTMED_LGREEN;
	QCPP_BUILTIN(459826, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_LGREEN); // Dots - Small Light Green
	I(OFS_PARM0) = G->ad_PART_DOTSML_LGREEN;
	QCPP_BUILTIN(459828, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_PURP);  // Dots - Purple/Pink
	I(OFS_PARM0) = G->ad_PART_DOTSML_PURP;
	QCPP_BUILTIN(459830, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_PURP);  // Dots - Purple/Pink
	I(OFS_PARM0) = G->ad_PART_DOTMED_PURP;
	QCPP_BUILTIN(459832, 1, 19); // precache_model
	// precache_model (ad_PART_BUBBLE_WHITE);  // Bubbles - White
	I(OFS_PARM0) = G->ad_PART_BUBBLE_WHITE;
	QCPP_BUILTIN(459834, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_WHITE);  // Dots - Small White
	I(OFS_PARM0) = G->ad_PART_DOTSML_WHITE;
	QCPP_BUILTIN(459836, 1, 19); // precache_model
	// precache_model (ad_PART_DOTMED_GREY);  // Dots - Medium Grey
	I(OFS_PARM0) = G->ad_PART_DOTMED_GREY;
	QCPP_BUILTIN(459838, 1, 19); // precache_model
	// precache_model (ad_PART_DOTSML_GREY);  // Dots - Small Grey
	I(OFS_PARM0) = G->ad_PART_DOTSML_GREY;
	QCPP_BUILTIN(459840, 1, 19); // precache_model
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_finish_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_finish_particle ();
	QCPP_DONEG();
}
void ad_fetch_particle ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_fetch_particle ();
}
void ad_generate_particlechain ()
{
	float *const qg = qcvm->globals;
	qc::ad_generate_particlechain ();
	QCPP_DONEG();
}
void ad_setup_particlechain ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_particlechain ();
	QCPP_DONEG();
}
void ad_extend_particlechain ()
{
	float *const qg = qcvm->globals;
	qc::ad_extend_particlechain ();
	QCPP_DONEG();
}
void ad_setup_particleprecache ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_particleprecache ();
	QCPP_DONEG();
}
} // namespace qct
