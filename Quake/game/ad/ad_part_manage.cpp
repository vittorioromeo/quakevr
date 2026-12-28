// ad_part_manage.cpp -- the game code of QuakeC's ad/ad_part_manage.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_part_manage.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm create_particle {67453}; // "CREATE Particle ("
constexpr game::StrImm creating_controller_nl {67465}; // "........ Creating controller\n"
constexpr game::StrImm ctype {67460}; // ") Ctype ("
constexpr game::StrImm current_free_particle_is_wrong_classtype {
    67450}; // "................. Current free particle is wrong classtyp..."
constexpr game::StrImm current_free_particle_is_wrong_classtype_2 {
    67457}; // "................ Current free particle is wrong classtype..."
constexpr game::StrImm current_limit {67455}; // ".......... current limit ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fetch_free {67461}; // "Fetch Free ("
constexpr game::StrImm free {67459}; // "Free ("
constexpr game::StrImm new_max_particles {67466}; // "....... New max particles ("
constexpr game::StrImm next {67452}; // ") Next ("
constexpr game::StrImm next_free_particle_is_wrong_classtype {67458}; // "................ Next free particle is wrong classtype!!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm part_bank {67463}; // "........ Part bank ("
constexpr game::StrImm particle {67464}; // "particle"
constexpr game::StrImm return_ {67462}; // ") return ("
constexpr game::StrImm return_free {67451}; // "Return Free ("
constexpr game::StrImm slash {67454}; // "/"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm this_is_not_a_particle_nl {67449}; // "................. This is not a particle!?!\n"
constexpr game::StrImm too_low_nl {67456}; // ") too low!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_part_manage.qc:104
void ad_finish_particle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_finish_particle);
	if (self->ad_classtype != qk::ad_CT_PARTICLE)
	{
		bi::dprint (qstr::this_is_not_a_particle_nl);
		return;
	}
	if (E (self->owner)->ad_pemit_tcount > 0.0f)
	{
		self->owner.set (&qfields::ad_pemit_tcount, E (self->owner)->ad_pemit_tcount - 1.0f);
	}
	// no more movement
	self.set (&qfields::velocity, qk::VEC_ORIGIN);
	self.set (&qfields::avelocity, qk::VEC_ORIGIN);
	self.set (&qfields::origin, qk::VEC_ORIGIN);
	// Finished with particle
	self.set (&qfields::ad_part_active, 0.0f);
	// Remove from world
	bi::setmodel (self, qstr::empty);
	// No owner anymore
	self.set (&qfields::owner, G->world);
	self.set (&qfields::flags, 0.0f);
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, 0.0f);
	self.set (&qfields::gravity, 1.0f);
	if (G->ad_part_total > 1.0f)
	{
		G->ad_part_total = G->ad_part_total - 1.0f;
	}
	if (E (G->ad_part_free)->ad_classtype != qk::ad_CT_PARTICLE)
	{
		bi::dprint (qstr::current_free_particle_is_wrong_classtype);
		return;
	}
	// link new particle forward in chain
	self.set (&qfields::ad_entchain, E (G->ad_part_free)->ad_entchain);
	// link free particle to new particle
	G->ad_part_free.set (&qfields::ad_entchain, self);
	if (G->ad_part_debug == 2.0f)
	{
		game::dprint (qstr::return_free,
		              E (G->ad_part_free)->cnt,
		              qstr::next,
		              E (E (G->ad_part_free)->ad_entchain)->cnt,
		              qstr::nl);
	}
}

// ad/ad_part_manage.qc:145
Ent ad_fetch_particle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fetch_particle);
	// Default - no particle returned
	int ad_tpart_ret = G->world.ofs ();
	if (E (G->ad_part_control)->count < qk::ad_PARTICLE_BUFFER)
	{
		return Ent (ad_tpart_ret);
	}
	if (G->ad_part_debug == 1.0f)
	{
		qc::sprint (G->ad_client_ent, qstr::create_particle);
		qc::sprint (G->ad_client_ent, game::Str (QI (bi::ftos (G->ad_part_total).bits ())));
		qc::sprint (G->ad_client_ent, qstr::slash);
		qc::sprint (G->ad_client_ent, game::Str (QI (bi::ftos (G->ad_part_max).bits ())));
		qc::sprint (G->ad_client_ent, qstr::nl);
	}
	if (G->ad_part_total >= (G->ad_part_max - 1.0f))
	{
		if (!(G->ad_part_message < G->time))
		{
			return Ent (ad_tpart_ret);
		}
		game::dprint (qstr::current_limit, G->ad_part_max, qstr::too_low_nl);
		// interval console spam
		G->ad_part_message = G->time + 5.0f;
		return Ent (ad_tpart_ret);
	}
	if (E (G->ad_part_free)->ad_classtype != qk::ad_CT_PARTICLE)
	{
		bi::dprint (qstr::current_free_particle_is_wrong_classtype_2);
		return Ent (ad_tpart_ret);
	}
	if (E (E (G->ad_part_free)->ad_entchain)->ad_classtype != qk::ad_CT_PARTICLE)
	{
		game::dprint (qstr::next_free_particle_is_wrong_classtype,
		              qstr::free,
		              E (G->ad_part_free)->cnt,
		              qstr::ctype,
		              E (G->ad_part_free)->ad_classtype,
		              qstr::next,
		              E (E (G->ad_part_free)->ad_entchain)->cnt,
		              qstr::ctype,
		              E (E (G->ad_part_free)->ad_entchain)->ad_classtype,
		              qstr::nl);
		return Ent (ad_tpart_ret);
	}
	// return next free particle
	ad_tpart_ret = E (G->ad_part_free)->ad_entchain.ofs ();
	// Skip forward in the chain
	G->ad_part_free.set (&qfields::ad_entchain, E (ad_tpart_ret)->ad_entchain);
	G->ad_part_total = G->ad_part_total + 1.0f;
	Ent (ad_tpart_ret).set (&qfields::ad_part_active, 1.0f);
	if (G->ad_part_debug == 2.0f)
	{
		game::dprint (qstr::fetch_free, E (G->ad_part_free)->cnt, qstr::return_, E (ad_tpart_ret)->cnt, qstr::nl);
	}
	return Ent (ad_tpart_ret);
}

// ad/ad_part_manage.qc:202
void ad_generate_particlechain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_generate_particlechain);
	G->ad_part = G->world;
	int ad_part_prev = G->world.ofs ();
	int ad_part_first = G->world.ofs ();
	float ad_pcount = 0.0f;
	if ((self->count + 1.0f) < G->ad_part_max)
	{
		game::dprint (qstr::part_bank, self->count, qstr::space_slash_space, G->ad_part_max, qstr::nl);
		while (frame.turn () && (ad_pcount < qk::ad_PARTICLE_BANK))
		{
			G->ad_part = Ent (bi::spawn ().ofs ());
			G->ad_part.set (&qfields::solid, qk::SOLID_NOT);
			G->ad_part.set (&qfields::owner, G->world);
			G->ad_part.set (&qfields::ad_part_active, 0.0f);
			G->ad_part.set (&qfields::classname, qstr::particle);
			G->ad_part.set (&qfields::ad_classtype, qk::ad_CT_PARTICLE);
			if (G->ad_engine == qk::ad_ENG_DPEXT)
			{
				G->ad_part.set (&qfields::effects, E (G->ad_part)->effects + qk::ad_EF_NOSHADOW);
			}
			G->ad_part.set (&qfields::cnt, self->count + ad_pcount);
			// Increase loop
			ad_pcount = ad_pcount + 1.0f;
			if (E (ad_part_prev)->ad_classtype != qk::ad_CT_PARTICLE)
			{
				// NEW CHAIN - setup all entity pointers
				ad_part_first = G->ad_part.ofs ();
				// EXISTING CHAIN - Link particles together
			}
			else
			{
				Ent (ad_part_prev).set (&qfields::ad_entchain, G->ad_part);
				// Setup previous particle in chain
			}
			ad_part_prev = G->ad_part.ofs ();
		}
		self.set (&qfields::count, self->count + qk::ad_PARTICLE_BANK);
		if (E (G->ad_part_start)->ad_classtype != qk::ad_CT_PARTICLE)
		{
			G->ad_part.set (&qfields::ad_entchain, Ent (ad_part_first));
			G->ad_part_start = Ent (ad_part_first);
			// Move forward 1
			G->ad_part_free = E (ad_part_first)->ad_entchain;
			G->ad_part_end = G->ad_part;
			// Link end and first of new bank together
		}
		else
		{
			G->ad_part_end.set (&qfields::ad_entchain, Ent (ad_part_first));
			// Link current and start together
			G->ad_part.set (&qfields::ad_entchain, G->ad_part_start);
			// Move end of bank forward
			G->ad_part_end = G->ad_part;
		}
	}
	if ((self->count + 1.0f) < G->ad_part_max)
	{
		self.set (&qfields::think, game::Fn (fnum::ad_generate_particlechain));
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		return;
	}
	self.set (&qfields::waitmin, 0.0f);
}

// ad/ad_part_manage.qc:274
void ad_setup_particlechain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_particlechain);
	qc::ad_setup_particleprecache ();
	if (E (G->ad_part_control)->ad_classtype != qk::ad_CT_PARTICLECONT)
	{
		G->ad_part_control = Ent (bi::spawn ().ofs ());
		G->ad_part_control.set (&qfields::solid, qk::SOLID_NOT);
		G->ad_part_control.set (&qfields::ad_classtype, qk::ad_CT_PARTICLECONT);
		bi::dprint (qstr::creating_controller_nl);
		G->ad_part_start = G->world;
		G->ad_part_end = G->world;
		G->ad_part_free = G->world;
		G->ad_part_control.set (&qfields::count, 0.0f);
		G->ad_part_total = 0.0f;
		G->ad_part_control.set (&qfields::waitmin, 1.0f);
	}
	G->ad_part_control.set (&qfields::think, game::Fn (fnum::ad_generate_particlechain));
	G->ad_part_control.set (&qfields::nextthink, G->time + 0.300000012f);
}

// ad/ad_part_manage.qc:297
void ad_extend_particlechain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_extend_particlechain);
	float ad_new_part_max = F (77155); // (read before written on a path: the VM's slot)
	if (E (G->ad_part_control)->ad_classtype != qk::ad_CT_PARTICLECONT)
	{
		return;
	}
	if (E (G->ad_part_control)->waitmin != 0.0f)
	{
		return;
	}
	if (G->ad_part_max < qk::ad_PARTICLE_MAXENTS)
	{
		ad_new_part_max = qk::ad_PARTICLE_MAXENTS;
	}
	if (E (G->world)->ad_particlemax > 0.0f)
	{
		if (ad_new_part_max < E (G->world)->ad_particlemax)
		{
			ad_new_part_max = E (G->world)->ad_particlemax;
		}
	}
	if (G->ad_part_max > ad_new_part_max)
	{
		return;
	}
	G->ad_part_max = ad_new_part_max;
	bi::dprint (qstr::new_max_particles);
	bi::dprint (bi::ftos (G->ad_part_max));
	bi::dprint (qstr::nl);
	G->ad_part_control.set (&qfields::think, game::Fn (fnum::ad_generate_particlechain));
	G->ad_part_control.set (&qfields::nextthink, G->time + 0.300000012f);
	G->ad_part_control.set (&qfields::waitmin, 1.0f);
}

// ad/ad_part_manage.qc:584
void ad_setup_particleprecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_particleprecache);
	// Embers - Red/Yellow
	bi::precache_model (game::Str (G->ad_PART_TORCH1));
	// Embers - Red/Yellow
	bi::precache_model (game::Str (G->ad_PART_TORCH2));
	// Celtic Book Runes
	bi::precache_model (game::Str (G->ad_PART_BOOKRUNE1));
	// Celtic Book Runes
	bi::precache_model (game::Str (G->ad_PART_BOOKRUNE2));
	// Bubbles - Blue
	bi::precache_model (game::Str (G->ad_PART_BUBBLE_BLUE));
	// Dots - Medium Blue
	bi::precache_model (game::Str (G->ad_PART_DOTMED_BLUE));
	// Dots - Small Blue
	bi::precache_model (game::Str (G->ad_PART_DOTSML_BLUE));
	// Dots - Medium Dark Blue
	bi::precache_model (game::Str (G->ad_PART_DOTMED_DBLUE));
	// Dots - Small Dark Blue
	bi::precache_model (game::Str (G->ad_PART_DOTSML_DBLUE));
	// Bubbles - Yellow
	bi::precache_model (game::Str (G->ad_PART_BUBBLE_YELLOW));
	// Dots - Medium Yellow
	bi::precache_model (game::Str (G->ad_PART_DOTMED_YELLOW));
	// Dots - Small Yellow
	bi::precache_model (game::Str (G->ad_PART_DOTSML_YELLOW));
	// Dots - Small Gold
	bi::precache_model (game::Str (G->ad_PART_DOTSML_GOLD));
	// Bubbles - Red
	bi::precache_model (game::Str (G->ad_PART_BUBBLE_RED));
	// Dots - Medium Red
	bi::precache_model (game::Str (G->ad_PART_DOTMED_RED));
	// Dots - Small Red
	bi::precache_model (game::Str (G->ad_PART_DOTSML_RED));
	// Dots - Medium Green
	bi::precache_model (game::Str (G->ad_PART_DOTMED_GREEN));
	// Dots - Small Green
	bi::precache_model (game::Str (G->ad_PART_DOTSML_GREEN));
	// Dots - Medium Light Green
	bi::precache_model (game::Str (G->ad_PART_DOTMED_LGREEN));
	// Dots - Small Light Green
	bi::precache_model (game::Str (G->ad_PART_DOTSML_LGREEN));
	// Dots - Purple/Pink
	bi::precache_model (game::Str (G->ad_PART_DOTSML_PURP));
	// Dots - Purple/Pink
	bi::precache_model (game::Str (G->ad_PART_DOTMED_PURP));
	// Bubbles - White
	bi::precache_model (game::Str (G->ad_PART_BUBBLE_WHITE));
	// Dots - Small White
	bi::precache_model (game::Str (G->ad_PART_DOTSML_WHITE));
	// Dots - Medium Grey
	bi::precache_model (game::Str (G->ad_PART_DOTMED_GREY));
	// Dots - Small Grey
	bi::precache_model (game::Str (G->ad_PART_DOTSML_GREY));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
