// bot_fight.cpp -- the game code of QuakeC's frikbot/bot_fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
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
constexpr int avoid = 3022;
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int weaponflags = 124;
constexpr int weapon = 50;
constexpr int vr_botaim_err = 174;
constexpr int vr_botaim_next = 177;
constexpr int vr_botreact_of = 178;
constexpr int vr_botreact_at = 179;
constexpr int vr_botburst_until = 181;
constexpr int vr_botreact_seen = 180;
constexpr int vr_botparry = 168;
constexpr int vr_botparry_until = 170;
constexpr int vr_botparry_next = 171;
constexpr int vr_botparry_at = 169;
constexpr int vr_botparries = 172;
constexpr int vr_botreach = 185;
constexpr int vr_botreach_s = 187;
constexpr int vr_botreach_t = 188;
constexpr int vr_botreach_next = 192;
constexpr int vr_botreach_h = 186;
constexpr int vr_botreach_at = 189;
constexpr int vr_botpunch = 182;
constexpr int vr_botpunch_of = 183;
constexpr int vr_botoffgrip = 200;
constexpr int v_viewangle = 107;
constexpr int vr_botswing_ph = 167;
constexpr int handsynth = 212;
constexpr int muzzlepos = 271;
constexpr int offmuzzlepos = 274;
constexpr int vr_botvr_t = 193;
constexpr int vr_botpunch_end = 184;
constexpr int offhandpos = 242;
constexpr int offhandrot = 245;
constexpr int handvel = 225;
constexpr int offhandvel = 248;
constexpr int vr_bothand_rel = 194;
constexpr int vr_botoffhand_rel = 197;
constexpr int vr_posetime = 213;
constexpr int button0 = 65;
constexpr int button3 = 217;
constexpr int b_chattime = 2978;
constexpr int keys = 2963;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int findradius = 20;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int botflatpose = 316;
constexpr int weapondrawnpose = 95;
constexpr int traceline = 15;
} // namespace qb
} // namespace

namespace qc
{

// frikbot/bot_fight.qc:48
float ent_is_holding (int e, float wid)
{
	QCPP_ENTERF(9518, 3);
	float t1 = F(86398); // (read before written on a path: the VM's slot)
	float t0;
	// return e.weapon == wid || e.weapon2 == wid;
	t0 = E(e)->weapon == wid;
	if (!QI(t0))
	{
		t1 = E(e)->weapon2 == wid;
	}
	return QRET(t0 || t1);
}

// frikbot/bot_fight.qc:53
float bot_size_player (int e)
{
	QCPP_ENTERF(9519, 8);
	float sz, t0;
	// sz = e.health + e.armorvalue * e.armortype;
	sz = E(e)->health + (E(e)->armorvalue * E(e)->armortype);
	// if(ent_is_holding(e, WID_ROCKET_LAUNCHER))
	t0 = qc::ent_is_holding(e, 10.0f) != 0.0f;
	if (QI(t0))
	{
		// sz = sz + 60;
		sz = sz + 60.0f;
		// else if(ent_is_holding(e, WID_LIGHTNING))
	}
	else
	{
		t0 = qc::ent_is_holding(e, 11.0f) != 0.0f;
		if (QI(t0))
		{
			// sz = sz + 60;
			sz = sz + 60.0f;
			// else if(ent_is_holding(e, WID_GRENADE_LAUNCHER))
		}
		else
		{
			t0 = qc::ent_is_holding(e, 8.0f) != 0.0f;
			if (QI(t0))
			{
				// sz = sz + 50;
				sz = sz + 50.0f;
				// else if(ent_is_holding(e, WID_SUPER_NAILGUN))
			}
			else
			{
				t0 = qc::ent_is_holding(e, 7.0f) != 0.0f;
				if (QI(t0))
				{
					// sz = sz + 50;
					sz = sz + 50.0f;
					// else if(ent_is_holding(e, WID_NAILGUN))
				}
				else
				{
					t0 = qc::ent_is_holding(e, 6.0f) != 0.0f;
					if (QI(t0))
					{
						// sz = sz + 40;
						sz = sz + 40.0f;
						// else if(ent_is_holding(e, WID_SUPER_SHOTGUN))
					}
					else
					{
						t0 = qc::ent_is_holding(e, 5.0f) != 0.0f;
						if (QI(t0))
						{
							// sz = sz + 40;
							sz = sz + 40.0f;
							// else if(ent_is_holding(e, WID_SHOTGUN))
						}
						else
						{
							t0 = qc::ent_is_holding(e, 4.0f) != 0.0f;
							if (QI(t0))
							{
								// sz = sz + 10;
								sz = sz + 10.0f;
								// else if(ent_is_holding(e, WID_AXE))
							}
							else
							{
								t0 = qc::ent_is_holding(e, 2.0f) != 0.0f;
								if (QI(t0))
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
	t0 = qc::VR_ItemUtil_EntHasItem(e, G->MOVETYPE_BOUNCE_) != 0.0f;
	if (QI(t0))
	{
		// sz = sz + 200;
		sz = sz + 200.0f;
	}
	// if(VR_ItemUtil_EntHasItem(e, IID_INVULNERABILITY))
	t0 = qc::VR_ItemUtil_EntHasItem(e, G->FL_CLIENT_) != 0.0f;
	if (QI(t0))
	{
		// sz = sz + 300;
		sz = sz + 300.0f;
	}
	// if(VR_ItemUtil_EntHasItem(e, IID_INVISIBILITY))
	t0 = qc::VR_ItemUtil_EntHasItem(e, G->AID_PLASMA_) != 0.0f;
	if (QI(t0))
	{
		// sz = sz + 250;
		sz = sz + 250.0f;
	}
	// return sz;
	return QRET(sz);
}

// frikbot/bot_fight.qc:88
void bot_dodge_stuff ()
{
	QCPP_ENTERF(9520, 2);
	float avdist, foesz, flen, tsz, t0, t1;
	int foe;
	glm::vec3 v, v0;
	// if(waypoint_mode > WM_LOADED)
	if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.avoid = world;
	QSETI(G->self, fld::avoid, 430436, G->world);
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// v = self.origin - realorigin(self.enemy);
		v0 = E(G->self)->origin;
		v = v0 - qc::realorigin(QI(QF(E(G->self)->enemy)));
		// foesz = bot_size_player(self.enemy);
		foesz = qc::bot_size_player(QI(QF(E(G->self)->enemy)));
		// foesz = foesz + vlen(v) * 0.5;
		t0 = qbi::vlen(v) * 0.5f;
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
	foe = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53559, "grenade"));
	// while(foe)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!foe) break;
		// flen = vlen(foe.origin - self.origin);
		flen = qbi::vlen(E(foe)->origin - E(G->self)->origin);
		// if(flen < avdist)
		if (flen < avdist)
		{
			// avdist = flen;
			avdist = flen;
			// self.avoid = foe;
			QSETI(G->self, fld::avoid, 430468, foe);
		}
		// foe = find(foe, classname, "grenade");
		foe = QBUILTINI(qb::find, foe, fld::classname, QSTR(53559, "grenade"));
	}
	// }
	// if(!self.avoid)
	if (!E(G->self)->avoid)
	{
		// foe = find(world, classname, "missile");
		foe = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55215, "missile"));
		// while(foe)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!foe) break;
			// if(foe.owner != self)
			if (E(foe)->owner != G->self)
			{
				// flen = vlen(foe.origin - self.origin);
				flen = qbi::vlen(E(foe)->origin - E(G->self)->origin);
				// if(flen < avdist)
				if (flen < avdist)
				{
					// avdist = flen;
					avdist = flen;
					// self.avoid = foe;
					QSETI(G->self, fld::avoid, 430495, foe);
				}
				// foe = find(foe, classname, "missile");
			}
			foe = QBUILTINI(qb::find, foe, fld::classname, QSTR(55215, "missile"));
		}
		// }
		// if(!self.avoid)
		if (!E(G->self)->avoid)
		{
			// foe = find(world, classname, "spike");
			foe = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55218, "spike"));
			// while(foe)
			for (;;)
			{
				QCPP_LOOP(1);
				if (!foe) break;
				// if(foe.owner != self)
				if (E(foe)->owner != G->self)
				{
					// flen = vlen(foe.origin - self.origin);
					flen = qbi::vlen(E(foe)->origin - E(G->self)->origin);
					// if(flen < avdist)
					if (flen < avdist)
					{
						// avdist = flen;
						avdist = flen;
						// self.avoid = foe;
						QSETI(G->self, fld::avoid, 430522, foe);
					}
					// foe = find(foe, classname, "spike");
				}
				foe = QBUILTINI(qb::find, foe, fld::classname, QSTR(55218, "spike"));
			}
			// }
		}
		// if(coop)
	}
	if (G->coop != 0.0f)
	{
		// if(!self.enemy)
		if (E(G->self)->enemy) goto s430627;
		// foe = findradius(self.origin, 9999);
		foe = QBUILTINI(qb::findradius, E(G->self)->origin, 9999.0f);
		// while(foe)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!foe) goto s430627;
			// if(foe.flags & FL_MONSTER)
			if ((float)((int)E(foe)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// if(foe.health > 0)
				if (E(foe)->health > 0.0f)
				{
					// tsz = bot_size_player(foe) + vlen(foe.origin - self.origin) * 0.5;
					F(OFS_RETURN) = qc::bot_size_player(foe);
					t0 = F(OFS_RETURN);
					t1 = qbi::vlen(E(foe)->origin - E(G->self)->origin) * 0.5f;
					tsz = t0 + t1;
					// if(tsz < foesz)
					if (tsz < foesz)
					{
						// if(fisible(foe))
						t0 = qc::fisible(foe) != 0.0f;
						if (QI(t0))
						{
							// self.enemy = foe;
							QSETI(G->self, fld::enemy, 430561, foe);
							// foesz = tsz;
							foesz = tsz;
						}
						// foe = foe.chain;
					}
				}
			}
			foe = E(foe)->chain;
		}
		// }
	}
	// foe = player_head;
	foe = G->player_head;
	// while(foe)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!foe) break;
		// if(foe != self)
		if (foe != G->self)
		{
			// if(foe.modelindex != 0)
			if (E(foe)->modelindex != 0.0f)
			{
				// if(foe.health > 0)
				if (E(foe)->health > 0.0f)
				{
					// if(!(teamplay && self.team == foe.team))
					t0 = G->teamplay != 0.0f;
					if (QI(t0))
					{
						t0 = E(G->self)->team == E(foe)->team;
					}
					if (!(G->teamplay && t0))
					{
						// tsz = bot_size_player(foe) + vlen(foe.origin - self.origin) * 0.5;
						F(OFS_RETURN) = qc::bot_size_player(foe);
						t0 = F(OFS_RETURN);
						t1 = qbi::vlen(E(foe)->origin - E(G->self)->origin) * 0.5f;
						tsz = t0 + t1;
						// if(tsz < foesz)
						if (tsz < foesz)
						{
							// if((fov(foe) && vlen(foe.origin - self.origin) <= bot_notice(self)) ||
							t0 = qc::fov(foe);
							t1 = t0 != 0.0f;
							if (QI(t1))
							{
								t1 = qbi::vlen(E(foe)->origin - E(G->self)->origin);
								t1 = t1 <= qc::bot_notice(G->self);
							}
							t0 = t0 && t1;
							if (!QI(t0))
							{
								// foe.b_sound > time || self.b_skill == 3)
								t1 = E(foe)->b_sound > G->time;
							}
							t0 = t0 || t1;
							if (!QI(t0))
							{
								t1 = E(G->self)->b_skill == 3.0f;
							}
							if (t0 || t1)
							{
								// if(fisible(foe))
								t0 = qc::fisible(foe) != 0.0f;
								if (QI(t0))
								{
									// self.enemy = foe;
									QSETI(G->self, fld::enemy, 430622, foe);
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
		foe = E(foe)->_next;
	}
	// }
	// };
s430627:
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:232
glm::vec3 weapon_range (float wid)
{
	QCPP_ENTERF(9521, 2);
	float c;
	bool t0;
	// if(wid == WID_AXE)              { return '48 0 64'; }
	if (wid == 2.0f)
	{
		return QRET(glm::vec3(48.0f, 0.0f, 64.0f));
	}
	// if(wid == WID_MJOLNIR)          { return '48 0 64'; }
	if (wid == 3.0f)
	{
		return QRET(glm::vec3(48.0f, 0.0f, 64.0f));
	}
	// if(wid == WID_SWORD || wid == WID_CROWBAR || wid == WID_SUPERAXE) { return '48 0 64'; } // QVR: its melee weapon
	t0 = (wid == 13.0f) || (wid == 17.0f);
	if (t0 || (wid == 18.0f))
	{
		return QRET(glm::vec3(48.0f, 0.0f, 64.0f));
	}
	// if(wid == WID_SHOTGUN)        { return '128 8 3000'; }
	if (wid == 4.0f)
	{
		return QRET(glm::vec3(128.0f, 8.0f, 3000.0f));
	}
	// if(wid == WID_SUPER_SHOTGUN)    { return '128 0 3000'; }
	if (wid == 5.0f)
	{
		return QRET(glm::vec3(128.0f, 0.0f, 3000.0f));
	}
	// if(wid == WID_NAILGUN)          { return '180 0 3000'; }
	if (wid == 6.0f)
	{
		return QRET(glm::vec3(180.0f, 0.0f, 3000.0f));
	}
	// if(wid == WID_SUPER_NAILGUN)    { return '180 0 3000'; }
	if (wid == 7.0f)
	{
		return QRET(glm::vec3(180.0f, 0.0f, 3000.0f));
	}
	// if(wid == WID_GRENADE_LAUNCHER) { return '180 48 3000'; }
	if (wid == 8.0f)
	{
		return QRET(glm::vec3(180.0f, 48.0f, 3000.0f));
	}
	// if(wid == WID_PROXIMITY_GUN)    { return '180 48 3000'; }
	if (wid == 9.0f)
	{
		return QRET(glm::vec3(180.0f, 48.0f, 3000.0f));
	}
	// if(wid == WID_ROCKET_LAUNCHER)  { return '180 48 3000'; }
	if (wid == 10.0f)
	{
		return QRET(glm::vec3(180.0f, 48.0f, 3000.0f));
	}
	// if(wid == WID_LIGHTNING)        { return '350 0 512'; }
	if (wid == 11.0f)
	{
		return QRET(glm::vec3(350.0f, 0.0f, 512.0f));
	}
	// if(wid == WID_LASER_CANNON)     { return '350 0 512'; }
	if (wid == 12.0f)
	{
		return QRET(glm::vec3(350.0f, 0.0f, 512.0f));
	}
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class(wid);
	// if(c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS) { return '48 0 64'; }
	if ((c == 1.0f) || (c == 0.0f))
	{
		return QRET(glm::vec3(48.0f, 0.0f, 64.0f));
	}
	// if(c == VR_AG_CLASS_EXPLOSIVE)                         { return '180 48 3000'; }
	if (c == 3.0f)
	{
		return QRET(glm::vec3(180.0f, 48.0f, 3000.0f));
	}
	// if(c == VR_AG_CLASS_AUTO)                              { return '180 0 3000'; }
	if (c == 4.0f)
	{
		return QRET(glm::vec3(180.0f, 0.0f, 3000.0f));
	}
	// return '128 8 3000';
	return QRET(glm::vec3(128.0f, 8.0f, 3000.0f));
}

// frikbot/bot_fight.qc:267
float bot_has_usable (float wid)
{
	QCPP_ENTERF(9522, 3);
	float t0;
	bool t1;
	// return VR_WeaponUtil_EntHasWeapon(self, wid) && !VR_Run_RefusesFire(wid);
	t0 = qc::VR_WeaponUtil_EntHasWeapon(G->self, wid);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Run_RefusesFire(wid);
	}
	return QRET(t0 && t1);
}

// frikbot/bot_fight.qc:274
float bot_melee_weapon ()
{
	QCPP_ENTERF(9523, 7);
	float m;
	bool t0;
	// float m = self.holsterweapon2;
	m = E(G->self)->holsterweapon2;
	// if(m == WID_SWORD || m == WID_CROWBAR || m == WID_SUPERAXE) { return m; }
	t0 = (m == 13.0f) || (m == 17.0f);
	if (t0 || (m == 18.0f))
	{
		return QRET(m);
	}
	// return WID_AXE;
	return QRET(2.0f);
}

// frikbot/bot_fight.qc:286
float bot_pick_nth (float i)
{
	QCPP_ENTERF(9524, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509;
	// return i == 0 ? WID_ROCKET_LAUNCHER : i == 1 ? WID_LIGHTNING : i == 2 ? WID_LASER_CANNON : i == 3 ? WID_SUPER_NAILGUN :
	if (i == 0.0f)
	{
		ternary = 10.0f;
		// i == 8 ? WID_REVOLVER : i == 9 ? WID_SHOTGUN : WID_NAILPISTOL;
		return QRET(ternary);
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
	return QRET(ternary);
}

// frikbot/bot_fight.qc:297
void bot_clips_to_ammo ()
{
	QCPP_ENTERF(9525, 1);
	float hand, xHand, ternary, n, wid, aid, t8;
	// for(float hand = 0; hand < 2; hand++)
	hand = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(hand < 2.0f)) break;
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
		n = qc::VRGetEntWeaponClip(G->self, xHand);
		// float wid = VRGetEntWeapon(self, xHand);
		wid = (E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand));
		// if(n > 0 && WeaponIdToSupportsReload(wid))
		if (n > 0.0f && qc::WeaponIdToSupportsReload(wid))
		{
			// float aid = WeaponIdToAmmoId(wid, VRGetEntWeaponFlags(self, xHand));
			aid = qc::WeaponIdToAmmoId(wid, (E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand)));
			// if(aid != AID_NONE)
			if (aid != G->cVR_OffHand)
			{
				// VR_AmmoUtil_SetAmmoCountByAmmoId(self, aid, VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid) + n);
				t8 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self, aid) + n;
				qc::VR_AmmoUtil_SetAmmoCountByAmmoId(G->self, aid, t8);
			}
			// VRSetEntWeaponClip(self, xHand, 0);
			qc::VRSetEntWeaponClip(G->self, xHand, 0.0f);
		}
		// }
		hand = hand + 1.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:318
float bot_can_fire (float wid)
{
	QCPP_ENTERF(9526, 2);
	float aid, need, ternary, t0;
	// if(!bot_has_usable(wid) || (wid == WID_LIGHTNING && self.waterlevel > 1))
	if (!qc::bot_has_usable(wid) || (wid == 11.0f && E(G->self)->waterlevel > 1.0f))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float aid = WeaponIdToAmmoId(wid, 0);
	aid = qc::WeaponIdToAmmoId(wid, 0.0f);
	// if(aid == AID_NONE)
	if (aid == G->cVR_OffHand)
	{
		// return TRUE;
		return QRET(G->TRUE_);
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
	t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->self, aid) >= need;
	return QRET(t0);
}

// frikbot/bot_fight.qc:333
float bot_pick_weapon (float brange)
{
	QCPP_ENTERF(9527, 1);
	float t3 = F(86430); // (read before written on a path: the VM's slot)
	float i, wid;
	glm::vec3 v;
	bool t2;
	// for(float i = 0; i < BOT_PICKS; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < G->IID_WETSUIT_)) break;
		// float wid = bot_pick_nth(i);
		wid = qc::bot_pick_nth(i);
		// if(bot_can_fire(wid))
		t2 = qc::bot_can_fire(wid) != 0.0f;
		if (t2)
		{
			// vector v = weapon_range(wid);
			v = qc::weapon_range(wid);
			// if(brange == -1 || (brange >= v_y && brange <= v_z))
			t2 = brange == -1.0f;
			if (!t2)
			{
				t3 = (brange >= v.y) && (brange <= v.z);
			}
			if (t2 || t3)
			{
				// return wid;
				return QRET(wid);
			}
			// }
		}
		i = i + 1.0f;
	}
	// return bot_melee_weapon();
	return QRET(qc::bot_melee_weapon());
}

// frikbot/bot_fight.qc:350
void bot_weapon_switch (float brange)
{
	QCPP_ENTERF(9528, 2);
	float t1 = F(86430); // (read before written on a path: the VM's slot)
	float wid, t0;
	// float wid = bot_pick_weapon(brange);
	wid = qc::bot_pick_weapon(brange);
	// if(wid != self.weapon && wid == self.holsterweapon2)
	t0 = wid != E(G->self)->weapon;
	if (QI(t0))
	{
		t1 = wid == E(G->self)->holsterweapon2;
	}
	if (t0 && t1)
	{
		// self.weaponflags = self.holsterweaponflags2; // (the dagger's kind: VR_ADMelee_Flags)
		QSETF(G->self, fld::weaponflags, 430876, E(G->self)->holsterweaponflags2);
		// else if(wid != self.weapon && self.weapon == self.holsterweapon2 && self.weapon == WID_SWORD)
	}
	else
	{
		t0 = wid != E(G->self)->weapon;
		if (QI(t0))
		{
			t1 = E(G->self)->weapon == E(G->self)->holsterweapon2;
		}
		if ((t0 && t1) && E(G->self)->weapon == 13.0f)
		{
			// self.weaponflags = 0; // (the dagger's kind not carried onto a gun)
			QSETF(G->self, fld::weaponflags, 430891, 0.0f);
		}
		// self.weapon = wid;
	}
	QSETF(G->self, fld::weapon, 430893, wid);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:376
float bot_by_skill (float sk, float a, float b, float c, float d)
{
	QCPP_ENTERF(9529, 2);
	float ternary, ternary_77505, ternary_77506;
	// sk = max(0, min(3, rint(sk)));
	F(OFS_RETURN) = qbi::rint(sk);
	sk = qbi::max_(0.0f, qbi::min_(3.0f, F(OFS_RETURN)));
	// return sk == 0 ? a : sk == 1 ? b : sk == 2 ? c : d;
	if (sk == 0.0f)
	{
		ternary = a;
		return QRET(ternary);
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
	return QRET(ternary);
}

// frikbot/bot_fight.qc:380
float bot_aim_err (int b)
{
	QCPP_ENTERF(9530, 6);
	// float(entity b) bot_aim_err = { return bot_by_skill(b.b_skill, 6, 4, 2.5, 1.2); };       // degrees
	return QRET(qc::bot_by_skill(E(b)->b_skill, 6.0f, 4.0f, 2.5f, 1.20000005f));
}

// frikbot/bot_fight.qc:381
float bot_aim_lag (int b)
{
	QCPP_ENTERF(9531, 6);
	// float(entity b) bot_aim_lag = { return bot_by_skill(b.b_skill, 0.12, 0.08, 0.05, 0.02); }; // s
	return QRET(qc::bot_by_skill(E(b)->b_skill, 0.119999997f, 0.0799999982f, 0.0500000007f, 0.0199999996f));
}

// frikbot/bot_fight.qc:382
float bot_react (int b)
{
	QCPP_ENTERF(9532, 6);
	// float(entity b) bot_react   = { return bot_by_skill(b.b_skill, 0.8, 0.55, 0.35, 0.2); };  // s
	return QRET(qc::bot_by_skill(E(b)->b_skill, 0.800000012f, 0.550000012f, 0.349999994f, 0.200000003f));
}

// frikbot/bot_fight.qc:383
float bot_burst (int b)
{
	QCPP_ENTERF(9533, 6);
	// float(entity b) bot_burst   = { return bot_by_skill(b.b_skill, 0.9, 1.2, 1.8, 3); };      // s
	return QRET(qc::bot_by_skill(E(b)->b_skill, 0.899999976f, 1.20000005f, 1.79999995f, 3.0f));
}

// frikbot/bot_fight.qc:384
float bot_pause (int b)
{
	QCPP_ENTERF(9534, 6);
	// float(entity b) bot_pause   = { return bot_by_skill(b.b_skill, 0.7, 0.5, 0.3, 0.15); };   // s
	return QRET(qc::bot_by_skill(E(b)->b_skill, 0.699999988f, 0.5f, 0.300000012f, 0.150000006f));
}

// frikbot/bot_fight.qc:385
float bot_turn (int b)
{
	QCPP_ENTERF(9535, 6);
	// float(entity b) bot_turn    = { return bot_by_skill(b.b_skill, 0.6, 0.8, 1, 1); };         // of the keys' turn speed
	return QRET(qc::bot_by_skill(E(b)->b_skill, 0.600000024f, 0.800000012f, 1.0f, 1.0f));
}

// frikbot/bot_fight.qc:386
float bot_notice (int b)
{
	QCPP_ENTERF(9536, 6);
	// float(entity b) bot_notice  = { return bot_by_skill(b.b_skill, 800, 1200, 1800, 100000); }; // units
	return QRET(qc::bot_by_skill(E(b)->b_skill, 800.0f, 1200.0f, 1800.0f, 100000.0f));
}

// frikbot/bot_fight.qc:391
glm::vec3 bot_aim_point (int e)
{
	QCPP_ENTERF(9537, 6);
	float scale, ang, r, a, dist, t0;
	glm::vec3 mid, at, eye, v0;
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E(e)->absmin + E(e)->absmax) * 0.5f;
	// float scale = max(0, cvar_hget(cvarh_vr_bot_aim_error));
	scale = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_bot_aim_error));
	// if(scale <= 0)
	if (scale <= 0.0f)
	{
		// return mid;
		return QRET(mid);
	}
	// if(time >= self.vr_botaim_next)
	if (G->time >= E(G->self)->vr_botaim_next)
	{
		// float ang = bot_aim_err(self) * scale * (3.14159265 / 180);
		t0 = qc::bot_aim_err(G->self) * scale;
		ang = t0 * 0.0174532924f;
		// float r = (sin(ang) / cos(ang)) * sqrt(random());
		t0 = qbi::sin(ang);
		t0 = t0 / qbi::cos(ang);
		r = t0 * qbi::sqrt(qbi::random());
		// float a = random() * 2 * 3.14159265;
		t0 = qbi::random() * 2.0f;
		a = t0 * 3.14159274f;
		// self.vr_botaim_err = '1 0 0' * (r * cos(a)) + '0 1 0' * (r * sin(a));
		t0 = r * qbi::cos(a);
		v0 = glm::vec3(1.0f, 0.0f, 0.0f) * t0;
		t0 = r * qbi::sin(a);
		v0 = v0 + (glm::vec3(0.0f, 1.0f, 0.0f) * t0);
		QSETV3(G->self, fld::vr_botaim_err, 431013, v0);
		// self.vr_botaim_next = time + BOT_AIM_REDRAW * (0.75 + random() * 0.5);
		t0 = qbi::random() * 0.5f;
		QSETF(G->self, fld::vr_botaim_next, 431020, G->time + (G->VR_MELEE_POMMEL_RUN_ * (0.75f + t0)));
	}
	// vector at = mid - e.velocity * (bot_aim_lag(self) * scale);
	v0 = E(e)->velocity;
	t0 = qc::bot_aim_lag(G->self) * scale;
	at = mid - (v0 * t0);
	// vector eye = self.origin + self.view_ofs;
	eye = E(G->self)->origin + E(G->self)->view_ofs;
	// float dist = vlen(at - eye);
	dist = qbi::vlen(at - eye);
	// makevectors(vectoangles(at - eye));
	QBUILTIN(qb::makevectors, QBUILTINV(qb::vectoangles, at - eye));
	// return at + (v_right * self.vr_botaim_err_x + v_up * self.vr_botaim_err_y) * dist;
	v0 = G->v_right * E(G->self)->vr_botaim_err.x;
	return QRET(at + ((v0 + (G->v_up * E(G->self)->vr_botaim_err.y)) * dist));
}

// frikbot/bot_fight.qc:417
float bot_fire_ready ()
{
	QCPP_ENTERF(9538, 4);
	float t2;
	int t0, t1;
	// if(self.enemy != self.vr_botreact_of || time - self.vr_botreact_seen > 1)
	t1 = E(G->self)->vr_botreact_of;
	t0 = QI(E(G->self)->enemy != t1);
	if (!t0)
	{
		t1 = QI((G->time - E(G->self)->vr_botreact_seen) > 1.0f);
	}
	if (QF(t0) || QF(t1))
	{
		// self.vr_botreact_of = self.enemy;
		QSETI(G->self, fld::vr_botreact_of, 431056, E(G->self)->enemy);
		// self.vr_botreact_at = time + bot_react(self) * max(0, cvar_hget(cvarh_vr_bot_reaction));
		F(OFS_RETURN) = qc::bot_react(G->self);
		t0 = QI(F(OFS_RETURN));
		t0 = QI(QF(t0) * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_bot_reaction)));
		t1 = QCPP_ADDRESS(G->self, fld::vr_botreact_at, 431068);
		QCPP_STOREP(t1, QI(G->time + QF(t0)));
		// self.vr_botburst_until = 0;
		QSETF(G->self, fld::vr_botburst_until, 431070, 0.0f);
	}
	// self.vr_botreact_seen = time;
	QSETF(G->self, fld::vr_botreact_seen, 431072, G->time);
	// if(time < self.vr_botreact_at)
	if (G->time < E(G->self)->vr_botreact_at)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(time >= self.vr_botburst_until)
	if (G->time >= E(G->self)->vr_botburst_until)
	{
		// if(self.vr_botburst_until > 0 &&
		t0 = QI(E(G->self)->vr_botburst_until > 0.0f);
		if (t0)
		{
			// time < self.vr_botburst_until + bot_pause(self) * max(0, cvar_hget(cvarh_vr_bot_reaction)))
			t1 = QI(E(G->self)->vr_botburst_until);
			F(OFS_RETURN) = qc::bot_pause(G->self);
			t2 = F(OFS_RETURN);
			t2 = t2 * qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_bot_reaction));
			t1 = QI(G->time < (QF(t1) + t2));
		}
		if (QF(t0) && QF(t1))
		{
			// return FALSE; // (its pause)
			return QRET(0.0f);
		}
		// self.vr_botburst_until = time + bot_burst(self);
		F(OFS_RETURN) = qc::bot_burst(G->self);
		QSETF(G->self, fld::vr_botburst_until, 431102, G->time + F(OFS_RETURN));
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// frikbot/bot_fight.qc:444
float bot_windup (int b)
{
	QCPP_ENTERF(9539, 2);
	float t0;
	// return max(0, cvar_hget(cvarh_vr_bot_swing_windup)) * bot_by_skill(b.b_skill, 1, 0.75, 0.5, 0.25);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_bot_swing_windup);
	t0 = qbi::max_(0.0f, F(OFS_RETURN));
	t0 = t0 * qc::bot_by_skill(E(b)->b_skill, 1.0f, 0.75f, 0.5f, 0.25f);
	return QRET(t0);
}

// frikbot/bot_fight.qc:460
float bot_blow_coming (int a)
{
	QCPP_ENTERF(9540, 4);
	float t6 = F(86435); // (read before written on a path: the VM's slot)
	float t0, t1, t2;
	// if(!a || a == self || a.health <= 0 || vlen(a.origin - self.origin) > BOT_PARRY_NEAR)
	t1 = a == G->self;
	t0 = QCPP_ENOT(a) || t1;
	if (!QI(t0))
	{
		t1 = E(a)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qbi::vlen(E(a)->origin - E(G->self)->origin) > G->BOT_PARRY_NEAR_;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(a.flags & FL_CLIENT)
	if ((float)((int)E(a)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if(!a.ishuman)
		if (!QI(E(a)->ishuman))
		{
			// return a.vr_botswing > 0 && time - a.vr_botswing < BOT_PARRY_SWING + a.vr_botwindup;
			t0 = E(a)->vr_botswing > 0.0f;
			if (QI(t0))
			{
				t1 = (G->time - E(a)->vr_botswing) < (G->vr_reload_out_hand_most + E(a)->vr_botwindup);
			}
			return QRET(t0 && t1);
		}
		// if(VR_AG_Class(VRGetEntWeapon(a, cVR_MainHand)) == VR_AG_CLASS_MELEE && VRHandsTracked(a) && !VR_FlatPlay(a) &&
		t0 = E(a)->weapon;
		t2 = qc::VR_AG_Class(t0 + (E(a)->weapon2 * 0.0f)) == 1.0f;
		if (QI(t2))
		{
			t6 = !(!(float)((int)E(a)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		}
		t2 = t2 && t6;
		if (QI(t2))
		{
			t6 = !qc::VR_FlatPlay(a);
		}
		t2 = t2 && t6;
		if (QI(t2))
		{
			// vlen(a.handvel) > BOT_PARRY_HANDV)
			t6 = qbi::vlen(E(a)->handvel) > G->VR_ATT_DAGGER_;
		}
		if (t2 && t6)
		{
			// return TRUE; // (a headset's swing)
			return QRET(G->TRUE_);
		}
		// return VR_HandMotionAction(a, cVR_MainHand) || VR_HandMotionAction(a, cVR_OffHand); // (a flat player's button)
		t2 = qc::VR_HandMotionAction(a, G->TRUE_);
		if (!(t2 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_HandMotionAction(a, G->cVR_OffHand);
		}
		return QRET(t2 || F(OFS_RETURN));
	}
	// return (a.flags & FL_MONSTER) && a.enemy == self && VR_Parry_MeleeMonster(a) && a.attack_state == AS_MELEE;
	t2 = (float)((int)E(a)->flags & (int)G->FL_MONSTER_);
	t6 = t2 != 0.0f;
	if (QI(t6))
	{
		t6 = E(a)->enemy == G->self;
	}
	t2 = (t2 && t6) && qc::VR_Parry_MeleeMonster(a);
	if (QI(t2))
	{
		t6 = E(a)->attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	return QRET(t2 && t6);
}

// frikbot/bot_fight.qc:483
void bot_parry_frame ()
{
	QCPP_ENTERF(9541, 6);
	float melee, sk, chance, ternary_77505, ternary_77506, ternary_77507, delay, ternary_77509, ternary_77510, ternary_77511, want, ease, ternary_77515, was, ternary_77517, ternary_77518, ternary_77519, t0, t2, t3;
	int a, p, ternary, ternary_77512;
	// float melee = VR_AG_Class(VRGetEntWeapon(self, cVR_MainHand)) == VR_AG_CLASS_MELEE;
	t0 = E(G->self)->weapon;
	melee = qc::VR_AG_Class(t0 + (E(G->self)->weapon2 * 0.0f)) == 1.0f;
	// if(self.health <= 0 || !melee)
	t3 = !melee;
	if ((E(G->self)->health <= 0.0f) || t3)
	{
		// self.vr_botparry = 0;
		QSETF(G->self, fld::vr_botparry, 431215, 0.0f);
		// self.vr_botparry_until = 0;
		QSETF(G->self, fld::vr_botparry_until, 431217, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time >= self.vr_botparry_next && self.vr_botparry_until < time)
	t2 = G->time >= E(G->self)->vr_botparry_next;
	if (QI(t2))
	{
		t3 = E(G->self)->vr_botparry_until < G->time;
	}
	if (t2 && t3)
	{
		// entity a = world;
		a = G->world;
		// if(bot_blow_coming(self.enemy))
		t2 = qc::bot_blow_coming(QI(QF(E(G->self)->enemy))) != 0.0f;
		if (QI(t2))
		{
			// a = self.enemy;
			a = E(G->self)->enemy;
			// else
			// for(entity p = findradius(self.origin, BOT_PARRY_NEAR); p && !a; p = p.chain)
		}
		else
		{
			p = QBUILTINI(qb::findradius, E(G->self)->origin, G->BOT_PARRY_NEAR_);
			for (;;)
			{
				QCPP_LOOP(3);
				if (!(QF(p) && QCPP_ENOT(a))) break;
				// if(((p.flags & FL_CLIENT) && (deathmatch || teamplay)) || (p.flags & FL_MONSTER))
				t2 = (float)((int)E(p)->flags & (int)G->FL_CLIENT_);
				t3 = t2 != 0.0f;
				if (QI(t3))
				{
					t3 = G->deathmatch || G->teamplay;
				}
				t2 = t2 && t3;
				if (!QI(t2))
				{
					t3 = (float)((int)E(p)->flags & (int)G->FL_MONSTER_);
				}
				if (t2 || t3)
				{
					// a = bot_blow_coming(p) ? p : world;
					t2 = qc::bot_blow_coming(p) != 0.0f;
					if (QI(t2))
					{
						ternary = p;
					}
					else
					{
						ternary = G->world;
					}
					a = ternary;
				}
				// }
				p = E(p)->chain;
			}
			// if(a)
		}
		if (a)
		{
			// float sk = max(0, min(3, self.b_skill));
			sk = qbi::max_(0.0f, qbi::min_(3.0f, E(G->self)->b_skill));
			// float chance = cvar_hget(cvarh_vr_bot_parry_chance);
			chance = qbi::cvar_hget(G->cvarh_vr_bot_parry_chance);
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
			t3 = QF(QCPP_ADDRESS(G->self, fld::vr_botparry_next, 431293));
			QCPP_STOREP(QI(t3), QI(G->time + G->vr_reload_out_hand_most));
			// if(random() * 100 < chance)
			t2 = qbi::random() * 100.0f;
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
				QSETF(G->self, fld::vr_botparry_at, 431316, G->time + delay);
				// self.vr_botparry_until = time + delay + BOT_PARRY_HOLD;
				t3 = QF(QCPP_ADDRESS(G->self, fld::vr_botparry_until, 431320));
				QCPP_STOREP(QI(t3), QI((G->time + delay) + G->VR_MELEE_POMMEL_SWORD_));
				// self.netname, a.classname == "player" ? a.netname : a.classname, delay, sk, chance));
				if (QCPP_SEQ(E(a)->classname, QSTR(53483, "player")))
				{
					ternary_77512 = E(a)->netname;
				}
				else
				{
					ternary_77512 = E(a)->classname;
				}
				QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(64028, "botparry: %s sees %s's blow coming: its guard up in %.2f s (..."), QF(E(G->self)->netname), ternary_77512, delay, sk, chance));
			}
			// float want = time >= self.vr_botparry_at && time < self.vr_botparry_until;
		}
	}
	t2 = G->time >= E(G->self)->vr_botparry_at;
	if (QI(t2))
	{
		t3 = G->time < E(G->self)->vr_botparry_until;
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
	ease = qbi::cvar_hget(ternary_77515);
	// float was = self.vr_botparry;
	was = E(G->self)->vr_botparry;
	// self.vr_botparry = ease > 0 ? min(1, max(0, self.vr_botparry + (want ? frametime : -frametime) / ease)) : (want ? 1 : 0);
	if (ease > 0.0f)
	{
		t2 = E(G->self)->vr_botparry;
		if (want != 0.0f)
		{
			ternary_77517 = G->frametime;
		}
		else
		{
			ternary_77517 = 0.0f - G->frametime;
		}
		t3 = ternary_77517 / ease;
		t2 = qbi::min_(1.0f, qbi::max_(0.0f, t2 + t3));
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
	QSETF(G->self, fld::vr_botparry, 431377, ternary_77518);
	// if(was < 0.5 && self.vr_botparry >= 0.5)
	if (was < 0.5f && E(G->self)->vr_botparry >= 0.5f)
	{
		// self.vr_botparries = self.vr_botparries + 1;
		QSETF(G->self, fld::vr_botparries, 431387, E(G->self)->vr_botparries + 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:561
glm::vec3 bot_reach_point (int e, float vh)
{
	QCPP_ENTERF(9542, 3);
	float ok;
	int was;
	glm::vec3 ternary;
	// if(!(e.flags & FL_CLIENT))
	if (!QI((float)((int)E(e)->flags & (int)G->FL_CLIENT_)))
	{
		// return (e.absmin + e.absmax) * 0.5;
		return QRET((E(e)->absmin + E(e)->absmax) * 0.5f);
	}
	// entity was = self;
	was = G->self;
	// self = e; // (VR_Melee_Line's helpers read self)
	G->self = e;
	// float ok = VR_Parry_WeaponLine(e, vh);
	ok = qc::VR_Parry_WeaponLine(e, vh);
	// self = was;
	G->self = was;
	// return ok ? (vr_parry_butt + vr_parry_end) * 0.5 : '0 0 0';
	if (ok != 0.0f)
	{
		ternary = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
		return QRET(ternary);
	}
	ternary = glm::vec3(0.0f, 0.0f, 0.0f);
	return QRET(ternary);
}

// frikbot/bot_fight.qc:574
void bot_reach_end (float xAgain)
{
	QCPP_ENTERF(9543, 10);
	// self.vr_botreach = world;
	QSETI(G->self, fld::vr_botreach, 431412, G->world);
	// self.vr_botreach_s = 0;
	QSETF(G->self, fld::vr_botreach_s, 431414, 0.0f);
	// self.vr_botreach_t = time;
	QSETF(G->self, fld::vr_botreach_t, 431416, G->time);
	// self.vr_botreach_next = time + xAgain;
	QSETF(G->self, fld::vr_botreach_next, 431419, G->time + xAgain);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:582
void bot_reach_start (int e, float vh, glm::vec3 xFrom)
{
	QCPP_ENTERF(9544, 11);
	// self.vr_botreach = e;
	QSETI(G->self, fld::vr_botreach, 431422, e);
	// self.vr_botreach_h = vh;
	QSETF(G->self, fld::vr_botreach_h, 431424, vh);
	// self.vr_botreach_s = 1;
	QSETF(G->self, fld::vr_botreach_s, 431426, 1.0f);
	// self.vr_botreach_t = time;
	QSETF(G->self, fld::vr_botreach_t, 431428, G->time);
	// self.vr_botreach_at = xFrom;
	QSETV3(G->self, fld::vr_botreach_at, 431430, xFrom);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:591
void bot_punch_start (int e)
{
	QCPP_ENTERF(9545, 5);
	// self.vr_botpunch = time;
	QSETF(G->self, fld::vr_botpunch, 431433, G->time);
	// self.vr_botpunch_of = e;
	QSETI(G->self, fld::vr_botpunch_of, 431435, e);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:599
float bot_reach_valid (int e, float vh)
{
	QCPP_ENTERF(9546, 4);
	float t0;
	// if(e.flags & FL_CLIENT)
	if ((float)((int)E(e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return e.health > 0 && !VRIsHandWeaponless(e, vh) && cvar_hget(cvarh_vr_player_disarm_pvp) &&
		t0 = (E(e)->health > 0.0f && !(((E(e)->weapon * (vh != G->cVR_OffHand)) + (E(e)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f)) && qbi::cvar_hget(G->cvarh_vr_player_disarm_pvp);
		if (QI(t0))
		{
			// cvar_hget(cvarh_vr_player_disarm_grab);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_grab);
		}
		return QRET(t0 && F(OFS_RETURN));
	}
	// return e.handtouch != __NULL__ && e.modelindex; // (removed: ED_Free clears its model, not its handtouch: mpreview D6)
	return QRET((E(e)->handtouch != I(616)) && E(e)->modelindex);
}

// frikbot/bot_fight.qc:611
void bot_reach_frame (glm::vec3 xChest)
{
	QCPP_ENTERF(9547, 4);
	float t5 = F(86446); // (read before written on a path: the VM's slot)
	float st, s, m2u, step, t2, t4;
	int e;
	glm::vec3 p, d, ternary, chest, v0, v1;
	// self.vr_botoffgrip = TRUE; // (a fist: closed, as a flat player's guard)
	QSETF(G->self, fld::vr_botoffgrip, 431469, G->TRUE_);
	// entity e = self.vr_botreach;
	e = E(G->self)->vr_botreach;
	// if(!e)
	if (!e)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float st = time - self.vr_botreach_t;
	st = G->time - E(G->self)->vr_botreach_t;
	// float s = self.vr_botreach_s;
	s = E(G->self)->vr_botreach_s;
	// if(!VRIsHandWeaponless(self, cVR_OffHand))
	t2 = E(G->self)->weapon2;
	if (!(((E(G->self)->weapon * 0.0f) + t2) == 0.0f))
	{
		// bot_reach_end(0); // (taken: a thing's touch, a player's weapon pulled out of his hand)
		qc::bot_reach_end(0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.health <= 0 || !bot_reach_valid(e, self.vr_botreach_h))
	t4 = E(G->self)->health <= 0.0f;
	if (!QI(t4))
	{
		t5 = !qc::bot_reach_valid(e, E(G->self)->vr_botreach_h);
	}
	if (t4 || t5)
	{
		// bot_reach_end(BOT_REACH_AGAIN);
		qc::bot_reach_end(G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector p = bot_reach_point(e, self.vr_botreach_h);
	p = qc::bot_reach_point(e, E(G->self)->vr_botreach_h);
	// if(p == '0 0 0' || vlen(p - xChest) > BOT_REACH_FAR * 1.25)
	t4 = qveq(p, glm::vec3(0.0f, 0.0f, 0.0f));
	if (!QI(t4))
	{
		t5 = qbi::vlen(p - xChest) > 60.0f;
	}
	if (t4 || t5)
	{
		// bot_reach_end(BOT_REACH_AGAIN); // (out of its reach now)
		qc::bot_reach_end(G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// if(s == 1)
	if (s == 1.0f)
	{
		// self.vr_botoffgrip = FALSE;
		QSETF(G->self, fld::vr_botoffgrip, 431517, 0.0f);
		// vector d = p - self.vr_botreach_at;
		d = p - E(G->self)->vr_botreach_at;
		// float step = BOT_REACH_SPEED * m2u * frametime;
		step = m2u * G->frametime;
		// self.vr_botreach_at = vlen(d) <= step ? p : self.vr_botreach_at + normalize(d) * step;
		t4 = qbi::vlen(d) <= step;
		if (QI(t4))
		{
			ternary = p;
		}
		else
		{
			v0 = E(G->self)->vr_botreach_at;
			v1 = qbi::normalize(d) * step;
			ternary = v0 + v1;
		}
		QSETV3(G->self, fld::vr_botreach_at, 431533, ternary);
		// if(self.vr_botreach_at == p && st >= BOT_REACH_OPEN)
		if (qveq(E(G->self)->vr_botreach_at, p) && (st >= G->VR_PARRY_ROCK_))
		{
			// self.vr_botreach_s = 2;
			QSETF(G->self, fld::vr_botreach_s, 431540, 2.0f);
			// self.vr_botreach_t = time;
			QSETF(G->self, fld::vr_botreach_t, 431542, G->time);
			// self.vr_botoffgrip = TRUE; // (closes on it: the grip's press)
			QSETF(G->self, fld::vr_botoffgrip, 431544, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(st > BOT_REACH_GIVEUP)
		if (st > G->VR_MELEE_GUN_LAND_)
		{
			// bot_reach_end(BOT_REACH_AGAIN);
			qc::bot_reach_end(G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(s == 2)
	if (s == 2.0f)
	{
		// self.vr_botreach_at = p; // (closed on it, going with it)
		QSETV3(G->self, fld::vr_botreach_at, 431554, p);
		// if(self.vr_pdg_of == e && (e.flags & FL_CLIENT))
		if (E(G->self)->vr_pdg_of == e && (float)((int)E(e)->flags & (int)G->FL_CLIENT_))
		{
			// self.vr_botreach_s = 3; // (taken hold of: now the pull)
			QSETF(G->self, fld::vr_botreach_s, 431563, 3.0f);
			// self.vr_botreach_t = time;
			QSETF(G->self, fld::vr_botreach_t, 431565, G->time);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(st > BOT_GRIP_WAIT)
		if (st > G->VR_BLADE_FROM_CLUB_)
		{
			// bot_reach_end(BOT_REACH_AGAIN);
			qc::bot_reach_end(G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// vector chest = e.origin + e.view_ofs * 0.6;
	chest = E(e)->origin + (E(e)->view_ofs * 0.600000024f);
	// self.vr_botreach_at = self.vr_botreach_at + normalize(self.vr_botreach_at - chest) * (BOT_PULL_SPEED * m2u * frametime);
	v0 = E(G->self)->vr_botreach_at;
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->vr_botreach_at - chest));
	v0 = v0 + (QV(OFS_RETURN) * ((G->VR_MELEE_WRIST_POMMEL_ * m2u) * G->frametime));
	QSETV3(G->self, fld::vr_botreach_at, 431585, v0);
	// if(self.vr_pdg_of != e || st > BOT_GRIP_WAIT)
	if ((E(G->self)->vr_pdg_of != e) || (st > G->VR_BLADE_FROM_CLUB_))
	{
		// bot_reach_end(BOT_REACH_AGAIN); // (taken, then the hand holds it: above; slipped off or let go)
		qc::bot_reach_end(G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:683
float bot_punch_pose (glm::vec3 xChest, glm::vec3 xRest)
{
	QCPP_ENTERF(9548, 10);
	float st, thrust, t0;
	int e;
	glm::vec3 back, mid, aim;
	// float st = time - self.vr_botpunch;
	st = G->time - E(G->self)->vr_botpunch;
	// entity e = self.vr_botpunch_of;
	e = E(G->self)->vr_botpunch_of;
	// if(self.vr_botpunch <= 0 || st < 0 || !e)
	t0 = (E(G->self)->vr_botpunch <= 0.0f) || (st < 0.0f);
	if (t0 || QCPP_ENOT(e))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// vector back = xRest - v_forward * 4;
	back = xRest - (G->v_forward * 4.0f);
	// vector mid = (e.absmin + e.absmax) * 0.5 + '0 0 6';
	mid = ((E(e)->absmin + E(e)->absmax) * 0.5f) + glm::vec3(0.0f, 0.0f, 6.0f);
	// vector aim = mid + normalize(mid - back) * BOT_PUNCH_DEPTH;
	QSETV(OFS_RETURN, qbi::normalize(mid - back));
	aim = mid + (QV(OFS_RETURN) * G->MOVETYPE_BOUNCE_);
	// if(vlen(aim - xChest) > BOT_PUNCH_REACH)
	F(OFS_RETURN) = qbi::vlen(aim - xChest);
	if (F(OFS_RETURN) > G->IID_LAVA_NAILS_)
	{
		// aim = xChest + normalize(aim - xChest) * BOT_PUNCH_REACH;
		QSETV(OFS_RETURN, qbi::normalize(aim - xChest));
		aim = xChest + (QV(OFS_RETURN) * G->IID_LAVA_NAILS_);
	}
	// float thrust = max(0.02, vlen(aim - back) / (BOT_PUNCH_SPEED * VRMetersToUnits()));
	t0 = qbi::vlen(aim - back);
	F(OFS_RETURN) = qc::VRMetersToUnits();
	thrust = qbi::max_(0.0199999996f, t0 / (G->QVR_HS_RIGHT_HIP_HOLSTER_ * F(OFS_RETURN)));
	// vr_botfistdir = normalize(aim - back);
	G->vr_botfistdir = qbi::normalize(aim - back);
	// if(st < BOT_PUNCH_BACK)
	if (st < G->VR_BASH_GAP_)
	{
		// vr_botfist = xRest + (back - xRest) * (st / BOT_PUNCH_BACK);
		G->vr_botfist = xRest + ((back - xRest) * (st / G->VR_BASH_GAP_));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(st < BOT_PUNCH_BACK + thrust)
	if (st < (G->VR_BASH_GAP_ + thrust))
	{
		// vr_botfist = back + (aim - back) * ((st - BOT_PUNCH_BACK) / thrust);
		G->vr_botfist = back + ((aim - back) * ((st - G->VR_BASH_GAP_) / thrust));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(st < BOT_PUNCH_BACK + thrust + BOT_PUNCH_HOLD)
	if (st < ((G->VR_BASH_GAP_ + thrust) + G->VR_BASH_TRAVEL_))
	{
		// vr_botfist = aim;
		G->vr_botfist = aim;
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(st < BOT_PUNCH_BACK + thrust + BOT_PUNCH_HOLD + BOT_PUNCH_REST)
	if (st < (((G->VR_BASH_GAP_ + thrust) + G->VR_BASH_TRAVEL_) + G->VR_PARRY_ROCK_))
	{
		// vr_botfist = aim + (xRest - aim) * ((st - BOT_PUNCH_BACK - thrust - BOT_PUNCH_HOLD) / BOT_PUNCH_REST);
		G->vr_botfist = aim + ((xRest - aim) * ((((st - G->VR_BASH_GAP_) - thrust) - G->VR_BASH_TRAVEL_) / G->VR_PARRY_ROCK_));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_fight.qc:723
void bot_setvrfields ()
{
	QCPP_ENTERF(9549, 3);
	float t3 = F(77541); // (read before written on a path: the VM's slot)
	float fresh, synth, m2u, t0;
	int t1 = I(77539); // (read before written on a path: the VM's slot)
	glm::vec3 wasR, wasU, aimAt, chest, rd, rm, ro, vm_, vo, ternary, ternary_77532, v0, v1;
	// if(self.ishuman)
	if (E(G->self)->ishuman != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector wasR = v_right, wasU = v_up;
	wasR = G->v_right;
	wasU = G->v_up;
	// float fresh = self.vr_botvr_t != time;
	fresh = E(G->self)->vr_botvr_t != G->time;
	// if(fresh)
	if (fresh != 0.0f)
	{
		// bot_parry_frame(); // (its guard: up when a blow comes, by its skill)
		qc::bot_parry_frame();
	}
	// self.v_viewangle = self.v_angle; // (its view as a client's move sends his: the flat guard's cone, VR_Parry_FlatGuard)
	QSETV3(G->self, fld::v_viewangle, 431687, E(G->self)->v_angle);
	// vector aimAt = '0 0 0';
	aimAt = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(self.enemy && self.enemy.health > 0 && self.enemy != self)
	t0 = QF(E(G->self)->enemy);
	if (QI(t0))
	{
		t1 = QI(E(E(G->self)->enemy)->health > 0.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(G->self)->enemy != G->self);
	}
	if (t0 && QF(t1))
	{
		// aimAt = bot_aim_point(self.enemy); // (off by its skill's error: bot_aim_point)
		aimAt = qc::bot_aim_point(QI(QF(E(G->self)->enemy)));
	}
	// self.vr_botswing_ph = botflatpose(self, aimAt, self.vr_botswing, self.vr_botparry, self.vr_botwindup);
	QBUILTIN(qb::botflatpose, G->self, aimAt, E(G->self)->vr_botswing, E(G->self)->vr_botparry, E(G->self)->vr_botwindup);
	QSETF(G->self, fld::vr_botswing_ph, 431710, F(OFS_RETURN));
	// float synth = 0;
	synth = 0.0f;
	// if(self.vr_botswing_ph == 1)
	if (E(G->self)->vr_botswing_ph == 1.0f)
	{
		// synth = VR_HANDSYNTH_MAIN;
		synth = G->VR_ATT_DAGGER_;
		// else if(self.vr_botswing_ph == 2)
	}
	else if (E(G->self)->vr_botswing_ph == 2.0f)
	{
		// synth = VR_HANDACTION_MAIN;
		synth = G->FL_CLIENT_;
	}
	// if(self.vr_botparry >= 0.5 && VR_AG_Class(VRGetEntWeapon(self, cVR_MainHand)) == VR_AG_CLASS_MELEE)
	t0 = E(G->self)->vr_botparry >= 0.5f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->weapon);
		t3 = qc::VR_AG_Class(QF(t1) + (E(G->self)->weapon2 * 0.0f)) == 1.0f;
	}
	if (t0 && t3)
	{
		// synth = synth | VR_HANDGUARD_MAIN; // (the flat guard's: any blow from the front parried, VR_Parry_FlatGuard)
		synth = (float)((int)synth | (int)G->VR_HANDGUARD_MAIN_);
	}
	// self.handsynth = synth;
	QSETF(G->self, fld::handsynth, 431735, synth);
	// self.muzzlepos = weapondrawnpose(self, cVR_MainHand, 53);
	QBUILTIN(qb::weapondrawnpose, G->self, G->TRUE_, 53.0f);
	QSETV3(G->self, fld::muzzlepos, 431741, QV(OFS_RETURN));
	// if(self.muzzlepos == '0 0 0')
	if (qveq(E(G->self)->muzzlepos, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// makevectors(self.handrot);
		QBUILTIN(qb::makevectors, E(G->self)->handrot);
		// self.muzzlepos = self.handpos + (v_forward * 24);
		QSETV3(G->self, fld::muzzlepos, 431751, E(G->self)->handpos + (G->v_forward * 24.0f));
	}
	// self.offmuzzlepos = weapondrawnpose(self, cVR_OffHand, 53);
	QBUILTIN(qb::weapondrawnpose, G->self, G->cVR_OffHand, 53.0f);
	QSETV3(G->self, fld::offmuzzlepos, 431757, QV(OFS_RETURN));
	// if(self.offmuzzlepos == '0 0 0')
	if (qveq(E(G->self)->offmuzzlepos, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// makevectors(self.offhandrot);
		QBUILTIN(qb::makevectors, E(G->self)->offhandrot);
		// self.offmuzzlepos = self.offhandpos + (v_forward * 24);
		QSETV3(G->self, fld::offmuzzlepos, 431767, E(G->self)->offhandpos + (G->v_forward * 24.0f));
	}
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// vector chest = self.origin + '0 0 16' + (v_forward * 8);
	chest = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	// if(fresh)
	if (fresh != 0.0f)
	{
		// self.vr_botvr_t = time;
		QSETF(G->self, fld::vr_botvr_t, 431777, G->time);
		// bot_reach_frame(chest);
		qc::bot_reach_frame(chest);
		// if(self.vr_botpunch > 0 && !bot_punch_pose(chest, self.offhandpos))
		t0 = E(G->self)->vr_botpunch > 0.0f;
		if (QI(t0))
		{
			t3 = !qc::bot_punch_pose(chest, E(G->self)->offhandpos);
		}
		if (t0 && t3)
		{
			// self.vr_botpunch = 0;
			QSETF(G->self, fld::vr_botpunch, 431790, 0.0f);
			// self.vr_botpunch_end = time;
			QSETF(G->self, fld::vr_botpunch_end, 431792, G->time);
		}
		// if(self.vr_botreach)
	}
	if (E(G->self)->vr_botreach)
	{
		// vector rd = self.vr_botreach_at - chest;
		rd = E(G->self)->vr_botreach_at - chest;
		// self.offhandpos = self.vr_botreach_at;
		QSETV3(G->self, fld::offhandpos, 431799, E(G->self)->vr_botreach_at);
		// self.offhandrot = vectoangles(rd);
		QBUILTIN(qb::vectoangles, rd);
		QSETV3(G->self, fld::offhandrot, 431803, QV(OFS_RETURN));
		// self.offmuzzlepos = self.offhandpos + normalize(rd) * 24;
		v0 = E(G->self)->offhandpos;
		v1 = qbi::normalize(rd) * 24.0f;
		QSETV3(G->self, fld::offmuzzlepos, 431810, v0 + v1);
		// else if(bot_punch_pose(chest, self.offhandpos))
	}
	else
	{
		t0 = qc::bot_punch_pose(chest, E(G->self)->offhandpos) != 0.0f;
		if (QI(t0))
		{
			// self.offhandpos = vr_botfist;
			QSETV3(G->self, fld::offhandpos, 431818, G->vr_botfist);
			// self.offhandrot = vectoangles(vr_botfistdir);
			QBUILTIN(qb::vectoangles, G->vr_botfistdir);
			QSETV3(G->self, fld::offhandrot, 431822, QV(OFS_RETURN));
			// self.offmuzzlepos = self.offhandpos + vr_botfistdir * 24;
			QSETV3(G->self, fld::offmuzzlepos, 431827, E(G->self)->offhandpos + (G->vr_botfistdir * 24.0f));
		}
		// if(fresh)
	}
	if (fresh != 0.0f)
	{
		// float m2u = VRMetersToUnits();
		m2u = qc::VRMetersToUnits();
		// vector rm = self.handpos - self.origin, ro = self.offhandpos - self.origin;
		rm = E(G->self)->handpos - E(G->self)->origin;
		ro = E(G->self)->offhandpos - E(G->self)->origin;
		// vector vm = '0 0 0', vo = '0 0 0';
		vm_ = glm::vec3(0.0f, 0.0f, 0.0f);
		vo = glm::vec3(0.0f, 0.0f, 0.0f);
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// vm = (rm - self.vr_bothand_rel) * (1 / (frametime * m2u));
			vm_ = (rm - E(G->self)->vr_bothand_rel) * (1.0f / (G->frametime * m2u));
			// vo = (ro - self.vr_botoffhand_rel) * (1 / (frametime * m2u));
			vo = (ro - E(G->self)->vr_botoffhand_rel) * (1.0f / (G->frametime * m2u));
		}
		// self.handvel = vlen(vm) < 20 ? vm : '0 0 0';
		t0 = qbi::vlen(vm_) < 20.0f;
		if (QI(t0))
		{
			ternary = vm_;
		}
		else
		{
			ternary = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		QSETV3(G->self, fld::handvel, 431860, ternary);
		// self.offhandvel = vlen(vo) < 20 ? vo : '0 0 0';
		t0 = qbi::vlen(vo) < 20.0f;
		if (QI(t0))
		{
			ternary_77532 = vo;
		}
		else
		{
			ternary_77532 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		QSETV3(G->self, fld::offhandvel, 431869, ternary_77532);
		// self.vr_bothand_rel = rm;
		QSETV3(G->self, fld::vr_bothand_rel, 431871, rm);
		// self.vr_botoffhand_rel = ro;
		QSETV3(G->self, fld::vr_botoffhand_rel, 431873, ro);
		// self.vr_posetime = -1;
		QSETF(G->self, fld::vr_posetime, 431875, -1.0f);
		// VRSetOffHandPrevGrabbingBit(self, VRGetOffHandGrabbingBit(self));
		qc::VRSetOffHandPrevGrabbingBit(G->self, float(!(!(float)((int)E(G->self)->vrbits0 & (int)G->VR_ATT_DAGGER_))));
		// VRSetOffHandGrabbingBit(self, self.vr_botoffgrip);
		qc::VRSetOffHandGrabbingBit(G->self, E(G->self)->vr_botoffgrip);
	}
	// v_right = wasR;
	G->v_right = wasR;
	// v_up = wasU;
	G->v_up = wasU;
	// VRSetTeleporting(self, FALSE);
	qc::VRSetTeleporting(G->self, G->cVR_OffHand);
	// VRSetMainHandGrabbingBit(self, TRUE);
	qc::VRSetMainHandGrabbingBit(G->self, G->TRUE_);
	// VRSetMainHandPrevGrabbingBit(self, TRUE);
	qc::VRSetMainHandPrevGrabbingBit(G->self, G->TRUE_);
	// VRSet2HAiming(self, FALSE);
	qc::VRSet2HAiming(G->self, G->cVR_OffHand);
	// VRSetOffHandReloadFlickingBit(self, TRUE);
	qc::VRSetOffHandReloadFlickingBit(G->self, G->TRUE_);
	// VRSetOffHandPrevReloadFlickingBit(self, TRUE);
	qc::VRSetOffHandPrevReloadFlickingBit(G->self, G->TRUE_);
	// VRSetMainHandReloadFlickingBit(self, TRUE);
	qc::VRSetMainHandReloadFlickingBit(G->self, G->TRUE_);
	// VRSetMainHandPrevReloadFlickingBit(self, TRUE);
	qc::VRSetMainHandPrevReloadFlickingBit(G->self, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:842
void bot_shoot ()
{
	QCPP_ENTERF(9550, 3);
	float t4 = F(86454); // (read before written on a path: the VM's slot)
	float g_, ow, t0, t2;
	int t3;
	// g = angcomp(self.v_angle_x, self.b_angle_x);
	g_ = qc::angcomp(E(G->self)->v_angle.x, E(G->self)->b_angle.x);
	// if(fabs(g) > 30)
	t0 = qbi::fabs(g_) > 30.0f;
	if (QI(t0))
	{
		// return; // argh, too far away
		QCPP_LEAVE(); return;
	}
	// g = angcomp(self.v_angle_y, self.b_angle_y);
	g_ = qc::angcomp(E(G->self)->v_angle.y, E(G->self)->b_angle.y);
	// if(fabs(g) > 30)
	t0 = qbi::fabs(g_) > 30.0f;
	if (QI(t0))
	{
		// return; // not again!
		QCPP_LEAVE(); return;
	}
	// if(!bot_fire_ready())
	t0 = qc::bot_fire_ready();
	if (!QI(t0))
	{
		// return; // QVR: its reaction to a new enemy, its pause between bursts (its skill's)
		QCPP_LEAVE(); return;
	}
	// bot_setvrfields();
	qc::bot_setvrfields();
	// self.button0 = TRUE;
	QSETF(G->self, fld::button0, 431937, G->TRUE_);
	// float ow = VRGetEntWeapon(self, cVR_OffHand);
	t2 = E(G->self)->weapon2;
	ow = (E(G->self)->weapon * 0.0f) + t2;
	// self.button3 = ((ow != WID_FIST) && (VR_AG_Class(ow) != VR_AG_CLASS_MELEE));
	t3 = QI(ow != 0.0f);
	if (t3)
	{
		t4 = qc::VR_AG_Class(ow) != 1.0f;
	}
	t3 = QI(QF(t3) && t4);
	QSETF(G->self, fld::button3, 431950, QF(t3));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:867
float bot_dual_pick (float mw, float mf)
{
	QCPP_ENTERF(9551, 1);
	float w, i, ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509;
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < 8.0f)) break;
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
		if (((w != mw && qc::VR_WeaponUtil_EntHasWeapon(G->self, w)) && qc::VR_AG_Pairs(mw, mf, w, 0.0f)) && qc::PlayerHasAmmoForWeapon(G->self, w, 0.0f))
		{
			// return w;
			return QRET(w);
		}
		// }
		i = i + 1.0f;
	}
	// return WID_FIST;
	return QRET(0.0f);
}

// frikbot/bot_fight.qc:885
void bot_offhand_ai ()
{
	QCPP_ENTERF(9552, 5);
	float t11 = F(77531); // (read before written on a path: the VM's slot)
	float t22 = F(86474); // (read before written on a path: the VM's slot)
	float ow, mw, mf, dual, of, pick, vh, ternary, bestd, gun, d, t0, t2, t5, t9, t12, t14, t20;
	int os, en, best, e, t1, t3, t10, t13;
	glm::vec3 chest, p;
	// if(self.health <= 0 || self.vr_botreach || self.vr_botpunch > 0)
	t1 = E(G->self)->vr_botreach;
	t0 = (E(G->self)->health <= 0.0f) || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->vr_botpunch > 0.0f);
	}
	if (t0 || QF(t1))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float ow = VRGetEntWeapon(self, cVR_OffHand);
	t2 = E(G->self)->weapon2;
	ow = (E(G->self)->weapon * 0.0f) + t2;
	// float mw = VRGetEntWeapon(self, cVR_MainHand);
	t3 = QI(E(G->self)->weapon);
	mw = QF(t3) + (E(G->self)->weapon2 * 0.0f);
	// float mf = VRGetEntWeaponFlags(self, cVR_MainHand);
	t5 = E(G->self)->weaponflags;
	mf = t5 + (E(G->self)->weaponflags2 * 0.0f);
	// float dual = cvar_hget(cvarh_vr_bot_dual_wield) != 0;
	dual = qbi::cvar_hget(G->cvarh_vr_bot_dual_wield) != 0.0f;
	// if(ow != WID_FIST)
	if (ow != 0.0f)
	{
		// float of = VRGetEntWeaponFlags(self, cVR_OffHand);
		t9 = E(G->self)->weaponflags2;
		of = (E(G->self)->weaponflags * 0.0f) + t9;
		// if(dual && VR_AG_Class(ow) != VR_AG_CLASS_MELEE)
		t10 = QI(dual != 0.0f);
		if (t10)
		{
			t10 = QI(qc::VR_AG_Class(ow) != 1.0f);
		}
		if (dual && QF(t10))
		{
			// if(!VR_WeaponUtil_EntHasWeapon(self, ow))
			t10 = QI(qc::VR_WeaponUtil_EntHasWeapon(G->self, ow));
			if (!t10)
			{
				// VR_WeaponUtil_EntAddWeapon(self, ow);
				qc::VR_WeaponUtil_EntAddWeapon(G->self, ow);
			}
			// if(ow != mw && VR_AG_Pairs(mw, mf, ow, of) && PlayerHasAmmoForWeapon(self, ow, of))
			t10 = QI(ow != mw);
			if (t10)
			{
				F(OFS_RETURN) = qc::VR_AG_Pairs(mw, mf, ow, of);
			}
			t10 = QI(QF(t10) && F(OFS_RETURN));
			if (t10)
			{
				F(OFS_RETURN) = qc::PlayerHasAmmoForWeapon(G->self, ow, of);
			}
			if (QF(t10) && F(OFS_RETURN))
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon(G->self, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// entity os = self;
		os = G->self;
		// if(VR_AG_Class(ow) != VR_AG_CLASS_MELEE && !W_CheckNoAmmo(cVR_OffHand))
		t10 = QI(qc::VR_AG_Class(ow) != 1.0f);
		if (t10)
		{
			t11 = !qc::W_CheckNoAmmo(G->cVR_OffHand);
		}
		if (QF(t10) && t11)
		{
			// DropWeaponInHand(self, cVR_OffHand, ow, VRGetEntWeaponFlags(self, cVR_OffHand)); // (spent: its hand free again)
			t12 = E(G->self)->weaponflags2;
			qc::DropWeaponInHand(G->self, G->cVR_OffHand, ow, (E(G->self)->weaponflags * 0.0f) + t12);
		}
		// self = os;
		G->self = os;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_Hand_Free(self, cVR_OffHand, VR_HANDFREE_LOCKED))
	t13 = QI(qc::VR_Hand_Free(G->self, G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	if (!t13)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(dual && self.health > 0 && VR_AG_DualGun(mw, mf))
	t13 = QI(dual != 0.0f);
	if (t13)
	{
		t13 = QI(E(G->self)->health > 0.0f);
	}
	t13 = QI(dual && QF(t13));
	if (t13)
	{
		F(OFS_RETURN) = qc::VR_AG_DualGun(mw, mf);
	}
	t13 = QI(QF(t13) && F(OFS_RETURN));
	if (t13)
	{
		// float pick = bot_dual_pick(mw, mf);
		pick = qc::bot_dual_pick(mw, mf);
		// if(pick != WID_FIST)
		t13 = QI(pick != 0.0f);
		if (t13)
		{
			// VRGiveEntWeapon(self, cVR_OffHand, pick, 0, 0);
			qc::VRGiveEntWeapon(G->self, G->cVR_OffHand, pick, 0.0f, 0.0f);
			// dprint(sprintf("botdual: %s holds its %s beside its %s\n", self.netname, WeaponIdToWeaponName(pick),
			I(OFS_RETURN) = qc::WeaponIdToWeaponName(pick);
			// WeaponIdToWeaponName(mw)));
			t13 = QI(F(OFS_RETURN));
			I(OFS_RETURN) = qc::WeaponIdToWeaponName(mw);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(64029, "botdual: %s holds its %s beside its %s\n"), QF(E(G->self)->netname), t13, F(OFS_RETURN)));
			// return;
			QCPP_LEAVE(); return;
		}
		// makevectors(self.v_angle);
	}
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// vector chest = self.origin + '0 0 16' + (v_forward * 8);
	chest = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	// entity en = self.enemy;
	en = E(G->self)->enemy;
	// if(en && en.health > 0 && en.takedamage && vlen(en.origin - self.origin) < BOT_PUNCH_RANGE)
	if (en)
	{
		t13 = QI(E(en)->health > 0.0f);
	}
	t14 = E(en)->takedamage;
	t13 = QI((QF(en) && QF(t13)) && t14);
	if (t13)
	{
		t14 = qbi::vlen(E(en)->origin - E(G->self)->origin) < G->VR_MELEE_TIPJUMP_;
	}
	if (QF(t13) && t14)
	{
		// if((en.flags & FL_CLIENT) && time >= self.vr_botreach_next && cvar_hget(cvarh_vr_player_disarm_pvp) &&
		t13 = QI((float)((int)E(en)->flags & (int)G->FL_CLIENT_));
		t14 = QF(t13) != 0.0f;
		if (QI(t14))
		{
			t14 = G->time >= E(G->self)->vr_botreach_next;
		}
		t13 = QI(QF(t13) && t14);
		if (t13)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_pvp);
		}
		t13 = QI(QF(t13) && F(OFS_RETURN));
		if (t13)
		{
			// cvar_hget(cvarh_vr_player_disarm_grab))
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_player_disarm_grab);
		}
		if (QF(t13) && F(OFS_RETURN))
		{
			// float vh = VRIsHandWeaponless(en, cVR_MainHand) ? cVR_OffHand : cVR_MainHand;
			t13 = QI(E(en)->weapon);
			if (((QF(t13) + (E(en)->weapon2 * 0.0f)) == 0.0f) != 0.0f)
			{
				ternary = G->cVR_OffHand;
			}
			else
			{
				ternary = G->TRUE_;
			}
			vh = ternary;
			// vector p = bot_reach_point(en, vh);
			p = qc::bot_reach_point(en, vh);
			// if(!VRIsHandWeaponless(en, vh) && p != '0 0 0' && vlen(p - chest) <= BOT_REACH_FAR)
			t20 = !(((E(en)->weapon * (vh != G->cVR_OffHand)) + (E(en)->weapon2 * (vh == G->cVR_OffHand))) == 0.0f);
			t22 = qvne(p, glm::vec3(0.0f, 0.0f, 0.0f));
			t20 = t20 && t22;
			if (QI(t20))
			{
				t22 = qbi::vlen(p - chest) <= G->VR_MELEE_RIBS_;
			}
			if (t20 && t22)
			{
				// bot_reach_start(en, vh, self.offhandpos);
				qc::bot_reach_start(en, vh, E(G->self)->offhandpos);
				// return;
				QCPP_LEAVE(); return;
			}
			// if(time >= self.vr_botpunch_end + BOT_PUNCH_WAIT)
		}
		if (G->time >= (E(G->self)->vr_botpunch_end + G->cVR_Forcegrab_AfterFoe))
		{
			// bot_punch_start(en);
			qc::bot_punch_start(en);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < self.vr_botreach_next)
	if (G->time < E(G->self)->vr_botreach_next)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity best = world;
	best = G->world;
	// float bestd = BOT_REACH_FAR;
	bestd = G->VR_MELEE_RIBS_;
	// for(entity e = findradius(chest, BOT_REACH_FAR); e; e = e.chain)
	e = QBUILTINI(qb::findradius, chest, G->VR_MELEE_RIBS_);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// float gun = (e.handtouch == wpnthrow_handtouch) && (e.vr_wpn_from != self) &&
		t20 = E(e)->handtouch == G->wpnthrow_handtouch;
		if (QI(t20))
		{
			t22 = E(e)->vr_wpn_from != G->self;
		}
		t20 = t20 && t22;
		if (QI(t20))
		{
			// (VR_AG_Class(e.weapon) != VR_AG_CLASS_MELEE);
			t22 = qc::VR_AG_Class(E(e)->weapon) != 1.0f;
		}
		gun = t20 && t22;
		// if((gun || e.handtouch == BackpackTouch) && !VR_Run_RefusesEnt(e))
		t20 = gun != 0.0f;
		if (!QI(t20))
		{
			t20 = E(e)->handtouch == G->BackpackTouch;
		}
		t20 = gun || t20;
		if (QI(t20))
		{
			t22 = !qc::VR_Run_RefusesEnt(e);
		}
		if (t20 && t22)
		{
			// float d = vlen((e.absmin + e.absmax) * 0.5 - chest);
			d = qbi::vlen(((E(e)->absmin + E(e)->absmax) * 0.5f) - chest);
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
		e = E(e)->chain;
	}
	// if(best)
	if (best)
	{
		// bot_reach_start(best, 0, self.offhandpos);
		qc::bot_reach_start(best, 0.0f, E(G->self)->offhandpos);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_fight.qc:999
void bot_fight_style ()
{
	QCPP_ENTERF(9553, 6);
	float mysz, foesz, foedist;
	int t7;
	glm::vec3 v1, v2, org, v, v0, v1_86419;
	// vector v1 = '0 0 0';
	v1 = glm::vec3(0.0f, 0.0f, 0.0f);
	// vector v2 = '0 0 0';
	v2 = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(self.enemy.health <= 0)
	if (E(E(G->self)->enemy)->health <= 0.0f)
	{
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 432294, G->world);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.enemy.takedamage)
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 432300, G->world);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!fisible(self.enemy))
	t7 = QI(qc::fisible(QI(QF(E(G->self)->enemy))));
	if (!t7)
	{
		// self.enemy = world;
		QSETI(G->self, fld::enemy, 432307, G->world);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector org = realorigin(self.enemy);
	org = qc::realorigin(QI(QF(E(G->self)->enemy)));
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// float foedist = vlen(org - self.origin);
	foedist = qbi::vlen(org - E(G->self)->origin);
	// vector v = weapon_range(self.weapon);
	v = qc::weapon_range(E(G->self)->weapon);
	// if(foedist > v_y && foedist < v_z)
	if ((foedist > v.y) && (foedist < v.z))
	{
		// traceline(self.origin + self.view_ofs, self.origin + self.view_ofs + v_forward * v_z, FALSE, self);
		v0 = E(G->self)->origin + E(G->self)->view_ofs;
		v1_86419 = E(G->self)->origin + E(G->self)->view_ofs;
		QBUILTIN(qb::traceline, v0, v1_86419 + (G->v_forward * v.z), G->cVR_OffHand, G->self);
		// if(vlen(trace_endpos - (self.origin + self.view_ofs)) >= v_y)
		t7 = QI(qbi::vlen(G->trace_endpos - (E(G->self)->origin + E(G->self)->view_ofs)) >= v.y);
		if (t7)
		{
			// if(trace_ent.classname == "player")
			if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(53483, "player")))
			{
				// if((trace_ent.team == self.team && teamplay) || (coop))
				if (((E(G->trace_ent)->team == E(G->self)->team) && G->teamplay) || G->coop)
				{
					// return;
					QCPP_LEAVE(); return;
				}
				// bot_shoot();
			}
			qc::bot_shoot();
		}
		// else
		// bot_weapon_switch(foedist);
	}
	else
	{
		qc::bot_weapon_switch(foedist);
		// if(!(self.b_aiflags & (AI_PRECISION | AI_BLIND | AI_OBSTRUCTED)))
	}
	if (!QI((float)((int)E(G->self)->b_aiflags & (int)161.0f)))
	{
		// foesz = bot_size_player(self.enemy);
		foesz = qc::bot_size_player(QI(QF(E(G->self)->enemy)));
		// mysz = bot_size_player(self) + 5;
		mysz = qc::bot_size_player(G->self) + 5.0f;
		// if(foesz > mysz)
		if (foesz > mysz)
		{
			// if(teamplay)
			if (G->teamplay != 0.0f)
			{
				// if(random() < 0.02)
				t7 = QI(qbi::random() < 0.0199999996f);
				if (t7)
				{
					// bot_start_topic(5);
					qc::bot_start_topic(5.0f);
					// self.b_chattime = 1;
					QSETF(G->self, fld::b_chattime, 432378, 1.0f);
				}
				// return;
			}
			QCPP_LEAVE(); return;
		}
		// else if(mysz < 140)
		if (mysz < 140.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(self.avoid)
		if (E(G->self)->avoid)
		{
			// if(self.avoid.velocity)
			if (!qvnot(E(E(G->self)->avoid)->velocity))
			{
				// v = self.avoid.velocity;
				v = E(E(G->self)->avoid)->velocity;
				// else
				// v = normalize(self.avoid.origin - self.origin);
			}
			else
			{
				v = qbi::normalize(E(E(G->self)->avoid)->origin - E(G->self)->origin);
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
			foedist = qbi::vlen(E(E(G->self)->avoid)->origin - (E(G->self)->origin + v1));
			// if(foedist < vlen(self.avoid.origin - (self.origin + v2)))
			t7 = QI(foedist < qbi::vlen(E(E(G->self)->avoid)->origin - (E(G->self)->origin + v2)));
			if (t7)
			{
				// frik_walkmove(v2);
				qc::frik_walkmove(v2);
				// else
				goto s432467;
			}
			// frik_walkmove(v1);
			qc::frik_walkmove(v1);
			// else if(!(self.enemy.flags & FL_MONSTER))
			goto s432467;
		}
		if (QI((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_))) goto s432467;
		// if(foedist + 32 <  v_x)
		if ((foedist + 32.0f) < v.x)
		{
			// frik_walkmove(self.origin - org);
			qc::frik_walkmove(E(G->self)->origin - org);
			// else if(foedist - 32 >  v_x)
			goto s432467;
		}
		if ((foedist - 32.0f) > v.x)
		{
			// frik_walkmove(org - self.origin);
			qc::frik_walkmove(org - E(G->self)->origin);
			// else if(self.wallhug)
			goto s432467;
		}
		if (E(G->self)->wallhug != 0.0f)
		{
			// frik_walkmove(v_right);
			qc::frik_walkmove(G->v_right);
			// else
			goto s432467;
		}
		// frik_walkmove(v_right * -1);
		qc::frik_walkmove(G->v_right * -1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// foesz = bot_size_player(self.enemy);
	foesz = qc::bot_size_player(QI(QF(E(G->self)->enemy)));
	// mysz = bot_size_player(self) + 5;
	mysz = qc::bot_size_player(G->self) + 5.0f;
	// if(foesz > mysz)
	if (foesz > mysz)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// else if(mysz < 140)
	if (mysz < 140.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.keys = self.keys & 960;
	QSETF(G->self, fld::keys, 432465, (float)((int)E(G->self)->keys & (int)960.0f));
	// };
s432467:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ent_is_holding ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ent_is_holding (I(OFS_PARM0), F(OFS_PARM1));
}
void bot_size_player ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_size_player (I(OFS_PARM0));
}
void bot_dodge_stuff ()
{
	float *const qg = qcvm->globals;
	qc::bot_dodge_stuff ();
	QCPP_DONEG();
}
void weapon_range ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::weapon_range (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void bot_has_usable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_has_usable (F(OFS_PARM0));
}
void bot_melee_weapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_melee_weapon ();
}
void bot_pick_nth ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_pick_nth (F(OFS_PARM0));
}
void bot_clips_to_ammo ()
{
	float *const qg = qcvm->globals;
	qc::bot_clips_to_ammo ();
	QCPP_DONEG();
}
void bot_can_fire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_can_fire (F(OFS_PARM0));
}
void bot_pick_weapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_pick_weapon (F(OFS_PARM0));
}
void bot_weapon_switch ()
{
	float *const qg = qcvm->globals;
	qc::bot_weapon_switch (F(OFS_PARM0));
	QCPP_DONEG();
}
void bot_by_skill ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_by_skill (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void bot_aim_err ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_aim_err (I(OFS_PARM0));
}
void bot_aim_lag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_aim_lag (I(OFS_PARM0));
}
void bot_react ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_react (I(OFS_PARM0));
}
void bot_burst ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_burst (I(OFS_PARM0));
}
void bot_pause ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_pause (I(OFS_PARM0));
}
void bot_turn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_turn (I(OFS_PARM0));
}
void bot_notice ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_notice (I(OFS_PARM0));
}
void bot_aim_point ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::bot_aim_point (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void bot_fire_ready ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_fire_ready ();
}
void bot_windup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_windup (I(OFS_PARM0));
}
void bot_blow_coming ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_blow_coming (I(OFS_PARM0));
}
void bot_parry_frame ()
{
	float *const qg = qcvm->globals;
	qc::bot_parry_frame ();
	QCPP_DONEG();
}
void bot_reach_point ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::bot_reach_point (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void bot_reach_end ()
{
	float *const qg = qcvm->globals;
	qc::bot_reach_end (F(OFS_PARM0));
	QCPP_DONEG();
}
void bot_reach_start ()
{
	float *const qg = qcvm->globals;
	qc::bot_reach_start (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void bot_punch_start ()
{
	float *const qg = qcvm->globals;
	qc::bot_punch_start (I(OFS_PARM0));
	QCPP_DONEG();
}
void bot_reach_valid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_reach_valid (I(OFS_PARM0), F(OFS_PARM1));
}
void bot_reach_frame ()
{
	float *const qg = qcvm->globals;
	qc::bot_reach_frame (QV(OFS_PARM0));
	QCPP_DONEG();
}
void bot_punch_pose ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_punch_pose (QV(OFS_PARM0), QV(OFS_PARM1));
}
void bot_setvrfields ()
{
	float *const qg = qcvm->globals;
	qc::bot_setvrfields ();
	QCPP_DONEG();
}
void bot_shoot ()
{
	float *const qg = qcvm->globals;
	qc::bot_shoot ();
	QCPP_DONEG();
}
void bot_dual_pick ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::bot_dual_pick (F(OFS_PARM0), F(OFS_PARM1));
}
void bot_offhand_ai ()
{
	float *const qg = qcvm->globals;
	qc::bot_offhand_ai ();
	QCPP_DONEG();
}
void bot_fight_style ()
{
	float *const qg = qcvm->globals;
	qc::bot_fight_style ();
	QCPP_DONEG();
}
} // namespace qct
