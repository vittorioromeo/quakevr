// vr_mg_hub.cpp -- the game code of QuakeC's vr_mg_hub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "gview/vr_mg_hub.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int netname = 74;
constexpr int classname = 28;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG1_Campaign = 1819;
constexpr int MG1_Hub = 1820;
constexpr int MG1_LastRune = 1821;
constexpr int MG1_ClearLastRune = 1822;
constexpr int MG1_ReturnSpawn = 1823;
constexpr int info_player_start_hub = 1824;
constexpr int hub_trigger_changelevel = 1825;
constexpr int MG1_sigil_touch = 1826;
constexpr int MG1_item_sigil = 1827;
constexpr int MG1_ElectrodePressed = 1828;
constexpr int mge2m2_electrode_target = 1829;
constexpr int mge2m2_electrode_button = 1830;
constexpr int mge2m2_rune_egg_opener_use = 1831;
constexpr int mge2m2_rune_egg_opener = 1832;
constexpr int mge2m2_rune_pickup_fixer_use = 1833;
constexpr int mge2m2_rune_pickup_fixer = 1834;
constexpr int misc_rune_indicator_use = 1835;
constexpr int misc_rune_indicator = 1836;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int SUB_UseTargets = 893;
constexpr int door_use = 2382;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm doors_doormv1_wav {55538}; // "doors/doormv1.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_player_start_hub {55522}; // "info_player_start_hub"
constexpr game::StrImm item_sigil {53882}; // "item_sigil"
constexpr game::StrImm mge2m2_electrode_target {55535}; // "mge2m2_electrode_target"
constexpr game::StrImm misc_runekey_wav {53968}; // "misc/runekey.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_mg1_rune1_mdl {55523}; // "progs/mg1_rune1.mdl"
constexpr game::StrImm progs_mg1_rune2_mdl {55524}; // "progs/mg1_rune2.mdl"
constexpr game::StrImm progs_mg1_rune3_mdl {55525}; // "progs/mg1_rune3.mdl"
constexpr game::StrImm progs_mg1_rune4_mdl {55526}; // "progs/mg1_rune4.mdl"
constexpr game::StrImm progs_mg1_rune5_mdl {55527}; // "progs/mg1_rune5.mdl"
constexpr game::StrImm progs_mg1_rune6_mdl {55528}; // "progs/mg1_rune6.mdl"
constexpr game::StrImm qc_mg1_pickup_rune1 {55529}; // "$qc_mg1_pickup_rune1"
constexpr game::StrImm qc_mg1_pickup_rune2 {55530}; // "$qc_mg1_pickup_rune2"
constexpr game::StrImm qc_mg1_pickup_rune3 {55531}; // "$qc_mg1_pickup_rune3"
constexpr game::StrImm qc_mg1_pickup_rune4 {55532}; // "$qc_mg1_pickup_rune4"
constexpr game::StrImm qc_mg1_pickup_rune5 {55533}; // "$qc_mg1_pickup_rune5"
constexpr game::StrImm qc_mg1_pickup_rune6 {55534}; // "$qc_mg1_pickup_rune6"
constexpr game::StrImm start_1 {55517}; // "start_1"
constexpr game::StrImm start_2 {55518}; // "start_2"
constexpr game::StrImm start_3 {55519}; // "start_3"
constexpr game::StrImm start_4 {55520}; // "start_4"
constexpr game::StrImm start_5 {55521}; // "start_5"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_hub.qc:23
float MG1_Campaign ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_Campaign);
	return qbi::cvar_hget (G->cvarh_vr_campaign) == qk::VR_CAMPAIGN_MG1;
}

// vr_mg_hub.qc:24
float MG1_Hub ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_Hub);
	return qc::MG1_Campaign () && (E (G->world)->worldtype == 3.0f);
}

// vr_mg_hub.qc:25
float MG1_LastRune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_LastRune);
	return (float)((int)qbi::floor (G->serverflags / 64.0f) & (int)31.0f);
}

// vr_mg_hub.qc:26
void MG1_ClearLastRune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ClearLastRune);
	G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)1984.0f);
}

// vr_mg_hub.qc:27
Ent MG1_ReturnSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ReturnSpawn);
	float rune = qc::MG1_LastRune ();
	if (!qc::MG1_Campaign () || (!rune))
	{
		return G->world;
	}
	int name = qstr::empty.id ();
	if ((float)((int)rune & (int)1.0f) != 0.0f)
	{
		name = qstr::start_1.id ();
	}
	else if ((float)((int)rune & (int)2.0f) != 0.0f)
	{
		name = qstr::start_2.id ();
	}
	else if ((float)((int)rune & (int)4.0f) != 0.0f)
	{
		name = qstr::start_3.id ();
	}
	else if ((float)((int)rune & (int)8.0f) != 0.0f)
	{
		name = qstr::start_4.id ();
	}
	else if ((float)((int)rune & (int)16.0f) != 0.0f)
	{
		name = qstr::start_5.id ();
	}
	int spot = bi::find (G->world, fld::netname, Str (name)).ofs ();
	while (frame.turn () && spot)
	{
		if (QCPP_SEQ (E (spot)->classname, qstr::info_player_start_hub))
		{
			qc::MG1_ClearLastRune ();
			return Ent (spot);
		}
		spot = bi::find (Ent (spot), fld::netname, Str (name)).ofs ();
	}
	return G->world;
}

// vr_mg_hub.qc:40
void info_player_start_hub (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_start_hub);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
	}
}

/*QUAKED hub_trigger_changelevel (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:44
void hub_trigger_changelevel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hub_trigger_changelevel);
	if (!qc::MG1_Campaign () || (float)((int)G->serverflags & (int)31.0f) != 31.0f)
	{
		bi::remove (self);
		return;
	}
	qc::trigger_changelevel (self);
}

// vr_mg_hub.qc:48
void MG1_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_sigil_touch);
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f) ||
	    E (G->self)->MG1_rune_locked || QCPP_SEQ (E (G->self)->model, G->string_null))
	{
		return;
	}
	qc::VRItemPickupHaptic (G->other);
	qc::centerprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, qstr::bf_nl);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::model, G->string_null);
	qc::MGH_RuneHunger (game::self ());
	float rune = (float)((int)E (G->self)->spawnflags & (int)31.0f);
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)rune) | (int)(rune * 64.0f));
	G->activator = G->other;
	qc::SUB_UseTargets ();
}

// vr_mg_hub.qc:60
void MG1_item_sigil (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_item_sigil);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	int ternary, ternary_77503, ternary_77507, ternary_77508;
	if (!QI (self->spawnflags))
	{
		self.set (&qfields::spawnflags, 1.0f);
	}
	float bit = 1.0f;
	float i = 1.0f;
	while (frame.turn ())
	{
		float t0 = i < 6.0f;
		if (QI (t0))
		{
			t1 = !(float)((int)self->spawnflags & (int)bit);
		}
		if (!(t0 && t1))
			break;
		bit = bit * 2.0f;
		i = i + 1.0f;
	}
	self.set (&qfields::spawnflags, bit);
	bi::precache_sound (qstr::misc_runekey_wav);
	self.set (&qfields::noise, qstr::misc_runekey_wav);
	// string mdl = i == 1 ? "progs/mg1_rune1.mdl" : i == 2 ? "progs/mg1_rune2.mdl" : i == 3 ? "progs/mg1_rune3.mdl" : i == 4 ? "progs/mg1_rune4.mdl" : i == 5 ? "progs
	if (i == 1.0f)
	{
		ternary = qstr::progs_mg1_rune1_mdl.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77503 = qstr::progs_mg1_rune2_mdl.id ();
		}
		else
		{
			ternary_77503 = i == 3.0f
			                    ? qstr::progs_mg1_rune3_mdl.id ()
			                    : (i == 4.0f
			                           ? qstr::progs_mg1_rune4_mdl.id ()
			                           : (i == 5.0f ? qstr::progs_mg1_rune5_mdl.id () : qstr::progs_mg1_rune6_mdl.id ()));
		}
		ternary = ternary_77503;
	}
	int mdl = ternary;
	bi::precache_model (Str (mdl));
	bi::setmodel (self, Str (mdl));
	// self.netname = i == 1 ? "$qc_mg1_pickup_rune1" : i == 2 ? "$qc_mg1_pickup_rune2" : i == 3 ? "$qc_mg1_pickup_rune3" : i == 4 ? "$qc_mg1_pickup_rune4" : i == 5 ?
	if (i == 1.0f)
	{
		ternary_77507 = qstr::qc_mg1_pickup_rune1.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77508 = qstr::qc_mg1_pickup_rune2.id ();
		}
		else
		{
			ternary_77508 = i == 3.0f
			                    ? qstr::qc_mg1_pickup_rune3.id ()
			                    : (i == 4.0f
			                           ? qstr::qc_mg1_pickup_rune4.id ()
			                           : (i == 5.0f ? qstr::qc_mg1_pickup_rune5.id () : qstr::qc_mg1_pickup_rune6.id ()));
		}
		ternary_77507 = ternary_77508;
	}
	self.set (&qfields::netname, game::Str (ternary_77507));
	self.set (&qfields::handtouch, game::Fn (fnum::MG1_sigil_touch));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

// vr_mg_hub.qc:74
void MG1_ElectrodePressed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ElectrodePressed);
	self.set (&qfields::MG1_electrode_pressed, 1.0f);
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::vr_wpntouch, game::Fn (fnum::SUB_Null));
	int t = bi::find (G->world, fld::classname, qstr::mge2m2_electrode_target).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->cnt == self->cnt)
		{
			Ent (t).set (&qfields::think, game::Fn (fnum::SUB_Remove));
			Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
		}
		t = bi::find (Ent (t), fld::classname, qstr::mge2m2_electrode_target).ofs ();
	}
}

/*QUAKED mge2m2_electrode_target (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:86
void mge2m2_electrode_target (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_electrode_target);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
	}
}

/*QUAKED mge2m2_electrode_button (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:90
void mge2m2_electrode_button (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_electrode_button);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	qc::func_button (self);
}

// vr_mg_hub.qc:91
void mge2m2_rune_egg_opener_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_egg_opener_use);
	int t1 = I (80529); // (read before written on a path: the VM's slot)
	int caller = G->self.ofs ();
	int t = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	while (frame.turn () && t)
	{
		int t0 = QI (QCPP_SEQ (E (t)->classname, qstr::door));
		if (t0)
		{
			t1 = QI (E (t)->use == game::Fn (fnum::door_use));
		}
		if (QF (t0) && QF (t1))
		{
			G->self = Ent (t);
			game::self ().set (&qfields::movedir, E (G->self)->dest2);
			game::self ().set (&qfields::pos1, E (G->self)->origin);
			game::self ().set (&qfields::pos2, E (G->self)->pos1 + E (G->self)->movedir);
			game::self ().set (&qfields::state, qk::STATE_BOTTOM);
			game::self ().set (&qfields::speed, 500.0f);
			game::self ().set (&qfields::noise1, qstr::doors_drclos4_wav);
			game::self ().set (&qfields::noise2, qstr::doors_doormv1_wav);
			qc::door_go_up ();
		}
		t = bi::find (Ent (t), fld::targetname, E (caller)->target).ofs ();
	}
	G->self = Ent (caller);
}

/*QUAKED mge2m2_rune_egg_opener (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:108
void mge2m2_rune_egg_opener (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_egg_opener);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::mge2m2_rune_egg_opener_use));
}

// vr_mg_hub.qc:109
void mge2m2_rune_pickup_fixer_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_pickup_fixer_use);
	float locked = !self->state;
	self.set (&qfields::state, 1.0f);
	int rune = bi::find (G->world, fld::classname, qstr::item_sigil).ofs ();
	while (frame.turn () && rune)
	{
		Ent (rune).set (&qfields::MG1_rune_locked, locked);
		Ent (rune).set (&qfields::carry_use, game::Fn (fnum::MG1_sigil_touch));
		rune = bi::find (Ent (rune), fld::classname, qstr::item_sigil).ofs ();
	}
}

/*QUAKED mge2m2_rune_pickup_fixer (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:123
void mge2m2_rune_pickup_fixer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_pickup_fixer);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::mge2m2_rune_pickup_fixer_use));
	self.set (&qfields::think, game::Fn (fnum::mge2m2_rune_pickup_fixer_use));
	self.set (&qfields::nextthink, G->time + 0.800000012f);
}

// vr_mg_hub.qc:132
void misc_rune_indicator_use ()
{
	const FnFrame frame (fnum::misc_rune_indicator_use);
	const Ent self = game::self ();
	self.set (&qfields::alpha, 1.0f);
	qc::SUB_UseTargets ();
}

// vr_mg_hub.qc:138
void misc_rune_indicator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_rune_indicator);
	if (!QI (qc::MG1_Campaign ()))
	{
		bi::remove (self);
		return;
	}
	float active = (float)((int)self->spawnflags & (int)qk::MG1_RUNE_INDICATOR_ACTIVE) != 0.0f ? 1.0f : 0.0f;
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::MG1_RUNE_INDICATOR_ACTIVE));
	if (!QI (self->spawnflags))
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)1.0f));
	}
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags & (int)63.0f));
	int mdl = G->string_null.id ();
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, 1.0f);
		mdl = qstr::progs_mg1_rune1_mdl.id ();
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, 2.0f);
		mdl = qstr::progs_mg1_rune2_mdl.id ();
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, 4.0f);
		mdl = qstr::progs_mg1_rune3_mdl.id ();
	}
	else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, 8.0f);
		mdl = qstr::progs_mg1_rune4_mdl.id ();
	}
	else if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, 16.0f);
		mdl = qstr::progs_mg1_rune5_mdl.id ();
	}
	else if ((float)((int)self->spawnflags & (int)32.0f) != 0.0f)
	{
		self.set (&qfields::spawnflags, 32.0f);
		mdl = qstr::progs_mg1_rune6_mdl.id ();
	}
	bi::precache_model (Str (mdl));
	bi::setmodel (self, Str (mdl));
	self.set (&qfields::use, game::Fn (fnum::misc_rune_indicator_use));
	if (((float)((int)self->spawnflags & (int)G->serverflags) == self->spawnflags) || active)
	{
		self.set (&qfields::think, game::Fn (fnum::SUB_UseTargets));
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		return;
	}
	self.set (&qfields::alpha, 0.200000003f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
