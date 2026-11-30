// ad_part_manage.cpp -- the game code of QuakeC's ad/ad_part_manage.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_part_manage.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int ftos = 23;
constexpr int spawn = 13;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_finish_particle = 10024;
constexpr int ad_fetch_particle = 10025;
constexpr int ad_generate_particlechain = 10026;
constexpr int ad_setup_particlechain = 10027;
constexpr int ad_extend_particlechain = 10028;
constexpr int ad_setup_particleprecache = 10029;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_part_manage.qc:104
void ad_finish_particle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_finish_particle, 3);
	const Ent self = game::self ();
	// if (self.ad_classtype != ad_CT_PARTICLE) {
	if (self->ad_classtype != G->GH_HOLD_SPEED_)
	{
		// dprint("\b[PARTICLE_RETURN]\b This is not a particle!?!\n");
		QBUILTIN(qb::dprint, QSTR(67449, "................. This is not a particle!?!\n"));
		// };
		return;
	}
	// if (self.owner.ad_pemit_tcount > 0)
	if (E(self->owner)->ad_pemit_tcount > 0.0f)
	{
		// self.owner.ad_pemit_tcount = self.owner.ad_pemit_tcount - 1;
		Ent (self->owner).set (&qfields::ad_pemit_tcount, E(self->owner)->ad_pemit_tcount - 1.0f);
	}
	// self.velocity = ad_VEC_ORIGIN;  // no more movement
	self.set (&qfields::velocity, G->VEC_ORIGIN_);
	// self.avelocity = ad_VEC_ORIGIN;
	self.set (&qfields::avelocity, G->VEC_ORIGIN_);
	// self.origin = ad_VEC_ORIGIN;
	self.set (&qfields::origin, G->VEC_ORIGIN_);
	// self.ad_part_active = ad_FALSE;  // Finished with particle
	self.set (&qfields::ad_part_active, 0.0f);
	// setmodel(self, "");    // Remove from world
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.owner = world;    // No owner anymore
	self.set (&qfields::owner, G->world);
	// self.skin = self.frame = self.flags = ad_FALSE;
	self.set (&qfields::flags, 0.0f);
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, 0.0f);
	// self.gravity = 1;
	self.set (&qfields::gravity, 1.0f);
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
		return;
	}
	// self.ad_entchain = ad_part_free.ad_entchain;  // link new particle forward in chain
	self.set (&qfields::ad_entchain, E(G->ad_part_free)->ad_entchain);
	// ad_part_free.ad_entchain = self;    // link free particle to new particle
	Ent (G->ad_part_free).set (&qfields::ad_entchain, G->self);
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
}

// ad/ad_part_manage.qc:145
int ad_fetch_particle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fetch_particle, 4);
	int ad_tpart_ret;
	// ad_tpart_ret = world;  // Default - no particle returned
	ad_tpart_ret = G->world.ofs ();
	// if (ad_part_control.count < ad_PARTICLE_BUFFER) return ad_tpart_ret;
	if (E(G->ad_part_control)->count < G->VR_HANDGUARD_MAIN_)
	{
		return ad_tpart_ret;
	}
	// if (ad_part_debug == 1) {
	if (G->ad_part_debug == 1.0f)
	{
		// sprint(ad_client_ent, "CREATE Particle ("); sprint(ad_client_ent, ftos(ad_part_total));
		qc::sprint(G->ad_client_ent.ofs (), QSTR(67453, "CREATE Particle ("));
		QBUILTIN(qb::ftos, G->ad_part_total);
		qc::sprint(G->ad_client_ent.ofs (), QI(F(OFS_RETURN)));
		// sprint(ad_client_ent, "/"); sprint(ad_client_ent, ftos(ad_part_max));
		qc::sprint(G->ad_client_ent.ofs (), QSTR(67454, "/"));
		QBUILTIN(qb::ftos, G->ad_part_max);
		qc::sprint(G->ad_client_ent.ofs (), QI(F(OFS_RETURN)));
		// sprint(ad_client_ent, ")\n");
		qc::sprint(G->ad_client_ent.ofs (), QSTR(62831, ")\n"));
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
		return ad_tpart_ret;
	}
	// if (ad_part_free.ad_classtype != ad_CT_PARTICLE) {
	if (E(G->ad_part_free)->ad_classtype != G->GH_HOLD_SPEED_)
	{
		// dprint("\b[PARTICLE_FETCH]\b Current free particle is wrong classtype!!\n");
		QBUILTIN(qb::dprint, QSTR(67457, "................ Current free particle is wrong classtype!!\n"));
		// return (ad_tpart_ret);
		return ad_tpart_ret;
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
		return ad_tpart_ret;
	}
	// ad_tpart_ret = ad_part_free.ad_entchain;    // return next free particle
	ad_tpart_ret = E(G->ad_part_free)->ad_entchain.ofs ();
	// ad_part_free.ad_entchain = ad_tpart_ret.ad_entchain; // Skip forward in the chain
	Ent (G->ad_part_free).set (&qfields::ad_entchain, E(ad_tpart_ret)->ad_entchain);
	// ad_part_total = ad_part_total + 1;
	G->ad_part_total = G->ad_part_total + 1.0f;
	// ad_tpart_ret.ad_part_active = ad_TRUE;
	Ent (ad_tpart_ret).set (&qfields::ad_part_active, G->TRUE_);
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
	return ad_tpart_ret;
}

// ad/ad_part_manage.qc:202
void ad_generate_particlechain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_generate_particlechain, 8);
	const Ent self = game::self ();
	float ad_pcount;
	int ad_part_prev, ad_part_first;
	// ad_part_first = ad_part_prev = ad_part = world;
	G->ad_part = G->world;
	ad_part_prev = G->world.ofs ();
	ad_part_first = G->world.ofs ();
	// ad_pcount = 0;
	ad_pcount = 0.0f;
	// if (self.count + 1 < ad_part_max) {
	if ((self->count + 1.0f) < G->ad_part_max)
	{
		// dprint("\b[PCHAIN]\b Part bank (");
		QBUILTIN(qb::dprint, QSTR(67463, "........ Part bank ("));
		// dprint(ftos(self.count)); dprint(" / ");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->count));
		QBUILTIN(qb::dprint, QSTR(66996, " / "));
		// dprint(ftos(ad_part_max)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_part_max));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// while (ad_pcount < ad_PARTICLE_BANK) {
		for (;;)
		{
			frame.loop (2);
			if (!(ad_pcount < G->QVR_VRBITS0_OFFHAND_RELOADING_)) break;
			// ad_part = spawn();
			G->ad_part = Ent (QBUILTINI(qb::spawn));
			// ad_part.solid = ad_SOLID_NOT;
			Ent (G->ad_part).set (&qfields::solid, 0.0f);
			// ad_part.owner = world;
			Ent (G->ad_part).set (&qfields::owner, G->world);
			// ad_part.ad_part_active = ad_FALSE;
			Ent (G->ad_part).set (&qfields::ad_part_active, 0.0f);
			// ad_part.classname = "particle";
			Ent (G->ad_part).set (&qfields::classname, game::Str (QSTR(67464, "particle")));
			// ad_part.ad_classtype = ad_CT_PARTICLE;
			Ent (G->ad_part).set (&qfields::ad_classtype, G->GH_HOLD_SPEED_);
			// if (ad_engine == ad_ENG_DPEXT) ad_part.effects = ad_part.effects + ad_EF_NOSHADOW;
			if (G->ad_engine == G->VR_ATT_DAGGER_)
			{
				Ent (G->ad_part).set (&qfields::effects, E(G->ad_part)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			}
			// ad_part.cnt = self.count + ad_pcount;
			Ent (G->ad_part).set (&qfields::cnt, self->count + ad_pcount);
			// ad_pcount = ad_pcount + 1;  // Increase loop
			ad_pcount = ad_pcount + 1.0f;
			// if (ad_part_prev.ad_classtype != ad_CT_PARTICLE)
			if (E(ad_part_prev)->ad_classtype != G->GH_HOLD_SPEED_)
			{
				// ad_part_first = ad_part;   // NEW CHAIN - setup all entity pointers
				ad_part_first = G->ad_part.ofs ();
				// else ad_part_prev.ad_entchain = ad_part; // EXISTING CHAIN - Link particles together
			}
			else
			{
				Ent (ad_part_prev).set (&qfields::ad_entchain, G->ad_part);
				// ad_part_prev = ad_part;    // Setup previous particle in chain
			}
			ad_part_prev = G->ad_part.ofs ();
		}
		// }
		// self.count = self.count + ad_PARTICLE_BANK;
		self.set (&qfields::count, self->count + G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// if (ad_part_start.ad_classtype != ad_CT_PARTICLE) {
		if (E(G->ad_part_start)->ad_classtype != G->GH_HOLD_SPEED_)
		{
			// ad_part_start = ad_part.ad_entchain = ad_part_first;
			Ent (G->ad_part).set (&qfields::ad_entchain, Ent (ad_part_first));
			G->ad_part_start = Ent (ad_part_first);
			// ad_part_free = ad_part_first.ad_entchain;  // Move forward 1
			G->ad_part_free = E(ad_part_first)->ad_entchain;
			// ad_part_end = ad_part;
			G->ad_part_end = G->ad_part;
			// else {
			// ad_part_end.ad_entchain = ad_part_first;   // Link end and first of new bank together
		}
		else
		{
			Ent (G->ad_part_end).set (&qfields::ad_entchain, Ent (ad_part_first));
			// ad_part.ad_entchain = ad_part_start;    // Link current and start together
			Ent (G->ad_part).set (&qfields::ad_entchain, G->ad_part_start);
			// ad_part_end = ad_part;      // Move end of bank forward
			G->ad_part_end = G->ad_part;
			// if (self.count + 1 < ad_part_max) {
		}
	}
	if ((self->count + 1.0f) < G->ad_part_max)
	{
		// self.think = ad_generate_particlechain;
		self.set (&qfields::think, G->ad_generate_particlechain);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// };
		return;
	}
	// else self.waitmin = ad_FALSE;
	self.set (&qfields::waitmin, 0.0f);
	// };
}

// ad/ad_part_manage.qc:274
void ad_setup_particlechain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_particlechain, 1);
	// ad_setup_particleprecache();
	qc::ad_setup_particleprecache();
	// if (ad_part_control.ad_classtype != ad_CT_PARTICLECONT) {
	if (E(G->ad_part_control)->ad_classtype != G->ad_CG_TEMPENT)
	{
		// ad_part_control = spawn();
		G->ad_part_control = Ent (QBUILTINI(qb::spawn));
		// ad_part_control.solid = ad_SOLID_NOT;
		Ent (G->ad_part_control).set (&qfields::solid, 0.0f);
		// ad_part_control.ad_classtype = ad_CT_PARTICLECONT;
		Ent (G->ad_part_control).set (&qfields::ad_classtype, G->ad_CG_TEMPENT);
		// dprint("\b[PCHAIN]\b Creating controller\n");
		QBUILTIN(qb::dprint, QSTR(67465, "........ Creating controller\n"));
		// ad_part_free = ad_part_end = ad_part_start = world;
		G->ad_part_start = G->world;
		G->ad_part_end = G->world;
		G->ad_part_free = G->world;
		// ad_part_total = ad_part_control.count = 0;
		Ent (G->ad_part_control).set (&qfields::count, 0.0f);
		G->ad_part_total = 0.0f;
		// ad_part_control.waitmin = ad_TRUE;
		Ent (G->ad_part_control).set (&qfields::waitmin, G->TRUE_);
	}
	// ad_part_control.think = ad_generate_particlechain;
	Ent (G->ad_part_control).set (&qfields::think, G->ad_generate_particlechain);
	// ad_part_control.nextthink = time + 0.3;
	Ent (G->ad_part_control).set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// ad/ad_part_manage.qc:297
void ad_extend_particlechain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_extend_particlechain, 3);
	float ad_new_part_max = F(77155); // (read before written on a path: the VM's slot)
	// if (ad_part_control.ad_classtype != ad_CT_PARTICLECONT) return;
	if (E(G->ad_part_control)->ad_classtype != G->ad_CG_TEMPENT)
	{
		return;
	}
	// if (ad_part_control.waitmin) return;
	if (E(G->ad_part_control)->waitmin != 0.0f)
	{
		return;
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
		return;
	}
	// else ad_part_max = ad_new_part_max;
	G->ad_part_max = ad_new_part_max;
	// dprint("\b[WORLD]\b New max particles (");
	QBUILTIN(qb::dprint, QSTR(67466, "....... New max particles ("));
	// dprint(ftos(ad_part_max)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_part_max));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// ad_part_control.think = ad_generate_particlechain;
	Ent (G->ad_part_control).set (&qfields::think, G->ad_generate_particlechain);
	// ad_part_control.nextthink = time + 0.3;
	Ent (G->ad_part_control).set (&qfields::nextthink, G->time + 0.300000012f);
	// ad_part_control.waitmin = ad_TRUE;
	Ent (G->ad_part_control).set (&qfields::waitmin, G->TRUE_);
	// };
}

// ad/ad_part_manage.qc:584
void ad_setup_particleprecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_particleprecache, 2);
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
