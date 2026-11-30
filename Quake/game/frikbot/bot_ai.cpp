// bot_ai.cpp -- the game code of QuakeC's frikbot/bot_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_run.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int target4 = 2992;
constexpr int target3 = 2991;
constexpr int target2 = 2990;
constexpr int target1 = 2989;
constexpr int search_time = 472;
constexpr int b_sound = 2971;
constexpr int last_way = 2987;
constexpr int b_aiflags = 2976;
constexpr int _last = 2994;
constexpr int keys = 2963;
constexpr int enemy = 75;
constexpr int target = 90;
constexpr int impulse = 68;
constexpr int b_angle_x = 2996;
constexpr int v_angle_x = 70;
constexpr int button0 = 65;
constexpr int button2 = 67;
constexpr int b_dir = 3011;
constexpr int weapon = 50;
constexpr int weaponflags = 124;
constexpr int missile_speed = 2972;
constexpr int vr_botnav_foe = 3019;
constexpr int vr_botnav = 3017;
constexpr int ai_time = 2970;
constexpr int button3 = 217;
constexpr int route_failed = 2982;
} // namespace fld
namespace qb
{
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int findradius = 20;
constexpr int vectoangles = 44;
} // namespace qb
} // namespace

namespace qc
{

// frikbot/bot_ai.qc:56
float target_onstack (int scot)
{
	QCPP_ENTERF(9554, 2);
	// if(scot == world)
	if (scot == G->world)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.target1 == scot)
	if (E(G->self)->target1 == scot)
	{
		// return 1;
		return QRET(1.0f);
	}
	// if(self.target2 == scot)
	if (E(G->self)->target2 == scot)
	{
		// return 2;
		return QRET(2.0f);
	}
	// if(self.target3 == scot)
	if (E(G->self)->target3 == scot)
	{
		// return 3;
		return QRET(3.0f);
	}
	// if(self.target4 == scot)
	if (E(G->self)->target4 == scot)
	{
		// return 4;
		return QRET(4.0f);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_ai.qc:97
void target_add (int ent)
{
	QCPP_ENTERF(9555, 2);
	float t0;
	// if(ent == world)
	if (ent == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(target_onstack(ent))
	t0 = qc::target_onstack(ent) != 0.0f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.target4 = self.target3;
	QSETI(G->self, fld::target4, 432497, E(G->self)->target3);
	// self.target3 = self.target2;
	QSETI(G->self, fld::target3, 432500, E(G->self)->target2);
	// self.target2 = self.target1;
	QSETI(G->self, fld::target2, 432503, E(G->self)->target1);
	// self.target1 = ent;
	QSETI(G->self, fld::target1, 432505, ent);
	// self.search_time = time + 5;
	QSETF(G->self, fld::search_time, 432508, G->time + 5.0f);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:131
void target_drop (int ent)
{
	QCPP_ENTERF(9556, 2);
	float tg;
	// tg = target_onstack(ent);
	tg = qc::target_onstack(ent);
	// if(tg == 1)
	switch (qcpp_case(tg))
	{
	case 1:
		// self.target1 = self.target2;
		QSETI(G->self, fld::target1, 432517, E(G->self)->target2);
		// self.target2 = self.target3;
		QSETI(G->self, fld::target2, 432520, E(G->self)->target3);
		// self.target3 = self.target4;
		QSETI(G->self, fld::target3, 432523, E(G->self)->target4);
		// self.target4 = world;
		QSETI(G->self, fld::target4, 432525, G->world);
		// else if(tg == 2)
		break;
	case 2:
		// self.target1 = self.target3;
		QSETI(G->self, fld::target1, 432531, E(G->self)->target3);
		// self.target2 = self.target4;
		QSETI(G->self, fld::target2, 432534, E(G->self)->target4);
		// self.target3 = self.target4 = world;
		QSETI(G->self, fld::target4, 432536, G->world);
		QSETI(G->self, fld::target3, 432538, G->world);
		// else if(tg == 3)
		break;
	case 3:
		// self.target1 = self.target4;
		QSETI(G->self, fld::target1, 432544, E(G->self)->target4);
		// self.target2 = self.target3 = self.target4 = world;
		QSETI(G->self, fld::target4, 432546, G->world);
		QSETI(G->self, fld::target3, 432548, G->world);
		QSETI(G->self, fld::target2, 432550, G->world);
		// else if(tg == 4)
		break;
	case 4:
		// self.target1 = self.target2 = self.target3 = self.target4 = world;
		QSETI(G->self, fld::target4, 432555, G->world);
		QSETI(G->self, fld::target3, 432557, G->world);
		QSETI(G->self, fld::target2, 432559, G->world);
		QSETI(G->self, fld::target1, 432561, G->world);
		// else
		// bprint("Invalid target tg '");
		break;
	default:
		QBUILTIN(qb::bprint, QSTR(64031, "Invalid target tg '"));
		// bprint(ftos(tg));
		QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, tg));
		// bprint("'\n");
		QBUILTIN(qb::bprint, QSTR(54074, "'\n"));
		// self.search_time = time + 5;
		break;
	}
	QSETF(G->self, fld::search_time, 432573, G->time + 5.0f);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:179
void bot_lost (int targ, float success)
{
	QCPP_ENTERF(9557, 1);
	float t1;
	int t0;
	// if(!targ)
	if (!targ)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// target_drop(targ);
	qc::target_drop(targ);
	// if(targ.classname == "waypoint")
	if (QCPP_SEQ(E(targ)->classname, QSTR(64006, "waypoint")))
	{
		// targ.b_sound = targ.b_sound - (targ.b_sound & ClientBitFlag(self.b_clientno));
		t0 = QI(E(targ)->b_sound);
		t1 = E(targ)->b_sound;
		t1 = (float)((int)t1 & (int)qc::ClientBitFlag(E(G->self)->b_clientno));
		t0 = QI(QF(t0) - t1);
		QSETF(targ, fld::b_sound, 432589, QF(t0));
	}
	// if(!success)
	if (!QI(success))
	{
		// self.target1 = self.target2 = self.target3 = self.target4 = world;
		QSETI(G->self, fld::target4, 432592, G->world);
		QSETI(G->self, fld::target3, 432594, G->world);
		QSETI(G->self, fld::target2, 432596, G->world);
		QSETI(G->self, fld::target1, 432598, G->world);
		// self.last_way = FindWayPoint(self.current_way);
		I(OFS_RETURN) = qc::FindWayPoint(QI(QF(E(G->self)->current_way)));
		QSETI(G->self, fld::last_way, 432602, I(OFS_RETURN));
		// ClearMyRoute();
		qc::ClearMyRoute();
		// self.b_aiflags = 0;
		QSETF(G->self, fld::b_aiflags, 432605, 0.0f);
		// else
		// if(targ.classname == "item_artifact_invisibility")
	}
	else
	{
		if (QCPP_SEQ(E(targ)->classname, QSTR(53998, "item_artifact_invisibility")))
		{
			// if(self.items & 524288)
			if ((float)((int)E(G->self)->items & (int)524288.0f) != 0.0f)
			{
				// bot_start_topic(3);
				qc::bot_start_topic(3.0f);
			}
			// if(targ.flags & FL_ITEM)
		}
		if ((float)((int)E(targ)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// if(targ.model == string_null)
			if (QCPP_SEQ(E(targ)->model, G->string_null))
			{
				// targ._last = world;
				QSETI(targ, fld::_last, 432624, G->world);
				// else
				// targ._last = self;
			}
			else
			{
				QSETI(targ, fld::_last, 432627, G->self);
				// if(targ.classname != "player")
			}
		}
	}
	if (QI(QCPP_SNE(E(targ)->classname, QSTR(53483, "player"))))
	{
		// targ.search_time = time + 5;
		QSETF(targ, fld::search_time, 432633, G->time + 5.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:230
void bot_check_lost (int targ)
{
	QCPP_ENTERF(9558, 2);
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 dist;
	// if(targ == world)
	if (targ == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector dist = realorigin(targ) - self.origin;
	QSETV(OFS_RETURN, qc::realorigin(targ));
	dist = QV(OFS_RETURN) - E(G->self)->origin;
	// dist_z = 0;
	dist.z = 0.0f;
	// if(targ.flags & FL_ITEM)
	if ((float)((int)E(targ)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// if(vlen(targ.origin - self.origin) < 32)
		t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 32.0f;
		if (QI(t1))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost(targ, G->TRUE_);
			// else if(targ.model == string_null)
		}
		else if (QCPP_SEQ(E(targ)->model, G->string_null))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost(targ, G->TRUE_);
		}
		// else if(targ.classname == "waypoint")
	}
	else if (QCPP_SEQ(E(targ)->classname, QSTR(64006, "waypoint")))
	{
		// if(!(self.b_aiflags & (AI_SNIPER | AI_AMBUSH)))
		if (!QI((float)((int)E(G->self)->b_aiflags & (int)24576.0f)))
		{
			// if(self.b_aiflags & AI_RIDE_TRAIN)
			if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				// if(vlen(targ.origin - self.origin) < 48)
				t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 48.0f;
				if (QI(t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost(targ, G->TRUE_);
				}
				// else if(self.b_aiflags & AI_PRECISION)
			}
			else if ((float)((int)E(G->self)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if(vlen(targ.origin - self.origin) < 24)
				t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 24.0f;
				if (QI(t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost(targ, G->TRUE_);
				}
				// else if(vlen(targ.origin - self.origin) < 32)
			}
			else
			{
				t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 32.0f;
				if (QI(t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost(targ, G->TRUE_);
				}
				// else if(targ.classname == "temp_waypoint")
			}
		}
	}
	else if (QCPP_SEQ(E(targ)->classname, QSTR(64009, "temp_waypoint")))
	{
		// if(vlen(targ.origin - self.origin) < 32)
		t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 32.0f;
		if (QI(t1))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost(targ, G->TRUE_);
		}
		// else if(targ.classname == "player")
	}
	else if (QCPP_SEQ(E(targ)->classname, QSTR(53483, "player")))
	{
		// if(targ.health <= 0)
		if (E(targ)->health <= 0.0f)
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost(targ, G->TRUE_);
			// else if((coop) || (teamplay && targ.team == self.team))
		}
		else
		{
			t1 = G->coop != 0.0f;
			if (!QI(t1))
			{
				t1 = G->teamplay != 0.0f;
				if (QI(t1))
				{
					t1 = E(targ)->team == E(G->self)->team;
				}
				t1 = G->teamplay && t1;
			}
			if (G->coop || t1)
			{
				// if(targ.target1.classname == "player")
				if (QCPP_SEQ(E(E(targ)->target1)->classname, QSTR(53483, "player")))
				{
					// if(!targ.target1.ishuman)
					if (!QI(E(E(targ)->target1)->ishuman))
					{
						// bot_lost(targ, TRUE);
						qc::bot_lost(targ, G->TRUE_);
					}
					// else if(targ.teleport_time > time)
				}
				else if (E(targ)->teleport_time > G->time)
				{
					// self.keys = self.keys & 960;
					QSETF(G->self, fld::keys, 432758, (float)((int)E(G->self)->keys & (int)960.0f));
					// else if(vlen(targ.origin - self.origin) < 128)
				}
				else
				{
					t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 128.0f;
					if (QI(t1))
					{
						// if(vlen(targ.origin - self.origin) < 48)
						t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 48.0f;
						if (QI(t1))
						{
							// frik_walkmove(self.origin - targ.origin);
							qc::frik_walkmove(E(G->self)->origin - E(targ)->origin);
							// else
							// self.keys = self.keys & 960;
						}
						else
						{
							QSETF(G->self, fld::keys, 432780, (float)((int)E(G->self)->keys & (int)960.0f));
							// bot_start_topic(4);
							qc::bot_start_topic(4.0f);
							// self.search_time = time + 5; // never time out
						}
						QSETF(G->self, fld::search_time, 432785, G->time + 5.0f);
						// else if(!fisible(targ))
					}
					else
					{
						t1 = qc::fisible(targ);
						if (!QI(t1))
						{
							// bot_lost(targ, FALSE);
							qc::bot_lost(targ, G->cVR_OffHand);
						}
						// else if(waypoint_mode > WM_LOADED)
					}
				}
			}
			else if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// if(vlen(targ.origin - self.origin) < 128)
				t1 = qbi::vlen(E(targ)->origin - E(G->self)->origin) < 128.0f;
				if (QI(t1))
				{
					// bot_lost(targ, TRUE);
					qc::bot_lost(targ, G->TRUE_);
				}
				// else if(targ.classname == "func_button")
			}
		}
	}
	else if (QCPP_SEQ(E(targ)->classname, QSTR(54047, "func_button")))
	{
		// if(targ.frame)
		if (E(targ)->frame != 0.0f)
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost(targ, G->TRUE_);
			// if(self.enemy == targ)
			if (E(G->self)->enemy == targ)
			{
				// self.enemy = world;
				QSETI(G->self, fld::enemy, 432820, G->world);
			}
			// else if((targ.movetype == MOVETYPE_NONE) && (targ.solid == SOLID_TRIGGER))
		}
	}
	else
	{
		t1 = E(targ)->movetype == G->cVR_OffHand;
		if (QI(t1))
		{
			t2 = E(targ)->solid == G->TRUE_;
		}
		if (t1 && t2)
		{
			// if(targ.nextthink >= time)
			if (E(targ)->nextthink >= G->time)
			{
				// bot_lost(targ, TRUE);
				qc::bot_lost(targ, G->TRUE_);
			}
			// if((targ.origin_z - self.origin_z) > 64)
		}
	}
	if ((E(targ)->origin.z - E(G->self)->origin.z) > 64.0f)
	{
		// dist = targ.origin - self.origin;
		dist = E(targ)->origin - E(G->self)->origin;
		// dist_z = 0;
		dist.z = 0.0f;
		// if(vlen(dist) < 32)
		t1 = qbi::vlen(dist) < 32.0f;
		if (QI(t1))
		{
			// if(self.flags & FL_ONGROUND)
			if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// if(!frik_recognize_plat(FALSE))
				t1 = qc::frik_recognize_plat(G->cVR_OffHand);
				if (!QI(t1))
				{
					// bot_lost(targ, FALSE);
					qc::bot_lost(targ, G->cVR_OffHand);
				}
				// else if(targ.classname == "train")
			}
		}
	}
	else if (QCPP_SEQ(E(targ)->classname, QSTR(56769, "train")))
	{
		// if(frik_recognize_plat(FALSE))
		t1 = qc::frik_recognize_plat(G->cVR_OffHand) != 0.0f;
		if (QI(t1))
		{
			// bot_lost(targ, TRUE);
			qc::bot_lost(targ, G->TRUE_);
		}
		// if(time > self.search_time)
	}
	if (G->time > E(G->self)->search_time)
	{
		// bot_lost(targ, FALSE);
		qc::bot_lost(targ, G->cVR_OffHand);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:365
void bot_handle_ai ()
{
	QCPP_ENTERF(9559, 4);
	float t1;
	int newt;
	glm::vec3 v, v0;
	// if(self.b_aiflags & AI_WAIT)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.keys = self.keys & 960;
		QSETF(G->self, fld::keys, 432884, (float)((int)E(G->self)->keys & (int)960.0f));
	}
	// if(self.b_aiflags & AI_DOORFLAG) // was on a door when spawned
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// b_temp3 = self;
		G->b_temp3 = G->self;
		// self = self.last_way;
		G->self = E(G->self)->last_way;
		// if(!frik_recognize_plat(FALSE)) // if there is nothing there now
		t1 = qc::frik_recognize_plat(G->cVR_OffHand);
		if (!QI(t1))
		{
			// newt = FindThing("door"); // this is likely the door responsible (crossfingers)
			newt = qc::FindThing(QSTR(55536, "door"));
			// self = b_temp3;
			G->self = G->b_temp3;
			// if(self.b_aiflags & AI_DOOR_NO_OPEN)
			if ((float)((int)E(G->self)->b_aiflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				// if(newt.nextthink)
				if (E(newt)->nextthink != 0.0f)
				{
					// self.keys = self.keys & 960; // wait until it closes
					QSETF(G->self, fld::keys, 432909, (float)((int)E(G->self)->keys & (int)960.0f));
					// else
					// bot_lost(self.last_way, FALSE);
				}
				else
				{
					qc::bot_lost(QI(QF(E(G->self)->last_way)), G->cVR_OffHand);
					// else
					// if(newt.targetname != NULLSTR)
				}
			}
			else
			{
				if (QI(QCPP_SNE(E(newt)->targetname, I(616))))
				{
					// newt = find(world, target, newt.targetname);
					newt = QBUILTINI(qb::find, G->world, fld::target, QF(E(newt)->targetname));
					// if(newt.health > 0)
					if (E(newt)->health > 0.0f)
					{
						// self.enemy = newt;
						QSETI(G->self, fld::enemy, 432927, newt);
						// bot_weapon_switch(1);
						qc::bot_weapon_switch(1.0f);
						// else
						// target_add(newt);
					}
					else
					{
						qc::target_add(newt);
						// self.b_aiflags = self.b_aiflags - AI_DOORFLAG;
					}
				}
				QSETF(G->self, fld::b_aiflags, 432936, E(G->self)->b_aiflags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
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
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// bot_jump();
			qc::bot_jump();
			// self.b_aiflags = self.b_aiflags - AI_JUMP;
			QSETF(G->self, fld::b_aiflags, 432951, E(G->self)->b_aiflags - G->QVR_VRBITS0_MAINHAND_RELOADING_);
		}
		// else if(self.b_aiflags & AI_SUPER_JUMP)
	}
	else if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if(self.weapon != WID_ROCKET_LAUNCHER)
		if (E(G->self)->weapon != 10.0f)
		{
			// self.impulse = 7;
			QSETF(G->self, fld::impulse, 432961, 7.0f);
			// else if(self.flags & FL_ONGROUND)
		}
		else if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.b_aiflags = self.b_aiflags - AI_SUPER_JUMP;
			QSETF(G->self, fld::b_aiflags, 432970, E(G->self)->b_aiflags - G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// if(bot_can_rj(self))
			t1 = qc::bot_can_rj(G->self) != 0.0f;
			if (QI(t1))
			{
				// bot_jump();
				qc::bot_jump();
				// self.v_angle_x = self.b_angle_x = 80;
				QSETF(G->self, fld::b_angle_x, 432977, 80.0f);
				QSETF(G->self, fld::v_angle_x, 432979, 80.0f);
				// self.button0 = TRUE;
				QSETF(G->self, fld::button0, 432981, G->TRUE_);
				// else
				// bot_lost(self.target1, FALSE);
			}
			else
			{
				qc::bot_lost(QI(QF(E(G->self)->target1)), G->cVR_OffHand);
				// if(self.b_aiflags & AI_SURFACE)
			}
		}
	}
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if(self.waterlevel > 2)
		if (E(G->self)->waterlevel > 2.0f)
		{
			// self.keys = KEY_MOVEUP;
			QSETF(G->self, fld::keys, 432994, G->TRUE_);
			// self.button2 = TRUE; // swim!
			QSETF(G->self, fld::button2, 432996, G->TRUE_);
			// else
			// self.b_aiflags = self.b_aiflags - AI_SURFACE;
		}
		else
		{
			QSETF(G->self, fld::b_aiflags, 433001, E(G->self)->b_aiflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// if(self.b_aiflags & AI_RIDE_TRAIN)
		}
	}
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// b_temp3 = self;
		G->b_temp3 = G->self;
		// self = self.last_way;
		G->self = E(G->self)->last_way;
		// if(!frik_recognize_plat(FALSE)) // if there is nothing there now
		t1 = qc::frik_recognize_plat(G->cVR_OffHand);
		if (!QI(t1))
		{
			// self = b_temp3;
			G->self = G->b_temp3;
			// self.keys = self.keys & 960;
			QSETF(G->self, fld::keys, 433016, (float)((int)E(G->self)->keys & (int)960.0f));
			// else
			// self = b_temp3;
		}
		else
		{
			G->self = G->b_temp3;
			// if(frik_recognize_plat(FALSE))
			t1 = qc::frik_recognize_plat(G->cVR_OffHand) != 0.0f;
			if (QI(t1))
			{
				// v = realorigin(trace_ent) + trace_ent.origin - self.origin;
				QSETV(OFS_RETURN, qc::realorigin(G->trace_ent));
				v = (QV(OFS_RETURN) + E(G->trace_ent)->origin) - E(G->self)->origin;
				// v_z = 0;
				v.z = 0.0f;
				// if(vlen(v) < 24)
				t1 = qbi::vlen(v) < 24.0f;
				if (QI(t1))
				{
					// self.keys = self.keys & 960;
					QSETF(G->self, fld::keys, 433037, (float)((int)E(G->self)->keys & (int)960.0f));
					// else
					// self.b_aiflags = self.b_aiflags | AI_PRECISION;
				}
				else
				{
					QSETF(G->self, fld::b_aiflags, 433042, (float)((int)E(G->self)->b_aiflags | (int)G->FL_MONSTER_));
					// self.keys = frik_KeysForDir(v);
					F(OFS_RETURN) = qc::frik_KeysForDir(v);
					QSETF(G->self, fld::keys, 433046, F(OFS_RETURN));
					// if(self.b_aiflags & AI_PLAT_BOTTOM)
				}
			}
		}
	}
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
	{
		// newt = FindThing("plat");
		newt = qc::FindThing(QSTR(56292, "plat"));
		// if(newt.state != 1)
		if (E(newt)->state != 1.0f)
		{
			// v =  self.origin - realorigin(newt);
			v0 = E(G->self)->origin;
			v = v0 - qc::realorigin(newt);
			// v_z = 0;
			v.z = 0.0f;
			// if(vlen(v) > 96)
			t1 = qbi::vlen(v) > 96.0f;
			if (QI(t1))
			{
				// self.keys = self.keys & 960;
				QSETF(G->self, fld::keys, 433069, (float)((int)E(G->self)->keys & (int)960.0f));
				// else
				// frik_walkmove(v);
			}
			else
			{
				qc::frik_walkmove(v);
				// else
				// self.b_aiflags = self.b_aiflags - AI_PLAT_BOTTOM;
			}
		}
		else
		{
			QSETF(G->self, fld::b_aiflags, 433077, E(G->self)->b_aiflags - G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
			// if(self.b_aiflags & AI_DIRECTIONAL)
		}
	}
	if ((float)((int)E(G->self)->b_aiflags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// if((normalize(self.last_way.origin - self.origin) * self.b_dir) > 0.4)
		QSETV(OFS_RETURN, qbi::normalize(E(E(G->self)->last_way)->origin - E(G->self)->origin));
		if (qdot(QV(OFS_RETURN), E(G->self)->b_dir) > 0.400000006f)
		{
			// self.b_aiflags = self.b_aiflags - AI_DIRECTIONAL;
			QSETF(G->self, fld::b_aiflags, 433094, E(G->self)->b_aiflags - G->FL_ONGROUND_);
			// bot_lost(self.target1, TRUE);
			qc::bot_lost(QI(QF(E(G->self)->target1)), G->TRUE_);
		}
		// if(self.b_aiflags & AI_SNIPER)
	}
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// self.b_aiflags = (self.b_aiflags | AI_WAIT | AI_PRECISION) - AI_SNIPER;
		QSETF(G->self, fld::b_aiflags, 433107, (float)((int)(float)((int)E(G->self)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) | (int)G->FL_MONSTER_) - G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// if(self.b_aiflags & AI_AMBUSH)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// self.b_aiflags = (self.b_aiflags | AI_WAIT) - AI_AMBUSH;
		QSETF(G->self, fld::b_aiflags, 433116, (float)((int)E(G->self)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) - G->QVR_VRBITS0_HANDSTRACKED_);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:538
void bot_path ()
{
	QCPP_ENTERF(9560, 2);
	int jj, tele, t0, t1;
	// bot_check_lost(self.target1);
	qc::bot_check_lost(QI(QF(E(G->self)->target1)));
	// if(!self.target1)
	if (!E(G->self)->target1)
	{
		// self.keys = 0;
		QSETF(G->self, fld::keys, 433123, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(target_onstack(self.last_way))
	t0 = QI(qc::target_onstack(QI(QF(E(G->self)->last_way))) != 0.0f);
	if (t0)
	{
		// return; // old waypoint still being hunted
		QCPP_LEAVE(); return;
	}
	// jj = FindRoute(self.last_way);
	jj = qc::FindRoute(QI(QF(E(G->self)->last_way)));
	// if(!jj)
	if (!jj)
	{
		// if(self.target1.current_way != self.last_way)
		t1 = E(G->self)->last_way;
		if (E(E(G->self)->target1)->current_way != t1)
		{
			// if(self.target1.classname != "temp_waypoint")
			if (QI(QCPP_SNE(E(E(G->self)->target1)->classname, QSTR(64009, "temp_waypoint"))))
			{
				// if(self.target1.classname != "player")
				if (QI(QCPP_SNE(E(E(G->self)->target1)->classname, QSTR(53483, "player"))))
				{
					// if(self.target1.classname == "waypoint" || !BotNav_Take(self.target1, 2, 0)) // QVR: vr_bot_navmesh (b)
					t0 = QI(QCPP_SEQ(E(E(G->self)->target1)->classname, QSTR(64006, "waypoint")));
					if (!t0)
					{
						t1 = QI(!qc::BotNav_Take(QI(QF(E(G->self)->target1)), 2.0f, 0.0f));
					}
					if (QF(t0) || QF(t1))
					{
						// bot_lost(self.target1, FALSE);
						qc::bot_lost(QI(QF(E(G->self)->target1)), G->cVR_OffHand);
					}
					// return;
				}
			}
		}
		QCPP_LEAVE(); return;
	}
	// self.b_aiflags = (jj.b_aiflags & AI_READAHEAD_TYPES) | (self.last_way.b_aiflags & AI_POINT_TYPES);
	t0 = QI((float)((int)(float)((int)E(jj)->b_aiflags & (int)G->AI_READAHEAD_TYPES_) | (int)(float)((int)E(E(G->self)->last_way)->b_aiflags & (int)G->AI_POINT_TYPES_)));
	t1 = QCPP_ADDRESS(G->self, fld::b_aiflags, 433169);
	QCPP_STOREP(t1, t0);
	// target_add(jj);
	qc::target_add(jj);
	// if(self.last_way)
	if (E(G->self)->last_way)
	{
		// if(CheckLinked(self.last_way, jj) == 2) // waypoints are telelinked
		t0 = QI(qc::CheckLinked(QI(QF(E(G->self)->last_way)), jj) == 2.0f);
		if (t0)
		{
			// tele = FindThing("trigger_teleport"); // this is probbly the teleport responsible
			tele = qc::FindThing(QSTR(53551, "trigger_teleport"));
			// target_add(tele);
			qc::target_add(tele);
		}
		// traceline(self.last_way.origin, jj.origin, FALSE, self); // check for blockage
		QBUILTIN(qb::traceline, E(E(G->self)->last_way)->origin, E(jj)->origin, G->cVR_OffHand, G->self);
		// if(trace_fraction != 1)
		if (G->trace_fraction != 1.0f)
		{
			// if(trace_ent.classname == "door" && !(self.b_aiflags & AI_DOOR_NO_OPEN)) // a door blocks the way
			t0 = QI(QCPP_SEQ(E(G->trace_ent)->classname, QSTR(55536, "door")));
			if (t0)
			{
				t1 = QI(!(float)((int)E(G->self)->b_aiflags & (int)G->FL_FORCEGRABBABLE_));
			}
			if (QF(t0) && QF(t1))
			{
				// if(trace_ent.owner)
				if (E(G->trace_ent)->owner)
				{
					// trace_ent = trace_ent.owner;
					G->trace_ent = E(G->trace_ent)->owner;
				}
				// if((trace_ent.health > 0) && (self.enemy == world))
				t0 = QI(E(G->trace_ent)->health > 0.0f);
				if (t0)
				{
					t1 = QI(E(G->self)->enemy == G->world);
				}
				if (QF(t0) && QF(t1))
				{
					// self.enemy = trace_ent;
					QSETI(G->self, fld::enemy, 433211, G->trace_ent);
					// bot_weapon_switch(1);
					qc::bot_weapon_switch(1.0f);
					// self.b_aiflags = self.b_aiflags | AI_BLIND; // nick knack paddy hack
					QSETF(G->self, fld::b_aiflags, 433217, (float)((int)E(G->self)->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
					// else if(trace_ent.targetname != NULLSTR)
					goto s433251;
				}
				if (!QI(QCPP_SNE(E(G->trace_ent)->targetname, I(616)))) goto s433251;
				// tele = find(world, target, trace_ent.targetname);
				tele = QBUILTINI(qb::find, G->world, fld::target, QF(E(G->trace_ent)->targetname));
				// if(tele.health > 0)
				if (E(tele)->health > 0.0f)
				{
					// self.enemy = tele;
					QSETI(G->self, fld::enemy, 433231, tele);
					// bot_weapon_switch(1);
					qc::bot_weapon_switch(1.0f);
					// else
					goto s433251;
				}
				// target_add(tele);
				qc::target_add(tele);
				// self.b_aiflags = self.b_aiflags | AI_BLIND; // give a bot a bone
				QSETF(G->self, fld::b_aiflags, 433240, (float)((int)E(G->self)->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(trace_ent.classname == "func_wall")
			if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(64033, "func_wall")))
			{
				// bot_lost(self.target1, FALSE);
				qc::bot_lost(QI(QF(E(G->self)->target1)), G->cVR_OffHand);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.b_dir = normalize(jj.origin - self.last_way.origin);
		}
	}
s433251:
	QSETV(OFS_RETURN, qbi::normalize(E(jj)->origin - E(E(G->self)->last_way)->origin));
	QSETV3(G->self, fld::b_dir, 433256, QV(OFS_RETURN));
	// self.last_way = jj;
	QSETI(G->self, fld::last_way, 433258, jj);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:649
float get_weapon_priority (float wid)
{
	QCPP_ENTERF(9561, 2);
	// if(wid == WID_ROCKET_LAUNCHER)  { return 60; }
	if (wid == 10.0f)
	{
		return QRET(60.0f);
	}
	// if(wid == WID_LIGHTNING)        { return 50; }
	if (wid == 11.0f)
	{
		return QRET(50.0f);
	}
	// if(wid == WID_GRENADE_LAUNCHER) { return 45; }
	if (wid == 8.0f)
	{
		return QRET(45.0f);
	}
	// if(wid == WID_SUPER_NAILGUN)    { return 35; }
	if (wid == 7.0f)
	{
		return QRET(35.0f);
	}
	// if(wid == WID_NAILGUN)          { return 30; }
	if (wid == 6.0f)
	{
		return QRET(30.0f);
	}
	// if(wid == WID_SUPER_SHOTGUN)    { return 25; }
	if (wid == 5.0f)
	{
		return QRET(25.0f);
	}
	// return 5;
	return QRET(5.0f);
}

// frikbot/bot_ai.qc:661
float priority_for_thing (int thing)
{
	QCPP_ENTERF(9562, 2);
	float thisp, isThrownWeapon, t0, t1;
	// if(cvar_hget(cvarh_vr_verbosebots))
	t0 = qbi::cvar_hget(G->cvarh_vr_verbosebots) != 0.0f;
	if (QI(t0))
	{
		// bprint("priority_for_thing(");
		QBUILTIN(qb::bprint, QSTR(64034, "priority_for_thing("));
		// bprint(thing.netname);
		QBUILTIN(qb::bprint, QF(E(thing)->netname));
		// bprint(")\n");
		QBUILTIN(qb::bprint, QSTR(62831, ")\n"));
	}
	// thisp = 0;
	thisp = 0.0f;
	// isThrownWeapon = 0;
	isThrownWeapon = 0.0f;
	// if(VR_Run_RefusesEnt(thing))
	t0 = qc::VR_Run_RefusesEnt(thing) != 0.0f;
	if (QI(t0))
	{
		// return 0;
		return QRET(0.0f);
	}
	// ((thing.flags & FL_ITEM) || thing.classname == "thrown_weapon") &&
	t0 = (float)((int)E(thing)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = QCPP_SEQ(E(thing)->classname, QSTR(53762, "thrown_weapon"));
	}
	t0 = t0 || t1;
	if (QI(t0))
	{
		// (thing.model != string_null) &&
		t1 = QCPP_SNE(E(thing)->model, G->string_null);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (thing.search_time < time)
		t1 = E(thing)->search_time < G->time;
	}
	if (t0 && t1)
	{
		// if(thing._last != self)
		if (E(thing)->_last != G->self)
		{
			// thisp = 20;
			thisp = 20.0f;
		}
		// if(thing.classname == "thrown_weapon" &&
		t0 = QCPP_SEQ(E(thing)->classname, QSTR(53762, "thrown_weapon"));
		if (QI(t0))
		{
			// !VR_WeaponUtil_EntHasWeapon(self, thing.weapon))
			t1 = !qc::VR_WeaponUtil_EntHasWeapon(G->self, E(thing)->weapon);
		}
		if (t0 && t1)
		{
			// thisp = get_weapon_priority(thing.weapon) + 1;
			thisp = qc::get_weapon_priority(E(thing)->weapon) + 1.0f;
			// isThrownWeapon = 1;
			isThrownWeapon = 1.0f;
			// else if(thing.classname == "item_artifact_super_damage")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54001, "item_artifact_super_damage")))
		{
			// thisp = 10*(random()) + 55;
			t0 = 10.0f * qbi::random();
			thisp = t0 + 55.0f;
			// else if(thing.classname == "item_artifact_invulnerability")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(53997, "item_artifact_invulnerability")))
		{
			// thisp = 10*(random()) + 55;
			t0 = 10.0f * qbi::random();
			thisp = t0 + 55.0f;
			// else if(thing.classname == "item_artifact_invisibility")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(53998, "item_artifact_invisibility")))
		{
			// thisp = 10*(random()) + 55;
			t0 = 10.0f * qbi::random();
			thisp = t0 + 55.0f;
			// else if(thing.classname == "item_health")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54263, "item_health")))
		{
			// if(thing.spawnflags & 2)
			if ((float)((int)E(thing)->spawnflags & (int)2.0f) != 0.0f)
			{
				// thisp = 10*(random()) + 50;
				t0 = 10.0f * qbi::random();
				thisp = t0 + 50.0f;
			}
			// if(self.health <= 50)
			if (E(G->self)->health <= 50.0f)
			{
				// thisp = 70;
				thisp = 70.0f;
			}
			// else if(thing.classname == "weapon_rocketlauncher")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54113, "weapon_rocketlauncher")))
		{
			// thisp = get_weapon_priority(WID_ROCKET_LAUNCHER);
			thisp = qc::get_weapon_priority(10.0f);
			// else if(thing.classname == "weapon_lightning")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54118, "weapon_lightning")))
		{
			// thisp = get_weapon_priority(WID_LIGHTNING);
			thisp = qc::get_weapon_priority(11.0f);
			// else if(thing.classname == "weapon_grenadelauncher")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54107, "weapon_grenadelauncher")))
		{
			// thisp = get_weapon_priority(WID_GRENADE_LAUNCHER);
			thisp = qc::get_weapon_priority(8.0f);
			// else if(thing.classname == "weapon_supernailgun")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54103, "weapon_supernailgun")))
		{
			// thisp = get_weapon_priority(WID_SUPER_NAILGUN);
			thisp = qc::get_weapon_priority(7.0f);
			// else if(thing.classname == "weapon_nailgun")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54099, "weapon_nailgun")))
		{
			// thisp = get_weapon_priority(WID_NAILGUN);
			thisp = qc::get_weapon_priority(6.0f);
			// else if(thing.classname == "weapon_supershotgun")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(54096, "weapon_supershotgun")))
		{
			// thisp = get_weapon_priority(WID_SUPER_SHOTGUN);
			thisp = qc::get_weapon_priority(5.0f);
			// else if(thing.model == "progs/armor.mdl")
		}
		else if (QCPP_SEQ(E(thing)->model, QSTR(53922, "progs/armor.mdl")))
		{
			// if(self.armorvalue < 200)
			if (E(G->self)->armorvalue < 200.0f)
			{
				// if(self.armorvalue <= 50)
				if (E(G->self)->armorvalue <= 50.0f)
				{
					// thisp = 60;
					thisp = 60.0f;
					// else if(self.armorvalue <= 100 && thing.classname != ITEM_NAME_ARMOR1)
				}
				else
				{
					t0 = E(G->self)->armorvalue <= 100.0f;
					if (QI(t0))
					{
						t1 = QCPP_SNE(E(thing)->classname, G->ITEM_NAME_ARMOR1_);
					}
					if (t0 && t1)
					{
						// thisp = 55;
						thisp = 55.0f;
						// else if(self.armorvalue <= 150 && thing.classname == ITEM_NAME_ARMORINV)
					}
					else
					{
						t0 = E(G->self)->armorvalue <= 150.0f;
						if (QI(t0))
						{
							t1 = QCPP_SEQ(E(thing)->classname, G->ITEM_NAME_ARMORINV_);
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
		else if (QCPP_SEQ(E(thing)->model, QSTR(54033, "progs/backpack.mdl")))
		{
			// thisp = 45;
			thisp = 45.0f;
			// else if(thing.classname == "item_artifact_envirosuit")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(53999, "item_artifact_envirosuit")))
		{
			// thisp = 30;
			thisp = 30.0f;
		}
		// else if((thing.flags & FL_MONSTER) && thing.health > 0)
	}
	else
	{
		t0 = (float)((int)E(thing)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(thing)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// thisp = 45;
			thisp = 45.0f;
			// else if(thing.classname == "player")
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(53483, "player")))
		{
			// if(thing.health > 0)
			if (E(thing)->health > 0.0f)
			{
				// if(thing == self)
				if (thing == G->self)
				{
					// return 0;
					return QRET(0.0f);
				}
				// if(VR_ItemUtil_EntHasItem(thing, IID_INVISIBILITY)) //FIXME
				t0 = qc::VR_ItemUtil_EntHasItem(thing, G->AID_PLASMA_) != 0.0f;
				if (QI(t0))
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
						if (!QCPP_SEQ(E(E(thing)->target1)->classname, QSTR(53483, "player"))) goto s433516;
						// if(!thing.target1.ishuman)
						if (QI(E(E(thing)->target1)->ishuman)) goto s433516;
						// return 0;
						return QRET(0.0f);
					}
					// else if(teamplay && thing.team == self.team)
					t0 = G->teamplay != 0.0f;
					if (QI(t0))
					{
						t1 = E(G->self)->team;
						t0 = E(thing)->team == t1;
					}
					if (G->teamplay && t0)
					{
						// thisp = 100;
						thisp = 100.0f;
						// if(thing.target1.classname == "player")
						if (!QCPP_SEQ(E(E(thing)->target1)->classname, QSTR(53483, "player"))) goto s433516;
						// return 0;
						return QRET(0.0f);
					}
					// else thisp = 30;
					thisp = 30.0f;
					// else if(thing.classname == "waypoint")
				}
			}
		}
		else if (QCPP_SEQ(E(thing)->classname, QSTR(64006, "waypoint")))
		{
			// if(thing.b_aiflags & AI_SNIPER)
			if ((float)((int)E(thing)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				// thisp = 45; //~ ai fix
				thisp = 45.0f;
				// else if(thing.b_aiflags & AI_AMBUSH)
			}
			else if ((float)((int)E(thing)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				// thisp = 30;
				thisp = 30.0f;
			}
			// if(!isThrownWeapon &&
		}
	}
s433516:
	t0 = !isThrownWeapon;
	if (QI(t0))
	{
		// pointcontents(thing.origin) < -3)
		t1 = QBUILTINF(qb::pointcontents, E(thing)->origin) < -3.0f;
	}
	if (t0 && t1)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(thisp)
	if (thisp != 0.0f)
	{
		// if(thing.current_way)
		if (E(thing)->current_way)
		{
			// if(thing.current_way.items == -1)
			if (E(E(thing)->current_way)->items == -1.0f)
			{
				// return 0;
				return QRET(0.0f);
			}
			// thisp = thisp + (13000 - thing.current_way.items) * 0.05;
			thisp = thisp + ((13000.0f - E(E(thing)->current_way)->items) * 0.0500000007f);
			// return thisp;
			return QRET(thisp);
		}
		// else if(isThrownWeapon &&
		t0 = isThrownWeapon != 0.0f;
		if (QI(t0))
		{
			// vlen(self.origin - thing.origin) < 150) // bots snatch nearby weapons
			t0 = qbi::vlen(E(G->self)->origin - E(thing)->origin) < 150.0f;
		}
		if (isThrownWeapon && t0)
		{
			// sound(self, VRGetGunChannel(cVR_MainHand), "forcegrab.wav", 0.75, ATTN_NORM);
			qc::sound(G->self, 1.0f, QSTR(54190, "forcegrab.wav"), 0.75f, G->TRUE_);
			// &self.weapon, &self.weaponflags);
			t0 = QF(QCPP_ADDRESS(G->self, fld::weapon, 433554));
			t1 = QF(QCPP_ADDRESS(G->self, fld::weaponflags, 433555));
			qc::wpnthrow_handtouch_impl(G->TRUE_, thing, G->self, QI(t0), QI(t1));
			// thisp = 0;
			thisp = 0.0f;
		}
		// return thisp;
	}
	return QRET(thisp);
}

// frikbot/bot_ai.qc:825
void bot_look_for_crap (float scope)
{
	QCPP_ENTERF(9563, 2);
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
	t0 = qbi::cvar_hget(G->cvarh_vr_verbosebots) != 0.0f;
	if (QI(t0))
	{
		// bprint("bot_look_for_crap(");
		QBUILTIN(qb::bprint, QSTR(64036, "bot_look_for_crap("));
		// bprint(ftos(scope));
		QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, scope));
		// bprint(") [radius: ");
		QBUILTIN(qb::bprint, QSTR(64037, ") [radius: "));
		// bprint(ftos(radius));
		QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, radius));
		// bprint("]\n");
		QBUILTIN(qb::bprint, QSTR(64038, "]\n"));
	}
	// entity best = NULLENT;
	best = G->world;
	// entity foe = findradius(self.origin, radius);
	foe = QBUILTINI(qb::findradius, E(G->self)->origin, radius);
	// float bestp = 1;
	bestp = 1.0f;
	// while(foe)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!foe) break;
		// float thatp = priority_for_thing(foe);
		thatp = qc::priority_for_thing(foe);
		// if(cvar_hget(cvarh_vr_verbosebots))
		t0 = qbi::cvar_hget(G->cvarh_vr_verbosebots) != 0.0f;
		if (QI(t0))
		{
			// bprint(" -> ");
			QBUILTIN(qb::bprint, QSTR(64039, " -> "));
			// bprint(ftos(thatp));
			QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, thatp));
			// bprint("\n\n");
			QBUILTIN(qb::bprint, QSTR(55727, "\n\n"));
		}
		// if(thatp && !scope)
		if (thatp && (!scope))
		{
			// if(!sisible(foe))
			t0 = qc::sisible(foe);
			if (!QI(t0))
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
			dist = qbi::vlen(E(G->self)->origin - E(foe)->origin);
		}
		// foe = foe.chain;
		foe = E(foe)->chain;
	}
	// }
	// if(best == world)
	if (best == G->world)
	{
		// if(cvar_hget(cvarh_vr_verbosebots))
		t0 = qbi::cvar_hget(G->cvarh_vr_verbosebots) != 0.0f;
		if (QI(t0))
		{
			// bprint("found nothing (best == world)\n");
			QBUILTIN(qb::bprint, QSTR(64040, "found nothing (best == world)\n"));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!target_onstack(best))
	t0 = qc::target_onstack(best);
	if (!QI(t0))
	{
		// target_add(best);
		qc::target_add(best);
		// if(cvar_hget(cvarh_vr_verbosebots))
		t0 = qbi::cvar_hget(G->cvarh_vr_verbosebots) != 0.0f;
		if (QI(t0))
		{
			// bprint("added best:");
			QBUILTIN(qb::bprint, QSTR(64041, "added best:"));
			// bprint(best.netname);
			QBUILTIN(qb::bprint, QF(E(best)->netname));
			// bprint("\n");
			QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		}
		// if(scope)
		if (scope != 0.0f)
		{
			// bot_get_path(best, FALSE);
			qc::bot_get_path(best, G->cVR_OffHand);
			// self.b_aiflags = self.b_aiflags | AI_WAIT;
			QSETF(G->self, fld::b_aiflags, 433661, (float)((int)E(G->self)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:922
void bot_angle_set ()
{
	QCPP_ENTERF(9564, 2);
	float levels, h;
	int t3 = I(86474); // (read before written on a path: the VM's slot)
	int t2;
	glm::vec3 view, view_77504, v0;
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// if(self.enemy.items & 524288)
		if ((float)((int)E(E(G->self)->enemy)->items & (int)524288.0f) != 0.0f)
		{
			// if(random() > 0.01)
			t2 = QI(qbi::random() > 0.00999999978f);
			if (t2)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// if(self.missile_speed == 0)
		}
		if (E(G->self)->missile_speed == 0.0f)
		{
			// self.missile_speed = 10000;
			QSETF(G->self, fld::missile_speed, 433678, 10000.0f);
		}
		// if(self.enemy.solid == SOLID_BSP)
		if (E(E(G->self)->enemy)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// view = (((self.enemy.absmin + self.enemy.absmax) * 0.5) - self.origin);
			v0 = E(E(G->self)->enemy)->absmin;
			v0 = (v0 + E(E(G->self)->enemy)->absmax) * 0.5f;
			view = v0 - E(G->self)->origin;
			// else
			// float levels = 3;
		}
		else
		{
			levels = 3.0f;
			// view = self.enemy.origin;
			view = E(E(G->self)->enemy)->origin;
			// while(levels)
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(levels != 0.0f)) break;
				// float h = vlen(view - self.origin) / self.missile_speed;
				h = qbi::vlen(view - E(G->self)->origin) / E(G->self)->missile_speed;
				// if(self.enemy.flags & FL_ONGROUND)
				if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_ONGROUND_) != 0.0f)
				{
					// view = self.enemy.velocity * h + '0 0 -20';
					view = (E(E(G->self)->enemy)->velocity * h) + glm::vec3(0.0f, 0.0f, -20.0f);
					// else
					// view = (self.enemy.velocity - (sv_gravity * '0 0 1') * h) * h;
				}
				else
				{
					view = (E(E(G->self)->enemy)->velocity - ((G->sv_gravity * glm::vec3(0.0f, 0.0f, 1.0f)) * h)) * h;
					// view = self.enemy.origin + view;
				}
				view = E(E(G->self)->enemy)->origin + view;
				// traceline(self.enemy.origin, view, FALSE, self);
				QBUILTIN(qb::traceline, E(E(G->self)->enemy)->origin, view, G->cVR_OffHand, G->self);
				// view = trace_endpos;
				view = G->trace_endpos;
				// levels = levels - 1;
				levels = levels - 1.0f;
			}
			// }
			// view = normalize(view - self.origin);
			view = qbi::normalize(view - E(G->self)->origin);
			// view = vectoangles(view);
		}
		view = QBUILTINV(qb::vectoangles, view);
		// view_x = view_x * -1;
		view.x = view.x * -1.0f;
		// self.b_angle = view;
		QSETV3(G->self, fld::b_angle_x, 433739, view);
		// else if(self.target1)
	}
	else if (E(G->self)->target1)
	{
		// vector view = realorigin(self.target1);
		view_77504 = qc::realorigin(QI(QF(E(G->self)->target1)));
		// if(self.target1.flags & FL_ITEM)
		if ((float)((int)E(E(G->self)->target1)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// view = view + '0 0 48';
			view_77504 = view_77504 + glm::vec3(0.0f, 0.0f, 48.0f);
		}
		// view = view - (self.origin + self.view_ofs);
		view_77504 = view_77504 - (E(G->self)->origin + E(G->self)->view_ofs);
		// view = vectoangles(view);
		view_77504 = QBUILTINV(qb::vectoangles, view_77504);
		// view_x = view_x * -1;
		view_77504.x = view_77504.x * -1.0f;
		// self.b_angle = view;
		QSETV3(G->self, fld::b_angle_x, 433761, view_77504);
		// else
		// self.b_angle_x = 0;
	}
	else
	{
		QSETF(G->self, fld::b_angle_x, 433764, 0.0f);
		// if(self.b_skill == 3)
	}
	if (E(G->self)->b_skill == 3.0f)
	{
		// self.keys = self.keys & 63;
		QSETF(G->self, fld::keys, 433771, (float)((int)E(G->self)->keys & (int)63.0f));
		// self.v_angle = self.b_angle;
		QSETV3(G->self, fld::v_angle_x, 433774, E(G->self)->b_angle);
		// while (self.v_angle_x < -180)
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->v_angle.x < -180.0f)) break;
			// self.v_angle_x = self.v_angle_x + 360;
			QSETF(G->self, fld::v_angle_x, 433781, E(G->self)->v_angle.x + 360.0f);
		}
		// while (self.v_angle_x > 180)
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->v_angle.x > 180.0f)) goto s433882;
			// self.v_angle_x = self.v_angle_x - 360;
			QSETF(G->self, fld::v_angle_x, 433789, E(G->self)->v_angle.x - 360.0f);
		}
	}
	// else if((self.enemy == world || self.enemy.movetype == MOVETYPE_PUSH) && self.target1.classname != "player")
	t2 = QI(E(G->self)->enemy == G->world);
	if (!t2)
	{
		t3 = QI(E(E(G->self)->enemy)->movetype == G->AID_PLASMA_);
	}
	t2 = QI(QF(t2) || QF(t3));
	if (t2)
	{
		t3 = QI(QCPP_SNE(E(E(G->self)->target1)->classname, QSTR(53483, "player")));
	}
	if (QF(t2) && QF(t3))
	{
		// self.keys = self.keys & 63;
		QSETF(G->self, fld::keys, 433808, (float)((int)E(G->self)->keys & (int)63.0f));
		// self.v_angle = self.b_angle;
		QSETV3(G->self, fld::v_angle_x, 433811, E(G->self)->b_angle);
		// while (self.v_angle_x < -180)
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->v_angle.x < -180.0f)) break;
			// self.v_angle_x = self.v_angle_x + 360;
			QSETF(G->self, fld::v_angle_x, 433818, E(G->self)->v_angle.x + 360.0f);
		}
		// while (self.v_angle_x > 180)
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->v_angle.x > 180.0f)) goto s433882;
			// self.v_angle_x = self.v_angle_x - 360;
			QSETF(G->self, fld::v_angle_x, 433826, E(G->self)->v_angle.x - 360.0f);
		}
	}
	// else if(self.b_skill < 2) // skill 2 handled in bot_phys
	if (E(G->self)->b_skill < 2.0f)
	{
		// if(self.b_angle_x > 180)
		if (E(G->self)->b_angle.x > 180.0f)
		{
			// self.b_angle_x = self.b_angle_x - 360;
			QSETF(G->self, fld::b_angle_x, 433838, E(G->self)->b_angle.x - 360.0f);
		}
		// self.keys = self.keys & 63;
		QSETF(G->self, fld::keys, 433842, (float)((int)E(G->self)->keys & (int)63.0f));
		// if(angcomp(self.b_angle_y, self.v_angle_y) > 10)
		t2 = QI(qc::angcomp(E(G->self)->b_angle.y, E(G->self)->v_angle.y) > 10.0f);
		if (t2)
		{
			// self.keys = self.keys | KEY_LOOKLEFT;
			QSETF(G->self, fld::keys, 433851, (float)((int)E(G->self)->keys | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
			// else if(angcomp(self.b_angle_y, self.v_angle_y) < -10)
		}
		else
		{
			t2 = QI(qc::angcomp(E(G->self)->b_angle.y, E(G->self)->v_angle.y) < -10.0f);
			if (t2)
			{
				// self.keys = self.keys | KEY_LOOKRIGHT;
				QSETF(G->self, fld::keys, 433861, (float)((int)E(G->self)->keys | (int)G->FL_ONGROUND_));
			}
			// if(angcomp(self.b_angle_x, self.v_angle_x) < -10)
		}
		t2 = QI(qc::angcomp(E(G->self)->b_angle.x, E(G->self)->v_angle.x) < -10.0f);
		if (t2)
		{
			// self.keys = self.keys | KEY_LOOKUP;
			QSETF(G->self, fld::keys, 433870, (float)((int)E(G->self)->keys | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// };
			QCPP_LEAVE(); return;
		}
		// else if(angcomp(self.b_angle_x, self.v_angle_x) > 10)
		t2 = QI(qc::angcomp(E(G->self)->b_angle.x, E(G->self)->v_angle.x) > 10.0f);
		if (t2)
		{
			// self.keys = self.keys | KEY_LOOKDOWN;
			QSETF(G->self, fld::keys, 433880, (float)((int)E(G->self)->keys | (int)G->VR_HANDGUARD_MAIN_));
		}
		// };
	}
s433882:
	QCPP_LEAVE(); return;
}

// frikbot/bot_ai.qc:1038
void BotAI ()
{
	QCPP_ENTERF(9565, 3);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if(self.health < 1)
	if (E(G->self)->health < 1.0f)
	{
		// self.button0 = floor(random() * 2);
		F(OFS_RETURN) = qbi::floor(qbi::random() * 2.0f);
		QSETF(G->self, fld::button0, 433889, F(OFS_RETURN));
		// self.button2 = 0;
		QSETF(G->self, fld::button2, 433891, 0.0f);
		// self.keys = 0;
		QSETF(G->self, fld::keys, 433893, 0.0f);
		// self.b_aiflags = 0;
		QSETF(G->self, fld::b_aiflags, 433895, 0.0f);
		// ClearMyRoute();
		qc::ClearMyRoute();
		// self.target1 = self.target2 = self.target3 = self.target4 = self.enemy = world;
		QSETI(G->self, fld::enemy, 433898, G->world);
		QSETI(G->self, fld::target4, 433900, G->world);
		QSETI(G->self, fld::target3, 433902, G->world);
		QSETI(G->self, fld::target2, 433904, G->world);
		QSETI(G->self, fld::target1, 433906, G->world);
		// self.last_way = world;
		QSETI(G->self, fld::last_way, 433908, G->world);
		// self.vr_botnav = self.vr_botnav_foe = world; // QVR (vr_bot_navmesh)
		QSETI(G->self, fld::vr_botnav_foe, 433910, G->world);
		QSETI(G->self, fld::vr_botnav, 433912, G->world);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(cvar_hget(cvarh_vr_bot_freeze))
	t0 = qbi::cvar_hget(G->cvarh_vr_bot_freeze) != 0.0f;
	if (QI(t0))
	{
		// self.button0 = self.button2 = 0;
		QSETF(G->self, fld::button2, 433919, 0.0f);
		QSETF(G->self, fld::button0, 433921, 0.0f);
		// self.keys = 0;
		QSETF(G->self, fld::keys, 433923, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.b_skill < 2)
	if (E(G->self)->b_skill < 2.0f)
	{
		// if(self.ai_time > time)
		if (E(G->self)->ai_time > G->time)
		{
			// BotShaft(); // QVR: each frame, not only each AI frame: its keys stay on between (vr_shaft, bot_nav.qc)
			qc::BotShaft();
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ai_time = time + 0.05;
		QSETF(G->self, fld::ai_time, 433935, G->time + 0.0500000007f);
		// if(bot_count > 0)
		if (G->bot_count > 0.0f)
		{
			// if((time - stagger_think) < (0.1 / bot_count))
			t1 = QI(0.100000001f / G->bot_count);
			if ((G->time - G->stagger_think) < QF(t1))
			{
				// self.ai_time = self.ai_time + 0.1 / (2 * bot_count);
				t0 = E(G->self)->ai_time + (0.100000001f / (2.0f * G->bot_count));
				t1 = QCPP_ADDRESS(G->self, fld::ai_time, 433947);
				QCPP_STOREP(t1, QI(t0));
			}
			// else
			// return;
		}
		else
		{
			QCPP_LEAVE(); return;
			// if(self.view_ofs == '0 0 0')
		}
	}
	if (qveq(E(G->self)->view_ofs, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// bot_start_topic(7);
		qc::bot_start_topic(7.0f);
	}
	// stagger_think = time;
	G->stagger_think = G->time;
	// self.button2 = 0;
	QSETF(G->self, fld::button2, 433957, 0.0f);
	// self.button0 = 0;
	QSETF(G->self, fld::button0, 433959, 0.0f);
	// self.button3 = 0; // QVR: its off hand's trigger (bot_shoot: a gun its off hand took)
	QSETF(G->self, fld::button3, 433961, 0.0f);
	// bot_clips_to_ammo(); // QVR: a loaded gun it took fires its rounds (a bot never reloads)
	qc::bot_clips_to_ammo();
	// if(!W_CheckNoAmmo(cVR_MainHand) && random() > 0.3)
	t0 = !qc::W_CheckNoAmmo(G->TRUE_);
	if (QI(t0))
	{
		t1 = QI(qbi::random() > 0.300000012f);
	}
	if (t0 && QF(t1))
	{
		// bot_weapon_switch(1);
		qc::bot_weapon_switch(1.0f);
	}
	// BotNav_Note(); // QVR: the player in sight noted (vr_bot_navmesh, bot_nav.qc)
	qc::BotNav_Note();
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
				qc::bot_look_for_crap(G->TRUE_);
			}
			// self.b_aiflags = 0;
		}
		QSETF(G->self, fld::b_aiflags, 433983, 0.0f);
		// self.keys = 0;
		QSETF(G->self, fld::keys, 433985, 0.0f);
		// else if(BotNav_Step())
	}
	else
	{
		t0 = qc::BotNav_Step() != 0.0f;
		if (QI(t0))
		{
			// else if(self.target1)
		}
		else if (E(G->self)->target1)
		{
			// frik_movetogoal();
			qc::frik_movetogoal();
			// bot_path();
			qc::bot_path();
			// else
			// if(waypoint_mode < WM_EDITOR)
		}
		else if (G->waypoint_mode < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.route_failed)
			if (E(G->self)->route_failed != 0.0f)
			{
				// if(waypoint_mode == WM_DYNAMIC)
				if (G->waypoint_mode == G->TRUE_)
				{
					// frik_bot_roam();
					qc::frik_bot_roam();
					// else
					// self.keys = 0;
				}
				else
				{
					QSETF(G->self, fld::keys, 434006, 0.0f);
					// self.route_failed = 0;
				}
				QSETF(G->self, fld::route_failed, 434008, 0.0f);
				// else if(!begin_route())
			}
			else
			{
				t0 = qc::begin_route();
				if (!QI(t0))
				{
					// if(!BotNav_Look()) // QVR: no waypoint near: a goal the navmesh reaches (vr_bot_navmesh)
					t0 = qc::BotNav_Look();
					if (!QI(t0))
					{
						// bot_look_for_crap(FALSE);
						qc::bot_look_for_crap(G->cVR_OffHand);
					}
					// self.keys = 0;
					QSETF(G->self, fld::keys, 434019, 0.0f);
				}
				// else
				// self.b_aiflags = AI_WAIT;
			}
		}
		else
		{
			QSETF(G->self, fld::b_aiflags, 434022, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.keys = 0;
			QSETF(G->self, fld::keys, 434024, 0.0f);
			// bot_angle_set();
		}
	}
	qc::bot_angle_set();
	// if(self.weapon == WID_FIST)
	if (E(G->self)->weapon == 0.0f)
	{
		// bot_weapon_switch(-1);
		qc::bot_weapon_switch(-1.0f);
	}
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// bot_fight_style();
		qc::bot_fight_style();
		// else if(random() < 0.2)
	}
	else
	{
		t0 = qbi::random() < 0.200000003f;
		if (QI(t0))
		{
			// if(random() < 0.2)
			t0 = qbi::random() < 0.200000003f;
			if (QI(t0))
			{
				// bot_weapon_switch(-1);
				qc::bot_weapon_switch(-1.0f);
			}
			// bot_dodge_stuff();
		}
	}
	qc::bot_dodge_stuff();
	// bot_offhand_ai(); // QVR: its off hand punches, takes what lies near, a player's weapon (bot_fight.qc, MP B11 part 4)
	qc::bot_offhand_ai();
	// if(self.waterlevel > 2)
	if (E(G->self)->waterlevel > 2.0f)
	{
		// if(time > (self.air_finished - 2))
		if (G->time > (E(G->self)->air_finished - 2.0f))
		{
			// traceline (self.origin, self.origin + '0 0 6800', TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 6800.0f), G->TRUE_, G->self);
			// if(trace_inopen)
			if (G->trace_inopen != 0.0f)
			{
				// self.keys = KEY_MOVEUP;
				QSETF(G->self, fld::keys, 434062, G->TRUE_);
				// self.button2 = TRUE; // swim!
				QSETF(G->self, fld::button2, 434064, G->TRUE_);
				// return; // skip ai flags for now - this is life or death
				QCPP_LEAVE(); return;
			}
			// if(self.b_aiflags)
		}
	}
	if (E(G->self)->b_aiflags != 0.0f)
	{
		// bot_handle_ai();
		qc::bot_handle_ai();
		// else
		// bot_chat(); // don't want chat to screw him up if he's rjing or something
	}
	else
	{
		qc::bot_chat();
		// BotShaft(); // QVR: out of a raised lift's shaft, or waiting at its edge (vr_shaft, bot_nav.qc)
	}
	qc::BotShaft();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void target_onstack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::target_onstack (I(OFS_PARM0));
}
void target_add ()
{
	float *const qg = qcvm->globals;
	qc::target_add (I(OFS_PARM0));
	QCPP_DONEG();
}
void target_drop ()
{
	float *const qg = qcvm->globals;
	qc::target_drop (I(OFS_PARM0));
	QCPP_DONEG();
}
void bot_lost ()
{
	float *const qg = qcvm->globals;
	qc::bot_lost (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void bot_check_lost ()
{
	float *const qg = qcvm->globals;
	qc::bot_check_lost (I(OFS_PARM0));
	QCPP_DONEG();
}
void bot_handle_ai ()
{
	float *const qg = qcvm->globals;
	qc::bot_handle_ai ();
	QCPP_DONEG();
}
void bot_path ()
{
	float *const qg = qcvm->globals;
	qc::bot_path ();
	QCPP_DONEG();
}
void get_weapon_priority ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::get_weapon_priority (F(OFS_PARM0));
}
void priority_for_thing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::priority_for_thing (I(OFS_PARM0));
}
void bot_look_for_crap ()
{
	float *const qg = qcvm->globals;
	qc::bot_look_for_crap (F(OFS_PARM0));
	QCPP_DONEG();
}
void bot_angle_set ()
{
	float *const qg = qcvm->globals;
	qc::bot_angle_set ();
	QCPP_DONEG();
}
void BotAI ()
{
	float *const qg = qcvm->globals;
	qc::BotAI ();
	QCPP_DONEG();
}
} // namespace qct
