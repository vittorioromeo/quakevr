// bot_ai.cpp -- the game code of QuakeC's frikbot/bot_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_run.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/frikbot/bot_ai.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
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
	if (scot == G->world)
	{
		return 0.0f;
	}
	if (self->target1 == scot)
	{
		return 1.0f;
	}
	if (self->target2 == scot)
	{
		return 2.0f;
	}
	if (self->target3 == scot)
	{
		return 3.0f;
	}
	if (self->target4 == scot)
	{
		return 4.0f;
	}
	return 0.0f;
}

// frikbot/bot_ai.qc:97
void target_add (Ent self, Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_add);
	if (ent == G->world)
	{
		return;
	}
	if (qc::target_onstack (self, ent) != 0.0f)
	{
		return;
	}
	self.set (&qfields::target4, self->target3);
	self.set (&qfields::target3, self->target2);
	self.set (&qfields::target2, self->target1);
	self.set (&qfields::target1, ent);
	self.set (&qfields::search_time, G->time + 5.0f);
}

// frikbot/bot_ai.qc:131
void target_drop (Ent self, Ent ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_drop);
	float tg = qc::target_onstack (self, ent);
	switch (qcpp_case (tg))
	{
		case 1:
			self.set (&qfields::target1, self->target2);
			self.set (&qfields::target2, self->target3);
			self.set (&qfields::target3, self->target4);
			self.set (&qfields::target4, G->world);
			break;
		case 2:
			self.set (&qfields::target1, self->target3);
			self.set (&qfields::target2, self->target4);
			self.set (&qfields::target4, G->world);
			self.set (&qfields::target3, G->world);
			break;
		case 3:
			self.set (&qfields::target1, self->target4);
			self.set (&qfields::target4, G->world);
			self.set (&qfields::target3, G->world);
			self.set (&qfields::target2, G->world);
			break;
		case 4:
			self.set (&qfields::target4, G->world);
			self.set (&qfields::target3, G->world);
			self.set (&qfields::target2, G->world);
			self.set (&qfields::target1, G->world);
			break;
		default:
			game::bprint (qstr::invalid_target_tg, tg, qstr::nl);
			break;
	}
	self.set (&qfields::search_time, G->time + 5.0f);
}

// frikbot/bot_ai.qc:179
void bot_lost (Ent self, Ent targ, float success)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_lost);
	if (!targ)
	{
		return;
	}
	qc::target_drop (self, targ);
	if (QCPP_SEQ (E (targ)->classname, qstr::waypoint))
	{
		int t0 = QI (E (targ)->b_sound);
		float t1 = E (targ)->b_sound;
		t1 = (float)((int)t1 & (int)qc::ClientBitFlag (self->b_clientno));
		targ.set (&qfields::b_sound, QF (t0) - t1);
	}
	if (!QI (success))
	{
		self.set (&qfields::target4, G->world);
		self.set (&qfields::target3, G->world);
		self.set (&qfields::target2, G->world);
		self.set (&qfields::target1, G->world);
		self.set (&qfields::last_way, qc::FindWayPoint (self, self->current_way));
		qc::ClearMyRoute (self);
		self.set (&qfields::b_aiflags, 0.0f);
	}
	else
	{
		if (QCPP_SEQ (E (targ)->classname, qstr::item_artifact_invisibility))
		{
			if ((float)((int)self->items & (int)524288.0f) != 0.0f)
			{
				qc::bot_start_topic (self, 3.0f);
			}
		}
		if ((float)((int)E (targ)->flags & (int)qk::FL_ITEM) != 0.0f)
		{
			if (QCPP_SEQ (E (targ)->model, G->string_null))
			{
				targ.set (&qfields::_last, G->world);
			}
			else
			{
				targ.set (&qfields::_last, self);
			}
		}
	}
	if (QI (QCPP_SNE (E (targ)->classname, qstr::player)))
	{
		targ.set (&qfields::search_time, G->time + 5.0f);
	}
}

// frikbot/bot_ai.qc:230
void bot_check_lost (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_check_lost);
	if (targ == G->world)
	{
		return;
	}
	QSETV (OFS_RETURN, qc::realorigin (targ));
	glm::vec3 dist = QV (OFS_RETURN) - self->origin;
	dist.z = 0.0f;
	if ((float)((int)E (targ)->flags & (int)qk::FL_ITEM) != 0.0f)
	{
		if (qbi::vlen (E (targ)->origin - self->origin) < 32.0f)
		{
			qc::bot_lost (self, targ, 1.0f);
		}
		else if (QCPP_SEQ (E (targ)->model, G->string_null))
		{
			qc::bot_lost (self, targ, 1.0f);
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::waypoint))
	{
		// if(!(self.b_aiflags & (AI_SNIPER | AI_AMBUSH)))
		if (!QI ((float)((int)self->b_aiflags & (int)24576.0f)))
		{
			if ((float)((int)self->b_aiflags & (int)qk::AI_RIDE_TRAIN) != 0.0f)
			{
				if (qbi::vlen (E (targ)->origin - self->origin) < 48.0f)
				{
					qc::bot_lost (self, targ, 1.0f);
				}
			}
			else if ((float)((int)self->b_aiflags & (int)qk::AI_PRECISION) != 0.0f)
			{
				if (qbi::vlen (E (targ)->origin - self->origin) < 24.0f)
				{
					qc::bot_lost (self, targ, 1.0f);
				}
			}
			else
			{
				if (qbi::vlen (E (targ)->origin - self->origin) < 32.0f)
				{
					qc::bot_lost (self, targ, 1.0f);
				}
			}
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::temp_waypoint))
	{
		if (qbi::vlen (E (targ)->origin - self->origin) < 32.0f)
		{
			qc::bot_lost (self, targ, 1.0f);
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::player))
	{
		if (E (targ)->health <= 0.0f)
		{
			qc::bot_lost (self, targ, 1.0f);
		}
		else
		{
			float t1 = G->coop != 0.0f;
			if (!QI (t1))
			{
				t1 = (G->teamplay != 0.0f) && (E (targ)->team == self->team);
				t1 = G->teamplay && t1;
			}
			if (G->coop || t1)
			{
				if (QCPP_SEQ (E (E (targ)->target1)->classname, qstr::player))
				{
					if (!QI (E (E (targ)->target1)->ishuman))
					{
						qc::bot_lost (self, targ, 1.0f);
					}
				}
				else if (E (targ)->teleport_time > G->time)
				{
					self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
				}
				else
				{
					if (qbi::vlen (E (targ)->origin - self->origin) < 128.0f)
					{
						if (qbi::vlen (E (targ)->origin - self->origin) < 48.0f)
						{
							qc::frik_walkmove (self, self->origin - E (targ)->origin);
						}
						else
						{
							self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
							qc::bot_start_topic (self, 4.0f);
							// never time out
						}
						self.set (&qfields::search_time, G->time + 5.0f);
					}
					else
					{
						if (!QI (qc::fisible (self, targ)))
						{
							qc::bot_lost (self, targ, 0.0f);
						}
					}
				}
			}
			else if (G->waypoint_mode > qk::WM_LOADED)
			{
				if (qbi::vlen (E (targ)->origin - self->origin) < 128.0f)
				{
					qc::bot_lost (self, targ, 1.0f);
				}
			}
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::func_button))
	{
		if (E (targ)->frame != 0.0f)
		{
			qc::bot_lost (self, targ, 1.0f);
			if (self->enemy == targ)
			{
				self.set (&qfields::enemy, G->world);
			}
		}
	}
	else
	{
		if ((E (targ)->movetype == qk::MOVETYPE_NONE) && (E (targ)->solid == qk::SOLID_TRIGGER))
		{
			if (E (targ)->nextthink >= G->time)
			{
				qc::bot_lost (self, targ, 1.0f);
			}
		}
	}
	if ((E (targ)->origin.z - self->origin.z) > 64.0f)
	{
		dist = E (targ)->origin - self->origin;
		dist.z = 0.0f;
		if (qbi::vlen (dist) < 32.0f)
		{
			if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
			{
				if (!QI (qc::frik_recognize_plat (self, 0.0f)))
				{
					qc::bot_lost (self, targ, 0.0f);
				}
			}
		}
	}
	else if (QCPP_SEQ (E (targ)->classname, qstr::train))
	{
		if (qc::frik_recognize_plat (self, 0.0f) != 0.0f)
		{
			qc::bot_lost (self, targ, 1.0f);
		}
	}
	if (G->time > self->search_time)
	{
		qc::bot_lost (self, targ, 0.0f);
	}
}

// frikbot/bot_ai.qc:365
void bot_handle_ai ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_handle_ai);
	int newt;
	glm::vec3 v;
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_WAIT) != 0.0f)
	{
		game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
	}
	// was on a door when spawned
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_DOORFLAG) != 0.0f)
	{
		G->b_temp3 = G->self;
		G->self = E (G->self)->last_way;
		// if there is nothing there now
		if (!QI (qc::frik_recognize_plat (game::self (), 0.0f)))
		{
			// this is likely the door responsible (crossfingers)
			newt = qc::FindThing (game::self (), qstr::door).ofs ();
			G->self = G->b_temp3;
			if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_DOOR_NO_OPEN) != 0.0f)
			{
				if (E (newt)->nextthink != 0.0f)
				{
					// wait until it closes
					game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
				}
				else
				{
					qc::bot_lost (game::self (), Ent (QI (E (G->self)->last_way.bits ())), 0.0f);
				}
			}
			else
			{
				if (QI (QCPP_SNE (E (newt)->targetname, I (616))))
				{
					newt = bi::find (G->world, fld::target, E (newt)->targetname).ofs ();
					if (E (newt)->health > 0.0f)
					{
						game::self ().set (&qfields::enemy, Ent (newt));
						qc::bot_weapon_switch (game::self (), 1.0f);
					}
					else
					{
						qc::target_add (game::self (), Ent (newt));
					}
				}
				game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_DOORFLAG);
			}
		}
		else
		{
			G->self = G->b_temp3;
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_JUMP) != 0.0f)
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			qc::bot_jump (game::self ());
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_JUMP);
		}
	}
	else if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_SUPER_JUMP) != 0.0f)
	{
		if (E (G->self)->weapon != WID_ROCKET_LAUNCHER)
		{
			game::self ().set (&qfields::impulse, 7.0f);
		}
		else if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_SUPER_JUMP);
			if (qc::bot_can_rj (G->self) != 0.0f)
			{
				qc::bot_jump (game::self ());
				QSETF (G->self, fld::b_angle_x, 432977, 80.0f);
				QSETF (G->self, fld::v_angle_x, 432979, 80.0f);
				game::self ().set (&qfields::button0, 1.0f);
			}
			else
			{
				qc::bot_lost (game::self (), Ent (QI (E (G->self)->target1.bits ())), 0.0f);
			}
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_SURFACE) != 0.0f)
	{
		if (E (G->self)->waterlevel > 2.0f)
		{
			game::self ().set (&qfields::keys, qk::KEY_MOVEUP);
			// swim!
			game::self ().set (&qfields::button2, 1.0f);
		}
		else
		{
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_SURFACE);
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_RIDE_TRAIN) != 0.0f)
	{
		G->b_temp3 = G->self;
		G->self = E (G->self)->last_way;
		// if there is nothing there now
		if (!QI (qc::frik_recognize_plat (game::self (), 0.0f)))
		{
			G->self = G->b_temp3;
			game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
		}
		else
		{
			G->self = G->b_temp3;
			if (qc::frik_recognize_plat (game::self (), 0.0f) != 0.0f)
			{
				QSETV (OFS_RETURN, qc::realorigin (G->trace_ent));
				v = (QV (OFS_RETURN) + E (G->trace_ent)->origin) - E (G->self)->origin;
				v.z = 0.0f;
				if (qbi::vlen (v) < 24.0f)
				{
					game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
				}
				else
				{
					game::self ().set (&qfields::b_aiflags, (float)((int)E (G->self)->b_aiflags | (int)qk::AI_PRECISION));
					float t90 = qc::frik_KeysForDir (game::self (), v);
					game::self ().set (&qfields::keys, t90);
				}
			}
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_PLAT_BOTTOM) != 0.0f)
	{
		newt = qc::FindThing (game::self (), qstr::plat).ofs ();
		if (E (newt)->state != 1.0f)
		{
			glm::vec3 v0 = E (G->self)->origin;
			v = v0 - qc::realorigin (Ent (newt));
			v.z = 0.0f;
			if (qbi::vlen (v) > 96.0f)
			{
				game::self ().set (&qfields::keys, (float)((int)E (G->self)->keys & (int)960.0f));
			}
			else
			{
				qc::frik_walkmove (game::self (), v);
			}
		}
		else
		{
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_PLAT_BOTTOM);
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_DIRECTIONAL) != 0.0f)
	{
		if (qdot (qbi::normalize (E (E (G->self)->last_way)->origin - E (G->self)->origin), E (G->self)->b_dir) > 0.400000006f)
		{
			game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_DIRECTIONAL);
			qc::bot_lost (game::self (), Ent (QI (E (G->self)->target1.bits ())), 1.0f);
		}
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_SNIPER) != 0.0f)
	{
		game::self ().set (&qfields::b_aiflags,
		                   (float)((int)(float)((int)E (G->self)->b_aiflags | (int)qk::AI_WAIT) | (int)qk::AI_PRECISION) -
		                       qk::AI_SNIPER);
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_AMBUSH) != 0.0f)
	{
		game::self ().set (&qfields::b_aiflags, (float)((int)E (G->self)->b_aiflags | (int)qk::AI_WAIT) - qk::AI_AMBUSH);
	}
}

// frikbot/bot_ai.qc:538
void bot_path (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_path);
	int jj, tele, t0, t1;
	qc::bot_check_lost (self, self->target1);
	if (!self->target1)
	{
		self.set (&qfields::keys, 0.0f);
		return;
	}
	t0 = QI (qc::target_onstack (self, self->last_way) != 0.0f);
	if (t0)
	{
		// old waypoint still being hunted
		return;
	}
	jj = qc::FindRoute (self, self->last_way).ofs ();
	if (!jj)
	{
		t1 = self->last_way.ofs ();
		if (E (self->target1)->current_way.ofs () != t1)
		{
			if (QI (QCPP_SNE (E (self->target1)->classname, qstr::temp_waypoint)))
			{
				if (QI (QCPP_SNE (E (self->target1)->classname, qstr::player)))
				{
					// QVR: vr_bot_navmesh (b)
					t0 = QI (QCPP_SEQ (E (self->target1)->classname, qstr::waypoint));
					if (!t0)
					{
						t1 = QI (!qc::BotNav_Take (self, self->target1, 2.0f, 0.0f));
					}
					if (QF (t0) || QF (t1))
					{
						qc::bot_lost (self, self->target1, 0.0f);
					}
				}
			}
		}
		return;
	}
	t0 = QI ((float)((int)(float)((int)E (jj)->b_aiflags & (int)qk::AI_READAHEAD_TYPES) |
	                 (int)(float)((int)E (self->last_way)->b_aiflags & (int)qk::AI_POINT_TYPES)));
	t1 = QCPP_ADDRESS (self, fld::b_aiflags, 433169);
	QCPP_STOREP (t1, t0);
	qc::target_add (self, Ent (jj));
	if (self->last_way)
	{
		// waypoints are telelinked
		t0 = QI (qc::CheckLinked (self->last_way, Ent (jj)) == 2.0f);
		if (t0)
		{
			// this is probbly the teleport responsible
			tele = qc::FindThing (self, qstr::trigger_teleport).ofs ();
			qc::target_add (self, Ent (tele));
		}
		// check for blockage
		bi::traceline (E (self->last_way)->origin, E (jj)->origin, 0.0f, self);
		if (G->trace_fraction != 1.0f)
		{
			// a door blocks the way
			t0 = QI (QCPP_SEQ (E (G->trace_ent)->classname, qstr::door));
			if (t0)
			{
				t1 = QI (!(float)((int)self->b_aiflags & (int)qk::AI_DOOR_NO_OPEN));
			}
			if (QF (t0) && QF (t1))
			{
				if (E (G->trace_ent)->owner)
				{
					G->trace_ent = E (G->trace_ent)->owner;
				}
				t0 = QI (E (G->trace_ent)->health > 0.0f);
				if (t0)
				{
					t1 = QI (self->enemy == G->world);
				}
				if (QF (t0) && QF (t1))
				{
					self.set (&qfields::enemy, G->trace_ent);
					qc::bot_weapon_switch (self, 1.0f);
					// nick knack paddy hack
					self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)qk::AI_BLIND));
					goto s433251;
				}
				if (!QI (QCPP_SNE (E (G->trace_ent)->targetname, I (616))))
					goto s433251;
				tele = bi::find (G->world, fld::target, E (G->trace_ent)->targetname).ofs ();
				if (E (tele)->health > 0.0f)
				{
					self.set (&qfields::enemy, Ent (tele));
					qc::bot_weapon_switch (self, 1.0f);
					goto s433251;
				}
				qc::target_add (self, Ent (tele));
				// give a bot a bone
				self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags | (int)qk::AI_BLIND));
				return;
			}
			if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_wall))
			{
				qc::bot_lost (self, self->target1, 0.0f);
				return;
			}
		}
	}
s433251:
	self.set (&qfields::b_dir, qbi::normalize (E (jj)->origin - E (self->last_way)->origin));
	self.set (&qfields::last_way, Ent (jj));
}

// frikbot/bot_ai.qc:649
float get_weapon_priority (float wid)
{
	const FnFrame frame (fnum::get_weapon_priority);
	if (wid == WID_ROCKET_LAUNCHER)
	{
		return 60.0f;
	}
	if (wid == WID_LIGHTNING)
	{
		return 50.0f;
	}
	if (wid == WID_GRENADE_LAUNCHER)
	{
		return 45.0f;
	}
	if (wid == WID_SUPER_NAILGUN)
	{
		return 35.0f;
	}
	if (wid == WID_NAILGUN)
	{
		return 30.0f;
	}
	if (wid == WID_SUPER_SHOTGUN)
	{
		return 25.0f;
	}
	return 5.0f;
}

// frikbot/bot_ai.qc:661
float priority_for_thing (Ent thing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::priority_for_thing);
	float thisp, isThrownWeapon, t0, t1;
	t0 = qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f;
	if (QI (t0))
	{
		game::bprint (qstr::priority_for_thing, E (thing)->netname, qstr::nl_2);
	}
	thisp = 0.0f;
	isThrownWeapon = 0.0f;
	t0 = qc::VR_Run_RefusesEnt (thing) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	t0 = (float)((int)E (thing)->flags & (int)qk::FL_ITEM);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SEQ (E (thing)->classname, qstr::thrown_weapon);
	}
	t0 = t0 || t1;
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (thing)->model, G->string_null);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (thing)->search_time < G->time;
	}
	if (t0 && t1)
	{
		if (E (thing)->_last != G->self)
		{
			thisp = 20.0f;
		}
		t0 = QCPP_SEQ (E (thing)->classname, qstr::thrown_weapon);
		if (QI (t0))
		{
			t1 = !qc::VR_WeaponUtil_EntHasWeapon (G->self, E (thing)->weapon);
			// sysauditB: not one being pulled by a force grab, held stuck by a hand, stuck, spent or fading: the armed
			// grunts' rule (their weapon seek); a bot snatched a gun out of a player's force grab or his hand's hold
			t1 = t1 && E (thing)->fg_state == 0.0f && E (thing)->vr_depleted == 0.0f && E (thing)->vr_drop_fade == 0.0f &&
			     qc::VR_AxeStick_Kept (thing) == 0.0f && qc::VR_Embed_Held (thing) == 0.0f;
		}
		if (t0 && t1)
		{
			thisp = qc::get_weapon_priority (E (thing)->weapon) + 1.0f;
			isThrownWeapon = 1.0f;
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_super_damage))
		{
			t0 = 10.0f * qbi::random ();
			thisp = t0 + 55.0f;
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_invulnerability))
		{
			t0 = 10.0f * qbi::random ();
			thisp = t0 + 55.0f;
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_invisibility))
		{
			t0 = 10.0f * qbi::random ();
			thisp = t0 + 55.0f;
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_health))
		{
			if ((float)((int)E (thing)->spawnflags & (int)2.0f) != 0.0f)
			{
				t0 = 10.0f * qbi::random ();
				thisp = t0 + 50.0f;
			}
			if (E (G->self)->health <= 50.0f)
			{
				thisp = 70.0f;
			}
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_rocketlauncher))
		{
			thisp = qc::get_weapon_priority (WID_ROCKET_LAUNCHER);
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_lightning))
		{
			thisp = qc::get_weapon_priority (WID_LIGHTNING);
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_grenadelauncher))
		{
			thisp = qc::get_weapon_priority (WID_GRENADE_LAUNCHER);
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_supernailgun))
		{
			thisp = qc::get_weapon_priority (WID_SUPER_NAILGUN);
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_nailgun))
		{
			thisp = qc::get_weapon_priority (WID_NAILGUN);
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::weapon_supershotgun))
		{
			thisp = qc::get_weapon_priority (WID_SUPER_SHOTGUN);
		}
		else if (QCPP_SEQ (E (thing)->model, qstr::progs_armor_mdl))
		{
			if (E (G->self)->armorvalue < 200.0f)
			{
				if (E (G->self)->armorvalue <= 50.0f)
				{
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
							thisp = 50.0f;
						}
					}
				}
			}
		}
		else if (QCPP_SEQ (E (thing)->model, qstr::progs_backpack_mdl))
		{
			thisp = 45.0f;
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::item_artifact_envirosuit))
		{
			thisp = 30.0f;
		}
	}
	else
	{
		t0 = (float)((int)E (thing)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (thing)->health > 0.0f;
		}
		if (t0 && t1)
		{
			thisp = 45.0f;
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::player))
		{
			if (E (thing)->health > 0.0f)
			{
				if (thing == G->self)
				{
					return 0.0f;
				}
				// FIXME
				t0 = qc::VR_ItemUtil_EntHasItem (thing, qk::IID_INVISIBILITY) != 0.0f;
				if (QI (t0))
				{
					thisp = 2.0f;
				}
				else
				{
					if (G->coop != 0.0f)
					{
						thisp = 200.0f;
						if (!QCPP_SEQ (E (E (thing)->target1)->classname, qstr::player))
							goto s433516;
						if (QI (E (E (thing)->target1)->ishuman))
							goto s433516;
						return 0.0f;
					}
					t0 = G->teamplay != 0.0f;
					if (QI (t0))
					{
						t1 = E (G->self)->team;
						t0 = E (thing)->team == t1;
					}
					if (G->teamplay && t0)
					{
						thisp = 100.0f;
						if (!QCPP_SEQ (E (E (thing)->target1)->classname, qstr::player))
							goto s433516;
						return 0.0f;
					}
					thisp = 30.0f;
				}
			}
		}
		else if (QCPP_SEQ (E (thing)->classname, qstr::waypoint))
		{
			if ((float)((int)E (thing)->b_aiflags & (int)qk::AI_SNIPER) != 0.0f)
			{
				// ~ ai fix
				thisp = 45.0f;
			}
			else if ((float)((int)E (thing)->b_aiflags & (int)qk::AI_AMBUSH) != 0.0f)
			{
				thisp = 30.0f;
			}
		}
	}
s433516:
	t0 = !isThrownWeapon;
	if (QI (t0))
	{
		t1 = bi::pointcontents (E (thing)->origin) < -3.0f;
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	if (thisp != 0.0f)
	{
		if (E (thing)->current_way)
		{
			if (E (E (thing)->current_way)->items == -1.0f)
			{
				return 0.0f;
			}
			thisp = thisp + ((13000.0f - E (E (thing)->current_way)->items) * 0.0500000007f);
			return thisp;
		}
		t0 = isThrownWeapon != 0.0f;
		if (QI (t0))
		{
			// bots snatch nearby weapons
			t0 = qbi::vlen (E (G->self)->origin - E (thing)->origin) < 150.0f;
		}
		if (isThrownWeapon && t0)
		{
			qc::sound (G->self, qk::cVR_MainHand, qstr::forcegrab_wav, 0.75f, qk::ATTN_NORM);
			t0 = QF (QCPP_ADDRESS (G->self, fld::weapon, 433554));
			t1 = QF (QCPP_ADDRESS (G->self, fld::weaponflags, 433555));
			qc::wpnthrow_handtouch_impl (1.0f, thing.ofs (), G->self.ofs (), QI (t0), QI (t1));
			thisp = 0.0f;
		}
	}
	return thisp;
}

// frikbot/bot_ai.qc:825
void bot_look_for_crap (float scope)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_look_for_crap);
	[[maybe_unused]] float dist;
	float radius;
	if (scope == 1.0f)
	{
		radius = 13000.0f;
	}
	else
	{
		radius = 500.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f)
	{
		game::bprint (qstr::bot_look_for_crap, scope, qstr::radius, radius, qstr::nl_3);
	}
	// entity best = NULLENT;
	int best = G->world.ofs ();
	RadiusList inRange (E (G->self)->origin, radius);
	int foe = inRange.next ();
	float bestp = 1.0f;
	while (frame.turn () && foe)
	{
		float thatp = qc::priority_for_thing (Ent (foe));
		if (qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f)
		{
			game::bprint (qstr::space_dash_gt_space, thatp, qstr::nl_nl);
		}
		if (thatp && (!scope))
		{
			if (!QI (qc::sisible (game::self (), Ent (foe))))
			{
				thatp = 0.0f;
			}
		}
		if (thatp > bestp)
		{
			bestp = thatp;
			best = foe;
			dist = qbi::vlen (E (G->self)->origin - E (foe)->origin);
		}
		foe = inRange.next ();
	}
	if (best == G->world.ofs ())
	{
		if (qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f)
		{
			bi::bprint (qstr::found_nothing_best_world_nl);
		}
		return;
	}
	if (!QI (qc::target_onstack (game::self (), Ent (best))))
	{
		qc::target_add (game::self (), Ent (best));
		if (qbi::cvar_hget (G->cvarh_vr_verbosebots) != 0.0f)
		{
			game::bprint (qstr::added_best, E (best)->netname, qstr::nl_4);
		}
		if (scope != 0.0f)
		{
			qc::bot_get_path (Ent (best), 0.0f);
			game::self ().set (&qfields::b_aiflags, (float)((int)E (G->self)->b_aiflags | (int)qk::AI_WAIT));
		}
	}
}

// frikbot/bot_ai.qc:922
void bot_angle_set (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_angle_set);
	glm::vec3 view;
	if (self->enemy)
	{
		if ((float)((int)E (self->enemy)->items & (int)524288.0f) != 0.0f)
		{
			if (qbi::random () > 0.00999999978f)
			{
				return;
			}
		}
		if (self->missile_speed == 0.0f)
		{
			self.set (&qfields::missile_speed, 10000.0f);
		}
		if (E (self->enemy)->solid == qk::SOLID_BSP)
		{
			glm::vec3 v0 = E (self->enemy)->absmin;
			v0 = (v0 + E (self->enemy)->absmax) * 0.5f;
			view = v0 - self->origin;
		}
		else
		{
			float levels = 3.0f;
			view = E (self->enemy)->origin;
			while (frame.turn () && (levels != 0.0f))
			{
				float h = qbi::vlen (view - self->origin) / self->missile_speed;
				if ((float)((int)E (self->enemy)->flags & (int)qk::FL_ONGROUND) != 0.0f)
				{
					view = (E (self->enemy)->velocity * h) + glm::vec3 (0.0f, 0.0f, -20.0f);
				}
				else
				{
					view = (E (self->enemy)->velocity - ((G->sv_gravity * glm::vec3 (0.0f, 0.0f, 1.0f)) * h)) * h;
				}
				view = E (self->enemy)->origin + view;
				bi::traceline (E (self->enemy)->origin, view, 0.0f, self);
				view = G->trace_endpos;
				levels = levels - 1.0f;
			}
			view = qbi::normalize (view - self->origin);
		}
		view = bi::vectoangles (view);
		view.x = view.x * -1.0f;
		QSETV3 (self, fld::b_angle_x, 433739, view);
	}
	else if (self->target1)
	{
		glm::vec3 view_77504 = qc::realorigin (self->target1);
		if ((float)((int)E (self->target1)->flags & (int)qk::FL_ITEM) != 0.0f)
		{
			view_77504 = view_77504 + glm::vec3 (0.0f, 0.0f, 48.0f);
		}
		view_77504 = view_77504 - (self->origin + self->view_ofs);
		view_77504 = bi::vectoangles (view_77504);
		view_77504.x = view_77504.x * -1.0f;
		QSETV3 (self, fld::b_angle_x, 433761, view_77504);
	}
	else
	{
		QSETF (self, fld::b_angle_x, 433764, 0.0f);
	}
	if (self->b_skill == 3.0f)
	{
		self.set (&qfields::keys, (float)((int)self->keys & (int)63.0f));
		QSETV3 (self, fld::v_angle_x, 433774, self->b_angle);
		while (frame.turn () && (self->v_angle.x < -180.0f))
		{
			QSETF (self, fld::v_angle_x, 433781, self->v_angle.x + 360.0f);
		}
		while (frame.turn ())
		{
			if (!(self->v_angle.x > 180.0f))
			{
				return;
			}
			QSETF (self, fld::v_angle_x, 433789, self->v_angle.x - 360.0f);
		}
	}
	if (((self->enemy == G->world) || (E (self->enemy)->movetype == qk::MOVETYPE_PUSH)) &&
	    QCPP_SNE (E (self->target1)->classname, qstr::player))
	{
		self.set (&qfields::keys, (float)((int)self->keys & (int)63.0f));
		QSETV3 (self, fld::v_angle_x, 433811, self->b_angle);
		while (frame.turn () && (self->v_angle.x < -180.0f))
		{
			QSETF (self, fld::v_angle_x, 433818, self->v_angle.x + 360.0f);
		}
		while (frame.turn ())
		{
			if (!(self->v_angle.x > 180.0f))
			{
				return;
			}
			QSETF (self, fld::v_angle_x, 433826, self->v_angle.x - 360.0f);
		}
	}
	// skill 2 handled in bot_phys
	if (self->b_skill < 2.0f)
	{
		if (self->b_angle.x > 180.0f)
		{
			QSETF (self, fld::b_angle_x, 433838, self->b_angle.x - 360.0f);
		}
		self.set (&qfields::keys, (float)((int)self->keys & (int)63.0f));
		if (qc::angcomp (self->b_angle.y, self->v_angle.y) > 10.0f)
		{
			self.set (&qfields::keys, (float)((int)self->keys | (int)qk::KEY_LOOKLEFT));
		}
		else
		{
			if (qc::angcomp (self->b_angle.y, self->v_angle.y) < -10.0f)
			{
				self.set (&qfields::keys, (float)((int)self->keys | (int)qk::KEY_LOOKRIGHT));
			}
		}
		if (qc::angcomp (self->b_angle.x, self->v_angle.x) < -10.0f)
		{
			self.set (&qfields::keys, (float)((int)self->keys | (int)qk::KEY_LOOKUP));
			return;
		}
		if (qc::angcomp (self->b_angle.x, self->v_angle.x) > 10.0f)
		{
			self.set (&qfields::keys, (float)((int)self->keys | (int)qk::KEY_LOOKDOWN));
		}
	}
}

// frikbot/bot_ai.qc:1038
void BotAI ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotAI);
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::button0, qbi::floor (qbi::random () * 2.0f));
		game::self ().set (&qfields::button2, 0.0f);
		game::self ().set (&qfields::keys, 0.0f);
		game::self ().set (&qfields::b_aiflags, 0.0f);
		qc::ClearMyRoute (game::self ());
		game::self ().set (&qfields::enemy, G->world);
		game::self ().set (&qfields::target4, G->world);
		game::self ().set (&qfields::target3, G->world);
		game::self ().set (&qfields::target2, G->world);
		game::self ().set (&qfields::target1, G->world);
		game::self ().set (&qfields::last_way, G->world);
		// QVR (vr_bot_navmesh)
		game::self ().set (&qfields::vr_botnav_foe, G->world);
		game::self ().set (&qfields::vr_botnav, G->world);
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_bot_freeze) != 0.0f)
	{
		game::self ().set (&qfields::button2, 0.0f);
		game::self ().set (&qfields::button0, 0.0f);
		game::self ().set (&qfields::keys, 0.0f);
		return;
	}
	if (E (G->self)->b_skill < 2.0f)
	{
		if (E (G->self)->ai_time > G->time)
		{
			// QVR: each frame, not only each AI frame: its keys stay on between (vr_shaft, bot_nav.qc)
			qc::BotShaft (game::self ());
			return;
		}
		game::self ().set (&qfields::ai_time, G->time + 0.0500000007f);
		if (G->bot_count > 0.0f)
		{
			if ((G->time - G->stagger_think) < (0.100000001f / G->bot_count))
			{
				QSETF (G->self, fld::ai_time, 433947, E (G->self)->ai_time + (0.100000001f / (2.0f * G->bot_count)));
			}
		}
		else
		{
			return;
		}
	}
	if (qveq (E (G->self)->view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::bot_start_topic (game::self (), 7.0f);
	}
	G->stagger_think = G->time;
	game::self ().set (&qfields::button2, 0.0f);
	game::self ().set (&qfields::button0, 0.0f);
	// QVR: its off hand's trigger (bot_shoot: a gun its off hand took)
	game::self ().set (&qfields::button3, 0.0f);
	// QVR: a loaded gun it took fires its rounds (a bot never reloads)
	qc::bot_clips_to_ammo (game::self ());
	if (!qc::W_CheckNoAmmo (game::self (), qk::cVR_MainHand) && (qbi::random () > 0.300000012f))
	{
		qc::bot_weapon_switch (game::self (), 1.0f);
	}
	// QVR: the player in sight noted (vr_bot_navmesh, bot_nav.qc)
	qc::BotNav_Note (game::self ());
	if (G->route_table == G->self)
	{
		if (G->busy_waypoints <= 0.0f)
		{
			if (G->waypoint_mode < qk::WM_EDITOR)
			{
				qc::bot_look_for_crap (1.0f);
			}
		}
		game::self ().set (&qfields::b_aiflags, 0.0f);
		game::self ().set (&qfields::keys, 0.0f);
	}
	else
	{
		if (qc::BotNav_Step (game::self ()) != 0.0f)
		{
		}
		else if (E (G->self)->target1)
		{
			qc::frik_movetogoal (game::self ());
			qc::bot_path (game::self ());
		}
		else if (G->waypoint_mode < qk::WM_EDITOR)
		{
			if (E (G->self)->route_failed != 0.0f)
			{
				if (G->waypoint_mode == qk::WM_DYNAMIC)
				{
					qc::frik_bot_roam (game::self ());
				}
				else
				{
					game::self ().set (&qfields::keys, 0.0f);
				}
				game::self ().set (&qfields::route_failed, 0.0f);
			}
			else
			{
				if (!QI (qc::begin_route (game::self ())))
				{
					// QVR: no waypoint near: a goal the navmesh reaches (vr_bot_navmesh)
					if (!QI (qc::BotNav_Look ()))
					{
						qc::bot_look_for_crap (0.0f);
					}
					game::self ().set (&qfields::keys, 0.0f);
				}
			}
		}
		else
		{
			game::self ().set (&qfields::b_aiflags, qk::AI_WAIT);
			game::self ().set (&qfields::keys, 0.0f);
		}
	}
	qc::bot_angle_set (game::self ());
	if (E (G->self)->weapon == WID_FIST)
	{
		qc::bot_weapon_switch (game::self (), -1.0f);
	}
	if (E (G->self)->enemy)
	{
		qc::bot_fight_style ();
	}
	else
	{
		if (qbi::random () < 0.200000003f)
		{
			if (qbi::random () < 0.200000003f)
			{
				qc::bot_weapon_switch (game::self (), -1.0f);
			}
		}
	}
	qc::bot_dodge_stuff (game::self ());
	// QVR: its off hand punches, takes what lies near, a player's weapon (bot_fight.qc, MP B11 part 4)
	qc::bot_offhand_ai ();
	if (E (G->self)->waterlevel > 2.0f)
	{
		if (G->time > (E (G->self)->air_finished - 2.0f))
		{
			bi::traceline (E (G->self)->origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 6800.0f), 1.0f, G->self);
			if (G->trace_inopen != 0.0f)
			{
				game::self ().set (&qfields::keys, qk::KEY_MOVEUP);
				// swim!
				game::self ().set (&qfields::button2, 1.0f);
				// skip ai flags for now - this is life or death
				return;
			}
		}
	}
	if (E (G->self)->b_aiflags != 0.0f)
	{
		qc::bot_handle_ai ();
		// don't want chat to screw him up if he's rjing or something
	}
	else
	{
		qc::bot_chat (game::self ());
		// QVR: out of a raised lift's shaft, or waiting at its edge (vr_shaft, bot_nav.qc)
	}
	qc::BotShaft (game::self ());
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
