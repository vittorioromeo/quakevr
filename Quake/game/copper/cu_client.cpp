// cu_client.cpp -- the game code of QuakeC's copper/cu_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_player.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int items = 58;
constexpr int health = 48;
constexpr int armorvalue = 82;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int armortype = 81;
constexpr int worldtype = 458;
constexpr int cu_lifetime_finished = 4342;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int cu_nextmovesound = 4306;
constexpr int classname = 28;
constexpr int max_health = 79;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int cu_show_hostile = 4307;
constexpr int flags = 76;
constexpr int cu_customflags = 4335;
constexpr int cu_air_finished = 4309;
constexpr int dmg = 518;
constexpr int cu_super_damage_finished = 4303;
constexpr int cu_radsuit_finished = 4305;
constexpr int cu_invisible_finished = 4300;
constexpr int cu_notrace = 4343;
constexpr int cu_invincible_finished = 4297;
constexpr int cu_invincible_time = 4295;
constexpr int effects = 32;
constexpr int enemy = 75;
constexpr int cu_attack_finished = 4290;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_die = 4287;
constexpr int deadflag = 61;
constexpr int pausetime = 515;
constexpr int dmg_take = 92;
constexpr int dmg_save = 93;
constexpr int dmg_inflictor = 94;
constexpr int velocity = 16;
constexpr int origin = 10;
constexpr int angles = 19;
constexpr int v_angle = 70;
constexpr int fixangle = 69;
constexpr int cu_fog_sky = 4321;
constexpr int view_ofs = 62;
constexpr int map = 457;
constexpr int cu_healthtime = 4311;
constexpr int impulse = 68;
constexpr int wait = 511;
constexpr int modelindex = 0;
constexpr int velocity_z = 18;
constexpr int button2 = 67;
constexpr int waterlevel = 83;
constexpr int watertype = 84;
constexpr int cu_pain_finished = 4291;
constexpr int cu_dmgtime = 4336;
constexpr int movedir = 96;
constexpr int teleport_time = 80;
constexpr int cu_invisible_time = 4298;
constexpr int cu_invisible_sound = 4299;
constexpr int frame = 30;
constexpr int cu_super_time = 4301;
constexpr int cu_rad_time = 4304;
constexpr int frags = 49;
constexpr int mangle = 497;
constexpr int cu_svflags = 4308;
constexpr int style = 461;
constexpr int use = 43;
constexpr int cu_lock = 4348;
} // namespace fld
namespace qb
{
constexpr int nextent = 41;
constexpr int ftos = 23;
constexpr int bprint = 21;
constexpr int spawn = 13;
constexpr int find = 17;
constexpr int error = 9;
constexpr int cvar = 38;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int pointcontents = 36;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int cu_centerprint2 = 21735;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_client.qc:15
void cu_SetChangeParms ()
{
	QCPP_ENTERF(22148, 2);
	float t0, t1;
	int cu_pl;
	// if(cu_reset_flag)
	if (G->cu_reset_flag != 0.0f)
	{
		// setspawnparms(self);
		qc::setspawnparms(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// cu_SetNewParms ();
		qc::cu_SetNewParms();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.items = self.items - (self.items & (
	// ) );
	t0 = E(G->self)->items - (float)((int)E(G->self)->items & (int)8257536.0f);
	t1 = QF(QCPP_ADDRESS(G->self, fld::items, 795394));
	QCPP_STOREP(QI(t1), QI(t0));
	// if (coop == 1)
	if (G->coop == 1.0f)
	{
		// cu_pl = nextent(world);
		cu_pl = QBUILTINI(qb::nextent, G->world);
		// while (cu_pl.flags & cu_FL_CLIENT)
		for (;;)
		{
			QCPP_LOOP(4);
			if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
			// self.items |= cu_pl.items & cu_IT_WEAPONS;
			t0 = (float)((int)E(G->self)->items | (int)(float)((int)E(cu_pl)->items & (int)G->cu_IT_WEAPONS));
			t1 = QF(QCPP_ADDRESS(G->self, fld::items, 795409));
			QCPP_STOREP(QI(t1), QI(t0));
			// cu_pl = nextent(cu_pl);
			cu_pl = QBUILTINI(qb::nextent, cu_pl);
		}
		// }
	}
	// self.health = cu_min(self.health, self.max_health);
	F(OFS_RETURN) = qc::cu_min(E(G->self)->health, E(G->self)->max_health);
	QSETF(G->self, fld::health, 795418, F(OFS_RETURN));
	// if (cu_skill == 3) // nightmare players get just enough not to crater
	if (G->cu_skill == 3.0f)
	{
		// self.health = cu_max(self.health, 10);
		F(OFS_RETURN) = qc::cu_max(E(G->self)->health, 10.0f);
		QSETF(G->self, fld::health, 795425, F(OFS_RETURN));
		// else
		// self.health = cu_max(self.health, 50);
	}
	else
	{
		F(OFS_RETURN) = qc::cu_max(E(G->self)->health, 50.0f);
		QSETF(G->self, fld::health, 795431, F(OFS_RETURN));
		// parm1 = self.items;
	}
	G->parm1 = E(G->self)->items;
	// parm2 = self.health;
	G->parm2 = E(G->self)->health;
	// parm3 = self.armorvalue;
	G->parm3 = E(G->self)->armorvalue;
	// if (cu_skill < 2 && self.ammo_shells < 25 && self.ammo_nails < 50)
	t0 = G->cu_skill < 2.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->ammo_shells < 25.0f;
	}
	if ((t0 && t1) && E(G->self)->ammo_nails < 50.0f)
	{
		// parm4 = cu_max(self.ammo_shells, floor((50 - self.ammo_nails) / 2));
		F(OFS_RETURN) = qbi::floor((50.0f - E(G->self)->ammo_nails) / 2.0f);
		G->parm4 = qc::cu_max(E(G->self)->ammo_shells, F(OFS_RETURN));
		// else
		// parm4 = self.ammo_shells;
	}
	else
	{
		G->parm4 = E(G->self)->ammo_shells;
		// parm5 = self.ammo_nails;
	}
	G->parm5 = E(G->self)->ammo_nails;
	// parm6 = self.ammo_rockets;
	G->parm6 = E(G->self)->ammo_rockets;
	// parm7 = self.ammo_cells;
	G->parm7 = E(G->self)->ammo_cells;
	// parm8 = self.weapon;
	G->parm8 = E(G->self)->weapon;
	// parm9 = self.armortype;
	G->parm9 = E(G->self)->armortype;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:76
void cu_SetNewParms ()
{
	QCPP_ENTERF(22149, 10);
	// parm1 = cu_IT_SHOTGUN | cu_IT_AXE;
	G->parm1 = 4097.0f;
	// parm2 = 100;
	G->parm2 = 100.0f;
	// parm4 = 25;
	G->parm4 = 25.0f;
	// parm8 = cu_IT_SHOTGUN;
	G->parm8 = G->TRUE_;
	// parm3 = 0;
	G->parm3 = 0.0f;
	// parm5 = 0;
	G->parm5 = 0.0f;
	// parm6 = 0;
	G->parm6 = 0.0f;
	// parm7 = 0;
	G->parm7 = 0.0f;
	// parm9 = 0;
	G->parm9 = 0.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:93
void cu_SetCoopParms ()
{
	QCPP_ENTERF(22150, 6);
	// parm1 = self.items & cu_IT_WEAPONS;
	G->parm1 = (float)((int)E(G->self)->items & (int)G->cu_IT_WEAPONS);
	// parm2 = 100;
	G->parm2 = 100.0f;
	// parm4 = cu_max(25,self.ammo_shells);
	G->parm4 = qc::cu_max(25.0f, E(G->self)->ammo_shells);
	// if (parm1 & cu_IT_SUPER_SHOTGUN)
	if ((float)((int)G->parm1 & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// parm8 = cu_IT_SUPER_SHOTGUN;
		G->parm8 = G->VR_ATT_DAGGER_;
		// else
		// parm8 = cu_IT_SHOTGUN;
	}
	else
	{
		G->parm8 = G->TRUE_;
		// parm3 = 0;
	}
	G->parm3 = 0.0f;
	// parm5 = self.ammo_nails;
	G->parm5 = E(G->self)->ammo_nails;
	// parm6 = 0;
	G->parm6 = 0.0f;
	// parm7 = 0;
	G->parm7 = 0.0f;
	// parm9 = 0;
	G->parm9 = 0.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:111
void cu_DecodeLevelParms ()
{
	QCPP_ENTERF(22151, 3);
	int t0;
	// if (world.model == "maps/start.bsp")
	if (QCPP_SEQ(E(G->world)->model, QSTR(53881, "maps/start.bsp")))
	{
		// cu_SetNewParms ();  // take away all stuff on starting new episode
		qc::cu_SetNewParms();
	}
	// self.items = parm1;
	QSETF(G->self, fld::items, 795495, G->parm1);
	// self.health = parm2;
	QSETF(G->self, fld::health, 795497, G->parm2);
	// self.armorvalue = parm3;
	QSETF(G->self, fld::armorvalue, 795499, G->parm3);
	// self.ammo_shells = parm4;
	QSETF(G->self, fld::ammo_shells, 795501, G->parm4);
	// self.ammo_nails = parm5;
	QSETF(G->self, fld::ammo_nails, 795503, G->parm5);
	// self.ammo_rockets = parm6;
	QSETF(G->self, fld::ammo_rockets, 795505, G->parm6);
	// self.ammo_cells = parm7;
	QSETF(G->self, fld::ammo_cells, 795507, G->parm7);
	// self.armortype = parm9;
	QSETF(G->self, fld::armortype, 795509, G->parm9);
	// if (!cu_W_Select(parm8))
	t0 = QI(qc::cu_W_Select(G->parm8));
	if (!t0)
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon();
	}
	// cu_armor_set_type(self);
	qc::cu_armor_set_type(G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:135
void cu_autosave (int, int)
{
	QCPP_ENTERF(22152, 1);
	// VR_CU_Autosave(); // QVR: our autosave (vr_copper_bridge.qc), not a save over a named slot
	qc::VR_CU_Autosave();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:165
int cu_get_closest_client ()
{
	QCPP_ENTERF(22153, 4);
	float cu_close, cu_dist;
	int cu_best = I(77371); // (read before written on a path: the VM's slot)
	int cu_next;
	// if (coop == 0 || cu_clients == 1)
	if ((G->coop == 0.0f) || (G->cu_clients == 1.0f))
	{
		// return nextent(world);
		return QRET(QBUILTINI(qb::nextent, G->world));
	}
	// cu_close = cu_A_SHITLOAD;
	cu_close = G->cu_A_SHITLOAD;
	// cu_next = nextent(world);
	cu_next = QBUILTINI(qb::nextent, G->world);
	// while (cu_next.flags & cu_FL_CLIENT)
	for (;;)
	{
		QCPP_LOOP(4);
		if (!((float)((int)E(cu_next)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// cu_dist = vlen(self.origin - cu_next.origin);
		cu_dist = qbi::vlen(E(G->self)->origin - E(cu_next)->origin);
		// if (cu_dist < cu_close)
		if (cu_dist < cu_close)
		{
			// cu_best = cu_next;
			cu_best = cu_next;
			// cu_close = cu_dist;
			cu_close = cu_dist;
		}
		// cu_next = nextent(cu_next);
		cu_next = QBUILTINI(qb::nextent, cu_next);
	}
	// }
	// return cu_best;
	return QRET(cu_best);
}

// copper/cu_client.qc:187
int cu_get_next_client (int cu_start)
{
	QCPP_ENTERF(22154, 2);
	int cu_next;
	// cu_next = nextent(cu_start);
	cu_next = QBUILTINI(qb::nextent, cu_start);
	// if ((cu_next.flags & cu_FL_CLIENT) == 0)
	if ((float)((int)E(cu_next)->flags & (int)G->FL_CLIENT_) == 0.0f)
	{
		// cu_next = nextent(world);
		cu_next = QBUILTINI(qb::nextent, G->world);
	}
	// return cu_next;
	return QRET(cu_next);
}

// copper/cu_client.qc:208
float cu_TransferKeys ()
{
	QCPP_ENTERF(22155, 1);
	float cu_silver, cu_gold, cu_give, t0;
	int cu_recipient;
	// if (!coop) return cu_TRUE;
	if (!QI(G->coop))
	{
		return QRET(G->TRUE_);
	}
	// cu_silver = cu_key_count_silver(self);
	cu_silver = qc::cu_key_count_silver(G->self);
	// cu_gold = cu_key_count_gold(self);
	cu_gold = qc::cu_key_count_gold(G->self);
	// if (!cu_silver && !cu_gold)
	if ((!cu_silver) && (!cu_gold))
	{
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// cu_recipient = cu_get_next_client(self);
	cu_recipient = qc::cu_get_next_client(G->self);
	// while (cu_recipient != self)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(cu_recipient != G->self)) break;
		// if (cu_silver > 0)
		if (cu_silver > 0.0f)
		{
			// cu_give = 16 - cu_key_count_silver(cu_recipient);
			cu_give = 16.0f - qc::cu_key_count_silver(cu_recipient);
			// cu_give = cu_min(cu_give, cu_silver);
			cu_give = qc::cu_min(cu_give, cu_silver);
			// if (cu_give)
			if (cu_give != 0.0f)
			{
				// if (cu_recipient.items & cu_IT_KEY1)
				if ((float)((int)E(cu_recipient)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
				{
					// cu_recipient.worldtype += cu_give;
					QSETF(cu_recipient, fld::worldtype, 795596, E(cu_recipient)->worldtype + cu_give);
					// else
					// cu_recipient.items |= cu_IT_KEY1;
				}
				else
				{
					QSETF(cu_recipient, fld::items, 795601, (float)((int)E(cu_recipient)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
					// cu_recipient.worldtype += cu_give - 1;
					t0 = E(cu_recipient)->worldtype + (cu_give - 1.0f);
					QSETF(cu_recipient, fld::worldtype, 795606, t0);
					// cu_silver -= cu_give;
				}
				cu_silver = cu_silver - cu_give;
				// cu_key_take_silvers(self, cu_give);
				qc::cu_key_take_silvers(G->self, cu_give);
				// sprint(cu_recipient, "You got ");
				qc::sprint(cu_recipient, QSTR(53995, "You got "));
				// if (cu_give > 1)
				if (cu_give > 1.0f)
				{
					// sprint(cu_recipient, ftos(cu_give));
					QBUILTIN(qb::ftos, cu_give);
					qc::sprint(cu_recipient, QI(F(OFS_RETURN)));
					// cu_key_sprint_name(cu_recipient, cu_FALSE);
					qc::cu_key_sprint_name(cu_recipient, G->cVR_OffHand);
					// sprint(cu_recipient, "s");
					qc::sprint(cu_recipient, QSTR(54571, "s"));
					// else
					// sprint(cu_recipient, "the");
				}
				else
				{
					qc::sprint(cu_recipient, QSTR(68194, "the"));
					// cu_key_sprint_name(cu_recipient, cu_FALSE);
					qc::cu_key_sprint_name(cu_recipient, G->cVR_OffHand);
					// sprint(cu_recipient, " from ");
				}
				qc::sprint(cu_recipient, QSTR(75872, " from "));
				// sprint(cu_recipient, self.netname);
				qc::sprint(cu_recipient, QI(QF(E(G->self)->netname)));
				// sprint(cu_recipient, "\n");
				qc::sprint(cu_recipient, QSTR(53510, "\n"));
				// stuffcmd(cu_recipient, "bf\n");
				qc::stuffcmd(cu_recipient, QSTR(53897, "bf\n"));
				// sound (cu_recipient, cu_CHAN_ITEM, cu_key_sound(), 1, cu_ATTN_NORM);
				I(OFS_RETURN) = qc::cu_key_sound();
				qc::sound(cu_recipient, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
			}
			// if (cu_gold > 0)
		}
		if (cu_gold > 0.0f)
		{
			// cu_give = 16 - cu_key_count_gold(cu_recipient);
			cu_give = 16.0f - qc::cu_key_count_gold(cu_recipient);
			// cu_give = cu_min(cu_give, cu_gold);
			cu_give = qc::cu_min(cu_give, cu_gold);
			// if (cu_give)
			if (cu_give != 0.0f)
			{
				// if (cu_recipient.items & cu_IT_KEY2)
				if ((float)((int)E(cu_recipient)->items & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
				{
					// cu_recipient.worldtype += cu_give * 16;
					t0 = E(cu_recipient)->worldtype + (cu_give * 16.0f);
					QSETF(cu_recipient, fld::worldtype, 795672, t0);
					// else
					// cu_recipient.items |= cu_IT_KEY2;
				}
				else
				{
					QSETF(cu_recipient, fld::items, 795677, (float)((int)E(cu_recipient)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
					// cu_recipient.worldtype += (cu_give - 1) * 16;
					t0 = E(cu_recipient)->worldtype + ((cu_give - 1.0f) * 16.0f);
					QSETF(cu_recipient, fld::worldtype, 795683, t0);
					// cu_gold -= cu_give;
				}
				cu_gold = cu_gold - cu_give;
				// cu_key_take_golds(self, cu_give);
				qc::cu_key_take_golds(G->self, cu_give);
				// sprint(cu_recipient, "You got ");
				qc::sprint(cu_recipient, QSTR(53995, "You got "));
				// if (cu_give > 1)
				if (cu_give > 1.0f)
				{
					// sprint(cu_recipient, ftos(cu_give));
					QBUILTIN(qb::ftos, cu_give);
					qc::sprint(cu_recipient, QI(F(OFS_RETURN)));
					// cu_key_sprint_name(cu_recipient, cu_TRUE);
					qc::cu_key_sprint_name(cu_recipient, G->TRUE_);
					// sprint(cu_recipient, "s");
					qc::sprint(cu_recipient, QSTR(54571, "s"));
					// else
					// sprint(cu_recipient, "the");
				}
				else
				{
					qc::sprint(cu_recipient, QSTR(68194, "the"));
					// cu_key_sprint_name(cu_recipient, cu_TRUE);
					qc::cu_key_sprint_name(cu_recipient, G->TRUE_);
					// sprint(cu_recipient, " from ");
				}
				qc::sprint(cu_recipient, QSTR(75872, " from "));
				// sprint(cu_recipient, self.netname);
				qc::sprint(cu_recipient, QI(QF(E(G->self)->netname)));
				// sprint(cu_recipient, "\n");
				qc::sprint(cu_recipient, QSTR(53510, "\n"));
				// stuffcmd(cu_recipient, "bf\n");
				qc::stuffcmd(cu_recipient, QSTR(53897, "bf\n"));
				// sound (cu_recipient, cu_CHAN_ITEM, cu_key_sound(), 1, cu_ATTN_NORM);
				I(OFS_RETURN) = qc::cu_key_sound();
				qc::sound(cu_recipient, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
			}
			// if (!cu_silver && !cu_gold)
		}
		if ((!cu_silver) && (!cu_gold))
		{
			// self.worldtype = 0;
			QSETF(G->self, fld::worldtype, 795735, 0.0f);
			// self.items = cu_not(self.items, cu_IT_KEY1|cu_IT_KEY2);
			F(OFS_RETURN) = qc::cu_not(E(G->self)->items, 393216.0f);
			QSETF(G->self, fld::items, 795740, F(OFS_RETURN));
			// return cu_TRUE;
			return QRET(G->TRUE_);
		}
		// cu_recipient = cu_get_next_client(cu_recipient);
		cu_recipient = qc::cu_get_next_client(cu_recipient);
	}
	// }
	// self.worldtype = cu_silver + cu_gold * 16;
	QSETF(G->self, fld::worldtype, 795749, cu_silver + (cu_gold * 16.0f));
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_client.qc:326
void cu_set_respawn_delay ()
{
	QCPP_ENTERF(22156, 8);
	// self.cu_lifetime_finished = time + 1;
	QSETF(G->self, fld::cu_lifetime_finished, 795753, G->time + 1.0f);
	// if (coop != 1 || cu_gameover || mapname == "start") return;
	if (((G->coop != 1.0f) || G->cu_gameover) || QCPP_SEQ(G->mapname, QSTR(54065, "start")))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_clientsAlive)
	if (G->cu_clientsAlive != 0.0f)
	{
		// bprint ("5 seconds added to respawn delay\n");
		QBUILTIN(qb::bprint, QSTR(75873, "5 seconds added to respawn delay\n"));
		// cu_coop_time = cu_max(time + 6, cu_coop_time + 5);
		G->cu_coop_time = qc::cu_max(G->time + 6.0f, G->cu_coop_time + 5.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// bprint ("All players have died\n");
	QBUILTIN(qb::bprint, QSTR(75874, "All players have died\n"));
	// cu_coop_time = time + 2;
	G->cu_coop_time = G->time + 2.0f;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:345
void cu_clear_respawning_flag_do ()
{
	QCPP_ENTERF(22157, 2);
	// dprint("RESPAWNING flag cleared\n");
	I(OFS_PARM0) = QSTR(75875, "RESPAWNING flag cleared\n");
	QCPP_BUILTIN(795777, 1, 22); // dprint
	// serverflags = cu_not(serverflags, cu_SVFL_RESPAWNING);
	F(OFS_PARM0) = G->serverflags;
	F(OFS_PARM1) = G->QVR_VRBITS0_OFFHAND_PRIMARY_;
	QCPP_CALL(795780, 2, qct::cu_not);
	G->serverflags = F(OFS_RETURN);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(795783, 1, 14); // remove
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:352
void cu_clear_respawning_flag ()
{
	QCPP_ENTERF(22158, 1);
	int cu_e;
	// entity cu_e = spawn();
	cu_e = QBUILTINI(qb::spawn);
	// cu_e.think = cu_clear_respawning_flag_do;
	QSETI(cu_e, fld::think, 795787, G->cu_clear_respawning_flag_do);
	// cu_e.nextthink = 2;
	QSETF(cu_e, fld::nextthink, 795789, 2.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:360
void cu_restart ()
{
	QCPP_ENTERF(22159, 4);
	// serverflags = cu_startingserverflags | cu_SVFL_RESPAWNING; // notify starting autosaves not to autosave
	G->serverflags = (float)((int)G->cu_startingserverflags | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
	// cu_reset_flag = cu_TRUE;   // request a reset to the parms
	G->cu_reset_flag = G->TRUE_;
	// localcmd("changelevel "); // "change" to the same level
	I(OFS_PARM0) = QSTR(75876, "changelevel ");
	QCPP_BUILTIN(795795, 1, 39); // localcmd
	// localcmd(mapname);
	I(OFS_PARM0) = G->mapname;
	QCPP_BUILTIN(795797, 1, 39); // localcmd
	// localcmd("\n");
	I(OFS_PARM0) = QSTR(53510, "\n");
	QCPP_BUILTIN(795799, 1, 39); // localcmd
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:374
void cu_respawn ()
{
	QCPP_ENTERF(22160, 2);
	float t0;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_CopyToBodyQueue (self);
		qc::cu_CopyToBodyQueue(G->self);
		// cu_SetNewParms ();
		qc::cu_SetNewParms();
		// cu_PutClientInServer ();
		qc::cu_PutClientInServer();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (coop)
	if (G->coop != 0.0f)
	{
		// if (coop == 1 && mapname != "start")
		if ((G->coop == 1.0f) && QCPP_SNE(G->mapname, QSTR(54065, "start")))
		{
			// if (cu_gameover)
			if (G->cu_gameover != 0.0f)
			{
				// centerprint(self, "You didn't make it!");
				qc::centerprint(G->self, QSTR(75877, "You didn't make it!"));
				// sound (self, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_STATIC);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (!cu_clientsAlive)
			if (!QI(G->cu_clientsAlive))
			{
				// if (time < cu_coop_time) // timer was bumped by 5 more, wait 2
				if (G->time < G->cu_coop_time)
				{
					// centerprint(self, "Everyone is dead!");
					qc::centerprint(G->self, QSTR(75878, "Everyone is dead!"));
					// sound (self, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_STATIC);
					qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// return;
					QCPP_LEAVE(); return;
				}
				// cu_restart();
				qc::cu_restart();
				// return;
				QCPP_LEAVE(); return;
			}
			// if (time < cu_coop_time)
			if (G->time < G->cu_coop_time)
			{
				// if (self.cu_nextmovesound < time) // don't spam it
				if (E(G->self)->cu_nextmovesound < G->time)
				{
					// self.cu_nextmovesound = time + 1;
					QSETF(G->self, fld::cu_nextmovesound, 795847, G->time + 1.0f);
					// switch(ceil(cu_coop_time - time))
					t0 = qbi::ceil(G->cu_coop_time - G->time);
					goto s795897;
					// centerprint(self, "You can respawn in \b10\b seconds"); break;
s795853:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75879, "You can respawn in .. seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b9\b seconds"); break;
s795857:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75880, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b8\b seconds"); break;
s795861:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75881, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b7\b seconds"); break;
s795865:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75882, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b6\b seconds"); break;
s795869:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75883, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b5\b seconds"); break;
s795873:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75884, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b4\b seconds"); break;
s795877:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75885, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b3\b seconds"); break;
s795881:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75886, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b2\b seconds"); break;
s795885:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75887, "You can respawn in . seconds"));
					goto s795918;
					// centerprint(self, "You can respawn in \b1\b second!"); break;
s795889:
					QCPP_LOOP(3);
					qc::centerprint(G->self, QSTR(75888, "You can respawn in . second!"));
					goto s795918;
					// centerprint(self, "You cannot respawn yet");
					for (;;)
					{
						QCPP_LOOP(3);
						qc::centerprint(G->self, QSTR(75889, "You cannot respawn yet"));
						// }
						break;
						// switch(ceil(cu_coop_time - time))
s795897:
						if (t0 == 10.0f) goto s795853;
						if (t0 == 9.0f) goto s795857;
						if (t0 == 8.0f) goto s795861;
						if (t0 == 7.0f) goto s795865;
						if (t0 == 6.0f) goto s795869;
						if (t0 == 5.0f) goto s795873;
						if (t0 == 4.0f) goto s795877;
						if (t0 == 3.0f) goto s795881;
						if (t0 == 2.0f) goto s795885;
						if (t0 == 1.0f) goto s795889;
					}
					// sound (self, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_STATIC);
s795918:
					qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				// return;
				QCPP_LEAVE(); return;
			}
			// cu_CopyToBodyQueue (self);
		}
		qc::cu_CopyToBodyQueue(G->self);
		// if (coop == 1)
		if (G->coop == 1.0f)
		{
			// cu_bprint2(self.netname, " respawned\n");
			qc::cu_bprint2(QI(QF(E(G->self)->netname)), QSTR(75890, " respawned\n"));
			// cu_SetCoopParms();  // lose ammo, keep weapons
			qc::cu_SetCoopParms();
			// else
			// setspawnparms (self); // old 'respawn however you started the level' rules
		}
		else
		{
			qc::setspawnparms(G->self);
			// cu_PutClientInServer ();
		}
		qc::cu_PutClientInServer();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_restart();
	qc::cu_restart();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:470
int cu_NextCoopStart (int cu_spot)
{
	QCPP_ENTERF(22161, 4);
	int cu_next;
	// cu_next = find(cu_spot, classname, "info_player_coop");
	cu_next = QBUILTINI(qb::find, cu_spot, fld::classname, QSTR(55342, "info_player_coop"));
	// if (cu_next == world)
	if (cu_next == G->world)
	{
		// cu_next = find (world, classname, "info_player_coop");
		cu_next = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
	}
	// return cu_next;
	return QRET(cu_next);
}

// copper/cu_client.qc:486
int cu_SelectSpawnPoint ()
{
	QCPP_ENTERF(22162, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_pcount, t0;
	int cu_spot;
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// cu_spot = cu_lastspawn;
		cu_spot = G->cu_lastspawn;
		// cu_pcount = ceil(random() * 4);
		cu_pcount = qbi::ceil(qbi::random() * 4.0f);
		// while (cu_pcount)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_pcount != 0.0f)) break;
			// cu_pcount--;
			cu_pcount = cu_pcount + -1.0f;
			// cu_spot = find(cu_spot, classname, "info_player_deathmatch");
			cu_spot = QBUILTINI(qb::find, cu_spot, fld::classname, QSTR(56544, "info_player_deathmatch"));
			// if (cu_spot == world)
			if (cu_spot == G->world)
			{
				// cu_spot = find(world, classname, "info_player_deathmatch");
				cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56544, "info_player_deathmatch"));
			}
			// if (cu_spot == world)
			if (!(cu_spot == G->world)) continue;
			// error("This map does not support deathmatch! (no spawn points)\n");
			QBUILTIN(qb::error, QSTR(75891, "This map does not support deathmatch! (no spawn points)\n"));
		}
		// }
		// cu_lastspawn = cu_spot;
		G->cu_lastspawn = cu_spot;
		// return cu_spot;
		return QRET(cu_spot);
	}
	// if (coop)
	if (G->coop != 0.0f)
	{
		// cu_lastspawn = cu_NextCoopStart(cu_lastspawn);
		G->cu_lastspawn = qc::cu_NextCoopStart(G->cu_lastspawn);
		// cu_spot = cu_lastspawn;
		cu_spot = G->cu_lastspawn;
		// if (!cu_teleport_check_for_client(cu_spot))
s795988:
		QCPP_LOOP(2);
		t0 = qc::cu_teleport_check_for_client(cu_spot);
		if (!QI(t0))
		{
			// break;
			// cu_spot = cu_NextCoopStart(cu_spot);
		}
		else
		{
			cu_spot = qc::cu_NextCoopStart(cu_spot);
			// } while (cu_spot != cu_lastspawn && cu_spot != world);
			if ((cu_spot != G->cu_lastspawn) && (cu_spot != G->world)) goto s795988;
			// if (!cu_spot)
		}
		if (!cu_spot)
		{
			// cu_spot = find(world, classname, "info_player_start");
			cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
		}
		// if (!cu_spot)
		if (!cu_spot)
		{
			// error ("SelectSpawnPoint: no info_player_start or info_player_coop on level");
			QBUILTIN(qb::error, QSTR(75892, "SelectSpawnPoint: no info_player_start or info_player_coop o..."));
		}
		// cu_lastspawn = cu_spot;
		G->cu_lastspawn = cu_spot;
		// return cu_lastspawn;
		return QRET(G->cu_lastspawn);
	}
	// cu_spot = find (world, classname, "info_player_start_test");
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(75893, "info_player_start_test"));
	// if (cu_spot)
	if (cu_spot)
	{
		// return cu_spot;
		return QRET(cu_spot);
	}
	// if (serverflags) // return with a rune to start
	if (G->serverflags != 0.0f)
	{
		// cu_spot = world;
		cu_spot = G->world;
		// cu_spot = find (cu_spot, classname, "info_player_start2");
s796021:
		QCPP_LOOP(4);
		cu_spot = QBUILTINI(qb::find, cu_spot, fld::classname, QSTR(56550, "info_player_start2"));
		// if (!cu_spot) break;
		if (!cu_spot)
		{
			// if (cu_spot.style == 1 && ((cu_spot.cu_svflags & serverflags) == cu_spot.cu_svflags))
		}
		else
		{
			t0 = E(cu_spot)->style == 1.0f;
			if (QI(t0))
			{
				t1 = (float)((int)E(cu_spot)->cu_jump_flag & (int)G->serverflags) == E(cu_spot)->cu_jump_flag;
			}
			if (t0 && t1)
			{
				// break;
				// else if (cu_spot.style == 2 && ((cu_spot.cu_svflags & serverflags) == 0))
			}
			else
			{
				t0 = E(cu_spot)->style == 2.0f;
				if (QI(t0))
				{
					t1 = (float)((int)E(cu_spot)->cu_jump_flag & (int)G->serverflags) == 0.0f;
				}
				if (t0 && t1)
				{
					// break;
					// else if (cu_spot.style == 0 && ((cu_spot.cu_svflags & serverflags) != 0))
				}
				else
				{
					t0 = E(cu_spot)->style == 0.0f;
					if (QI(t0))
					{
						t1 = (float)((int)E(cu_spot)->cu_jump_flag & (int)G->serverflags) != 0.0f;
					}
					if (!(t0 && t1)) goto s796021;
					// break;
					// if (cu_spot)
				}
			}
		}
		if (cu_spot)
		{
			// return cu_spot;
			return QRET(cu_spot);
		}
		// cu_spot = find (world, classname, "info_player_start");
	}
	cu_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if (!cu_spot)
	if (!cu_spot)
	{
		// error ("SelectSpawnPoint: no info_player_start on level");
		QBUILTIN(qb::error, QSTR(75894, "SelectSpawnPoint: no info_player_start on level"));
	}
	// return cu_spot;
	return QRET(cu_spot);
}

// copper/cu_client.qc:576
void cu_PutClientInServer ()
{
	QCPP_ENTERF(22163, 1);
	int cu_spot, t0, t1;
	glm::vec3 v0;
	// cu_spot = cu_SelectSpawnPoint();
	cu_spot = qc::cu_SelectSpawnPoint();
	// self.classname = "player";
	QSETI(G->self, fld::classname, 796070, QSTR(53483, "player"));
	// self.max_health = 100;
	QSETF(G->self, fld::max_health, 796072, 100.0f);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 796075, E(G->self)->max_health);
	// self.takedamage = cu_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 796077, G->VR_ATT_DAGGER_);
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 796079, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_WALK;
	QSETF(G->self, fld::movetype, 796081, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cu_show_hostile = 0;
	QSETF(G->self, fld::cu_show_hostile, 796083, 0.0f);
	// self.flags = cu_FL_CLIENT;
	QSETF(G->self, fld::flags, 796085, G->FL_CLIENT_);
	// self.cu_customflags = 0;
	QSETF(G->self, fld::cu_customflags, 796087, 0.0f);
	// self.cu_air_finished = time + 12;
	QSETF(G->self, fld::cu_air_finished, 796090, G->time + 12.0f);
	// self.dmg = 0;     // initial water damage
	QSETF(G->self, fld::dmg, 796092, 0.0f);
	// self.cu_super_damage_finished = 0;
	QSETF(G->self, fld::cu_super_damage_finished, 796094, 0.0f);
	// self.cu_radsuit_finished = 0;
	QSETF(G->self, fld::cu_radsuit_finished, 796096, 0.0f);
	// self.cu_invisible_finished = 0;
	QSETF(G->self, fld::cu_invisible_finished, 796098, 0.0f);
	// self.cu_notrace = 0; // fix for dying with the ring
	QSETF(G->self, fld::cu_notrace, 796100, 0.0f);
	// self.cu_invincible_finished = 0;
	QSETF(G->self, fld::cu_invincible_finished, 796102, 0.0f);
	// self.cu_invincible_time = 0;
	QSETF(G->self, fld::cu_invincible_time, 796104, 0.0f);
	// self.effects = 0;
	QSETF(G->self, fld::effects, 796106, 0.0f);
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 796108, G->world);
	// cu_DecodeLevelParms();
	qc::cu_DecodeLevelParms();
	// cu_SetChangeParms();
	qc::cu_SetChangeParms();
	// cu_W_ResetWeaponState();
	qc::cu_W_ResetWeaponState();
	// self.worldtype = (self.worldtype & 255) + world.worldtype * 256;
	t0 = QI((float)((int)E(G->self)->worldtype & (int)255.0f) + (E(G->world)->worldtype * 256.0f));
	QSETF(G->self, fld::worldtype, 796118, QF(t0));
	// if (self.worldtype & 15) self.items |= cu_IT_KEY1;
	if ((float)((int)E(G->self)->worldtype & (int)15.0f) != 0.0f)
	{
		QSETF(G->self, fld::items, 796126, (float)((int)E(G->self)->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	}
	// if (self.worldtype & 240) self.items |= cu_IT_KEY2;
	if ((float)((int)E(G->self)->worldtype & (int)240.0f) != 0.0f)
	{
		QSETF(G->self, fld::items, 796134, (float)((int)E(G->self)->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	}
	// self.cu_attack_finished = time;
	QSETF(G->self, fld::cu_attack_finished, 796136, G->time);
	// self.cu_th_pain = cu_player_pain;
	QSETI(G->self, fld::cu_th_pain, 796138, G->cu_player_pain);
	// self.cu_th_die = cu_PlayerDie;
	QSETI(G->self, fld::cu_th_die, 796140, G->cu_PlayerDie);
	// self.deadflag = cu_DEAD_NO;
	QSETF(G->self, fld::deadflag, 796142, 0.0f);
	// cu_clientsAlive += 1;
	G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
	// self.pausetime = 0;
	QSETF(G->self, fld::pausetime, 796145, 0.0f);
	// self.dmg_take = 0;
	QSETF(G->self, fld::dmg_take, 796147, 0.0f);
	// self.dmg_save = 0;
	QSETF(G->self, fld::dmg_save, 796149, 0.0f);
	// self.dmg_inflictor = world;
	QSETI(G->self, fld::dmg_inflictor, 796151, G->world);
	// self.velocity = cu_VEC_ORIGIN;
	QSETV3(G->self, fld::velocity, 796153, G->VEC_ORIGIN_);
	// self.origin = cu_spot.origin + '0 0 1';
	QSETV3(G->self, fld::origin, 796157, E(cu_spot)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
	// self.v_angle = self.angles = cu_spot.angles;
	v0 = E(cu_spot)->angles;
	QSETV3(G->self, fld::angles, 796160, v0);
	QSETV3(G->self, fld::v_angle, 796162, v0);
	// self.fixangle = cu_TRUE;  // turn this way immediately
	QSETF(G->self, fld::fixangle, 796164, G->TRUE_);
	// self.cu_attack_finished = time + 0.1; // don't shoot on the first frame if we clicked to spawn
	QSETF(G->self, fld::cu_attack_finished, 796167, G->time + 0.100000001f);
	// if (cu_spot.fog_density != -1 || cu_spot.fog_color || cu_spot.cu_fog_sky != -1)
	v0 = E(cu_spot)->fog_color;
	t1 = QI(qdot(v0, v0));
	t0 = QI((E(cu_spot)->fog_density != -1.0f) || QF(t1));
	if (!t0)
	{
		t1 = QI(E(cu_spot)->cu_fog_sky != -1.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// cu_fog_save(self, cu_spot.fog_density, cu_spot.fog_color, cu_spot.cu_fog_sky);
		qc::cu_fog_save(G->self, E(cu_spot)->fog_density, E(cu_spot)->fog_color, E(cu_spot)->cu_fog_sky);
		// else if (world.fog_density != -1 || world.fog_color || world.cu_fog_sky != -1)
	}
	else
	{
		v0 = E(G->world)->fog_color;
		t1 = QI(qdot(v0, v0));
		t0 = QI((E(G->world)->fog_density != -1.0f) || QF(t1));
		if (!t0)
		{
			t1 = QI(E(G->world)->cu_fog_sky != -1.0f);
		}
		if (QF(t0) || QF(t1))
		{
			// cu_fog_save(self, world.fog_density, world.fog_color, world.cu_fog_sky);
			qc::cu_fog_save(G->self, E(G->world)->fog_density, E(G->world)->fog_color, E(G->world)->cu_fog_sky);
			// else
			// cu_fog_save(self, -1, '0 0 0', -1);
		}
		else
		{
			qc::cu_fog_save(G->self, -1.0f, glm::vec3(0.0f, 0.0f, 0.0f), -1.0f);
			// if (self.cu_fog_sky == -1)
		}
	}
	if (E(G->self)->cu_fog_sky == -1.0f)
	{
		// self.cu_fog_sky = cvar("r_skyfog");
		QBUILTIN(qb::cvar, QSTR(75895, "r_skyfog"));
		QSETF(G->self, fld::cu_fog_sky, 796211, F(OFS_RETURN));
	}
	// cu_initCleanup = 2;
	G->cu_initCleanup = 2.0f;
	// setmodel (self, "progs/eyes.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56552, "progs/eyes.mdl"));
	// cu_modelindex_eyes = self.modelindex;
	G->cu_modelindex_eyes = E(G->self)->modelindex;
	// setmodel (self, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55482, "progs/player.mdl"));
	// cu_modelindex_player = self.modelindex;
	G->cu_modelindex_player = E(G->self)->modelindex;
	// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.view_ofs = '0 0 22';
	QSETV3(G->self, fld::view_ofs, 796226, glm::vec3(0.0f, 0.0f, 22.0f));
	// cu_player_stand1();
	qc::cu_player_stand1();
	// cu_activator = self;
	G->cu_activator = G->self;
	// cu_SUB_UseEntTargets(cu_spot);
	qc::cu_SUB_UseEntTargets(cu_spot);
	// if (serverflags & cu_SVFL_RESPAWNING) cu_clear_respawning_flag();
	if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		qc::cu_clear_respawning_flag();
	}
	// if (coop)
	if (G->coop != 0.0f)
	{
		// if (cu_teleport_check_for_client(cu_spot))
		t0 = QI(qc::cu_teleport_check_for_client(cu_spot) != 0.0f);
		if (t0)
		{
			// cu_teleport_enter_limbo(self, cu_spot, cu_TRUE, cu_TRUE);
			qc::cu_teleport_enter_limbo(G->self, cu_spot, G->TRUE_, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_teleport_flash();
		qc::cu_teleport_flash();
		// else if (deathmatch)
	}
	else if (G->deathmatch != 0.0f)
	{
		// cu_teleport_flash();
		qc::cu_teleport_flash();
	}
	// cu_spawn_tdeath (self.origin, self);
	qc::cu_spawn_tdeath(E(G->self)->origin, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:700
void cu_NextLevel ()
{
	QCPP_ENTERF(22164, 2);
	float t0;
	int cu_o;
	// if (mapname == "start")
	if (QCPP_SEQ(G->mapname, QSTR(54065, "start")))
	{
		// if (!cvar("registered"))
		t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered"));
		if (!QI(t0))
		{
			// mapname = "e1m1";
			G->mapname = QSTR(56156, "e1m1");
			// else if (!(serverflags & cu_SVFL_EPISODE1))
		}
		else if (!QI((float)((int)G->serverflags & (int)G->TRUE_)))
		{
			// mapname = "e1m1";
			G->mapname = QSTR(56156, "e1m1");
			// serverflags = serverflags | cu_SVFL_EPISODE1;
			G->serverflags = (float)((int)G->serverflags | (int)G->TRUE_);
			// else if (!(serverflags & cu_SVFL_EPISODE2))
		}
		else if (!QI((float)((int)G->serverflags & (int)G->VR_ATT_DAGGER_)))
		{
			// mapname = "e2m1";
			G->mapname = QSTR(56556, "e2m1");
			// serverflags = serverflags | cu_SVFL_EPISODE2;
			G->serverflags = (float)((int)G->serverflags | (int)G->VR_ATT_DAGGER_);
			// else if (!(serverflags & cu_SVFL_EPISODE3))
		}
		else if (!QI((float)((int)G->serverflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
		{
			// mapname = "e3m1";
			G->mapname = QSTR(56557, "e3m1");
			// serverflags = serverflags | cu_SVFL_EPISODE3;
			G->serverflags = (float)((int)G->serverflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if (!(serverflags & cu_SVFL_EPISODE4))
		}
		else if (!QI((float)((int)G->serverflags & (int)G->FL_CLIENT_)))
		{
			// mapname = "e4m1";
			G->mapname = QSTR(56558, "e4m1");
			// serverflags = serverflags - 7; // cycle back to 1
			G->serverflags = G->serverflags - 7.0f;
		}
		// cu_o = spawn();
		cu_o = QBUILTINI(qb::spawn);
		// cu_o.map = mapname;
		QSETI(cu_o, fld::map, 796286, G->mapname);
		// else
		// cu_o = find(world, classname, "trigger_changelevel");
	}
	else
	{
		cu_o = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
		// if (!cu_o)
		if (!cu_o)
		{
			// mapname = "start";
			G->mapname = QSTR(54065, "start");
			// cu_o = spawn();
			cu_o = QBUILTINI(qb::spawn);
			// cu_o.map = mapname;
			QSETI(cu_o, fld::map, 796298, G->mapname);
		}
		// cu_nextmap = cu_o.map;
	}
	G->cu_nextmap = E(cu_o)->map;
	// cu_gameover = cu_TRUE;
	G->cu_gameover = G->TRUE_;
	// if (cu_o.nextthink < time)
	if (E(cu_o)->nextthink < G->time)
	{
		// cu_o.think = cu_execute_changelevel;
		QSETI(cu_o, fld::think, 796305, G->cu_execute_changelevel);
		// cu_o.nextthink = time + 0.1;
		QSETF(cu_o, fld::nextthink, 796308, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:765
void cu_CheckRules ()
{
	QCPP_ENTERF(22165, 5);
	float cu_timelimit, cu_fraglimit, t0;
	// if (coop == 1 && cu_gameover && time > cu_coop_time)
	if (((G->coop == 1.0f) && G->cu_gameover) && (G->time > G->cu_coop_time))
	{
		// cu_execute_changelevel();
		qc::cu_execute_changelevel();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_gameover || !deathmatch)
	if (G->cu_gameover || (!G->deathmatch))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_timelimit = cvar("timelimit") * 60;
	cu_timelimit = QBUILTINF(qb::cvar, QSTR(51116, "timelimit")) * 60.0f;
	// cu_fraglimit = cvar("fraglimit");
	cu_fraglimit = QBUILTINF(qb::cvar, QSTR(51093, "fraglimit"));
	// if (cu_timelimit && time >= cu_timelimit)
	if (cu_timelimit && (G->time >= cu_timelimit))
	{
		// cu_NextLevel ();
		qc::cu_NextLevel();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_fraglimit && self.frags >= cu_fraglimit)
	t0 = cu_fraglimit != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->frags >= cu_fraglimit;
	}
	if (cu_fraglimit && t0)
	{
		// cu_NextLevel ();
		qc::cu_NextLevel();
		// return;
		QCPP_LEAVE(); return;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:807
void cu_PlayerHealthTick ()
{
	QCPP_ENTERF(22166, 3);
	float cu_hmax, t0;
	int t1 = I(77501); // (read before written on a path: the VM's slot)
	// if ( time < self.cu_healthtime )
	if (G->time < E(G->self)->cu_healthtime)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( self.health <= 0 )
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float cu_hmax = self.max_health;
	cu_hmax = E(G->self)->max_health;
	// if (self.health > cu_hmax)
	if (E(G->self)->health > cu_hmax)
	{
		// if (self.waterlevel < cu_WL_EYES)
		if (E(G->self)->waterlevel < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// self.dmg = 0; // clear drown damage when overhealed
			QSETF(G->self, fld::dmg, 796359, 0.0f);
		}
		// self.health -= 1;
		QSETF(G->self, fld::health, 796363, E(G->self)->health - 1.0f);
		// self.cu_healthtime = time + 1;
		QSETF(G->self, fld::cu_healthtime, 796366, G->time + 1.0f);
		// }
		QCPP_LEAVE(); return;
	}
	// if (self.dmg > 0 && (self.waterlevel < cu_WL_EYES || cu_has_biosuit(self) ) )
	t0 = E(G->self)->dmg > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->waterlevel < G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (!t1)
		{
			F(OFS_RETURN) = qc::cu_has_biosuit(G->self);
		}
		t1 = QI(QF(t1) || F(OFS_RETURN));
	}
	if (t0 && QF(t1))
	{
		// self.health = cu_min(cu_hmax, self.health + ceil(self.dmg/2));
		t0 = E(G->self)->health;
		t0 = t0 + qbi::ceil(E(G->self)->dmg / 2.0f);
		F(OFS_RETURN) = qc::cu_min(cu_hmax, t0);
		QSETF(G->self, fld::health, 796388, F(OFS_RETURN));
		// self.dmg = cu_max(0, self.dmg - 1);
		F(OFS_RETURN) = qc::cu_max(0.0f, E(G->self)->dmg - 1.0f);
		QSETF(G->self, fld::dmg, 796395, F(OFS_RETURN));
		// self.cu_healthtime = time + 0.5;
		QSETF(G->self, fld::cu_healthtime, 796398, G->time + 0.5f);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:846
void cu_IntermissionThink ()
{
	QCPP_ENTERF(22167, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 796404, F(OFS_RETURN));
	// if (self.impulse)
	if (E(G->self)->impulse != 0.0f)
	{
		// if (self.cu_attack_finished < time)
		if (E(G->self)->cu_attack_finished < G->time)
		{
			// if (self.impulse == 10 || self.impulse == 14)
			t0 = QI(E(G->self)->impulse == 10.0f);
			if (!t0)
			{
				t1 = E(G->self)->impulse == 14.0f;
			}
			if (QF(t0) || t1)
			{
				// cu_move_player_to_next_intermission();
				qc::cu_move_player_to_next_intermission();
				// self.cu_attack_finished = time + 0.2;
				QSETF(G->self, fld::cu_attack_finished, 796421, G->time + 0.200000003f);
				// self.cu_lifetime_finished = time + 12;
				t1 = QF(QCPP_ADDRESS(G->self, fld::cu_lifetime_finished, 796424));
				QCPP_STOREP(QI(t1), QI(G->time + 12.0f));
				// else if (self.impulse == 12 || self.impulse == 13)
			}
			else
			{
				t0 = QI(E(G->self)->impulse == 12.0f);
				if (!t0)
				{
					t1 = E(G->self)->impulse == 13.0f;
				}
				if (QF(t0) || t1)
				{
					// cu_move_player_to_previous_intermission();
					qc::cu_move_player_to_previous_intermission();
					// self.cu_attack_finished = time + 0.2;
					QSETF(G->self, fld::cu_attack_finished, 796436, G->time + 0.200000003f);
					// self.cu_lifetime_finished = time + 12;
					t1 = QF(QCPP_ADDRESS(G->self, fld::cu_lifetime_finished, 796439));
					QCPP_STOREP(QI(t1), QI(G->time + 12.0f));
				}
				// self.impulse = 0;
			}
		}
		QSETF(G->self, fld::impulse, 796441, 0.0f);
	}
	// if (!cu_intermission) return;
	if (!QI(G->cu_intermission))
	{
		QCPP_LEAVE(); return;
	}
	// else if (time > self.cu_lifetime_finished)
	if (G->time > E(G->self)->cu_lifetime_finished)
	{
		// cu_move_player_to_next_intermission();
		qc::cu_move_player_to_next_intermission();
		// self.cu_lifetime_finished = time + 6;
		t1 = QF(QCPP_ADDRESS(G->self, fld::cu_lifetime_finished, 796450));
		QCPP_STOREP(QI(t1), QI(G->time + 6.0f));
	}
	// if (time < cu_intermission_exittime)
	if (G->time < G->cu_intermission_exittime)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.button0 && !self.button1 && !self.button2) {
	t0 = QI(!E(G->self)->button0);
	if (t0)
	{
		t1 = !E(G->self)->button1;
	}
	t0 = QI(QF(t0) && t1);
	if (t0)
	{
		t1 = !E(G->self)->button2;
	}
	if (QF(t0) && t1)
	{
		// if (self.wait) cu_ExitIntermission ();
		if (E(G->self)->wait != 0.0f)
		{
			qc::cu_ExitIntermission();
		}
		// self.wait = 0;
		QSETF(G->self, fld::wait, 796470, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.wait = 1;
	QSETF(G->self, fld::wait, 796473, 1.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:905
void cu_PlayerDeathThink ()
{
	QCPP_ENTERF(22168, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_forward, t0;
	glm::vec3 v0;
	// if ((self.flags & cu_FL_ONGROUND))
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// cu_forward = vlen (self.velocity);
		cu_forward = qbi::vlen(E(G->self)->velocity);
		// cu_forward = cu_forward - 20;
		cu_forward = cu_forward - 20.0f;
		// if (cu_forward <= 0)
		if (cu_forward <= 0.0f)
		{
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 796486, glm::vec3(0.0f, 0.0f, 0.0f));
			// else
			// self.velocity = cu_forward * normalize(self.velocity);
		}
		else
		{
			v0 = cu_forward * qbi::normalize(E(G->self)->velocity);
			QSETV3(G->self, fld::velocity, 796492, v0);
			// if (self.movetype != cu_MOVETYPE_NOCLIP && self.movetype != cu_MOVETYPE_TOSS)
		}
	}
	if (E(G->self)->movetype != G->FL_CLIENT_ && E(G->self)->movetype != G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.movetype = cu_MOVETYPE_TOSS;
		QSETF(G->self, fld::movetype, 796501, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if (self.flags & cu_FL_GODMODE && self.deadflag)
	t0 = (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = E(G->self)->deadflag;
	if (t0 && t1)
	{
		// cu_CopyToBodyQueue (self);
		qc::cu_CopyToBodyQueue(G->self);
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 796512, E(G->self)->max_health);
		// self.deadflag = cu_DEAD_NO;
		QSETF(G->self, fld::deadflag, 796514, 0.0f);
		// cu_clientsAlive += 1;
		G->cu_clientsAlive = G->cu_clientsAlive + 1.0f;
		// self.takedamage = cu_DAMAGE_AIM;
		QSETF(G->self, fld::takedamage, 796517, G->VR_ATT_DAGGER_);
		// self.cu_air_finished = time + 12;
		QSETF(G->self, fld::cu_air_finished, 796520, G->time + 12.0f);
		// self.dmg = 0;     // initial water damage
		QSETF(G->self, fld::dmg, 796522, 0.0f);
		// self.movetype = cu_MOVETYPE_WALK;
		QSETF(G->self, fld::movetype, 796524, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.solid = cu_SOLID_SLIDEBOX;
		QSETF(G->self, fld::solid, 796526, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setsize (self, cu_VEC_HULL_MIN, cu_VEC_HULL_MAX);
		QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
		// self.flags = cu_FL_CLIENT;
		QSETF(G->self, fld::flags, 796532, G->FL_CLIENT_);
		// self.cu_customflags = 0;
		QSETF(G->self, fld::cu_customflags, 796534, 0.0f);
		// self.effects = 0;
		QSETF(G->self, fld::effects, 796536, 0.0f);
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 796538, G->world);
		// self.cu_show_hostile = 0;
		QSETF(G->self, fld::cu_show_hostile, 796540, 0.0f);
		// self.cu_attack_finished = time + 0.1; // don't shoot on the first frame if we clicked to spawn
		QSETF(G->self, fld::cu_attack_finished, 796543, G->time + 0.100000001f);
		// cu_teleport_flash();
		qc::cu_teleport_flash();
		// cu_spawn_tdeath (self.origin, self);
		qc::cu_spawn_tdeath(E(G->self)->origin, G->self);
		// self.view_ofs = '0 0 22';
		QSETV3(G->self, fld::view_ofs, 796549, glm::vec3(0.0f, 0.0f, 22.0f));
		// self.modelindex = cu_modelindex_player;
		QSETF(G->self, fld::modelindex, 796551, G->cu_modelindex_player);
		// cu_player_stand1();
		qc::cu_player_stand1();
		// cu_W_ResetWeaponState();
		qc::cu_W_ResetWeaponState();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (time < self.cu_lifetime_finished) return;
	if (G->time < E(G->self)->cu_lifetime_finished)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.button0 && !self.button1 && !self.button2) {
	t0 = !E(G->self)->button0;
	if (QI(t0))
	{
		t1 = !E(G->self)->button1;
	}
	if ((t0 && t1) && !E(G->self)->button2)
	{
		// if (self.wait)
		if (E(G->self)->wait != 0.0f)
		{
			// cu_respawn();
			qc::cu_respawn();
		}
		// self.wait = 0;
		QSETF(G->self, fld::wait, 796575, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.wait = 1;
	QSETF(G->self, fld::wait, 796578, 1.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:971
void cu_PlayerJump ()
{
	QCPP_ENTERF(22169, 4);
	float cu_upspeed, t0;
	// if (self.flags & cu_FL_WATERJUMP)
	if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.waterlevel >= cu_WL_WAIST)
	if (E(G->self)->waterlevel >= G->VR_ATT_DAGGER_)
	{
		// cu_upspeed = cvar("cl_upspeed");
		cu_upspeed = QBUILTINF(qb::cvar, QSTR(68299, "cl_upspeed"));
		// if (self.waterlevel < cu_WL_EYES)
		if (E(G->self)->waterlevel < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// cu_upspeed *= 0.5; // match vanilla swim values at the surface so
			cu_upspeed = cu_upspeed * 0.5f;
			// else
			// cu_upspeed *= 0.7; // match moveup from SV_WaterMove
		}
		else
		{
			cu_upspeed = cu_upspeed * 0.699999988f;
			// if (self.watertype == cu_CONTENT_LAVA)
		}
		if (E(G->self)->watertype == G->CONTENT_LAVA_)
		{
			// cu_upspeed *= 0.5; // originally 50
			cu_upspeed = cu_upspeed * 0.5f;
			// else if (self.watertype == cu_CONTENT_SLIME)
		}
		else if (E(G->self)->watertype == G->CONTENT_SLIME_)
		{
			// cu_upspeed *= 0.8; // originally 80
			cu_upspeed = cu_upspeed * 0.800000012f;
		}
		// self.velocity_z = cu_upspeed - 0.8 * self.waterlevel * frametime * cu_upspeed;
		QSETF(G->self, fld::velocity_z, 796612, cu_upspeed - (((0.800000012f * E(G->self)->waterlevel) * G->frametime) * cu_upspeed));
		// if (self.cu_nextmovesound < time)
		if (E(G->self)->cu_nextmovesound < G->time)
		{
			// self.cu_nextmovesound = time + 1;
			QSETF(G->self, fld::cu_nextmovesound, 796618, G->time + 1.0f);
			// if (random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// sound (self, cu_CHAN_BODY, "misc/water1.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56559, "misc/water1.wav"), 1.0f, G->TRUE_);
				// return;
				QCPP_LEAVE(); return;
			}
			// sound (self, cu_CHAN_BODY, "misc/water2.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56560, "misc/water2.wav"), 1.0f, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.movetype != cu_MOVETYPE_NOCLIP)
	if (E(G->self)->movetype != G->FL_CLIENT_)
	{
		// if (!(self.flags & cu_FL_ONGROUND)) return;
		if (!QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_)))
		{
			QCPP_LEAVE(); return;
		}
		// if ( !(self.flags & cu_FL_JUMPRELEASED) ) return;  // don't pogo stick
		if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
		{
			QCPP_LEAVE(); return;
		}
		// sound (self, cu_CHAN_VOICE, "player/plyrjmp8.wav", 1, cu_ATTN_NORM); // h00rt
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56561, "player/plyrjmp8.wav"), 1.0f, G->TRUE_);
	}
	// self.flags = cu_not(self.flags, cu_FL_JUMPRELEASED | cu_FL_ONGROUND); // don't stairwalk
	F(OFS_RETURN) = qc::cu_not(E(G->self)->flags, 4608.0f);
	QSETF(G->self, fld::flags, 796657, F(OFS_RETURN));
	// self.button2 = 0;
	QSETF(G->self, fld::button2, 796659, 0.0f);
	// self.velocity_z = self.velocity_z + 270;
	QSETF(G->self, fld::velocity_z, 796663, E(G->self)->velocity.z + 270.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1038
glm::vec3 cu_WaterTest ()
{
	QCPP_ENTERF(22170, 3);
	float cu_wl, cu_wt, cu_wp;
	glm::vec3 cu_waist;
	// if (self.movetype == cu_MOVETYPE_NOCLIP)
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// return cu_VEC_ORIGIN;
		return QRET(G->VEC_ORIGIN_);
	}
	// float cu_wl = 0;
	cu_wl = 0.0f;
	// float cu_wt = 0;
	cu_wt = 0.0f;
	// cu_waist = self.origin;
	cu_waist = E(G->self)->origin;
	// cu_waist_z += (self.mins_z + self.maxs_z) * 0.5;
	cu_waist.z = cu_waist.z + ((E(G->self)->mins.z + E(G->self)->maxs.z) * 0.5f);
	// cu_wp = pointcontents(cu_waist);
	cu_wp = QBUILTINF(qb::pointcontents, cu_waist);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min(cu_wt, cu_wp);
	}
	// cu_wp = pointcontents(self.origin + self.mins);
	cu_wp = QBUILTINF(qb::pointcontents, E(G->self)->origin + E(G->self)->mins);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min(cu_wt, cu_wp);
	}
	// cu_wp = pointcontents(self.origin + self.maxs);
	cu_wp = QBUILTINF(qb::pointcontents, E(G->self)->origin + E(G->self)->maxs);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min(cu_wt, cu_wp);
	}
	// cu_wp = pointcontents(self.origin + self.view_ofs);
	cu_wp = QBUILTINF(qb::pointcontents, E(G->self)->origin + E(G->self)->view_ofs);
	// if (cu_wp < -2 && cu_wp > -6)
	if ((cu_wp < -2.0f) && (cu_wp > -6.0f))
	{
		// cu_wl += 1;
		cu_wl = cu_wl + 1.0f;
		// cu_wt = cu_min(cu_wt,cu_wp);
		cu_wt = qc::cu_min(cu_wt, cu_wp);
	}
	// return cu_Vector(cu_min(3,cu_wl),cu_wt,0);
	return QRET(qc::cu_Vector(qc::cu_min(3.0f, cu_wl), cu_wt, 0.0f));
}

// copper/cu_client.qc:1090
void cu_PlayerWaterTest ()
{
	QCPP_ENTERF(22171, 1);
	float cu_wl, cu_wt;
	glm::vec3 cu_wtt;
	// cu_wtt = cu_WaterTest();
	cu_wtt = qc::cu_WaterTest();
	// cu_wl = cu_wtt_x;
	cu_wl = cu_wtt.x;
	// cu_wt = cu_wtt_y;
	cu_wt = cu_wtt.y;
	// self.waterlevel = cu_max(cu_wl,self.waterlevel);
	F(OFS_RETURN) = qc::cu_max(cu_wl, E(G->self)->waterlevel);
	QSETF(G->self, fld::waterlevel, 796747, F(OFS_RETURN));
	// self.watertype = cu_min(cu_wt,self.watertype);
	F(OFS_RETURN) = qc::cu_min(cu_wt, E(G->self)->watertype);
	QSETF(G->self, fld::watertype, 796752, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1107
void cu_WaterMove ()
{
	QCPP_ENTERF(22172, 3);
	float cu_i, t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	glm::vec3 cu_b, v0;
	// if (self.movetype == cu_MOVETYPE_NOCLIP) {
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// self.cu_air_finished = time + 120;
		QSETF(G->self, fld::cu_air_finished, 796759, G->time + 120.0f);
		// self.waterlevel = 0;
		QSETF(G->self, fld::waterlevel, 796761, 0.0f);
		// self.watertype = 0;
		QSETF(G->self, fld::watertype, 796763, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.health < 0)
	if (E(G->self)->health < 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.waterlevel < cu_WL_EYES) // view is above water
	if (E(G->self)->waterlevel < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (self.flags & cu_FL_UNDERWATER)
		if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// self.flags -= cu_FL_UNDERWATER;
			QSETF(G->self, fld::flags, 796779, E(G->self)->flags - G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			// self.cu_nextmovesound = time + 0.5;
			t1 = QCPP_ADDRESS(G->self, fld::cu_nextmovesound, 796782);
			QCPP_STOREP(t1, QI(G->time + 0.5f));
			// if (random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// sound (self, cu_CHAN_BODY, "misc/water1.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56559, "misc/water1.wav"), 1.0f, G->TRUE_);
				// else
				// sound (self, cu_CHAN_BODY, "misc/water2.wav", 1, cu_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56560, "misc/water2.wav"), 1.0f, G->TRUE_);
				// if (time > 1) // QSS-only hack for gasping after every level transition
			}
		}
		if (G->time > 1.0f)
		{
			// if ((time > self.cu_air_finished ||
			t0 = G->time > E(G->self)->cu_air_finished;
			if (!QI(t0))
			{
				// time > self.cu_air_finished - 10) && self.dmg) // QVR: Copper as shipped (QC reads `a || b && c` as `(a || b) && c`)
				t1 = QI(G->time > (E(G->self)->cu_air_finished - 10.0f));
			}
			t0 = t0 || QF(t1);
			t1 = QI(E(G->self)->dmg);
			if (t0 && QF(t1))
			{
				// sound (self, cu_CHAN_VOICE, "player/gasp2.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54522, "player/gasp2.wav"), 1.0f, G->TRUE_);
				// self.cu_healthtime = time + 0.5;
				t1 = QCPP_ADDRESS(G->self, fld::cu_healthtime, 796819);
				QCPP_STOREP(t1, QI(G->time + 0.5f));
				// else if (time > self.cu_air_finished - 9)
			}
			else if (G->time > (E(G->self)->cu_air_finished - 9.0f))
			{
				// sound (self, cu_CHAN_VOICE, "player/gasp1.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54521, "player/gasp1.wav"), 1.0f, G->TRUE_);
			}
			// self.cu_air_finished = cu_max(self.cu_invincible_finished, time + 12);
		}
		F(OFS_RETURN) = qc::cu_max(E(G->self)->cu_invincible_finished, G->time + 12.0f);
		QSETF(G->self, fld::cu_air_finished, 796836, F(OFS_RETURN));
		// else // view is below the water
		// if (!(self.flags & cu_FL_UNDERWATER))
	}
	else
	{
		if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)))
		{
			// self.flags |= cu_FL_UNDERWATER;
			QSETF(G->self, fld::flags, 796844, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
			// if (self.watertype != cu_CONTENT_LAVA)
			if (E(G->self)->watertype != G->CONTENT_LAVA_)
			{
				// if (self.cu_jump_flag < -300)
				if (E(G->self)->cu_jump_flag < -300.0f)
				{
					// sound (self, cu_CHAN_OTHER, "misc/w_under2.wav", 1, cu_ATTN_NORM);
					qc::sound(G->self, G->QVR_HS_RIGHT_HIP_HOLSTER_, QSTR(75869, "misc/w_under2.wav"), 1.0f, G->TRUE_);
					// local float cu_i = 0;
					cu_i = 0.0f;
					// while(cu_i > self.cu_jump_flag)
					for (;;)
					{
						QCPP_LOOP(3);
						if (!(cu_i > E(G->self)->cu_jump_flag)) goto s796891;
						// cu_i -= 75;
						cu_i = cu_i - 75.0f;
						// cu_b = self.absmin + cu_vec_scale(self.size, cu_Vector(random(),random(),random()));
						v0 = E(G->self)->absmin;
						t0 = qbi::random();
						t1 = QI(qbi::random());
						F(OFS_RETURN) = qbi::random();
						QSETV(OFS_RETURN, qc::cu_Vector(t0, QF(t1), F(OFS_RETURN)));
						cu_b = v0 + qc::cu_vec_scale(E(G->self)->size, QV(OFS_RETURN));
						// if (pointcontents(cu_b) == cu_CONTENT_WATER)
						QBUILTIN(qb::pointcontents, cu_b);
						if (!(F(OFS_RETURN) == G->CONTENT_WATER_)) continue;
						// cu_bubble_spawn(cu_b);
						qc::cu_bubble_spawn(cu_b);
					}
					// }
				}
				// sound (self, cu_CHAN_OTHER, "misc/w_under.wav", 1, cu_ATTN_STATIC);
				qc::sound(G->self, G->QVR_HS_RIGHT_HIP_HOLSTER_, QSTR(75868, "misc/w_under.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			// if (self.cu_air_finished < time + self.dmg / 2)
		}
s796891:
		t1 = QI(G->time + (E(G->self)->dmg / 2.0f));
		if (E(G->self)->cu_air_finished < QF(t1))
		{
			// if (self.cu_pain_finished < time)
			if (E(G->self)->cu_pain_finished < G->time)
			{
				// cu_T_Damage (self, world, world, cu_max(self.dmg, 1), cu_DMGTYPE_DROWNING | cu_DMGTYPE_NOARMOR);
				F(OFS_RETURN) = qc::cu_max(E(G->self)->dmg, 1.0f);
				qc::cu_T_Damage(G->self, G->world, G->world, F(OFS_RETURN), 68.0f);
				// self.cu_pain_finished = time + 1;
				t1 = QCPP_ADDRESS(G->self, fld::cu_pain_finished, 796910);
				QCPP_STOREP(t1, QI(G->time + 1.0f));
				// if (!cu_has_invuln(self)) // don't advance the drowning timer with pent, or we
				t0 = qc::cu_has_invuln(G->self);
				if (!QI(t0))
				{
					// self.dmg = cu_min(15, self.dmg + 1); // could recover health we didn't lose
					F(OFS_RETURN) = qc::cu_min(15.0f, E(G->self)->dmg + 1.0f);
					QSETF(G->self, fld::dmg, 796921, F(OFS_RETURN));
				}
				// if (!self.waterlevel)
			}
		}
	}
	if (!QI(E(G->self)->waterlevel))
	{
		// if (self.flags & cu_FL_INWATER)
		if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// sound (self, cu_CHAN_BODY, "misc/outwater.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56564, "misc/outwater.wav"), 1.0f, G->TRUE_);
			// self.flags = self.flags - cu_FL_INWATER;
			QSETF(G->self, fld::flags, 796937, E(G->self)->flags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( !(self.flags & cu_FL_INWATER) )
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// if (self.watertype == cu_CONTENT_LAVA)
		if (E(G->self)->watertype == G->CONTENT_LAVA_)
		{
			// sound (self, cu_CHAN_BODY, "player/inlava.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56565, "player/inlava.wav"), 1.0f, G->TRUE_);
			// else if (self.watertype == cu_CONTENT_WATER)
		}
		else if (E(G->self)->watertype == G->CONTENT_WATER_)
		{
			// if (self.cu_jump_flag < -300)
			if (E(G->self)->cu_jump_flag < -300.0f)
			{
				// sound (self, cu_CHAN_BODY, "player/h2ojump.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56590, "player/h2ojump.wav"), 1.0f, G->TRUE_);
				// else
				// sound (self, cu_CHAN_BODY, "player/inh2o.wav", 1, cu_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56566, "player/inh2o.wav"), 1.0f, G->TRUE_);
				// else if (self.watertype == cu_CONTENT_SLIME)
			}
		}
		else if (E(G->self)->watertype == G->CONTENT_SLIME_)
		{
			// sound (self, cu_CHAN_BODY, "player/slimbrn2.wav", 1, cu_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56567, "player/slimbrn2.wav"), 1.0f, G->TRUE_);
		}
		// self.flags = self.flags + cu_FL_INWATER;
		t1 = QCPP_ADDRESS(G->self, fld::flags, 796984);
		QCPP_STOREP(t1, QI(E(G->self)->flags + G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		// self.cu_dmgtime = 0;
		QSETF(G->self, fld::cu_dmgtime, 796986, 0.0f);
	}
	// if (self.watertype == cu_CONTENT_LAVA)
	if (E(G->self)->watertype == G->CONTENT_LAVA_)
	{
		// if (self.cu_dmgtime < time)
		if (E(G->self)->cu_dmgtime < G->time)
		{
			// if (cu_has_biosuit(self))
			t0 = qc::cu_has_biosuit(G->self) != 0.0f;
			if (QI(t0))
			{
				// self.cu_dmgtime = time + 1;
				QSETF(G->self, fld::cu_dmgtime, 796999, G->time + 1.0f);
				// else
				// self.cu_dmgtime = time + 0.2;
			}
			else
			{
				QSETF(G->self, fld::cu_dmgtime, 797003, G->time + 0.200000003f);
				// if (self.waterlevel)
			}
			if (E(G->self)->waterlevel != 0.0f)
			{
				// if (!(cu_has_biosuit(self) && pointcontents(self.origin - '0 0 7') != cu_CONTENT_LAVA))
				t0 = qc::cu_has_biosuit(G->self);
				t1 = QI(t0 != 0.0f);
				if (t1)
				{
					QBUILTIN(qb::pointcontents, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 7.0f));
					t1 = QI(F(OFS_RETURN) != G->CONTENT_LAVA_);
				}
				if (!(t0 && QF(t1)))
				{
					// cu_T_Damage (self, world, world, 10 * self.waterlevel, cu_DMGTYPE_LAVA);
					qc::cu_T_Damage(G->self, G->world, G->world, 10.0f * E(G->self)->waterlevel, G->QVR_VRBITS0_MAINHAND_RELOADING_);
				}
				// else if (self.watertype == cu_CONTENT_SLIME)
			}
		}
	}
	else if (E(G->self)->watertype == G->CONTENT_SLIME_)
	{
		// if (self.cu_dmgtime < time && self.cu_radsuit_finished < time)
		t0 = E(G->self)->cu_dmgtime < G->time;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->cu_radsuit_finished < G->time);
		}
		if (t0 && QF(t1))
		{
			// self.cu_dmgtime = time + 1;
			QSETF(G->self, fld::cu_dmgtime, 797039, G->time + 1.0f);
			// cu_T_Damage (self, world, world, 4 * self.waterlevel, cu_DMGTYPE_SLIME);
			qc::cu_T_Damage(G->self, G->world, G->world, 4.0f * E(G->self)->waterlevel, G->FL_ONGROUND_);
		}
		// if ( !(self.flags & cu_FL_WATERJUMP) )
	}
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)))
	{
		// self.velocity = self.velocity - 0.8 * self.waterlevel * frametime * self.velocity;
		v0 = E(G->self)->velocity - (((0.800000012f * E(G->self)->waterlevel) * G->frametime) * E(G->self)->velocity);
		QSETV3(G->self, fld::velocity, 797059, v0);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1250
void cu_CheckWaterJump ()
{
	QCPP_ENTERF(22173, 3);
	float t1;
	glm::vec3 cu_start, cu_end;
	// if (self.movetype == cu_MOVETYPE_NOCLIP)
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_start = self.origin;
	cu_start = E(G->self)->origin;
	// cu_start_z = cu_start_z + 8;
	cu_start.z = cu_start.z + 8.0f;
	// if (v_forward_z < -0.25)
	if (G->v_forward.z < -0.25f)
	{
		// return;  // don't waterjump if looking down into the water
		QCPP_LEAVE(); return;
	}
	// v_forward_z = 0;
	G->v_forward.z = 0.0f;
	// normalize(v_forward);
	qbi::normalize(G->v_forward);
	// cu_end = cu_start + v_forward*24;
	cu_end = cu_start + (G->v_forward * 24.0f);
	// traceline (cu_start, cu_end, cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_start, cu_end, G->TRUE_, G->self);
	// if (trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// cu_start_z = cu_start_z + self.maxs_z - 8;
		cu_start.z = (cu_start.z + E(G->self)->maxs.z) - 8.0f;
		// cu_end = cu_start + v_forward*24;
		cu_end = cu_start + (G->v_forward * 24.0f);
		// self.movedir = trace_plane_normal * -50;
		QSETV3(G->self, fld::movedir, 797091, G->trace_plane_normal * -50.0f);
		// traceline (cu_start, cu_end, cu_TRUE, self);
		QBUILTIN(qb::traceline, cu_start, cu_end, G->TRUE_, G->self);
		// if (trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// self.flags = self.flags | cu_FL_WATERJUMP;
			QSETF(G->self, fld::flags, 797102, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
			// self.velocity_z = 225;
			QSETF(G->self, fld::velocity_z, 797104, 225.0f);
			// self.flags = self.flags - (self.flags & cu_FL_JUMPRELEASED);
			t1 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			QSETF(G->self, fld::flags, 797110, t1);
			// self.teleport_time = time + 2; // safety net
			QSETF(G->self, fld::teleport_time, 797113, G->time + 2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// }
	}
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1302
void cu_CheckPowerups ()
{
	QCPP_ENTERF(22174, 3);
	float t0;
	// if (self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.cu_invisible_finished)
	if (E(G->self)->cu_invisible_finished != 0.0f)
	{
		// if (self.cu_invisible_finished < time + 3)
		if (E(G->self)->cu_invisible_finished < (G->time + 3.0f))
		{
			// if (self.cu_invisible_time == 1)
			if (E(G->self)->cu_invisible_time == 1.0f)
			{
				// sprint (self, "Ring of Shadows' magic is fading ...\n");
				qc::sprint(G->self, QSTR(75897, "Ring of Shadows' magic is fading ...\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
				// sound (self, cu_CHAN_POWERUP, "items/inv2.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(54012, "items/inv2.wav"), 1.0f, G->TRUE_);
				// self.cu_invisible_time = time + 1;
				QSETF(G->self, fld::cu_invisible_time, 797144, G->time + 1.0f);
			}
			// if (self.cu_invisible_time < time)
			if (E(G->self)->cu_invisible_time < G->time)
			{
				// self.cu_invisible_time = time + 1;
				QSETF(G->self, fld::cu_invisible_time, 797150, G->time + 1.0f);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
			}
			// else if (self.cu_invisible_sound < time)
		}
		else if (E(G->self)->cu_invisible_sound < G->time)
		{
			// sound (self, cu_CHAN_POWERUP, "items/inv3.wav", 0.5, cu_ATTN_IDLE);
			qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(54013, "items/inv3.wav"), 0.5f, G->VR_ATT_DAGGER_);
			// self.cu_invisible_sound = time + ((random() * 3) + 1);
			t0 = qbi::random() * 3.0f;
			QSETF(G->self, fld::cu_invisible_sound, 797169, G->time + (t0 + 1.0f));
		}
		// if (self.cu_invisible_finished < time)
		if (E(G->self)->cu_invisible_finished < G->time)
		{
			// self.items = cu_not(self.items, cu_IT_INVISIBILITY);
			F(OFS_RETURN) = qc::cu_not(E(G->self)->items, G->QVR_VRBITS0_OFFHAND_SECONDARY_);
			QSETF(G->self, fld::items, 797177, F(OFS_RETURN));
			// self.cu_invisible_finished = 0;
			QSETF(G->self, fld::cu_invisible_finished, 797179, 0.0f);
			// self.cu_invisible_time = 0;
			QSETF(G->self, fld::cu_invisible_time, 797181, 0.0f);
		}
		// self.frame = 0;
		QSETF(G->self, fld::frame, 797183, 0.0f);
		// self.modelindex = cu_modelindex_eyes;
		QSETF(G->self, fld::modelindex, 797185, G->cu_modelindex_eyes);
		// else
		// self.modelindex = cu_modelindex_player; // don't use eyes
	}
	else
	{
		QSETF(G->self, fld::modelindex, 797188, G->cu_modelindex_player);
		// if (self.cu_invincible_finished)
	}
	if (E(G->self)->cu_invincible_finished != 0.0f)
	{
		// if (self.cu_invincible_finished < time + 3)
		if (E(G->self)->cu_invincible_finished < (G->time + 3.0f))
		{
			// if (self.cu_invincible_time == 1)
			if (E(G->self)->cu_invincible_time == 1.0f)
			{
				// sprint (self, "Protection is almost burned out ...\n");
				qc::sprint(G->self, QSTR(75898, "Protection is almost burned out ...\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
				// sound (self, cu_CHAN_POWERUP, "items/protect2.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(54004, "items/protect2.wav"), 1.0f, G->TRUE_);
				// self.cu_invincible_time = time + 1;
				QSETF(G->self, fld::cu_invincible_time, 797213, G->time + 1.0f);
			}
			// if (self.cu_invincible_time < time)
			if (E(G->self)->cu_invincible_time < G->time)
			{
				// self.cu_invincible_time = time + 1;
				QSETF(G->self, fld::cu_invincible_time, 797219, G->time + 1.0f);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
			}
			// if (self.cu_invincible_finished < time)
		}
		if (E(G->self)->cu_invincible_finished < G->time)
		{
			// self.items = cu_not(self.items, cu_IT_INVULNERABILITY);
			F(OFS_RETURN) = qc::cu_not(E(G->self)->items, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
			QSETF(G->self, fld::items, 797230, F(OFS_RETURN));
			// self.cu_invincible_time = 0;
			QSETF(G->self, fld::cu_invincible_time, 797232, 0.0f);
			// self.cu_invincible_finished = 0;
			QSETF(G->self, fld::cu_invincible_finished, 797234, 0.0f);
		}
		// if (self.cu_invincible_finished > time)
		if (E(G->self)->cu_invincible_finished > G->time)
		{
			// self.effects = self.effects | cu_EF_DIMLIGHT;
			QSETF(G->self, fld::effects, 797241, (float)((int)E(G->self)->effects | (int)G->FL_CLIENT_));
			// else
			// self.effects = self.effects - (self.effects & cu_EF_DIMLIGHT);
		}
		else
		{
			t0 = E(G->self)->effects - (float)((int)E(G->self)->effects & (int)G->FL_CLIENT_);
			QSETF(G->self, fld::effects, 797248, t0);
			// if (self.cu_super_damage_finished)
		}
	}
	if (E(G->self)->cu_super_damage_finished != 0.0f)
	{
		// if (self.cu_super_damage_finished < time + 3)
		if (E(G->self)->cu_super_damage_finished < (G->time + 3.0f))
		{
			// if (self.cu_super_time == 1)
			if (E(G->self)->cu_super_time == 1.0f)
			{
				// sprint (self, "Quad damage's power weakens ...\n");
				qc::sprint(G->self, QSTR(75899, "Quad damage's power weakens ...\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
				// sound (self, cu_CHAN_POWERUP, "items/damage2.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(54017, "items/damage2.wav"), 1.0f, G->TRUE_);
				// self.cu_super_time = time + 1;
				QSETF(G->self, fld::cu_super_time, 797273, G->time + 1.0f);
			}
			// if (self.cu_super_time < time)
			if (E(G->self)->cu_super_time < G->time)
			{
				// self.cu_super_time = time + 1;
				QSETF(G->self, fld::cu_super_time, 797279, G->time + 1.0f);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
			}
			// if (self.cu_super_damage_finished < time)
		}
		if (E(G->self)->cu_super_damage_finished < G->time)
		{
			// self.items = cu_not(self.items, cu_IT_QUAD);
			F(OFS_RETURN) = qc::cu_not(E(G->self)->items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
			QSETF(G->self, fld::items, 797290, F(OFS_RETURN));
			// self.cu_super_damage_finished = 0;
			QSETF(G->self, fld::cu_super_damage_finished, 797292, 0.0f);
			// self.cu_super_time = 0;
			QSETF(G->self, fld::cu_super_time, 797294, 0.0f);
		}
		// if (self.cu_super_damage_finished > time)
		if (E(G->self)->cu_super_damage_finished > G->time)
		{
			// self.effects = self.effects | cu_EF_DIMLIGHT;
			QSETF(G->self, fld::effects, 797301, (float)((int)E(G->self)->effects | (int)G->FL_CLIENT_));
			// else
			// self.effects = self.effects - (self.effects & cu_EF_DIMLIGHT);
		}
		else
		{
			t0 = E(G->self)->effects - (float)((int)E(G->self)->effects & (int)G->FL_CLIENT_);
			QSETF(G->self, fld::effects, 797308, t0);
			// if (self.cu_radsuit_finished)
		}
	}
	if (E(G->self)->cu_radsuit_finished != 0.0f)
	{
		// self.cu_air_finished = time + 12;  // don't drown
		QSETF(G->self, fld::cu_air_finished, 797314, G->time + 12.0f);
		// if (self.cu_radsuit_finished < time + 3)
		if (E(G->self)->cu_radsuit_finished < (G->time + 3.0f))
		{
			// if (self.cu_rad_time == 1)
			if (E(G->self)->cu_rad_time == 1.0f)
			{
				// sprint (self, "Air supply in Biosuit expiring ...\n");
				qc::sprint(G->self, QSTR(75900, "Air supply in Biosuit expiring ...\n"));
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
				// sound (self, cu_CHAN_POWERUP, "items/suit2.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self, G->AID_LAVA_NAILS_, QSTR(54008, "items/suit2.wav"), 1.0f, G->TRUE_);
				// self.cu_rad_time = time + 1;
				QSETF(G->self, fld::cu_rad_time, 797336, G->time + 1.0f);
			}
			// if (self.cu_rad_time < time)
			if (E(G->self)->cu_rad_time < G->time)
			{
				// self.cu_rad_time = time + 1;
				QSETF(G->self, fld::cu_rad_time, 797342, G->time + 1.0f);
				// stuffcmd (self, "bf\n");
				qc::stuffcmd(G->self, QSTR(53897, "bf\n"));
			}
			// if (self.cu_radsuit_finished < time)
		}
		if (E(G->self)->cu_radsuit_finished < G->time)
		{
			// self.items = self.items - cu_IT_SUIT;
			QSETF(G->self, fld::items, 797352, E(G->self)->items - G->QVR_VRBITS0_OFFHAND_PRIMARY_);
			// self.cu_rad_time = 0;
			QSETF(G->self, fld::cu_rad_time, 797354, 0.0f);
			// self.cu_radsuit_finished = 0;
			QSETF(G->self, fld::cu_radsuit_finished, 797356, 0.0f);
		}
		// }
	}
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1529
void cu_ClientObituary (float cu_dmgtype)
{
	QCPP_ENTERF(22175, 1);
	float cu_rnum, t0, t1;
	int cu_deathstring = I(77376); // (read before written on a path: the VM's slot)
	int cu_deathstring2 = I(77377); // (read before written on a path: the VM's slot)
	int cu_attacker, cu_e;
	// cu_rnum = random();
	cu_rnum = qbi::random();
	// entity cu_attacker = self.enemy;
	cu_attacker = E(G->self)->enemy;
	// if (coop == 1 && mapname != "start")
	t1 = QCPP_SNE(G->mapname, QSTR(54065, "start"));
	if ((G->coop == 1.0f) && t1)
	{
		// cu_e = nextent(world);
		cu_e = QBUILTINI(qb::nextent, G->world);
		// while (cu_e.flags & cu_FL_CLIENT)
		for (;;)
		{
			QCPP_LOOP(4);
			if (!((float)((int)E(cu_e)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
			// if (cu_e != self)
			if (cu_e != G->self)
			{
				// if (cu_clientsAlive == 1)
				if (G->cu_clientsAlive == 1.0f)
				{
					// cu_centerprint2(cu_e, self.netname, " is down -\nthere's no one left but you!");
					QBUILTIN(qb::cu_centerprint2, cu_e, QF(E(G->self)->netname), QSTR(75901, " is down -\nthere's no one left but you!"));
					// else
					// cu_centerprint2(cu_e, self.netname, " is down!");
				}
				else
				{
					QBUILTIN(qb::cu_centerprint2, cu_e, QF(E(G->self)->netname), QSTR(75902, " is down!"));
					// cu_e = nextent(cu_e);
				}
			}
			cu_e = QBUILTINI(qb::nextent, cu_e);
		}
		// }
	}
	// if (self.dmg_inflictor.cu_type == "explobox")
	if (QCPP_SEQ(E(E(G->self)->dmg_inflictor)->cu_type, QSTR(75710, "explobox")))
	{
		// bprint(self.netname);
		QBUILTIN(qb::bprint, QF(E(G->self)->netname));
		// bprint(" ");
		QBUILTIN(qb::bprint, QSTR(53739, " "));
		// bprint(self.dmg_inflictor.deathtype);
		QBUILTIN(qb::bprint, QF(E(E(G->self)->dmg_inflictor)->deathtype));
		// bprint("\n");
		QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.deathtype != cu_string_null && cu_attacker.classname != "player" )
	t0 = QCPP_SNE(E(cu_attacker)->deathtype, G->cu_string_null);
	if (QI(t0))
	{
		t1 = QCPP_SNE(E(cu_attacker)->classname, QSTR(53483, "player"));
	}
	if (t0 && t1)
	{
		// bprint(self.netname);
		QBUILTIN(qb::bprint, QF(E(G->self)->netname));
		// bprint(" ");
		QBUILTIN(qb::bprint, QSTR(53739, " "));
		// bprint(cu_attacker.deathtype);
		QBUILTIN(qb::bprint, QF(E(cu_attacker)->deathtype));
		// bprint("\n");
		QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		// if (deathmatch && (cu_attacker.classname == "trigger_void" || cu_attacker.classname == "func_void"))
		t0 = G->deathmatch != 0.0f;
		if (QI(t0))
		{
			t0 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(75903, "trigger_void"));
			if (!QI(t0))
			{
				t1 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(75708, "func_void"));
			}
			t0 = t0 || t1;
		}
		if (G->deathmatch && t0)
		{
			// self.frags = self.frags - 1;
			QSETF(G->self, fld::frags, 797431, E(G->self)->frags - 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "teledeath")
	if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// bprint (self.netname);
		QBUILTIN(qb::bprint, QF(E(G->self)->netname));
		// bprint (" was telefragged by ");
		QBUILTIN(qb::bprint, QSTR(56629, " was telefragged by "));
		// bprint (cu_attacker.owner.netname);
		QBUILTIN(qb::bprint, QF(E(E(cu_attacker)->owner)->netname));
		// bprint ("\n");
		QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// cu_attacker.owner.frags = cu_attacker.owner.frags + 1;
			QSETF(E(cu_attacker)->owner, fld::frags, 797452, E(E(cu_attacker)->owner)->frags + 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "trigger_void" || cu_attacker.classname == "func_void")
	t0 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(75903, "trigger_void"));
	if (!QI(t0))
	{
		t1 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(75708, "func_void"));
	}
	if (t0 || t1)
	{
		// bprint (self.netname);
		QBUILTIN(qb::bprint, QF(E(G->self)->netname));
		// bprint (" was lost to the void\n");
		QBUILTIN(qb::bprint, QSTR(75904, " was lost to the void\n"));
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// self.frags = self.frags - 1;
			QSETF(G->self, fld::frags, 797470, E(G->self)->frags - 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "teledeath2")
	if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(56630, "teledeath2")))
	{
		// bprint ("Satan's power deflects ");
		QBUILTIN(qb::bprint, QSTR(56631, "Satan's power deflects "));
		// bprint (self.netname);
		QBUILTIN(qb::bprint, QF(E(G->self)->netname));
		// bprint ("'s telefrag\n");
		QBUILTIN(qb::bprint, QSTR(56632, "'s telefrag\n"));
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// self.frags = self.frags - 1;
			QSETF(G->self, fld::frags, 797486, E(G->self)->frags - 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "player")
	if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(53483, "player")))
	{
		// if (self == cu_attacker)
		if (G->self == cu_attacker)
		{
			// cu_attacker.frags = cu_attacker.frags - 1;
			t1 = QF(QCPP_ADDRESS(cu_attacker, fld::frags, 797496));
			QCPP_STOREP(QI(t1), QI(E(cu_attacker)->frags - 1.0f));
			// bprint (self.netname);
			QBUILTIN(qb::bprint, QF(E(G->self)->netname));
			// if (self.weapon == cu_IT_LIGHTNING && self.waterlevel >= cu_WL_WAIST)
			t0 = E(G->self)->weapon == G->QVR_VRBITS0_OFFHAND_RELOADING_;
			if (QI(t0))
			{
				t1 = E(G->self)->waterlevel >= G->VR_ATT_DAGGER_;
			}
			if (t0 && t1)
			{
				// bprint (" discharges into the water\n");
				QBUILTIN(qb::bprint, QSTR(75905, " discharges into the water\n"));
				// return;
				QCPP_LEAVE(); return;
			}
			// if (self.weapon == cu_IT_GRENADE_LAUNCHER)
			if (E(G->self)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
			{
				// bprint (" tries to put the pin back in\n");
				QBUILTIN(qb::bprint, QSTR(56634, " tries to put the pin back in\n"));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (self.weapon == cu_IT_ROCKET_LAUNCHER)
			if (E(G->self)->weapon == G->FL_MONSTER_)
			{
				// if (random() < 0.5)
				t0 = qbi::random() < 0.5f;
				if (QI(t0))
				{
					// bprint (" rocket-jumps into the next world\n");
					QBUILTIN(qb::bprint, QSTR(75906, " rocket-jumps into the next world\n"));
					// else
					goto s797542;
				}
				// bprint (" is no rocket surgeon\n");
				QBUILTIN(qb::bprint, QSTR(75907, " is no rocket surgeon\n"));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (self.dmg_inflictor.deathtype != cu_string_null)
			if (QI(QCPP_SNE(E(E(G->self)->dmg_inflictor)->deathtype, G->cu_string_null)))
			{
				// bprint(" ");
				QBUILTIN(qb::bprint, QSTR(53739, " "));
				// bprint(self.dmg_inflictor.deathtype);
				QBUILTIN(qb::bprint, QF(E(E(G->self)->dmg_inflictor)->deathtype));
				// bprint("\n");
				QBUILTIN(qb::bprint, QSTR(53510, "\n"));
				// return;
				QCPP_LEAVE(); return;
			}
			// bprint (" becomes bored with life\n");
			QBUILTIN(qb::bprint, QSTR(56637, " becomes bored with life\n"));
			// return;
s797542:
			QCPP_LEAVE(); return;
		}
		// if ( (teamplay == 2) && (self.team > 0) && (self.team == cu_attacker.team) )
		t0 = G->teamplay == 2.0f;
		if (QI(t0))
		{
			t1 = E(G->self)->team > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->self)->team == E(cu_attacker)->team;
		}
		if (t0 && t1)
		{
			// if (cu_rnum < 0.25)
			if (cu_rnum < 0.25f)
			{
				// cu_deathstring = " mows down a teammate\n";
				cu_deathstring = QSTR(56639, " mows down a teammate\n");
				// else if (cu_rnum < 0.50)
			}
			else if (cu_rnum < 0.5f)
			{
				// cu_deathstring = " checks their glasses\n";
				cu_deathstring = QSTR(75908, " checks their glasses\n");
				// else if (cu_rnum < 0.75)
			}
			else if (cu_rnum < 0.75f)
			{
				// cu_deathstring = " gets a frag for the other team\n";
				cu_deathstring = QSTR(56641, " gets a frag for the other team\n");
				// else
				// cu_deathstring = " loses another friend\n";
			}
			else
			{
				cu_deathstring = QSTR(56642, " loses another friend\n");
				// bprint (cu_attacker.netname);
			}
			QBUILTIN(qb::bprint, QF(E(cu_attacker)->netname));
			// bprint (cu_deathstring);
			QBUILTIN(qb::bprint, cu_deathstring);
			// if (deathmatch)
			if (G->deathmatch != 0.0f)
			{
				// cu_attacker.frags = cu_attacker.frags - 1;
				QSETF(cu_attacker, fld::frags, 797575, E(cu_attacker)->frags - 1.0f);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if (deathmatch)
		if (G->deathmatch != 0.0f)
		{
			// cu_attacker.frags = cu_attacker.frags + 1;
			QSETF(cu_attacker, fld::frags, 797582, E(cu_attacker)->frags + 1.0f);
		}
		// cu_rnum = cu_attacker.weapon;
		cu_rnum = E(cu_attacker)->weapon;
		// if (cu_rnum == cu_IT_AXE)
		if (cu_rnum == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
		{
			// if (random() < 0.5)
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// cu_deathstring = " was axe-murdered by ";
				cu_deathstring = QSTR(75909, " was axe-murdered by ");
				// else
				// cu_deathstring = " got the chop from ";
			}
			else
			{
				cu_deathstring = QSTR(75910, " got the chop from ");
				// cu_deathstring2 = "\n";
			}
			cu_deathstring2 = QSTR(53510, "\n");
		}
		// if (cu_rnum == cu_IT_SHOTGUN)
		if (cu_rnum == G->TRUE_)
		{
			// cu_deathstring = " chewed on ";
			cu_deathstring = QSTR(56616, " chewed on ");
			// cu_deathstring2 = "'s boomstick\n";
			cu_deathstring2 = QSTR(56617, "'s boomstick\n");
		}
		// if (cu_rnum == cu_IT_SUPER_SHOTGUN)
		if (cu_rnum == G->VR_ATT_DAGGER_)
		{
			// cu_deathstring = " ate 2 loads of ";
			cu_deathstring = QSTR(56618, " ate 2 loads of ");
			// cu_deathstring2 = "'s buckshot\n";
			cu_deathstring2 = QSTR(56619, "'s buckshot\n");
		}
		// if (cu_rnum == cu_IT_NAILGUN)
		if (cu_rnum == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// cu_deathstring = " was nailed by ";
			cu_deathstring = QSTR(56620, " was nailed by ");
			// cu_deathstring2 = "\n";
			cu_deathstring2 = QSTR(53510, "\n");
		}
		// if (cu_rnum == cu_IT_SUPER_NAILGUN)
		if (cu_rnum == G->FL_CLIENT_)
		{
			// cu_deathstring = " was punctured by ";
			cu_deathstring = QSTR(56621, " was punctured by ");
			// cu_deathstring2 = "\n";
			cu_deathstring2 = QSTR(53510, "\n");
		}
		// if (cu_rnum == cu_IT_GRENADE_LAUNCHER)
		if (cu_rnum == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		{
			// cu_deathstring = " eats ";
			cu_deathstring = QSTR(56622, " eats ");
			// cu_deathstring2 = "'s pineapple\n";
			cu_deathstring2 = QSTR(56623, "'s pineapple\n");
			// if (self.health < -40)
			if (E(G->self)->health < -40.0f)
			{
				// cu_deathstring = " was gibbed by ";
				cu_deathstring = QSTR(56650, " was gibbed by ");
				// cu_deathstring2 = "'s grenade\n";
				cu_deathstring2 = QSTR(56651, "'s grenade\n");
			}
			// if (cu_rnum == cu_IT_ROCKET_LAUNCHER)
		}
		if (cu_rnum == G->FL_MONSTER_)
		{
			// cu_deathstring = " rides ";
			cu_deathstring = QSTR(56624, " rides ");
			// cu_deathstring2 = "'s rocket\n";
			cu_deathstring2 = QSTR(56625, "'s rocket\n");
			// if (self.health < -40)
			if (E(G->self)->health < -40.0f)
			{
				// cu_deathstring = " was gibbed by ";
				cu_deathstring = QSTR(56650, " was gibbed by ");
				// cu_deathstring2 = "'s rocket\n" ;
				cu_deathstring2 = QSTR(56625, "'s rocket\n");
			}
			// if (cu_rnum == cu_IT_LIGHTNING)
		}
		if (cu_rnum == G->QVR_VRBITS0_OFFHAND_RELOADING_)
		{
			// cu_deathstring = " accepts ";
			cu_deathstring = QSTR(56626, " accepts ");
			// if (cu_attacker.waterlevel >= cu_WL_WAIST)
			if (E(cu_attacker)->waterlevel >= G->VR_ATT_DAGGER_)
			{
				// cu_deathstring2 = "'s discharge\n";
				cu_deathstring2 = QSTR(56652, "'s discharge\n");
				// else
				// cu_deathstring2 = "'s shaft\n";
			}
			else
			{
				cu_deathstring2 = QSTR(56627, "'s shaft\n");
				// bprint (self.netname);
			}
		}
		QBUILTIN(qb::bprint, QF(E(G->self)->netname));
		// bprint (cu_deathstring);
		QBUILTIN(qb::bprint, cu_deathstring);
		// bprint (cu_attacker.netname);
		QBUILTIN(qb::bprint, QF(E(cu_attacker)->netname));
		// bprint (cu_deathstring2);
		QBUILTIN(qb::bprint, cu_deathstring2);
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint (self.netname);
	QBUILTIN(qb::bprint, QF(E(G->self)->netname));
	// if (cu_attacker.flags & cu_FL_MONSTER)
	if ((float)((int)E(cu_attacker)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// bprint (" was uninsured\n");
		QBUILTIN(qb::bprint, QSTR(75911, " was uninsured\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "explo_box")
	if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(55113, "explo_box")))
	{
		// bprint (" blew up\n");
		QBUILTIN(qb::bprint, QSTR(56668, " blew up\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.solid == cu_SOLID_BSP && cu_attacker != world || (cu_dmgtype & cu_DMGTYPE_CRUSH) )
	t0 = (E(cu_attacker)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (cu_attacker != G->world);
	t1 = (float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (t0 || t1)
	{
		// bprint (" was squished\n");
		QBUILTIN(qb::bprint, QSTR(56669, " was squished\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "trap_shooter" || cu_attacker.classname == "trap_spikeshooter")
	t0 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(56606, "trap_shooter"));
	if (!QI(t0))
	{
		t1 = QCPP_SEQ(E(cu_attacker)->classname, QSTR(56608, "trap_spikeshooter"));
	}
	if (t0 || t1)
	{
		// bprint (" was spiked\n");
		QBUILTIN(qb::bprint, QSTR(56607, " was spiked\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "fireball")
	if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(55310, "fireball")))
	{
		// bprint (" ate a lavaball\n");
		QBUILTIN(qb::bprint, QSTR(56609, " ate a lavaball\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_attacker.classname == "trigger_changelevel")
	if (QCPP_SEQ(E(cu_attacker)->classname, QSTR(55380, "trigger_changelevel")))
	{
		// bprint (" tried to leave\n");
		QBUILTIN(qb::bprint, QSTR(56610, " tried to leave\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_dmgtype & cu_DMGTYPE_DROWNING)
	if ((float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// bprint (" sleeps with the fishes\n");
			QBUILTIN(qb::bprint, QSTR(56677, " sleeps with the fishes\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// bprint (" sucks it down\n");
		QBUILTIN(qb::bprint, QSTR(56678, " sucks it down\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (cu_dmgtype & cu_DMGTYPE_SLIME)
	if ((float)((int)cu_dmgtype & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// bprint (" gulped a load of slime\n");
			QBUILTIN(qb::bprint, QSTR(56679, " gulped a load of slime\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// bprint (" can't exist on slime alone\n");
		QBUILTIN(qb::bprint, QSTR(56680, " can't exist on slime alone\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (cu_dmgtype & cu_DMGTYPE_LAVA)
	if ((float)((int)cu_dmgtype & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// if (self.waterlevel < cu_WL_EYES)
		if (E(G->self)->waterlevel < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// bprint (" burst into flames\n");
			QBUILTIN(qb::bprint, QSTR(56682, " burst into flames\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if (random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// bprint (" turned into hot slag\n");
			QBUILTIN(qb::bprint, QSTR(56683, " turned into hot slag\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// bprint (" visits the Volcano God\n");
		QBUILTIN(qb::bprint, QSTR(56684, " visits the Volcano God\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (cu_dmgtype & cu_DMGTYPE_FALLING)
	if ((float)((int)cu_dmgtype & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// bprint (" cratered\n");
			QBUILTIN(qb::bprint, QSTR(75912, " cratered\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// bprint (" fell to their death\n");
		QBUILTIN(qb::bprint, QSTR(75913, " fell to their death\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint (" died\n");
	QBUILTIN(qb::bprint, QSTR(56685, " died\n"));
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_player_start (1 0 0) (-16 -16 -24) (16 16 24) 
The normal starting point for a level. Only one is allowed. Will fire its targets when a player is spawned here, with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
*/
// copper/cu_client.qc:1833
void cu_info_player_start ()
{
	QCPP_ENTERF(22176, 4);
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX); // for telefrag testing
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 797755, E(G->self)->angles);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_player_start2 (1 0 0) (-16 -16 -24) (16 16 24) 
Only used on start map for the return point from an episode. Will fire its targets when a player is spawned here, with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
"svflags" set the bits for a specific set of runes/serverflags you want to test
"style" how to interpret svflags:
	0: player will spawn here if they have any of the runes in svflags
	1: player will only spawn here if they have all of them
	2: player will NOT spawn here if they have any of them
*/
// copper/cu_client.qc:1886
void cu_info_player_start2 ()
{
	QCPP_ENTERF(22177, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX); // for telefrag testing
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 797764, E(G->self)->angles);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// if (!self.cu_svflags)
	if (!QI(E(G->self)->cu_jump_flag))
	{
		// self.cu_svflags = 2097151; // all bits up to 21
		QSETF(G->self, fld::cu_svflags, 797769, 2097151.0f);
	}
	// if (self.style < 0 || self.style > 2)
	t0 = QI(E(G->self)->style < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->style > 2.0f;
	}
	if (QF(t0) || t1)
	{
		// self.style = 0;
		QSETF(G->self, fld::style, 797778, 0.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_player_start_test (1 0 0) (-16 -16 -24) (16 16 24) USE
Debug starting point for a level.  Overrides info_player_start if present and 'USE' is checked, does nothing if 'USE' is not checked. Will fire its targets when a player is spawned, here with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
*/
// copper/cu_client.qc:1912
void cu_info_player_start_test ()
{
	QCPP_ENTERF(22178, 3);
	// if (!(self.spawnflags & 1))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 797788, E(G->self)->angles);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1921
void cu_testplayerstart ()
{
	QCPP_ENTERF(22179, 1);
	// void() cu_testplayerstart = {cu_info_player_start_test();} // back compat with old editors that use regioned compiles
	QCPP_CALL(797792, 0, qct::cu_info_player_start_test);
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_player_deathmatch (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for deathmatch games

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)
*/
// copper/cu_client.qc:1933
void cu_info_player_deathmatch ()
{
	QCPP_ENTERF(22180, 1);
	// cu_fog_fixKeys();
	QCPP_CALL(797794, 0, qct::cu_fog_fixKeys);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1940
void cu_coop_lock (float cu_unlock)
{
	QCPP_ENTERF(22181, 2);
	// if (cu_unlock)
	if (cu_unlock != 0.0f)
	{
		// self.classname = "info_player_coop";
		QSETI(G->self, fld::classname, 797798, QSTR(55342, "info_player_coop"));
		// }
		QCPP_LEAVE(); return;
	}
	// self.classname = "info_player_coop_notyet";
	QSETI(G->self, fld::classname, 797801, QSTR(75915, "info_player_coop_notyet"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_client.qc:1948
void cu_coop_enable ()
{
	QCPP_ENTERF(22182, 5);
	// self.classname = "info_player_coop";
	QSETI(G->self, fld::classname, 797804, QSTR(55342, "info_player_coop"));
	// self.use = cu_SUB_Null;
	QSETI(G->self, fld::use, 797806, G->cu_SUB_Null);
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED info_player_coop (1 0 1) (-16 -16 -24) (16 16 24) TRIGGER_FIRST
Potential spawning position(s) for coop games. Will fire its targets when a player is spawned here, with player as activator.

"angle" viewing angle when spawning
"fog_color"/"fog_density"/"fog_sky" set the fog when spawning at this spot (fog_sky 0 = no change, -1 = clear to 0)

TRIGGER_FIRST - this start won't be used to spawn coop players until triggered, so respawning players don't have to walk all the way back to the action
*/
// copper/cu_client.qc:1969
void cu_info_player_coop ()
{
	QCPP_ENTERF(22183, 7);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 797810, E(G->self)->angles);
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.classname = "info_player_coop_notyet";
		QSETI(G->self, fld::classname, 797816, QSTR(75915, "info_player_coop_notyet"));
		// self.use = cu_coop_enable;
		QSETI(G->self, fld::use, 797818, G->cu_coop_enable);
	}
	// self.cu_lock = cu_coop_lock;
	QSETI(G->self, fld::cu_lock, 797820, G->cu_coop_lock);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// setsize(self,cu_VEC_HULL_MIN,cu_VEC_HULL_MAX); // for telefrag testing
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SetChangeParms ()
{
	float *const qg = qcvm->globals;
	qc::cu_SetChangeParms ();
	QCPP_DONEG();
}
void cu_SetNewParms ()
{
	float *const qg = qcvm->globals;
	qc::cu_SetNewParms ();
	QCPP_DONEG();
}
void cu_SetCoopParms ()
{
	float *const qg = qcvm->globals;
	qc::cu_SetCoopParms ();
	QCPP_DONEG();
}
void cu_DecodeLevelParms ()
{
	float *const qg = qcvm->globals;
	qc::cu_DecodeLevelParms ();
	QCPP_DONEG();
}
void cu_autosave ()
{
	float *const qg = qcvm->globals;
	qc::cu_autosave (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_get_closest_client ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_get_closest_client ();
}
void cu_get_next_client ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_get_next_client (I(OFS_PARM0));
}
void cu_TransferKeys ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_TransferKeys ();
}
void cu_set_respawn_delay ()
{
	float *const qg = qcvm->globals;
	qc::cu_set_respawn_delay ();
	QCPP_DONEG();
}
void cu_clear_respawning_flag_do ()
{
	float *const qg = qcvm->globals;
	qc::cu_clear_respawning_flag_do ();
	QCPP_DONEG();
}
void cu_clear_respawning_flag ()
{
	float *const qg = qcvm->globals;
	qc::cu_clear_respawning_flag ();
	QCPP_DONEG();
}
void cu_restart ()
{
	float *const qg = qcvm->globals;
	qc::cu_restart ();
	QCPP_DONEG();
}
void cu_respawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_respawn ();
	QCPP_DONEG();
}
void cu_NextCoopStart ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_NextCoopStart (I(OFS_PARM0));
}
void cu_SelectSpawnPoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_SelectSpawnPoint ();
}
void cu_PutClientInServer ()
{
	float *const qg = qcvm->globals;
	qc::cu_PutClientInServer ();
	QCPP_DONEG();
}
void cu_NextLevel ()
{
	float *const qg = qcvm->globals;
	qc::cu_NextLevel ();
	QCPP_DONEG();
}
void cu_CheckRules ()
{
	float *const qg = qcvm->globals;
	qc::cu_CheckRules ();
	QCPP_DONEG();
}
void cu_PlayerHealthTick ()
{
	float *const qg = qcvm->globals;
	qc::cu_PlayerHealthTick ();
	QCPP_DONEG();
}
void cu_IntermissionThink ()
{
	float *const qg = qcvm->globals;
	qc::cu_IntermissionThink ();
	QCPP_DONEG();
}
void cu_PlayerDeathThink ()
{
	float *const qg = qcvm->globals;
	qc::cu_PlayerDeathThink ();
	QCPP_DONEG();
}
void cu_PlayerJump ()
{
	float *const qg = qcvm->globals;
	qc::cu_PlayerJump ();
	QCPP_DONEG();
}
void cu_WaterTest ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_WaterTest ();
	QSETV(OFS_RETURN, r);
}
void cu_PlayerWaterTest ()
{
	float *const qg = qcvm->globals;
	qc::cu_PlayerWaterTest ();
	QCPP_DONEG();
}
void cu_WaterMove ()
{
	float *const qg = qcvm->globals;
	qc::cu_WaterMove ();
	QCPP_DONEG();
}
void cu_CheckWaterJump ()
{
	float *const qg = qcvm->globals;
	qc::cu_CheckWaterJump ();
	QCPP_DONEG();
}
void cu_CheckPowerups ()
{
	float *const qg = qcvm->globals;
	qc::cu_CheckPowerups ();
	QCPP_DONEG();
}
void cu_ClientObituary ()
{
	float *const qg = qcvm->globals;
	qc::cu_ClientObituary (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_info_player_start ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_player_start ();
	QCPP_DONEG();
}
void cu_info_player_start2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_player_start2 ();
	QCPP_DONEG();
}
void cu_info_player_start_test ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_player_start_test ();
	QCPP_DONEG();
}
void cu_testplayerstart ()
{
	float *const qg = qcvm->globals;
	qc::cu_testplayerstart ();
	QCPP_DONEG();
}
void cu_info_player_deathmatch ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_player_deathmatch ();
	QCPP_DONEG();
}
void cu_coop_lock ()
{
	float *const qg = qcvm->globals;
	qc::cu_coop_lock (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_coop_enable ()
{
	float *const qg = qcvm->globals;
	qc::cu_coop_enable ();
	QCPP_DONEG();
}
void cu_info_player_coop ()
{
	float *const qg = qcvm->globals;
	qc::cu_info_player_coop ();
	QCPP_DONEG();
}
} // namespace qct
