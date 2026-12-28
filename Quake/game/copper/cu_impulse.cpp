// cu_impulse.cpp -- the game code of QuakeC's copper/cu_impulse.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_impulse.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
constexpr int cu_mon_spawner_tryspawn = 22325;
constexpr int cu_trigger_relay_use = 22495;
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
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::cu_key_give_silver (self);
	qc::cu_key_give_gold (self);
	qc::stuffcmd (self, qstr::bf_nl);
}

// copper/cu_impulse.qc:31
void cu_Cheat_Items (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Items);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	self.set (&qfields::ammo_shells, qk::cu_MAX_AMMO_SHELLS);
	self.set (&qfields::ammo_nails, qk::cu_MAX_AMMO_NAILS);
	self.set (&qfields::ammo_rockets, qk::cu_MAX_AMMO_ROCKETS);
	self.set (&qfields::ammo_cells, qk::cu_MAX_AMMO_CELLS);
	self.set (&qfields::items,
	          (float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)self->items |
	                                                                                                (int)qk::IT_AXE) |
	                                                                                   (int)qk::IT_SHOTGUN) |
	                                                                      (int)qk::IT_SUPER_SHOTGUN) |
	                                                         (int)qk::IT_NAILGUN) |
	                                            (int)qk::IT_SUPER_NAILGUN) |
	                               (int)qk::IT_GRENADE_LAUNCHER) |
	                  (int)qk::IT_ROCKET_LAUNCHER));
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_LIGHTNING));
	qc::cu_W_SetCurrentAmmo (self);
	qc::cu_W_Select (self, qk::IT_ROCKET_LAUNCHER);
	qc::stuffcmd (self, qstr::bf_nl);
}

// copper/cu_impulse.qc:62
void cu_Cheat_Genocide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Genocide);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int cu_t = bi::nextent (G->world).ofs ();
	while (frame.turn () && (cu_t != G->world.ofs ()))
	{
		if ((float)((int)E (cu_t)->cu_customflags & (int)qk::cu_CFL_SPAWNER) != 0.0f)
		{
			Ent (cu_t).set (&qfields::classname, qstr::trigger_relay);
			Ent (cu_t).set (&qfields::count, 0.0f);
			Ent (cu_t).set (&qfields::use, game::Fn (fnum::cu_trigger_relay_use));
			Ent (cu_t).set (&qfields::spawnflags, 0.0f);
		}
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
	cu_t = bi::nextent (G->world).ofs ();
	while (frame.turn () && (cu_t != G->world.ofs ()))
	{
		if ((float)((int)E (cu_t)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			float t0 = E (cu_t)->think == game::Fn (fnum::cu_mon_spawner_tryspawn);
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
				bi::remove (Ent (cu_t));
				// waurgh
			}
			else
			{
				qc::cu_T_Damage (Ent (cu_t), G->self, G->self, E (cu_t)->health, qk::cu_DMGTYPE_SCRIPT);
			}
		}
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
}

// copper/cu_impulse.qc:101
void cu_Cheat_Undying (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Undying);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_UNDYING) != 0.0f)
	{
		qc::sprint (self, qstr::undying_mode_disabled_nl);
		self.set (&qfields::cu_customflags, qc::cu_not (self->cu_customflags, qk::cu_CFL_UNDYING));
		return;
	}
	qc::sprint (self, qstr::undying_mode_enabled_nl);
	self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_UNDYING));
}

// copper/cu_impulse.qc:119
void cu_Cheat_Quad (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Quad);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::stuffcmd (self, qstr::bf_nl);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_QUAD));
	qc::cu_powerup_super_damage (self, 30.0f);
}

// copper/cu_impulse.qc:131
void cu_Cheat_Pent (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Pent);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::stuffcmd (self, qstr::bf_nl);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_INVULNERABILITY));
	qc::cu_powerup_invulnerability (self, 30.0f);
}

// copper/cu_impulse.qc:143
void cu_Cheat_Ring (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Ring);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::stuffcmd (self, qstr::bf_nl);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_INVISIBILITY));
	qc::cu_powerup_invisibility (self, 30.0f);
}

// copper/cu_impulse.qc:155
void cu_Cheat_Suit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Cheat_Suit);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::stuffcmd (self, qstr::bf_nl);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_SUIT));
	qc::cu_powerup_envirosuit (self, 30.0f);
}

// copper/cu_impulse.qc:167
void cu_ServerflagsCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ServerflagsCommand);
	G->serverflags = (G->serverflags * 2.0f) + 1.0f;
	qc::cu_dev_serverflags ();
}

// copper/cu_impulse.qc:177
void cu_ImpulseCommands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ImpulseCommands);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	if (!QI (E (G->self)->impulse))
	{
		return;
	}
	if (E (G->self)->impulse < 9.0f)
	{
		qc::cu_W_ChangeWeapon (game::self ());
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
			qc::cu_dev_impulse (E (G->self)->impulse);
		}
		else
		{
			t0 = E (G->self)->impulse;
			goto s795059;
		s794982:
			frame.loop ();
			qc::cu_CycleWeaponCommand (game::self ());
			goto s795128;
		s794984:
			frame.loop ();
			qc::cu_CycleWeaponReverseCommand (game::self ());
			goto s795128;
		s794986:
			frame.loop ();
			qc::cu_ServerflagsCommand ();
			goto s795128;
		s794988:
			frame.loop ();
			qc::cu_W_SelectBestShotgun (game::self ());
			goto s795128;
		s794990:
			frame.loop ();
			qc::cu_W_SelectBestNailgun (game::self ());
			goto s795128;
		s794992:
			frame.loop ();
			qc::cu_W_SelectBestWeapon (game::self ());
			goto s795128;
		s794994:
			frame.loop ();
			qc::cu_W_SelectLastWeapon (game::self ());
			goto s795128;
		s794996:
			frame.loop ();
			qc::cu_dev_impulse_list ();
			goto s795128;
		s794998:
			frame.loop ();
			qc::cu_dev_i_cant_see ();
			goto s795128;
		s795000:
			frame.loop ();
			qc::cu_dev_test (game::self ());
			goto s795128;
		s795002:
			frame.loop ();
			qc::cu_dev_add_meatball ();
			goto s795128;
		s795004:
			frame.loop ();
			qc::cu_dev_remove_meatball ();
			goto s795128;
		s795006:
			frame.loop ();
			qc::cu_dev_invoke ();
			goto s795128;
		s795008:
			frame.loop ();
			qc::cu_dev_reveal (game::self ());
			goto s795128;
		s795010:
			frame.loop ();
			qc::cu_dev_trigger ();
			goto s795128;
		s795012:
			frame.loop ();
			qc::cu_dev_hitpoints ();
			goto s795128;
		s795014:
			frame.loop ();
			qc::cu_dev_serverflags ();
			goto s795128;
		s795016:
			frame.loop ();
			qc::cu_dev_warp (game::self ());
			goto s795128;
		s795018:
			frame.loop ();
			qc::cu_dev_whatami (game::self ());
			goto s795128;
		s795020:
			frame.loop ();
			qc::cu_dev_tracetest (game::self ());
			goto s795128;
		s795022:
			frame.loop ();
			bi::coredump ();
			goto s795128;
		s795024:
			frame.loop ();
			qc::sound (G->self, qk::CHAN_VOICE, qstr::player_tornoff2_wav, 1.0f, qk::ATTN_STATIC);
			qc::centerprint (G->self, game::Str (G->cu_version_s));
			goto s795128;
		s795034:
			frame.loop ();
			qc::cu_Cheat_Items (game::self ());
			goto s795128;
		s795036:
			frame.loop ();
			qc::cu_Cheat_Keys (game::self ());
			goto s795128;
		s795038:
			frame.loop ();
			if ((!G->deathmatch) && (!G->coop))
			{
				qc::cu_Cheat_Genocide ();
				goto s795128;
			s795044:
				frame.loop ();
				qc::cu_dev_remaining_monsters ();
				goto s795128;
			s795046:
				frame.loop ();
				qc::cu_toggle_autosave ();
				goto s795128;
			s795048:
				frame.loop ();
				qc::cu_Cheat_Undying (game::self ());
				goto s795128;
			s795050:
				frame.loop ();
				qc::cu_Cheat_Suit (game::self ());
				goto s795128;
			s795052:
				frame.loop ();
				qc::cu_Cheat_Pent (game::self ());
				goto s795128;
			s795054:
				frame.loop ();
				qc::cu_Cheat_Ring (game::self ());
				goto s795128;
			s795056:
				frame.loop ();
				qc::cu_Cheat_Quad (game::self ());
				goto s795128;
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
				return;
			}
		}
	}
s795128:
	game::self ().set (&qfields::impulse, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
