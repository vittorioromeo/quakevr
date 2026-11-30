// player.cpp -- the game code of QuakeC's player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/player.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg.h"
#include "decls/vr_smallgibs.h"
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
constexpr int walkframe = 474;
constexpr int frame = 30;
constexpr int spawnsilent = 2761;
constexpr int old_velocity = 2766;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int thinkArg = 543;
constexpr int thinkArgFn = 541;
constexpr int nextthink2 = 123;
constexpr int think2 = 122;
constexpr int think2Arg = 566;
constexpr int think2ArgFn = 542;
constexpr int effects = 32;
constexpr int axhitme = 489;
constexpr int pain_finished = 476;
constexpr int noise = 101;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int velocity = 16;
constexpr int classname = 28;
constexpr int cnt = 519;
constexpr int count = 527;
constexpr int air_finished = 493;
constexpr int owner = 95;
constexpr int bubble_count = 494;
constexpr int deadflag = 61;
constexpr int origin = 10;
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int ltime = 7;
constexpr int flags = 76;
constexpr int stl_notice = 807;
constexpr int vr_flies = 565;
constexpr int takedamage = 59;
constexpr int view_ofs = 62;
constexpr int origin_z = 12;
constexpr int gorging = 2746;
constexpr int vr_corpse = 1027;
constexpr int vr_corpse_dying = 1042;
constexpr int vr_corpse_placed = 1028;
constexpr int MGH_killspree = 1998;
constexpr int invisible_finished = 478;
constexpr int invincible_finished = 477;
constexpr int super_damage_finished = 479;
constexpr int radsuit_finished = 480;
constexpr int lavasuit_finished = 705;
constexpr int wetsuit_finished = 2739;
constexpr int modelindex = 0;
constexpr int empathy_finished = 2741;
constexpr int gravity = 2784;
constexpr int shield_finished = 2790;
constexpr int antigrav_finished = 2791;
constexpr int ctf_killed = 2834;
constexpr int weaponmodel = 51;
constexpr int weaponmodel2 = 126;
constexpr int velocity_z = 18;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
constexpr int playerstepsilent = 239;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int particle2 = 67;
constexpr int vtos = 24;
constexpr int makevectors = 2;
constexpr int WriteVec3 = 273;
} // namespace qb
} // namespace

namespace qc
{

// player.qc:88
void player_stand1 (float xHand)
{
	QCPP_ENTERF(2478, 4);
	float t0;
	// setHandThinkWithArg(xHand, $axstnd1, player_stand1);
	qc::setHandThinkWithArg(xHand, 17.0f, G->player_stand1);
	// if(self.velocity_x || self.velocity_y)
	t0 = E(G->self)->velocity.x;
	if (t0 || E(G->self)->velocity.y)
	{
		// self.walkframe = 0;
		QSETF(G->self, fld::walkframe, 187700, 0.0f);
		// player_run(xHand);
		qc::player_run(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.weapon == WID_AXE)
	if (E(G->self)->weapon == 2.0f)
	{
		// if(self.walkframe >= 12) { self.walkframe = 0; }
		if (E(G->self)->walkframe >= 12.0f)
		{
			QSETF(G->self, fld::walkframe, 187711, 0.0f);
		}
		// self.frame = $axstnd1 + self.walkframe;
		QSETF(G->self, fld::frame, 187715, 17.0f + E(G->self)->walkframe);
		// else
		// if(self.walkframe >= 5) { self.walkframe = 0; }
	}
	else
	{
		if (E(G->self)->walkframe >= 5.0f)
		{
			QSETF(G->self, fld::walkframe, 187721, 0.0f);
		}
		// self.frame = $stand1 + self.walkframe;
		QSETF(G->self, fld::frame, 187725, 12.0f + E(G->self)->walkframe);
		// self.walkframe = self.walkframe + 1;
	}
	QSETF(G->self, fld::walkframe, 187729, E(G->self)->walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:113
void player_run (float xHand)
{
	QCPP_ENTERF(2479, 13);
	float w, r, t4, t5;
	// float w = VRGetWeapon(xHand);
	w = (E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand));
	// if(w != WID_NAILPISTOL && w != WID_REVOLVER && w != WID_CHAINSAW)
	t4 = (w != 29.0f) && (w != 31.0f);
	t5 = w != 14.0f;
	if (t4 && t5)
	{
		// VRSetWeaponFrame(xHand, 0);
		qc::VRSetWeaponFrame(xHand, 0.0f);
	}
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// setHandThinkWithArg(xHand, $rockrun1, player_run);
	qc::setHandThinkWithArg(xHand, 6.0f, G->player_run);
	// if(!self.velocity_x && !self.velocity_y)
	t4 = !E(G->self)->velocity.x;
	if (QI(t4))
	{
		t5 = !E(G->self)->velocity.y;
	}
	if (t4 && t5)
	{
		// self.walkframe=0;
		QSETF(G->self, fld::walkframe, 187763, 0.0f);
		// player_stand1(xHand);
		qc::player_stand1(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.weapon == WID_AXE)
	if (E(G->self)->weapon == 2.0f)
	{
		// if(self.walkframe == 6) { self.walkframe = 0; }
		if (E(G->self)->walkframe == 6.0f)
		{
			QSETF(G->self, fld::walkframe, 187774, 0.0f);
		}
		// self.frame = $axrun1 + self.walkframe;
		QSETF(G->self, fld::frame, 187777, E(G->self)->walkframe);
		// else
		// if(self.walkframe == 6) { self.walkframe = 0; }
	}
	else
	{
		if (E(G->self)->walkframe == 6.0f)
		{
			QSETF(G->self, fld::walkframe, 187783, 0.0f);
		}
		// self.frame = self.frame + self.walkframe;
		t4 = E(G->self)->frame + E(G->self)->walkframe;
		QSETF(G->self, fld::frame, 187788, t4);
		// if(footsteps == 1)
	}
	if (G->footsteps == 1.0f)
	{
		// if(self.waterlevel >= 2)
		if (E(G->self)->waterlevel >= 2.0f)
		{
			// self.spawnsilent = 0;
			QSETF(G->self, fld::spawnsilent, 187795, 0.0f);
			// self.old_velocity = self.origin;
			QSETV3(G->self, fld::old_velocity, 187798, E(G->self)->origin);
			// else
			// self.spawnsilent = self.spawnsilent + vlen(self.origin - self.old_velocity);
		}
		else
		{
			t4 = E(G->self)->spawnsilent;
			t4 = t4 + qbi::vlen(E(G->self)->origin - E(G->self)->old_velocity);
			QSETF(G->self, fld::spawnsilent, 187807, t4);
			// self.old_velocity = self.origin;
			QSETV3(G->self, fld::old_velocity, 187810, E(G->self)->origin);
			// if(self.flags & FL_ONGROUND)
			if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// if(self.spawnsilent > 95)
				if (E(G->self)->spawnsilent > 95.0f)
				{
					// if(self.spawnsilent > 190)
					if (E(G->self)->spawnsilent > 190.0f)
					{
						// self.spawnsilent = 0;
						QSETF(G->self, fld::spawnsilent, 187822, 0.0f);
						// else
						// self.spawnsilent = 0.5*(self.spawnsilent - 95);
					}
					else
					{
						QSETF(G->self, fld::spawnsilent, 187828, 0.5f * (E(G->self)->spawnsilent - 95.0f));
						// if(!playerstepsilent(self))
					}
					t4 = QBUILTINF(qb::playerstepsilent, G->self);
					if (!QI(t4))
					{
						// r = random();
						r = qbi::random();
						// if(r < 0.14)
						if (r < 0.140000001f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot1.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56775, "misc/foot1.wav"), 0.5f, G->TRUE_);
							// else if(r < 0.29)
						}
						else if (r < 0.289999992f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot2.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56777, "misc/foot2.wav"), 0.5f, G->TRUE_);
							// else if(r < 0.43)
						}
						else if (r < 0.430000007f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot3.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56779, "misc/foot3.wav"), 0.5f, G->TRUE_);
							// else if(r < 0.58)
						}
						else if (r < 0.579999983f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot4.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56781, "misc/foot4.wav"), 0.5f, G->TRUE_);
							// else if(r < 0.72)
						}
						else if (r < 0.720000029f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot5.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56782, "misc/foot5.wav"), 0.5f, G->TRUE_);
							// else if(r < 0.86)
						}
						else if (r < 0.860000014f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot6.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56783, "misc/foot6.wav"), 0.5f, G->TRUE_);
							// else
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot7.wav", 0.5, ATTN_NORM);
						}
						else
						{
							qc::VR_SoundVaried(G->self, G->cVR_OffHand, QSTR(56784, "misc/foot7.wav"), 0.5f, G->TRUE_);
							// self.walkframe = self.walkframe + 1;
						}
					}
				}
			}
		}
	}
	QSETF(G->self, fld::walkframe, 187898, E(G->self)->walkframe + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:200
void player_run_no_arg ()
{
	QCPP_ENTERF(2480, 2);
	// player_run(cVR_MainHand);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(187902, 1, qct::player_run);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:210
void doThinkArgFn ()
{
	QCPP_ENTERF(2481, 3);
	// VR_PropFire_Think(self.thinkArg, self.thinkArgFn);
	F(OFS_PARM0) = E(G->self)->thinkArg;
	F(OFS_PARM1) = QF(E(G->self)->thinkArgFn);
	QCPP_CALL(187906, 2, qct::VR_PropFire_Think);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:215
void doThink2ArgFn ()
{
	QCPP_ENTERF(2482, 3);
	// VR_PropFire_Think(self.think2Arg, self.think2ArgFn);
	F(OFS_PARM0) = E(G->self)->think2Arg;
	F(OFS_PARM1) = QF(E(G->self)->think2ArgFn);
	QCPP_CALL(187910, 2, qct::VR_PropFire_Think);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:221
void setThink (float xFrame, int xFn)
{
	QCPP_ENTERF(2483, 8);
	// self.frame = xFrame;
	QSETF(G->self, fld::frame, 187912, xFrame);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 187915, G->time + 0.100000001f);
	// self.think = xFn;
	QSETI(G->self, fld::think, 187917, xFn);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:228
void setThinkWithArg (float xArg, float xFrame, int xFn)
{
	QCPP_ENTERF(2484, 7);
	// self.thinkArg = xArg;
	QSETF(G->self, fld::thinkArg, 187920, xArg);
	// self.thinkArgFn = xFn;
	QSETI(G->self, fld::thinkArgFn, 187922, xFn);
	// setThink(xFrame, doThinkArgFn);
	qc::setThink(xFrame, G->doThinkArgFn);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:236
void setThink2 (float xFrame, int xFn)
{
	QCPP_ENTERF(2485, 8);
	// self.frame = xFrame;
	QSETF(G->self, fld::frame, 187928, xFrame);
	// self.nextthink2 = time + 0.1;
	QSETF(G->self, fld::nextthink2, 187931, G->time + 0.100000001f);
	// self.think2 = xFn;
	QSETI(G->self, fld::think2, 187933, xFn);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:243
void setThink2WithArg (float xArg, float xFrame, int xFn)
{
	QCPP_ENTERF(2486, 7);
	// self.think2Arg = xArg;
	QSETF(G->self, fld::think2Arg, 187936, xArg);
	// self.think2ArgFn = xFn;
	QSETI(G->self, fld::think2ArgFn, 187938, xFn);
	// setThink2(xFrame, doThink2ArgFn);
	qc::setThink2(xFrame, G->doThink2ArgFn);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:250
void setHandThinkWithArg (float xHand, float xFrame, int xFn)
{
	QCPP_ENTERF(2487, 2);
	// if(xHand == cVR_OffHand) setThink2WithArg(xHand, xFrame, xFn);
	if (xHand == G->cVR_OffHand)
	{
		qc::setThink2WithArg(xHand, xFrame, xFn);
		// }
		QCPP_LEAVE(); return;
	}
	// else                  setThinkWithArg(xHand, xFrame, xFn);
	qc::setThinkWithArg(xHand, xFrame, xFn);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:256
void setHandThink (float xHand, float xFrame, int xFn)
{
	QCPP_ENTERF(2488, 2);
	// if(xHand == cVR_OffHand) setThink2(xFrame, xFn);
	if (xHand == G->cVR_OffHand)
	{
		qc::setThink2(xFrame, xFn);
		// }
		QCPP_LEAVE(); return;
	}
	// else                     setThink(xFrame, xFn);
	qc::setThink(xFrame, xFn);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:265
void player_shot_pace (float xHand)
{
	QCPP_ENTERF(2489, 9);
	float k;
	// if(VRGetWeapon(xHand) != WID_SUPER_SHOTGUN)
	if (((E(G->self)->weapon * (xHand != G->cVR_OffHand)) + (E(G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 5.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float k = 0.1 / max(0.25, cvar_hget(cvarh_vr_ssg_fire_anim_speed));
	k = 0.100000001f / qbi::max_(0.25f, qbi::cvar_hget(G->cvarh_vr_ssg_fire_anim_speed));
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.nextthink2 = time + k;
		QSETF(G->self, fld::nextthink2, 187985, G->time + k);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + k;
	QSETF(G->self, fld::nextthink, 187989, G->time + k);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:281
void player_shot1 (float xHand)
{
	QCPP_ENTERF(2490, 4);
	// void(float xHand) player_shot1 = { setHandThinkWithArg(xHand, $shotatt1, player_shot2); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 1); self.effects = self
	qc::setHandThinkWithArg(xHand, 113.0f, G->player_shot2);
	qc::player_shot_pace(xHand);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	QSETF(G->self, fld::effects, 188003, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	QCPP_LEAVE(); return;
}

// player.qc:282
void player_shot2 (float xHand)
{
	QCPP_ENTERF(2491, 4);
	// void(float xHand) player_shot2 = { setHandThinkWithArg(xHand, $shotatt2, player_shot3); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg(xHand, 114.0f, G->player_shot3);
	qc::player_shot_pace(xHand);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	QCPP_LEAVE(); return;
}

// player.qc:283
void player_shot3 (float xHand)
{
	QCPP_ENTERF(2492, 4);
	// void(float xHand) player_shot3 = { setHandThinkWithArg(xHand, $shotatt3, player_shot4); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg(xHand, 115.0f, G->player_shot4);
	qc::player_shot_pace(xHand);
	qc::VRSetWeaponFrame(xHand, 3.0f);
	QCPP_LEAVE(); return;
}

// player.qc:284
void player_shot4 (float xHand)
{
	QCPP_ENTERF(2493, 4);
	// void(float xHand) player_shot4 = { setHandThinkWithArg(xHand, $shotatt4, player_shot5); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 116.0f, G->player_shot5);
	qc::player_shot_pace(xHand);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:285
void player_shot5 (float xHand)
{
	QCPP_ENTERF(2494, 4);
	// void(float xHand) player_shot5 = { setHandThinkWithArg(xHand, $shotatt5, player_shot6); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg(xHand, 117.0f, G->player_shot6);
	qc::player_shot_pace(xHand);
	qc::VRSetWeaponFrame(xHand, 5.0f);
	QCPP_LEAVE(); return;
}

// player.qc:286
void player_shot6 (float xHand)
{
	QCPP_ENTERF(2495, 4);
	// void(float xHand) player_shot6 = { setHandThinkWithArg(xHand, $shotatt6, player_run); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg(xHand, 118.0f, G->player_run);
	qc::player_shot_pace(xHand);
	qc::VRSetWeaponFrame(xHand, 6.0f);
	QCPP_LEAVE(); return;
}

// player.qc:288
void player_axe1 (float xHand)
{
	QCPP_ENTERF(2496, 4);
	// void(float xHand) player_axe1 = { setHandThinkWithArg(xHand, $axatt1, player_axe2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg(xHand, 119.0f, G->player_axe2);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:289
void player_axe2 (float xHand)
{
	QCPP_ENTERF(2497, 4);
	// void(float xHand) player_axe2 = { setHandThinkWithArg(xHand, $axatt2, player_axe3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg(xHand, 120.0f, G->player_axe3);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	QCPP_LEAVE(); return;
}

// player.qc:290
void player_axe3 (float xHand)
{
	QCPP_ENTERF(2498, 4);
	// void(float xHand) player_axe3 = { setHandThinkWithArg(xHand, $axatt3, player_axe4); VRSetWeaponFrame(xHand, 3); W_FireAxe(xHand); };
	qc::setHandThinkWithArg(xHand, 121.0f, G->player_axe4);
	qc::VRSetWeaponFrame(xHand, 3.0f);
	qc::W_FireAxe(xHand);
	QCPP_LEAVE(); return;
}

// player.qc:291
void player_axe4 (float xHand)
{
	QCPP_ENTERF(2499, 4);
	// void(float xHand) player_axe4 = { setHandThinkWithArg(xHand, $axatt4, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 122.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:293
void player_axeb1 (float xHand)
{
	QCPP_ENTERF(2500, 4);
	// void(float xHand) player_axeb1 = { setHandThinkWithArg(xHand, $axattb1, player_axeb2); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg(xHand, 125.0f, G->player_axeb2);
	qc::VRSetWeaponFrame(xHand, 5.0f);
	QCPP_LEAVE(); return;
}

// player.qc:294
void player_axeb2 (float xHand)
{
	QCPP_ENTERF(2501, 4);
	// void(float xHand) player_axeb2 = { setHandThinkWithArg(xHand, $axattb2, player_axeb3); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg(xHand, 126.0f, G->player_axeb3);
	qc::VRSetWeaponFrame(xHand, 6.0f);
	QCPP_LEAVE(); return;
}

// player.qc:295
void player_axeb3 (float xHand)
{
	QCPP_ENTERF(2502, 4);
	// void(float xHand) player_axeb3 = { setHandThinkWithArg(xHand, $axattb3, player_axeb4); VRSetWeaponFrame(xHand, 7); W_FireAxe(xHand); };
	qc::setHandThinkWithArg(xHand, 127.0f, G->player_axeb4);
	qc::VRSetWeaponFrame(xHand, 7.0f);
	qc::W_FireAxe(xHand);
	QCPP_LEAVE(); return;
}

// player.qc:296
void player_axeb4 (float xHand)
{
	QCPP_ENTERF(2503, 4);
	// void(float xHand) player_axeb4 = { setHandThinkWithArg(xHand, $axattb4, player_run); VRSetWeaponFrame(xHand, 8); };
	qc::setHandThinkWithArg(xHand, 128.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 8.0f);
	QCPP_LEAVE(); return;
}

// player.qc:298
void player_axec1 (float xHand)
{
	QCPP_ENTERF(2504, 4);
	// void(float xHand) player_axec1 = { setHandThinkWithArg(xHand, $axattc1, player_axec2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg(xHand, 131.0f, G->player_axec2);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:299
void player_axec2 (float xHand)
{
	QCPP_ENTERF(2505, 4);
	// void(float xHand) player_axec2 = { setHandThinkWithArg(xHand, $axattc2, player_axec3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg(xHand, 132.0f, G->player_axec3);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	QCPP_LEAVE(); return;
}

// player.qc:300
void player_axec3 (float xHand)
{
	QCPP_ENTERF(2506, 4);
	// void(float xHand) player_axec3 = { setHandThinkWithArg(xHand, $axattc3, player_axec4); VRSetWeaponFrame(xHand, 3); W_FireAxe(xHand); };
	qc::setHandThinkWithArg(xHand, 133.0f, G->player_axec4);
	qc::VRSetWeaponFrame(xHand, 3.0f);
	qc::W_FireAxe(xHand);
	QCPP_LEAVE(); return;
}

// player.qc:301
void player_axec4 (float xHand)
{
	QCPP_ENTERF(2507, 4);
	// void(float xHand) player_axec4 = { setHandThinkWithArg(xHand, $axattc4, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 134.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:303
void player_axed1 (float xHand)
{
	QCPP_ENTERF(2508, 4);
	// void(float xHand) player_axed1 = { setHandThinkWithArg(xHand, $axattd1, player_axed2); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg(xHand, 137.0f, G->player_axed2);
	qc::VRSetWeaponFrame(xHand, 5.0f);
	QCPP_LEAVE(); return;
}

// player.qc:304
void player_axed2 (float xHand)
{
	QCPP_ENTERF(2509, 4);
	// void(float xHand) player_axed2 = { setHandThinkWithArg(xHand, $axattd2, player_axed3); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg(xHand, 138.0f, G->player_axed3);
	qc::VRSetWeaponFrame(xHand, 6.0f);
	QCPP_LEAVE(); return;
}

// player.qc:305
void player_axed3 (float xHand)
{
	QCPP_ENTERF(2510, 4);
	// void(float xHand) player_axed3 = { setHandThinkWithArg(xHand, $axattd3, player_axed4); VRSetWeaponFrame(xHand, 7); W_FireAxe(xHand); };
	qc::setHandThinkWithArg(xHand, 139.0f, G->player_axed4);
	qc::VRSetWeaponFrame(xHand, 7.0f);
	qc::W_FireAxe(xHand);
	QCPP_LEAVE(); return;
}

// player.qc:306
void player_axed4 (float xHand)
{
	QCPP_ENTERF(2511, 4);
	// void(float xHand) player_axed4 = { setHandThinkWithArg(xHand, $axattd4, player_run); VRSetWeaponFrame(xHand, 8); };
	qc::setHandThinkWithArg(xHand, 140.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 8.0f);
	QCPP_LEAVE(); return;
}

// player.qc:312
void player_grapple1 (float xHand)
{
	QCPP_ENTERF(2512, 4);
	// setHandThinkWithArg(xHand, $axattd1, player_grapple2);
	qc::setHandThinkWithArg(xHand, 137.0f, G->player_grapple2);
	// VRSetWeaponFrame(xHand, 1);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	// W_FireGrapple(xHand);
	qc::W_FireGrapple(xHand);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:319
void player_grapple2 (float xHand)
{
	QCPP_ENTERF(2513, 4);
	// setHandThinkWithArg(xHand, $axattd2, player_grapple3);
	qc::setHandThinkWithArg(xHand, 138.0f, G->player_grapple3);
	// VRSetWeaponFrame(xHand, 2);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:325
void player_grapple3 (float xHand)
{
	QCPP_ENTERF(2514, 2);
	float t0;
	glm::vec3 v0;
	// if(!getHookOut(xHand))
	t0 = qc::getHookOut(xHand);
	if (!QI(t0))
	{
		// player_grapple5(xHand); // (QVR: the hook back in, drawn so at once: not empty for another tenth of a second)
		qc::player_grapple5(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// setHandThinkWithArg(xHand, $axattd3, player_grapple3);
	qc::setHandThinkWithArg(xHand, 139.0f, G->player_grapple3);
	// VRSetWeaponFrame(xHand, 2);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	// if(vlen(getHook(xHand).origin - self.origin) >= 50)
	v0 = E(qc::getHook(xHand))->origin;
	t0 = qbi::vlen(v0 - E(G->self)->origin) >= 50.0f;
	if (QI(t0))
	{
		// if(getOnHook(xHand))
		t0 = qc::getOnHook(xHand) != 0.0f;
		if (QI(t0))
		{
			// player_grapple4(xHand);
			qc::player_grapple4(xHand);
			// return;
			QCPP_LEAVE(); return;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// player.qc:345
void player_grapple4 (float xHand)
{
	QCPP_ENTERF(2515, 2);
	float t0;
	glm::vec3 v0;
	// if(!getHookOut(xHand))
	t0 = qc::getHookOut(xHand);
	if (!QI(t0))
	{
		// player_grapple5(xHand);
		qc::player_grapple5(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// setHandThinkWithArg(xHand, $deathc4, player_grapple4);
	qc::setHandThinkWithArg(xHand, 73.0f, G->player_grapple4);
	// VRSetWeaponFrame(xHand, 2);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	// if(vlen(getHook(xHand).origin - self.origin) < 50 || !getOnHook(xHand))
	v0 = E(qc::getHook(xHand))->origin;
	if (qbi::vlen(v0 - E(G->self)->origin) < 50.0f || !qc::getOnHook(xHand))
	{
		// player_grapple3(xHand);
		qc::player_grapple3(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// player.qc:362
void player_grapple5 (float xHand)
{
	QCPP_ENTERF(2516, 4);
	// setHandThinkWithArg(xHand, $axattd4, player_run);
	qc::setHandThinkWithArg(xHand, 140.0f, G->player_run);
	// VRSetWeaponFrame(xHand, 0); // (QVR: the hook in the gun)
	qc::VRSetWeaponFrame(xHand, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:372
void player_nail_BaseImpl (float xHand, float xOffset, float xNailAtt, int xNailFn, float xAmmoCount, int xFireFn)
{
	QCPP_ENTERF(2517, 2);
	float t12;
	// if(xAmmoCount < 1 || !VRGetFireButtonPressed(xHand))
	if (xAmmoCount < 1.0f || !((E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand))))
	{
		// player_run(xHand);
		qc::player_run(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// setHandThinkWithArg(xHand, xNailAtt, xNailFn);
	qc::setHandThinkWithArg(xHand, xNailAtt, xNailFn);
	// VR_Haste_FramePace(xHand); // (hasted: a nail every 0.06 s, rogue_runes.qc)
	qc::VR_Haste_FramePace(xHand);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 188302, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// VRSetWeaponFrame(xHand, VRGetWeaponFrame(xHand) + 1);
	qc::VRSetWeaponFrame(xHand, ((E(G->self)->weaponframe * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponframe2 * (xHand == G->cVR_OffHand))) + 1.0f);
	// if(VRGetWeaponFrame(xHand) == 9)
	if (((E(G->self)->weaponframe * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponframe2 * (xHand == G->cVR_OffHand))) == 9.0f)
	{
		// VRSetWeaponFrame(xHand, 1);
		qc::VRSetWeaponFrame(xHand, 1.0f);
	}
	// SuperDamageSound();
	qc::SuperDamageSound();
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// xOffset = -xOffset;
		xOffset = 0.0f - xOffset;
	}
	// if(cvar_hget(cvarh_vr_debug_gunfx))
	t12 = qbi::cvar_hget(G->cvarh_vr_debug_gunfx) != 0.0f;
	if (QI(t12))
	{
		// dprint(sprintf("nailside hand %g frame %g ox %g\n", xHand, VRGetWeaponFrame(xHand), xOffset));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56795, "nailside hand %g frame %g ox %g\n"), xHand, (E(G->self)->weaponframe * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponframe2 * (xHand == G->cVR_OffHand)), xOffset));
	}
	// xFireFn(xHand, xOffset);
	QCALLD(xFireFn, xHand, xOffset);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.2, self));
	F(OFS_RETURN) = qc::RuneApplyHell(0.200000003f, G->self);
	qc::VRSetAttackFinished(xHand, G->time + F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// player.qc:405
void player_nail_Impl (float xHand, float xOffset, float xNailAtt, int xNailFn)
{
	QCPP_ENTERF(2518, 2);
	// getCurrentAmmoOrClip(xHand), W_FireSpikes);
	F(OFS_RETURN) = qc::getCurrentAmmoOrClip(xHand);
	qc::player_nail_BaseImpl(xHand, xOffset, xNailAtt, xNailFn, F(OFS_RETURN), G->W_FireSpikes);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:411
void player_nail1 (float xHand)
{
	QCPP_ENTERF(2519, 5);
	// player_nail_Impl(xHand, 2.35, $nailatt1, player_nail2);
	qc::player_nail_Impl(xHand, 2.3499999f, 103.0f, G->player_nail2);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:416
void player_nail2 (float xHand)
{
	QCPP_ENTERF(2520, 5);
	// player_nail_Impl(xHand, -2.35, $nailatt2, player_nail1);
	qc::player_nail_Impl(xHand, -2.3499999f, 104.0f, G->player_nail1);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:421
void player_lava_nail_Impl (float xHand, float xOffset, float xNailAtt, int xNailFn)
{
	QCPP_ENTERF(2521, 2);
	// getCurrentAmmoOrClip(xHand), W_FireLavaSpikes);
	F(OFS_RETURN) = qc::getCurrentAmmoOrClip(xHand);
	qc::player_nail_BaseImpl(xHand, xOffset, xNailAtt, xNailFn, F(OFS_RETURN), G->W_FireLavaSpikes);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:427
void player_lava_nail1 (float xHand)
{
	QCPP_ENTERF(2522, 5);
	// player_lava_nail_Impl(xHand, 2.35, $nailatt1, player_lava_nail2);
	qc::player_lava_nail_Impl(xHand, 2.3499999f, 103.0f, G->player_lava_nail2);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:432
void player_lava_nail2 (float xHand)
{
	QCPP_ENTERF(2523, 5);
	// player_lava_nail_Impl(xHand, -2.35, $nailatt2, player_lava_nail1);
	qc::player_lava_nail_Impl(xHand, -2.3499999f, 104.0f, G->player_lava_nail1);
	// }
	QCPP_LEAVE(); return;
}

// player.qc:441
float player_light_Impl (float xHand, float xLightAtt, int xLightFn)
{
	QCPP_ENTERF(2524, 2);
	float t0;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip(xHand) < 1.0f;
	if (QI(t0))
	{
		// player_run(xHand);
		qc::player_run(xHand);
		// return FALSE;
		return QRET(0.0f);
	}
	// setHandThinkWithArg(xHand, xLightAtt, xLightFn);
	qc::setHandThinkWithArg(xHand, xLightAtt, xLightFn);
	// VR_Haste_FramePace(xHand);
	qc::VR_Haste_FramePace(xHand);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 188419, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// if(!VRGetFireButtonPressed(xHand))
	if (!QI((E(G->self)->button0 * (xHand != G->cVR_OffHand)) + (E(G->self)->button3 * (xHand == G->cVR_OffHand))))
	{
		// player_run(xHand);
		qc::player_run(xHand);
		// return FALSE;
		return QRET(0.0f);
	}
	// VRSetWeaponFrame(xHand, VRGetWeaponFrame(xHand) + 1);
	qc::VRSetWeaponFrame(xHand, ((E(G->self)->weaponframe * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponframe2 * (xHand == G->cVR_OffHand))) + 1.0f);
	// if(VRGetWeaponFrame(xHand) == 5)
	if (((E(G->self)->weaponframe * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponframe2 * (xHand == G->cVR_OffHand))) == 5.0f)
	{
		// VRSetWeaponFrame(xHand, 1);
		qc::VRSetWeaponFrame(xHand, 1.0f);
	}
	// SuperDamageSound();
	qc::SuperDamageSound();
	// return TRUE;
	return QRET(G->TRUE_);
}

// player.qc:468
void player_light1 (float xHand)
{
	QCPP_ENTERF(2525, 4);
	float t0;
	// if(!player_light_Impl(xHand, $light1, player_light2))
	t0 = qc::player_light_Impl(xHand, 105.0f, G->player_light2);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO)
	if ((float)((int)((E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->TRUE_) != 0.0f)
	{
		// W_FirePlasma(xHand);
		qc::W_FirePlasma(xHand);
		// player_run(xHand);
		qc::player_run(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// W_FireLightning(xHand);
	qc::W_FireLightning(xHand);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.2, self));
	F(OFS_RETURN) = qc::RuneApplyHell(0.200000003f, G->self);
	qc::VRSetAttackFinished(xHand, G->time + F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// player.qc:488
void player_light2 (float xHand)
{
	QCPP_ENTERF(2526, 4);
	float t0;
	// if(!player_light_Impl(xHand, $light2, player_light1))
	t0 = qc::player_light_Impl(xHand, 106.0f, G->player_light1);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO)
	if ((float)((int)((E(G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E(G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) & (int)G->TRUE_) != 0.0f)
	{
		// };
		QCPP_LEAVE(); return;
	}
	// W_FireLightning(xHand);
	qc::W_FireLightning(xHand);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.2, self));
	F(OFS_RETURN) = qc::RuneApplyHell(0.200000003f, G->self);
	qc::VRSetAttackFinished(xHand, G->time + F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// player.qc:510
void player_hammer1 (float xHand)
{
	QCPP_ENTERF(2527, 4);
	// void(float xHand) player_hammer1 = { setHandThinkWithArg(xHand, $axatt1, player_hammer2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg(xHand, 119.0f, G->player_hammer2);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:511
void player_hammer2 (float xHand)
{
	QCPP_ENTERF(2528, 4);
	// void(float xHand) player_hammer2 = { setHandThinkWithArg(xHand, $axatt2, player_hammer3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg(xHand, 120.0f, G->player_hammer3);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	QCPP_LEAVE(); return;
}

// player.qc:512
void player_hammer3 (float xHand)
{
	QCPP_ENTERF(2529, 4);
	// void(float xHand) player_hammer3 = { setHandThinkWithArg(xHand, $axatt3, player_hammer4); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg(xHand, 121.0f, G->player_hammer4);
	qc::VRSetWeaponFrame(xHand, 3.0f);
	QCPP_LEAVE(); return;
}

// player.qc:513
void player_hammer4 (float xHand)
{
	QCPP_ENTERF(2530, 4);
	// void(float xHand) player_hammer4 = { setHandThinkWithArg(xHand, $axatt4, player_hammer5); VRSetWeaponFrame(xHand, 4); HIP_FireMjolnir(xHand); };
	qc::setHandThinkWithArg(xHand, 122.0f, G->player_hammer5);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	qc::HIP_FireMjolnir(xHand);
	QCPP_LEAVE(); return;
}

// player.qc:514
void player_hammer5 (float xHand)
{
	QCPP_ENTERF(2531, 4);
	// void(float xHand) player_hammer5 = { setHandThinkWithArg(xHand, $axatt5, player_hammer6); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 123.0f, G->player_hammer6);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:515
void player_hammer6 (float xHand)
{
	QCPP_ENTERF(2532, 4);
	// void(float xHand) player_hammer6 = { setHandThinkWithArg(xHand, $axatt6, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 124.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:516
void player_mjolnir1 (float xHand)
{
	QCPP_ENTERF(2533, 4);
	// void(float xHand) player_mjolnir1 = { setHandThinkWithArg(xHand, $axattc1, player_mjolnir2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg(xHand, 131.0f, G->player_mjolnir2);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:517
void player_mjolnir2 (float xHand)
{
	QCPP_ENTERF(2534, 4);
	// void(float xHand) player_mjolnir2 = { setHandThinkWithArg(xHand, $axattc2, player_mjolnir3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg(xHand, 132.0f, G->player_mjolnir3);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	QCPP_LEAVE(); return;
}

// player.qc:518
void player_mjolnir3 (float xHand)
{
	QCPP_ENTERF(2535, 4);
	// void(float xHand) player_mjolnir3 = { setHandThinkWithArg(xHand, $axattc3, player_mjolnir4); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg(xHand, 133.0f, G->player_mjolnir4);
	qc::VRSetWeaponFrame(xHand, 3.0f);
	QCPP_LEAVE(); return;
}

// player.qc:519
void player_mjolnir4 (float xHand)
{
	QCPP_ENTERF(2536, 4);
	// void(float xHand) player_mjolnir4 = { setHandThinkWithArg(xHand, $axattc4, player_mjolnir5); VRSetWeaponFrame(xHand, 4); HIP_FireMjolnir(xHand); };
	qc::setHandThinkWithArg(xHand, 134.0f, G->player_mjolnir5);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	qc::HIP_FireMjolnir(xHand);
	QCPP_LEAVE(); return;
}

// player.qc:520
void player_mjolnir5 (float xHand)
{
	QCPP_ENTERF(2537, 4);
	// void(float xHand) player_mjolnir5 = { setHandThinkWithArg(xHand, $axattc5, player_mjolnir6); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 135.0f, G->player_mjolnir6);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:521
void player_mjolnir6 (float xHand)
{
	QCPP_ENTERF(2538, 4);
	// void(float xHand) player_mjolnir6 = { setHandThinkWithArg(xHand, $axattc6, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 136.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:530
void player_laser_Impl (float xHand, float xLaserAtt, int xLaserFn, float xFrame, float xStat)
{
	QCPP_ENTERF(2539, 2);
	float t0;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip(xHand) < 1.0f;
	if (QI(t0))
	{
		// player_run(xHand);
		qc::player_run(xHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// setHandThinkWithArg(xHand, xLaserAtt, xLaserFn);
	qc::setHandThinkWithArg(xHand, xLaserAtt, xLaserFn);
	// VR_Haste_FramePace(xHand);
	qc::VR_Haste_FramePace(xHand);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.1, self));
	F(OFS_RETURN) = qc::RuneApplyHell(0.100000001f, G->self);
	qc::VRSetAttackFinished(xHand, G->time + F(OFS_RETURN));
	// VRSetWeaponFrame(xHand, xFrame);
	qc::VRSetWeaponFrame(xHand, xFrame);
	// if(xStat >= 0)
	if (xStat >= 0.0f)
	{
		// SuperDamageSound();
		qc::SuperDamageSound();
		// HIP_FireLaser(xHand, xStat);
		qc::HIP_FireLaser(xHand, xStat);
	}
	// }
	QCPP_LEAVE(); return;
}

// player.qc:549
void player_laser1 (float xHand)
{
	QCPP_ENTERF(2540, 6);
	// void(float xHand) player_laser1 = { player_laser_Impl(xHand, $nailatt1, player_laser3, 1, 0); }
	qc::player_laser_Impl(xHand, 103.0f, G->player_laser3, 1.0f, 0.0f);
	QCPP_LEAVE(); return;
}

// player.qc:550
void player_laser2 (float xHand)
{
	QCPP_ENTERF(2541, 6);
	// void(float xHand) player_laser2 = { player_laser_Impl(xHand, $nailatt2, player_laser3, 2, -1); }
	qc::player_laser_Impl(xHand, 104.0f, G->player_laser3, 2.0f, -1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:551
void player_laser3 (float xHand)
{
	QCPP_ENTERF(2542, 6);
	// void(float xHand) player_laser3 = { player_laser_Impl(xHand, $nailatt2, player_laser1, 4, 1); }
	qc::player_laser_Impl(xHand, 104.0f, G->player_laser1, 4.0f, 1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:552
void player_laser4 (float xHand)
{
	QCPP_ENTERF(2543, 6);
	// void(float xHand) player_laser4 = { player_laser_Impl(xHand, $nailatt1, player_laser1, 5, -1); }
	qc::player_laser_Impl(xHand, 103.0f, G->player_laser1, 5.0f, -1.0f);
	QCPP_LEAVE(); return;
}

// player.qc:555
void player_rocket1 (float xHand)
{
	QCPP_ENTERF(2544, 4);
	// void(float xHand) player_rocket1 = { setHandThinkWithArg(xHand, $rockatt1, player_rocket2); VRSetWeaponFrame(xHand, 1); self.effects = self.effects | EF_MUZZLEF
	qc::setHandThinkWithArg(xHand, 107.0f, G->player_rocket2);
	qc::VRSetWeaponFrame(xHand, 1.0f);
	QSETF(G->self, fld::effects, 188684, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	QCPP_LEAVE(); return;
}

// player.qc:556
void player_rocket2 (float xHand)
{
	QCPP_ENTERF(2545, 4);
	// void(float xHand) player_rocket2 = { setHandThinkWithArg(xHand, $rockatt2, player_rocket3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg(xHand, 108.0f, G->player_rocket3);
	qc::VRSetWeaponFrame(xHand, 2.0f);
	QCPP_LEAVE(); return;
}

// player.qc:557
void player_rocket3 (float xHand)
{
	QCPP_ENTERF(2546, 4);
	// void(float xHand) player_rocket3 = { setHandThinkWithArg(xHand, $rockatt3, player_rocket4); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg(xHand, 109.0f, G->player_rocket4);
	qc::VRSetWeaponFrame(xHand, 3.0f);
	QCPP_LEAVE(); return;
}

// player.qc:558
void player_rocket4 (float xHand)
{
	QCPP_ENTERF(2547, 4);
	// void(float xHand) player_rocket4 = { setHandThinkWithArg(xHand, $rockatt4, player_rocket5); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg(xHand, 110.0f, G->player_rocket5);
	qc::VRSetWeaponFrame(xHand, 4.0f);
	QCPP_LEAVE(); return;
}

// player.qc:559
void player_rocket5 (float xHand)
{
	QCPP_ENTERF(2548, 4);
	// void(float xHand) player_rocket5 = { setHandThinkWithArg(xHand, $rockatt5, player_rocket6); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg(xHand, 111.0f, G->player_rocket6);
	qc::VRSetWeaponFrame(xHand, 5.0f);
	QCPP_LEAVE(); return;
}

// player.qc:560
void player_rocket6 (float xHand)
{
	QCPP_ENTERF(2549, 4);
	// void(float xHand) player_rocket6 = { setHandThinkWithArg(xHand, $rockatt6, player_run); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg(xHand, 112.0f, G->player_run);
	qc::VRSetWeaponFrame(xHand, 6.0f);
	QCPP_LEAVE(); return;
}

// player.qc:564
void PainSound ()
{
	QCPP_ENTERF(2550, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float rs, t0;
	// if(self.health < 0)
	if (E(G->self)->health < 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(damage_attacker.classname == "teledeath")
	if (QCPP_SEQ(E(G->damage_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// sound(self, CHAN_VOICE, "player/teledth1.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.watertype == CONTENT_WATER && self.waterlevel == 3)
	t0 = E(G->self)->watertype == G->CONTENT_WATER_;
	if (QI(t0))
	{
		t1 = E(G->self)->waterlevel == 3.0f;
	}
	if (t0 && t1)
	{
		// DeathBubbles(1);
		qc::DeathBubbles(1.0f);
		// if(random() > 0.5)
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			// sound(self, CHAN_VOICE, "player/drown1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56801, "player/drown1.wav"), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// sound(self, CHAN_VOICE, "player/drown2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56802, "player/drown2.wav"), 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.watertype == CONTENT_SLIME)
	if (E(G->self)->watertype == G->CONTENT_SLIME_)
	{
		// if(self.waterlevel == 3)
		if (E(G->self)->waterlevel == 3.0f)
		{
			// DeathBubbles(1);
			qc::DeathBubbles(1.0f);
		}
		// if(random() > 0.5)
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			// sound(self, CHAN_VOICE, "player/lburn1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56803, "player/lburn1.wav"), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// sound(self, CHAN_VOICE, "player/lburn2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56804, "player/lburn2.wav"), 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.watertype == CONTENT_LAVA)
	if (E(G->self)->watertype == G->CONTENT_LAVA_)
	{
		// if(random() > 0.5)
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			// sound(self, CHAN_VOICE, "player/lburn1.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56803, "player/lburn1.wav"), 1.0f, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// sound(self, CHAN_VOICE, "player/lburn2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56804, "player/lburn2.wav"), 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// self.axhitme = 0;
		QSETF(G->self, fld::axhitme, 188815, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 0.5;
	QSETF(G->self, fld::pain_finished, 188819, G->time + 0.5f);
	// if(self.axhitme == 1)
	if (E(G->self)->axhitme == 1.0f)
	{
		// self.axhitme = 0;
		QSETF(G->self, fld::axhitme, 188824, 0.0f);
		// VR_SoundVaried(self, CHAN_VOICE, QVR_SOUND_AXHIT_VOICE, 1, ATTN_NORM); // (his grunt: the player's voice, vr_voice)
		qc::VR_SoundVaried(G->self, G->VR_ATT_DAGGER_, G->QVR_SOUND_AXHIT_VOICE_, 1.0f, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// rs = rint((random() * 5) + 1);
	t0 = qbi::random() * 5.0f;
	rs = qbi::rint(t0 + 1.0f);
	// self.noise = "";
	QSETI(G->self, fld::noise, 188838, QSTR(53425, ""));
	// if(rs == 1)
	switch (qcpp_case(rs))
	{
	case 1:
		// self.noise = "player/pain1.wav";
		QSETI(G->self, fld::noise, 188842, QSTR(56805, "player/pain1.wav"));
		// else if(rs == 2)
		break;
	case 2:
		// self.noise = "player/pain2.wav";
		QSETI(G->self, fld::noise, 188847, QSTR(56806, "player/pain2.wav"));
		// else if(rs == 3)
		break;
	case 3:
		// self.noise = "player/pain3.wav";
		QSETI(G->self, fld::noise, 188852, QSTR(56807, "player/pain3.wav"));
		// else if(rs == 4)
		break;
	case 4:
		// self.noise = "player/pain4.wav";
		QSETI(G->self, fld::noise, 188857, QSTR(56808, "player/pain4.wav"));
		// else if(rs == 5)
		break;
	case 5:
		// self.noise = "player/pain5.wav";
		QSETI(G->self, fld::noise, 188862, QSTR(56809, "player/pain5.wav"));
		// else
		// self.noise = "player/pain6.wav";
		break;
	default:
		QSETI(G->self, fld::noise, 188865, QSTR(56810, "player/pain6.wav"));
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		break;
	}
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// return;
	QCPP_LEAVE(); return;
}

// player.qc:647
void player_pain1 ()
{
	QCPP_ENTERF(2551, 2);
	// void()    player_pain1 =    [    $pain1,    player_pain2    ] { PainSound(); };
	QCPP_STATE(35.0f, G->player_pain2);
	QCPP_CALL(188875, 0, qct::PainSound);
	QCPP_LEAVE(); return;
}

// player.qc:648
void player_pain2 ()
{
	QCPP_ENTERF(2552, 2);
	// void()    player_pain2 =    [    $pain2,    player_pain3    ] {};
	QCPP_STATE(36.0f, G->player_pain3);
	QCPP_LEAVE(); return;
}

// player.qc:649
void player_pain3 ()
{
	QCPP_ENTERF(2553, 2);
	// void()    player_pain3 =    [    $pain3,    player_pain4    ] {};
	QCPP_STATE(37.0f, G->player_pain4);
	QCPP_LEAVE(); return;
}

// player.qc:650
void player_pain4 ()
{
	QCPP_ENTERF(2554, 2);
	// void()    player_pain4 =    [    $pain4,    player_pain5    ] {};
	QCPP_STATE(38.0f, G->player_pain5);
	QCPP_LEAVE(); return;
}

// player.qc:651
void player_pain5 ()
{
	QCPP_ENTERF(2555, 2);
	// void()    player_pain5 =    [    $pain5,    player_pain6    ] {};
	QCPP_STATE(39.0f, G->player_pain6);
	QCPP_LEAVE(); return;
}

// player.qc:652
void player_pain6 ()
{
	QCPP_ENTERF(2556, 2);
	// void()    player_pain6 =    [    $pain6,    player_run_no_arg    ] {};
	QCPP_STATE(40.0f, G->player_run_no_arg);
	QCPP_LEAVE(); return;
}

// player.qc:654
void player_axpain1 ()
{
	QCPP_ENTERF(2557, 2);
	// void()    player_axpain1 =    [    $axpain1,    player_axpain2    ] { PainSound(); };
	QCPP_STATE(29.0f, G->player_axpain2);
	QCPP_CALL(188888, 0, qct::PainSound);
	QCPP_LEAVE(); return;
}

// player.qc:655
void player_axpain2 ()
{
	QCPP_ENTERF(2558, 2);
	// void()    player_axpain2 =    [    $axpain2,    player_axpain3    ] {};
	QCPP_STATE(30.0f, G->player_axpain3);
	QCPP_LEAVE(); return;
}

// player.qc:656
void player_axpain3 ()
{
	QCPP_ENTERF(2559, 2);
	// void()    player_axpain3 =    [    $axpain3,    player_axpain4    ] {};
	QCPP_STATE(31.0f, G->player_axpain4);
	QCPP_LEAVE(); return;
}

// player.qc:657
void player_axpain4 ()
{
	QCPP_ENTERF(2560, 2);
	// void()    player_axpain4 =    [    $axpain4,    player_axpain5    ] {};
	QCPP_STATE(32.0f, G->player_axpain5);
	QCPP_LEAVE(); return;
}

// player.qc:658
void player_axpain5 ()
{
	QCPP_ENTERF(2561, 2);
	// void()    player_axpain5 =    [    $axpain5,    player_axpain6    ] {};
	QCPP_STATE(33.0f, G->player_axpain6);
	QCPP_LEAVE(); return;
}

// player.qc:659
void player_axpain6 ()
{
	QCPP_ENTERF(2562, 2);
	// void()    player_axpain6 =    [    $axpain6,    player_run_no_arg    ] {};
	QCPP_STATE(34.0f, G->player_run_no_arg);
	QCPP_LEAVE(); return;
}

// player.qc:662
void player_pain (int, float)
{
	QCPP_ENTERF(2563, 5);
	float t0;
	// if(self.weaponframe || self.weaponframe2)
	t0 = E(G->self)->weaponframe;
	if (t0 || E(G->self)->weaponframe2)
	{
		// PainSound();
		qc::PainSound();
		// self.axhitme = 0;
		QSETF(G->self, fld::axhitme, 188906, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.invisible_finished > time)
	if (E(G->self)->invisible_finished > G->time)
	{
		// self.axhitme = 0;
		QSETF(G->self, fld::axhitme, 188912, 0.0f);
		// return;        // eyes don't have pain frames
		QCPP_LEAVE(); return;
	}
	// if(self.weapon == WID_AXE)
	if (E(G->self)->weapon == 2.0f)
	{
		// player_axpain1();
		qc::player_axpain1();
		// };
		QCPP_LEAVE(); return;
	}
	// player_pain1();
	qc::player_pain1();
	// };
	QCPP_LEAVE(); return;
}

// player.qc:693
void DeathBubblesSpawn ()
{
	QCPP_ENTERF(2564, 4);
	int t1 = I(80793); // (read before written on a path: the VM's slot)
	int bubble, t0;
	// if((self.owner.waterlevel != 3) && (self.owner.health > 0))
	t0 = QI(E(E(G->self)->owner)->waterlevel != 3.0f);
	if (t0)
	{
		t1 = QI(E(E(G->self)->owner)->health > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// remove(self);    // remove bubble spawner
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// bubble = spawn();
	bubble = QBUILTINI(qb::spawn);
	// setmodel(bubble, "progs/s_bubble.spr");
	QBUILTIN(qb::setmodel, bubble, QSTR(56742, "progs/s_bubble.spr"));
	// setorigin(bubble, self.owner.origin + '0 0 24');
	QBUILTIN(qb::setorigin, bubble, E(E(G->self)->owner)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
	// bubble.movetype = MOVETYPE_NOCLIP;
	QSETF(bubble, fld::movetype, 188945, G->FL_CLIENT_);
	// bubble.solid = SOLID_NOT;
	QSETF(bubble, fld::solid, 188947, 0.0f);
	// bubble.velocity = '0 0 15';
	QSETV3(bubble, fld::velocity, 188949, glm::vec3(0.0f, 0.0f, 15.0f));
	// bubble.nextthink = time + 0.5;
	QSETF(bubble, fld::nextthink, 188952, G->time + 0.5f);
	// bubble.think = bubble_bob;
	QSETI(bubble, fld::think, 188954, G->bubble_bob);
	// bubble.classname = "bubble";
	QSETI(bubble, fld::classname, 188956, QSTR(56743, "bubble"));
	// bubble.frame = 0;
	QSETF(bubble, fld::frame, 188958, 0.0f);
	// bubble.cnt = 0;
	QSETF(bubble, fld::cnt, 188960, 0.0f);
	// bubble.count = 20;
	QSETF(bubble, fld::count, 188962, 20.0f);
	// setsize(bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 188969, G->time + 0.00999999978f);
	// self.think = DeathBubblesSpawn;
	QSETI(G->self, fld::think, 188971, G->DeathBubblesSpawn);
	// self.air_finished = self.air_finished + 1;
	QSETF(G->self, fld::air_finished, 188975, E(G->self)->air_finished + 1.0f);
	// if(self.air_finished >= self.bubble_count)
	if (E(G->self)->air_finished >= E(G->self)->bubble_count)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// player.qc:725
void DeathBubbles (float num_bubbles)
{
	QCPP_ENTERF(2565, 1);
	int bubble_spawner;
	// bubble_spawner = spawn();
	bubble_spawner = QBUILTINI(qb::spawn);
	// setorigin(bubble_spawner, self.origin);
	QBUILTIN(qb::setorigin, bubble_spawner, E(G->self)->origin);
	// bubble_spawner.movetype = MOVETYPE_NONE;
	QSETF(bubble_spawner, fld::movetype, 188989, 0.0f);
	// bubble_spawner.solid = SOLID_NOT;
	QSETF(bubble_spawner, fld::solid, 188991, 0.0f);
	// bubble_spawner.nextthink = time + 0.01;
	QSETF(bubble_spawner, fld::nextthink, 188994, G->time + 0.00999999978f);
	// bubble_spawner.think = DeathBubblesSpawn;
	QSETI(bubble_spawner, fld::think, 188996, G->DeathBubblesSpawn);
	// bubble_spawner.air_finished = 0;
	QSETF(bubble_spawner, fld::air_finished, 188998, 0.0f);
	// bubble_spawner.owner = self;
	QSETI(bubble_spawner, fld::owner, 189000, G->self);
	// bubble_spawner.bubble_count = num_bubbles;
	QSETF(bubble_spawner, fld::bubble_count, 189002, num_bubbles);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:741
void DeathSound ()
{
	QCPP_ENTERF(2566, 3);
	float rs, t0;
	// if(self.waterlevel == 3)
	if (E(G->self)->waterlevel == 3.0f)
	{
		// DeathBubbles(20);
		qc::DeathBubbles(20.0f);
		// sound(self, CHAN_VOICE, "player/h2odeath.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56814, "player/h2odeath.wav"), 1.0f, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// rs = rint ((random() * 4) + 1);
	t0 = qbi::random() * 4.0f;
	rs = qbi::rint(t0 + 1.0f);
	// if(rs == 1)
	if (rs == 1.0f)
	{
		// self.noise = "player/death1.wav";
		QSETI(G->self, fld::noise, 189024, QSTR(56815, "player/death1.wav"));
	}
	// if(rs == 2)
	if (rs == 2.0f)
	{
		// self.noise = "player/death2.wav";
		QSETI(G->self, fld::noise, 189028, QSTR(56816, "player/death2.wav"));
	}
	// if(rs == 3)
	if (rs == 3.0f)
	{
		// self.noise = "player/death3.wav";
		QSETI(G->self, fld::noise, 189032, QSTR(56817, "player/death3.wav"));
	}
	// if(rs == 4)
	if (rs == 4.0f)
	{
		// self.noise = "player/death4.wav";
		QSETI(G->self, fld::noise, 189036, QSTR(56818, "player/death4.wav"));
	}
	// if(rs == 5)
	if (rs == 5.0f)
	{
		// self.noise = "player/death5.wav";
		QSETI(G->self, fld::noise, 189040, QSTR(56819, "player/death5.wav"));
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NONE);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->cVR_OffHand);
	// return;
	QCPP_LEAVE(); return;
}

// player.qc:770
void PlayerDead ()
{
	QCPP_ENTERF(2567, 5);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 189049, -1.0f);
	// self.deadflag = DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 189051, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:777
glm::vec3 VelocityForDamage (float dm)
{
	QCPP_ENTERF(2568, 2);
	float t3;
	glm::vec3 v, v0;
	// if(vlen(damage_inflictor.velocity)>0)
	t3 = qbi::vlen(E(G->damage_inflictor)->velocity) > 0.0f;
	if (QI(t3))
	{
		// v = 0.2 * damage_inflictor.velocity;
		v = 0.200000003f * E(G->damage_inflictor)->velocity;
		// v = v + (25 * normalize(self.origin-damage_inflictor.origin));
		v0 = 25.0f * qbi::normalize(E(G->self)->origin - E(G->damage_inflictor)->origin);
		v = v + v0;
		// v_z = 100 + 100 * random();
		t3 = 100.0f * qbi::random();
		v.z = 100.0f + t3;
		// v_x = v_x + (50 * crandom());
		t3 = 50.0f * qc::crandom();
		v.x = v.x + t3;
		// v_y = v_y + (50 * crandom());
		t3 = 50.0f * qc::crandom();
		v.y = v.y + t3;
		// else
		// v_x = 100 * crandom();
	}
	else
	{
		v.x = 100.0f * qc::crandom();
		// v_y = 100 * crandom();
		v.y = 100.0f * qc::crandom();
		// v_z = 200 + 100 * random();
		t3 = 100.0f * qbi::random();
		v.z = 200.0f + t3;
		// if(dm > -50)
	}
	if (dm > -50.0f)
	{
		// v = v * 0.7;
		v = v * 0.699999988f;
		// else if(dm > -200)
	}
	else if (dm > -200.0f)
	{
		// v = v * 2;
		v = v * 2.0f;
		// else
		// v = v * 10;
	}
	else
	{
		v = v * 10.0f;
		// if(vr_gib_speed > 0)
	}
	if (G->vr_gib_speed > 0.0f)
	{
		// v = v * vr_gib_speed;
		v = v * G->vr_gib_speed;
	}
	// return v;
	return QRET(v);
}

// player.qc:819
void ThrowGib (int gibname, float dm)
{
	QCPP_ENTERF(2569, 1);
	float t0;
	int new_, t1;
	// if(!VR_Limb_GibsWanted())
	t0 = qc::VR_Limb_GibsWanted();
	if (!QI(t0))
	{
		// return; // VR: its own limbs thrown instead (vr_gib_limbs 2; vr_limbs.qc)
		QCPP_LEAVE(); return;
	}
	// new = spawn();
	new_ = QBUILTINI(qb::spawn);
	// new.origin = self.origin;
	QSETV3(new_, fld::origin, 189103, E(G->self)->origin);
	// setmodel(new, gibname);
	QBUILTIN(qb::setmodel, new_, gibname);
	// setsize(new, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, new_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// new.velocity = VR_Gore_Fling(VelocityForDamage(dm)); // VR: harder with vr_gore 2
	QSETV(OFS_RETURN, qc::VR_Gore_Fling(qc::VelocityForDamage(dm)));
	QSETV3(new_, fld::velocity, 189116, QV(OFS_RETURN));
	// new.movetype = MOVETYPE_BOUNCE;
	QSETF(new_, fld::movetype, 189118, G->MOVETYPE_BOUNCE_);
	// new.solid = SOLID_NOT;
	QSETF(new_, fld::solid, 189120, 0.0f);
	// new.avelocity_x = random()*600;
	t0 = qbi::random() * 600.0f;
	QSETF(new_, fld::avelocity_x, 189124, t0);
	// new.avelocity_y = random()*600;
	t0 = qbi::random() * 600.0f;
	QSETF(new_, fld::avelocity_y, 189128, t0);
	// new.avelocity_z = random()*600;
	t0 = qbi::random() * 600.0f;
	QSETF(new_, fld::avelocity_z, 189132, t0);
	// new.think = SUB_Remove;
	QSETI(new_, fld::think, 189134, G->SUB_Remove);
	// new.ltime = time;
	QSETF(new_, fld::ltime, 189136, G->time);
	// new.nextthink = time + 10 + random()*10;
	t0 = G->time + 10.0f;
	t1 = QI(qbi::random() * 10.0f);
	t0 = t0 + QF(t1);
	QSETF(new_, fld::nextthink, 189142, t0);
	// new.frame = 0;
	QSETF(new_, fld::frame, 189144, 0.0f);
	// new.flags = 0;
	QSETF(new_, fld::flags, 189146, 0.0f);
	// new.stl_notice = STL_NOTICE_BODY; // QVR: monsters seeing it are alerted (vr_stealth.qc)
	QSETF(new_, fld::stl_notice, 189148, G->TRUE_);
	// VR_MakeGibGrabbable(new);
	qc::VR_MakeGibGrabbable(new_);
	// VR_Gib_MakeDestroyable(new, 1);
	qc::VR_Gib_MakeDestroyable(new_, 1.0f);
	// VR_SmallGib_CarryMults(self, new); // VR: it carries this monster's small gib and brain counts (vr_smallgibs.qc)
	qc::VR_SmallGib_CarryMults(G->self, new_);
	// VR_Gore_WatchFling(new); // VR: it may stick to a ceiling or a wall (vr_gore_stick)
	qc::VR_Gore_WatchFling(new_);
	// particle2(self.origin, new.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	QBUILTIN(qb::particle2, E(G->self)->origin, E(new_)->velocity, G->TRUE_, 40.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:853
void HeadThink ()
{
	QCPP_ENTERF(2570, 8);
	float t0;
	// self.nextthink = time + 10;
	QSETF(G->self, fld::nextthink, 189167, G->time + 10.0f);
	// self.think = monster_check_remove_corpse;
	QSETI(G->self, fld::think, 189169, G->monster_check_remove_corpse);
	// if(world.worldtype != 2 && cvar_hget(cvarh_vr_head_flies))
	t0 = E(G->world)->worldtype != 2.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_head_flies);
	}
	if (t0 && F(OFS_RETURN))
	{
		// if(random()<0.1)
		t0 = qbi::random() < 0.100000001f;
		if (QI(t0))
		{
			// sound(self, 6, "misc/flys.wav", 0.7, ATTN_STATIC);
			qc::sound(G->self, 6.0f, QSTR(56820, "misc/flys.wav"), 0.699999988f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self.vr_flies = TRUE; // QVR: it loops; stopped when the head goes (VR_Head_StopFlies, vr_carry.qc)
			QSETF(G->self, fld::vr_flies, 189187, G->TRUE_);
			// dprint("head: flies at "); dprint(vtos(self.origin)); dprint("\n");
			QBUILTIN(qb::dprint, QSTR(56821, "head: flies at "));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// player.qc:871
void ThrowHead (int gibname, float dm)
{
	QCPP_ENTERF(2571, 2);
	float ternary, t0;
	glm::vec3 v0;
	// dprint(sprintf("gibbed: %s (gib speed x%.2f)\n", self.classname, vr_gib_speed > 0 ? vr_gib_speed : 1));
	if (G->vr_gib_speed > 0.0f)
	{
		ternary = G->vr_gib_speed;
	}
	else
	{
		ternary = 1.0f;
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(56822, "gibbed: %s (gib speed x%.2f)\n"), QF(E(G->self)->classname), ternary));
	// VR_Gore_Gibbed(); // VR: blood all round (vr_gore, vr_carry.qc)
	qc::VR_Gore_Gibbed();
	// VR_SmallGib_Gibbed(dm); // VR: and small gibs (vr_smallgibs.qc)
	qc::VR_SmallGib_Gibbed(dm);
	// if(self.vr_ar_type > 0)
	if (E(G->self)->vr_ar_type > 0.0f)
	{
		// VR_AgArmor_Shed(self, dm); // VR: and its armour's plates left, flying off (vr_agarmor.qc; before its limbs go)
		qc::VR_AgArmor_Shed(G->self, dm);
	}
	// VR_Limb_GibAll(dm); // VR: and its own limbs (vr_gib_limbs; vr_limbs.qc)
	qc::VR_Limb_GibAll(dm);
	// setmodel(self, gibname);
	QBUILTIN(qb::setmodel, G->self, gibname);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 189223, 0.0f);
	// self.nextthink = time + 1.5;
	QSETF(G->self, fld::nextthink, 189226, G->time + 1.5f);
	// self.movetype = MOVETYPE_BOUNCE;
	QSETF(G->self, fld::movetype, 189228, G->MOVETYPE_BOUNCE_);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 189230, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 189232, 0.0f);
	// self.view_ofs = '0 0 8';
	QSETV3(G->self, fld::view_ofs, 189234, glm::vec3(0.0f, 0.0f, 8.0f));
	// setsize(self, '-10 -10 0', '10 10 10');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-10.0f, -10.0f, 0.0f), glm::vec3(10.0f, 10.0f, 10.0f));
	// self.velocity = VelocityForDamage(dm);
	QSETV(OFS_RETURN, qc::VelocityForDamage(dm));
	QSETV3(G->self, fld::velocity, 189242, QV(OFS_RETURN));
	// self.origin_z = self.origin_z - 24;
	QSETF(G->self, fld::origin_z, 189246, E(G->self)->origin.z - 24.0f);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 189252, t0);
	// self.avelocity = crandom() * '0 600 0';
	v0 = qc::crandom() * glm::vec3(0.0f, 600.0f, 0.0f);
	QSETV3(G->self, fld::avelocity_x, 189256, v0);
	// self.gorging = TRUE;
	QSETF(G->self, fld::gorging, 189258, G->TRUE_);
	// self.think = HeadThink;
	QSETI(G->self, fld::think, 189260, G->HeadThink);
	// self.vr_corpse = 0; // VR: a head, no longer a corpse (vr_corpse_gib; a gremlin gorged on it)
	QSETF(G->self, fld::vr_corpse, 189262, 0.0f);
	// self.vr_corpse_dying = 0; // (nor a body dying: vr_corpse_dying)
	QSETF(G->self, fld::vr_corpse_dying, 189264, 0.0f);
	// self.vr_corpse_placed = 0; // (nor a mapper's corpse: vr_mg_corpses.qc)
	QSETF(G->self, fld::vr_corpse_placed, 189266, 0.0f);
	// VR_MakeGibGrabbable(self);
	qc::VR_MakeGibGrabbable(G->self);
	// VR_Gib_MakeDestroyable(self, 1.5);
	qc::VR_Gib_MakeDestroyable(G->self, 1.5f);
	// VR_Gore_WatchFling(self); // VR: it may stick to a ceiling or a wall (vr_gore_stick)
	qc::VR_Gore_WatchFling(G->self);
	// particle2(self.origin, self.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	QBUILTIN(qb::particle2, E(G->self)->origin, E(G->self)->velocity, G->TRUE_, 40.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:909
void GibPlayer ()
{
	QCPP_ENTERF(2572, 3);
	int t0;
	// ThrowHead ("progs/h_player.mdl", self.health);
	qc::ThrowHead(QSTR(53722, "progs/h_player.mdl"), E(G->self)->health);
	// ThrowGib("progs/gib1.mdl", self.health);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
	// ThrowGib("progs/gib2.mdl", self.health);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
	// self.deadflag = DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 189293, G->VR_ATT_DAGGER_);
	// if(damage_attacker.classname == "teledeath")
	if (QCPP_SEQ(E(G->damage_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// sound(self, CHAN_VOICE, "player/teledth1.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(damage_attacker.classname == "teledeath2")
	if (QCPP_SEQ(E(G->damage_attacker)->classname, QSTR(56630, "teledeath2")))
	{
		// sound(self, CHAN_VOICE, "player/teledth1.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() < 0.5)
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "player/gib.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56829, "player/gib.wav"), 1.0f, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NONE);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->cVR_OffHand);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:939
void PlayerDie ()
{
	QCPP_ENTERF(2573, 1);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	float i, t0;
	// if(MGH_Active()) self.MGH_killspree=0;
	t0 = qc::MGH_Active() != 0.0f;
	if (QI(t0))
	{
		QSETF(G->self, fld::MGH_killspree, 189335, 0.0f);
	}
	// VR_FlatDual_Die(); // QVR: a flat-screen dual reload under way dropped (its guns where they are: a hand or a holster)
	qc::VR_FlatDual_Die();
	// VR_ItemUtil_EntDelItem(self, IID_INVISIBILITY);
	qc::VR_ItemUtil_EntDelItem(G->self, G->AID_PLASMA_);
	// VR_ItemUtil_EntDelItem(self, IID_INVULNERABILITY);
	qc::VR_ItemUtil_EntDelItem(G->self, G->FL_CLIENT_);
	// VR_ItemUtil_EntDelItem(self, IID_SUIT);
	qc::VR_ItemUtil_EntDelItem(G->self, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// VR_ItemUtil_EntDelItem(self, IID_QUAD);
	qc::VR_ItemUtil_EntDelItem(G->self, G->MOVETYPE_BOUNCE_);
	// self.invisible_finished = 0;    // don't die as eyes
	QSETF(G->self, fld::invisible_finished, 189350, 0.0f);
	// self.invincible_finished = 0;
	QSETF(G->self, fld::invincible_finished, 189352, 0.0f);
	// self.super_damage_finished = 0;
	QSETF(G->self, fld::super_damage_finished, 189354, 0.0f);
	// self.radsuit_finished = 0;
	QSETF(G->self, fld::radsuit_finished, 189356, 0.0f);
	// self.lavasuit_finished = 0;
	QSETF(G->self, fld::lavasuit_finished, 189358, 0.0f);
	// self.wetsuit_finished = 0;
	QSETF(G->self, fld::wetsuit_finished, 189360, 0.0f);
	// self.effects = 0;    // 1998-07-23 Glowing corpse of players which had quad/pentagram until respawn fix by Maddes
	QSETF(G->self, fld::effects, 189362, 0.0f);
	// self.modelindex = modelindex_player;    // don't use eyes
	QSETF(G->self, fld::modelindex, 189364, G->modelindex_player);
	// self.empathy_finished = 0;
	QSETF(G->self, fld::empathy_finished, 189366, 0.0f);
	// self.gravity = 1.0;
	QSETF(G->self, fld::gravity, 189368, 1.0f);
	// self.shield_finished = 0;
	QSETF(G->self, fld::shield_finished, 189370, 0.0f);
	// self.antigrav_finished = 0;
	QSETF(G->self, fld::antigrav_finished, 189372, 0.0f);
	// VR_ItemUtil_EntDelItem(self, IID_EMPATHY_SHIELDS);
	qc::VR_ItemUtil_EntDelItem(G->self, G->IID_EMPATHY_SHIELDS_);
	// if((deathmatch || coop) && !MGH_Active())
	t0 = G->deathmatch || G->coop;
	if (QI(t0))
	{
		t1 = !qc::MGH_Active();
	}
	if (t0 && t1)
	{
		// DropBackpack();
		qc::DropBackpack();
		// TeamDropFlagOfPlayer(self);
		qc::TeamDropFlagOfPlayer(G->self);
		// DropRune();
		qc::DropRune();
		// VR_DeathDrops(self); // every weapon as it was: its flags (the dagger) and its record (vr_wpnholster.qc)
		qc::VR_DeathDrops(G->self);
	}
	// if(self.ctf_killed == 2)
	if (E(G->self)->ctf_killed == 2.0f)
	{
		// self.ctf_killed = 0;
		QSETF(G->self, fld::ctf_killed, 189393, 0.0f);
		// else
		// self.ctf_killed = 1;
	}
	else
	{
		QSETF(G->self, fld::ctf_killed, 189396, 1.0f);
		// self.weaponmodel = "";
	}
	QSETI(G->self, fld::weaponmodel, 189398, QSTR(53425, ""));
	// self.weaponmodel2 = "";
	QSETI(G->self, fld::weaponmodel2, 189400, QSTR(53425, ""));
	// self.view_ofs = '0 0 -8';
	QSETV3(G->self, fld::view_ofs, 189402, glm::vec3(0.0f, 0.0f, -8.0f));
	// self.deadflag = DEAD_DYING;
	QSETF(G->self, fld::deadflag, 189404, G->TRUE_);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 189406, 0.0f);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 189412, t0);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 189414, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 189416, G->SUB_Null);
	// self.think2 = SUB_Null;
	QSETI(G->self, fld::think2, 189418, G->SUB_Null);
	// if(VR_DeathDoll_Make(self))
	t0 = qc::VR_DeathDoll_Make(G->self) != 0.0f;
	if (QI(t0))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 189424, glm::vec3(0.0f, 0.0f, 0.0f));
		// else if(self.velocity_z < 10)
	}
	else if (E(G->self)->velocity.z < 10.0f)
	{
		// self.velocity_z = self.velocity_z + random()*300;
		t0 = E(G->self)->velocity.z;
		t1 = qbi::random() * 300.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::velocity_z, 189434, t0);
	}
	// if(self.health < -40)
	if (E(G->self)->health < -40.0f)
	{
		// GibPlayer();
		qc::GibPlayer();
		// return;
		QCPP_LEAVE(); return;
	}
	// DeathSound();
	qc::DeathSound();
	// self.angles_x = 0;
	QSETF(G->self, fld::angles_x, 189442, 0.0f);
	// self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 189444, 0.0f);
	// if(self.weapon == WID_AXE)
	if (E(G->self)->weapon == 2.0f)
	{
		// player_die_ax1();
		qc::player_die_ax1();
		// return;
		QCPP_LEAVE(); return;
	}
	// i = cvar_hget(cvarh_temp1);
	i = qbi::cvar_hget(G->cvarh_temp1);
	// if(!i)
	if (!QI(i))
	{
		// i = 1 + floor(random()*6);
		i = 1.0f + qbi::floor(qbi::random() * 6.0f);
	}
	// if(i == 1)
	if (i == 1.0f)
	{
		// player_diea1();
		qc::player_diea1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(i == 2)
	if (i == 2.0f)
	{
		// player_dieb1();
		qc::player_dieb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(i == 3)
	if (i == 3.0f)
	{
		// player_diec1();
		qc::player_diec1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(i == 4)
	if (i == 4.0f)
	{
		// player_died1();
		qc::player_died1();
		// };
		QCPP_LEAVE(); return;
	}
	// player_diee1();
	qc::player_diee1();
	// };
	QCPP_LEAVE(); return;
}

// player.qc:1042
void set_suicide_frame ()
{
	QCPP_ENTERF(2574, 3);
	// if(self.model != "progs/player.mdl")
	if (QI(QCPP_SNE(E(G->self)->model, QSTR(55482, "progs/player.mdl"))))
	{
		// return;    // allready gibbed
		QCPP_LEAVE(); return;
	}
	// self.frame = $deatha11;
	QSETF(G->self, fld::frame, 189481, 60.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 189483, 0.0f);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 189485, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.deadflag = DEAD_DEAD;
	QSETF(G->self, fld::deadflag, 189487, G->VR_ATT_DAGGER_);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 189489, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// player.qc:1053
void player_diea1 ()
{
	QCPP_ENTERF(2575, 2);
	// void()    player_diea1    =    [    $deatha1,    player_diea2    ] {};
	QCPP_STATE(50.0f, G->player_diea2);
	QCPP_LEAVE(); return;
}

// player.qc:1054
void player_diea2 ()
{
	QCPP_ENTERF(2576, 2);
	// void()    player_diea2    =    [    $deatha2,    player_diea3    ] {};
	QCPP_STATE(51.0f, G->player_diea3);
	QCPP_LEAVE(); return;
}

// player.qc:1055
void player_diea3 ()
{
	QCPP_ENTERF(2577, 2);
	// void()    player_diea3    =    [    $deatha3,    player_diea4    ] {};
	QCPP_STATE(52.0f, G->player_diea4);
	QCPP_LEAVE(); return;
}

// player.qc:1056
void player_diea4 ()
{
	QCPP_ENTERF(2578, 2);
	// void()    player_diea4    =    [    $deatha4,    player_diea5    ] {};
	QCPP_STATE(53.0f, G->player_diea5);
	QCPP_LEAVE(); return;
}

// player.qc:1057
void player_diea5 ()
{
	QCPP_ENTERF(2579, 2);
	// void()    player_diea5    =    [    $deatha5,    player_diea6    ] {};
	QCPP_STATE(54.0f, G->player_diea6);
	QCPP_LEAVE(); return;
}

// player.qc:1058
void player_diea6 ()
{
	QCPP_ENTERF(2580, 2);
	// void()    player_diea6    =    [    $deatha6,    player_diea7    ] {};
	QCPP_STATE(55.0f, G->player_diea7);
	QCPP_LEAVE(); return;
}

// player.qc:1059
void player_diea7 ()
{
	QCPP_ENTERF(2581, 2);
	// void()    player_diea7    =    [    $deatha7,    player_diea8    ] {};
	QCPP_STATE(56.0f, G->player_diea8);
	QCPP_LEAVE(); return;
}

// player.qc:1060
void player_diea8 ()
{
	QCPP_ENTERF(2582, 2);
	// void()    player_diea8    =    [    $deatha8,    player_diea9    ] {};
	QCPP_STATE(57.0f, G->player_diea9);
	QCPP_LEAVE(); return;
}

// player.qc:1061
void player_diea9 ()
{
	QCPP_ENTERF(2583, 2);
	// void()    player_diea9    =    [    $deatha9,    player_diea10    ] {};
	QCPP_STATE(58.0f, G->player_diea10);
	QCPP_LEAVE(); return;
}

// player.qc:1062
void player_diea10 ()
{
	QCPP_ENTERF(2584, 2);
	// void()    player_diea10    =    [    $deatha10,    player_diea11    ] {};
	QCPP_STATE(59.0f, G->player_diea11);
	QCPP_LEAVE(); return;
}

// player.qc:1063
void player_diea11 ()
{
	QCPP_ENTERF(2585, 2);
	// void()    player_diea11    =    [    $deatha11,    player_diea11 ] {PlayerDead(); };
	QCPP_STATE(60.0f, G->player_diea11);
	QCPP_CALL(189513, 0, qct::PlayerDead);
	QCPP_LEAVE(); return;
}

// player.qc:1065
void player_dieb1 ()
{
	QCPP_ENTERF(2586, 2);
	// void()    player_dieb1    =    [    $deathb1,    player_dieb2    ] {};
	QCPP_STATE(61.0f, G->player_dieb2);
	QCPP_LEAVE(); return;
}

// player.qc:1066
void player_dieb2 ()
{
	QCPP_ENTERF(2587, 2);
	// void()    player_dieb2    =    [    $deathb2,    player_dieb3    ] {};
	QCPP_STATE(62.0f, G->player_dieb3);
	QCPP_LEAVE(); return;
}

// player.qc:1067
void player_dieb3 ()
{
	QCPP_ENTERF(2588, 2);
	// void()    player_dieb3    =    [    $deathb3,    player_dieb4    ] {};
	QCPP_STATE(63.0f, G->player_dieb4);
	QCPP_LEAVE(); return;
}

// player.qc:1068
void player_dieb4 ()
{
	QCPP_ENTERF(2589, 2);
	// void()    player_dieb4    =    [    $deathb4,    player_dieb5    ] {};
	QCPP_STATE(64.0f, G->player_dieb5);
	QCPP_LEAVE(); return;
}

// player.qc:1069
void player_dieb5 ()
{
	QCPP_ENTERF(2590, 2);
	// void()    player_dieb5    =    [    $deathb5,    player_dieb6    ] {};
	QCPP_STATE(65.0f, G->player_dieb6);
	QCPP_LEAVE(); return;
}

// player.qc:1070
void player_dieb6 ()
{
	QCPP_ENTERF(2591, 2);
	// void()    player_dieb6    =    [    $deathb6,    player_dieb7    ] {};
	QCPP_STATE(66.0f, G->player_dieb7);
	QCPP_LEAVE(); return;
}

// player.qc:1071
void player_dieb7 ()
{
	QCPP_ENTERF(2592, 2);
	// void()    player_dieb7    =    [    $deathb7,    player_dieb8    ] {};
	QCPP_STATE(67.0f, G->player_dieb8);
	QCPP_LEAVE(); return;
}

// player.qc:1072
void player_dieb8 ()
{
	QCPP_ENTERF(2593, 2);
	// void()    player_dieb8    =    [    $deathb8,    player_dieb9    ] {};
	QCPP_STATE(68.0f, G->player_dieb9);
	QCPP_LEAVE(); return;
}

// player.qc:1073
void player_dieb9 ()
{
	QCPP_ENTERF(2594, 2);
	// void()    player_dieb9    =    [    $deathb9,    player_dieb9    ] {PlayerDead(); };
	QCPP_STATE(69.0f, G->player_dieb9);
	QCPP_CALL(189532, 0, qct::PlayerDead);
	QCPP_LEAVE(); return;
}

// player.qc:1075
void player_diec1 ()
{
	QCPP_ENTERF(2595, 2);
	// void()    player_diec1    =    [    $deathc1,    player_diec2    ] {};
	QCPP_STATE(70.0f, G->player_diec2);
	QCPP_LEAVE(); return;
}

// player.qc:1076
void player_diec2 ()
{
	QCPP_ENTERF(2596, 2);
	// void()    player_diec2    =    [    $deathc2,    player_diec3    ] {};
	QCPP_STATE(71.0f, G->player_diec3);
	QCPP_LEAVE(); return;
}

// player.qc:1077
void player_diec3 ()
{
	QCPP_ENTERF(2597, 2);
	// void()    player_diec3    =    [    $deathc3,    player_diec4    ] {};
	QCPP_STATE(72.0f, G->player_diec4);
	QCPP_LEAVE(); return;
}

// player.qc:1078
void player_diec4 ()
{
	QCPP_ENTERF(2598, 2);
	// void()    player_diec4    =    [    $deathc4,    player_diec5    ] {};
	QCPP_STATE(73.0f, G->player_diec5);
	QCPP_LEAVE(); return;
}

// player.qc:1079
void player_diec5 ()
{
	QCPP_ENTERF(2599, 2);
	// void()    player_diec5    =    [    $deathc5,    player_diec6    ] {};
	QCPP_STATE(74.0f, G->player_diec6);
	QCPP_LEAVE(); return;
}

// player.qc:1080
void player_diec6 ()
{
	QCPP_ENTERF(2600, 2);
	// void()    player_diec6    =    [    $deathc6,    player_diec7    ] {};
	QCPP_STATE(75.0f, G->player_diec7);
	QCPP_LEAVE(); return;
}

// player.qc:1081
void player_diec7 ()
{
	QCPP_ENTERF(2601, 2);
	// void()    player_diec7    =    [    $deathc7,    player_diec8    ] {};
	QCPP_STATE(76.0f, G->player_diec8);
	QCPP_LEAVE(); return;
}

// player.qc:1082
void player_diec8 ()
{
	QCPP_ENTERF(2602, 2);
	// void()    player_diec8    =    [    $deathc8,    player_diec9    ] {};
	QCPP_STATE(77.0f, G->player_diec9);
	QCPP_LEAVE(); return;
}

// player.qc:1083
void player_diec9 ()
{
	QCPP_ENTERF(2603, 2);
	// void()    player_diec9    =    [    $deathc9,    player_diec10    ] {};
	QCPP_STATE(78.0f, G->player_diec10);
	QCPP_LEAVE(); return;
}

// player.qc:1084
void player_diec10 ()
{
	QCPP_ENTERF(2604, 2);
	// void()    player_diec10    =    [    $deathc10,    player_diec11    ] {};
	QCPP_STATE(79.0f, G->player_diec11);
	QCPP_LEAVE(); return;
}

// player.qc:1085
void player_diec11 ()
{
	QCPP_ENTERF(2605, 2);
	// void()    player_diec11    =    [    $deathc11,    player_diec12    ] {};
	QCPP_STATE(80.0f, G->player_diec12);
	QCPP_LEAVE(); return;
}

// player.qc:1086
void player_diec12 ()
{
	QCPP_ENTERF(2606, 2);
	// void()    player_diec12    =    [    $deathc12,    player_diec13    ] {};
	QCPP_STATE(81.0f, G->player_diec13);
	QCPP_LEAVE(); return;
}

// player.qc:1087
void player_diec13 ()
{
	QCPP_ENTERF(2607, 2);
	// void()    player_diec13    =    [    $deathc13,    player_diec14    ] {};
	QCPP_STATE(82.0f, G->player_diec14);
	QCPP_LEAVE(); return;
}

// player.qc:1088
void player_diec14 ()
{
	QCPP_ENTERF(2608, 2);
	// void()    player_diec14    =    [    $deathc14,    player_diec15    ] {};
	QCPP_STATE(83.0f, G->player_diec15);
	QCPP_LEAVE(); return;
}

// player.qc:1089
void player_diec15 ()
{
	QCPP_ENTERF(2609, 2);
	// void()    player_diec15    =    [    $deathc15,    player_diec15 ] {PlayerDead(); };
	QCPP_STATE(84.0f, G->player_diec15);
	QCPP_CALL(189563, 0, qct::PlayerDead);
	QCPP_LEAVE(); return;
}

// player.qc:1091
void player_died1 ()
{
	QCPP_ENTERF(2610, 2);
	// void()    player_died1    =    [    $deathd1,    player_died2    ] {};
	QCPP_STATE(85.0f, G->player_died2);
	QCPP_LEAVE(); return;
}

// player.qc:1092
void player_died2 ()
{
	QCPP_ENTERF(2611, 2);
	// void()    player_died2    =    [    $deathd2,    player_died3    ] {};
	QCPP_STATE(86.0f, G->player_died3);
	QCPP_LEAVE(); return;
}

// player.qc:1093
void player_died3 ()
{
	QCPP_ENTERF(2612, 2);
	// void()    player_died3    =    [    $deathd3,    player_died4    ] {};
	QCPP_STATE(87.0f, G->player_died4);
	QCPP_LEAVE(); return;
}

// player.qc:1094
void player_died4 ()
{
	QCPP_ENTERF(2613, 2);
	// void()    player_died4    =    [    $deathd4,    player_died5    ] {};
	QCPP_STATE(88.0f, G->player_died5);
	QCPP_LEAVE(); return;
}

// player.qc:1095
void player_died5 ()
{
	QCPP_ENTERF(2614, 2);
	// void()    player_died5    =    [    $deathd5,    player_died6    ] {};
	QCPP_STATE(89.0f, G->player_died6);
	QCPP_LEAVE(); return;
}

// player.qc:1096
void player_died6 ()
{
	QCPP_ENTERF(2615, 2);
	// void()    player_died6    =    [    $deathd6,    player_died7    ] {};
	QCPP_STATE(90.0f, G->player_died7);
	QCPP_LEAVE(); return;
}

// player.qc:1097
void player_died7 ()
{
	QCPP_ENTERF(2616, 2);
	// void()    player_died7    =    [    $deathd7,    player_died8    ] {};
	QCPP_STATE(91.0f, G->player_died8);
	QCPP_LEAVE(); return;
}

// player.qc:1098
void player_died8 ()
{
	QCPP_ENTERF(2617, 2);
	// void()    player_died8    =    [    $deathd8,    player_died9    ] {};
	QCPP_STATE(92.0f, G->player_died9);
	QCPP_LEAVE(); return;
}

// player.qc:1099
void player_died9 ()
{
	QCPP_ENTERF(2618, 2);
	// void()    player_died9    =    [    $deathd9,    player_died9    ] {PlayerDead(); };
	QCPP_STATE(93.0f, G->player_died9);
	QCPP_CALL(189582, 0, qct::PlayerDead);
	QCPP_LEAVE(); return;
}

// player.qc:1101
void player_diee1 ()
{
	QCPP_ENTERF(2619, 2);
	// void()    player_diee1    =    [    $deathe1,    player_diee2    ] {};
	QCPP_STATE(94.0f, G->player_diee2);
	QCPP_LEAVE(); return;
}

// player.qc:1102
void player_diee2 ()
{
	QCPP_ENTERF(2620, 2);
	// void()    player_diee2    =    [    $deathe2,    player_diee3    ] {};
	QCPP_STATE(95.0f, G->player_diee3);
	QCPP_LEAVE(); return;
}

// player.qc:1103
void player_diee3 ()
{
	QCPP_ENTERF(2621, 2);
	// void()    player_diee3    =    [    $deathe3,    player_diee4    ] {};
	QCPP_STATE(96.0f, G->player_diee4);
	QCPP_LEAVE(); return;
}

// player.qc:1104
void player_diee4 ()
{
	QCPP_ENTERF(2622, 2);
	// void()    player_diee4    =    [    $deathe4,    player_diee5    ] {};
	QCPP_STATE(97.0f, G->player_diee5);
	QCPP_LEAVE(); return;
}

// player.qc:1105
void player_diee5 ()
{
	QCPP_ENTERF(2623, 2);
	// void()    player_diee5    =    [    $deathe5,    player_diee6    ] {};
	QCPP_STATE(98.0f, G->player_diee6);
	QCPP_LEAVE(); return;
}

// player.qc:1106
void player_diee6 ()
{
	QCPP_ENTERF(2624, 2);
	// void()    player_diee6    =    [    $deathe6,    player_diee7    ] {};
	QCPP_STATE(99.0f, G->player_diee7);
	QCPP_LEAVE(); return;
}

// player.qc:1107
void player_diee7 ()
{
	QCPP_ENTERF(2625, 2);
	// void()    player_diee7    =    [    $deathe7,    player_diee8    ] {};
	QCPP_STATE(100.0f, G->player_diee8);
	QCPP_LEAVE(); return;
}

// player.qc:1108
void player_diee8 ()
{
	QCPP_ENTERF(2626, 2);
	// void()    player_diee8    =    [    $deathe8,    player_diee9    ] {};
	QCPP_STATE(101.0f, G->player_diee9);
	QCPP_LEAVE(); return;
}

// player.qc:1109
void player_diee9 ()
{
	QCPP_ENTERF(2627, 2);
	// void()    player_diee9    =    [    $deathe9,    player_diee9    ] {PlayerDead(); };
	QCPP_STATE(102.0f, G->player_diee9);
	QCPP_CALL(189601, 0, qct::PlayerDead);
	QCPP_LEAVE(); return;
}

// player.qc:1111
void player_die_ax1 ()
{
	QCPP_ENTERF(2628, 2);
	// void()    player_die_ax1    =    [    $axdeth1,    player_die_ax2    ] {};
	QCPP_STATE(41.0f, G->player_die_ax2);
	QCPP_LEAVE(); return;
}

// player.qc:1112
void player_die_ax2 ()
{
	QCPP_ENTERF(2629, 2);
	// void()    player_die_ax2    =    [    $axdeth2,    player_die_ax3    ] {};
	QCPP_STATE(42.0f, G->player_die_ax3);
	QCPP_LEAVE(); return;
}

// player.qc:1113
void player_die_ax3 ()
{
	QCPP_ENTERF(2630, 2);
	// void()    player_die_ax3    =    [    $axdeth3,    player_die_ax4    ] {};
	QCPP_STATE(43.0f, G->player_die_ax4);
	QCPP_LEAVE(); return;
}

// player.qc:1114
void player_die_ax4 ()
{
	QCPP_ENTERF(2631, 2);
	// void()    player_die_ax4    =    [    $axdeth4,    player_die_ax5    ] {};
	QCPP_STATE(44.0f, G->player_die_ax5);
	QCPP_LEAVE(); return;
}

// player.qc:1115
void player_die_ax5 ()
{
	QCPP_ENTERF(2632, 2);
	// void()    player_die_ax5    =    [    $axdeth5,    player_die_ax6    ] {};
	QCPP_STATE(45.0f, G->player_die_ax6);
	QCPP_LEAVE(); return;
}

// player.qc:1116
void player_die_ax6 ()
{
	QCPP_ENTERF(2633, 2);
	// void()    player_die_ax6    =    [    $axdeth6,    player_die_ax7    ] {};
	QCPP_STATE(46.0f, G->player_die_ax7);
	QCPP_LEAVE(); return;
}

// player.qc:1117
void player_die_ax7 ()
{
	QCPP_ENTERF(2634, 2);
	// void()    player_die_ax7    =    [    $axdeth7,    player_die_ax8    ] {};
	QCPP_STATE(47.0f, G->player_die_ax8);
	QCPP_LEAVE(); return;
}

// player.qc:1118
void player_die_ax8 ()
{
	QCPP_ENTERF(2635, 2);
	// void()    player_die_ax8    =    [    $axdeth8,    player_die_ax9    ] {};
	QCPP_STATE(48.0f, G->player_die_ax9);
	QCPP_LEAVE(); return;
}

// player.qc:1119
void player_die_ax9 ()
{
	QCPP_ENTERF(2636, 2);
	// void()    player_die_ax9    =    [    $axdeth9,    player_die_ax9    ] {PlayerDead(); };
	QCPP_STATE(49.0f, G->player_die_ax9);
	QCPP_CALL(189620, 0, qct::PlayerDead);
	QCPP_LEAVE(); return;
}

// player.qc:1122
void player_touch ()
{
	QCPP_ENTERF(2637, 3);
	float dot, doDamage, t0;
	glm::vec3 vec;
	// if(VR_ItemUtil_EntHasItem(self, IID_SHIELD))
	t0 = qc::VR_ItemUtil_EntHasItem(G->self, G->IID_SHIELD_) != 0.0f;
	if (QI(t0))
	{
		// if(other.classname == "player")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
		{
			// makevectors(self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// vec = normalize(other.origin - self.origin);
			vec = qbi::normalize(E(G->other)->origin - E(G->self)->origin);
			// dot = vec * v_forward;
			dot = qdot(vec, G->v_forward);
			// if(dot < 0.3)
			if (dot < 0.300000012f)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// makevectors(self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// other.velocity = v_forward * 500;
			QSETV3(G->other, fld::velocity, 189644, G->v_forward * 500.0f);
			// other.velocity_z = 250;
			QSETF(G->other, fld::velocity_z, 189646, 250.0f);
			// doDamage = FALSE;
			doDamage = G->cVR_OffHand;
			// if(TeamArmorDam(other, self, self, 15))
			t0 = qc::TeamArmorDam(G->other, G->self, G->self, 15.0f) != 0.0f;
			if (QI(t0))
			{
				// if(self.shield_death_time < time)
				if (E(G->self)->shield_death_time < G->time)
				{
					// doDamage = TRUE;
					doDamage = G->TRUE_;
				}
				// if(self.shield_death_time < time)
			}
			if (E(G->self)->shield_death_time < G->time)
			{
				// sound(self,CHAN_WEAPON,"enforcer/enfstop.wav", 1, ATTN_NORM);
				qc::sound(G->self, G->TRUE_, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->TRUE_);
				// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
				qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
				// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
				qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
				// WriteVec3(MSG_BROADCAST, other.origin);
				QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->other)->origin);
				// WriteByte(MSG_BROADCAST, 230);
				qc::WriteByte(G->cVR_OffHand, 230.0f);
				// WriteByte(MSG_BROADCAST, 5);
				qc::WriteByte(G->cVR_OffHand, 5.0f);
				// shield_spawn (self, v_forward);
				qc::shield_spawn(G->self, G->v_forward);
			}
			// if(doDamage)
			if (doDamage != 0.0f)
			{
				// T_Damage(other, self.shield_entity, self.shield_entity, 15);
				qc::T_Damage(G->other, QI(QF(E(G->self)->shield_entity)), QI(QF(E(G->self)->shield_entity)), 15.0f);
			}
			// };
		}
	}
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void player_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::player_stand1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_run ()
{
	float *const qg = qcvm->globals;
	qc::player_run (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_run_no_arg ()
{
	float *const qg = qcvm->globals;
	qc::player_run_no_arg ();
	QCPP_DONEG();
}
void doThinkArgFn ()
{
	float *const qg = qcvm->globals;
	qc::doThinkArgFn ();
	QCPP_DONEG();
}
void doThink2ArgFn ()
{
	float *const qg = qcvm->globals;
	qc::doThink2ArgFn ();
	QCPP_DONEG();
}
void setThink ()
{
	float *const qg = qcvm->globals;
	qc::setThink (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void setThinkWithArg ()
{
	float *const qg = qcvm->globals;
	qc::setThinkWithArg (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void setThink2 ()
{
	float *const qg = qcvm->globals;
	qc::setThink2 (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void setThink2WithArg ()
{
	float *const qg = qcvm->globals;
	qc::setThink2WithArg (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void setHandThinkWithArg ()
{
	float *const qg = qcvm->globals;
	qc::setHandThinkWithArg (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void setHandThink ()
{
	float *const qg = qcvm->globals;
	qc::setHandThink (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void player_shot_pace ()
{
	float *const qg = qcvm->globals;
	qc::player_shot_pace (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_shot1 ()
{
	float *const qg = qcvm->globals;
	qc::player_shot1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_shot2 ()
{
	float *const qg = qcvm->globals;
	qc::player_shot2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_shot3 ()
{
	float *const qg = qcvm->globals;
	qc::player_shot3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_shot4 ()
{
	float *const qg = qcvm->globals;
	qc::player_shot4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_shot5 ()
{
	float *const qg = qcvm->globals;
	qc::player_shot5 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_shot6 ()
{
	float *const qg = qcvm->globals;
	qc::player_shot6 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axe1 ()
{
	float *const qg = qcvm->globals;
	qc::player_axe1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axe2 ()
{
	float *const qg = qcvm->globals;
	qc::player_axe2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axe3 ()
{
	float *const qg = qcvm->globals;
	qc::player_axe3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axe4 ()
{
	float *const qg = qcvm->globals;
	qc::player_axe4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axeb1 ()
{
	float *const qg = qcvm->globals;
	qc::player_axeb1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axeb2 ()
{
	float *const qg = qcvm->globals;
	qc::player_axeb2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axeb3 ()
{
	float *const qg = qcvm->globals;
	qc::player_axeb3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axeb4 ()
{
	float *const qg = qcvm->globals;
	qc::player_axeb4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axec1 ()
{
	float *const qg = qcvm->globals;
	qc::player_axec1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axec2 ()
{
	float *const qg = qcvm->globals;
	qc::player_axec2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axec3 ()
{
	float *const qg = qcvm->globals;
	qc::player_axec3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axec4 ()
{
	float *const qg = qcvm->globals;
	qc::player_axec4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axed1 ()
{
	float *const qg = qcvm->globals;
	qc::player_axed1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axed2 ()
{
	float *const qg = qcvm->globals;
	qc::player_axed2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axed3 ()
{
	float *const qg = qcvm->globals;
	qc::player_axed3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_axed4 ()
{
	float *const qg = qcvm->globals;
	qc::player_axed4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_grapple1 ()
{
	float *const qg = qcvm->globals;
	qc::player_grapple1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_grapple2 ()
{
	float *const qg = qcvm->globals;
	qc::player_grapple2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_grapple3 ()
{
	float *const qg = qcvm->globals;
	qc::player_grapple3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_grapple4 ()
{
	float *const qg = qcvm->globals;
	qc::player_grapple4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_grapple5 ()
{
	float *const qg = qcvm->globals;
	qc::player_grapple5 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_nail_BaseImpl ()
{
	float *const qg = qcvm->globals;
	qc::player_nail_BaseImpl (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), F(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void player_nail_Impl ()
{
	float *const qg = qcvm->globals;
	qc::player_nail_Impl (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void player_nail1 ()
{
	float *const qg = qcvm->globals;
	qc::player_nail1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_nail2 ()
{
	float *const qg = qcvm->globals;
	qc::player_nail2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_lava_nail_Impl ()
{
	float *const qg = qcvm->globals;
	qc::player_lava_nail_Impl (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void player_lava_nail1 ()
{
	float *const qg = qcvm->globals;
	qc::player_lava_nail1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_lava_nail2 ()
{
	float *const qg = qcvm->globals;
	qc::player_lava_nail2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_light_Impl ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::player_light_Impl (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void player_light1 ()
{
	float *const qg = qcvm->globals;
	qc::player_light1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_light2 ()
{
	float *const qg = qcvm->globals;
	qc::player_light2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_hammer1 ()
{
	float *const qg = qcvm->globals;
	qc::player_hammer1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_hammer2 ()
{
	float *const qg = qcvm->globals;
	qc::player_hammer2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_hammer3 ()
{
	float *const qg = qcvm->globals;
	qc::player_hammer3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_hammer4 ()
{
	float *const qg = qcvm->globals;
	qc::player_hammer4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_hammer5 ()
{
	float *const qg = qcvm->globals;
	qc::player_hammer5 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_hammer6 ()
{
	float *const qg = qcvm->globals;
	qc::player_hammer6 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_mjolnir1 ()
{
	float *const qg = qcvm->globals;
	qc::player_mjolnir1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_mjolnir2 ()
{
	float *const qg = qcvm->globals;
	qc::player_mjolnir2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_mjolnir3 ()
{
	float *const qg = qcvm->globals;
	qc::player_mjolnir3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_mjolnir4 ()
{
	float *const qg = qcvm->globals;
	qc::player_mjolnir4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_mjolnir5 ()
{
	float *const qg = qcvm->globals;
	qc::player_mjolnir5 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_mjolnir6 ()
{
	float *const qg = qcvm->globals;
	qc::player_mjolnir6 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_laser_Impl ()
{
	float *const qg = qcvm->globals;
	qc::player_laser_Impl (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void player_laser1 ()
{
	float *const qg = qcvm->globals;
	qc::player_laser1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_laser2 ()
{
	float *const qg = qcvm->globals;
	qc::player_laser2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_laser3 ()
{
	float *const qg = qcvm->globals;
	qc::player_laser3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_laser4 ()
{
	float *const qg = qcvm->globals;
	qc::player_laser4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_rocket1 ()
{
	float *const qg = qcvm->globals;
	qc::player_rocket1 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_rocket2 ()
{
	float *const qg = qcvm->globals;
	qc::player_rocket2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_rocket3 ()
{
	float *const qg = qcvm->globals;
	qc::player_rocket3 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_rocket4 ()
{
	float *const qg = qcvm->globals;
	qc::player_rocket4 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_rocket5 ()
{
	float *const qg = qcvm->globals;
	qc::player_rocket5 (F(OFS_PARM0));
	QCPP_DONEG();
}
void player_rocket6 ()
{
	float *const qg = qcvm->globals;
	qc::player_rocket6 (F(OFS_PARM0));
	QCPP_DONEG();
}
void PainSound ()
{
	float *const qg = qcvm->globals;
	qc::PainSound ();
	QCPP_DONEG();
}
void player_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::player_pain1 ();
	QCPP_DONEG();
}
void player_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::player_pain2 ();
	QCPP_DONEG();
}
void player_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::player_pain3 ();
	QCPP_DONEG();
}
void player_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::player_pain4 ();
	QCPP_DONEG();
}
void player_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::player_pain5 ();
	QCPP_DONEG();
}
void player_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::player_pain6 ();
	QCPP_DONEG();
}
void player_axpain1 ()
{
	float *const qg = qcvm->globals;
	qc::player_axpain1 ();
	QCPP_DONEG();
}
void player_axpain2 ()
{
	float *const qg = qcvm->globals;
	qc::player_axpain2 ();
	QCPP_DONEG();
}
void player_axpain3 ()
{
	float *const qg = qcvm->globals;
	qc::player_axpain3 ();
	QCPP_DONEG();
}
void player_axpain4 ()
{
	float *const qg = qcvm->globals;
	qc::player_axpain4 ();
	QCPP_DONEG();
}
void player_axpain5 ()
{
	float *const qg = qcvm->globals;
	qc::player_axpain5 ();
	QCPP_DONEG();
}
void player_axpain6 ()
{
	float *const qg = qcvm->globals;
	qc::player_axpain6 ();
	QCPP_DONEG();
}
void player_pain ()
{
	float *const qg = qcvm->globals;
	qc::player_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void DeathBubblesSpawn ()
{
	float *const qg = qcvm->globals;
	qc::DeathBubblesSpawn ();
	QCPP_DONEG();
}
void DeathBubbles ()
{
	float *const qg = qcvm->globals;
	qc::DeathBubbles (F(OFS_PARM0));
	QCPP_DONEG();
}
void DeathSound ()
{
	float *const qg = qcvm->globals;
	qc::DeathSound ();
	QCPP_DONEG();
}
void PlayerDead ()
{
	float *const qg = qcvm->globals;
	qc::PlayerDead ();
	QCPP_DONEG();
}
void VelocityForDamage ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VelocityForDamage (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ThrowGib ()
{
	float *const qg = qcvm->globals;
	qc::ThrowGib (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void HeadThink ()
{
	float *const qg = qcvm->globals;
	qc::HeadThink ();
	QCPP_DONEG();
}
void ThrowHead ()
{
	float *const qg = qcvm->globals;
	qc::ThrowHead (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void GibPlayer ()
{
	float *const qg = qcvm->globals;
	qc::GibPlayer ();
	QCPP_DONEG();
}
void PlayerDie ()
{
	float *const qg = qcvm->globals;
	qc::PlayerDie ();
	QCPP_DONEG();
}
void set_suicide_frame ()
{
	float *const qg = qcvm->globals;
	qc::set_suicide_frame ();
	QCPP_DONEG();
}
void player_diea1 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea1 ();
	QCPP_DONEG();
}
void player_diea2 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea2 ();
	QCPP_DONEG();
}
void player_diea3 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea3 ();
	QCPP_DONEG();
}
void player_diea4 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea4 ();
	QCPP_DONEG();
}
void player_diea5 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea5 ();
	QCPP_DONEG();
}
void player_diea6 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea6 ();
	QCPP_DONEG();
}
void player_diea7 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea7 ();
	QCPP_DONEG();
}
void player_diea8 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea8 ();
	QCPP_DONEG();
}
void player_diea9 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea9 ();
	QCPP_DONEG();
}
void player_diea10 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea10 ();
	QCPP_DONEG();
}
void player_diea11 ()
{
	float *const qg = qcvm->globals;
	qc::player_diea11 ();
	QCPP_DONEG();
}
void player_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb1 ();
	QCPP_DONEG();
}
void player_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb2 ();
	QCPP_DONEG();
}
void player_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb3 ();
	QCPP_DONEG();
}
void player_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb4 ();
	QCPP_DONEG();
}
void player_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb5 ();
	QCPP_DONEG();
}
void player_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb6 ();
	QCPP_DONEG();
}
void player_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb7 ();
	QCPP_DONEG();
}
void player_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb8 ();
	QCPP_DONEG();
}
void player_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::player_dieb9 ();
	QCPP_DONEG();
}
void player_diec1 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec1 ();
	QCPP_DONEG();
}
void player_diec2 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec2 ();
	QCPP_DONEG();
}
void player_diec3 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec3 ();
	QCPP_DONEG();
}
void player_diec4 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec4 ();
	QCPP_DONEG();
}
void player_diec5 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec5 ();
	QCPP_DONEG();
}
void player_diec6 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec6 ();
	QCPP_DONEG();
}
void player_diec7 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec7 ();
	QCPP_DONEG();
}
void player_diec8 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec8 ();
	QCPP_DONEG();
}
void player_diec9 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec9 ();
	QCPP_DONEG();
}
void player_diec10 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec10 ();
	QCPP_DONEG();
}
void player_diec11 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec11 ();
	QCPP_DONEG();
}
void player_diec12 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec12 ();
	QCPP_DONEG();
}
void player_diec13 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec13 ();
	QCPP_DONEG();
}
void player_diec14 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec14 ();
	QCPP_DONEG();
}
void player_diec15 ()
{
	float *const qg = qcvm->globals;
	qc::player_diec15 ();
	QCPP_DONEG();
}
void player_died1 ()
{
	float *const qg = qcvm->globals;
	qc::player_died1 ();
	QCPP_DONEG();
}
void player_died2 ()
{
	float *const qg = qcvm->globals;
	qc::player_died2 ();
	QCPP_DONEG();
}
void player_died3 ()
{
	float *const qg = qcvm->globals;
	qc::player_died3 ();
	QCPP_DONEG();
}
void player_died4 ()
{
	float *const qg = qcvm->globals;
	qc::player_died4 ();
	QCPP_DONEG();
}
void player_died5 ()
{
	float *const qg = qcvm->globals;
	qc::player_died5 ();
	QCPP_DONEG();
}
void player_died6 ()
{
	float *const qg = qcvm->globals;
	qc::player_died6 ();
	QCPP_DONEG();
}
void player_died7 ()
{
	float *const qg = qcvm->globals;
	qc::player_died7 ();
	QCPP_DONEG();
}
void player_died8 ()
{
	float *const qg = qcvm->globals;
	qc::player_died8 ();
	QCPP_DONEG();
}
void player_died9 ()
{
	float *const qg = qcvm->globals;
	qc::player_died9 ();
	QCPP_DONEG();
}
void player_diee1 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee1 ();
	QCPP_DONEG();
}
void player_diee2 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee2 ();
	QCPP_DONEG();
}
void player_diee3 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee3 ();
	QCPP_DONEG();
}
void player_diee4 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee4 ();
	QCPP_DONEG();
}
void player_diee5 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee5 ();
	QCPP_DONEG();
}
void player_diee6 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee6 ();
	QCPP_DONEG();
}
void player_diee7 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee7 ();
	QCPP_DONEG();
}
void player_diee8 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee8 ();
	QCPP_DONEG();
}
void player_diee9 ()
{
	float *const qg = qcvm->globals;
	qc::player_diee9 ();
	QCPP_DONEG();
}
void player_die_ax1 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax1 ();
	QCPP_DONEG();
}
void player_die_ax2 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax2 ();
	QCPP_DONEG();
}
void player_die_ax3 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax3 ();
	QCPP_DONEG();
}
void player_die_ax4 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax4 ();
	QCPP_DONEG();
}
void player_die_ax5 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax5 ();
	QCPP_DONEG();
}
void player_die_ax6 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax6 ();
	QCPP_DONEG();
}
void player_die_ax7 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax7 ();
	QCPP_DONEG();
}
void player_die_ax8 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax8 ();
	QCPP_DONEG();
}
void player_die_ax9 ()
{
	float *const qg = qcvm->globals;
	qc::player_die_ax9 ();
	QCPP_DONEG();
}
void player_touch ()
{
	float *const qg = qcvm->globals;
	qc::player_touch ();
	QCPP_DONEG();
}
} // namespace qct
