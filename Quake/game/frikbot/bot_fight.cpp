// bot_fight.cpp -- the game code of QuakeC's frikbot/bot_fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int vr_botreact_at = 179;
constexpr int vr_botparry_until = 170;
constexpr int vr_botparry_next = 171;
} // namespace fld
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
constexpr int BackpackTouch = 875;
constexpr int wpnthrow_handtouch = 3022;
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
	return (E (e)->weapon == wid) || (E (e)->weapon2 == wid);
}

// frikbot/bot_fight.qc:53
float bot_size_player (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_size_player);
	float sz = E (e)->health + (E (e)->armorvalue * E (e)->armortype);
	// if(ent_is_holding(e, WID_ROCKET_LAUNCHER))
	if (qc::ent_is_holding (e, 10.0f) != 0.0f)
	{
		sz = sz + 60.0f;
		// else if(ent_is_holding(e, WID_LIGHTNING))
	}
	else
	{
		if (qc::ent_is_holding (e, 11.0f) != 0.0f)
		{
			sz = sz + 60.0f;
			// else if(ent_is_holding(e, WID_GRENADE_LAUNCHER))
		}
		else
		{
			if (qc::ent_is_holding (e, 8.0f) != 0.0f)
			{
				sz = sz + 50.0f;
				// else if(ent_is_holding(e, WID_SUPER_NAILGUN))
			}
			else
			{
				if (qc::ent_is_holding (e, 7.0f) != 0.0f)
				{
					sz = sz + 50.0f;
					// else if(ent_is_holding(e, WID_NAILGUN))
				}
				else
				{
					if (qc::ent_is_holding (e, 6.0f) != 0.0f)
					{
						sz = sz + 40.0f;
						// else if(ent_is_holding(e, WID_SUPER_SHOTGUN))
					}
					else
					{
						if (qc::ent_is_holding (e, 5.0f) != 0.0f)
						{
							sz = sz + 40.0f;
							// else if(ent_is_holding(e, WID_SHOTGUN))
						}
						else
						{
							if (qc::ent_is_holding (e, 4.0f) != 0.0f)
							{
								sz = sz + 10.0f;
								// else if(ent_is_holding(e, WID_AXE))
							}
							else
							{
								if (qc::ent_is_holding (e, 2.0f) != 0.0f)
								{
									sz = sz - 50.0f;
								}
							}
						}
					}
				}
			}
		}
	}
	if (qc::VR_ItemUtil_EntHasItem (e, qk::IID_QUAD) != 0.0f)
	{
		sz = sz + 200.0f;
	}
	if (qc::VR_ItemUtil_EntHasItem (e, qk::IID_INVULNERABILITY) != 0.0f)
	{
		sz = sz + 300.0f;
	}
	if (qc::VR_ItemUtil_EntHasItem (e, qk::IID_INVISIBILITY) != 0.0f)
	{
		sz = sz + 250.0f;
	}
	return sz;
}

// frikbot/bot_fight.qc:88
void bot_dodge_stuff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_dodge_stuff);
	float foesz, flen, tsz, t0;
	if (G->waypoint_mode > qk::WM_LOADED)
	{
		return;
	}
	self.set (&qfields::avoid, G->world);
	if (self->enemy)
	{
		glm::vec3 v0 = self->origin;
		glm::vec3 v = v0 - qc::realorigin (self->enemy);
		foesz = qc::bot_size_player (self->enemy);
		foesz = foesz + (qbi::vlen (v) * 0.5f);
	}
	else
	{
		foesz = 9999999.0f;
	}
	float avdist = 256.0f;
	int foe = bi::find (G->world, fld::classname, qstr::grenade).ofs ();
	while (frame.turn () && foe)
	{
		flen = qbi::vlen (E (foe)->origin - self->origin);
		if (flen < avdist)
		{
			avdist = flen;
			self.set (&qfields::avoid, Ent (foe));
		}
		foe = bi::find (Ent (foe), fld::classname, qstr::grenade).ofs ();
	}
	if (!self->avoid)
	{
		foe = bi::find (G->world, fld::classname, qstr::missile).ofs ();
		while (frame.turn () && foe)
		{
			if (E (foe)->owner != self)
			{
				flen = qbi::vlen (E (foe)->origin - self->origin);
				if (flen < avdist)
				{
					avdist = flen;
					self.set (&qfields::avoid, Ent (foe));
				}
			}
			foe = bi::find (Ent (foe), fld::classname, qstr::missile).ofs ();
		}
		if (!self->avoid)
		{
			foe = bi::find (G->world, fld::classname, qstr::spike).ofs ();
			while (frame.turn () && foe)
			{
				if (E (foe)->owner != self)
				{
					flen = qbi::vlen (E (foe)->origin - self->origin);
					if (flen < avdist)
					{
						avdist = flen;
						self.set (&qfields::avoid, Ent (foe));
					}
				}
				foe = bi::find (Ent (foe), fld::classname, qstr::spike).ofs ();
			}
		}
	}
	if (G->coop != 0.0f)
	{
		if (self->enemy)
		{
			return;
		}
		RadiusList inRange (self->origin, 9999.0f);
		foe = inRange.next ();
		while (frame.turn ())
		{
			if (!foe)
			{
				return;
			}
			if ((float)((int)E (foe)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
				if (E (foe)->health > 0.0f)
				{
					t0 = qc::bot_size_player (Ent (foe));
					tsz = t0 + (qbi::vlen (E (foe)->origin - self->origin) * 0.5f);
					if (tsz < foesz)
					{
						if (qc::fisible (self, Ent (foe)) != 0.0f)
						{
							self.set (&qfields::enemy, Ent (foe));
							foesz = tsz;
						}
					}
				}
			}
			foe = inRange.next ();
		}
	}
	foe = G->player_head.ofs ();
	while (frame.turn () && foe)
	{
		if (foe != self.ofs ())
		{
			if (E (foe)->modelindex != 0.0f)
			{
				if (E (foe)->health > 0.0f)
				{
					if (!(G->teamplay && (G->teamplay != 0.0f) && (self->team == E (foe)->team)))
					{
						t0 = qc::bot_size_player (Ent (foe));
						tsz = t0 + (qbi::vlen (E (foe)->origin - self->origin) * 0.5f);
						if (tsz < foesz)
						{
							t0 = qc::fov (self, Ent (foe));
							float t1 = t0 != 0.0f;
							if (QI (t1))
							{
								t1 = qbi::vlen (E (foe)->origin - self->origin);
								t1 = t1 <= qc::bot_notice (self);
							}
							if ((t0 && t1) || (E (foe)->b_sound > G->time) || (self->b_skill == 3.0f))
							{
								if (qc::fisible (self, Ent (foe)) != 0.0f)
								{
									self.set (&qfields::enemy, Ent (foe));
									foesz = tsz;
								}
							}
						}
					}
				}
			}
		}
		foe = E (foe)->_next.ofs ();
	}
}

// frikbot/bot_fight.qc:232
glm::vec3 weapon_range (float wid)
{
	const FnFrame frame (fnum::weapon_range);
	if (wid == WID_AXE)
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	if (wid == WID_MJOLNIR)
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	// if(wid == WID_SWORD || wid == WID_CROWBAR || wid == WID_SUPERAXE) { return '48 0 64'; } // QVR: its melee weapon
	if ((wid == WID_SWORD) || (wid == WID_CROWBAR) || (wid == 18.0f))
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	if (wid == WID_SHOTGUN)
	{
		return glm::vec3 (128.0f, 8.0f, 3000.0f);
	}
	if (wid == WID_SUPER_SHOTGUN)
	{
		return glm::vec3 (128.0f, 0.0f, 3000.0f);
	}
	if (wid == WID_NAILGUN)
	{
		return glm::vec3 (180.0f, 0.0f, 3000.0f);
	}
	if (wid == WID_SUPER_NAILGUN)
	{
		return glm::vec3 (180.0f, 0.0f, 3000.0f);
	}
	if (wid == WID_GRENADE_LAUNCHER)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	if (wid == WID_PROXIMITY_GUN)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	if (wid == WID_ROCKET_LAUNCHER)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	if (wid == WID_LIGHTNING)
	{
		return glm::vec3 (350.0f, 0.0f, 512.0f);
	}
	if (wid == WID_LASER_CANNON)
	{
		return glm::vec3 (350.0f, 0.0f, 512.0f);
	}
	float c = qc::VR_AG_Class (wid);
	if ((c == VR_AG_CLASS_MELEE) || (c == VR_AG_CLASS_FISTS))
	{
		return glm::vec3 (48.0f, 0.0f, 64.0f);
	}
	if (c == VR_AG_CLASS_EXPLOSIVE)
	{
		return glm::vec3 (180.0f, 48.0f, 3000.0f);
	}
	if (c == VR_AG_CLASS_AUTO)
	{
		return glm::vec3 (180.0f, 0.0f, 3000.0f);
	}
	return glm::vec3 (128.0f, 8.0f, 3000.0f);
}

// frikbot/bot_fight.qc:267
float bot_has_usable (Ent self, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_has_usable);
	return qc::VR_WeaponUtil_EntHasWeapon (self, wid) && !qc::VR_Run_RefusesFire (wid);
}

// frikbot/bot_fight.qc:274
float bot_melee_weapon (Ent self)
{
	const FnFrame frame (fnum::bot_melee_weapon);
	float m = self->holsterweapon2;
	// if(m == WID_SWORD || m == WID_CROWBAR || m == WID_SUPERAXE) { return m; }
	if ((m == WID_SWORD) || (m == WID_CROWBAR) || (m == 18.0f))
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
	float hand = 0.0f;
	while (frame.turn () && (hand < 2.0f))
	{
		float xHand = hand == 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		float n = qc::VRGetEntWeaponClip (self, xHand);
		float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
		if (n > 0.0f && qc::WeaponIdToSupportsReload (wid))
		{
			float aid = qc::WeaponIdToAmmoId (wid,
			                                  (self->weaponflags * (xHand != qk::cVR_OffHand)) +
			                                      (self->weaponflags2 * (xHand == qk::cVR_OffHand)));
			if (aid != qk::AID_NONE)
			{
				qc::VR_AmmoUtil_SetAmmoCountByAmmoId (self, aid, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid) + n);
			}
			qc::VRSetEntWeaponClip (self, xHand, 0.0f);
		}
		hand = hand + 1.0f;
	}
}

// frikbot/bot_fight.qc:318
float bot_can_fire (Ent self, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_can_fire);
	if (!qc::bot_has_usable (self, wid) || (wid == WID_LIGHTNING && self->waterlevel > 1.0f))
	{
		return 0.0f;
	}
	float aid = qc::WeaponIdToAmmoId (wid, 0.0f);
	if (aid == qk::AID_NONE)
	{
		return 1.0f;
	}
	float need = (wid == WID_SUPER_SHOTGUN) || (wid == WID_SUPER_NAILGUN) ? 2.0f : 1.0f;
	return float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, aid) >= need);
}

// frikbot/bot_fight.qc:333
float bot_pick_weapon (Ent self, float brange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_pick_weapon);
	float t3 = F (86430); // (read before written on a path: the VM's slot)
	float i = 0.0f;
	while (frame.turn () && (i < qk::BOT_PICKS))
	{
		float wid = qc::bot_pick_nth (i);
		if (qc::bot_can_fire (self, wid) != 0.0f)
		{
			glm::vec3 v = qc::weapon_range (wid);
			bool t2 = brange == -1.0f;
			if (!t2)
			{
				t3 = (brange >= v.y) && (brange <= v.z);
			}
			if (t2 || t3)
			{
				return wid;
			}
		}
		i = i + 1.0f;
	}
	return qc::bot_melee_weapon (self);
}

// frikbot/bot_fight.qc:350
void bot_weapon_switch (Ent self, float brange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_weapon_switch);
	float wid = qc::bot_pick_weapon (self, brange);
	if ((wid != self->weapon) && (wid == self->holsterweapon2))
	{
		// (the dagger's kind: VR_ADMelee_Flags)
		self.set (&qfields::weaponflags, self->holsterweaponflags2);
	}
	else
	{
		if (((wid != self->weapon) && (self->weapon == self->holsterweapon2)) && self->weapon == WID_SWORD)
		{
			// (the dagger's kind not carried onto a gun)
			self.set (&qfields::weaponflags, 0.0f);
		}
	}
	// When the off hand holds the chosen weapon, move it now. Otherwise a reach or punch can
	// postpone bot_offhand_ai and leave a copy in each hand.
	if (wid != 0.0f && wid == self->weapon2 && wid != self->weapon)
	{
		self.set (&qfields::weaponflags, self->weaponflags2);
		qc::VRMoveEntWeaponInst (self, 0.0f, 1.0f);
		qc::VRSetHandEmpty (self, 0.0f);
	}
	self.set (&qfields::weapon, wid);
	qc::W_SetCurrentAmmo (self);
}

// frikbot/bot_fight.qc:376
float bot_by_skill (float sk, float a, float b, float c, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_by_skill);
	float ternary, ternary_77505, ternary_77506;
	sk = qbi::max_ (0.0f, qbi::min_ (3.0f, qbi::rint (sk)));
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
	// degrees
	return qc::bot_by_skill (E (b)->b_skill, 6.0f, 4.0f, 2.5f, 1.20000005f);
}

// frikbot/bot_fight.qc:381
float bot_aim_lag (Ent b)
{
	const FnFrame frame (fnum::bot_aim_lag);
	// s
	return qc::bot_by_skill (E (b)->b_skill, 0.119999997f, 0.0799999982f, 0.0500000007f, 0.0199999996f);
}

// frikbot/bot_fight.qc:382
float bot_react (Ent b)
{
	const FnFrame frame (fnum::bot_react);
	// s
	return qc::bot_by_skill (E (b)->b_skill, 0.800000012f, 0.550000012f, 0.349999994f, 0.200000003f);
}

// frikbot/bot_fight.qc:383
float bot_burst (Ent b)
{
	const FnFrame frame (fnum::bot_burst);
	// s
	return qc::bot_by_skill (E (b)->b_skill, 0.899999976f, 1.20000005f, 1.79999995f, 3.0f);
}

// frikbot/bot_fight.qc:384
float bot_pause (Ent b)
{
	const FnFrame frame (fnum::bot_pause);
	// s
	return qc::bot_by_skill (E (b)->b_skill, 0.699999988f, 0.5f, 0.300000012f, 0.150000006f);
}

// frikbot/bot_fight.qc:385
float bot_turn (Ent b)
{
	const FnFrame frame (fnum::bot_turn);
	// of the keys' turn speed
	return qc::bot_by_skill (E (b)->b_skill, 0.600000024f, 0.800000012f, 1.0f, 1.0f);
}

// frikbot/bot_fight.qc:386
float bot_notice (Ent b)
{
	const FnFrame frame (fnum::bot_notice);
	// units
	return qc::bot_by_skill (E (b)->b_skill, 800.0f, 1200.0f, 1800.0f, 100000.0f);
}

// frikbot/bot_fight.qc:391
glm::vec3 bot_aim_point (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_aim_point);
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	float scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_aim_error));
	if (scale <= 0.0f)
	{
		return mid;
	}
	if (G->time >= self->vr_botaim_next)
	{
		float ang = (qc::bot_aim_err (self) * scale) * 0.0174532924f;
		float r = (qbi::sin (ang) / qbi::cos (ang)) * qbi::sqrt (qbi::random ());
		float a = (qbi::random () * 2.0f) * 3.14159274f;
		self.set (&qfields::vr_botaim_err,
		          (glm::vec3 (1.0f, 0.0f, 0.0f) * (r * qbi::cos (a))) + (glm::vec3 (0.0f, 1.0f, 0.0f) * (r * qbi::sin (a))));
		self.set (&qfields::vr_botaim_next, G->time + (qk::BOT_AIM_REDRAW * (0.75f + (qbi::random () * 0.5f))));
	}
	glm::vec3 v0 = E (e)->velocity;
	glm::vec3 at = mid - (v0 * (qc::bot_aim_lag (self) * scale));
	glm::vec3 eye = self->origin + self->view_ofs;
	float dist = qbi::vlen (at - eye);
	bi::makevectors (bi::vectoangles (at - eye));
	return at + (((G->v_right * self->vr_botaim_err.x) + (G->v_up * self->vr_botaim_err.y)) * dist);
}

// frikbot/bot_fight.qc:417
float bot_fire_ready (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_fire_ready);
	int t1 = self->vr_botreact_of.ofs ();
	int t0 = QI (self->enemy.ofs () != t1);
	if (!t0)
	{
		t1 = QI ((G->time - self->vr_botreact_seen) > 1.0f);
	}
	if (QF (t0) || QF (t1))
	{
		self.set (&qfields::vr_botreact_of, self->enemy);
		t0 = QI (qc::bot_react (self));
		t0 = QI (QF (t0) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_reaction)));
		t1 = QCPP_ADDRESS (self, fld::vr_botreact_at, 431068);
		QCPP_STOREP (t1, QI (G->time + QF (t0)));
		self.set (&qfields::vr_botburst_until, 0.0f);
	}
	self.set (&qfields::vr_botreact_seen, G->time);
	if (G->time < self->vr_botreact_at)
	{
		return 0.0f;
	}
	if (G->time >= self->vr_botburst_until)
	{
		t0 = QI (self->vr_botburst_until > 0.0f);
		if (t0)
		{
			t1 = QI (self->vr_botburst_until);
			float t2 = qc::bot_pause (self);
			t1 = QI (G->time < (QF (t1) + (t2 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_reaction)))));
		}
		if (QF (t0) && QF (t1))
		{
			// (its pause)
			return 0.0f;
		}
		float t90 = qc::bot_burst (self);
		self.set (&qfields::vr_botburst_until, G->time + t90);
	}
	return 1.0f;
}

// frikbot/bot_fight.qc:444
float bot_windup (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_windup);
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bot_swing_windup));
	return t0 * qc::bot_by_skill (E (b)->b_skill, 1.0f, 0.75f, 0.5f, 0.25f);
}

// frikbot/bot_fight.qc:460
float bot_blow_coming (Ent self, Ent a)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_blow_coming);
	if (QCPP_ENOT (a) || (a == self) || (E (a)->health <= 0.0f) ||
	    (qbi::vlen (E (a)->origin - self->origin) > qk::BOT_PARRY_NEAR))
	{
		return 0.0f;
	}
	if ((float)((int)E (a)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (!QI (E (a)->ishuman))
		{
			return (E (a)->vr_botswing > 0.0f) &&
			       ((G->time - E (a)->vr_botswing) < (qk::BOT_PARRY_SWING + E (a)->vr_botwindup));
		}
		// if(VR_AG_Class(VRGetEntWeapon(a, cVR_MainHand)) == VR_AG_CLASS_MELEE && VRHandsTracked(a) && !VR_FlatPlay(a) &&
		float t0 = E (a)->weapon;
		if ((qc::VR_AG_Class (t0 + (E (a)->weapon2 * 0.0f)) == 1.0f) &&
		    !(!(float)((int)E (a)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) && !qc::VR_FlatPlay (a) &&
		    (qbi::vlen (E (a)->handvel) > qk::BOT_PARRY_HANDV))
		{
			// (a headset's swing)
			return 1.0f;
		}
		// (a flat player's button)
		float t2 = qc::VR_HandMotionAction (a, qk::cVR_MainHand);
		if (!(t2 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_HandMotionAction (a, qk::cVR_OffHand);
		}
		return t2 || F (OFS_RETURN);
	}
	return ((float)((int)E (a)->flags & (int)qk::FL_MONSTER) && (E (a)->enemy == self)) &&
	       qc::VR_Parry_MeleeMonster (a) && (E (a)->attack_state == qk::AS_MELEE);
}

// frikbot/bot_fight.qc:483
void bot_parry_frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_parry_frame);
	// float melee = VR_AG_Class(VRGetEntWeapon(self, cVR_MainHand)) == VR_AG_CLASS_MELEE;
	float melee = qc::VR_AG_Class (self->weapon + (self->weapon2 * 0.0f)) == VR_AG_CLASS_MELEE;
	if ((self->health <= 0.0f) || !melee)
	{
		self.set (&qfields::vr_botparry, 0.0f);
		self.set (&qfields::vr_botparry_until, 0.0f);
		return;
	}
	if ((G->time >= self->vr_botparry_next) && (self->vr_botparry_until < G->time))
	{
		int a = G->world.ofs ();
		if (qc::bot_blow_coming (self, self->enemy) != 0.0f)
		{
			a = self->enemy.ofs ();
		}
		else
		{
			RadiusList inRange (self->origin, qk::BOT_PARRY_NEAR);
			int p = inRange.next ();
			while (frame.turn () && QF (p) && QCPP_ENOT (a))
			{
				float t2 = (float)((int)E (p)->flags & (int)qk::FL_CLIENT);
				if ((t2 && (t2 != 0.0f) && (G->deathmatch || G->teamplay)) ||
				    (float)((int)E (p)->flags & (int)qk::FL_MONSTER))
				{
					a = qc::bot_blow_coming (self, Ent (p)) != 0.0f ? p : G->world.ofs ();
				}
				p = inRange.next ();
			}
		}
		if (a)
		{
			float sk = qbi::max_ (0.0f, qbi::min_ (3.0f, self->b_skill));
			float chance = qbi::cvar_hget (G->cvarh_vr_bot_parry_chance);
			if (chance < 0.0f)
			{
				chance = sk == 0.0f ? 25.0f : (sk == 1.0f ? 50.0f : (sk == 2.0f ? 75.0f : 90.0f));
			}
			// (this blow rolled once)
			QSETF (self, fld::vr_botparry_next, 431293, G->time + qk::BOT_PARRY_SWING);
			if ((qbi::random () * 100.0f) < chance)
			{
				float delay = sk == 0.0f ? 0.300000012f
				                         : (sk == 1.0f ? 0.200000003f : (sk == 2.0f ? 0.119999997f : 0.0599999987f));
				self.set (&qfields::vr_botparry_at, G->time + delay);
				QSETF (self, fld::vr_botparry_until, 431320, (G->time + delay) + qk::BOT_PARRY_HOLD);
				bi::dprint (
				    bi::sprintf (qstr::botparry_s_sees_s_s_blow,
				                 self->netname.bits (),
				                 QCPP_SEQ (E (a)->classname, qstr::player) ? E (a)->netname.id () : E (a)->classname.id (),
				                 delay,
				                 sk,
				                 chance));
			}
		}
	}
	float want = (G->time >= self->vr_botparry_at) && (G->time < self->vr_botparry_until);
	float ease = qbi::cvar_hget (want != 0.0f ? G->cvarh_vr_flat_parry_in_time : G->cvarh_vr_flat_parry_out_time);
	float was = self->vr_botparry;
	self.set (&qfields::vr_botparry,
	          ease > 0.0f
	              ? qbi::min_ (1.0f,
	                           qbi::max_ (0.0f, self->vr_botparry + ((want != 0.0f ? G->frametime : 0.0f - G->frametime) / ease)))
	              : (want != 0.0f ? 1.0f : 0.0f));
	if (was < 0.5f && self->vr_botparry >= 0.5f)
	{
		self.set (&qfields::vr_botparries, self->vr_botparries + 1.0f);
	}
}

// frikbot/bot_fight.qc:561
glm::vec3 bot_reach_point (Ent e, float vh)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_point);
	float ok;
	glm::vec3 ternary;
	if (!QI ((float)((int)E (e)->flags & (int)qk::FL_CLIENT)))
	{
		return (E (e)->absmin + E (e)->absmax) * 0.5f;
	}
	// (VR_Melee_Line's helpers read self)
	{
		const SelfScope selfScope (e);
		ok = qc::VR_Parry_WeaponLine (e, vh);
	}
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
	self.set (&qfields::vr_botreach, G->world);
	self.set (&qfields::vr_botreach_s, 0.0f);
	self.set (&qfields::vr_botreach_t, G->time);
	self.set (&qfields::vr_botreach_next, G->time + xAgain);
}

// frikbot/bot_fight.qc:582
void bot_reach_start (Ent self, Ent e, float vh, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_start);
	self.set (&qfields::vr_botreach, e);
	self.set (&qfields::vr_botreach_h, vh);
	self.set (&qfields::vr_botreach_s, 1.0f);
	self.set (&qfields::vr_botreach_t, G->time);
	self.set (&qfields::vr_botreach_at, xFrom);
}

// frikbot/bot_fight.qc:591
void bot_punch_start (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_punch_start);
	self.set (&qfields::vr_botpunch, G->time);
	self.set (&qfields::vr_botpunch_of, e);
}

// frikbot/bot_fight.qc:599
float bot_reach_valid (Ent e, float vh)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_valid);
	if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		return (E (e)->health > 0.0f && !(((E (e)->weapon * (vh != 0.0f)) + (E (e)->weapon2 * (vh == 0.0f))) == 0.0f)) &&
		       qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp) && qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
	}
	// (removed: ED_Free clears its model, not its handtouch: mpreview D6)
	return (E (e)->handtouch.num () != I (616)) && E (e)->modelindex;
}

// frikbot/bot_fight.qc:611
void bot_reach_frame (glm::vec3 xChest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_reach_frame);
	const Ent self = game::self ();
	// (a fist: closed, as a flat player's guard)
	self.set (&qfields::vr_botoffgrip, 1.0f);
	int e = self->vr_botreach.ofs ();
	if (!e)
	{
		return;
	}
	float st = G->time - self->vr_botreach_t;
	float s = self->vr_botreach_s;
	// if(!VRIsHandWeaponless(self, cVR_OffHand))
	if (!(((self->weapon * 0.0f) + self->weapon2) == 0.0f))
	{
		// (taken: a thing's touch, a player's weapon pulled out of his hand)
		qc::bot_reach_end (self, 0.0f);
		return;
	}
	if ((self->health <= 0.0f) || !qc::bot_reach_valid (Ent (e), self->vr_botreach_h))
	{
		qc::bot_reach_end (self, qk::BOT_REACH_AGAIN);
		return;
	}
	glm::vec3 p = qc::bot_reach_point (Ent (e), self->vr_botreach_h);
	// if(p == '0 0 0' || vlen(p - xChest) > BOT_REACH_FAR * 1.25)
	if (qveq (p, glm::vec3 (0.0f, 0.0f, 0.0f)) || (qbi::vlen (p - xChest) > 60.0f))
	{
		// (out of its reach now)
		qc::bot_reach_end (self, qk::BOT_REACH_AGAIN);
		return;
	}
	float m2u = qc::VRMetersToUnits ();
	if (s == 1.0f)
	{
		self.set (&qfields::vr_botoffgrip, 0.0f);
		glm::vec3 d = p - self->vr_botreach_at;
		// float step = BOT_REACH_SPEED * m2u * frametime;
		float step = m2u * G->frametime;
		self.set (&qfields::vr_botreach_at, qbi::vlen (d) <= step ? p : self->vr_botreach_at + (qbi::normalize (d) * step));
		if (qveq (self->vr_botreach_at, p) && (st >= qk::BOT_REACH_OPEN))
		{
			self.set (&qfields::vr_botreach_s, 2.0f);
			self.set (&qfields::vr_botreach_t, G->time);
			// (closes on it: the grip's press)
			self.set (&qfields::vr_botoffgrip, 1.0f);
			return;
		}
		if (st > qk::BOT_REACH_GIVEUP)
		{
			qc::bot_reach_end (self, qk::BOT_REACH_AGAIN);
		}
		return;
	}
	if (s == 2.0f)
	{
		// (closed on it, going with it)
		self.set (&qfields::vr_botreach_at, p);
		if (self->vr_pdg_of.ofs () == e && (float)((int)E (e)->flags & (int)qk::FL_CLIENT))
		{
			// (taken hold of: now the pull)
			self.set (&qfields::vr_botreach_s, 3.0f);
			self.set (&qfields::vr_botreach_t, G->time);
			return;
		}
		if (st > qk::BOT_GRIP_WAIT)
		{
			qc::bot_reach_end (self, qk::BOT_REACH_AGAIN);
		}
		return;
	}
	glm::vec3 chest = E (e)->origin + (E (e)->view_ofs * 0.600000024f);
	self.set (&qfields::vr_botreach_at,
	          self->vr_botreach_at +
	              (qbi::normalize (self->vr_botreach_at - chest) * ((qk::BOT_PULL_SPEED * m2u) * G->frametime)));
	if ((self->vr_pdg_of.ofs () != e) || (st > qk::BOT_GRIP_WAIT))
	{
		// (taken, then the hand holds it: above; slipped off or let go)
		qc::bot_reach_end (self, qk::BOT_REACH_AGAIN);
	}
}

// frikbot/bot_fight.qc:683
float bot_punch_pose (Ent self, glm::vec3 xChest, glm::vec3 xRest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_punch_pose);
	float st = G->time - self->vr_botpunch;
	int e = self->vr_botpunch_of.ofs ();
	if ((self->vr_botpunch <= 0.0f) || (st < 0.0f) || QCPP_ENOT (e))
	{
		return 0.0f;
	}
	glm::vec3 back = xRest - (G->v_forward * 4.0f);
	glm::vec3 mid = ((E (e)->absmin + E (e)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 6.0f);
	glm::vec3 aim = mid + (qbi::normalize (mid - back) * qk::BOT_PUNCH_DEPTH);
	if (qbi::vlen (aim - xChest) > qk::BOT_PUNCH_REACH)
	{
		aim = xChest + (qbi::normalize (aim - xChest) * qk::BOT_PUNCH_REACH);
	}
	float t0 = qbi::vlen (aim - back);
	float thrust = qbi::max_ (0.0199999996f, t0 / (qk::BOT_PUNCH_SPEED * qc::VRMetersToUnits ()));
	G->vr_botfistdir = qbi::normalize (aim - back);
	// if(st < BOT_PUNCH_BACK)
	if (st < 0.0799999982f)
	{
		// vr_botfist = xRest + (back - xRest) * (st / BOT_PUNCH_BACK);
		G->vr_botfist = xRest + ((back - xRest) * (st / 0.0799999982f));
		return 1.0f;
	}
	// else if(st < BOT_PUNCH_BACK + thrust)
	if (st < (0.0799999982f + thrust))
	{
		// vr_botfist = back + (aim - back) * ((st - BOT_PUNCH_BACK) / thrust);
		G->vr_botfist = back + ((aim - back) * ((st - 0.0799999982f) / thrust));
		return 1.0f;
	}
	// else if(st < BOT_PUNCH_BACK + thrust + BOT_PUNCH_HOLD)
	if (st < ((0.0799999982f + thrust) + 0.0599999987f))
	{
		G->vr_botfist = aim;
		return 1.0f;
	}
	// else if(st < BOT_PUNCH_BACK + thrust + BOT_PUNCH_HOLD + BOT_PUNCH_REST)
	if (st < (((0.0799999982f + thrust) + 0.0599999987f) + qk::BOT_PUNCH_REST))
	{
		// vr_botfist = aim + (xRest - aim) * ((st - BOT_PUNCH_BACK - thrust - BOT_PUNCH_HOLD) / BOT_PUNCH_REST);
		G->vr_botfist = aim + ((xRest - aim) * ((((st - 0.0799999982f) - thrust) - 0.0599999987f) / qk::BOT_PUNCH_REST));
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_fight.qc:723
void bot_setvrfields ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_setvrfields);
	const Ent self = game::self ();
	int t1 = I (77539); // (read before written on a path: the VM's slot)
	if (self->ishuman != 0.0f)
	{
		return;
	}
	glm::vec3 wasR = G->v_right;
	glm::vec3 wasU = G->v_up;
	float fresh = self->vr_botvr_t != G->time;
	if (fresh != 0.0f)
	{
		// (its guard: up when a blow comes, by its skill)
		qc::bot_parry_frame (self);
	}
	// (its view as a client's move sends his: the flat guard's cone, VR_Parry_FlatGuard)
	self.set (&qfields::v_viewangle, self->v_angle);
	glm::vec3 aimAt = glm::vec3 (0.0f, 0.0f, 0.0f);
	float t0 = self->enemy.bits ();
	if (QI (t0))
	{
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	if (t0 && QF (t1) && (self->enemy != G->self))
	{
		// (off by its skill's error: bot_aim_point)
		aimAt = qc::bot_aim_point (self, self->enemy);
	}
	self.set (&qfields::vr_botswing_ph,
	          bi::botflatpose (G->self, aimAt, self->vr_botswing, self->vr_botparry, self->vr_botwindup));
	float synth = 0.0f;
	if (self->vr_botswing_ph == 1.0f)
	{
		synth = qk::VR_HANDSYNTH_MAIN;
	}
	else if (self->vr_botswing_ph == 2.0f)
	{
		synth = qk::VR_HANDACTION_MAIN;
	}
	// if(self.vr_botparry >= 0.5 && VR_AG_Class(VRGetEntWeapon(self, cVR_MainHand)) == VR_AG_CLASS_MELEE)
	if ((self->vr_botparry >= 0.5f) && (qc::VR_AG_Class (self->weapon + (self->weapon2 * 0.0f)) == VR_AG_CLASS_MELEE))
	{
		// (the flat guard's: any blow from the front parried, VR_Parry_FlatGuard)
		synth = (float)((int)synth | (int)qk::VR_HANDGUARD_MAIN);
	}
	self.set (&qfields::handsynth, synth);
	self.set (&qfields::muzzlepos, bi::weapondrawnpose (G->self, qk::cVR_MainHand, 53.0f));
	if (qveq (self->muzzlepos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (self->handrot);
		self.set (&qfields::muzzlepos, self->handpos + (G->v_forward * 24.0f));
	}
	self.set (&qfields::offmuzzlepos, bi::weapondrawnpose (G->self, qk::cVR_OffHand, 53.0f));
	if (qveq (self->offmuzzlepos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (self->offhandrot);
		self.set (&qfields::offmuzzlepos, self->offhandpos + (G->v_forward * 24.0f));
	}
	bi::makevectors (self->v_angle);
	glm::vec3 chest = (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	if (fresh != 0.0f)
	{
		self.set (&qfields::vr_botvr_t, G->time);
		qc::bot_reach_frame (chest);
		if ((self->vr_botpunch > 0.0f) && !qc::bot_punch_pose (self, chest, self->offhandpos))
		{
			self.set (&qfields::vr_botpunch, 0.0f);
			self.set (&qfields::vr_botpunch_end, G->time);
		}
	}
	if (self->vr_botreach)
	{
		glm::vec3 rd = self->vr_botreach_at - chest;
		self.set (&qfields::offhandpos, self->vr_botreach_at);
		self.set (&qfields::offhandrot, bi::vectoangles (rd));
		self.set (&qfields::offmuzzlepos, self->offhandpos + (qbi::normalize (rd) * 24.0f));
	}
	else
	{
		if (qc::bot_punch_pose (self, chest, self->offhandpos) != 0.0f)
		{
			self.set (&qfields::offhandpos, G->vr_botfist);
			self.set (&qfields::offhandrot, bi::vectoangles (G->vr_botfistdir));
			self.set (&qfields::offmuzzlepos, self->offhandpos + (G->vr_botfistdir * 24.0f));
		}
	}
	if (fresh != 0.0f)
	{
		float m2u = qc::VRMetersToUnits ();
		glm::vec3 rm = self->handpos - self->origin;
		glm::vec3 ro = self->offhandpos - self->origin;
		glm::vec3 vm_ = glm::vec3 (0.0f, 0.0f, 0.0f);
		glm::vec3 vo = glm::vec3 (0.0f, 0.0f, 0.0f);
		if (G->frametime > 0.0f)
		{
			vm_ = (rm - self->vr_bothand_rel) * (1.0f / (G->frametime * m2u));
			vo = (ro - self->vr_botoffhand_rel) * (1.0f / (G->frametime * m2u));
		}
		self.set (&qfields::handvel, qbi::vlen (vm_) < 20.0f ? vm_ : glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::offhandvel, qbi::vlen (vo) < 20.0f ? vo : glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::vr_bothand_rel, rm);
		self.set (&qfields::vr_botoffhand_rel, ro);
		self.set (&qfields::vr_posetime, -1.0f);
		qc::VRSetOffHandPrevGrabbingBit (G->self,
		                                 float (!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))));
		qc::VRSetOffHandGrabbingBit (G->self, self->vr_botoffgrip);
	}
	G->v_right = wasR;
	G->v_up = wasU;
	qc::VRSetTeleporting (G->self, 0.0f);
	qc::VRSetMainHandGrabbingBit (G->self, 1.0f);
	qc::VRSetMainHandPrevGrabbingBit (G->self, 1.0f);
	// sysweap (B Dual 7): the two-hand bit while the main hand holds a two-handed weapon and the off hand is free for it
	// (no weapon, not punching or reaching): its spread, heavy melee and parry as a player's (was: always cleared).
	qc::VRSet2HAiming (G->self, bot_two_handed (self));
	qc::VRSetOffHandReloadFlickingBit (G->self, 1.0f);
	qc::VRSetOffHandPrevReloadFlickingBit (G->self, 1.0f);
	qc::VRSetMainHandReloadFlickingBit (G->self, 1.0f);
	qc::VRSetMainHandPrevReloadFlickingBit (G->self, 1.0f);
}

// frikbot/bot_fight.qc:842
void bot_shoot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_shoot);
	const Ent self = game::self ();
	float g_ = qc::angcomp (self->v_angle.x, self->b_angle.x);
	if (qbi::fabs (g_) > 30.0f)
	{
		// argh, too far away
		return;
	}
	g_ = qc::angcomp (self->v_angle.y, self->b_angle.y);
	if (qbi::fabs (g_) > 30.0f)
	{
		// not again!
		return;
	}
	if (!QI (qc::bot_fire_ready (self)))
	{
		// QVR: its reaction to a new enemy, its pause between bursts (its skill's)
		return;
	}
	qc::bot_setvrfields ();
	self.set (&qfields::button0, 1.0f);
	// float ow = VRGetEntWeapon(self, cVR_OffHand);
	float ow = (self->weapon * 0.0f) + self->weapon2;
	// self.button3 = ((ow != WID_FIST) && (VR_AG_Class(ow) != VR_AG_CLASS_MELEE));
	int t3 = QI ((ow != 0.0f) && (qc::VR_AG_Class (ow) != 1.0f));
	self.set (&qfields::button3, QF (t3));
}

// frikbot/bot_fight.qc:867
float bot_dual_pick (Ent self, float mw, float mf)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_dual_pick);
	float ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509;
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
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
		float w = ternary;
		if (((w != mw && qc::VR_WeaponUtil_EntHasWeapon (self, w)) && qc::VR_AG_Pairs (mw, mf, w, 0.0f)) &&
		    qc::PlayerHasAmmoForWeapon (self, w, 0.0f))
		{
			return w;
		}
		i = i + 1.0f;
	}
	return WID_FIST;
}

// frikbot/bot_fight.qc:885
void bot_offhand_ai ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_offhand_ai);
	float t22 = F (86474); // (read before written on a path: the VM's slot)
	int t1 = E (G->self)->vr_botreach.ofs ();
	if ((E (G->self)->health <= 0.0f) || QF (t1) || (E (G->self)->vr_botpunch > 0.0f))
	{
		return;
	}
	// float ow = VRGetEntWeapon(self, cVR_OffHand);
	float ow = (E (G->self)->weapon * 0.0f) + E (G->self)->weapon2;
	// float mw = VRGetEntWeapon(self, cVR_MainHand);
	float mw = E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f);
	// float mf = VRGetEntWeaponFlags(self, cVR_MainHand);
	float mf = E (G->self)->weaponflags + (E (G->self)->weaponflags2 * 0.0f);
	float dual = qbi::cvar_hget (G->cvarh_vr_bot_dual_wield) != 0.0f;
	if (ow != WID_FIST)
	{
		// float of = VRGetEntWeaponFlags(self, cVR_OffHand);
		float of = (E (G->self)->weaponflags * 0.0f) + E (G->self)->weaponflags2;
		if (dual && (qc::VR_AG_Class (ow) != VR_AG_CLASS_MELEE))
		{
			if (!QI (qc::VR_WeaponUtil_EntHasWeapon (G->self, ow)))
			{
				qc::VR_WeaponUtil_EntAddWeapon (G->self, ow);
			}
			if ((ow != mw) && qc::VR_AG_Pairs (mw, mf, ow, of) && qc::PlayerHasAmmoForWeapon (G->self, ow, of))
			{
				return;
			}
			// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (G->self, 0.0f, 0.0f, 0.0f, 0.0f);
			qc::W_SetCurrentAmmoFor (game::self (), 0.0f);
			return;
		}
		int os = G->self.ofs ();
		if ((qc::VR_AG_Class (ow) != VR_AG_CLASS_MELEE) && !qc::W_CheckNoAmmo (game::self (), qk::cVR_OffHand))
		{
			// (spent: its hand free again)
			qc::DropWeaponInHand (game::self (),
			                      G->self,
			                      qk::cVR_OffHand,
			                      ow,
			                      (E (G->self)->weaponflags * 0.0f) + E (G->self)->weaponflags2);
		}
		G->self = Ent (os);
		return;
	}
	if (!QI (qc::VR_Hand_Free (G->self, qk::cVR_OffHand, qk::VR_HANDFREE_LOCKED)))
	{
		return;
	}
	int t13 = QI (dual && (E (G->self)->health > 0.0f) && qc::VR_AG_DualGun (mw, mf));
	if (t13)
	{
		float pick = qc::bot_dual_pick (game::self (), mw, mf);
		// if(pick != WID_FIST)
		t13 = QI (pick != 0.0f);
		if (t13)
		{
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, pick, 0.0f, 0.0f);
			// Publish the new model and reset only this hand's animation, as for a player switching weapons.
			qc::W_SetCurrentAmmoFor (game::self (), 0.0f);
			t13 = QI (qc::WeaponIdToWeaponName (pick).bits ());
			int t93 = qc::WeaponIdToWeaponName (mw).id ();
			bi::dprint (bi::sprintf (qstr::botdual_s_holds_its_s_beside, E (G->self)->netname.bits (), t13, QF (t93)));
			return;
		}
	}
	bi::makevectors (E (G->self)->v_angle);
	glm::vec3 chest = (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	int en = E (G->self)->enemy.ofs ();
	if (en)
	{
		t13 = QI (E (en)->health > 0.0f);
	}
	if ((QF (en) && QF (t13)) && E (en)->takedamage &&
	    (qbi::vlen (E (en)->origin - E (G->self)->origin) < qk::BOT_PUNCH_RANGE))
	{
		if ((float)((int)E (en)->flags & (int)qk::FL_CLIENT) && (G->time >= E (G->self)->vr_botreach_next) &&
		    qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp) && qbi::cvar_hget (G->cvarh_vr_player_disarm_grab))
		{
			float vh = ((E (en)->weapon + (E (en)->weapon2 * 0.0f)) == 0.0f) != 0.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
			glm::vec3 p = qc::bot_reach_point (Ent (en), vh);
			if (!(((E (en)->weapon * (vh != 0.0f)) + (E (en)->weapon2 * (vh == 0.0f))) == 0.0f) &&
			    qvne (p, glm::vec3 (0.0f, 0.0f, 0.0f)) && (qbi::vlen (p - chest) <= qk::BOT_REACH_FAR))
			{
				qc::bot_reach_start (game::self (), Ent (en), vh, E (G->self)->offhandpos);
				return;
			}
		}
		if (G->time >= (E (G->self)->vr_botpunch_end + qk::BOT_PUNCH_WAIT))
		{
			qc::bot_punch_start (game::self (), Ent (en));
		}
		return;
	}
	if (G->time < E (G->self)->vr_botreach_next)
	{
		return;
	}
	int best = G->world.ofs ();
	float bestd = qk::BOT_REACH_FAR;
	RadiusList inRange (chest, qk::BOT_REACH_FAR);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t20 = E (e)->handtouch == game::Fn (fnum::wpnthrow_handtouch);
		if (QI (t20))
		{
			t22 = E (e)->vr_wpn_from != G->self;
		}
		t20 = t20 && t22;
		if (QI (t20))
		{
			t22 = qc::VR_AG_Class (E (e)->weapon) != VR_AG_CLASS_MELEE;
		}
		float gun = t20 && t22;
		t20 = gun || (E (e)->handtouch == game::Fn (fnum::BackpackTouch));
		if (QI (t20))
		{
			t22 = !qc::VR_Run_RefusesEnt (Ent (e));
		}
		if (t20 && t22)
		{
			float d = qbi::vlen (((E (e)->absmin + E (e)->absmax) * 0.5f) - chest);
			if (d < bestd)
			{
				best = e;
				bestd = d;
			}
		}
		e = inRange.next ();
	}
	if (best)
	{
		qc::bot_reach_start (game::self (), Ent (best), 0.0f, E (G->self)->offhandpos);
	}
}

// frikbot/bot_fight.qc:999
void bot_fight_style ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_fight_style);
	const Ent self = game::self ();
	float mysz, foesz;
	glm::vec3 v1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 v2 = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (E (self->enemy)->health <= 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		return;
	}
	if (!QI (E (self->enemy)->takedamage))
	{
		self.set (&qfields::enemy, G->world);
		return;
	}
	if (!QI (qc::fisible (self, self->enemy)))
	{
		self.set (&qfields::enemy, G->world);
		return;
	}
	glm::vec3 org = qc::realorigin (self->enemy);
	bi::makevectors (self->v_angle);
	float foedist = qbi::vlen (org - self->origin);
	glm::vec3 v = qc::weapon_range (self->weapon);
	if ((foedist > v.y) && (foedist < v.z))
	{
		glm::vec3 v0 = self->origin + self->view_ofs;
		glm::vec3 v1_86419 = self->origin + self->view_ofs;
		bi::traceline (v0, v1_86419 + (G->v_forward * v.z), 0.0f, G->self);
		if (qbi::vlen (G->trace_endpos - (self->origin + self->view_ofs)) >= v.y)
		{
			if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::player))
			{
				if (((E (G->trace_ent)->team == self->team) && G->teamplay) || G->coop)
				{
					return;
				}
			}
			qc::bot_shoot ();
		}
	}
	else
	{
		qc::bot_weapon_switch (self, foedist);
		// if(!(self.b_aiflags & (AI_PRECISION | AI_BLIND | AI_OBSTRUCTED)))
	}
	if (!QI ((float)((int)self->b_aiflags & (int)161.0f)))
	{
		foesz = qc::bot_size_player (self->enemy);
		mysz = qc::bot_size_player (G->self) + 5.0f;
		if (foesz > mysz)
		{
			if (G->teamplay != 0.0f)
			{
				if (qbi::random () < 0.0199999996f)
				{
					qc::bot_start_topic (self, 5.0f);
					self.set (&qfields::b_chattime, 1.0f);
				}
			}
			return;
		}
		if (mysz < 140.0f)
		{
			return;
		}
		if (self->avoid)
		{
			if (!qvnot (E (self->avoid)->velocity))
			{
				v = E (self->avoid)->velocity;
			}
			else
			{
				v = qbi::normalize (E (self->avoid)->origin - self->origin);
			}
			v1.x = v.y * -1.0f;
			v1.y = v.x;
			v2.x = v.y;
			v2.y = v.x * -1.0f;
			foedist = qbi::vlen (E (self->avoid)->origin - (self->origin + v1));
			if (foedist < qbi::vlen (E (self->avoid)->origin - (self->origin + v2)))
			{
				qc::frik_walkmove (self, v2);
				return;
			}
			qc::frik_walkmove (self, v1);
			return;
		}
		if (QI ((float)((int)E (self->enemy)->flags & (int)qk::FL_MONSTER)))
		{
			return;
		}
		if ((foedist + 32.0f) < v.x)
		{
			qc::frik_walkmove (self, self->origin - org);
			return;
		}
		if ((foedist - 32.0f) > v.x)
		{
			qc::frik_walkmove (self, org - self->origin);
			return;
		}
		if (self->wallhug != 0.0f)
		{
			qc::frik_walkmove (self, G->v_right);
			return;
		}
		qc::frik_walkmove (self, G->v_right * -1.0f);
		return;
	}
	foesz = qc::bot_size_player (self->enemy);
	mysz = qc::bot_size_player (G->self) + 5.0f;
	if (foesz > mysz)
	{
		return;
	}
	if (mysz < 140.0f)
	{
		return;
	}
	self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
