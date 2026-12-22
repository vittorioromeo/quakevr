// bot_fight.cpp -- the game code of QuakeC's frikbot/bot_fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/frikbot/bot_fight.h"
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
constexpr int classname = 28;
constexpr int vr_botreact_at = 179;
constexpr int vr_botparry_until = 170;
constexpr int vr_botparry_next = 171;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ent_is_holding = 9518;
constexpr int bot_size_player = 9519;
constexpr int bot_dodge_stuff = 9520;
constexpr int weapon_range = 9521;
constexpr int bot_has_usable = 9522;
constexpr int bot_melee_weapon = 9523;
constexpr int bot_pick_nth = 9524;
constexpr int bot_clips_to_ammo = 9525;
constexpr int bot_can_fire = 9526;
constexpr int bot_pick_weapon = 9527;
constexpr int bot_weapon_switch = 9528;
constexpr int bot_by_skill = 9529;
constexpr int bot_aim_err = 9530;
constexpr int bot_aim_lag = 9531;
constexpr int bot_react = 9532;
constexpr int bot_burst = 9533;
constexpr int bot_pause = 9534;
constexpr int bot_turn = 9535;
constexpr int bot_notice = 9536;
constexpr int bot_aim_point = 9537;
constexpr int bot_fire_ready = 9538;
constexpr int bot_windup = 9539;
constexpr int bot_blow_coming = 9540;
constexpr int bot_parry_frame = 9541;
constexpr int bot_reach_point = 9542;
constexpr int bot_reach_end = 9543;
constexpr int bot_reach_start = 9544;
constexpr int bot_punch_start = 9545;
constexpr int bot_reach_valid = 9546;
constexpr int bot_reach_frame = 9547;
constexpr int bot_punch_pose = 9548;
constexpr int bot_setvrfields = 9549;
constexpr int bot_shoot = 9550;
constexpr int bot_dual_pick = 9551;
constexpr int bot_offhand_ai = 9552;
constexpr int bot_fight_style = 9553;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm botdual_s_holds_its_s_beside {64029}; // "botdual: %s holds its %s beside its %s\n"
constexpr game::StrImm botparry_s_sees_s_s_blow {64028}; // "botparry: %s sees %s's blow coming: its guard up in %.2f ..."
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm spike {55218}; // "spike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;

// sysweap (B Dual 7): whether a bot holds its main hand's weapon in both hands, with the off hand free for it (no
// weapon, not punching, not reaching). sysbayonet: the weapon's answer is weapons.txt's `hands` key (VR_WeaponHands,
// syshands' one answer: 1 one hand only, also Two-Handed: Not Allowed): a swung weapon that takes two (Mjolnir, the
// chainsaw, the Super Axe, AD's hammer, mace and phantom blade), a pole weapon (held by its pole: the grunts' VR_AGP_Pole
// rule) unless one hand only. Guns stay one-handed for bots (their spread). One exception kept from the old list, so the
// bots fight as before: the axe (its key is Pairable, a second may help: a player may carry two; a bot takes the help).
constexpr float handsOne = 1.0f, handsTwo = 2.0f; // weapons.txt hands: one hand only, two required (vr_weapons.inc)
constexpr float widAxe = 2.0f; // WID_AXE
float bot_two_handed (const Ent self)
{
	QCPP_VM ();
	const float wid = self->weapon, flags = self->weaponflags;
	if (wid == 0.0f || self->weapon2 != 0.0f || self->vr_botpunch > 0.0f || self->vr_botreach)
	{
		return 0.0f;
	}
	const game::Str model = qc::WeaponIdToModel (wid, flags);
	const float hands = qc::VR_WeaponHands (model);
	if (hands == handsOne)
	{
		return 0.0f;
	}
	const bool two = qc::VR_PoleWeapon (wid, flags) != 0.0f || wid == widAxe ||
	                 (hands == handsTwo && qc::VR_WeaponMelee (model) != 0.0f);
	return two ? 1.0f : 0.0f;
}
} // namespace

namespace qc
{

// sysweap (B Dual 7): bot_two_handed for vr_systems_test 58 (C++ only, no table line)
float VR_Bot_TwoHanded (Ent self)
{
	return bot_two_handed (self);
}

// frikbot/bot_fight.qc:48
float ent_is_holding (Ent e, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ent_is_holding);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	float t0;
	// return e.weapon == wid || e.weapon2 == wid;
	t0 = E (e)->weapon == wid;
	if (!QI (t0))
	{
		t1 = E (e)->weapon2 == wid;
	}
	return t0 || t1;
}

// frikbot/bot_fight.qc:53
float bot_size_player (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_size_player);
	float sz, t0;
	// sz = e.health + e.armorvalue * e.armortype;
	sz = E (e)->health + (E (e)->armorvalue * E (e)->armortype);
	// if(ent_is_holding(e, WID_ROCKET_LAUNCHER))
	t0 = qc::ent_is_holding (e, 10.0f) != 0.0f;
	if (QI (t0))
	{
		// sz = sz + 60;
		sz = sz + 60.0f;
		// else if(ent_is_holding(e, WID_LIGHTNING))
	}
	else
	{
		t0 = qc::ent_is_holding (e, 11.0f) != 0.0f;
		if (QI (t0))
		{
			// sz = sz + 60;
			sz = sz + 60.0f;
			// else if(ent_is_holding(e, WID_GRENADE_LAUNCHER))
		}
		else
		{
			t0 = qc::ent_is_holding (e, 8.0f) != 0.0f;
			if (QI (t0))
			{
				// sz = sz + 50;
				sz = sz + 50.0f;
				// else if(ent_is_holding(e, WID_SUPER_NAILGUN))
			}
			else
			{
				t0 = qc::ent_is_holding (e, 7.0f) != 0.0f;
				if (QI (t0))
				{
					// sz = sz + 50;
					sz = sz + 50.0f;
					// else if(ent_is_holding(e, WID_NAILGUN))
				}
				else
				{
					t0 = qc::ent_is_holding (e, 6.0f) != 0.0f;
					if (QI (t0))
					{
						// sz = sz + 40;
						sz = sz + 40.0f;
						// else if(ent_is_holding(e, WID_SUPER_SHOTGUN))
					}
					else
					{
						t0 = qc::ent_is_holding (e, 5.0f) != 0.0f;
						if (QI (t0))
						{
							// sz = sz + 40;
							sz = sz + 40.0f;
							// else if(ent_is_holding(e, WID_SHOTGUN))
						}
						else
						{
							t0 = qc::ent_is_holding (e, 4.0f) != 0.0f;
							if (QI (t0))
							{
								// sz = sz + 10;
								sz = sz + 10.0f;
								// else if(ent_is_holding(e, WID_AXE))
							}
							else
							{
								t0 = qc::ent_is_holding (e, 2.0f) != 0.0f;
								if (QI (t0))
								{
									// sz = sz - 50;
									sz = sz - 50.0f;
								}
								// if(VR_ItemUtil_EntHasItem(e, IID_QUAD))
							}
						}
					}
				}
			}
		}
	}
	t0 = qc::VR_ItemUtil_EntHasItem (e, G->MOVETYPE_BOUNCE_) != 0.0f;
	if (QI (t0))
	{
		// sz = sz + 200;
		sz = sz + 200.0f;
	}
	// if(VR_ItemUtil_EntHasItem(e, IID_INVULNERABILITY))
	t0 = qc::VR_ItemUtil_EntHasItem (e, G->FL_CLIENT_) != 0.0f;
	if (QI (t0))
	{
		// sz = sz + 300;
		sz = sz + 300.0f;
	}
	// if(VR_ItemUtil_EntHasItem(e, IID_INVISIBILITY))
	t0 = qc::VR_ItemUtil_EntHasItem (e, G->AID_PLASMA_) != 0.0f;
	if (QI (t0))
	{
		// sz = sz + 250;
		sz = sz + 250.0f;
	}
	// return sz;
	return sz;
}

// frikbot/bot_fight.qc:88
void bot_dodge_stuff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_dodge_stuff);
	float avdist, foesz, flen, tsz, t0, t1;
	int foe;
	glm::vec3 v, v0;
	// if(waypoint_mode > WM_LOADED)
	if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// self.avoid = world;
	self.set (&qfields::avoid, G->world);
	// if(self.enemy)
	if (self->enemy)
	{
		// v = self.origin - realorigin(self.enemy);
		v0 = self->origin;
		v = v0 - qc::realorigin (self->enemy);
		// foesz = bot_size_player(self.enemy);
		foesz = qc::bot_size_player (self->enemy);
		// foesz = foesz + vlen(v) * 0.5;
		t0 = qbi::vlen (v) * 0.5f;
		foesz = foesz + t0;
		// else
		// foesz = 9999999;
	}
	else
	{
		foesz = 9999999.0f;
		// avdist = 256;
	}
	avdist = 256.0f;
	// foe = find(world, classname, "grenade");
	foe = bi::find (G->world, fld::classname, qstr::grenade).ofs ();
	// while(foe)
	for (;;)
	{
		frame.loop ();
		if (!foe)
			break;
		// flen = vlen(foe.origin - self.origin);
		flen = qbi::vlen (E (foe)->origin - self->origin);
		// if(flen < avdist)
		if (flen < avdist)
		{
			// avdist = flen;
			avdist = flen;
			// self.avoid = foe;
			self.set (&qfields::avoid, Ent (foe));
		}
		// foe = find(foe, classname, "grenade");
		foe = bi::find (Ent (foe), fld::classname, qstr::grenade).ofs ();
	}
	// }
	// if(!self.avoid)
	if (!self->avoid)
	{
		// foe = find(world, classname, "missile");
		foe = bi::find (G->world, fld::classname, qstr::missile).ofs ();
		// while(foe)
		for (;;)
		{
			frame.loop ();
			if (!foe)
				break;
			// if(foe.owner != self)
			if (E (foe)->owner != self)
			{
				// flen = vlen(foe.origin - self.origin);
				flen = qbi::vlen (E (foe)->origin - self->origin);
				// if(flen < avdist)
				if (flen < avdist)
				{
					// avdist = flen;
					avdist = flen;
					// self.avoid = foe;
					self.set (&qfields::avoid, Ent (foe));
				}
				// foe = find(foe, classname, "missile");
			}
			foe = bi::find (Ent (foe), fld::classname, qstr::missile).ofs ();
		}
		// }
		// if(!self.avoid)
		if (!self->avoid)
		{
			// foe = find(world, classname, "spike");
			foe = bi::find (G->world, fld::classname, qstr::spike).ofs ();
			// while(foe)
			for (;;)
			{
				frame.loop ();
				if (!foe)
					break;
				// if(foe.owner != self)
				if (E (foe)->owner != self)
				{
					// flen = vlen(foe.origin - self.origin);
					flen = qbi::vlen (E (foe)->origin - self->origin);
					// if(flen < avdist)
					if (flen < avdist)
					{
						// avdist = flen;
						avdist = flen;
						// self.avoid = foe;
						self.set (&qfields::avoid, Ent (foe));
					}
					// foe = find(foe, classname, "spike");
				}
				foe = bi::find (Ent (foe), fld::classname, qstr::spike).ofs ();
			}
			// }
		}
		// if(coop)
	}
	if (G->coop != 0.0f)
	{
		// if(!self.enemy)
		if (self->enemy)
		{
			return;
		}
		// foe = findradius(self.origin, 9999);
		RadiusList inRange (self->origin, 9999.0f);
		foe = inRange.next ();
		// while(foe)
		for (;;)
		{
			frame.loop ();
			if (!foe)
			{
				return;
			}
			// if(foe.flags & FL_MONSTER)
			if ((float)((int)E (foe)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if(foe.health > 0)
				if (E (foe)->health > 0.0f)
				{
					// tsz = bot_size_player(foe) + vlen(foe.origin - self.origin) * 0.5;
					t0 = qc::bot_size_player (Ent (foe));
					t1 = qbi::vlen (E (foe)->origin - self->origin) * 0.5f;
					tsz = t0 + t1;
					// if(tsz < foesz)
					if (tsz < foesz)
					{
						// if(fisible(foe))
						t0 = qc::fisible (self, Ent (foe)) != 0.0f;
						if (QI (t0))
						{
							// self.enemy = foe;
							self.set (&qfields::enemy, Ent (foe));
							// foesz = tsz;
							foesz = tsz;
						}
						// foe = foe.chain;
					}
				}
			}
			foe = inRange.next ();
		}
		// }
	}
	// foe = player_head;
	foe = G->player_head.ofs ();
	// while(foe)
	for (;;)
	{
		frame.loop ();
		if (!foe)
			break;
		// if(foe != self)
		if (foe != self.ofs ())
		{
			// if(foe.modelindex != 0)
			if (E (foe)->modelindex != 0.0f)
			{
				// if(foe.health > 0)
				if (E (foe)->health > 0.0f)
				{
					// if(!(teamplay && self.team == foe.team))
					t0 = G->teamplay != 0.0f;
					if (QI (t0))
					{
						t0 = self->team == E (foe)->team;
					}
					if (!(G->teamplay && t0))
					{
						// tsz = bot_size_player(foe) + vlen(foe.origin - self.origin) * 0.5;
						t0 = qc::bot_size_player (Ent (foe));
						t1 = qbi::vlen (E (foe)->origin - self->origin) * 0.5f;
						tsz = t0 + t1;
						// if(tsz < foesz)
						if (tsz < foesz)
						{
							// if((fov(foe) && vlen(foe.origin - self.origin) <= bot_notice(self)) ||
							t0 = qc::fov (self, Ent (foe));
							t1 = t0 != 0.0f;
							if (QI (t1))
							{
								t1 = qbi::vlen (E (foe)->origin - self->origin);
								t1 = t1 <= qc::bot_notice (self);
							}
							t0 = t0 && t1;
							if (!QI (t0))
							{
								// foe.b_sound > time || self.b_skill == 3)
								t1 = E (foe)->b_sound > G->time;
							}
							t0 = t0 || t1;
							if (!QI (t0))
							{
								t1 = self->b_skill == 3.0f;
							}
							if (t0 || t1)
							{
								// if(fisible(foe))
								t0 = qc::fisible (self, Ent (foe)) != 0.0f;
								if (QI (t0))
								{
									// self.enemy = foe;
									self.set (&qfields::enemy, Ent (foe));
									// foesz = tsz;
									foesz = tsz;
								}
								// foe = foe._next;
							}
						}
					}
				}
			}
		}
		foe = E (foe)->_next.ofs ();
	}
	// }
	// };
}

// frikbot/bot_fight.qc:232
glm::vec3 weapon_range (float wid)
{
	const FnFrame frame (fnum::weapon_range);
	float c;
	bool t0;
	// if(wid == WID_AXE)              { return '48 0 64'; }
	if (wid == 2.0f)
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	// if(wid == WID_MJOLNIR)          { return '48 0 64'; }
	if (wid == 3.0f)
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	// if(wid == WID_SWORD || wid == WID_CROWBAR || wid == WID_SUPERAXE) { return '48 0 64'; } // QVR: its melee weapon
	t0 = (wid == 13.0f) || (wid == 17.0f);
	if (t0 || (wid == 18.0f))
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	// if(wid == WID_SHOTGUN)        { return '128 8 3000'; }
	if (wid == 4.0f)
	{
		return glm::vec3 (128.0f, 8.0f, 3000.0f);
	}
	// if(wid == WID_SUPER_SHOTGUN)    { return '128 0 3000'; }
	if (wid == 5.0f)
	{
		return glm::vec3 (128.0f, 0.0f, 3000.0f);
	}
	// if(wid == WID_NAILGUN)          { return '180 0 3000'; }
	if (wid == 6.0f)
	{
		return glm::vec3 (180.0f, 0.0f, 3000.0f);
	}
	// if(wid == WID_SUPER_NAILGUN)    { return '180 0 3000'; }
	if (wid == 7.0f)
	{
		return glm::vec3 (180.0f, 0.0f, 3000.0f);
	}
	// if(wid == WID_GRENADE_LAUNCHER) { return '180 48 3000'; }
	if (wid == 8.0f)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	// if(wid == WID_PROXIMITY_GUN)    { return '180 48 3000'; }
	if (wid == 9.0f)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	// if(wid == WID_ROCKET_LAUNCHER)  { return '180 48 3000'; }
	if (wid == 10.0f)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	// if(wid == WID_LIGHTNING)        { return '350 0 512'; }
	if (wid == 11.0f)
	{
		return glm::vec3 (350.0f, 0.0f, 512.0f);
	}
	// if(wid == WID_LASER_CANNON)     { return '350 0 512'; }
	if (wid == 12.0f)
	{
		return glm::vec3 (350.0f, 0.0f, 512.0f);
	}
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class (wid);
	// if(c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS) { return '48 0 64'; }
	if ((c == 1.0f) || (c == 0.0f))
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	// if(c == VR_AG_CLASS_EXPLOSIVE)                         { return '180 48 3000'; }
	if (c == 3.0f)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	// if(c == VR_AG_CLASS_AUTO)                              { return '180 0 3000'; }
	if (c == 4.0f)
	{
		return glm::vec3 (180.0f, 0.0f, 3000.0f);
	}
	// return '128 8 3000';
	return glm::vec3 (128.0f, 8.0f, 3000.0f);
}

// frikbot/bot_fight.qc:267
float bot_has_usable (Ent self, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_has_usable);
	float t0;
	bool t1;
	// return VR_WeaponUtil_EntHasWeapon(self, wid) && !VR_Run_RefusesFire(wid);
	t0 = qc::VR_WeaponUtil_EntHasWeapon (self, wid);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Run_RefusesFire (wid);
	}
	return t0 && t1;
}

// frikbot/bot_fight.qc:274
float bot_melee_weapon (Ent self)
{
	const FnFrame frame (fnum::bot_melee_weapon);
	float m;
	bool t0;
	// float m = self.holsterweapon2;
	m = self->holsterweapon2;
	// if(m == WID_SWORD || m == WID_CROWBAR || m == WID_SUPERAXE) { return m; }
	t0 = (m == 13.0f) || (m == 17.0f);
	if (t0 || (m == 18.0f))
	{
		return m;
	}
	// A disarmed bot may have lost its axe too.
	return qc::VR_WeaponUtil_EntHasWeapon (self, widAxe) ? widAxe : 0.0f;
}

// frikbot/bot_fight.qc:286
float bot_pick_nth (float i)
{
	const FnFrame frame (fnum::bot_pick_nth);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506,
	    ternary_77507, ternary_77508, ternary_77509;
	// return i == 0 ? WID_ROCKET_LAUNCHER : i == 1 ? WID_LIGHTNING : i == 2 ? WID_LASER_CANNON : i == 3 ? WID_SUPER_NAILGUN :
	if (i == 0.0f)
	{
		ternary = 10.0f;
		// i == 8 ? WID_REVOLVER : i == 9 ? WID_SHOTGUN : WID_NAILPISTOL;
		return ternary;
	}
	// return i == 0 ? WID_ROCKET_LAUNCHER : i == 1 ? WID_LIGHTNING : i == 2 ? WID_LASER_CANNON : i == 3 ? WID_SUPER_NAILGUN :
	if (i == 1.0f)
	{
		ternary_77501 = 11.0f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 12.0f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 7.0f;
				// i == 4 ? WID_GRENADE_LAUNCHER : i == 5 ? WID_PROXIMITY_GUN : i == 6 ? WID_SUPER_SHOTGUN : i == 7 ? WID_NAILGUN :
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = 8.0f;
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77505 = 9.0f;
					}
					else
					{
						if (i == 6.0f)
						{
							ternary_77506 = 5.0f;
						}
						else
						{
							if (i == 7.0f)
							{
								ternary_77507 = 6.0f;
								// i == 8 ? WID_REVOLVER : i == 9 ? WID_SHOTGUN : WID_NAILPISTOL;
							}
							else
							{
								if (i == 8.0f)
								{
									ternary_77508 = 31.0f;
								}
								else
								{
									if (i == 9.0f)
									{
										ternary_77509 = 4.0f;
									}
									else
									{
										ternary_77509 = 29.0f;
									}
									ternary_77508 = ternary_77509;
								}
								ternary_77507 = ternary_77508;
							}
							ternary_77506 = ternary_77507;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// frikbot/bot_fight.qc:297
void bot_clips_to_ammo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_clips_to_ammo);
	float hand, xHand, ternary, n, wid, aid, t8;
	// for(float hand = 0; hand < 2; hand++)
	hand = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(hand < 2.0f))
			break;
		// float xHand = hand == 0 ? cVR_MainHand : cVR_OffHand;
		if (hand == 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		xHand = ternary;
		// float n = VRGetEntWeaponClip(self, xHand);
		n = qc::VRGetEntWeaponClip (self, xHand);
		// float wid = VRGetEntWeapon(self, xHand);
		wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		// if(n > 0 && WeaponIdToSupportsReload(wid))
		if (n > 0.0f && qc::WeaponIdToSupportsReload (wid))
		{
			// float aid = WeaponIdToAmmoId(wid, VRGetEntWeaponFlags(self, xHand));
			aid = qc::WeaponIdToAmmoId (wid,
			                            (self->weaponflags * (xHand != G->cVR_OffHand)) +
			                                (self->weaponflags2 * (xHand == G->cVR_OffHand)));
			// if(aid != AID_NONE)
			if (aid != G->cVR_OffHand)
			{
				// VR_AmmoUtil_SetAmmoCountByAmmoId(self, aid, VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) + n);
				t8 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid) + n;
				qc::VR_AmmoUtil_SetAmmoCountByAmmoId (self, aid, t8);
			}
			// VRSetEntWeaponClip(self, xHand, 0);
			qc::VRSetEntWeaponClip (self, xHand, 0.0f);
		}
		// }
		hand = hand + 1.0f;
	}
	// };
}

// frikbot/bot_fight.qc:318
float bot_can_fire (Ent self, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_can_fire);
	float aid, need, ternary, t0;
	// if(!bot_has_usable(wid) || (wid == WID_LIGHTNING && self.waterlevel > 1))
	if (!qc::bot_has_usable (self, wid) || (wid == 11.0f && self->waterlevel > 1.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// float aid = WeaponIdToAmmoId(wid, 0);
	aid = qc::WeaponIdToAmmoId (wid, 0.0f);
	// if(aid == AID_NONE)
	if (aid == G->cVR_OffHand)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float need = (wid == WID_SUPER_SHOTGUN || wid == WID_SUPER_NAILGUN) ? 2 : 1;
	if ((wid == 5.0f) || (wid == 7.0f))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	need = ternary;
	// return VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) >= need;
	t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid) >= need;
	return t0;
}

// frikbot/bot_fight.qc:333
float bot_pick_weapon (Ent self, float brange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_pick_weapon);
	float t3 = F (86430); // (read before written on a path: the VM's slot)
	float i, wid;
	glm::vec3 v;
	bool t2;
	// for(float i = 0; i < BOT_PICKS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_WETSUIT_))
			break;
		// float wid = bot_pick_nth(i);
		wid = qc::bot_pick_nth (i);
		// if(bot_can_fire(wid))
		t2 = qc::bot_can_fire (self, wid) != 0.0f;
		if (t2)
		{
			// vector v = weapon_range(wid);
			v = qc::weapon_range (wid);
			// if(brange == -1 || (brange >= v_y && brange <= v_z))
			t2 = brange == -1.0f;
			if (!t2)
			{
				t3 = (brange >= v.y) && (brange <= v.z);
			}
			if (t2 || t3)
			{
				// return wid;
				return wid;
			}
			// }
		}
		i = i + 1.0f;
	}
	// return bot_melee_weapon();
	return qc::bot_melee_weapon (self);
}

// frikbot/bot_fight.qc:350
void bot_weapon_switch (Ent self, float brange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_weapon_switch);
	float t1 = F (86430); // (read before written on a path: the VM's slot)
	float wid, t0;
	// float wid = bot_pick_weapon(brange);
	wid = qc::bot_pick_weapon (self, brange);
	// if(wid != self.weapon && wid == self.holsterweapon2)
	t0 = wid != self->weapon;
	if (QI (t0))
	{
		t1 = wid == self->holsterweapon2;
	}
	if (t0 && t1)
	{
		// self.weaponflags = self.holsterweaponflags2; // (the dagger's kind: VR_ADMelee_Flags)
		self.set (&qfields::weaponflags, self->holsterweaponflags2);
		// else if(wid != self.weapon && self.weapon == self.holsterweapon2 && self.weapon == WID_SWORD)
	}
	else
	{
		t0 = wid != self->weapon;
		if (QI (t0))
		{
			t1 = self->weapon == self->holsterweapon2;
		}
		if ((t0 && t1) && self->weapon == 13.0f)
		{
			// self.weaponflags = 0; // (the dagger's kind not carried onto a gun)
			self.set (&qfields::weaponflags, 0.0f);
		}
	}
	// When the off hand holds the chosen weapon, move it now. Otherwise a reach or punch can
	// postpone bot_offhand_ai and leave a copy in each hand.
	if (wid != 0.0f && wid == self->weapon2 && wid != self->weapon)
	{
		self.set (&qfields::weaponflags, self->weaponflags2);
		qc::VRMoveEntWeaponInst (self, G->cVR_OffHand, G->TRUE_);
		qc::VRSetHandEmpty (self, G->cVR_OffHand);
	}
	self.set (&qfields::weapon, wid);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (self);
	// };
}

// frikbot/bot_fight.qc:376
float bot_by_skill (float sk, float a, float b, float c, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_by_skill);
	float ternary, ternary_77505, ternary_77506;
	// sk = max(0, min(3, rint(sk)));
	sk = qbi::max_ (0.0f, qbi::min_ (3.0f, qbi::rint (sk)));
	// return sk == 0 ? a : sk == 1 ? b : sk == 2 ? c : d;
	if (sk == 0.0f)
	{
		ternary = a;
		return ternary;
	}
	if (sk == 1.0f)
	{
		ternary_77505 = b;
	}
	else
	{
		if (sk == 2.0f)
		{
			ternary_77506 = c;
		}
		else
		{
			ternary_77506 = d;
		}
		ternary_77505 = ternary_77506;
	}
	ternary = ternary_77505;
	return ternary;
}

// frikbot/bot_fight.qc:380
float bot_aim_err (Ent b)
{
	const FnFrame frame (fnum::bot_aim_err);
	// float(entity b) bot_aim_err = { return bot_by_skill(b.b_skill, 6, 4, 2.5, 1.2); };       // degrees
	return qc::bot_by_skill (E (b)->b_skill, 6.0f, 4.0f, 2.5f, 1.20000005f);
}

// frikbot/bot_fight.qc:381
float bot_aim_lag (Ent b)
{
	const FnFrame frame (fnum::bot_aim_lag);
	// float(entity b) bot_aim_lag = { return bot_by_skill(b.b_skill, 0.12, 0.08, 0.05, 0.02); }; // s
	return qc::bot_by_skill (E (b)->b_skill, 0.119999997f, 0.0799999982f, 0.0500000007f, 0.0199999996f);
}

// frikbot/bot_fight.qc:382
float bot_react (Ent b)
{
	const FnFrame frame (fnum::bot_react);
	// float(entity b) bot_react   = { return bot_by_skill(b.b_skill, 0.8, 0.55, 0.35, 0.2); };  // s
	return qc::bot_by_skill (E (b)->b_skill, 0.800000012f, 0.550000012f, 0.349999994f, 0.200000003f);
}

// frikbot/bot_fight.qc:383
float bot_burst (Ent b)
{
	const FnFrame frame (fnum::bot_burst);
	// float(entity b) bot_burst   = { return bot_by_skill(b.b_skill, 0.9, 1.2, 1.8, 3); };      // s
	return qc::bot_by_skill (E (b)->b_skill, 0.899999976f, 1.20000005f, 1.79999995f, 3.0f);
}

// frikbot/bot_fight.qc:384
float bot_pause (Ent b)
{
	const FnFrame frame (fnum::bot_pause);
	// float(entity b) bot_pause   = { return bot_by_skill(b.b_skill, 0.7, 0.5, 0.3, 0.15); };   // s
	return qc::bot_by_skill (E (b)->b_skill, 0.699999988f, 0.5f, 0.300000012f, 0.150000006f);
}

// frikbot/bot_fight.qc:385
float bot_turn (Ent b)
{
	const FnFrame frame (fnum::bot_turn);
	// float(entity b) bot_turn    = { return bot_by_skill(b.b_skill, 0.6, 0.8, 1, 1); };         // of the keys' turn speed
	return qc::bot_by_skill (E (b)->b_skill, 0.600000024f, 0.800000012f, 1.0f, 1.0f);
}

// frikbot/bot_fight.qc:386
float bot_notice (Ent b)
{
	const FnFrame frame (fnum::bot_notice);
	// float(entity b) bot_notice  = { return bot_by_skill(b.b_skill, 800, 1200, 1800, 100000); }; // units
	return qc::bot_by_skill (E (b)->b_skill, 800.0f, 1200.0f, 1800.0f, 100000.0f);
}

// frikbot/bot_fight.qc:391
glm::vec3 bot_aim_point (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_aim_point);
	float scale, ang, r, a, dist, t0;
	glm::vec3 mid, at, eye, v0;
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// float scale = max(0, cvar_hget(cvarh_vr_bot_aim_error));
	scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_aim_error));
	// if(scale <= 0)
	if (scale <= 0.0f)
	{
		// return mid;
		return mid;
	}
	// if(time >= self.vr_botaim_next)
	if (G->time >= self->vr_botaim_next)
	{
		// float ang = bot_aim_err(self) * scale * (3.14159265 / 180);
		t0 = qc::bot_aim_err (self) * scale;
		ang = t0 * 0.0174532924f;
		// float r = (sin(ang) / cos(ang)) * sqrt(random());
		t0 = qbi::sin (ang);
		t0 = t0 / qbi::cos (ang);
		r = t0 * qbi::sqrt (qbi::random ());
		// float a = random() * 2 * 3.14159265;
		t0 = qbi::random () * 2.0f;
		a = t0 * 3.14159274f;
		// self.vr_botaim_err = '1 0 0' * (r * cos(a)) + '0 1 0' * (r * sin(a));
		t0 = r * qbi::cos (a);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * t0;
		t0 = r * qbi::sin (a);
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
		self.set (&qfields::vr_botaim_err, v0);
		// self.vr_botaim_next = time + BOT_AIM_REDRAW * (0.75 + random() * 0.5);
		t0 = qbi::random () * 0.5f;
		self.set (&qfields::vr_botaim_next, G->time + (G->VR_MELEE_POMMEL_RUN_ * (0.75f + t0)));
	}
	// vector at = mid - e.velocity * (bot_aim_lag(self) * scale);
	v0 = E (e)->velocity;
	t0 = qc::bot_aim_lag (self) * scale;
	at = mid - (v0 * t0);
	// vector eye = self.origin + self.view_ofs;
	eye = self->origin + self->view_ofs;
	// float dist = vlen(at - eye);
	dist = qbi::vlen (at - eye);
	// makevectors(vectoangles(at - eye));
	bi::makevectors (bi::vectoangles (at - eye));
	// return at + (v_right * self.vr_botaim_err_x + v_up * self.vr_botaim_err_y) * dist;
	v0 = G->v_right * self->vr_botaim_err.x;
	return at + ((v0 + (G->v_up * self->vr_botaim_err.y)) * dist);
}

// frikbot/bot_fight.qc:417
float bot_fire_ready (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_fire_ready);
	float t2;
	int t0, t1;
	// if(self.enemy != self.vr_botreact_of || time - self.vr_botreact_seen > 1)
	t1 = self->vr_botreact_of.ofs ();
	t0 = QI (self->enemy.ofs () != t1);
	if (!t0)
	{
		t1 = QI ((G->time - self->vr_botreact_seen) > 1.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// self.vr_botreact_of = self.enemy;
		self.set (&qfields::vr_botreact_of, self->enemy);
		// self.vr_botreact_at = time + bot_react(self) * max(0, cvar_hget(cvarh_vr_bot_reaction));
		t0 = QI (qc::bot_react (self));
		t0 = QI (QF (t0) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_reaction)));
		t1 = QCPP_ADDRESS (self, fld::vr_botreact_at, 431068);
		QCPP_STOREP (t1, QI (G->time + QF (t0)));
		// self.vr_botburst_until = 0;
		self.set (&qfields::vr_botburst_until, 0.0f);
	}
	// self.vr_botreact_seen = time;
	self.set (&qfields::vr_botreact_seen, G->time);
	// if(time < self.vr_botreact_at)
	if (G->time < self->vr_botreact_at)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time >= self.vr_botburst_until)
	if (G->time >= self->vr_botburst_until)
	{
		// if(self.vr_botburst_until > 0 &&
		t0 = QI (self->vr_botburst_until > 0.0f);
		if (t0)
		{
			// time < self.vr_botburst_until + bot_pause(self) * max(0, cvar_hget(cvarh_vr_bot_reaction)))
			t1 = QI (self->vr_botburst_until);
			t2 = qc::bot_pause (self);
			t2 = t2 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_reaction));
			t1 = QI (G->time < (QF (t1) + t2));
		}
		if (QF (t0) && QF (t1))
		{
			// return FALSE; // (its pause)
			return 0.0f;
		}
		// self.vr_botburst_until = time + bot_burst(self);
		F (OFS_RETURN) = qc::bot_burst (self);
		self.set (&qfields::vr_botburst_until, G->time + F (OFS_RETURN));
	}
	// return TRUE;
	return G->TRUE_;
}

// frikbot/bot_fight.qc:444
float bot_windup (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_windup);
	float t0;
	// return max(0, cvar_hget(cvarh_vr_bot_swing_windup)) * bot_by_skill(b.b_skill, 1, 0.75, 0.5, 0.25);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_swing_windup));
	t0 = t0 * qc::bot_by_skill (E (b)->b_skill, 1.0f, 0.75f, 0.5f, 0.25f);
	return t0;
}

// frikbot/bot_fight.qc:460
float bot_blow_coming (Ent self, Ent a)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_blow_coming);
	float t6 = F (86435); // (read before written on a path: the VM's slot)
	float t0, t1, t2;
	// if(!a || a == self || a.health <= 0 || vlen(a.origin - self.origin) > BOT_PARRY_NEAR)
	t1 = a == self;
	t0 = QCPP_ENOT (a) || t1;
	if (!QI (t0))
	{
		t1 = E (a)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qbi::vlen (E (a)->origin - self->origin) > G->BOT_PARRY_NEAR_;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(a.flags & FL_CLIENT)
	if ((float)((int)E (a)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if(!a.ishuman)
		if (!QI (E (a)->ishuman))
		{
			// return a.vr_botswing > 0 && time - a.vr_botswing < BOT_PARRY_SWING + a.vr_botwindup;
			t0 = E (a)->vr_botswing > 0.0f;
			if (QI (t0))
			{
				t1 = (G->time - E (a)->vr_botswing) < (G->vr_reload_out_hand_most + E (a)->vr_botwindup);
			}
			return t0 && t1;
		}
		// if(VR_AG_Class(VRGetEntWeapon(a, cVR_MainHand)) == VR_AG_CLASS_MELEE && VRHandsTracked(a) && !VR_FlatPlay(a) &&
		t0 = E (a)->weapon;
		t2 = qc::VR_AG_Class (t0 + (E (a)->weapon2 * 0.0f)) == 1.0f;
		if (QI (t2))
		{
			t6 = !(!(float)((int)E (a)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		}
		t2 = t2 && t6;
		if (QI (t2))
		{
			t6 = !qc::VR_FlatPlay (a);
		}
		t2 = t2 && t6;
		if (QI (t2))
		{
			// vlen(a.handvel) > BOT_PARRY_HANDV)
			t6 = qbi::vlen (E (a)->handvel) > G->VR_ATT_DAGGER_;
		}
		if (t2 && t6)
		{
			// return TRUE; // (a headset's swing)
			return G->TRUE_;
		}
		// return VR_HandMotionAction(a, cVR_MainHand) || VR_HandMotionAction(a, cVR_OffHand); // (a flat player's button)
		t2 = qc::VR_HandMotionAction (a, G->TRUE_);
		if (!(t2 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_HandMotionAction (a, G->cVR_OffHand);
		}
		return t2 || F (OFS_RETURN);
	}
	// return (a.flags & FL_MONSTER) && a.enemy == self && VR_Parry_MeleeMonster(a) && a.attack_state == AS_MELEE;
	t2 = (float)((int)E (a)->flags & (int)G->FL_MONSTER_);
	t6 = t2 != 0.0f;
	if (QI (t6))
	{
		t6 = E (a)->enemy == self;
	}
	t2 = (t2 && t6) && qc::VR_Parry_MeleeMonster (a);
	if (QI (t2))
	{
		t6 = E (a)->attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	return t2 && t6;
}

// frikbot/bot_fight.qc:483
void bot_parry_frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_parry_frame);
	float melee, sk, chance, ternary_77505, ternary_77506, ternary_77507, delay, ternary_77509, ternary_77510,
	    ternary_77511, want, ease, ternary_77515, was, ternary_77517, ternary_77518, ternary_77519, t0, t2, t3;
	int a, p, ternary, ternary_77512;
	// float melee = VR_AG_Class(VRGetEntWeapon(self, cVR_MainHand)) == VR_AG_CLASS_MELEE;
	t0 = self->weapon;
	melee = qc::VR_AG_Class (t0 + (self->weapon2 * 0.0f)) == 1.0f;
	// if(self.health <= 0 || !melee)
	t3 = !melee;
	if ((self->health <= 0.0f) || t3)
	{
		// self.vr_botparry = 0;
		self.set (&qfields::vr_botparry, 0.0f);
		// self.vr_botparry_until = 0;
		self.set (&qfields::vr_botparry_until, 0.0f);
		// return;
		return;
	}
	// if(time >= self.vr_botparry_next && self.vr_botparry_until < time)
	t2 = G->time >= self->vr_botparry_next;
	if (QI (t2))
	{
		t3 = self->vr_botparry_until < G->time;
	}
	if (t2 && t3)
	{
		// entity a = world;
		a = G->world.ofs ();
		// if(bot_blow_coming(self.enemy))
		t2 = qc::bot_blow_coming (self, self->enemy) != 0.0f;
		if (QI (t2))
		{
			// a = self.enemy;
			a = self->enemy.ofs ();
			// else
			// for(entity p = findradius(self.origin, BOT_PARRY_NEAR); p && !a; p = p.chain)
		}
		else
		{
			RadiusList inRange (self->origin, G->BOT_PARRY_NEAR_);
			p = inRange.next ();
			for (;;)
			{
				frame.loop ();
				if (!(QF (p) && QCPP_ENOT (a)))
					break;
				// if(((p.flags & FL_CLIENT) && (deathmatch || teamplay)) || (p.flags & FL_MONSTER))
				t2 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
				t3 = t2 != 0.0f;
				if (QI (t3))
				{
					t3 = G->deathmatch || G->teamplay;
				}
				t2 = t2 && t3;
				if (!QI (t2))
				{
					t3 = (float)((int)E (p)->flags & (int)G->FL_MONSTER_);
				}
				if (t2 || t3)
				{
					// a = bot_blow_coming(p) ? p : world;
					t2 = qc::bot_blow_coming (self, Ent (p)) != 0.0f;
					if (QI (t2))
					{
						ternary = p;
					}
					else
					{
						ternary = G->world.ofs ();
					}
					a = ternary;
				}
				// }
				p = inRange.next ();
			}
			// if(a)
		}
		if (a)
		{
			// float sk = max(0, min(3, self.b_skill));
			sk = qbi::max_ (0.0f, qbi::min_ (3.0f, self->b_skill));
			// float chance = cvar_hget(cvarh_vr_bot_parry_chance);
			chance = qbi::cvar_hget (G->cvarh_vr_bot_parry_chance);
			// if(chance < 0)
			if (chance < 0.0f)
			{
				// chance = sk == 0 ? 25 : sk == 1 ? 50 : sk == 2 ? 75 : 90;
				if (sk == 0.0f)
				{
					ternary_77505 = 25.0f;
				}
				else
				{
					if (sk == 1.0f)
					{
						ternary_77506 = 50.0f;
					}
					else
					{
						if (sk == 2.0f)
						{
							ternary_77507 = 75.0f;
						}
						else
						{
							ternary_77507 = 90.0f;
						}
						ternary_77506 = ternary_77507;
					}
					ternary_77505 = ternary_77506;
				}
				chance = ternary_77505;
			}
			// self.vr_botparry_next = time + BOT_PARRY_SWING; // (this blow rolled once)
			t3 = QF (QCPP_ADDRESS (self, fld::vr_botparry_next, 431293));
			QCPP_STOREP (QI (t3), QI (G->time + G->vr_reload_out_hand_most));
			// if(random() * 100 < chance)
			t2 = qbi::random () * 100.0f;
			if (t2 < chance)
			{
				// float delay = sk == 0 ? 0.3 : sk == 1 ? 0.2 : sk == 2 ? 0.12 : 0.06;
				if (sk == 0.0f)
				{
					ternary_77509 = 0.300000012f;
				}
				else
				{
					if (sk == 1.0f)
					{
						ternary_77510 = 0.200000003f;
					}
					else
					{
						if (sk == 2.0f)
						{
							ternary_77511 = 0.119999997f;
						}
						else
						{
							ternary_77511 = 0.0599999987f;
						}
						ternary_77510 = ternary_77511;
					}
					ternary_77509 = ternary_77510;
				}
				delay = ternary_77509;
				// self.vr_botparry_at = time + delay;
				self.set (&qfields::vr_botparry_at, G->time + delay);
				// self.vr_botparry_until = time + delay + BOT_PARRY_HOLD;
				t3 = QF (QCPP_ADDRESS (self, fld::vr_botparry_until, 431320));
				QCPP_STOREP (QI (t3), QI ((G->time + delay) + G->VR_MELEE_POMMEL_SWORD_));
				// self.netname, a.classname == "player" ? a.netname : a.classname, delay, sk, chance));
				if (QCPP_SEQ (E (a)->classname, qstr::player))
				{
					ternary_77512 = E (a)->netname.id ();
				}
				else
				{
					ternary_77512 = E (a)->classname.id ();
				}
				bi::dprint (
				    bi::sprintf (qstr::botparry_s_sees_s_s_blow, self->netname.bits (), ternary_77512, delay, sk, chance));
			}
			// float want = time >= self.vr_botparry_at && time < self.vr_botparry_until;
		}
	}
	t2 = G->time >= self->vr_botparry_at;
	if (QI (t2))
	{
		t3 = G->time < self->vr_botparry_until;
	}
	want = t2 && t3;
	// float ease = cvar_hget(want ? cvarh_vr_flat_parry_in_time : cvarh_vr_flat_parry_out_time);
	if (want != 0.0f)
	{
		ternary_77515 = G->cvarh_vr_flat_parry_in_time;
	}
	else
	{
		ternary_77515 = G->cvarh_vr_flat_parry_out_time;
	}
	ease = qbi::cvar_hget (ternary_77515);
	// float was = self.vr_botparry;
	was = self->vr_botparry;
	// self.vr_botparry = ease > 0 ? min(1, max(0, self.vr_botparry + (want ? frametime : -frametime) / ease)) : (want ? 1 : 0);
	if (ease > 0.0f)
	{
		t2 = self->vr_botparry;
		if (want != 0.0f)
		{
			ternary_77517 = G->frametime;
		}
		else
		{
			ternary_77517 = 0.0f - G->frametime;
		}
		t3 = ternary_77517 / ease;
		t2 = qbi::min_ (1.0f, qbi::max_ (0.0f, t2 + t3));
		ternary_77518 = t2;
	}
	else
	{
		if (want != 0.0f)
		{
			ternary_77519 = 1.0f;
		}
		else
		{
			ternary_77519 = 0.0f;
		}
		ternary_77518 = ternary_77519;
	}
	self.set (&qfields::vr_botparry, ternary_77518);
	// if(was < 0.5 && self.vr_botparry >= 0.5)
	if (was < 0.5f && self->vr_botparry >= 0.5f)
	{
		// self.vr_botparries = self.vr_botparries + 1;
		self.set (&qfields::vr_botparries, self->vr_botparries + 1.0f);
	}
	// };
}

// frikbot/bot_fight.qc:561
glm::vec3 bot_reach_point (Ent e, float vh)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_point);
	float ok;
	glm::vec3 ternary;
	// if(!(e.flags & FL_CLIENT))
	if (!QI ((float)((int)E (e)->flags & (int)G->FL_CLIENT_)))
	{
		// return (e.absmin + e.absmax) * 0.5;
		return (E (e)->absmin + E (e)->absmax) * 0.5f;
	}
	// entity was = self;
	// self = e; // (VR_Melee_Line's helpers read self)
	{
		const SelfScope selfScope (e);
		// float ok = VR_Parry_WeaponLine(e, vh);
		ok = qc::VR_Parry_WeaponLine (e, vh);
		// self = was;
	}
	// return ok ? (vr_parry_butt + vr_parry_end) * 0.5 : '0 0 0';
	if (ok != 0.0f)
	{
		ternary = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
		return ternary;
	}
	ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	return ternary;
}

// frikbot/bot_fight.qc:574
void bot_reach_end (Ent self, float xAgain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_end);
	// self.vr_botreach = world;
	self.set (&qfields::vr_botreach, G->world);
	// self.vr_botreach_s = 0;
	self.set (&qfields::vr_botreach_s, 0.0f);
	// self.vr_botreach_t = time;
	self.set (&qfields::vr_botreach_t, G->time);
	// self.vr_botreach_next = time + xAgain;
	self.set (&qfields::vr_botreach_next, G->time + xAgain);
	// };
}

// frikbot/bot_fight.qc:582
void bot_reach_start (Ent self, Ent e, float vh, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_start);
	// self.vr_botreach = e;
	self.set (&qfields::vr_botreach, e);
	// self.vr_botreach_h = vh;
	self.set (&qfields::vr_botreach_h, vh);
	// self.vr_botreach_s = 1;
	self.set (&qfields::vr_botreach_s, 1.0f);
	// self.vr_botreach_t = time;
	self.set (&qfields::vr_botreach_t, G->time);
	// self.vr_botreach_at = xFrom;
	self.set (&qfields::vr_botreach_at, xFrom);
	// };
}

// frikbot/bot_fight.qc:591
void bot_punch_start (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_punch_start);
	// self.vr_botpunch = time;
	self.set (&qfields::vr_botpunch, G->time);
	// self.vr_botpunch_of = e;
	self.set (&qfields::vr_botpunch_of, e);
	// };
}

// frikbot/bot_fight.qc:599
float bot_reach_valid (Ent e, float vh)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_valid);
	float t0;
	// if(e.flags & FL_CLIENT)
	if ((float)((int)E (e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return e.health > 0 && !VRIsHandWeaponless(e, vh) && cvar_hget(cvarh_vr_player_disarm_pvp) &&
		t0 = (E (e)->health > 0.0f &&
		      !(((E (e)->weapon * (vh != G->cVR_OffHand)) + (E (e)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f)) &&
		     qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		if (QI (t0))
		{
			// cvar_hget(cvarh_vr_player_disarm_grab);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
		}
		return t0 && F (OFS_RETURN);
	}
	// return e.handtouch != __NULL__ && e.modelindex; // (removed: ED_Free clears its model, not its handtouch: mpreview D6)
	return (E (e)->handtouch.num () != I (616)) && E (e)->modelindex;
}

// frikbot/bot_fight.qc:611
void bot_reach_frame (glm::vec3 xChest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_frame);
	const Ent self = game::self ();
	float t5 = F (86446); // (read before written on a path: the VM's slot)
	float st, s, m2u, step, t2, t4;
	int e;
	glm::vec3 p, d, ternary, chest, v0, v1;
	// self.vr_botoffgrip = TRUE; // (a fist: closed, as a flat player's guard)
	self.set (&qfields::vr_botoffgrip, G->TRUE_);
	// entity e = self.vr_botreach;
	e = self->vr_botreach.ofs ();
	// if(!e)
	if (!e)
	{
		// return;
		return;
	}
	// float st = time - self.vr_botreach_t;
	st = G->time - self->vr_botreach_t;
	// float s = self.vr_botreach_s;
	s = self->vr_botreach_s;
	// if(!VRIsHandWeaponless(self, cVR_OffHand))
	t2 = self->weapon2;
	if (!(((self->weapon * 0.0f) + t2) == 0.0f))
	{
		// bot_reach_end(0); // (taken: a thing's touch, a player's weapon pulled out of his hand)
		qc::bot_reach_end (self, 0.0f);
		// return;
		return;
	}
	// if(self.health <= 0 || !bot_reach_valid(e, self.vr_botreach_h))
	t4 = self->health <= 0.0f;
	if (!QI (t4))
	{
		t5 = !qc::bot_reach_valid (Ent (e), self->vr_botreach_h);
	}
	if (t4 || t5)
	{
		// bot_reach_end(BOT_REACH_AGAIN);
		qc::bot_reach_end (self, G->TRUE_);
		// return;
		return;
	}
	// vector p = bot_reach_point(e, self.vr_botreach_h);
	p = qc::bot_reach_point (Ent (e), self->vr_botreach_h);
	// if(p == '0 0 0' || vlen(p - xChest) > BOT_REACH_FAR * 1.25)
	t4 = qveq (p, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (t4))
	{
		t5 = qbi::vlen (p - xChest) > 60.0f;
	}
	if (t4 || t5)
	{
		// bot_reach_end(BOT_REACH_AGAIN); // (out of its reach now)
		qc::bot_reach_end (self, G->TRUE_);
		// return;
		return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// if(s == 1)
	if (s == 1.0f)
	{
		// self.vr_botoffgrip = FALSE;
		self.set (&qfields::vr_botoffgrip, 0.0f);
		// vector d = p - self.vr_botreach_at;
		d = p - self->vr_botreach_at;
		// float step = BOT_REACH_SPEED * m2u * frametime;
		step = m2u * G->frametime;
		// self.vr_botreach_at = vlen(d) <= step ? p : self.vr_botreach_at + normalize(d) * step;
		t4 = qbi::vlen (d) <= step;
		if (QI (t4))
		{
			ternary = p;
		}
		else
		{
			v0 = self->vr_botreach_at;
			v1 = qbi::normalize (d) * step;
			ternary = v0 + v1;
		}
		self.set (&qfields::vr_botreach_at, ternary);
		// if(self.vr_botreach_at == p && st >= BOT_REACH_OPEN)
		if (qveq (self->vr_botreach_at, p) && (st >= G->VR_PARRY_ROCK_))
		{
			// self.vr_botreach_s = 2;
			self.set (&qfields::vr_botreach_s, 2.0f);
			// self.vr_botreach_t = time;
			self.set (&qfields::vr_botreach_t, G->time);
			// self.vr_botoffgrip = TRUE; // (closes on it: the grip's press)
			self.set (&qfields::vr_botoffgrip, G->TRUE_);
			// return;
			return;
		}
		// else if(st > BOT_REACH_GIVEUP)
		if (st > G->VR_MELEE_GUN_LAND_)
		{
			// bot_reach_end(BOT_REACH_AGAIN);
			qc::bot_reach_end (self, G->TRUE_);
		}
		// return;
		return;
	}
	// if(s == 2)
	if (s == 2.0f)
	{
		// self.vr_botreach_at = p; // (closed on it, going with it)
		self.set (&qfields::vr_botreach_at, p);
		// if(self.vr_pdg_of == e && (e.flags & FL_CLIENT))
		if (self->vr_pdg_of.ofs () == e && (float)((int)E (e)->flags & (int)G->FL_CLIENT_))
		{
			// self.vr_botreach_s = 3; // (taken hold of: now the pull)
			self.set (&qfields::vr_botreach_s, 3.0f);
			// self.vr_botreach_t = time;
			self.set (&qfields::vr_botreach_t, G->time);
			// return;
			return;
		}
		// else if(st > BOT_GRIP_WAIT)
		if (st > G->VR_BLADE_FROM_CLUB_)
		{
			// bot_reach_end(BOT_REACH_AGAIN);
			qc::bot_reach_end (self, G->TRUE_);
		}
		// return;
		return;
	}
	// vector chest = e.origin + e.view_ofs * 0.6;
	chest = E (e)->origin + (E (e)->view_ofs * 0.600000024f);
	// self.vr_botreach_at = self.vr_botreach_at + normalize(self.vr_botreach_at - chest) * (BOT_PULL_SPEED * m2u * frametime);
	v0 = self->vr_botreach_at;
	v0 = v0 + (qbi::normalize (self->vr_botreach_at - chest) * ((G->VR_MELEE_WRIST_POMMEL_ * m2u) * G->frametime));
	self.set (&qfields::vr_botreach_at, v0);
	// if(self.vr_pdg_of != e || st > BOT_GRIP_WAIT)
	if ((self->vr_pdg_of.ofs () != e) || (st > G->VR_BLADE_FROM_CLUB_))
	{
		// bot_reach_end(BOT_REACH_AGAIN); // (taken, then the hand holds it: above; slipped off or let go)
		qc::bot_reach_end (self, G->TRUE_);
	}
	// };
}

// frikbot/bot_fight.qc:683
float bot_punch_pose (Ent self, glm::vec3 xChest, glm::vec3 xRest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_punch_pose);
	float st, thrust, t0;
	int e;
	glm::vec3 back, mid, aim;
	// float st = time - self.vr_botpunch;
	st = G->time - self->vr_botpunch;
	// entity e = self.vr_botpunch_of;
	e = self->vr_botpunch_of.ofs ();
	// if(self.vr_botpunch <= 0 || st < 0 || !e)
	t0 = (self->vr_botpunch <= 0.0f) || (st < 0.0f);
	if (t0 || QCPP_ENOT (e))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector back = xRest - v_forward * 4;
	back = xRest - (G->v_forward * 4.0f);
	// vector mid = (e.absmin + e.absmax) * 0.5 + '0 0 6';
	mid = ((E (e)->absmin + E (e)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 6.0f);
	// vector aim = mid + normalize(mid - back) * BOT_PUNCH_DEPTH;
	aim = mid + (qbi::normalize (mid - back) * G->MOVETYPE_BOUNCE_);
	// if(vlen(aim - xChest) > BOT_PUNCH_REACH)
	if (qbi::vlen (aim - xChest) > G->IID_LAVA_NAILS_)
	{
		// aim = xChest + normalize(aim - xChest) * BOT_PUNCH_REACH;
		aim = xChest + (qbi::normalize (aim - xChest) * G->IID_LAVA_NAILS_);
	}
	// float thrust = max(0.02, vlen(aim - back) / (BOT_PUNCH_SPEED * VRMetersToUnits()));
	t0 = qbi::vlen (aim - back);
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	thrust = qbi::max_ (0.0199999996f, t0 / (G->QVR_HS_RIGHT_HIP_HOLSTER_ * F (OFS_RETURN)));
	// vr_botfistdir = normalize(aim - back);
	G->vr_botfistdir = qbi::normalize (aim - back);
	// if(st < BOT_PUNCH_BACK)
	if (st < G->VR_BASH_GAP_)
	{
		// vr_botfist = xRest + (back - xRest) * (st / BOT_PUNCH_BACK);
		G->vr_botfist = xRest + ((back - xRest) * (st / G->VR_BASH_GAP_));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(st < BOT_PUNCH_BACK + thrust)
	if (st < (G->VR_BASH_GAP_ + thrust))
	{
		// vr_botfist = back + (aim - back) * ((st - BOT_PUNCH_BACK) / thrust);
		G->vr_botfist = back + ((aim - back) * ((st - G->VR_BASH_GAP_) / thrust));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(st < BOT_PUNCH_BACK + thrust + BOT_PUNCH_HOLD)
	if (st < ((G->VR_BASH_GAP_ + thrust) + G->VR_BASH_TRAVEL_))
	{
		// vr_botfist = aim;
		G->vr_botfist = aim;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(st < BOT_PUNCH_BACK + thrust + BOT_PUNCH_HOLD + BOT_PUNCH_REST)
	if (st < (((G->VR_BASH_GAP_ + thrust) + G->VR_BASH_TRAVEL_) + G->VR_PARRY_ROCK_))
	{
		// vr_botfist = aim + (xRest - aim) * ((st - BOT_PUNCH_BACK - thrust - BOT_PUNCH_HOLD) / BOT_PUNCH_REST);
		G->vr_botfist = aim +
		                ((xRest - aim) * ((((st - G->VR_BASH_GAP_) - thrust) - G->VR_BASH_TRAVEL_) / G->VR_PARRY_ROCK_));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_fight.qc:723
void bot_setvrfields ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_setvrfields);
	const Ent self = game::self ();
	float t3 = F (77541); // (read before written on a path: the VM's slot)
	float fresh, synth, m2u, t0;
	int t1 = I (77539); // (read before written on a path: the VM's slot)
	glm::vec3 wasR, wasU, aimAt, chest, rd, rm, ro, vm_, vo, ternary, ternary_77532, v0, v1;
	// if(self.ishuman)
	if (self->ishuman != 0.0f)
	{
		// return;
		return;
	}
	// vector wasR = v_right, wasU = v_up;
	wasR = G->v_right;
	wasU = G->v_up;
	// float fresh = self.vr_botvr_t != time;
	fresh = self->vr_botvr_t != G->time;
	// if(fresh)
	if (fresh != 0.0f)
	{
		// bot_parry_frame(); // (its guard: up when a blow comes, by its skill)
		qc::bot_parry_frame (self);
	}
	// self.v_viewangle = self.v_angle; // (its view as a client's move sends his: the flat guard's cone, VR_Parry_FlatGuard)
	self.set (&qfields::v_viewangle, self->v_angle);
	// vector aimAt = '0 0 0';
	aimAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(self.enemy && self.enemy.health > 0 && self.enemy != self)
	t0 = self->enemy.bits ();
	if (QI (t0))
	{
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (self->enemy != G->self);
	}
	if (t0 && QF (t1))
	{
		// aimAt = bot_aim_point(self.enemy); // (off by its skill's error: bot_aim_point)
		aimAt = qc::bot_aim_point (self, self->enemy);
	}
	// self.vr_botswing_ph = botflatpose(self, aimAt, self.vr_botswing, self.vr_botparry, self.vr_botwindup);
	self.set (&qfields::vr_botswing_ph,
	          bi::botflatpose (G->self, aimAt, self->vr_botswing, self->vr_botparry, self->vr_botwindup));
	// float synth = 0;
	synth = 0.0f;
	// if(self.vr_botswing_ph == 1)
	if (self->vr_botswing_ph == 1.0f)
	{
		// synth = VR_HANDSYNTH_MAIN;
		synth = G->VR_ATT_DAGGER_;
		// else if(self.vr_botswing_ph == 2)
	}
	else if (self->vr_botswing_ph == 2.0f)
	{
		// synth = VR_HANDACTION_MAIN;
		synth = G->FL_CLIENT_;
	}
	// if(self.vr_botparry >= 0.5 && VR_AG_Class(VRGetEntWeapon(self, cVR_MainHand)) == VR_AG_CLASS_MELEE)
	t0 = self->vr_botparry >= 0.5f;
	if (QI (t0))
	{
		t1 = QI (self->weapon);
		t3 = qc::VR_AG_Class (QF (t1) + (self->weapon2 * 0.0f)) == 1.0f;
	}
	if (t0 && t3)
	{
		// synth = synth | VR_HANDGUARD_MAIN; // (the flat guard's: any blow from the front parried, VR_Parry_FlatGuard)
		synth = (float)((int)synth | (int)G->VR_HANDGUARD_MAIN_);
	}
	// self.handsynth = synth;
	self.set (&qfields::handsynth, synth);
	// self.muzzlepos = weapondrawnpose(self, cVR_MainHand, 53);
	self.set (&qfields::muzzlepos, bi::weapondrawnpose (G->self, G->TRUE_, 53.0f));
	// if(self.muzzlepos == '0 0 0')
	if (qveq (self->muzzlepos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors(self.handrot);
		bi::makevectors (self->handrot);
		// self.muzzlepos = self.handpos + (v_forward * 24);
		self.set (&qfields::muzzlepos, self->handpos + (G->v_forward * 24.0f));
	}
	// self.offmuzzlepos = weapondrawnpose(self, cVR_OffHand, 53);
	self.set (&qfields::offmuzzlepos, bi::weapondrawnpose (G->self, G->cVR_OffHand, 53.0f));
	// if(self.offmuzzlepos == '0 0 0')
	if (qveq (self->offmuzzlepos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors(self.offhandrot);
		bi::makevectors (self->offhandrot);
		// self.offmuzzlepos = self.offhandpos + (v_forward * 24);
		self.set (&qfields::offmuzzlepos, self->offhandpos + (G->v_forward * 24.0f));
	}
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// vector chest = self.origin + '0 0 16' + (v_forward * 8);
	chest = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	// if(fresh)
	if (fresh != 0.0f)
	{
		// self.vr_botvr_t = time;
		self.set (&qfields::vr_botvr_t, G->time);
		// bot_reach_frame(chest);
		qc::bot_reach_frame (chest);
		// if(self.vr_botpunch > 0 && !bot_punch_pose(chest, self.offhandpos))
		t0 = self->vr_botpunch > 0.0f;
		if (QI (t0))
		{
			t3 = !qc::bot_punch_pose (self, chest, self->offhandpos);
		}
		if (t0 && t3)
		{
			// self.vr_botpunch = 0;
			self.set (&qfields::vr_botpunch, 0.0f);
			// self.vr_botpunch_end = time;
			self.set (&qfields::vr_botpunch_end, G->time);
		}
		// if(self.vr_botreach)
	}
	if (self->vr_botreach)
	{
		// vector rd = self.vr_botreach_at - chest;
		rd = self->vr_botreach_at - chest;
		// self.offhandpos = self.vr_botreach_at;
		self.set (&qfields::offhandpos, self->vr_botreach_at);
		// self.offhandrot = vectoangles(rd);
		self.set (&qfields::offhandrot, bi::vectoangles (rd));
		// self.offmuzzlepos = self.offhandpos + normalize(rd) * 24;
		v0 = self->offhandpos;
		v1 = qbi::normalize (rd) * 24.0f;
		self.set (&qfields::offmuzzlepos, v0 + v1);
		// else if(bot_punch_pose(chest, self.offhandpos))
	}
	else
	{
		t0 = qc::bot_punch_pose (self, chest, self->offhandpos) != 0.0f;
		if (QI (t0))
		{
			// self.offhandpos = vr_botfist;
			self.set (&qfields::offhandpos, G->vr_botfist);
			// self.offhandrot = vectoangles(vr_botfistdir);
			self.set (&qfields::offhandrot, bi::vectoangles (G->vr_botfistdir));
			// self.offmuzzlepos = self.offhandpos + vr_botfistdir * 24;
			self.set (&qfields::offmuzzlepos, self->offhandpos + (G->vr_botfistdir * 24.0f));
		}
		// if(fresh)
	}
	if (fresh != 0.0f)
	{
		// float m2u = VRMetersToUnits();
		m2u = qc::VRMetersToUnits ();
		// vector rm = self.handpos - self.origin, ro = self.offhandpos - self.origin;
		rm = self->handpos - self->origin;
		ro = self->offhandpos - self->origin;
		// vector vm = '0 0 0', vo = '0 0 0';
		vm_ = glm::vec3 (0.0f, 0.0f, 0.0f);
		vo = glm::vec3 (0.0f, 0.0f, 0.0f);
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// vm = (rm - self.vr_bothand_rel) * (1 / (frametime * m2u));
			vm_ = (rm - self->vr_bothand_rel) * (1.0f / (G->frametime * m2u));
			// vo = (ro - self.vr_botoffhand_rel) * (1 / (frametime * m2u));
			vo = (ro - self->vr_botoffhand_rel) * (1.0f / (G->frametime * m2u));
		}
		// self.handvel = vlen(vm) < 20 ? vm : '0 0 0';
		t0 = qbi::vlen (vm_) < 20.0f;
		if (QI (t0))
		{
			ternary = vm_;
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		self.set (&qfields::handvel, ternary);
		// self.offhandvel = vlen(vo) < 20 ? vo : '0 0 0';
		t0 = qbi::vlen (vo) < 20.0f;
		if (QI (t0))
		{
			ternary_77532 = vo;
		}
		else
		{
			ternary_77532 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		self.set (&qfields::offhandvel, ternary_77532);
		// self.vr_bothand_rel = rm;
		self.set (&qfields::vr_bothand_rel, rm);
		// self.vr_botoffhand_rel = ro;
		self.set (&qfields::vr_botoffhand_rel, ro);
		// self.vr_posetime = -1;
		self.set (&qfields::vr_posetime, -1.0f);
		// VRSetOffHandPrevGrabbingBit(self, VRGetOffHandGrabbingBit(self));
		qc::VRSetOffHandPrevGrabbingBit (G->self, float (!(!(float)((int)self->vrbits0 & (int)G->VR_ATT_DAGGER_))));
		// VRSetOffHandGrabbingBit(self, self.vr_botoffgrip);
		qc::VRSetOffHandGrabbingBit (G->self, self->vr_botoffgrip);
	}
	// v_right = wasR;
	G->v_right = wasR;
	// v_up = wasU;
	G->v_up = wasU;
	// VRSetTeleporting(self, FALSE);
	qc::VRSetTeleporting (G->self, G->cVR_OffHand);
	// VRSetMainHandGrabbingBit(self, TRUE);
	qc::VRSetMainHandGrabbingBit (G->self, G->TRUE_);
	// VRSetMainHandPrevGrabbingBit(self, TRUE);
	qc::VRSetMainHandPrevGrabbingBit (G->self, G->TRUE_);
	// sysweap (B Dual 7): the two-hand bit while the main hand holds a two-handed weapon and the off hand is free for it
	// (no weapon, not punching or reaching): its spread, heavy melee and parry as a player's (was: always cleared).
	qc::VRSet2HAiming (G->self, bot_two_handed (self));
	// VRSetOffHandReloadFlickingBit(self, TRUE);
	qc::VRSetOffHandReloadFlickingBit (G->self, G->TRUE_);
	// VRSetOffHandPrevReloadFlickingBit(self, TRUE);
	qc::VRSetOffHandPrevReloadFlickingBit (G->self, G->TRUE_);
	// VRSetMainHandReloadFlickingBit(self, TRUE);
	qc::VRSetMainHandReloadFlickingBit (G->self, G->TRUE_);
	// VRSetMainHandPrevReloadFlickingBit(self, TRUE);
	qc::VRSetMainHandPrevReloadFlickingBit (G->self, G->TRUE_);
	// }
}

// frikbot/bot_fight.qc:842
void bot_shoot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_shoot);
	const Ent self = game::self ();
	float t4 = F (86454); // (read before written on a path: the VM's slot)
	float g_, ow, t0, t2;
	int t3;
	// g = angcomp(self.v_angle_x, self.b_angle_x);
	g_ = qc::angcomp (self->v_angle.x, self->b_angle.x);
	// if(fabs(g) > 30)
	t0 = qbi::fabs (g_) > 30.0f;
	if (QI (t0))
	{
		// return; // argh, too far away
		return;
	}
	// g = angcomp(self.v_angle_y, self.b_angle_y);
	g_ = qc::angcomp (self->v_angle.y, self->b_angle.y);
	// if(fabs(g) > 30)
	t0 = qbi::fabs (g_) > 30.0f;
	if (QI (t0))
	{
		// return; // not again!
		return;
	}
	// if(!bot_fire_ready())
	t0 = qc::bot_fire_ready (self);
	if (!QI (t0))
	{
		// return; // QVR: its reaction to a new enemy, its pause between bursts (its skill's)
		return;
	}
	// bot_setvrfields();
	qc::bot_setvrfields ();
	// self.button0 = TRUE;
	self.set (&qfields::button0, G->TRUE_);
	// float ow = VRGetEntWeapon(self, cVR_OffHand);
	t2 = self->weapon2;
	ow = (self->weapon * 0.0f) + t2;
	// self.button3 = ((ow != WID_FIST) && (VR_AG_Class(ow) != VR_AG_CLASS_MELEE));
	t3 = QI (ow != 0.0f);
	if (t3)
	{
		t4 = qc::VR_AG_Class (ow) != 1.0f;
	}
	t3 = QI (QF (t3) && t4);
	self.set (&qfields::button3, QF (t3));
	// };
}

// frikbot/bot_fight.qc:867
float bot_dual_pick (Ent self, float mw, float mf)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_dual_pick);
	float w, i, ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509;
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// w = i == 0 ? WID_SUPER_NAILGUN : i == 1 ? WID_SUPER_SHOTGUN : i == 2 ? WID_NAILGUN : i == 3 ? WID_LIGHTNING :
		if (i == 0.0f)
		{
			ternary = 7.0f;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77504 = 5.0f;
			}
			else
			{
				if (i == 2.0f)
				{
					ternary_77505 = 6.0f;
				}
				else
				{
					if (i == 3.0f)
					{
						ternary_77506 = 11.0f;
						// i == 4 ? WID_SHOTGUN : i == 5 ? WID_GRENADE_LAUNCHER : i == 6 ? WID_NAILPISTOL : WID_REVOLVER;
					}
					else
					{
						if (i == 4.0f)
						{
							ternary_77507 = 4.0f;
						}
						else
						{
							if (i == 5.0f)
							{
								ternary_77508 = 8.0f;
							}
							else
							{
								if (i == 6.0f)
								{
									ternary_77509 = 29.0f;
								}
								else
								{
									ternary_77509 = 31.0f;
								}
								ternary_77508 = ternary_77509;
							}
							ternary_77507 = ternary_77508;
						}
						ternary_77506 = ternary_77507;
					}
					ternary_77505 = ternary_77506;
				}
				ternary_77504 = ternary_77505;
			}
			ternary = ternary_77504;
		}
		w = ternary;
		// if(w != mw && VR_WeaponUtil_EntHasWeapon(self, w) && VR_AG_Pairs(mw, mf, w, 0) && PlayerHasAmmoForWeapon(self, w, 0))
		if (((w != mw && qc::VR_WeaponUtil_EntHasWeapon (self, w)) && qc::VR_AG_Pairs (mw, mf, w, 0.0f)) &&
		    qc::PlayerHasAmmoForWeapon (self, w, 0.0f))
		{
			// return w;
			return w;
		}
		// }
		i = i + 1.0f;
	}
	// return WID_FIST;
	return 0.0f;
}

// frikbot/bot_fight.qc:885
void bot_offhand_ai ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_offhand_ai);
	float t11 = F (77531); // (read before written on a path: the VM's slot)
	float t22 = F (86474); // (read before written on a path: the VM's slot)
	float ow, mw, mf, dual, of, pick, vh, ternary, bestd, gun, d, t0, t2, t5, t9, t12, t14, t20;
	int os, en, best, e, t1, t3, t10, t13;
	glm::vec3 chest, p;
	// if(self.health <= 0 || self.vr_botreach || self.vr_botpunch > 0)
	t1 = E (G->self)->vr_botreach.ofs ();
	t0 = (E (G->self)->health <= 0.0f) || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->vr_botpunch > 0.0f);
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// float ow = VRGetEntWeapon(self, cVR_OffHand);
	t2 = E (G->self)->weapon2;
	ow = (E (G->self)->weapon * 0.0f) + t2;
	// float mw = VRGetEntWeapon(self, cVR_MainHand);
	t3 = QI (E (G->self)->weapon);
	mw = QF (t3) + (E (G->self)->weapon2 * 0.0f);
	// float mf = VRGetEntWeaponFlags(self, cVR_MainHand);
	t5 = E (G->self)->weaponflags;
	mf = t5 + (E (G->self)->weaponflags2 * 0.0f);
	// float dual = cvar_hget(cvarh_vr_bot_dual_wield) != 0;
	dual = qbi::cvar_hget (G->cvarh_vr_bot_dual_wield) != 0.0f;
	// if(ow != WID_FIST)
	if (ow != 0.0f)
	{
		// float of = VRGetEntWeaponFlags(self, cVR_OffHand);
		t9 = E (G->self)->weaponflags2;
		of = (E (G->self)->weaponflags * 0.0f) + t9;
		// if(dual && VR_AG_Class(ow) != VR_AG_CLASS_MELEE)
		t10 = QI (dual != 0.0f);
		if (t10)
		{
			t10 = QI (qc::VR_AG_Class (ow) != 1.0f);
		}
		if (dual && QF (t10))
		{
			// if(!VR_WeaponUtil_EntHasWeapon(self, ow))
			t10 = QI (qc::VR_WeaponUtil_EntHasWeapon (G->self, ow));
			if (!t10)
			{
				// VR_WeaponUtil_EntAddWeapon(self, ow);
				qc::VR_WeaponUtil_EntAddWeapon (G->self, ow);
			}
			// if(ow != mw && VR_AG_Pairs(mw, mf, ow, of) && PlayerHasAmmoForWeapon(self, ow, of))
			t10 = QI (ow != mw);
			if (t10)
			{
				F (OFS_RETURN) = qc::VR_AG_Pairs (mw, mf, ow, of);
			}
			t10 = QI (QF (t10) && F (OFS_RETURN));
			if (t10)
			{
				F (OFS_RETURN) = qc::PlayerHasAmmoForWeapon (G->self, ow, of);
			}
			if (QF (t10) && F (OFS_RETURN))
			{
				// return;
				return;
			}
			// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (G->self, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
			qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
			// return;
			return;
		}
		// entity os = self;
		os = G->self.ofs ();
		// if(VR_AG_Class(ow) != VR_AG_CLASS_MELEE && !W_CheckNoAmmo(cVR_OffHand))
		t10 = QI (qc::VR_AG_Class (ow) != 1.0f);
		if (t10)
		{
			t11 = !qc::W_CheckNoAmmo (game::self (), G->cVR_OffHand);
		}
		if (QF (t10) && t11)
		{
			// DropWeaponInHand(self, cVR_OffHand, ow, VRGetEntWeaponFlags(self, cVR_OffHand)); // (spent: its hand free again)
			t12 = E (G->self)->weaponflags2;
			qc::DropWeaponInHand (game::self (), G->self, G->cVR_OffHand, ow, (E (G->self)->weaponflags * 0.0f) + t12);
		}
		// self = os;
		G->self = Ent (os);
		// return;
		return;
	}
	// if(!VR_Hand_Free(self, cVR_OffHand, VR_HANDFREE_LOCKED))
	t13 = QI (qc::VR_Hand_Free (G->self, G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	if (!t13)
	{
		// return;
		return;
	}
	// if(dual && self.health > 0 && VR_AG_DualGun(mw, mf))
	t13 = QI (dual != 0.0f);
	if (t13)
	{
		t13 = QI (E (G->self)->health > 0.0f);
	}
	t13 = QI (dual && QF (t13));
	if (t13)
	{
		F (OFS_RETURN) = qc::VR_AG_DualGun (mw, mf);
	}
	t13 = QI (QF (t13) && F (OFS_RETURN));
	if (t13)
	{
		// float pick = bot_dual_pick(mw, mf);
		pick = qc::bot_dual_pick (game::self (), mw, mf);
		// if(pick != WID_FIST)
		t13 = QI (pick != 0.0f);
		if (t13)
		{
			// VRGiveEntWeapon(self, cVR_OffHand, pick, 0, 0);
			qc::VRGiveEntWeapon (G->self, G->cVR_OffHand, pick, 0.0f, 0.0f);
			// Publish the new model and reset only this hand's animation, as for a player switching weapons.
			qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
			// dprint(sprintf("botdual: %s holds its %s beside its %s\n", self.netname, WeaponIdToWeaponName(pick),
			// WeaponIdToWeaponName(mw)));
			t13 = QI (qc::WeaponIdToWeaponName (pick).bits ());
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (mw).id ();
			bi::dprint (bi::sprintf (qstr::botdual_s_holds_its_s_beside, E (G->self)->netname.bits (), t13, F (OFS_RETURN)));
			// return;
			return;
		}
		// makevectors(self.v_angle);
	}
	bi::makevectors (E (G->self)->v_angle);
	// vector chest = self.origin + '0 0 16' + (v_forward * 8);
	chest = (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	// entity en = self.enemy;
	en = E (G->self)->enemy.ofs ();
	// if(en && en.health > 0 && en.takedamage && vlen(en.origin - self.origin) < BOT_PUNCH_RANGE)
	if (en)
	{
		t13 = QI (E (en)->health > 0.0f);
	}
	t14 = E (en)->takedamage;
	t13 = QI ((QF (en) && QF (t13)) && t14);
	if (t13)
	{
		t14 = qbi::vlen (E (en)->origin - E (G->self)->origin) < G->VR_MELEE_TIPJUMP_;
	}
	if (QF (t13) && t14)
	{
		// if((en.flags & FL_CLIENT) && time >= self.vr_botreach_next && cvar_hget(cvarh_vr_player_disarm_pvp) &&
		t13 = QI ((float)((int)E (en)->flags & (int)G->FL_CLIENT_));
		t14 = QF (t13) != 0.0f;
		if (QI (t14))
		{
			t14 = G->time >= E (G->self)->vr_botreach_next;
		}
		t13 = QI (QF (t13) && t14);
		if (t13)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
		}
		t13 = QI (QF (t13) && F (OFS_RETURN));
		if (t13)
		{
			// cvar_hget(cvarh_vr_player_disarm_grab))
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
		}
		if (QF (t13) && F (OFS_RETURN))
		{
			// float vh = VRIsHandWeaponless(en, cVR_MainHand) ? cVR_OffHand : cVR_MainHand;
			t13 = QI (E (en)->weapon);
			if (((QF (t13) + (E (en)->weapon2 * 0.0f)) == 0.0f) != 0.0f)
			{
				ternary = G->cVR_OffHand;
			}
			else
			{
				ternary = G->TRUE_;
			}
			vh = ternary;
			// vector p = bot_reach_point(en, vh);
			p = qc::bot_reach_point (Ent (en), vh);
			// if(!VRIsHandWeaponless(en, vh) && p != '0 0 0' && vlen(p - chest) <= BOT_REACH_FAR)
			t20 = !(((E (en)->weapon * (vh != G->cVR_OffHand)) + (E (en)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f);
			t22 = qvne (p, glm::vec3 (0.0f, 0.0f, 0.0f));
			t20 = t20 && t22;
			if (QI (t20))
			{
				t22 = qbi::vlen (p - chest) <= G->VR_MELEE_RIBS_;
			}
			if (t20 && t22)
			{
				// bot_reach_start(en, vh, self.offhandpos);
				qc::bot_reach_start (game::self (), Ent (en), vh, E (G->self)->offhandpos);
				// return;
				return;
			}
			// if(time >= self.vr_botpunch_end + BOT_PUNCH_WAIT)
		}
		if (G->time >= (E (G->self)->vr_botpunch_end + G->cVR_Forcegrab_AfterFoe))
		{
			// bot_punch_start(en);
			qc::bot_punch_start (game::self (), Ent (en));
		}
		// return;
		return;
	}
	// if(time < self.vr_botreach_next)
	if (G->time < E (G->self)->vr_botreach_next)
	{
		// return;
		return;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = BOT_REACH_FAR;
	bestd = G->VR_MELEE_RIBS_;
	// for(entity e = findradius(chest, BOT_REACH_FAR); e; e = e.chain)
	RadiusList inRange (chest, G->VR_MELEE_RIBS_);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float gun = (e.handtouch == wpnthrow_handtouch) && (e.vr_wpn_from != self) &&
		t20 = E (e)->handtouch == G->wpnthrow_handtouch;
		if (QI (t20))
		{
			t22 = E (e)->vr_wpn_from != G->self;
		}
		t20 = t20 && t22;
		if (QI (t20))
		{
			// (VR_AG_Class(e.weapon) != VR_AG_CLASS_MELEE);
			t22 = qc::VR_AG_Class (E (e)->weapon) != 1.0f;
		}
		gun = t20 && t22;
		// if((gun || e.handtouch == BackpackTouch) && !VR_Run_RefusesEnt(e))
		t20 = gun != 0.0f;
		if (!QI (t20))
		{
			t20 = E (e)->handtouch == G->BackpackTouch;
		}
		t20 = gun || t20;
		if (QI (t20))
		{
			t22 = !qc::VR_Run_RefusesEnt (Ent (e));
		}
		if (t20 && t22)
		{
			// float d = vlen((e.absmin + e.absmax) * 0.5 - chest);
			d = qbi::vlen (((E (e)->absmin + E (e)->absmax) * 0.5f) - chest);
			// if(d < bestd)
			if (d < bestd)
			{
				// best = e;
				best = e;
				// bestd = d;
				bestd = d;
			}
			// }
		}
		e = inRange.next ();
	}
	// if(best)
	if (best)
	{
		// bot_reach_start(best, 0, self.offhandpos);
		qc::bot_reach_start (game::self (), Ent (best), 0.0f, E (G->self)->offhandpos);
	}
	// };
}

// frikbot/bot_fight.qc:999
void bot_fight_style ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_fight_style);
	const Ent self = game::self ();
	float mysz, foesz, foedist;
	int t7;
	glm::vec3 v1, v2, org, v, v0, v1_86419;
	// vector v1 = '0 0 0';
	v1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector v2 = '0 0 0';
	v2 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(self.enemy.health <= 0)
	if (E (self->enemy)->health <= 0.0f)
	{
		// self.enemy = world;
		self.set (&qfields::enemy, G->world);
		// return;
		return;
	}
	// if(!self.enemy.takedamage)
	if (!QI (E (self->enemy)->takedamage))
	{
		// self.enemy = world;
		self.set (&qfields::enemy, G->world);
		// return;
		return;
	}
	// if(!fisible(self.enemy))
	t7 = QI (qc::fisible (self, self->enemy));
	if (!t7)
	{
		// self.enemy = world;
		self.set (&qfields::enemy, G->world);
		// return;
		return;
	}
	// vector org = realorigin(self.enemy);
	org = qc::realorigin (self->enemy);
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// float foedist = vlen(org - self.origin);
	foedist = qbi::vlen (org - self->origin);
	// vector v = weapon_range(self.weapon);
	v = qc::weapon_range (self->weapon);
	// if(foedist > v_y && foedist < v_z)
	if ((foedist > v.y) && (foedist < v.z))
	{
		// traceline(self.origin + self.view_ofs, self.origin + self.view_ofs + v_forward * v_z, FALSE, self);
		v0 = self->origin + self->view_ofs;
		v1_86419 = self->origin + self->view_ofs;
		bi::traceline (v0, v1_86419 + (G->v_forward * v.z), G->cVR_OffHand, G->self);
		// if(vlen(trace_endpos - (self.origin + self.view_ofs)) >= v_y)
		t7 = QI (qbi::vlen (G->trace_endpos - (self->origin + self->view_ofs)) >= v.y);
		if (t7)
		{
			// if(trace_ent.classname == "player")
			if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::player))
			{
				// if((trace_ent.team == self.team && teamplay) || (coop))
				if (((E (G->trace_ent)->team == self->team) && G->teamplay) || G->coop)
				{
					// return;
					return;
				}
				// bot_shoot();
			}
			qc::bot_shoot ();
		}
		// else
		// bot_weapon_switch(foedist);
	}
	else
	{
		qc::bot_weapon_switch (self, foedist);
		// if(!(self.b_aiflags & (AI_PRECISION | AI_BLIND | AI_OBSTRUCTED)))
	}
	if (!QI ((float)((int)self->b_aiflags & (int)161.0f)))
	{
		// foesz = bot_size_player(self.enemy);
		foesz = qc::bot_size_player (self->enemy);
		// mysz = bot_size_player(self) + 5;
		mysz = qc::bot_size_player (G->self) + 5.0f;
		// if(foesz > mysz)
		if (foesz > mysz)
		{
			// if(teamplay)
			if (G->teamplay != 0.0f)
			{
				// if(random() < 0.02)
				t7 = QI (qbi::random () < 0.0199999996f);
				if (t7)
				{
					// bot_start_topic(5);
					qc::bot_start_topic (self, 5.0f);
					// self.b_chattime = 1;
					self.set (&qfields::b_chattime, 1.0f);
				}
				// return;
			}
			return;
		}
		// else if(mysz < 140)
		if (mysz < 140.0f)
		{
			// return;
			return;
		}
		// else if(self.avoid)
		if (self->avoid)
		{
			// if(self.avoid.velocity)
			if (!qvnot (E (self->avoid)->velocity))
			{
				// v = self.avoid.velocity;
				v = E (self->avoid)->velocity;
				// else
				// v = normalize(self.avoid.origin - self.origin);
			}
			else
			{
				v = qbi::normalize (E (self->avoid)->origin - self->origin);
				// v1_x = v_y * -1;
			}
			v1.x = v.y * -1.0f;
			// v1_y = v_x;
			v1.y = v.x;
			// v2_x = v_y;
			v2.x = v.y;
			// v2_y = v_x * -1;
			v2.y = v.x * -1.0f;
			// foedist = vlen(self.avoid.origin - (self.origin + v1));
			foedist = qbi::vlen (E (self->avoid)->origin - (self->origin + v1));
			// if(foedist < vlen(self.avoid.origin - (self.origin + v2)))
			t7 = QI (foedist < qbi::vlen (E (self->avoid)->origin - (self->origin + v2)));
			if (t7)
			{
				// frik_walkmove(v2);
				qc::frik_walkmove (self, v2);
				// else
				return;
			}
			// frik_walkmove(v1);
			qc::frik_walkmove (self, v1);
			// else if(!(self.enemy.flags & FL_MONSTER))
			return;
		}
		if (QI ((float)((int)E (self->enemy)->flags & (int)G->FL_MONSTER_)))
		{
			return;
		}
		// if(foedist + 32 <  v_x)
		if ((foedist + 32.0f) < v.x)
		{
			// frik_walkmove(self.origin - org);
			qc::frik_walkmove (self, self->origin - org);
			// else if(foedist - 32 >  v_x)
			return;
		}
		if ((foedist - 32.0f) > v.x)
		{
			// frik_walkmove(org - self.origin);
			qc::frik_walkmove (self, org - self->origin);
			// else if(self.wallhug)
			return;
		}
		if (self->wallhug != 0.0f)
		{
			// frik_walkmove(v_right);
			qc::frik_walkmove (self, G->v_right);
			// else
			return;
		}
		// frik_walkmove(v_right * -1);
		qc::frik_walkmove (self, G->v_right * -1.0f);
		// };
		return;
	}
	// foesz = bot_size_player(self.enemy);
	foesz = qc::bot_size_player (self->enemy);
	// mysz = bot_size_player(self) + 5;
	mysz = qc::bot_size_player (G->self) + 5.0f;
	// if(foesz > mysz)
	if (foesz > mysz)
	{
		// return;
		return;
	}
	// else if(mysz < 140)
	if (mysz < 140.0f)
	{
		// return;
		return;
	}
	// self.keys = self.keys & 960;
	self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ent_is_holding ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ent_is_holding (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void bot_size_player ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_size_player (Ent (I (OFS_PARM0)));
}
void bot_dodge_stuff ()
{
	float* const qg = qcvm->globals;
	qc::bot_dodge_stuff (game::self ());
	QCPP_DONEG ();
}
void weapon_range ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::weapon_range (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void bot_has_usable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_has_usable (game::self (), F (OFS_PARM0));
}
void bot_melee_weapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_melee_weapon (game::self ());
}
void bot_pick_nth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_pick_nth (F (OFS_PARM0));
}
void bot_clips_to_ammo ()
{
	float* const qg = qcvm->globals;
	qc::bot_clips_to_ammo (game::self ());
	QCPP_DONEG ();
}
void bot_can_fire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_can_fire (game::self (), F (OFS_PARM0));
}
void bot_pick_weapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_pick_weapon (game::self (), F (OFS_PARM0));
}
void bot_weapon_switch ()
{
	float* const qg = qcvm->globals;
	qc::bot_weapon_switch (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void bot_by_skill ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_by_skill (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void bot_aim_err ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_aim_err (Ent (I (OFS_PARM0)));
}
void bot_aim_lag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_aim_lag (Ent (I (OFS_PARM0)));
}
void bot_react ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_react (Ent (I (OFS_PARM0)));
}
void bot_burst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_burst (Ent (I (OFS_PARM0)));
}
void bot_pause ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_pause (Ent (I (OFS_PARM0)));
}
void bot_turn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_turn (Ent (I (OFS_PARM0)));
}
void bot_notice ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_notice (Ent (I (OFS_PARM0)));
}
void bot_aim_point ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::bot_aim_point (game::self (), Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void bot_fire_ready ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_fire_ready (game::self ());
}
void bot_windup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_windup (Ent (I (OFS_PARM0)));
}
void bot_blow_coming ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_blow_coming (game::self (), Ent (I (OFS_PARM0)));
}
void bot_parry_frame ()
{
	float* const qg = qcvm->globals;
	qc::bot_parry_frame (game::self ());
	QCPP_DONEG ();
}
void bot_reach_point ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::bot_reach_point (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void bot_reach_end ()
{
	float* const qg = qcvm->globals;
	qc::bot_reach_end (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void bot_reach_start ()
{
	float* const qg = qcvm->globals;
	qc::bot_reach_start (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void bot_punch_start ()
{
	float* const qg = qcvm->globals;
	qc::bot_punch_start (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void bot_reach_valid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_reach_valid (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void bot_reach_frame ()
{
	float* const qg = qcvm->globals;
	qc::bot_reach_frame (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void bot_punch_pose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_punch_pose (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
}
void bot_setvrfields ()
{
	float* const qg = qcvm->globals;
	qc::bot_setvrfields ();
	QCPP_DONEG ();
}
void bot_shoot ()
{
	float* const qg = qcvm->globals;
	qc::bot_shoot ();
	QCPP_DONEG ();
}
void bot_dual_pick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bot_dual_pick (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void bot_offhand_ai ()
{
	float* const qg = qcvm->globals;
	qc::bot_offhand_ai ();
	QCPP_DONEG ();
}
void bot_fight_style ()
{
	float* const qg = qcvm->globals;
	qc::bot_fight_style ();
	QCPP_DONEG ();
}
} // namespace qct
