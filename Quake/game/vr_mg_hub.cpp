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
constexpr int find = 17;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int setsize = 5;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_hub.qc:23
float MG1_Campaign ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_Campaign, 2);
	// float() MG1_Campaign = { return cvar_hget(cvarh_vr_campaign) == VR_CAMPAIGN_MG1; };
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_campaign);
	return F(OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
}

// vr_mg_hub.qc:24
float MG1_Hub ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_Hub, 1);
	float t0, t1;
	// float() MG1_Hub = { return MG1_Campaign() && world.worldtype == 3; };
	t0 = qc::MG1_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->world)->worldtype == 3.0f;
	}
	return t0 && t1;
}

// vr_mg_hub.qc:25
float MG1_LastRune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_LastRune, 2);
	float t0;
	// float() MG1_LastRune = { return floor(serverflags / 64) & 31; };
	t0 = (float)((int)qbi::floor(G->serverflags / 64.0f) & (int)31.0f);
	return t0;
}

// vr_mg_hub.qc:26
void MG1_ClearLastRune ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ClearLastRune, 3);
	// void() MG1_ClearLastRune = { serverflags = serverflags - (serverflags & 1984); };
	G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)1984.0f);
}

// vr_mg_hub.qc:27
int MG1_ReturnSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ReturnSpawn, 1);
	float rune, t0;
	int name, spot;
	// float rune = MG1_LastRune();
	rune = qc::MG1_LastRune();
	// if(!MG1_Campaign() || !rune) return world;
	t0 = !qc::MG1_Campaign();
	if (t0 || (!rune))
	{
		return G->world.ofs ();
	}
	// string name = "";
	name = QSTR(53425, "");
	// if(rune & 1) name = "start_1"; else if(rune & 2) name = "start_2";
	if ((float)((int)rune & (int)1.0f) != 0.0f)
	{
		name = QSTR(55517, "start_1");
	}
	else if ((float)((int)rune & (int)2.0f) != 0.0f)
	{
		name = QSTR(55518, "start_2");
		// else if(rune & 4) name = "start_3"; else if(rune & 8) name = "start_4"; else if(rune & 16) name = "start_5";
	}
	else if ((float)((int)rune & (int)4.0f) != 0.0f)
	{
		name = QSTR(55519, "start_3");
	}
	else if ((float)((int)rune & (int)8.0f) != 0.0f)
	{
		name = QSTR(55520, "start_4");
	}
	else if ((float)((int)rune & (int)16.0f) != 0.0f)
	{
		name = QSTR(55521, "start_5");
	}
	// entity spot = find(world, netname, name);
	spot = QBUILTINI(qb::find, G->world, fld::netname, name);
	// while(spot) {
	for (;;)
	{
		frame.loop (1);
		if (!spot) break;
		// if(spot.classname == "info_player_start_hub") { MG1_ClearLastRune(); return spot; }
		if (QCPP_SEQ(E(spot)->classname, QSTR(55522, "info_player_start_hub")))
		{
			qc::MG1_ClearLastRune();
			return spot;
		}
		// spot = find(spot, netname, name);
		spot = QBUILTINI(qb::find, spot, fld::netname, name);
	}
	// }
	// return world;
	return G->world.ofs ();
}

// vr_mg_hub.qc:40
void info_player_start_hub ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_start_hub, 1);
	float t0;
	// void() info_player_start_hub = { if(!MG1_Campaign()) remove(self); };
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
	}
}

/*QUAKED hub_trigger_changelevel (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:44
void hub_trigger_changelevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hub_trigger_changelevel, 1);
	// if(!MG1_Campaign() || (serverflags & 31) != 31) { remove(self); return; }
	if (!qc::MG1_Campaign() || (float)((int)G->serverflags & (int)31.0f) != 31.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// trigger_changelevel();
	qc::trigger_changelevel();
	// };
}

// vr_mg_hub.qc:48
void MG1_sigil_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_sigil_touch, 3);
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float rune;
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.MG1_rune_locked || self.model == string_null) return;
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	t1 = E(G->self)->MG1_rune_locked;
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t0) || t1)
	{
		return;
	}
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other.ofs ());
	// centerprint(other, self.netname);
	qc::centerprint(G->other.ofs (), QI(E(G->self)->netname.bits ()));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise.bits ()), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT; self.model = string_null;
	game::self ().set (&qfields::solid, 0.0f);
	game::self ().set (&qfields::model, G->string_null);
	// MGH_RuneHunger();
	qc::MGH_RuneHunger();
	// float rune = self.spawnflags & 31;
	rune = (float)((int)E(G->self)->spawnflags & (int)31.0f);
	// serverflags = serverflags | rune | (rune * 64);
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)rune) | (int)(rune * 64.0f));
	// activator = other; SUB_UseTargets();
	G->activator = G->other;
	qc::SUB_UseTargets();
	// };
}

// vr_mg_hub.qc:60
void MG1_item_sigil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_item_sigil, 2);
	const Ent self = game::self ();
	float t1 = F(80529); // (read before written on a path: the VM's slot)
	float bit, i, t0;
	int mdl, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510, ternary_77511;
	// if(!self.spawnflags) self.spawnflags = 1;
	if (!QI(self->spawnflags))
	{
		self.set (&qfields::spawnflags, 1.0f);
	}
	// float bit = 1; float i = 1;
	bit = 1.0f;
	i = 1.0f;
	// while(i < 6 && !(self.spawnflags & bit)) { bit *= 2; i++; }
	for (;;)
	{
		frame.loop (2);
		t0 = i < 6.0f;
		if (QI(t0))
		{
			t1 = !(float)((int)self->spawnflags & (int)bit);
		}
		if (!(t0 && t1)) break;
		bit = bit * 2.0f;
		i = i + 1.0f;
	}
	// self.spawnflags = bit;
	self.set (&qfields::spawnflags, bit);
	// precache_sound("misc/runekey.wav"); self.noise = "misc/runekey.wav";
	QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
	self.set (&qfields::noise, game::Str (QSTR(53968, "misc/runekey.wav")));
	// string mdl = i == 1 ? "progs/mg1_rune1.mdl" : i == 2 ? "progs/mg1_rune2.mdl" : i == 3 ? "progs/mg1_rune3.mdl" : i == 4 ? "progs/mg1_rune4.mdl" : i == 5 ? "progs
	if (i == 1.0f)
	{
		ternary = QSTR(55523, "progs/mg1_rune1.mdl");
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77503 = QSTR(55524, "progs/mg1_rune2.mdl");
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77504 = QSTR(55525, "progs/mg1_rune3.mdl");
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77505 = QSTR(55526, "progs/mg1_rune4.mdl");
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77506 = QSTR(55527, "progs/mg1_rune5.mdl");
					}
					else
					{
						ternary_77506 = QSTR(55528, "progs/mg1_rune6.mdl");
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
	QBUILTIN(qb::precache_model, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// self.netname = i == 1 ? "$qc_mg1_pickup_rune1" : i == 2 ? "$qc_mg1_pickup_rune2" : i == 3 ? "$qc_mg1_pickup_rune3" : i == 4 ? "$qc_mg1_pickup_rune4" : i == 5 ? 
	if (i == 1.0f)
	{
		ternary_77507 = QSTR(55529, "$qc_mg1_pickup_rune1");
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77508 = QSTR(55530, "$qc_mg1_pickup_rune2");
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77509 = QSTR(55531, "$qc_mg1_pickup_rune3");
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77510 = QSTR(55532, "$qc_mg1_pickup_rune4");
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77511 = QSTR(55533, "$qc_mg1_pickup_rune5");
					}
					else
					{
						ternary_77511 = QSTR(55534, "$qc_mg1_pickup_rune6");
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
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg_hub.qc:74
void MG1_ElectrodePressed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG1_ElectrodePressed, 12);
	const Ent self = game::self ();
	int t;
	// self.MG1_electrode_pressed = TRUE;
	self.set (&qfields::MG1_electrode_pressed, G->TRUE_);
	// self.touch = SUB_Null; self.handtouch = SUB_Null; self.vr_wpntouch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	self.set (&qfields::handtouch, G->SUB_Null);
	self.set (&qfields::vr_wpntouch, G->SUB_Null);
	// entity t = find(world, classname, "mge2m2_electrode_target");
	t = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55535, "mge2m2_electrode_target"));
	// while(t) {
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(t.cnt == self.cnt) { t.think = SUB_Remove; t.nextthink = time + 0.1; }
		if (E(t)->cnt == self->cnt)
		{
			Ent (t).set (&qfields::think, G->SUB_Remove);
			Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// t = find(t, classname, "mge2m2_electrode_target");
		t = QBUILTINI(qb::find, t, fld::classname, QSTR(55535, "mge2m2_electrode_target"));
	}
	// }
	// };
}

/*QUAKED mge2m2_electrode_target (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:86
void mge2m2_electrode_target ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_electrode_target, 1);
	float t0;
	// void() mge2m2_electrode_target = { if(!MG1_Campaign()) remove(self); };
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
	}
}

/*QUAKED mge2m2_electrode_button (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:90
void mge2m2_electrode_button ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_electrode_button, 1);
	float t0;
	// void() mge2m2_electrode_button = { if(!MG1_Campaign()) { remove(self); return; } func_button(); };
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	qc::func_button();
}

// vr_mg_hub.qc:91
void mge2m2_rune_egg_opener_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_egg_opener_use, 5);
	int t1 = I(80529); // (read before written on a path: the VM's slot)
	int caller, t, t0;
	// entity caller = self;
	caller = G->self.ofs ();
	// entity t = find(world, targetname, self.target);
	t = QBUILTINI(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
	// while(t) {
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(t.classname == "door" && t.use == door_use) {
		t0 = QI(QCPP_SEQ(E(t)->classname, QSTR(55536, "door")));
		if (t0)
		{
			t1 = QI(E(t)->use == G->door_use);
		}
		if (QF(t0) && QF(t1))
		{
			// self = t; self.movedir = self.dest2; self.pos1 = self.origin;
			G->self = Ent (t);
			game::self ().set (&qfields::movedir, E(G->self)->dest2);
			game::self ().set (&qfields::pos1, E(G->self)->origin);
			// self.pos2 = self.pos1 + self.movedir; self.state = STATE_BOTTOM; self.speed = 500;
			game::self ().set (&qfields::pos2, E(G->self)->pos1 + E(G->self)->movedir);
			game::self ().set (&qfields::state, G->TRUE_);
			game::self ().set (&qfields::speed, 500.0f);
			// self.noise1 = "doors/drclos4.wav"; self.noise2 = "doors/doormv1.wav";
			game::self ().set (&qfields::noise1, game::Str (QSTR(55537, "doors/drclos4.wav")));
			game::self ().set (&qfields::noise2, game::Str (QSTR(55538, "doors/doormv1.wav")));
			// door_go_up();
			qc::door_go_up();
		}
		// t = find(t, targetname, caller.target);
		t = QBUILTINI(qb::find, t, fld::targetname, E(caller)->target.bits ());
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
void mge2m2_rune_egg_opener ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_egg_opener, 1);
	const Ent self = game::self ();
	float t0;
	// void() mge2m2_rune_egg_opener = { if(!MG1_Campaign()) { remove(self); return; } self.use = mge2m2_rune_egg_opener_use; };
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	self.set (&qfields::use, G->mge2m2_rune_egg_opener_use);
}

// vr_mg_hub.qc:109
void mge2m2_rune_pickup_fixer_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_pickup_fixer_use, 8);
	const Ent self = game::self ();
	float locked;
	int rune;
	// float locked = !self.state;
	locked = !self->state;
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// entity rune = find(world, classname, "item_sigil");
	rune = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53882, "item_sigil"));
	// while(rune) {
	for (;;)
	{
		frame.loop (1);
		if (!rune) break;
		// rune.MG1_rune_locked = locked;
		Ent (rune).set (&qfields::MG1_rune_locked, locked);
		// rune.carry_use = MG1_sigil_touch;
		Ent (rune).set (&qfields::carry_use, G->MG1_sigil_touch);
		// rune = find(rune, classname, "item_sigil");
		rune = QBUILTINI(qb::find, rune, fld::classname, QSTR(53882, "item_sigil"));
	}
	// }
	// };
}

/*QUAKED mge2m2_rune_pickup_fixer (0 .5 .8) ?
Machine-specific authored progression.
*/
// vr_mg_hub.qc:123
void mge2m2_rune_pickup_fixer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mge2m2_rune_pickup_fixer, 1);
	const Ent self = game::self ();
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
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
	const FnFrame frame (fnum::misc_rune_indicator_use, 3);
	const Ent self = game::self ();
	// self.alpha = 1.0;
	self.set (&qfields::alpha, 1.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// }
}

// vr_mg_hub.qc:138
void misc_rune_indicator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_rune_indicator, 1);
	const Ent self = game::self ();
	float active, ternary, t0;
	int mdl;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign();
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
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
	if (!QI(self->spawnflags))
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
		mdl = QSTR(55523, "progs/mg1_rune1.mdl");
		// else if (self.spawnflags & 2)
	}
	else if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.spawnflags = 2;
		self.set (&qfields::spawnflags, 2.0f);
		// mdl = "progs/mg1_rune2.mdl";
		mdl = QSTR(55524, "progs/mg1_rune2.mdl");
		// else if (self.spawnflags & 4)
	}
	else if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.spawnflags = 4;
		self.set (&qfields::spawnflags, 4.0f);
		// mdl = "progs/mg1_rune3.mdl";
		mdl = QSTR(55525, "progs/mg1_rune3.mdl");
		// else if (self.spawnflags & 8)
	}
	else if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		// self.spawnflags = 8;
		self.set (&qfields::spawnflags, 8.0f);
		// mdl = "progs/mg1_rune4.mdl";
		mdl = QSTR(55526, "progs/mg1_rune4.mdl");
		// else if (self.spawnflags & 16)
	}
	else if ((float)((int)self->spawnflags & (int)16.0f) != 0.0f)
	{
		// self.spawnflags = 16;
		self.set (&qfields::spawnflags, 16.0f);
		// mdl = "progs/mg1_rune5.mdl";
		mdl = QSTR(55527, "progs/mg1_rune5.mdl");
		// else if (self.spawnflags & 32)
	}
	else if ((float)((int)self->spawnflags & (int)32.0f) != 0.0f)
	{
		// self.spawnflags = 32;
		self.set (&qfields::spawnflags, 32.0f);
		// mdl = "progs/mg1_rune6.mdl";
		mdl = QSTR(55528, "progs/mg1_rune6.mdl");
	}
	// precache_model (mdl);
	QBUILTIN(qb::precache_model, mdl);
	// setmodel (self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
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
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG1_Campaign ();
}
void MG1_Hub ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG1_Hub ();
}
void MG1_LastRune ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG1_LastRune ();
}
void MG1_ClearLastRune ()
{
	float *const qg = qcvm->globals;
	qc::MG1_ClearLastRune ();
	QCPP_DONEG();
}
void MG1_ReturnSpawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG1_ReturnSpawn ();
}
void info_player_start_hub ()
{
	float *const qg = qcvm->globals;
	qc::info_player_start_hub ();
	QCPP_DONEG();
}
void hub_trigger_changelevel ()
{
	float *const qg = qcvm->globals;
	qc::hub_trigger_changelevel ();
	QCPP_DONEG();
}
void MG1_sigil_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG1_sigil_touch ();
	QCPP_DONEG();
}
void MG1_item_sigil ()
{
	float *const qg = qcvm->globals;
	qc::MG1_item_sigil ();
	QCPP_DONEG();
}
void MG1_ElectrodePressed ()
{
	float *const qg = qcvm->globals;
	qc::MG1_ElectrodePressed ();
	QCPP_DONEG();
}
void mge2m2_electrode_target ()
{
	float *const qg = qcvm->globals;
	qc::mge2m2_electrode_target ();
	QCPP_DONEG();
}
void mge2m2_electrode_button ()
{
	float *const qg = qcvm->globals;
	qc::mge2m2_electrode_button ();
	QCPP_DONEG();
}
void mge2m2_rune_egg_opener_use ()
{
	float *const qg = qcvm->globals;
	qc::mge2m2_rune_egg_opener_use ();
	QCPP_DONEG();
}
void mge2m2_rune_egg_opener ()
{
	float *const qg = qcvm->globals;
	qc::mge2m2_rune_egg_opener ();
	QCPP_DONEG();
}
void mge2m2_rune_pickup_fixer_use ()
{
	float *const qg = qcvm->globals;
	qc::mge2m2_rune_pickup_fixer_use ();
	QCPP_DONEG();
}
void mge2m2_rune_pickup_fixer ()
{
	float *const qg = qcvm->globals;
	qc::mge2m2_rune_pickup_fixer ();
	QCPP_DONEG();
}
void misc_rune_indicator_use ()
{
	float *const qg = qcvm->globals;
	qc::misc_rune_indicator_use ();
	QCPP_DONEG();
}
void misc_rune_indicator ()
{
	float *const qg = qcvm->globals;
	qc::misc_rune_indicator ();
	QCPP_DONEG();
}
} // namespace qct
