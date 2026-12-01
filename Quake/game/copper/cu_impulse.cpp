// cu_impulse.cpp -- the game code of QuakeC's copper/cu_impulse.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_impulse.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_Cheat_Keys = 22134;
constexpr int cu_Cheat_Items = 22135;
constexpr int cu_Cheat_Genocide = 22136;
constexpr int cu_Cheat_Undying = 22137;
constexpr int cu_Cheat_Quad = 22138;
constexpr int cu_Cheat_Pent = 22139;
constexpr int cu_Cheat_Ring = 22140;
constexpr int cu_Cheat_Suit = 22141;
constexpr int cu_ServerflagsCommand = 22142;
constexpr int cu_ImpulseCommands = 22143;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm trigger_relay {75862}; // "trigger_relay"
constexpr game::StrImm undying_mode_disabled_nl {75863}; // "Undying mode disabled\n"
constexpr game::StrImm undying_mode_enabled_nl {75864}; // "Undying mode enabled\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_impulse.qc:17
void cu_Cheat_Keys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Keys);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// cu_key_give_silver(self);
	qc::cu_key_give_silver (self);
	// cu_key_give_gold(self);
	qc::cu_key_give_gold (self);
	// stuffcmd(self,"bf\n");
	qc::stuffcmd (self, qstr::bf_nl);
	// }
}

// copper/cu_impulse.qc:31
void cu_Cheat_Items (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Items);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// self.ammo_shells = cu_MAX_AMMO_SHELLS;
	self.set (&qfields::ammo_shells, G->VR_SHOVE_MINSPEED_);
	// self.ammo_nails = cu_MAX_AMMO_NAILS;
	self.set (&qfields::ammo_nails, G->MAX_CHARMER_DISTANCE_);
	// self.ammo_rockets = cu_MAX_AMMO_ROCKETS;
	self.set (&qfields::ammo_rockets, G->VR_SHOVE_MINSPEED_);
	// self.ammo_cells = cu_MAX_AMMO_CELLS;
	self.set (&qfields::ammo_cells, G->VR_SHOVE_MINSPEED_);
	// self.items = self.items |
	// cu_IT_AXE |
	// cu_IT_SHOTGUN |
	// cu_IT_SUPER_SHOTGUN |
	// cu_IT_NAILGUN |
	// cu_IT_SUPER_NAILGUN |
	// cu_IT_GRENADE_LAUNCHER |
	// cu_IT_ROCKET_LAUNCHER;
	self.set (&qfields::items,
	          (float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)self->items |
	                                                                                                (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) |
	                                                                                   (int)G->TRUE_) |
	                                                                      (int)G->VR_ATT_DAGGER_) |
	                                                         (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) |
	                                            (int)G->FL_CLIENT_) |
	                               (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) |
	                  (int)G->FL_MONSTER_));
	// self.items = self.items | cu_IT_LIGHTNING;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// cu_W_SetCurrentAmmo();
	qc::cu_W_SetCurrentAmmo (self);
	// cu_W_Select(cu_IT_ROCKET_LAUNCHER);
	qc::cu_W_Select (self, G->FL_MONSTER_);
	// stuffcmd(self,"bf\n");
	qc::stuffcmd (self, qstr::bf_nl);
	// }
}

// copper/cu_impulse.qc:62
void cu_Cheat_Genocide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Genocide);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	int cu_t;
	// cu_t = nextent(world);
	cu_t = bi::nextent (G->world).ofs ();
	// while(cu_t != world)
	for (;;)
	{
		frame.loop ();
		if (!(cu_t != G->world.ofs ()))
			break;
		// if(cu_t.cu_customflags & cu_CFL_SPAWNER)
		if ((float)((int)E (cu_t)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// cu_t.classname = "trigger_relay";
			Ent (cu_t).set (&qfields::classname, qstr::trigger_relay);
			// cu_t.count = 0;
			Ent (cu_t).set (&qfields::count, 0.0f);
			// cu_t.use = cu_trigger_relay_use;
			Ent (cu_t).set (&qfields::use, G->cu_trigger_relay_use);
			// cu_t.spawnflags = 0;
			Ent (cu_t).set (&qfields::spawnflags, 0.0f);
		}
		// cu_t = nextent(cu_t);
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
	// }
	// cu_t = nextent(world);
	cu_t = bi::nextent (G->world).ofs ();
	// while(cu_t != world)
	for (;;)
	{
		frame.loop ();
		if (!(cu_t != G->world.ofs ()))
			break;
		// if(cu_t.flags & cu_FL_MONSTER)
		if ((float)((int)E (cu_t)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (cu_t.think == cu_mon_spawner_tryspawn || cu_t.modelindex == 0 || cu_t.classname == cu_string_null )
			t0 = E (cu_t)->think == G->cu_mon_spawner_tryspawn;
			if (!QI (t0))
			{
				t1 = E (cu_t)->modelindex == 0.0f;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = QCPP_SEQ (E (cu_t)->classname, G->cu_string_null);
			}
			if (t0 || t1)
			{
				// remove(cu_t);
				bi::remove (Ent (cu_t));
				// else
				// cu_T_Damage(cu_t, self, self, cu_t.health, cu_DMGTYPE_SCRIPT);  // waurgh
			}
			else
			{
				qc::cu_T_Damage (Ent (cu_t), G->self, G->self, E (cu_t)->health, G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
				// cu_t = nextent(cu_t);
			}
		}
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
	// }
	// }
}

// copper/cu_impulse.qc:101
void cu_Cheat_Undying (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Undying);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// if(self.cu_customflags & cu_CFL_UNDYING)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		// sprint(self, "Undying mode disabled\n");
		qc::sprint (self, qstr::undying_mode_disabled_nl);
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_UNDYING);
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, G->QVR_VRBITS0_MAINHAND_RELOADING_));
		// return;
		return;
	}
	// sprint(self, "Undying mode enabled\n");
	qc::sprint (self, qstr::undying_mode_enabled_nl);
	// self.cu_customflags |= cu_CFL_UNDYING;
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
	// }
}

// copper/cu_impulse.qc:119
void cu_Cheat_Quad (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Quad);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// stuffcmd(self, "bf\n");
	qc::stuffcmd (self, qstr::bf_nl);
	// self.items = self.items | cu_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// cu_powerup_super_damage(self, 30);
	qc::cu_powerup_super_damage (self, 30.0f);
	// }
}

// copper/cu_impulse.qc:131
void cu_Cheat_Pent (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Pent);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// stuffcmd(self, "bf\n");
	qc::stuffcmd (self, qstr::bf_nl);
	// self.items = self.items | cu_IT_INVULNERABILITY;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// cu_powerup_invulnerability(self, 30);
	qc::cu_powerup_invulnerability (self, 30.0f);
	// }
}

// copper/cu_impulse.qc:143
void cu_Cheat_Ring (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Ring);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// stuffcmd(self, "bf\n");
	qc::stuffcmd (self, qstr::bf_nl);
	// self.items = self.items | cu_IT_INVISIBILITY;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// cu_powerup_invisibility(self, 30);
	qc::cu_powerup_invisibility (self, 30.0f);
	// }
}

// copper/cu_impulse.qc:155
void cu_Cheat_Suit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Suit);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// stuffcmd(self, "bf\n");
	qc::stuffcmd (self, qstr::bf_nl);
	// self.items = self.items | cu_IT_SUIT;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// cu_powerup_envirosuit(self, 30);
	qc::cu_powerup_envirosuit (self, 30.0f);
	// }
}

// copper/cu_impulse.qc:167
void cu_ServerflagsCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ServerflagsCommand);
	// serverflags = serverflags * 2 + 1;
	G->serverflags = (G->serverflags * 2.0f) + 1.0f;
	// cu_dev_serverflags();
	qc::cu_dev_serverflags ();
	// };
}

// copper/cu_impulse.qc:177
void cu_ImpulseCommands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ImpulseCommands);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!self.impulse) return;
	if (!QI (E (G->self)->impulse))
	{
		return;
	}
	// if (self.impulse < 9)
	if (E (G->self)->impulse < 9.0f)
	{
		// cu_W_ChangeWeapon();
		qc::cu_W_ChangeWeapon (game::self ());
		// else if (self.impulse >= 20 && self.impulse <= 39)
	}
	else
	{
		t0 = E (G->self)->impulse >= 20.0f;
		if (QI (t0))
		{
			t1 = E (G->self)->impulse <= 39.0f;
		}
		if (t0 && t1)
		{
			// cu_dev_impulse(self.impulse);
			qc::cu_dev_impulse (E (G->self)->impulse);
			// else switch(self.impulse)
		}
		else
		{
			t0 = E (G->self)->impulse;
			goto s795059;
			// cu_CycleWeaponCommand();
		s794982:
			frame.loop ();
			qc::cu_CycleWeaponCommand (game::self ());
			// break;
			goto s795128;
			// cu_CycleWeaponReverseCommand();
		s794984:
			frame.loop ();
			qc::cu_CycleWeaponReverseCommand (game::self ());
			// break;
			goto s795128;
			// cu_ServerflagsCommand();
		s794986:
			frame.loop ();
			qc::cu_ServerflagsCommand ();
			// break;
			goto s795128;
			// cu_W_SelectBestShotgun();
		s794988:
			frame.loop ();
			qc::cu_W_SelectBestShotgun (game::self ());
			// break;
			goto s795128;
			// cu_W_SelectBestNailgun();
		s794990:
			frame.loop ();
			qc::cu_W_SelectBestNailgun (game::self ());
			// break;
			goto s795128;
			// cu_W_SelectBestWeapon();
		s794992:
			frame.loop ();
			qc::cu_W_SelectBestWeapon (game::self ());
			// break;
			goto s795128;
			// cu_W_SelectLastWeapon();
		s794994:
			frame.loop ();
			qc::cu_W_SelectLastWeapon (game::self ());
			// break;
			goto s795128;
			// cu_dev_impulse_list();
		s794996:
			frame.loop ();
			qc::cu_dev_impulse_list ();
			// break;
			goto s795128;
			// cu_dev_i_cant_see();
		s794998:
			frame.loop ();
			qc::cu_dev_i_cant_see ();
			// break;
			goto s795128;
			// cu_dev_test();
		s795000:
			frame.loop ();
			qc::cu_dev_test (game::self ());
			// break;
			goto s795128;
			// cu_dev_add_meatball();
		s795002:
			frame.loop ();
			qc::cu_dev_add_meatball ();
			// break;
			goto s795128;
			// cu_dev_remove_meatball();
		s795004:
			frame.loop ();
			qc::cu_dev_remove_meatball ();
			// break;
			goto s795128;
			// cu_dev_invoke();
		s795006:
			frame.loop ();
			qc::cu_dev_invoke ();
			// break;
			goto s795128;
			// cu_dev_reveal();
		s795008:
			frame.loop ();
			qc::cu_dev_reveal (game::self ());
			// break;
			goto s795128;
			// cu_dev_trigger();
		s795010:
			frame.loop ();
			qc::cu_dev_trigger ();
			// break;
			goto s795128;
			// cu_dev_hitpoints();
		s795012:
			frame.loop ();
			qc::cu_dev_hitpoints ();
			// break;
			goto s795128;
			// cu_dev_serverflags();
		s795014:
			frame.loop ();
			qc::cu_dev_serverflags ();
			// break;
			goto s795128;
			// cu_dev_warp();
		s795016:
			frame.loop ();
			qc::cu_dev_warp (game::self ());
			// break;
			goto s795128;
			// cu_dev_whatami();
		s795018:
			frame.loop ();
			qc::cu_dev_whatami (game::self ());
			// break;
			goto s795128;
			// cu_dev_tracetest();
		s795020:
			frame.loop ();
			qc::cu_dev_tracetest (game::self ());
			// break;
			goto s795128;
			// coredump();
		s795022:
			frame.loop ();
			bi::coredump ();
			// break;
			goto s795128;
			// sound(self, cu_CHAN_VOICE, "player/tornoff2.wav", 1, cu_ATTN_STATIC);
		s795024:
			frame.loop ();
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_tornoff2_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// centerprint(self, cu_version_s);
			qc::centerprint (G->self, game::Str (G->cu_version_s));
			// break;
			goto s795128;
			// cu_Cheat_Items();
		s795034:
			frame.loop ();
			qc::cu_Cheat_Items (game::self ());
			// break;
			goto s795128;
			// cu_Cheat_Keys();
		s795036:
			frame.loop ();
			qc::cu_Cheat_Keys (game::self ());
			// break;
			goto s795128;
			// if(!deathmatch && !coop)
		s795038:
			frame.loop ();
			if ((!G->deathmatch) && (!G->coop))
			{
				// cu_Cheat_Genocide();
				qc::cu_Cheat_Genocide ();
				// break;
				goto s795128;
				// cu_dev_remaining_monsters();
			s795044:
				frame.loop ();
				qc::cu_dev_remaining_monsters ();
				// break;
				goto s795128;
				// cu_toggle_autosave();
			s795046:
				frame.loop ();
				qc::cu_toggle_autosave ();
				// break;
				goto s795128;
				// cu_Cheat_Undying();
			s795048:
				frame.loop ();
				qc::cu_Cheat_Undying (game::self ());
				// break;
				goto s795128;
				// cu_Cheat_Suit();
			s795050:
				frame.loop ();
				qc::cu_Cheat_Suit (game::self ());
				// break;
				goto s795128;
				// cu_Cheat_Pent();
			s795052:
				frame.loop ();
				qc::cu_Cheat_Pent (game::self ());
				// break;
				goto s795128;
				// cu_Cheat_Ring();
			s795054:
				frame.loop ();
				qc::cu_Cheat_Ring (game::self ());
				// break;
				goto s795128;
				// cu_Cheat_Quad();
			s795056:
				frame.loop ();
				qc::cu_Cheat_Quad (game::self ());
				// break;
				goto s795128;
				// else switch(self.impulse)
			s795059:
				if (t0 == 10.0f)
					goto s794982;
				if (t0 == 12.0f)
					goto s794984;
				if (t0 == 11.0f)
					goto s794986;
				if (t0 == 13.0f)
					goto s794988;
				if (t0 == 14.0f)
					goto s794990;
				if (t0 == 15.0f)
					goto s794992;
				if (t0 == 16.0f)
					goto s794994;
				if (t0 == 40.0f)
					goto s794996;
				if (t0 == 64.0f)
					goto s794998;
				if (t0 == 72.0f)
					goto s795000;
				if (t0 == 80.0f)
					goto s795002;
				if (t0 == 81.0f)
					goto s795004;
				if (t0 == 100.0f)
					goto s795006;
				if (t0 == 101.0f)
					goto s795008;
				if (t0 == 102.0f)
					goto s795010;
				if (t0 == 103.0f)
					goto s795012;
				if (t0 == 104.0f)
					goto s795014;
				if (t0 == 105.0f)
					goto s795016;
				if (t0 == 106.0f)
					goto s795018;
				if (t0 == 108.0f)
					goto s795020;
				if (t0 == 127.0f)
					goto s795022;
				if (t0 == 129.0f)
					goto s795022;
				if (t0 == 140.0f)
					goto s795024;
				if (t0 == 9.0f)
					goto s795034;
				if (t0 == 99.0f)
					goto s795036;
				if (t0 == 66.0f)
					goto s795038;
				if (t0 == 205.0f)
					goto s795038;
				if (t0 == 200.0f)
					goto s795044;
				if (t0 == 210.0f)
					goto s795046;
				if (t0 == 215.0f)
					goto s795048;
				if (t0 == 225.0f)
					goto s795050;
				if (t0 == 235.0f)
					goto s795052;
				if (t0 == 245.0f)
					goto s795054;
				if (t0 == 255.0f)
					goto s795056;
				// return;
				return;
			}
			// self.impulse = 0;
		}
	}
s795128:
	game::self ().set (&qfields::impulse, 0.0f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_Cheat_Keys ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Keys (game::self ());
	QCPP_DONEG ();
}
void cu_Cheat_Items ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Items (game::self ());
	QCPP_DONEG ();
}
void cu_Cheat_Genocide ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Genocide ();
	QCPP_DONEG ();
}
void cu_Cheat_Undying ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Undying (game::self ());
	QCPP_DONEG ();
}
void cu_Cheat_Quad ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Quad (game::self ());
	QCPP_DONEG ();
}
void cu_Cheat_Pent ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Pent (game::self ());
	QCPP_DONEG ();
}
void cu_Cheat_Ring ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Ring (game::self ());
	QCPP_DONEG ();
}
void cu_Cheat_Suit ()
{
	float* const qg = qcvm->globals;
	qc::cu_Cheat_Suit (game::self ());
	QCPP_DONEG ();
}
void cu_ServerflagsCommand ()
{
	float* const qg = qcvm->globals;
	qc::cu_ServerflagsCommand ();
	QCPP_DONEG ();
}
void cu_ImpulseCommands ()
{
	float* const qg = qcvm->globals;
	qc::cu_ImpulseCommands ();
	QCPP_DONEG ();
}
} // namespace qct
