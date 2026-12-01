// vr_mg_hub.cpp -- the game code of QuakeC's vr_mg_hub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "gview/vr_mg_hub.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int netname = 74;
constexpr int classname = 28;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// float() MG1_Campaign = { return cvar_hget(cvarh_vr_campaign) == VR_CAMPAIGN_MG1; };
	return qbi::cvar_hget (G->cvarh_vr_campaign) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
}

// vr_mg_hub.qc:24
float MG1_Hub ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_Hub);
	float t0, t1;
	// float() MG1_Hub = { return MG1_Campaign() && world.worldtype == 3; };
	t0 = qc::MG1_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->world)->worldtype == 3.0f;
	}
	return t0 && t1;
}

// vr_mg_hub.qc:25
float MG1_LastRune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_LastRune);
	float t0;
	// float() MG1_LastRune = { return floor(serverflags / 64) & 31; };
	t0 = (float)((int)qbi::floor (G->serverflags / 64.0f) & (int)31.0f);
	return t0;
}

// vr_mg_hub.qc:26
void MG1_ClearLastRune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ClearLastRune);
	// void() MG1_ClearLastRune = { serverflags = serverflags - (serverflags & 1984); };
	G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)1984.0f);
}

// vr_mg_hub.qc:27
Ent MG1_ReturnSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ReturnSpawn);
	float rune, t0;
	int name, spot;
	// float rune = MG1_LastRune();
	rune = qc::MG1_LastRune ();
	// if(!MG1_Campaign() || !rune) return world;
	t0 = !qc::MG1_Campaign ();
	if (t0 || (!rune))
	{
		return G->world;
	}
	// string name = "";
	name = qstr::empty.id ();
	// if(rune & 1) name = "start_1"; else if(rune & 2) name = "start_2";
	if ((float)((int)rune & (int)1.0f) != 0.0f)
	{
		name = qstr::start_1.id ();
	}
	else if ((float)((int)rune & (int)2.0f) != 0.0f)
	{
		name = qstr::start_2.id ();
		// else if(rune & 4) name = "start_3"; else if(rune & 8) name = "start_4"; else if(rune & 16) name = "start_5";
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
	// entity spot = find(world, netname, name);
	spot = bi::find (G->world, fld::netname, Str (name)).ofs ();
	// while(spot) {
	for (;;)
	{
		frame.loop ();
		if (!spot)
			break;
		// if(spot.classname == "info_player_start_hub") { MG1_ClearLastRune(); return spot; }
		if (QCPP_SEQ (E (spot)->classname, qstr::info_player_start_hub))
		{
			qc::MG1_ClearLastRune ();
			return Ent (spot);
		}
		// spot = find(spot, netname, name);
		spot = bi::find (Ent (spot), fld::netname, Str (name)).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_mg_hub.qc:40
void info_player_start_hub (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_start_hub);
	float t0;
	// void() info_player_start_hub = { if(!MG1_Campaign()) remove(self); };
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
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
	// if(!MG1_Campaign() || (serverflags & 31) != 31) { remove(self); return; }
	if (!qc::MG1_Campaign () || (float)((int)G->serverflags & (int)31.0f) != 31.0f)
	{
		bi::remove (self);
		return;
	}
	// trigger_changelevel();
	qc::trigger_changelevel (self);
	// };
}

// vr_mg_hub.qc:48
void MG1_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_sigil_touch);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float rune;
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.MG1_rune_locked || self.model == string_null) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	t1 = E (G->self)->MG1_rune_locked;
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (E (G->self)->model, G->string_null);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic (G->other);
	// centerprint(other, self.netname);
	qc::centerprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.solid = SOLID_NOT; self.model = string_null;
	game::self ().set (&qfields::solid, 0.0f);
	game::self ().set (&qfields::model, G->string_null);
	// MGH_RuneHunger();
	qc::MGH_RuneHunger (game::self ());
	// float rune = self.spawnflags & 31;
	rune = (float)((int)E (G->self)->spawnflags & (int)31.0f);
	// serverflags = serverflags | rune | (rune * 64);
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)rune) | (int)(rune * 64.0f));
	// activator = other; SUB_UseTargets();
	G->activator = G->other;
	qc::SUB_UseTargets ();
	// };
}

// vr_mg_hub.qc:60
void MG1_item_sigil (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_item_sigil);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float bit, i, t0;
	int mdl, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, ternary_77510, ternary_77511;
	// if(!self.spawnflags) self.spawnflags = 1;
	if (!QI (self->spawnflags))
	{
		self.set (&qfields::spawnflags, 1.0f);
	}
	// float bit = 1; float i = 1;
	bit = 1.0f;
	i = 1.0f;
	// while(i < 6 && !(self.spawnflags & bit)) { bit *= 2; i++; }
	for (;;)
	{
		frame.loop ();
		t0 = i < 6.0f;
		if (QI (t0))
		{
			t1 = !(float)((int)self->spawnflags & (int)bit);
		}
		if (!(t0 && t1))
			break;
		bit = bit * 2.0f;
		i = i + 1.0f;
	}
	// self.spawnflags = bit;
	self.set (&qfields::spawnflags, bit);
	// precache_sound("misc/runekey.wav"); self.noise = "misc/runekey.wav";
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
			if (i == 3.0f)
			{
				ternary_77504 = qstr::progs_mg1_rune3_mdl.id ();
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77505 = qstr::progs_mg1_rune4_mdl.id ();
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77506 = qstr::progs_mg1_rune5_mdl.id ();
					}
					else
					{
						ternary_77506 = qstr::progs_mg1_rune6_mdl.id ();
					}
					ternary_77505 = ternary_77506;
				}
				ternary_77504 = ternary_77505;
			}
			ternary_77503 = ternary_77504;
		}
		ternary = ternary_77503;
	}
	mdl = ternary;
	// precache_model(mdl); setmodel(self, mdl);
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
			if (i == 3.0f)
			{
				ternary_77509 = qstr::qc_mg1_pickup_rune3.id ();
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77510 = qstr::qc_mg1_pickup_rune4.id ();
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77511 = qstr::qc_mg1_pickup_rune5.id ();
					}
					else
					{
						ternary_77511 = qstr::qc_mg1_pickup_rune6.id ();
					}
					ternary_77510 = ternary_77511;
				}
				ternary_77509 = ternary_77510;
			}
			ternary_77508 = ternary_77509;
		}
		ternary_77507 = ternary_77508;
	}
	self.set (&qfields::netname, game::Str (ternary_77507));
	// self.handtouch = MG1_sigil_touch;
	self.set (&qfields::handtouch, G->MG1_sigil_touch);
	// setsize(self, '-16 -16 -24', '16 16 32'); StartItem();
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg_hub.qc:74
void MG1_ElectrodePressed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ElectrodePressed);
	int t;
	// self.MG1_electrode_pressed = TRUE;
	self.set (&qfields::MG1_electrode_pressed, G->TRUE_);
	// self.touch = SUB_Null; self.handtouch = SUB_Null; self.vr_wpntouch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	self.set (&qfields::handtouch, G->SUB_Null);
	self.set (&qfields::vr_wpntouch, G->SUB_Null);
	// entity t = find(world, classname, "mge2m2_electrode_target");
	t = bi::find (G->world, fld::classname, qstr::mge2m2_electrode_target).ofs ();
	// while(t) {
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.cnt == self.cnt) { t.think = SUB_Remove; t.nextthink = time + 0.1; }
		if (E (t)->cnt == self->cnt)
		{
			Ent (t).set (&qfields::think, G->SUB_Remove);
			Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// t = find(t, classname, "mge2m2_electrode_target");
		t = bi::find (Ent (t), fld::classname, qstr::mge2m2_electrode_target).ofs ();
	}
	// }
	// };
}

/*QUAKED mge2m2_electrode_target (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:86
void mge2m2_electrode_target (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_electrode_target);
	float t0;
	// void() mge2m2_electrode_target = { if(!MG1_Campaign()) remove(self); };
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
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
	float t0;
	// void() mge2m2_electrode_button = { if(!MG1_Campaign()) { remove(self); return; } func_button(); };
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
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
	int caller, t, t0;
	// entity caller = self;
	caller = G->self.ofs ();
	// entity t = find(world, targetname, self.target);
	t = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	// while(t) {
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.classname == "door" && t.use == door_use) {
		t0 = QI (QCPP_SEQ (E (t)->classname, qstr::door));
		if (t0)
		{
			t1 = QI (E (t)->use == G->door_use);
		}
		if (QF (t0) && QF (t1))
		{
			// self = t; self.movedir = self.dest2; self.pos1 = self.origin;
			G->self = Ent (t);
			game::self ().set (&qfields::movedir, E (G->self)->dest2);
			game::self ().set (&qfields::pos1, E (G->self)->origin);
			// self.pos2 = self.pos1 + self.movedir; self.state = STATE_BOTTOM; self.speed = 500;
			game::self ().set (&qfields::pos2, E (G->self)->pos1 + E (G->self)->movedir);
			game::self ().set (&qfields::state, G->TRUE_);
			game::self ().set (&qfields::speed, 500.0f);
			// self.noise1 = "doors/drclos4.wav"; self.noise2 = "doors/doormv1.wav";
			game::self ().set (&qfields::noise1, qstr::doors_drclos4_wav);
			game::self ().set (&qfields::noise2, qstr::doors_doormv1_wav);
			// door_go_up();
			qc::door_go_up ();
		}
		// t = find(t, targetname, caller.target);
		t = bi::find (Ent (t), fld::targetname, E (caller)->target).ofs ();
	}
	// }
	// self = caller;
	G->self = Ent (caller);
	// };
}

/*QUAKED mge2m2_rune_egg_opener (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:108
void mge2m2_rune_egg_opener (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_egg_opener);
	float t0;
	// void() mge2m2_rune_egg_opener = { if(!MG1_Campaign()) { remove(self); return; } self.use = mge2m2_rune_egg_opener_use; };
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, G->mge2m2_rune_egg_opener_use);
}

// vr_mg_hub.qc:109
void mge2m2_rune_pickup_fixer_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_pickup_fixer_use);
	float locked;
	int rune;
	// float locked = !self.state;
	locked = !self->state;
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// entity rune = find(world, classname, "item_sigil");
	rune = bi::find (G->world, fld::classname, qstr::item_sigil).ofs ();
	// while(rune) {
	for (;;)
	{
		frame.loop ();
		if (!rune)
			break;
		// rune.MG1_rune_locked = locked;
		Ent (rune).set (&qfields::MG1_rune_locked, locked);
		// rune.carry_use = MG1_sigil_touch;
		Ent (rune).set (&qfields::carry_use, G->MG1_sigil_touch);
		// rune = find(rune, classname, "item_sigil");
		rune = bi::find (Ent (rune), fld::classname, qstr::item_sigil).ofs ();
	}
	// }
	// };
}

/*QUAKED mge2m2_rune_pickup_fixer (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:123
void mge2m2_rune_pickup_fixer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_pickup_fixer);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.use = mge2m2_rune_pickup_fixer_use; self.think = mge2m2_rune_pickup_fixer_use; self.nextthink = time + 0.8;
	self.set (&qfields::use, G->mge2m2_rune_pickup_fixer_use);
	self.set (&qfields::think, G->mge2m2_rune_pickup_fixer_use);
	self.set (&qfields::nextthink, G->time + 0.800000012f);
	// };
}

// vr_mg_hub.qc:132
void misc_rune_indicator_use ()
{
	const FnFrame frame (fnum::misc_rune_indicator_use);
	const Ent self = game::self ();
	// self.alpha = 1.0;
	self.set (&qfields::alpha, 1.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// }
}

// vr_mg_hub.qc:138
void misc_rune_indicator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_rune_indicator);
	float active, ternary, t0;
	int mdl;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// float active = self.spawnflags & MG1_RUNE_INDICATOR_ACTIVE ? TRUE : FALSE;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	active = ternary;
	// self.spawnflags = self.spawnflags - (self.spawnflags & MG1_RUNE_INDICATOR_ACTIVE);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// if (!self.spawnflags)
	if (!QI (self->spawnflags))
	{
		// self.spawnflags|= 1;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)1.0f));
	}
	// self.spawnflags &= 63;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags & (int)63.0f));
	// string mdl = string_null;
	mdl = G->string_null.id ();
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.spawnflags = 1;
		self.set (&qfields::spawnflags, 1.0f);
		// mdl = "progs/mg1_rune1.mdl";
		mdl = qstr::progs_mg1_rune1_mdl.id ();
		// else if (self.spawnflags & 2)
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.spawnflags = 2;
		self.set (&qfields::spawnflags, 2.0f);
		// mdl = "progs/mg1_rune2.mdl";
		mdl = qstr::progs_mg1_rune2_mdl.id ();
		// else if (self.spawnflags & 4)
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.spawnflags = 4;
		self.set (&qfields::spawnflags, 4.0f);
		// mdl = "progs/mg1_rune3.mdl";
		mdl = qstr::progs_mg1_rune3_mdl.id ();
		// else if (self.spawnflags & 8)
	}
	else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// self.spawnflags = 8;
		self.set (&qfields::spawnflags, 8.0f);
		// mdl = "progs/mg1_rune4.mdl";
		mdl = qstr::progs_mg1_rune4_mdl.id ();
		// else if (self.spawnflags & 16)
	}
	else if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		// self.spawnflags = 16;
		self.set (&qfields::spawnflags, 16.0f);
		// mdl = "progs/mg1_rune5.mdl";
		mdl = qstr::progs_mg1_rune5_mdl.id ();
		// else if (self.spawnflags & 32)
	}
	else if ((float)((int)self->spawnflags & (int)32.0f) != 0.0f)
	{
		// self.spawnflags = 32;
		self.set (&qfields::spawnflags, 32.0f);
		// mdl = "progs/mg1_rune6.mdl";
		mdl = qstr::progs_mg1_rune6_mdl.id ();
	}
	// precache_model (mdl);
	bi::precache_model (Str (mdl));
	// setmodel (self, mdl);
	bi::setmodel (self, Str (mdl));
	// self.use = misc_rune_indicator_use;
	self.set (&qfields::use, G->misc_rune_indicator_use);
	// if(((self.spawnflags & serverflags) == self.spawnflags) || active )
	if (((float)((int)self->spawnflags & (int)G->serverflags) == self->spawnflags) || active)
	{
		// self.think = SUB_UseTargets;
		self.set (&qfields::think, G->SUB_UseTargets);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// }
		return;
	}
	// self.alpha = 0.2;
	self.set (&qfields::alpha, 0.200000003f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG1_Campaign ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG1_Campaign ();
}
void MG1_Hub ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG1_Hub ();
}
void MG1_LastRune ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG1_LastRune ();
}
void MG1_ClearLastRune ()
{
	float* const qg = qcvm->globals;
	qc::MG1_ClearLastRune ();
	QCPP_DONEG ();
}
void MG1_ReturnSpawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG1_ReturnSpawn ().ofs ();
}
void info_player_start_hub ()
{
	float* const qg = qcvm->globals;
	qc::info_player_start_hub (game::self ());
	QCPP_DONEG ();
}
void hub_trigger_changelevel ()
{
	float* const qg = qcvm->globals;
	qc::hub_trigger_changelevel (game::self ());
	QCPP_DONEG ();
}
void MG1_sigil_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG1_sigil_touch ();
	QCPP_DONEG ();
}
void MG1_item_sigil ()
{
	float* const qg = qcvm->globals;
	qc::MG1_item_sigil (game::self ());
	QCPP_DONEG ();
}
void MG1_ElectrodePressed ()
{
	float* const qg = qcvm->globals;
	qc::MG1_ElectrodePressed (game::self ());
	QCPP_DONEG ();
}
void mge2m2_electrode_target ()
{
	float* const qg = qcvm->globals;
	qc::mge2m2_electrode_target (game::self ());
	QCPP_DONEG ();
}
void mge2m2_electrode_button ()
{
	float* const qg = qcvm->globals;
	qc::mge2m2_electrode_button (game::self ());
	QCPP_DONEG ();
}
void mge2m2_rune_egg_opener_use ()
{
	float* const qg = qcvm->globals;
	qc::mge2m2_rune_egg_opener_use ();
	QCPP_DONEG ();
}
void mge2m2_rune_egg_opener ()
{
	float* const qg = qcvm->globals;
	qc::mge2m2_rune_egg_opener (game::self ());
	QCPP_DONEG ();
}
void mge2m2_rune_pickup_fixer_use ()
{
	float* const qg = qcvm->globals;
	qc::mge2m2_rune_pickup_fixer_use (game::self ());
	QCPP_DONEG ();
}
void mge2m2_rune_pickup_fixer ()
{
	float* const qg = qcvm->globals;
	qc::mge2m2_rune_pickup_fixer (game::self ());
	QCPP_DONEG ();
}
void misc_rune_indicator_use ()
{
	float* const qg = qcvm->globals;
	qc::misc_rune_indicator_use ();
	QCPP_DONEG ();
}
void misc_rune_indicator ()
{
	float* const qg = qcvm->globals;
	qc::misc_rune_indicator (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
