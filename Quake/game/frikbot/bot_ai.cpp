// bot_ai.cpp -- the game code of QuakeC's frikbot/bot_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_run.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/frikbot/bot_ai.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int b_aiflags = 2976;
constexpr int target = 90;
constexpr int b_angle_x = 2996;
constexpr int v_angle_x = 70;
constexpr int weapon = 50;
constexpr int weaponflags = 124;
constexpr int ai_time = 2970;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int target_onstack = 9554;
constexpr int target_add = 9555;
constexpr int target_drop = 9556;
constexpr int bot_lost = 9557;
constexpr int bot_check_lost = 9558;
constexpr int bot_handle_ai = 9559;
constexpr int bot_path = 9560;
constexpr int get_weapon_priority = 9561;
constexpr int priority_for_thing = 9562;
constexpr int bot_look_for_crap = 9563;
constexpr int bot_angle_set = 9564;
constexpr int BotAI = 9565;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm added_best {64041}; // "added best:"
constexpr game::StrImm bot_look_for_crap {64036}; // "bot_look_for_crap("
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm forcegrab_wav {54190}; // "forcegrab.wav"
constexpr game::StrImm found_nothing_best_world_nl {64040}; // "found nothing (best == world)\n"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm func_wall {64033}; // "func_wall"
constexpr game::StrImm invalid_target_tg {64031}; // "Invalid target tg '"
constexpr game::StrImm item_artifact_envirosuit {53999}; // "item_artifact_envirosuit"
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm nl {54074}; // "'\n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_3 {64038}; // "]\n"
constexpr game::StrImm nl_4 {53510}; // "\n"
constexpr game::StrImm nl_nl {55727}; // "\n\n"
constexpr game::StrImm plat {56292}; // "plat"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm priority_for_thing {64034}; // "priority_for_thing("
constexpr game::StrImm progs_armor_mdl {53922}; // "progs/armor.mdl"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm radius {64037}; // ") [radius: "
constexpr game::StrImm space_dash_gt_space {64039}; // " -> "
constexpr game::StrImm temp_waypoint {64009}; // "temp_waypoint"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm train {56769}; // "train"
constexpr game::StrImm trigger_teleport {53551}; // "trigger_teleport"
constexpr game::StrImm waypoint {64006}; // "waypoint"
constexpr game::StrImm weapon_grenadelauncher {54107}; // "weapon_grenadelauncher"
constexpr game::StrImm weapon_lightning {54118}; // "weapon_lightning"
constexpr game::StrImm weapon_nailgun {54099}; // "weapon_nailgun"
constexpr game::StrImm weapon_rocketlauncher {54113}; // "weapon_rocketlauncher"
constexpr game::StrImm weapon_supernailgun {54103}; // "weapon_supernailgun"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// frikbot/bot_ai.qc:56
float target_onstack (Ent self, Ent scot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_onstack);
	// if(scot == world)
	if (scot == G->world)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.target1 == scot)
	if (self->target1 == scot)
	{
		// return 1;
		return 1.0f;
	}
	// if(self.target2 == scot)
	if (self->target2 == scot)
	{
		// return 2;
		return 2.0f;
	}
	// if(self.target3 == scot)
	if (self->target3 == scot)
	{
		// return 3;
		return 3.0f;
	}
	// if(self.target4 == scot)
	if (self->target4 == scot)
	{
		// return 4;
		return 4.0f;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_ai.qc:97
void target_add (Ent self, Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_add);
	float t0;
	// if(ent == world)
	if (ent == G->world)
	{
		// return;
		return;
	}
	// if(target_onstack(ent))
	t0 = qc::target_onstack (self, ent) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// self.target4 = self.target3;
	self.set (&qfields::target4, self->target3);
	// self.target3 = self.target2;
	self.set (&qfields::target3, self->target2);
	// self.target2 = self.target1;
	self.set (&qfields::target2, self->target1);
	// self.target1 = ent;
	self.set (&qfields::target1, ent);
	// self.search_time = time + 5;
	self.set (&qfields::search_time, G->time + 5.0f);
	// };
}

// frikbot/bot_ai.qc:131
void target_drop (Ent self, Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_drop);
	float tg;
	// tg = target_onstack(ent);
	tg = qc::target_onstack (self, ent);
	// if(tg == 1)
	switch (qcpp_case (tg))
	{
		case 1:
        // self.target1 = self.target2;
			self.set (&qfields::target1, self->target2);
        // self.target2 = self.target3;
			self.set (&qfields::target2, self->target3);
        // self.target3 = self.target4;
			self.set (&qfields::target3, self->target4);
        // self.target4 = world;
			self.set (&qfields::target4, G->world);
        // else if(tg == 2)
			break;
		case 2:
        // self.target1 = self.target3;
			self.set (&qfields::target1, self->target3);
        // self.target2 = self.target4;
			self.set (&qfields::target2, self->target4);
        // self.target3 = self.target4 = world;
			self.set (&qfields::target4, G->world);
			self.set (&qfields::target3, G->world);
        // else if(tg == 3)
			break;
		case 3:
        // self.target1 = self.target4;
			self.set (&qfields::target1, self->target4);
        // self.target2 = self.target3 = self.target4 = world;
			self.set (&qfields::target4, G->world);
			self.set (&qfields::target3, G->world);
			self.set (&qfields::target2, G->world);
        // else if(tg == 4)
			break;
		case 4:
        // self.target1 = self.target2 = self.target3 = self.target4 = world;
			self.set (&qfields::target4, G->world);
			self.set (&qfields::target3, G->world);
			self.set (&qfields::target2, G->world);
			self.set (&qfields::target1, G->world);
        // else
        // bprint("Invalid target tg '");
			break;
		default:
        // bprint(ftos(tg));
        // bprint("'\n");
			game::bprint (qstr::invalid_target_tg, tg, qstr::nl);
        // self.search_time = time + 5;
			break;
	}
	self.set (&qfields::search_time, G->time + 5.0f);
	// };
}

// frikbot/bot_ai.qc:179
void bot_lost (Ent self, Ent targ, float success)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_lost);
	float t1;
	int t0;
	// if(!targ)
	if (!targ)
	{
		// return;
		return;
	}
	// target_drop(targ);
	qc::target_drop (self, targ);
	// if(targ.classname == "waypoint")
	if (QCPP_SEQ (E (targ)->classname, qstr::waypoint))
	{
		// targ.b_sound = targ.b_sound - (targ.b_sound & ClientBitFlag(self.b_clientno));
		t0 = QI (E (targ)->b_sound);
		t1 = E (targ)->b_sound;
		t1 = (float)((int)t1 & (int)qc::ClientBitFlag (self->b_clientno));
		t0 = QI (QF (t0) - t1);
		targ.set (&qfields::b_sound, QF (t0));
	}
	// if(!success)
	if (!QI (success))
	{
		// self.target1 = self.target2 = self.target3 = self.target4 = world;
		self.set (&qfields::target4, G->world);
		self.set (&qfields::target3, G->world);
		self.set (&qfields::target2, G->world);
		self.set (&qfields::target1, G->world);
		// self.last_way = FindWayPoint(self.current_way);
		self.set (&qfields::last_way, qc::FindWayPoint (self, self->current_way));
		// ClearMyRoute();
		qc::ClearMyRoute (self);
		// self.b_aiflags = 0;
		self.set (&qfields::b_aiflags, 0.0f);
		// else
		// if(targ.classname == "item_artifact_invisibility")
	}
	else
	{
		if (QCPP_SEQ (E (targ)->classname, qstr::item_artifact_invisibility))
		{
			// if(self.items & 524288)
			if ((float)((int)self->items & (int)524288.0f) != 0.0f)
			{
				// bot_start_topic(3);
				qc::bot_start_topic (self, 3.0f);
			}
			// if(targ.flags & FL_ITEM)
		}
		if ((float)((int)E (targ)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// if(targ.model == string_null)
			if (QCPP_SEQ (E (targ)->model, G->string_null))
			{
				// targ._last = world;
				targ.set (&qfields::_last, G->world);
				// else
				// targ._last = self;
			}
			else
			{
				targ.set (&qfields::_last, self);
				// if(targ.classname != "player")
			}
		}
	}
	if (QI (QCPP_SNE (E (targ)->classname, qstr::player)))
	{
		// targ.search_time = time + 5;
		targ.set (&qfields::search_time, G->time + 5.0f);
	}
	// };
}

// frikbot/bot_ai.qc:230
void bot_check_lost (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_check_lost);
	float t2 = F (86474); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 dist;
	// if(targ == world)
	if (targ == G->world)
	{
		// return;
		return;
	}
	// vector dist = realorigin(targ) - self.origin;
	QSETV (OFS_RETURN, qc::realorigin (targ));
	dist = QV (OFS_RETURN) - self->origin;
	// dist_z = 0;
	dist.z = 0.0f;
	// if(targ.flags & FL_ITEM)
	if ((float)((int)E (targ)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// if(vlen(targ.origin - self.origin) < 32)
		t1 = qbi::vlen (E (targ)->origin - self->origin) < 32.0f;
		if (QI (t1))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost (self, targ, G->TRUE_);
			// else if(targ.model == string_null)
		}
		else if (QCPP_SEQ (E (targ)->model, G->string_null))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost (self, targ, G->TRUE_);
		}
		// else if(targ.classname == "waypoint")
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::waypoint))
	{
		// if(!(self.b_aiflags & (AI_SNIPER | AI_AMBUSH)))
		if (!QI ((float)((int)self->b_aiflags & (int)24576.0f)))
		{
			// if(self.b_aiflags & AI_RIDE_TRAIN)
			if ((float)((int)self->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				// if(vlen(targ.origin - self.origin) < 48)
				t1 = qbi::vlen (E (targ)->origin - self->origin) < 48.0f;
				if (QI (t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost (self, targ, G->TRUE_);
				}
				// else if(self.b_aiflags & AI_PRECISION)
			}
			else if ((float)((int)self->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if(vlen(targ.origin - self.origin) < 24)
				t1 = qbi::vlen (E (targ)->origin - self->origin) < 24.0f;
				if (QI (t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost (self, targ, G->TRUE_);
				}
				// else if(vlen(targ.origin - self.origin) < 32)
			}
			else
			{
				t1 = qbi::vlen (E (targ)->origin - self->origin) < 32.0f;
				if (QI (t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost (self, targ, G->TRUE_);
				}
				// else if(targ.classname == "temp_waypoint")
			}
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::temp_waypoint))
	{
		// if(vlen(targ.origin - self.origin) < 32)
		t1 = qbi::vlen (E (targ)->origin - self->origin) < 32.0f;
		if (QI (t1))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost (self, targ, G->TRUE_);
		}
		// else if(targ.classname == "player")
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::player))
	{
		// if(targ.health <= 0)
		if (E (targ)->health <= 0.0f)
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost (self, targ, G->TRUE_);
			// else if((coop) || (teamplay && targ.team == self.team))
		}
		else
		{
			t1 = G->coop != 0.0f;
			if (!QI (t1))
			{
				t1 = G->teamplay != 0.0f;
				if (QI (t1))
				{
					t1 = E (targ)->team == self->team;
				}
				t1 = G->teamplay && t1;
			}
			if (G->coop || t1)
			{
				// if(targ.target1.classname == "player")
				if (QCPP_SEQ (E (E (targ)->target1)->classname, qstr::player))
				{
					// if(!targ.target1.ishuman)
					if (!QI (E (E (targ)->target1)->ishuman))
					{
						// bot_lost(targ, TRUE);
						qc::bot_lost (self, targ, G->TRUE_);
					}
					// else if(targ.teleport_time > time)
				}
				else if (E (targ)->teleport_time > G->time)
				{
					// self.keys = self.keys & 960;
					self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
					// else if(vlen(targ.origin - self.origin) < 128)
				}
				else
				{
					t1 = qbi::vlen (E (targ)->origin - self->origin) < 128.0f;
					if (QI (t1))
					{
						// if(vlen(targ.origin - self.origin) < 48)
						t1 = qbi::vlen (E (targ)->origin - self->origin) < 48.0f;
						if (QI (t1))
						{
							// frik_walkmove(self.origin - targ.origin);
							qc::frik_walkmove (self, self->origin - E (targ)->origin);
							// else
							// self.keys = self.keys & 960;
						}
						else
						{
							self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
							// bot_start_topic(4);
							qc::bot_start_topic (self, 4.0f);
							// self.search_time = time + 5; // never time out
						}
						self.set (&qfields::search_time, G->time + 5.0f);
						// else if(!fisible(targ))
					}
					else
					{
						t1 = qc::fisible (self, targ);
						if (!QI (t1))
						{
							// bot_lost(targ, FALSE);
							qc::bot_lost (self, targ, G->cVR_OffHand);
						}
						// else if(waypoint_mode > WM_LOADED)
					}
				}
			}
			else if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// if(vlen(targ.origin - self.origin) < 128)
				t1 = qbi::vlen (E (targ)->origin - self->origin) < 128.0f;
				if (QI (t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost (self, targ, G->TRUE_);
				}
				// else if(targ.classname == "func_button")
			}
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::func_button))
	{
		// if(targ.frame)
		if (E (targ)->frame != 0.0f)
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost (self, targ, G->TRUE_);
			// if(self.enemy == targ)
			if (self->enemy == targ)
			{
				// self.enemy = world;
				self.set (&qfields::enemy, G->world);
			}
			// else if((targ.movetype == MOVETYPE_NONE) && (targ.solid == SOLID_TRIGGER))
		}
	}
	else
	{
		t1 = E (targ)->movetype == G->cVR_OffHand;
		if (QI (t1))
		{
			t2 = E (targ)->solid == G->TRUE_;
		}
		if (t1 && t2)
		{
			// if(targ.nextthink >= time)
			if (E (targ)->nextthink >= G->time)
			{
				// bot_lost(targ, TRUE);
				qc::bot_lost (self, targ, G->TRUE_);
			}
			// if((targ.origin_z - self.origin_z) > 64)
		}
	}
	if ((E (targ)->origin.z - self->origin.z) > 64.0f)
	{
		// dist = targ.origin - self.origin;
		dist = E (targ)->origin - self->origin;
		// dist_z = 0;
		dist.z = 0.0f;
		// if(vlen(dist) < 32)
		t1 = qbi::vlen (dist) < 32.0f;
		if (QI (t1))
		{
			// if(self.flags & FL_ONGROUND)
			if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// if(!frik_recognize_plat(FALSE))
				t1 = qc::frik_recognize_plat (self, G->cVR_OffHand);
				if (!QI (t1))
				{
					// bot_lost(targ, FALSE);
					qc::bot_lost (self, targ, G->cVR_OffHand);
				}
				// else if(targ.classname == "train")
			}
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::train))
	{
		// if(frik_recognize_plat(FALSE))
		t1 = qc::frik_recognize_plat (self, G->cVR_OffHand) != 0.0f;
		if (QI (t1))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost (self, targ, G->TRUE_);
		}
		// if(time > self.search_time)
	}
	if (G->time > self->search_time)
	{
		// bot_lost(targ, FALSE);
		qc::bot_lost (self, targ, G->cVR_OffHand);
	}
	// };
}

// frikbot/bot_ai.qc:365
void bot_handle_ai ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_handle_ai);
	float t1;
	int newt;
	glm::vec3 v, v0;
	// if(self.b_aiflags & AI_WAIT)
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.keys = self.keys & 960;
		game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
	}
	// if(self.b_aiflags & AI_DOORFLAG) // was on a door when spawned
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// b_temp3 = self;
		G->b_temp3 = G->self;
		// self = self.last_way;
		G->self = E (G->self)->last_way;
		// if(!frik_recognize_plat(FALSE)) // if there is nothing there now
		t1 = qc::frik_recognize_plat (game::self (), G->cVR_OffHand);
		if (!QI (t1))
		{
			// newt = FindThing("door"); // this is likely the door responsible (crossfingers)
			newt = qc::FindThing (game::self (), qstr::door).ofs ();
			// self = b_temp3;
			G->self = G->b_temp3;
			// if(self.b_aiflags & AI_DOOR_NO_OPEN)
			if ((float)((int)E (G->self)->b_aiflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				// if(newt.nextthink)
				if (E (newt)->nextthink != 0.0f)
				{
					// self.keys = self.keys & 960; // wait until it closes
					game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
					// else
					// bot_lost(self.last_way, FALSE);
				}
				else
				{
					qc::bot_lost (game::self (), Ent (QI (E (G->self)->last_way.bits ())), G->cVR_OffHand);
					// else
					// if(newt.targetname != NULLSTR)
				}
			}
			else
			{
				if (QI (QCPP_SNE (E (newt)->targetname, I (616))))
				{
					// newt = find(world, target, newt.targetname);
					newt = bi::find (G->world, fld::target, E (newt)->targetname).ofs ();
					// if(newt.health > 0)
					if (E (newt)->health > 0.0f)
					{
						// self.enemy = newt;
						game::self ().set (&qfields::enemy, Ent (newt));
						// bot_weapon_switch(1);
						qc::bot_weapon_switch (game::self (), 1.0f);
						// else
						// target_add(newt);
					}
					else
					{
						qc::target_add (game::self (), Ent (newt));
						// self.b_aiflags = self.b_aiflags - AI_DOORFLAG;
					}
				}
				game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				// else
				// self = b_temp3;
			}
		}
		else
		{
			G->self = G->b_temp3;
			// if(self.b_aiflags & AI_JUMP)
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// bot_jump();
			qc::bot_jump (game::self ());
			// self.b_aiflags = self.b_aiflags - AI_JUMP;
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->QVR_VRBITS0_MAINHAND_RELOADING_);
		}
		// else if(self.b_aiflags & AI_SUPER_JUMP)
	}
	else if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if(self.weapon != WID_ROCKET_LAUNCHER)
		if (E (G->self)->weapon != 10.0f)
		{
			// self.impulse = 7;
			game::self ().set (&qfields::impulse, 7.0f);
			// else if(self.flags & FL_ONGROUND)
		}
		else if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.b_aiflags = self.b_aiflags - AI_SUPER_JUMP;
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// if(bot_can_rj(self))
			t1 = qc::bot_can_rj (G->self) != 0.0f;
			if (QI (t1))
			{
				// bot_jump();
				qc::bot_jump (game::self ());
				// self.v_angle_x = self.b_angle_x = 80;
				QSETF (G->self, fld::b_angle_x, 432977, 80.0f);
				QSETF (G->self, fld::v_angle_x, 432979, 80.0f);
				// self.button0 = TRUE;
				game::self ().set (&qfields::button0, G->TRUE_);
				// else
				// bot_lost(self.target1, FALSE);
			}
			else
			{
				qc::bot_lost (game::self (), Ent (QI (E (G->self)->target1.bits ())), G->cVR_OffHand);
				// if(self.b_aiflags & AI_SURFACE)
			}
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if(self.waterlevel > 2)
		if (E (G->self)->waterlevel > 2.0f)
		{
			// self.keys = KEY_MOVEUP;
			game::self ().set (&qfields::keys, G->TRUE_);
			// self.button2 = TRUE; // swim!
			game::self ().set (&qfields::button2, G->TRUE_);
			// else
			// self.b_aiflags = self.b_aiflags - AI_SURFACE;
		}
		else
		{
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// if(self.b_aiflags & AI_RIDE_TRAIN)
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// b_temp3 = self;
		G->b_temp3 = G->self;
		// self = self.last_way;
		G->self = E (G->self)->last_way;
		// if(!frik_recognize_plat(FALSE)) // if there is nothing there now
		t1 = qc::frik_recognize_plat (game::self (), G->cVR_OffHand);
		if (!QI (t1))
		{
			// self = b_temp3;
			G->self = G->b_temp3;
			// self.keys = self.keys & 960;
			game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
			// else
			// self = b_temp3;
		}
		else
		{
			G->self = G->b_temp3;
			// if(frik_recognize_plat(FALSE))
			t1 = qc::frik_recognize_plat (game::self (), G->cVR_OffHand) != 0.0f;
			if (QI (t1))
			{
				// v = realorigin(trace_ent) + trace_ent.origin - self.origin;
				QSETV (OFS_RETURN, qc::realorigin (G->trace_ent));
				v = (QV (OFS_RETURN) + E (G->trace_ent)->origin) - E (G->self)->origin;
				// v_z = 0;
				v.z = 0.0f;
				// if(vlen(v) < 24)
				t1 = qbi::vlen (v) < 24.0f;
				if (QI (t1))
				{
					// self.keys = self.keys & 960;
					game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
					// else
					// self.b_aiflags = self.b_aiflags | AI_PRECISION;
				}
				else
				{
					game::self ().set (&qfields::b_aiflags, (float)((int)E (G->self)->b_aiflags | (int)G->FL_MONSTER_));
					// self.keys = frik_KeysForDir(v);
					F (OFS_RETURN) = qc::frik_KeysForDir (game::self (), v);
					game::self ().set (&qfields::keys, F (OFS_RETURN));
					// if(self.b_aiflags & AI_PLAT_BOTTOM)
				}
			}
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
	{
		// newt = FindThing("plat");
		newt = qc::FindThing (game::self (), qstr::plat).ofs ();
		// if(newt.state != 1)
		if (E (newt)->state != 1.0f)
		{
			// v =  self.origin - realorigin(newt);
			v0 = E (G->self)->origin;
			v = v0 - qc::realorigin (Ent (newt));
			// v_z = 0;
			v.z = 0.0f;
			// if(vlen(v) > 96)
			t1 = qbi::vlen (v) > 96.0f;
			if (QI (t1))
			{
				// self.keys = self.keys & 960;
				game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
				// else
				// frik_walkmove(v);
			}
			else
			{
				qc::frik_walkmove (game::self (), v);
				// else
				// self.b_aiflags = self.b_aiflags - AI_PLAT_BOTTOM;
			}
		}
		else
		{
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
			// if(self.b_aiflags & AI_DIRECTIONAL)
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// if((normalize(self.last_way.origin - self.origin) * self.b_dir) > 0.4)
		if (qdot (qbi::normalize (E (E (G->self)->last_way)->origin - E (G->self)->origin), E (G->self)->b_dir) > 0.400000006f)
		{
			// self.b_aiflags = self.b_aiflags - AI_DIRECTIONAL;
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->FL_ONGROUND_);
			// bot_lost(self.target1, TRUE);
			qc::bot_lost (game::self (), Ent (QI (E (G->self)->target1.bits ())), G->TRUE_);
		}
		// if(self.b_aiflags & AI_SNIPER)
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.b_aiflags = (self.b_aiflags | AI_WAIT | AI_PRECISION) - AI_SNIPER;
		game::self ().set (&qfields::b_aiflags,
		                   (float)((int)(float)((int)E (G->self)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) |
		                           (int)G->FL_MONSTER_) -
		                       G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// if(self.b_aiflags & AI_AMBUSH)
	if ((float)((int)E (G->self)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// self.b_aiflags = (self.b_aiflags | AI_WAIT) - AI_AMBUSH;
		game::self ().set (&qfields::b_aiflags,
		                   (float)((int)E (G->self)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) -
		                       G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// };
}

// frikbot/bot_ai.qc:538
void bot_path (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_path);
	int jj, tele, t0, t1;
	// bot_check_lost(self.target1);
	qc::bot_check_lost (self, self->target1);
	// if(!self.target1)
	if (!self->target1)
	{
		// self.keys = 0;
		self.set (&qfields::keys, 0.0f);
		// return;
		return;
	}
	// if(target_onstack(self.last_way))
	t0 = QI (qc::target_onstack (self, self->last_way) != 0.0f);
	if (t0)
	{
		// return; // old waypoint still being hunted
		return;
	}
	// jj = FindRoute(self.last_way);
	jj = qc::FindRoute (self, self->last_way).ofs ();
	// if(!jj)
	if (!jj)
	{
		// if(self.target1.current_way != self.last_way)
		t1 = self->last_way.ofs ();
		if (E (self->target1)->current_way.ofs () != t1)
		{
			// if(self.target1.classname != "temp_waypoint")
			if (QI (QCPP_SNE (E (self->target1)->classname, qstr::temp_waypoint)))
			{
				// if(self.target1.classname != "player")
				if (QI (QCPP_SNE (E (self->target1)->classname, qstr::player)))
				{
					// if(self.target1.classname == "waypoint" || !BotNav_Take(self.target1, 2, 0)) // QVR: vr_bot_navmesh (b)
					t0 = QI (QCPP_SEQ (E (self->target1)->classname, qstr::waypoint));
					if (!t0)
					{
						t1 = QI (!qc::BotNav_Take (self, self->target1, 2.0f, 0.0f));
					}
					if (QF (t0) || QF (t1))
					{
						// bot_lost(self.target1, FALSE);
						qc::bot_lost (self, self->target1, G->cVR_OffHand);
					}
					// return;
				}
			}
		}
		return;
	}
	// self.b_aiflags = (jj.b_aiflags & AI_READAHEAD_TYPES) | (self.last_way.b_aiflags & AI_POINT_TYPES);
	t0 = QI ((float)((int)(float)((int)E (jj)->b_aiflags & (int)G->AI_READAHEAD_TYPES_) |
	                 (int)(float)((int)E (self->last_way)->b_aiflags & (int)G->AI_POINT_TYPES_)));
	t1 = QCPP_ADDRESS (self, fld::b_aiflags, 433169);
	QCPP_STOREP (t1, t0);
	// target_add(jj);
	qc::target_add (self, Ent (jj));
	// if(self.last_way)
	if (self->last_way)
	{
		// if(CheckLinked(self.last_way, jj) == 2) // waypoints are telelinked
		t0 = QI (qc::CheckLinked (self->last_way, Ent (jj)) == 2.0f);
		if (t0)
		{
			// tele = FindThing("trigger_teleport"); // this is probbly the teleport responsible
			tele = qc::FindThing (self, qstr::trigger_teleport).ofs ();
			// target_add(tele);
			qc::target_add (self, Ent (tele));
		}
		// traceline(self.last_way.origin, jj.origin, FALSE, self); // check for blockage
		bi::traceline (E (self->last_way)->origin, E (jj)->origin, G->cVR_OffHand, self);
		// if(trace_fraction != 1)
		if (G->trace_fraction != 1.0f)
		{
			// if(trace_ent.classname == "door" && !(self.b_aiflags & AI_DOOR_NO_OPEN)) // a door blocks the way
			t0 = QI (QCPP_SEQ (E (G->trace_ent)->classname, qstr::door));
			if (t0)
			{
				t1 = QI (!(float)((int)self->b_aiflags & (int)G->FL_FORCEGRABBABLE_));
			}
			if (QF (t0) && QF (t1))
			{
				// if(trace_ent.owner)
				if (E (G->trace_ent)->owner)
				{
					// trace_ent = trace_ent.owner;
					G->trace_ent = E (G->trace_ent)->owner;
				}
				// if((trace_ent.health > 0) && (self.enemy == world))
				t0 = QI (E (G->trace_ent)->health > 0.0f);
				if (t0)
				{
					t1 = QI (self->enemy == G->world);
				}
				if (QF (t0) && QF (t1))
				{
					// self.enemy = trace_ent;
					self.set (&qfields::enemy, G->trace_ent);
					// bot_weapon_switch(1);
					qc::bot_weapon_switch (self, 1.0f);
					// self.b_aiflags = self.b_aiflags | AI_BLIND; // nick knack paddy hack
					self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
					// else if(trace_ent.targetname != NULLSTR)
					goto s433251;
				}
				if (!QI (QCPP_SNE (E (G->trace_ent)->targetname, I (616))))
					goto s433251;
				// tele = find(world, target, trace_ent.targetname);
				tele = bi::find (G->world, fld::target, E (G->trace_ent)->targetname).ofs ();
				// if(tele.health > 0)
				if (E (tele)->health > 0.0f)
				{
					// self.enemy = tele;
					self.set (&qfields::enemy, Ent (tele));
					// bot_weapon_switch(1);
					qc::bot_weapon_switch (self, 1.0f);
					// else
					goto s433251;
				}
				// target_add(tele);
				qc::target_add (self, Ent (tele));
				// self.b_aiflags = self.b_aiflags | AI_BLIND; // give a bot a bone
				self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
				// return;
				return;
			}
			// else if(trace_ent.classname == "func_wall")
			if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_wall))
			{
				// bot_lost(self.target1, FALSE);
				qc::bot_lost (self, self->target1, G->cVR_OffHand);
				// return;
				return;
			}
			// self.b_dir = normalize(jj.origin - self.last_way.origin);
		}
	}
s433251:
	self.set (&qfields::b_dir, qbi::normalize (E (jj)->origin - E (self->last_way)->origin));
	// self.last_way = jj;
	self.set (&qfields::last_way, Ent (jj));
	// };
}

// frikbot/bot_ai.qc:649
float get_weapon_priority (float wid)
{
	const FnFrame frame (fnum::get_weapon_priority);
	// if(wid == WID_ROCKET_LAUNCHER)  { return 60; }
	if (wid == 10.0f)
	{
		return 60.0f;
	}
	// if(wid == WID_LIGHTNING)        { return 50; }
	if (wid == 11.0f)
	{
		return 50.0f;
	}
	// if(wid == WID_GRENADE_LAUNCHER) { return 45; }
	if (wid == 8.0f)
	{
		return 45.0f;
	}
	// if(wid == WID_SUPER_NAILGUN)    { return 35; }
	if (wid == 7.0f)
	{
		return 35.0f;
	}
	// if(wid == WID_NAILGUN)          { return 30; }
	if (wid == 6.0f)
	{
		return 30.0f;
	}
	// if(wid == WID_SUPER_SHOTGUN)    { return 25; }
	if (wid == 5.0f)
	{
		return 25.0f;
	}
	// return 5;
	return 5.0f;
}

// frikbot/bot_ai.qc:661
float priority_for_thing (Ent thing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::priority_for_thing);
	float thisp, isThrownWeapon, t0, t1;
	// if(cvar_hget(cvarh_vr_verbosebots))
	t0 = qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f;
	if (QI (t0))
	{
		// bprint("priority_for_thing(");
		// bprint(thing.netname);
		// bprint(")\n");
		game::bprint (qstr::priority_for_thing, E (thing)->netname, qstr::nl_2);
	}
	// thisp = 0;
	thisp = 0.0f;
	// isThrownWeapon = 0;
	isThrownWeapon = 0.0f;
	// if(VR_Run_RefusesEnt(thing))
	t0 = qc::VR_Run_RefusesEnt (thing) != 0.0f;
	if (QI (t0))
	{
		// return 0;
		return 0.0f;
	}
	// ((thing.flags & FL_ITEM) || thing.classname == "thrown_weapon") &&
	t0 = (float)((int)E (thing)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SEQ (E (thing)->classname, qstr::thrown_weapon);
	}
	t0 = t0 || t1;
	if (QI (t0))
	{
		// (thing.model != string_null) &&
		t1 = QCPP_SNE (E (thing)->model, G->string_null);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (thing.search_time < time)
		t1 = E (thing)->search_time < G->time;
	}
	if (t0 && t1)
	{
		// if(thing._last != self)
		if (E (thing)->_last != G->self)
		{
			// thisp = 20;
			thisp = 20.0f;
		}
		// if(thing.classname == "thrown_weapon" &&
		t0 = QCPP_SEQ (E (thing)->classname, qstr::thrown_weapon);
		if (QI (t0))
		{
			// !VR_WeaponUtil_EntHasWeapon(self, thing.weapon))
			t1 = !qc::VR_WeaponUtil_EntHasWeapon (G->self, E (thing)->weapon);
			// sysauditB: not one being pulled by a force grab, held stuck by a hand, stuck, spent or fading: the armed
			// grunts' rule (their weapon seek); a bot snatched a gun out of a player's force grab or his hand's hold
			t1 = t1 && E (thing)->fg_state == 0.0f && E (thing)->vr_depleted == 0.0f && E (thing)->vr_drop_fade == 0.0f &&
			     qc::VR_AxeStick_Kept (thing) == 0.0f && qc::VR_Embed_Held (thing) == 0.0f;
		}
		if (t0 && t1)
		{
			// thisp = get_weapon_priority(thing.weapon) + 1;
			thisp = qc::get_weapon_priority (E (thing)->weapon) + 1.0f;
			// isThrownWeapon = 1;
			isThrownWeapon = 1.0f;
			// else if(thing.classname == "item_artifact_super_damage")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_super_damage))
		{
			// thisp = 10*(random()) + 55;
			t0 = 10.0f * qbi::random ();
			thisp = t0 + 55.0f;
			// else if(thing.classname == "item_artifact_invulnerability")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_invulnerability))
		{
			// thisp = 10*(random()) + 55;
			t0 = 10.0f * qbi::random ();
			thisp = t0 + 55.0f;
			// else if(thing.classname == "item_artifact_invisibility")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_invisibility))
		{
			// thisp = 10*(random()) + 55;
			t0 = 10.0f * qbi::random ();
			thisp = t0 + 55.0f;
			// else if(thing.classname == "item_health")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_health))
		{
			// if(thing.spawnflags & 2)
			if ((float)((int)E (thing)->spawnflags & (int)2.0f) != 0.0f)
			{
				// thisp = 10*(random()) + 50;
				t0 = 10.0f * qbi::random ();
				thisp = t0 + 50.0f;
			}
			// if(self.health <= 50)
			if (E (G->self)->health <= 50.0f)
			{
				// thisp = 70;
				thisp = 70.0f;
			}
			// else if(thing.classname == "weapon_rocketlauncher")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_rocketlauncher))
		{
			// thisp = get_weapon_priority(WID_ROCKET_LAUNCHER);
			thisp = qc::get_weapon_priority (10.0f);
			// else if(thing.classname == "weapon_lightning")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_lightning))
		{
			// thisp = get_weapon_priority(WID_LIGHTNING);
			thisp = qc::get_weapon_priority (11.0f);
			// else if(thing.classname == "weapon_grenadelauncher")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_grenadelauncher))
		{
			// thisp = get_weapon_priority(WID_GRENADE_LAUNCHER);
			thisp = qc::get_weapon_priority (8.0f);
			// else if(thing.classname == "weapon_supernailgun")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_supernailgun))
		{
			// thisp = get_weapon_priority(WID_SUPER_NAILGUN);
			thisp = qc::get_weapon_priority (7.0f);
			// else if(thing.classname == "weapon_nailgun")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_nailgun))
		{
			// thisp = get_weapon_priority(WID_NAILGUN);
			thisp = qc::get_weapon_priority (6.0f);
			// else if(thing.classname == "weapon_supershotgun")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_supershotgun))
		{
			// thisp = get_weapon_priority(WID_SUPER_SHOTGUN);
			thisp = qc::get_weapon_priority (5.0f);
			// else if(thing.model == "progs/armor.mdl")
		}
		else if (QCPP_SEQ (E (thing)->model, qstr::progs_armor_mdl))
		{
			// if(self.armorvalue < 200)
			if (E (G->self)->armorvalue < 200.0f)
			{
				// if(self.armorvalue <= 50)
				if (E (G->self)->armorvalue <= 50.0f)
				{
					// thisp = 60;
					thisp = 60.0f;
					// else if(self.armorvalue <= 100 && thing.classname != ITEM_NAME_ARMOR1)
				}
				else
				{
					t0 = E (G->self)->armorvalue <= 100.0f;
					if (QI (t0))
					{
						t1 = QCPP_SNE (E (thing)->classname, G->ITEM_NAME_ARMOR1_);
					}
					if (t0 && t1)
					{
						// thisp = 55;
						thisp = 55.0f;
						// else if(self.armorvalue <= 150 && thing.classname == ITEM_NAME_ARMORINV)
					}
					else
					{
						t0 = E (G->self)->armorvalue <= 150.0f;
						if (QI (t0))
						{
							t1 = QCPP_SEQ (E (thing)->classname, G->ITEM_NAME_ARMORINV_);
						}
						if (t0 && t1)
						{
							// thisp = 50;
							thisp = 50.0f;
						}
						// else if(thing.model == "progs/backpack.mdl")
					}
				}
			}
		}
		else if (QCPP_SEQ (E (thing)->model, qstr::progs_backpack_mdl))
		{
			// thisp = 45;
			thisp = 45.0f;
			// else if(thing.classname == "item_artifact_envirosuit")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_envirosuit))
		{
			// thisp = 30;
			thisp = 30.0f;
		}
		// else if((thing.flags & FL_MONSTER) && thing.health > 0)
	}
	else
	{
		t0 = (float)((int)E (thing)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (thing)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// thisp = 45;
			thisp = 45.0f;
			// else if(thing.classname == "player")
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::player))
		{
			// if(thing.health > 0)
			if (E (thing)->health > 0.0f)
			{
				// if(thing == self)
				if (thing == G->self)
				{
					// return 0;
					return 0.0f;
				}
				// if(VR_ItemUtil_EntHasItem(thing, IID_INVISIBILITY)) //FIXME
				t0 = qc::VR_ItemUtil_EntHasItem (thing, G->AID_PLASMA_) != 0.0f;
				if (QI (t0))
				{
					// thisp = 2;
					thisp = 2.0f;
					// else if(coop)
				}
				else
				{
					if (G->coop != 0.0f)
					{
						// thisp = 200;
						thisp = 200.0f;
						// if(thing.target1.classname == "player")
						if (!QCPP_SEQ (E (E (thing)->target1)->classname, qstr::player))
							goto s433516;
						// if(!thing.target1.ishuman)
						if (QI (E (E (thing)->target1)->ishuman))
							goto s433516;
						// return 0;
						return 0.0f;
					}
					// else if(teamplay && thing.team == self.team)
					t0 = G->teamplay != 0.0f;
					if (QI (t0))
					{
						t1 = E (G->self)->team;
						t0 = E (thing)->team == t1;
					}
					if (G->teamplay && t0)
					{
						// thisp = 100;
						thisp = 100.0f;
						// if(thing.target1.classname == "player")
						if (!QCPP_SEQ (E (E (thing)->target1)->classname, qstr::player))
							goto s433516;
						// return 0;
						return 0.0f;
					}
					// else thisp = 30;
					thisp = 30.0f;
					// else if(thing.classname == "waypoint")
				}
			}
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::waypoint))
		{
			// if(thing.b_aiflags & AI_SNIPER)
			if ((float)((int)E (thing)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				// thisp = 45; //~ ai fix
				thisp = 45.0f;
				// else if(thing.b_aiflags & AI_AMBUSH)
			}
			else if ((float)((int)E (thing)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				// thisp = 30;
				thisp = 30.0f;
			}
			// if(!isThrownWeapon &&
		}
	}
s433516:
	t0 = !isThrownWeapon;
	if (QI (t0))
	{
		// pointcontents(thing.origin) < -3)
		t1 = bi::pointcontents (E (thing)->origin) < -3.0f;
	}
	if (t0 && t1)
	{
		// return 0;
		return 0.0f;
	}
	// if(thisp)
	if (thisp != 0.0f)
	{
		// if(thing.current_way)
		if (E (thing)->current_way)
		{
			// if(thing.current_way.items == -1)
			if (E (E (thing)->current_way)->items == -1.0f)
			{
				// return 0;
				return 0.0f;
			}
			// thisp = thisp + (13000 - thing.current_way.items) * 0.05;
			thisp = thisp + ((13000.0f - E (E (thing)->current_way)->items) * 0.0500000007f);
			// return thisp;
			return thisp;
		}
		// else if(isThrownWeapon &&
		t0 = isThrownWeapon != 0.0f;
		if (QI (t0))
		{
			// vlen(self.origin - thing.origin) < 150) // bots snatch nearby weapons
			t0 = qbi::vlen (E (G->self)->origin - E (thing)->origin) < 150.0f;
		}
		if (isThrownWeapon && t0)
		{
			// sound(self, VRGetGunChannel(cVR_MainHand), "forcegrab.wav", 0.75, ATTN_NORM);
			qc::sound (G->self, 1.0f, qstr::forcegrab_wav, 0.75f, G->TRUE_);
			// &self.weapon, &self.weaponflags);
			t0 = QF (QCPP_ADDRESS (G->self, fld::weapon, 433554));
			t1 = QF (QCPP_ADDRESS (G->self, fld::weaponflags, 433555));
			qc::wpnthrow_handtouch_impl (G->TRUE_, thing.ofs (), G->self.ofs (), QI (t0), QI (t1));
			// thisp = 0;
			thisp = 0.0f;
		}
		// return thisp;
	}
	return thisp;
}

// frikbot/bot_ai.qc:825
void bot_look_for_crap (float scope)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_look_for_crap);
	[[maybe_unused]] float dist;
	float radius, bestp, thatp, t0;
	int best, foe;
	// if(scope == 1)
	if (scope == 1.0f)
	{
		// radius = 13000;
		radius = 13000.0f;
		// else
		// radius = 500;
	}
	else
	{
		radius = 500.0f;
		// if(cvar_hget(cvarh_vr_verbosebots))
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f;
	if (QI (t0))
	{
		// bprint("bot_look_for_crap(");
		// bprint(ftos(scope));
		// bprint(") [radius: ");
		// bprint(ftos(radius));
		// bprint("]\n");
		game::bprint (qstr::bot_look_for_crap, scope, qstr::radius, radius, qstr::nl_3);
	}
	// entity best = NULLENT;
	best = G->world.ofs ();
	// entity foe = findradius(self.origin, radius);
	RadiusList inRange (E (G->self)->origin, radius);
	foe = inRange.next ();
	// float bestp = 1;
	bestp = 1.0f;
	// while(foe)
	for (;;)
	{
		frame.loop ();
		if (!foe)
			break;
		// float thatp = priority_for_thing(foe);
		thatp = qc::priority_for_thing (Ent (foe));
		// if(cvar_hget(cvarh_vr_verbosebots))
		t0 = qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f;
		if (QI (t0))
		{
			// bprint(" -> ");
			// bprint(ftos(thatp));
			// bprint("\n\n");
			game::bprint (qstr::space_dash_gt_space, thatp, qstr::nl_nl);
		}
		// if(thatp && !scope)
		if (thatp && (!scope))
		{
			// if(!sisible(foe))
			t0 = qc::sisible (game::self (), Ent (foe));
			if (!QI (t0))
			{
				// thatp = 0;
				thatp = 0.0f;
			}
			// if(thatp > bestp)
		}
		if (thatp > bestp)
		{
			// bestp = thatp;
			bestp = thatp;
			// best = foe;
			best = foe;
			// float dist = vlen(self.origin - foe.origin);
			dist = qbi::vlen (E (G->self)->origin - E (foe)->origin);
		}
		// foe = foe.chain;
		foe = inRange.next ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// if(cvar_hget(cvarh_vr_verbosebots))
		t0 = qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f;
		if (QI (t0))
		{
			// bprint("found nothing (best == world)\n");
			bi::bprint (qstr::found_nothing_best_world_nl);
		}
		// return;
		return;
	}
	// if(!target_onstack(best))
	t0 = qc::target_onstack (game::self (), Ent (best));
	if (!QI (t0))
	{
		// target_add(best);
		qc::target_add (game::self (), Ent (best));
		// if(cvar_hget(cvarh_vr_verbosebots))
		t0 = qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f;
		if (QI (t0))
		{
			// bprint("added best:");
			// bprint(best.netname);
			// bprint("\n");
			game::bprint (qstr::added_best, E (best)->netname, qstr::nl_4);
		}
		// if(scope)
		if (scope != 0.0f)
		{
			// bot_get_path(best, FALSE);
			qc::bot_get_path (Ent (best), G->cVR_OffHand);
			// self.b_aiflags = self.b_aiflags | AI_WAIT;
			game::self ().set (&qfields::b_aiflags,
			                   (float)((int)E (G->self)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		// };
	}
}

// frikbot/bot_ai.qc:922
void bot_angle_set (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_angle_set);
	float levels, h;
	int t3 = I (86474); // (read before written on a path: the VM's slot)
	int t2;
	glm::vec3 view, view_77504, v0;
	// if(self.enemy)
	if (self->enemy)
	{
		// if(self.enemy.items & 524288)
		if ((float)((int)E (self->enemy)->items & (int)524288.0f) != 0.0f)
		{
			// if(random() > 0.01)
			t2 = QI (qbi::random () > 0.00999999978f);
			if (t2)
			{
				// return;
				return;
			}
			// if(self.missile_speed == 0)
		}
		if (self->missile_speed == 0.0f)
		{
			// self.missile_speed = 10000;
			self.set (&qfields::missile_speed, 10000.0f);
		}
		// if(self.enemy.solid == SOLID_BSP)
		if (E (self->enemy)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// view = (((self.enemy.absmin + self.enemy.absmax) * 0.5) - self.origin);
			v0 = E (self->enemy)->absmin;
			v0 = (v0 + E (self->enemy)->absmax) * 0.5f;
			view = v0 - self->origin;
			// else
			// float levels = 3;
		}
		else
		{
			levels = 3.0f;
			// view = self.enemy.origin;
			view = E (self->enemy)->origin;
			// while(levels)
			for (;;)
			{
				frame.loop ();
				if (!(levels != 0.0f))
					break;
				// float h = vlen(view - self.origin) / self.missile_speed;
				h = qbi::vlen (view - self->origin) / self->missile_speed;
				// if(self.enemy.flags & FL_ONGROUND)
				if ((float)((int)E (self->enemy)->flags & (int)G->FL_ONGROUND_) != 0.0f)
				{
					// view = self.enemy.velocity * h + '0 0 -20';
					view = (E (self->enemy)->velocity * h) + glm::vec3 (0.0f, 0.0f, -20.0f);
					// else
					// view = (self.enemy.velocity - (sv_gravity * '0 0 1') * h) * h;
				}
				else
				{
					view = (E (self->enemy)->velocity - ((G->sv_gravity * glm::vec3 (0.0f, 0.0f, 1.0f)) * h)) * h;
					// view = self.enemy.origin + view;
				}
				view = E (self->enemy)->origin + view;
				// traceline(self.enemy.origin, view, FALSE, self);
				bi::traceline (E (self->enemy)->origin, view, G->cVR_OffHand, self);
				// view = trace_endpos;
				view = G->trace_endpos;
				// levels = levels - 1;
				levels = levels - 1.0f;
			}
			// }
			// view = normalize(view - self.origin);
			view = qbi::normalize (view - self->origin);
			// view = vectoangles(view);
		}
		view = bi::vectoangles (view);
		// view_x = view_x * -1;
		view.x = view.x * -1.0f;
		// self.b_angle = view;
		QSETV3 (self, fld::b_angle_x, 433739, view);
		// else if(self.target1)
	}
	else if (self->target1)
	{
		// vector view = realorigin(self.target1);
		view_77504 = qc::realorigin (self->target1);
		// if(self.target1.flags & FL_ITEM)
		if ((float)((int)E (self->target1)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// view = view + '0 0 48';
			view_77504 = view_77504 + glm::vec3 (0.0f, 0.0f, 48.0f);
		}
		// view = view - (self.origin + self.view_ofs);
		view_77504 = view_77504 - (self->origin + self->view_ofs);
		// view = vectoangles(view);
		view_77504 = bi::vectoangles (view_77504);
		// view_x = view_x * -1;
		view_77504.x = view_77504.x * -1.0f;
		// self.b_angle = view;
		QSETV3 (self, fld::b_angle_x, 433761, view_77504);
		// else
		// self.b_angle_x = 0;
	}
	else
	{
		QSETF (self, fld::b_angle_x, 433764, 0.0f);
		// if(self.b_skill == 3)
	}
	if (self->b_skill == 3.0f)
	{
		// self.keys = self.keys & 63;
		self.set (&qfields::keys, (float)((int)self->keys & (int)63.0f));
		// self.v_angle = self.b_angle;
		QSETV3 (self, fld::v_angle_x, 433774, self->b_angle);
		// while (self.v_angle_x < -180)
		for (;;)
		{
			frame.loop ();
			if (!(self->v_angle.x < -180.0f))
				break;
			// self.v_angle_x = self.v_angle_x + 360;
			QSETF (self, fld::v_angle_x, 433781, self->v_angle.x + 360.0f);
		}
		// while (self.v_angle_x > 180)
		for (;;)
		{
			frame.loop ();
			if (!(self->v_angle.x > 180.0f))
			{
				return;
			}
			// self.v_angle_x = self.v_angle_x - 360;
			QSETF (self, fld::v_angle_x, 433789, self->v_angle.x - 360.0f);
		}
	}
	// else if((self.enemy == world || self.enemy.movetype == MOVETYPE_PUSH) && self.target1.classname != "player")
	t2 = QI (self->enemy == G->world);
	if (!t2)
	{
		t3 = QI (E (self->enemy)->movetype == G->AID_PLASMA_);
	}
	t2 = QI (QF (t2) || QF (t3));
	if (t2)
	{
		t3 = QI (QCPP_SNE (E (self->target1)->classname, qstr::player));
	}
	if (QF (t2) && QF (t3))
	{
		// self.keys = self.keys & 63;
		self.set (&qfields::keys, (float)((int)self->keys & (int)63.0f));
		// self.v_angle = self.b_angle;
		QSETV3 (self, fld::v_angle_x, 433811, self->b_angle);
		// while (self.v_angle_x < -180)
		for (;;)
		{
			frame.loop ();
			if (!(self->v_angle.x < -180.0f))
				break;
			// self.v_angle_x = self.v_angle_x + 360;
			QSETF (self, fld::v_angle_x, 433818, self->v_angle.x + 360.0f);
		}
		// while (self.v_angle_x > 180)
		for (;;)
		{
			frame.loop ();
			if (!(self->v_angle.x > 180.0f))
			{
				return;
			}
			// self.v_angle_x = self.v_angle_x - 360;
			QSETF (self, fld::v_angle_x, 433826, self->v_angle.x - 360.0f);
		}
	}
	// else if(self.b_skill < 2) // skill 2 handled in bot_phys
	if (self->b_skill < 2.0f)
	{
		// if(self.b_angle_x > 180)
		if (self->b_angle.x > 180.0f)
		{
			// self.b_angle_x = self.b_angle_x - 360;
			QSETF (self, fld::b_angle_x, 433838, self->b_angle.x - 360.0f);
		}
		// self.keys = self.keys & 63;
		self.set (&qfields::keys, (float)((int)self->keys & (int)63.0f));
		// if(angcomp(self.b_angle_y, self.v_angle_y) > 10)
		t2 = QI (qc::angcomp (self->b_angle.y, self->v_angle.y) > 10.0f);
		if (t2)
		{
			// self.keys = self.keys | KEY_LOOKLEFT;
			self.set (&qfields::keys, (float)((int)self->keys | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
			// else if(angcomp(self.b_angle_y, self.v_angle_y) < -10)
		}
		else
		{
			t2 = QI (qc::angcomp (self->b_angle.y, self->v_angle.y) < -10.0f);
			if (t2)
			{
				// self.keys = self.keys | KEY_LOOKRIGHT;
				self.set (&qfields::keys, (float)((int)self->keys | (int)G->FL_ONGROUND_));
			}
			// if(angcomp(self.b_angle_x, self.v_angle_x) < -10)
		}
		t2 = QI (qc::angcomp (self->b_angle.x, self->v_angle.x) < -10.0f);
		if (t2)
		{
			// self.keys = self.keys | KEY_LOOKUP;
			self.set (&qfields::keys, (float)((int)self->keys | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// };
			return;
		}
		// else if(angcomp(self.b_angle_x, self.v_angle_x) > 10)
		t2 = QI (qc::angcomp (self->b_angle.x, self->v_angle.x) > 10.0f);
		if (t2)
		{
			// self.keys = self.keys | KEY_LOOKDOWN;
			self.set (&qfields::keys, (float)((int)self->keys | (int)G->VR_HANDGUARD_MAIN_));
		}
		// };
	}
}

// frikbot/bot_ai.qc:1038
void BotAI ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotAI);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if(self.health < 1)
	if (E (G->self)->health < 1.0f)
	{
		// self.button0 = floor(random() * 2);
		F (OFS_RETURN) = qbi::floor (qbi::random () * 2.0f);
		game::self ().set (&qfields::button0, F (OFS_RETURN));
		// self.button2 = 0;
		game::self ().set (&qfields::button2, 0.0f);
		// self.keys = 0;
		game::self ().set (&qfields::keys, 0.0f);
		// self.b_aiflags = 0;
		game::self ().set (&qfields::b_aiflags, 0.0f);
		// ClearMyRoute();
		qc::ClearMyRoute (game::self ());
		// self.target1 = self.target2 = self.target3 = self.target4 = self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		game::self ().set (&qfields::target4, G->world);
		game::self ().set (&qfields::target3, G->world);
		game::self ().set (&qfields::target2, G->world);
		game::self ().set (&qfields::target1, G->world);
		// self.last_way = world;
		game::self ().set (&qfields::last_way, G->world);
		// self.vr_botnav = self.vr_botnav_foe = world; // QVR (vr_bot_navmesh)
		game::self ().set (&qfields::vr_botnav_foe, G->world);
		game::self ().set (&qfields::vr_botnav, G->world);
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_bot_freeze))
	t0 = qbi::cvar_hget (G->cvarh_vr_bot_freeze) != 0.0f;
	if (QI (t0))
	{
		// self.button0 = self.button2 = 0;
		game::self ().set (&qfields::button2, 0.0f);
		game::self ().set (&qfields::button0, 0.0f);
		// self.keys = 0;
		game::self ().set (&qfields::keys, 0.0f);
		// return;
		return;
	}
	// if(self.b_skill < 2)
	if (E (G->self)->b_skill < 2.0f)
	{
		// if(self.ai_time > time)
		if (E (G->self)->ai_time > G->time)
		{
			// BotShaft(); // QVR: each frame, not only each AI frame: its keys stay on between (vr_shaft, bot_nav.qc)
			qc::BotShaft (game::self ());
			// return;
			return;
		}
		// self.ai_time = time + 0.05;
		game::self ().set (&qfields::ai_time, G->time + 0.0500000007f);
		// if(bot_count > 0)
		if (G->bot_count > 0.0f)
		{
			// if((time - stagger_think) < (0.1 / bot_count))
			t1 = QI (0.100000001f / G->bot_count);
			if ((G->time - G->stagger_think) < QF (t1))
			{
				// self.ai_time = self.ai_time + 0.1 / (2 * bot_count);
				t0 = E (G->self)->ai_time + (0.100000001f / (2.0f * G->bot_count));
				t1 = QCPP_ADDRESS (G->self, fld::ai_time, 433947);
				QCPP_STOREP (t1, QI (t0));
			}
			// else
			// return;
		}
		else
		{
			return;
			// if(self.view_ofs == '0 0 0')
		}
	}
	if (qveq (E (G->self)->view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// bot_start_topic(7);
		qc::bot_start_topic (game::self (), 7.0f);
	}
	// stagger_think = time;
	G->stagger_think = G->time;
	// self.button2 = 0;
	game::self ().set (&qfields::button2, 0.0f);
	// self.button0 = 0;
	game::self ().set (&qfields::button0, 0.0f);
	// self.button3 = 0; // QVR: its off hand's trigger (bot_shoot: a gun its off hand took)
	game::self ().set (&qfields::button3, 0.0f);
	// bot_clips_to_ammo(); // QVR: a loaded gun it took fires its rounds (a bot never reloads)
	qc::bot_clips_to_ammo (game::self ());
	// if(!W_CheckNoAmmo(cVR_MainHand) && random() > 0.3)
	t0 = !qc::W_CheckNoAmmo (game::self (), G->TRUE_);
	if (QI (t0))
	{
		t1 = QI (qbi::random () > 0.300000012f);
	}
	if (t0 && QF (t1))
	{
		// bot_weapon_switch(1);
		qc::bot_weapon_switch (game::self (), 1.0f);
	}
	// BotNav_Note(); // QVR: the player in sight noted (vr_bot_navmesh, bot_nav.qc)
	qc::BotNav_Note (game::self ());
	// if(route_table == self)
	if (G->route_table == G->self)
	{
		// if(busy_waypoints <= 0)
		if (G->busy_waypoints <= 0.0f)
		{
			// if(waypoint_mode < WM_EDITOR)
			if (G->waypoint_mode < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// bot_look_for_crap(TRUE);
				qc::bot_look_for_crap (G->TRUE_);
			}
			// self.b_aiflags = 0;
		}
		game::self ().set (&qfields::b_aiflags, 0.0f);
		// self.keys = 0;
		game::self ().set (&qfields::keys, 0.0f);
		// else if(BotNav_Step())
	}
	else
	{
		t0 = qc::BotNav_Step (game::self ()) != 0.0f;
		if (QI (t0))
		{
			// else if(self.target1)
		}
		else if (E (G->self)->target1)
		{
			// frik_movetogoal();
			qc::frik_movetogoal (game::self ());
			// bot_path();
			qc::bot_path (game::self ());
			// else
			// if(waypoint_mode < WM_EDITOR)
		}
		else if (G->waypoint_mode < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.route_failed)
			if (E (G->self)->route_failed != 0.0f)
			{
				// if(waypoint_mode == WM_DYNAMIC)
				if (G->waypoint_mode == G->TRUE_)
				{
					// frik_bot_roam();
					qc::frik_bot_roam (game::self ());
					// else
					// self.keys = 0;
				}
				else
				{
					game::self ().set (&qfields::keys, 0.0f);
					// self.route_failed = 0;
				}
				game::self ().set (&qfields::route_failed, 0.0f);
				// else if(!begin_route())
			}
			else
			{
				t0 = qc::begin_route (game::self ());
				if (!QI (t0))
				{
					// if(!BotNav_Look()) // QVR: no waypoint near: a goal the navmesh reaches (vr_bot_navmesh)
					t0 = qc::BotNav_Look ();
					if (!QI (t0))
					{
						// bot_look_for_crap(FALSE);
						qc::bot_look_for_crap (G->cVR_OffHand);
					}
					// self.keys = 0;
					game::self ().set (&qfields::keys, 0.0f);
				}
				// else
				// self.b_aiflags = AI_WAIT;
			}
		}
		else
		{
			game::self ().set (&qfields::b_aiflags, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.keys = 0;
			game::self ().set (&qfields::keys, 0.0f);
			// bot_angle_set();
		}
	}
	qc::bot_angle_set (game::self ());
	// if(self.weapon == WID_FIST)
	if (E (G->self)->weapon == 0.0f)
	{
		// bot_weapon_switch(-1);
		qc::bot_weapon_switch (game::self (), -1.0f);
	}
	// if(self.enemy)
	if (E (G->self)->enemy)
	{
		// bot_fight_style();
		qc::bot_fight_style ();
		// else if(random() < 0.2)
	}
	else
	{
		t0 = qbi::random () < 0.200000003f;
		if (QI (t0))
		{
			// if(random() < 0.2)
			t0 = qbi::random () < 0.200000003f;
			if (QI (t0))
			{
				// bot_weapon_switch(-1);
				qc::bot_weapon_switch (game::self (), -1.0f);
			}
			// bot_dodge_stuff();
		}
	}
	qc::bot_dodge_stuff (game::self ());
	// bot_offhand_ai(); // QVR: its off hand punches, takes what lies near, a player's weapon (bot_fight.qc, MP B11 part 4)
	qc::bot_offhand_ai ();
	// if(self.waterlevel > 2)
	if (E (G->self)->waterlevel > 2.0f)
	{
		// if(time > (self.air_finished - 2))
		if (G->time > (E (G->self)->air_finished - 2.0f))
		{
			// traceline (self.origin, self.origin + '0 0 6800', TRUE, self);
			bi::traceline (E (G->self)->origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 6800.0f), G->TRUE_, G->self);
			// if(trace_inopen)
			if (G->trace_inopen != 0.0f)
			{
				// self.keys = KEY_MOVEUP;
				game::self ().set (&qfields::keys, G->TRUE_);
				// self.button2 = TRUE; // swim!
				game::self ().set (&qfields::button2, G->TRUE_);
				// return; // skip ai flags for now - this is life or death
				return;
			}
			// if(self.b_aiflags)
		}
	}
	if (E (G->self)->b_aiflags != 0.0f)
	{
		// bot_handle_ai();
		qc::bot_handle_ai ();
		// else
		// bot_chat(); // don't want chat to screw him up if he's rjing or something
	}
	else
	{
		qc::bot_chat (game::self ());
		// BotShaft(); // QVR: out of a raised lift's shaft, or waiting at its edge (vr_shaft, bot_nav.qc)
	}
	qc::BotShaft (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void target_onstack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::target_onstack (game::self (), Ent (I (OFS_PARM0)));
}
void target_add ()
{
	float* const qg = qcvm->globals;
	qc::target_add (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void target_drop ()
{
	float* const qg = qcvm->globals;
	qc::target_drop (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void bot_lost ()
{
	float* const qg = qcvm->globals;
	qc::bot_lost (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void bot_check_lost ()
{
	float* const qg = qcvm->globals;
	qc::bot_check_lost (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void bot_handle_ai ()
{
	float* const qg = qcvm->globals;
	qc::bot_handle_ai ();
	QCPP_DONEG ();
}
void bot_path ()
{
	float* const qg = qcvm->globals;
	qc::bot_path (game::self ());
	QCPP_DONEG ();
}
void get_weapon_priority ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::get_weapon_priority (F (OFS_PARM0));
}
void priority_for_thing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::priority_for_thing (Ent (I (OFS_PARM0)));
}
void bot_look_for_crap ()
{
	float* const qg = qcvm->globals;
	qc::bot_look_for_crap (F (OFS_PARM0));
	QCPP_DONEG ();
}
void bot_angle_set ()
{
	float* const qg = qcvm->globals;
	qc::bot_angle_set (game::self ());
	QCPP_DONEG ();
}
void BotAI ()
{
	float* const qg = qcvm->globals;
	qc::BotAI ();
	QCPP_DONEG ();
}
} // namespace qct
