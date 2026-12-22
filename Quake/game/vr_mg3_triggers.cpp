// vr_mg3_triggers.cpp -- the game code of QuakeC's vr_mg3_triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_triggers.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int category = 2095;
constexpr int classname = 28;
constexpr int aggro_target = 703;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_CoopRemoved = 2708;
constexpr int trigger_always = 2709;
constexpr int MG3_door_relay_use = 2710;
constexpr int trigger_door_relay = 2711;
constexpr int MG3_doorgroup_relay_use = 2712;
constexpr int trigger_doorgroup_relay = 2713;
constexpr int MG3_teleport_silent_touch = 2714;
constexpr int trigger_teleport_silent = 2715;
constexpr int MG3_multitouch_think = 2716;
constexpr int MG3_multitouch_touch = 2717;
constexpr int trigger_multitouch = 2718;
constexpr int MG3_explosion_child_activate = 2719;
constexpr int MG3_explosion_repeater_use = 2720;
constexpr int trigger_explosion_repeater = 2721;
constexpr int MG3_music_use = 2722;
constexpr int trigger_music = 2723;
constexpr int MG3_heal_touch = 2724;
constexpr int trigger_heal = 2725;
constexpr int MG3_quad_touch = 2726;
constexpr int trigger_quad = 2727;
constexpr int MG3_killmonster_use = 2728;
constexpr int trigger_relay_killmonster = 2729;
constexpr int MG3_HealthTarget = 2730;
constexpr int trigger_health_relay = 2731;
constexpr int MG3_AggroDelayed = 2732;
constexpr int MG3_AggroWake = 2733;
constexpr int MG3_lore_touch = 2734;
constexpr int MG3_LorePostThink = 2735;
constexpr int trigger_lore = 2736;
constexpr int MG3_rune_relay_use = 2737;
constexpr int trigger_rune_relay = 2738;
constexpr int MG3_rune_counter_use = 2739;
constexpr int trigger_rune_counter = 2740;
constexpr int MG3_setskill_use = 2741;
constexpr int trigger_relay_setskill = 2742;
constexpr int MG3_bn_relay_use = 2743;
constexpr int trigger_bloodynightmare_relay = 2744;
constexpr int MG3_BossEnding = 2745;
constexpr int MG3_ShubEnding = 2746;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boss2 {55734}; // "boss2"
constexpr game::StrImm delayedaggro {56909}; // "DelayedAggro"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm func_door {56900}; // "func_door"
constexpr game::StrImm hub {56534}; // "hub"
constexpr game::StrImm items_damage_wav {54016}; // "items/damage.wav"
constexpr game::StrImm map1 {55736}; // "map1"
constexpr game::StrImm map4 {55740}; // "map4"
constexpr game::StrImm map_dopa_endtext_final {56924}; // "$map_dopa_endtext_final"
constexpr game::StrImm mg3_bossending_the_player_is_dead {56922}; // "MG3_BossEnding: the player is dead, no completion\n"
constexpr game::StrImm mg3_hint_bloody_nightmare_new {56916}; // "$mg3_hint_bloody_nightmare_new"
constexpr game::StrImm mg3_hub_rune1_hint {56910}; // "$mg3_hub_rune1_hint"
constexpr game::StrImm mg3_hub_rune1_hint_complete {56911}; // "$mg3_hub_rune1_hint_complete"
constexpr game::StrImm mg3_hub_rune2_hint {56912}; // "$mg3_hub_rune2_hint"
constexpr game::StrImm mg3_hub_rune2_hint_complete {56913}; // "$mg3_hub_rune2_hint_complete"
constexpr game::StrImm mg3_hub_rune3_hint {56914}; // "$mg3_hub_rune3_hint"
constexpr game::StrImm mg3_hub_rune3_hint_complete {56915}; // "$mg3_hub_rune3_hint_complete"
constexpr game::StrImm mg3_hub_selected_easy {56917}; // "$mg3_hub_selected_easy"
constexpr game::StrImm mg3_hub_selected_hard {56919}; // "$mg3_hub_selected_hard"
constexpr game::StrImm mg3_hub_selected_nightmare {56920}; // "$mg3_hub_selected_nightmare"
constexpr game::StrImm mg3_hub_selected_normal {56918}; // "$mg3_hub_selected_normal"
constexpr game::StrImm mg3_qc_boss_finale {56923}; // "$mg3_qc_boss_finale"
constexpr game::StrImm mg3_selected_bloody_nightmare {55735}; // "$mg3_selected_bloody_nightmare"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_s_health_target_s_names {56908}; // "%s's health_target %s names a %s\n"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm spawned_explosion {56904}; // "spawned_explosion"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm trigger_door_relay_without_a_target {56901}; // "trigger_door_relay without a target: removed\n"
constexpr game::StrImm trigger_doorgroup_relay_without_a {56902}; // "trigger_doorgroup_relay without a category or target: rem..."
constexpr game::StrImm trigger_health_relay {56907}; // "trigger_health_relay"
constexpr game::StrImm trigger_music {56905}; // "trigger_music"
constexpr game::StrImm trigger_relay_killmonster_without_a {56906}; // "trigger_relay_killmonster without a target or targetname:..."
constexpr game::StrImm trigger_relay_setskill_message_s_is {56921}; // "trigger_relay_setskill: message %s is not a skill\n"
constexpr game::StrImm vr_mg3_bn_discovered {52669}; // "vr_mg3_bn_discovered"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_triggers.qc:26
float MG3_CoopRemoved (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_CoopRemoved);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	bool t0;
	// if((!coop && (self.spawnflags & 32768)) || (coop && (self.spawnflags & 131072))) { remove(self); return TRUE; }
	t0 = !G->coop;
	if (t0)
	{
		t1 = (float)((int)self->spawnflags & (int)32768.0f);
	}
	t0 = t0 && t1;
	if (!t0)
	{
		t1 = G->coop != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)self->spawnflags & (int)131072.0f);
		}
		t1 = G->coop && t1;
	}
	if (t0 || t1)
	{
		bi::remove (self);
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

/*QUAKED trigger_always (.5 .5 .5) (-8 -8 -8) (8 8 8)
Fires its targets once, a tenth of a second after the map loads (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:34
void trigger_always (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_always);
	float t0;
	// if(MG3_CoopRemoved()) return;
	t0 = qc::MG3_CoopRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.think = SUB_UseTargets;
	self.set (&qfields::think, G->SUB_UseTargets);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_triggers.qc:44
void MG3_door_relay_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_door_relay_use);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float t0;
	int oself, t;
	// entity oself = self;
	oself = G->self.ofs ();
	// entity t = find(world, targetname, self.target);
	t = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	// while(t) {
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.state == STATE_TOP || t.state == STATE_UP) {
		t0 = E (t)->state == G->cVR_OffHand;
		if (!QI (t0))
		{
			t1 = E (t)->state == G->VR_ATT_DAGGER_;
		}
		if (t0 || t1)
		{
			// if(!(oself.spawnflags & MG3_DOOR_RELAY_IGNORE_IF_TOP)) {
			if (!QI ((float)((int)E (oself)->spawnflags & (int)G->TRUE_)))
			{
				// self = t;
				G->self = Ent (t);
				// if(t.classname == "door" || t.classname == "func_door") door_go_down(); // (VR's doors are "door", as id's)
				t0 = QCPP_SEQ (E (t)->classname, qstr::door);
				if (!QI (t0))
				{
					t1 = QCPP_SEQ (E (t)->classname, qstr::func_door);
				}
				if (t0 || t1)
				{
					qc::door_go_down (game::self ());
					// else if(t.classname == "func_button") button_return();
				}
				else if (QCPP_SEQ (E (t)->classname, qstr::func_button))
				{
					qc::button_return (game::self ());
				}
				// self = oself;
				G->self = Ent (oself);
			}
			// else if(t.state == STATE_BOTTOM || t.state == STATE_DOWN) {
		}
		else
		{
			t0 = E (t)->state == G->TRUE_;
			if (!QI (t0))
			{
				t1 = E (t)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			if (t0 || t1)
			{
				// if(!(oself.spawnflags & MG3_DOOR_RELAY_IGNORE_IF_BOTTOM)) {
				if (!QI ((float)((int)E (oself)->spawnflags & (int)G->VR_ATT_DAGGER_)))
				{
					// self = t;
					G->self = Ent (t);
					// if(t.classname == "door" || t.classname == "func_door") door_go_up();
					t0 = QCPP_SEQ (E (t)->classname, qstr::door);
					if (!QI (t0))
					{
						t1 = QCPP_SEQ (E (t)->classname, qstr::func_door);
					}
					if (t0 || t1)
					{
						qc::door_go_up ();
						// else if(t.classname == "func_button") button_fire();
					}
					else if (QCPP_SEQ (E (t)->classname, qstr::func_button))
					{
						qc::button_fire (game::self ());
					}
					// self = oself;
					G->self = Ent (oself);
				}
				// t = find(t, targetname, oself.target);
			}
		}
		t = bi::find (Ent (t), fld::targetname, E (oself)->target).ofs ();
	}
	// }
	// };
}

/*QUAKED trigger_door_relay (.5 .5 .5) (-8 -8 -8) (8 8 8) IGNORE_IF_TOP IGNORE_IF_BOTTOM
When used, opens each func_door and presses each func_button it targets that is closed (or closing), and closes each
one that is open (or opening). IGNORE_IF_TOP: leave open ones alone; IGNORE_IF_BOTTOM: leave closed ones alone
(Dawn of the Machine).
*/
// vr_mg3_triggers.qc:72
void trigger_door_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_door_relay);
	// if(!self.target) { dprint("trigger_door_relay without a target: removed\n"); remove(self); return; }
	if (QCPP_SNOT (self->target))
	{
		bi::dprint (qstr::trigger_door_relay_without_a_target);
		bi::remove (self);
		return;
	}
	// self.use = MG3_door_relay_use;
	self.set (&qfields::use, G->MG3_door_relay_use);
	// };
}

// vr_mg3_triggers.qc:81
void MG3_doorgroup_relay_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_doorgroup_relay_use);
	const Ent self = game::self ();
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float down, up, t0;
	int t;
	// entity t = find(world, category, self.category);
	t = bi::find (G->world, fld::category, self->category).ofs ();
	// while(t) {
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// float down = t.state == STATE_BOTTOM || t.state == STATE_DOWN;
		t0 = E (t)->state == G->TRUE_;
		if (!QI (t0))
		{
			t1 = E (t)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		down = t0 || t1;
		// float up = t.state == STATE_TOP || t.state == STATE_UP;
		t0 = E (t)->state == G->cVR_OffHand;
		if (!QI (t0))
		{
			t1 = E (t)->state == G->VR_ATT_DAGGER_;
		}
		up = t0 || t1;
		// if((down && t.goal_state == STATE_TOP) || (up && t.goal_state == STATE_BOTTOM)) return;
		t0 = down != 0.0f;
		if (QI (t0))
		{
			t0 = E (t)->goal_state == G->cVR_OffHand;
		}
		t0 = down && t0;
		if (!QI (t0))
		{
			t1 = up != 0.0f;
			if (QI (t1))
			{
				t1 = E (t)->goal_state == G->TRUE_;
			}
			t1 = up && t1;
		}
		if (t0 || t1)
		{
			return;
		}
		// t = find(t, category, self.category);
		t = bi::find (Ent (t), fld::category, self->category).ofs ();
	}
	// }
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

/*QUAKED trigger_doorgroup_relay (.5 .5 .5) (-8 -8 -8) (8 8 8)
When used, fires its targets if every door and button whose "category" is this one's is at its "goal_state"
(0 open, 1 closed): pressure plates, switch codes (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:95
void trigger_doorgroup_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_doorgroup_relay);
	int t1 = I (80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(!self.category || !self.target) { dprint("trigger_doorgroup_relay without a category or target: removed\n"); remove(self); return; }
	t0 = QI (QCPP_SNOT (self->category));
	if (!t0)
	{
		t1 = QI (QCPP_SNOT (self->target));
	}
	if (QF (t0) || QF (t1))
	{
		bi::dprint (qstr::trigger_doorgroup_relay_without_a);
		bi::remove (self);
		return;
	}
	// self.use = MG3_doorgroup_relay_use;
	self.set (&qfields::use, G->MG3_doorgroup_relay_use);
	// };
}

// vr_mg3_triggers.qc:103
void MG3_teleport_silent_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_teleport_silent_touch);
	glm::vec3 from, org;
	// if(other.classname != "player") return;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// vector from = other.origin;
	from = E (G->other)->origin;
	// vector org = other.origin;
	org = E (G->other)->origin;
	// org_z = other.origin_z + self.height;
	org.z = E (G->other)->origin.z + self->height;
	// if(self.height < 0) org_z = org_z + 1;
	if (self->height < 0.0f)
	{
		org.z = org.z + 1.0f;
	}
	// spawn_tdeath(org, other);
	qc::spawn_tdeath (org, G->other);
	// setorigin(other, org);
	bi::setorigin (G->other, org);
	// VR_Carry_Teleported(other, from);
	qc::VR_Carry_Teleported (G->other, from);
	// };
}

/*QUAKED trigger_teleport_silent (.5 .5 .5) ?
Moves a player who touches it by "height" units straight up (positive) or down (negative; default -2048), keeping
speed and view, without effect or sound (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:117
void trigger_teleport_silent (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_teleport_silent);
	// if(!self.height) self.height = -2048;
	if (!QI (self->height))
	{
		self.set (&qfields::height, -2048.0f);
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = MG3_teleport_silent_touch;
	self.set (&qfields::touch, G->MG3_teleport_silent_touch);
	// };
}

// vr_mg3_triggers.qc:128
void MG3_multitouch_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_multitouch_think);
	const Ent self = game::self ();
	// self.wait = 0;
	self.set (&qfields::wait, 0.0f);
	// if(!(self.spawnflags & MG3_MULTITOUCH_IGNORE_EMPTIED)) SUB_UseTargets();
	if (!QI ((float)((int)self->spawnflags & (int)G->FL_MONSTER_)))
	{
		qc::SUB_UseTargets ();
	}
	// };
}

// vr_mg3_triggers.qc:132
void MG3_multitouch_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_multitouch_touch);
	const Ent self = game::self ();
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// if((self.spawnflags & MG3_MULTITOUCH_REQUIRE_ONGROUND) && !(other.flags & FL_ONGROUND)) return;
	t0 = QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)E (G->other)->flags & (int)G->FL_ONGROUND_);
	}
	if (QF (t0) && t1)
	{
		return;
	}
	// if(self.wait == 0) {
	if (self->wait == 0.0f)
	{
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
		// activator = other;
		G->activator = G->other;
		// if(!(self.spawnflags & MG3_MULTITOUCH_IGNORE_FIRST_TOUCH)) SUB_UseTargets();
		if (!QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
		{
			qc::SUB_UseTargets ();
		}
		// self.think = MG3_multitouch_think;
	}
	self.set (&qfields::think, G->MG3_multitouch_think);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

/*QUAKED trigger_multitouch (.5 .5 .5) ? X X X X IGNORE_FIRST_TOUCH IGNORE_EMPTIED REQUIRE_ONGROUND
Fires its targets when a player first enters it and again when the last one has left it (0.2 s without a touch).
IGNORE_FIRST_TOUCH / IGNORE_EMPTIED drop either; REQUIRE_ONGROUND counts only players standing (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:147
void trigger_multitouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_multitouch);
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = MG3_multitouch_touch;
	self.set (&qfields::touch, G->MG3_multitouch_touch);
	// self.wait = 0; // 0 empty, 1 touched
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg3_triggers.qc:160
void MG3_explosion_child_activate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_explosion_child_activate);
	// self.delay = 0;
	game::self ().set (&qfields::delay, 0.0f);
	// T_RadiusDamage(self, self.owner, 120, self);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 120.0f, G->self);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// vr_mg3_triggers.qc:168
void MG3_explosion_repeater_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_explosion_repeater_use);
	float t0;
	int t1 = I (80793); // (read before written on a path: the VM's slot)
	int c;
	// if(self.delay > 0) { // the first use waits its delay
	t0 = E (G->self)->delay > 0.0f;
	if (QI (t0))
	{
		// self.think = MG3_explosion_repeater_use;
		game::self ().set (&qfields::think, G->MG3_explosion_repeater_use);
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		// self.delay = 0;
		game::self ().set (&qfields::delay, 0.0f);
		// return;
		return;
	}
	// entity c = self.MG3_explosion_child;
	c = E (G->self)->MG3_explosion_child.ofs ();
	// if(c && c.classname == "spawned_explosion" && c.owner == self) remove(c);
	if (c)
	{
		t0 = QCPP_SEQ (E (c)->classname, qstr::spawned_explosion);
	}
	t0 = QF (c) && t0;
	if (QI (t0))
	{
		t1 = QI (E (c)->owner == G->self);
	}
	if (t0 && QF (t1))
	{
		bi::remove (Ent (c));
	}
	// c = spawn();
	c = bi::spawn ().ofs ();
	// c.classname = "spawned_explosion";
	Ent (c).set (&qfields::classname, qstr::spawned_explosion);
	// c.owner = self;
	Ent (c).set (&qfields::owner, G->self);
	// setorigin(c, self.origin);
	bi::setorigin (Ent (c), E (G->self)->origin);
	// self.MG3_explosion_child = c;
	game::self ().set (&qfields::MG3_explosion_child, Ent (c));
	// self.MG3_explosions = self.MG3_explosions + 1;
	game::self ().set (&qfields::MG3_explosions, E (G->self)->MG3_explosions + 1.0f);
	// MG3_explosion_blasts = MG3_explosion_blasts + 1;
	G->MG3_explosion_blasts = G->MG3_explosion_blasts + 1.0f;
	// entity oself = self;
	// self = c; MG3_explosion_child_activate(); self = oself;
	{
		const SelfScope selfScope {Ent (c)};
		qc::MG3_explosion_child_activate ();
	}
	// if(self.spawnflags & 4) {
	if ((float)((int)E (G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// self.count = self.count - 1;
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
		// if(self.count == 0) { remove(self); return; }
		if (E (G->self)->count == 0.0f)
		{
			bi::remove (G->self);
			return;
		}
		// self.think = MG3_explosion_repeater_use;
	}
	game::self ().set (&qfields::think, G->MG3_explosion_repeater_use);
	// self.nextthink = time + self.wait + random() * self.pausetime;
	t0 = G->time + E (G->self)->wait;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * E (G->self)->pausetime);
	game::self ().set (&qfields::nextthink, t0);
	// };
}

/*QUAKED trigger_explosion_repeater (.5 .5 .5) (-8 -8 -8) (8 8 8) X X USE_COUNT
Once used, explodes at its origin (120 damage) after "delay", then every "wait" (default 0.8) plus up to "pausetime"
random seconds; with USE_COUNT only "count" times (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:197
void trigger_explosion_repeater (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_explosion_repeater);
	// self.use = MG3_explosion_repeater_use;
	self.set (&qfields::use, G->MG3_explosion_repeater_use);
	// if(!self.wait) self.wait = 0.8;
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.800000012f);
	}
	// };
}

// vr_mg3_triggers.qc:204
void MG3_music_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_music_use);
	int t;
	// if(self.sounds == self.style) return;
	if (self->sounds == self->style)
	{
		return;
	}
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte (to::everyone (), G->FL_MONSTER_);
	// WriteByte(MSG_ALL, self.style);
	qc::WriteByte (to::everyone (), self->style);
	// WriteByte(MSG_ALL, self.style);
	qc::WriteByte (to::everyone (), self->style);
	// entity t = find(world, classname, "trigger_music");
	t = bi::find (G->world, fld::classname, qstr::trigger_music).ofs ();
	// while(t) { t.sounds = self.style; t = find(t, classname, "trigger_music"); }
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		Ent (t).set (&qfields::sounds, self->style);
		t = bi::find (Ent (t), fld::classname, qstr::trigger_music).ofs ();
	}
	// };
}

/*QUAKED trigger_music (.5 .5 .5) (-8 -8 -8) (8 8 8)
When used (it needs a targetname), switches the music to track "style" (default 3) (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:215
void trigger_music (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_music);
	// self.sounds = world.sounds;
	self.set (&qfields::sounds, E (G->world)->sounds);
	// if(!self.targetname) { remove(self); return; }
	if (QCPP_SNOT (self->targetname))
	{
		bi::remove (self);
		return;
	}
	// if(!self.style) self.style = 3;
	if (!QI (self->style))
	{
		self.set (&qfields::style, 3.0f);
	}
	// self.use = MG3_music_use;
	self.set (&qfields::use, G->MG3_music_use);
	// };
}

// vr_mg3_triggers.qc:224
void MG3_heal_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_heal_touch);
	// if(other.classname != "player") return;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// if(self.attack_finished > time) return;
	if (self->attack_finished > G->time)
	{
		return;
	}
	// T_Heal(other, self.dmg, FALSE);
	qc::T_Heal (G->other, self->dmg, G->cVR_OffHand);
	// self.attack_finished = time + self.wait;
	self.set (&qfields::attack_finished, G->time + self->wait);
	// };
}

/*QUAKED trigger_heal (.5 .5 .5) ?
Heals a player inside it "dmg" health (default 1) every "wait" seconds (default 0.1), up to the player's maximum
(Dawn of the Machine).
*/
// vr_mg3_triggers.qc:234
void trigger_heal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_heal);
	// if(!self.dmg) self.dmg = 1;
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 1.0f);
	}
	// if(!self.wait) self.wait = 0.1;
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 0.100000001f);
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = MG3_heal_touch;
	self.set (&qfields::touch, G->MG3_heal_touch);
	// };
}

// vr_mg3_triggers.qc:242
void MG3_quad_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_quad_touch);
	int t0;
	// if(other.classname != "player") return;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// if(!VR_ItemUtil_EntHasItem(other, IID_QUAD)) {
	t0 = QI (qc::VR_ItemUtil_EntHasItem (G->other, G->MOVETYPE_BOUNCE_));
	if (!t0)
	{
		// VR_ItemUtil_EntAddItem(other, IID_QUAD);
		qc::VR_ItemUtil_EntAddItem (G->other, G->MOVETYPE_BOUNCE_);
		// sound(other, CHAN_ITEM, "items/damage.wav", 1, ATTN_NORM);
		qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_damage_wav, 1.0f, G->TRUE_);
	}
	// other.super_damage_finished = time + 0.1;
	G->other.set (&qfields::super_damage_finished, G->time + 0.100000001f);
	// other.super_time = 2;
	G->other.set (&qfields::super_time, 2.0f);
	// };
}

/*QUAKED trigger_quad (.5 .5 .5) ?
A player inside it has Quad Damage (it ends a tenth of a second after leaving) (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:254
void trigger_quad (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_quad);
	// precache_sound("items/damage.wav");
	bi::precache_sound (qstr::items_damage_wav);
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = MG3_quad_touch;
	self.set (&qfields::touch, G->MG3_quad_touch);
	// };
}

// vr_mg3_triggers.qc:261
void MG3_killmonster_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_killmonster_use);
	float t0, t1;
	int f;
	// entity f = find(world, targetname, self.target);
	f = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	// while(f) {
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// if((f.flags & FL_MONSTER) && f.health > 0) T_Damage(f, activator, activator, f.health * 2);
		t0 = (float)((int)E (f)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (f)->health > 0.0f;
		}
		if (t0 && t1)
		{
			qc::T_Damage (Ent (f), G->activator, G->activator, E (f)->health * 2.0f);
		}
		// f = find(f, targetname, self.target);
		f = bi::find (Ent (f), fld::targetname, E (G->self)->target).ofs ();
	}
	// }
	// };
}

/*QUAKED trigger_relay_killmonster (.5 .5 .5) (-8 -8 -8) (8 8 8)
When used, kills the living monsters it targets (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:271
void trigger_relay_killmonster (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_relay_killmonster);
	int t1 = I (80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(!self.targetname || !self.target) { dprint("trigger_relay_killmonster without a target or targetname: removed\n"); remove(self); return; }
	t0 = QI (QCPP_SNOT (self->targetname));
	if (!t0)
	{
		t1 = QI (QCPP_SNOT (self->target));
	}
	if (QF (t0) || QF (t1))
	{
		bi::dprint (qstr::trigger_relay_killmonster_without_a);
		bi::remove (self);
		return;
	}
	// self.use = MG3_killmonster_use;
	self.set (&qfields::use, G->MG3_killmonster_use);
	// };
}

// vr_mg3_triggers.qc:280
void MG3_HealthTarget (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_HealthTarget);
	float fraction;
	int os, oa, t, nx;
	// if(targ.max_health <= 0) return;
	if (E (targ)->max_health <= 0.0f)
	{
		return;
	}
	// float fraction = targ.health / targ.max_health;
	fraction = E (targ)->health / E (targ)->max_health;
	// entity os = self, oa = activator;
	os = G->self.ofs ();
	oa = G->activator.ofs ();
	// entity t = find(world, targetname, targ.health_target);
	t = bi::find (G->world, fld::targetname, E (targ)->health_target).ofs ();
	// while(t) {
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// entity nx = find(t, targetname, targ.health_target);
		nx = bi::find (Ent (t), fld::targetname, E (targ)->health_target).ofs ();
		// if(t.classname != "trigger_health_relay") dprint(sprintf("%s's health_target %s names a %s\n", targ.classname, targ.health_target, t.classname));
		if (QI (QCPP_SNE (E (t)->classname, qstr::trigger_health_relay)))
		{
			bi::dprint (bi::sprintf (qstr::s_s_health_target_s_names,
			                         E (targ)->classname.bits (),
			                         E (targ)->health_target.bits (),
			                         E (t)->classname.bits ()));
			// else if(fraction < t.health) {
		}
		else if (fraction < E (t)->health)
		{
			// self = t; activator = attacker;
			G->self = Ent (t);
			G->activator = attacker;
			// SUB_UseTargets();
			qc::SUB_UseTargets ();
			// remove(t);
			bi::remove (Ent (t));
		}
		// t = nx;
		t = nx;
	}
	// }
	// self = os; activator = oa;
	G->self = Ent (os);
	G->activator = Ent (oa);
	// };
}

/*QUAKED trigger_health_relay (.5 .5 .5) (-8 -8 -8) (8 8 8)
Named by a monster's "health_target": fires its targets once, when the monster is hit with less than "health" (a
fraction of its full health, default 0.5) left. Can also be used as a relay (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:301
void trigger_health_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_health_relay);
	float t0;
	// if(MG3_CoopRemoved()) return;
	t0 = qc::MG3_CoopRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(!self.health) self.health = 0.5;
	if (!QI (self->health))
	{
		self.set (&qfields::health, 0.5f);
	}
	// self.use = SUB_UseTargets;
	self.set (&qfields::use, G->SUB_UseTargets);
	// };
}

// vr_mg3_triggers.qc:312
void MG3_AggroDelayed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_AggroDelayed);
	int oself, oa, b;
	// entity oself = self, oa = activator;
	oself = G->self.ofs ();
	oa = G->activator.ofs ();
	// entity b = find(world, targetname, self.target);
	b = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	// while(b) {
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		// if(!b.enemy && b.use) {
		if (QCPP_ENOT (E (b)->enemy) && E (b)->use.bits ())
		{
			// self = b; activator = oself.enemy;
			G->self = Ent (b);
			G->activator = E (oself)->enemy;
			// b.use();
			QCALLD (E (b)->use);
			// self = oself;
			G->self = Ent (oself);
		}
		// b = find(b, targetname, oself.target);
		b = bi::find (Ent (b), fld::targetname, E (oself)->target).ofs ();
	}
	// }
	// activator = oa;
	G->activator = Ent (oa);
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_triggers.qc:326
void MG3_AggroWake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_AggroWake);
	float t0;
	int name, b, t;
	// if(!cvar_hget(cvarh_vr_mg3_aggro_groups)) return;
	t0 = qbi::cvar_hget (G->cvarh_vr_mg3_aggro_groups);
	if (!QI (t0))
	{
		return;
	}
	// string name = self.aggro_target;
	name = self->aggro_target.id ();
	// self.aggro_target = string_null;
	self.set (&qfields::aggro_target, G->string_null);
	// entity b = find(world, aggro_target, name);
	b = bi::find (G->world, fld::aggro_target, Str (name)).ofs ();
	// while(b) { b.aggro_target = string_null; b = find(b, aggro_target, name); }
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		Ent (b).set (&qfields::aggro_target, G->string_null);
		b = bi::find (Ent (b), fld::aggro_target, Str (name)).ofs ();
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "DelayedAggro";
	Ent (t).set (&qfields::classname, qstr::delayedaggro);
	// t.target = name;
	Ent (t).set (&qfields::target, game::Str (name));
	// t.enemy = self.enemy;
	Ent (t).set (&qfields::enemy, self->enemy);
	// t.think = MG3_AggroDelayed;
	Ent (t).set (&qfields::think, G->MG3_AggroDelayed);
	// t.nextthink = time + 0.1;
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_triggers.qc:345
void MG3_lore_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_lore_touch);
	// if(!(other.flags & FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if(time > other.MG3_lore_next) {
	if (G->time > E (G->other)->MG3_lore_next)
	{
		// other.MG3_lore_next = time + 0.5;
		G->other.set (&qfields::MG3_lore_next, G->time + 0.5f);
		// centerprint(other, self.message);
		qc::centerprint (G->other, self->message);
	}
	// other.MG3_lore_clear = time + MG3_LORE_DWELL;
	G->other.set (&qfields::MG3_lore_clear, G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// vr_mg3_triggers.qc:353
void MG3_LorePostThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LorePostThink);
	float t0, t1;
	// if(self.MG3_lore_clear && time > self.MG3_lore_clear) {
	t0 = self->MG3_lore_clear;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time > self->MG3_lore_clear;
	}
	if (t0 && t1)
	{
		// self.MG3_lore_clear = 0;
		self.set (&qfields::MG3_lore_clear, 0.0f);
		// self.MG3_lore_next = 0;
		self.set (&qfields::MG3_lore_next, 0.0f);
		// centerprint(self, "");
		qc::centerprint (self, qstr::empty);
	}
	// };
}

/*QUAKED trigger_lore (0 .5 .8) ?
Shows its "message" (a $localized string or text) to a player standing in it, gone a few seconds after leaving
(Dawn of the Machine).
*/
// vr_mg3_triggers.qc:364
void trigger_lore (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_lore);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float t0;
	// if(mapname == "hub") { // the hub's rune hints, once the rune is home
	if (QCPP_SEQ (G->mapname, qstr::hub))
	{
		// if((serverflags & MG3_SF_RUNE1) && self.message == "$mg3_hub_rune1_hint") self.message = "$mg3_hub_rune1_hint_complete";
		t0 = (float)((int)G->serverflags & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SEQ (self->message, qstr::mg3_hub_rune1_hint);
		}
		if (t0 && t1)
		{
			self.set (&qfields::message, qstr::mg3_hub_rune1_hint_complete);
			// else if((serverflags & MG3_SF_RUNE2) && self.message == "$mg3_hub_rune2_hint") self.message = "$mg3_hub_rune2_hint_complete";
		}
		else
		{
			t0 = (float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = QCPP_SEQ (self->message, qstr::mg3_hub_rune2_hint);
			}
			if (t0 && t1)
			{
				self.set (&qfields::message, qstr::mg3_hub_rune2_hint_complete);
				// else if((serverflags & MG3_SF_RUNE3) && self.message == "$mg3_hub_rune3_hint") self.message = "$mg3_hub_rune3_hint_complete";
			}
			else
			{
				t0 = (float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = QCPP_SEQ (self->message, qstr::mg3_hub_rune3_hint);
				}
				if (t0 && t1)
				{
					self.set (&qfields::message, qstr::mg3_hub_rune3_hint_complete);
				}
				// if(mapname == "map4" && self.message == "$mg3_hint_bloody_nightmare_new"
			}
		}
	}
	t0 = QCPP_SEQ (G->mapname, qstr::map4) && QCPP_SEQ (self->message, qstr::mg3_hint_bloody_nightmare_new);
	// && (serverflags & (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED | MG3_SF_BN_NEWGAME))) {
	if (t0 && (float)((int)G->serverflags & (int)448.0f))
	{
		// remove(self); return; // Bloody Nightmare's hint, once it is known
		bi::remove (self);
		return;
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = MG3_lore_touch;
	self.set (&qfields::touch, G->MG3_lore_touch);
	// };
}

// vr_mg3_triggers.qc:381
void MG3_rune_relay_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_rune_relay_use);
	// if((self.spawnflags & MG3_SF_RUNES & serverflags) != (self.spawnflags & MG3_SF_RUNES)) return;
	if ((float)((int)(float)((int)self->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_) & (int)G->serverflags) !=
	    (float)((int)self->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_))
	{
		return;
	}
	// self.think = SUB_UseTargets;
	self.set (&qfields::think, G->SUB_UseTargets);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED trigger_rune_relay (.5 .5 .5) (-8 -8 -8) (8 8 8) RUNE1 RUNE2 RUNE3 RUNE4
When used, fires its targets if every rune its flags name has been collected (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:389
void trigger_rune_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_rune_relay);
	float t0;
	// if(MG3_CoopRemoved()) return;
	t0 = qc::MG3_CoopRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.use = MG3_rune_relay_use;
	self.set (&qfields::use, G->MG3_rune_relay_use);
	// };
}

// vr_mg3_triggers.qc:394
void MG3_rune_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_rune_counter_use);
	const Ent self = game::self ();
	// if(MG3_RuneCount() >= self.count) SUB_UseTargets();
	F (OFS_RETURN) = qc::MG3_RuneCount ();
	if (F (OFS_RETURN) >= self->count)
	{
		qc::SUB_UseTargets ();
	}
	// };
}

/*QUAKED trigger_rune_counter (.5 .5 .5) (-8 -8 -8) (8 8 8)
When used, fires its targets if at least "count" runes (default 2) have been collected (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:400
void trigger_rune_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_rune_counter);
	float t0;
	// if(MG3_CoopRemoved()) return;
	t0 = qc::MG3_CoopRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(!self.count) self.count = 2;
	if (!QI (self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	// self.use = MG3_rune_counter_use;
	self.set (&qfields::use, G->MG3_rune_counter_use);
	// };
}

// vr_mg3_triggers.qc:410
void MG3_setskill_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_setskill_use);
	int msg;
	// if(activator.classname != "player") return;
	if (QI (QCPP_SNE (E (G->activator)->classname, qstr::player)))
	{
		return;
	}
	// string msg = self.message;
	msg = self->message.id ();
	// if(msg != "4" && (serverflags & MG3_SF_BN_ACTIVE)) serverflags = serverflags - MG3_SF_BN_ACTIVE;
	if (QCPP_SNE (msg, qstr::n4) && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		G->serverflags = G->serverflags - G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// if(msg == "0") { bprint("$mg3_hub_selected_easy"); bprint("\n"); }
	if (QCPP_SEQ (msg, qstr::n0))
	{
		game::bprint (qstr::mg3_hub_selected_easy, qstr::nl);
		// else if(msg == "1") { bprint("$mg3_hub_selected_normal"); bprint("\n"); }
	}
	else if (QCPP_SEQ (msg, qstr::n1))
	{
		game::bprint (qstr::mg3_hub_selected_normal, qstr::nl);
		// else if(msg == "2") { bprint("$mg3_hub_selected_hard"); bprint("\n"); }
	}
	else if (QCPP_SEQ (msg, qstr::n2))
	{
		game::bprint (qstr::mg3_hub_selected_hard, qstr::nl);
		// else if(msg == "3") { bprint("$mg3_hub_selected_nightmare"); bprint("\n"); }
	}
	else if (QCPP_SEQ (msg, qstr::n3))
	{
		game::bprint (qstr::mg3_hub_selected_nightmare, qstr::nl);
		// else if(msg == "4") {
	}
	else if (QCPP_SEQ (msg, qstr::n4))
	{
		// bprint("$mg3_selected_bloody_nightmare");
		bi::bprint (qstr::mg3_selected_bloody_nightmare);
		// serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED;
		G->serverflags = (float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
		                         (int)G->VR_HANDGUARD_MAIN_);
		// cvar_set("vr_mg3_bn_discovered", "1");
		bi::cvar_set (qstr::vr_mg3_bn_discovered, qstr::n1);
		// msg = "3";
		msg = qstr::n3.id ();
		// else { dprint(sprintf("trigger_relay_setskill: message %s is not a skill\n", msg)); return; }
	}
	else
	{
		bi::dprint (bi::sprintf (qstr::trigger_relay_setskill_message_s_is, msg));
		return;
		// cvar_set("skill", msg);
	}
	bi::cvar_set (qstr::skill, Str (msg));
	// };
}

/*QUAKED trigger_relay_setskill (.5 .5 .5) (-8 -8 -8) (8 8 8)
When a player uses it, sets the skill named by "message": 0 easy, 1 normal, 2 hard, 3 nightmare, 4 Bloody Nightmare
(Dawn of the Machine).
*/
// vr_mg3_triggers.qc:431
void trigger_relay_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_relay_setskill);
	// self.use = MG3_setskill_use;
	self.set (&qfields::use, G->MG3_setskill_use);
	// };
}

// vr_mg3_triggers.qc:441
void MG3_bn_relay_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_bn_relay_use);
	const Ent self = game::self ();
	float sf, t0, t1;
	// float sf = self.spawnflags;
	sf = self->spawnflags;
	// if((sf & MG3_REQUIRE_BN_ACTIVE) && !(serverflags & MG3_SF_BN_ACTIVE)) return;
	t0 = (float)((int)sf & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		return;
	}
	// if((sf & MG3_REQUIRE_BN_NEWGAME) && !(serverflags & MG3_SF_BN_NEWGAME)) return;
	t0 = (float)((int)sf & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	if (t0 && t1)
	{
		return;
	}
	// if((sf & MG3_REQUIRE_BN_DISCOVERED) && !(serverflags & MG3_SF_BN_DISCOVERED)) return;
	t0 = (float)((int)sf & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (t0 && t1)
	{
		return;
	}
	// if((sf & MG3_REQUIRE_BN_NOT_ACTIVE) && (serverflags & MG3_SF_BN_ACTIVE)) return;
	t0 = (float)((int)sf & (int)G->FL_CLIENT_);
	if (t0 && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_))
	{
		return;
	}
	// if((sf & MG3_REQUIRE_BN_NOT_NEWGAME) && (serverflags & MG3_SF_BN_NEWGAME)) return;
	t0 = (float)((int)sf & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	if (t0 && (float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_))
	{
		return;
	}
	// if((sf & MG3_REQUIRE_BN_NOT_DISCOVERED) && (serverflags & MG3_SF_BN_DISCOVERED)) return;
	t0 = (float)((int)sf & (int)G->FL_MONSTER_);
	if (t0 && (float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_))
	{
		return;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

/*QUAKED trigger_bloodynightmare_relay (.5 .5 .5) (-8 -8 -8) (8 8 8) ACTIVE NEWGAME DISCOVERED NOT_ACTIVE NOT_NEWGAME NOT_DISCOVERED
When used, fires its targets only if Bloody Nightmare is in the states its flags require: on, its new game, found, or
not (Dawn of the Machine).
*/
// vr_mg3_triggers.qc:455
void trigger_bloodynightmare_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_bloodynightmare_relay);
	// self.use = MG3_bn_relay_use;
	self.set (&qfields::use, G->MG3_bn_relay_use);
	// };
}

// vr_mg3_triggers.qc:466
void MG3_BossEnding ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BossEnding);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!coop && p && p.health <= 0) { dprint("MG3_BossEnding: the player is dead, no completion\n"); return; }
	if (((!G->coop) && QF (p)) && E (p)->health <= 0.0f)
	{
		bi::dprint (qstr::mg3_bossending_the_player_is_dead);
		return;
	}
	// while(p) {
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// p.ammo_shells = 25; p.ammo_nails = 0; p.ammo_rockets = 0; p.ammo_cells = 0;
		Ent (p).set (&qfields::ammo_shells, 25.0f);
		Ent (p).set (&qfields::ammo_nails, 0.0f);
		Ent (p).set (&qfields::ammo_rockets, 0.0f);
		Ent (p).set (&qfields::ammo_cells, 0.0f);
		// p.armortype = 0; p.armorvalue = 0;
		Ent (p).set (&qfields::armortype, 0.0f);
		Ent (p).set (&qfields::armorvalue, 0.0f);
		// VR_ItemUtil_EntDelItem(p, IID_ARMOR1); VR_ItemUtil_EntDelItem(p, IID_ARMOR2); VR_ItemUtil_EntDelItem(p, IID_ARMOR3);
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->TRUE_);
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->VR_ATT_DAGGER_);
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// if(serverflags & MG3_SF_BN_ACTIVE) {
	if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if(serverflags & MG3_SF_BN_NEWGAME) nextmap = "boss2"; // (upstream: should not happen)
		if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			G->nextmap = qstr::boss2;
			// else {
			goto s193012;
		}
		// nextmap = "map1";
		G->nextmap = qstr::map1;
		// serverflags = MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED | MG3_SF_BN_NEWGAME; // the runes cleared
		G->serverflags = 448.0f;
		// MG3_upgrade_health = MG3_upgrade_shells = MG3_upgrade_nails = MG3_upgrade_rockets = MG3_upgrade_cells = 0;
		G->MG3_upgrade_cells = 0.0f;
		G->MG3_upgrade_rockets = 0.0f;
		G->MG3_upgrade_nails = 0.0f;
		G->MG3_upgrade_shells = 0.0f;
		G->MG3_upgrade_health = 0.0f;
		// p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// while(p) {
		for (;;)
		{
			frame.loop ();
			if (!p)
				goto s193012;
			// p.max_health = VR_MaxHealth(p);
			Ent (p).set (&qfields::max_health, qc::VR_MaxHealth (Ent (p)));
			// p.health = p.max_health;
			Ent (p).set (&qfields::health, E (p)->max_health);
			// p = VR_NextPlayer(p);
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// }
	}
	// else nextmap = "start";
	G->nextmap = qstr::start;
	// MG_intermissiontext = "$mg3_qc_boss_finale";
s193012:
	G->MG_intermissiontext = qstr::mg3_qc_boss_finale;
	// execute_changelevel();
	qc::execute_changelevel (game::self ());
	// };
}

// vr_mg3_triggers.qc:494
void MG3_ShubEnding ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShubEnding);
	// nextmap = "start";
	G->nextmap = qstr::start;
	// MG_intermissiontext = "$map_dopa_endtext_final"; // (upstream's choice of text)
	G->MG_intermissiontext = qstr::map_dopa_endtext_final;
	// execute_changelevel();
	qc::execute_changelevel (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_CoopRemoved ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_CoopRemoved (game::self ());
}
void trigger_always ()
{
	float* const qg = qcvm->globals;
	qc::trigger_always (game::self ());
	QCPP_DONEG ();
}
void MG3_door_relay_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_door_relay_use ();
	QCPP_DONEG ();
}
void trigger_door_relay ()
{
	float* const qg = qcvm->globals;
	qc::trigger_door_relay (game::self ());
	QCPP_DONEG ();
}
void MG3_doorgroup_relay_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_doorgroup_relay_use ();
	QCPP_DONEG ();
}
void trigger_doorgroup_relay ()
{
	float* const qg = qcvm->globals;
	qc::trigger_doorgroup_relay (game::self ());
	QCPP_DONEG ();
}
void MG3_teleport_silent_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_teleport_silent_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_teleport_silent ()
{
	float* const qg = qcvm->globals;
	qc::trigger_teleport_silent (game::self ());
	QCPP_DONEG ();
}
void MG3_multitouch_think ()
{
	float* const qg = qcvm->globals;
	qc::MG3_multitouch_think ();
	QCPP_DONEG ();
}
void MG3_multitouch_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_multitouch_touch ();
	QCPP_DONEG ();
}
void trigger_multitouch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_multitouch (game::self ());
	QCPP_DONEG ();
}
void MG3_explosion_child_activate ()
{
	float* const qg = qcvm->globals;
	qc::MG3_explosion_child_activate ();
	QCPP_DONEG ();
}
void MG3_explosion_repeater_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_explosion_repeater_use ();
	QCPP_DONEG ();
}
void trigger_explosion_repeater ()
{
	float* const qg = qcvm->globals;
	qc::trigger_explosion_repeater (game::self ());
	QCPP_DONEG ();
}
void MG3_music_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_music_use (game::self ());
	QCPP_DONEG ();
}
void trigger_music ()
{
	float* const qg = qcvm->globals;
	qc::trigger_music (game::self ());
	QCPP_DONEG ();
}
void MG3_heal_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_heal_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_heal ()
{
	float* const qg = qcvm->globals;
	qc::trigger_heal (game::self ());
	QCPP_DONEG ();
}
void MG3_quad_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_quad_touch ();
	QCPP_DONEG ();
}
void trigger_quad ()
{
	float* const qg = qcvm->globals;
	qc::trigger_quad (game::self ());
	QCPP_DONEG ();
}
void MG3_killmonster_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_killmonster_use ();
	QCPP_DONEG ();
}
void trigger_relay_killmonster ()
{
	float* const qg = qcvm->globals;
	qc::trigger_relay_killmonster (game::self ());
	QCPP_DONEG ();
}
void MG3_HealthTarget ()
{
	float* const qg = qcvm->globals;
	qc::MG3_HealthTarget (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void trigger_health_relay ()
{
	float* const qg = qcvm->globals;
	qc::trigger_health_relay (game::self ());
	QCPP_DONEG ();
}
void MG3_AggroDelayed ()
{
	float* const qg = qcvm->globals;
	qc::MG3_AggroDelayed ();
	QCPP_DONEG ();
}
void MG3_AggroWake ()
{
	float* const qg = qcvm->globals;
	qc::MG3_AggroWake (game::self ());
	QCPP_DONEG ();
}
void MG3_lore_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_lore_touch (game::self ());
	QCPP_DONEG ();
}
void MG3_LorePostThink ()
{
	float* const qg = qcvm->globals;
	qc::MG3_LorePostThink (game::self ());
	QCPP_DONEG ();
}
void trigger_lore ()
{
	float* const qg = qcvm->globals;
	qc::trigger_lore (game::self ());
	QCPP_DONEG ();
}
void MG3_rune_relay_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_rune_relay_use (game::self ());
	QCPP_DONEG ();
}
void trigger_rune_relay ()
{
	float* const qg = qcvm->globals;
	qc::trigger_rune_relay (game::self ());
	QCPP_DONEG ();
}
void MG3_rune_counter_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_rune_counter_use ();
	QCPP_DONEG ();
}
void trigger_rune_counter ()
{
	float* const qg = qcvm->globals;
	qc::trigger_rune_counter (game::self ());
	QCPP_DONEG ();
}
void MG3_setskill_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_setskill_use (game::self ());
	QCPP_DONEG ();
}
void trigger_relay_setskill ()
{
	float* const qg = qcvm->globals;
	qc::trigger_relay_setskill (game::self ());
	QCPP_DONEG ();
}
void MG3_bn_relay_use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_bn_relay_use ();
	QCPP_DONEG ();
}
void trigger_bloodynightmare_relay ()
{
	float* const qg = qcvm->globals;
	qc::trigger_bloodynightmare_relay (game::self ());
	QCPP_DONEG ();
}
void MG3_BossEnding ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BossEnding ();
	QCPP_DONEG ();
}
void MG3_ShubEnding ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ShubEnding ();
	QCPP_DONEG ();
}
} // namespace qct
