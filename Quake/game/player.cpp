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
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/player.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_gibblast.h"
#include "vr/vr_shared_world.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int avelocity_x = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int origin_z = 12;
constexpr int velocity_z = 18;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int player_stand1 = 2478;
constexpr int player_run = 2479;
constexpr int player_run_no_arg = 2480;
constexpr int doThinkArgFn = 2481;
constexpr int doThink2ArgFn = 2482;
constexpr int setThink = 2483;
constexpr int setThinkWithArg = 2484;
constexpr int setThink2 = 2485;
constexpr int setThink2WithArg = 2486;
constexpr int setHandThinkWithArg = 2487;
constexpr int setHandThink = 2488;
constexpr int player_shot_pace = 2489;
constexpr int player_shot1 = 2490;
constexpr int player_shot2 = 2491;
constexpr int player_shot3 = 2492;
constexpr int player_shot4 = 2493;
constexpr int player_shot5 = 2494;
constexpr int player_shot6 = 2495;
constexpr int player_axe1 = 2496;
constexpr int player_axe2 = 2497;
constexpr int player_axe3 = 2498;
constexpr int player_axe4 = 2499;
constexpr int player_axeb1 = 2500;
constexpr int player_axeb2 = 2501;
constexpr int player_axeb3 = 2502;
constexpr int player_axeb4 = 2503;
constexpr int player_axec1 = 2504;
constexpr int player_axec2 = 2505;
constexpr int player_axec3 = 2506;
constexpr int player_axec4 = 2507;
constexpr int player_axed1 = 2508;
constexpr int player_axed2 = 2509;
constexpr int player_axed3 = 2510;
constexpr int player_axed4 = 2511;
constexpr int player_grapple1 = 2512;
constexpr int player_grapple2 = 2513;
constexpr int player_grapple3 = 2514;
constexpr int player_grapple4 = 2515;
constexpr int player_grapple5 = 2516;
constexpr int player_nail_BaseImpl = 2517;
constexpr int player_nail_Impl = 2518;
constexpr int player_nail1 = 2519;
constexpr int player_nail2 = 2520;
constexpr int player_lava_nail_Impl = 2521;
constexpr int player_lava_nail1 = 2522;
constexpr int player_lava_nail2 = 2523;
constexpr int player_light_Impl = 2524;
constexpr int player_light1 = 2525;
constexpr int player_light2 = 2526;
constexpr int player_hammer1 = 2527;
constexpr int player_hammer2 = 2528;
constexpr int player_hammer3 = 2529;
constexpr int player_hammer4 = 2530;
constexpr int player_hammer5 = 2531;
constexpr int player_hammer6 = 2532;
constexpr int player_mjolnir1 = 2533;
constexpr int player_mjolnir2 = 2534;
constexpr int player_mjolnir3 = 2535;
constexpr int player_mjolnir4 = 2536;
constexpr int player_mjolnir5 = 2537;
constexpr int player_mjolnir6 = 2538;
constexpr int player_laser_Impl = 2539;
constexpr int player_laser1 = 2540;
constexpr int player_laser2 = 2541;
constexpr int player_laser3 = 2542;
constexpr int player_laser4 = 2543;
constexpr int player_rocket1 = 2544;
constexpr int player_rocket2 = 2545;
constexpr int player_rocket3 = 2546;
constexpr int player_rocket4 = 2547;
constexpr int player_rocket5 = 2548;
constexpr int player_rocket6 = 2549;
constexpr int PainSound = 2550;
constexpr int player_pain1 = 2551;
constexpr int player_pain2 = 2552;
constexpr int player_pain3 = 2553;
constexpr int player_pain4 = 2554;
constexpr int player_pain5 = 2555;
constexpr int player_pain6 = 2556;
constexpr int player_axpain1 = 2557;
constexpr int player_axpain2 = 2558;
constexpr int player_axpain3 = 2559;
constexpr int player_axpain4 = 2560;
constexpr int player_axpain5 = 2561;
constexpr int player_axpain6 = 2562;
constexpr int player_pain = 2563;
constexpr int DeathBubblesSpawn = 2564;
constexpr int DeathBubbles = 2565;
constexpr int DeathSound = 2566;
constexpr int PlayerDead = 2567;
constexpr int VelocityForDamage = 2568;
constexpr int ThrowGib = 2569;
constexpr int HeadThink = 2570;
constexpr int ThrowHead = 2571;
constexpr int GibPlayer = 2572;
constexpr int PlayerDie = 2573;
constexpr int set_suicide_frame = 2574;
constexpr int player_diea1 = 2575;
constexpr int player_diea2 = 2576;
constexpr int player_diea3 = 2577;
constexpr int player_diea4 = 2578;
constexpr int player_diea5 = 2579;
constexpr int player_diea6 = 2580;
constexpr int player_diea7 = 2581;
constexpr int player_diea8 = 2582;
constexpr int player_diea9 = 2583;
constexpr int player_diea10 = 2584;
constexpr int player_diea11 = 2585;
constexpr int player_dieb1 = 2586;
constexpr int player_dieb2 = 2587;
constexpr int player_dieb3 = 2588;
constexpr int player_dieb4 = 2589;
constexpr int player_dieb5 = 2590;
constexpr int player_dieb6 = 2591;
constexpr int player_dieb7 = 2592;
constexpr int player_dieb8 = 2593;
constexpr int player_dieb9 = 2594;
constexpr int player_diec1 = 2595;
constexpr int player_diec2 = 2596;
constexpr int player_diec3 = 2597;
constexpr int player_diec4 = 2598;
constexpr int player_diec5 = 2599;
constexpr int player_diec6 = 2600;
constexpr int player_diec7 = 2601;
constexpr int player_diec8 = 2602;
constexpr int player_diec9 = 2603;
constexpr int player_diec10 = 2604;
constexpr int player_diec11 = 2605;
constexpr int player_diec12 = 2606;
constexpr int player_diec13 = 2607;
constexpr int player_diec14 = 2608;
constexpr int player_diec15 = 2609;
constexpr int player_died1 = 2610;
constexpr int player_died2 = 2611;
constexpr int player_died3 = 2612;
constexpr int player_died4 = 2613;
constexpr int player_died5 = 2614;
constexpr int player_died6 = 2615;
constexpr int player_died7 = 2616;
constexpr int player_died8 = 2617;
constexpr int player_died9 = 2618;
constexpr int player_diee1 = 2619;
constexpr int player_diee2 = 2620;
constexpr int player_diee3 = 2621;
constexpr int player_diee4 = 2622;
constexpr int player_diee5 = 2623;
constexpr int player_diee6 = 2624;
constexpr int player_diee7 = 2625;
constexpr int player_diee8 = 2626;
constexpr int player_diee9 = 2627;
constexpr int player_die_ax1 = 2628;
constexpr int player_die_ax2 = 2629;
constexpr int player_die_ax3 = 2630;
constexpr int player_die_ax4 = 2631;
constexpr int player_die_ax5 = 2632;
constexpr int player_die_ax6 = 2633;
constexpr int player_die_ax7 = 2634;
constexpr int player_die_ax8 = 2635;
constexpr int player_die_ax9 = 2636;
constexpr int player_touch = 2637;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bubble {56743}; // "bubble"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm gibbed_s_gib_speed_x_2f {56822}; // "gibbed: %s (gib speed x%.2f)\n"
constexpr game::StrImm head_flies_at {56821}; // "head: flies at "
constexpr game::StrImm misc_flys_wav {56820}; // "misc/flys.wav"
constexpr game::StrImm misc_foot1_wav {56775}; // "misc/foot1.wav"
constexpr game::StrImm misc_foot2_wav {56777}; // "misc/foot2.wav"
constexpr game::StrImm misc_foot3_wav {56779}; // "misc/foot3.wav"
constexpr game::StrImm misc_foot4_wav {56781}; // "misc/foot4.wav"
constexpr game::StrImm misc_foot5_wav {56782}; // "misc/foot5.wav"
constexpr game::StrImm misc_foot6_wav {56783}; // "misc/foot6.wav"
constexpr game::StrImm misc_foot7_wav {56784}; // "misc/foot7.wav"
constexpr game::StrImm nailside_hand_g_frame_g_ox {56795}; // "nailside hand %g frame %g ox %g\n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_death1_wav {56815}; // "player/death1.wav"
constexpr game::StrImm player_death2_wav {56816}; // "player/death2.wav"
constexpr game::StrImm player_death3_wav {56817}; // "player/death3.wav"
constexpr game::StrImm player_death4_wav {56818}; // "player/death4.wav"
constexpr game::StrImm player_death5_wav {56819}; // "player/death5.wav"
constexpr game::StrImm player_drown1_wav {56801}; // "player/drown1.wav"
constexpr game::StrImm player_drown2_wav {56802}; // "player/drown2.wav"
constexpr game::StrImm player_gib_wav {56829}; // "player/gib.wav"
constexpr game::StrImm player_h2odeath_wav {56814}; // "player/h2odeath.wav"
constexpr game::StrImm player_lburn1_wav {56803}; // "player/lburn1.wav"
constexpr game::StrImm player_lburn2_wav {56804}; // "player/lburn2.wav"
constexpr game::StrImm player_pain1_wav {56805}; // "player/pain1.wav"
constexpr game::StrImm player_pain2_wav {56806}; // "player/pain2.wav"
constexpr game::StrImm player_pain3_wav {56807}; // "player/pain3.wav"
constexpr game::StrImm player_pain4_wav {56808}; // "player/pain4.wav"
constexpr game::StrImm player_pain5_wav {56809}; // "player/pain5.wav"
constexpr game::StrImm player_pain6_wav {56810}; // "player/pain6.wav"
constexpr game::StrImm player_teledth1_wav {56800}; // "player/teledth1.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// player.qc:88
void player_stand1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_stand1);
	float t0;
	// setHandThinkWithArg(xHand, $axstnd1, player_stand1);
	qc::setHandThinkWithArg (self, xHand, 17.0f, G->player_stand1);
	// if(self.velocity_x || self.velocity_y)
	t0 = self->velocity.x;
	if (t0 || self->velocity.y)
	{
		// self.walkframe = 0;
		self.set (&qfields::walkframe, 0.0f);
		// player_run(xHand);
		qc::player_run (self, xHand);
		// return;
		return;
	}
	// if(self.weapon == WID_AXE)
	if (self->weapon == 2.0f)
	{
		// if(self.walkframe >= 12) { self.walkframe = 0; }
		if (self->walkframe >= 12.0f)
		{
			self.set (&qfields::walkframe, 0.0f);
		}
		// self.frame = $axstnd1 + self.walkframe;
		self.set (&qfields::frame, 17.0f + self->walkframe);
		// else
		// if(self.walkframe >= 5) { self.walkframe = 0; }
	}
	else
	{
		if (self->walkframe >= 5.0f)
		{
			self.set (&qfields::walkframe, 0.0f);
		}
		// self.frame = $stand1 + self.walkframe;
		self.set (&qfields::frame, 12.0f + self->walkframe);
		// self.walkframe = self.walkframe + 1;
	}
	self.set (&qfields::walkframe, self->walkframe + 1.0f);
	// };
}

// player.qc:113
void player_run (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_run);
	float w, r, t4, t5;
	// float w = VRGetWeapon(xHand);
	w = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// if(w != WID_NAILPISTOL && w != WID_REVOLVER && w != WID_CHAINSAW)
	t4 = (w != 29.0f) && (w != 31.0f);
	t5 = w != 14.0f;
	if (t4 && t5)
	{
		// VRSetWeaponFrame(xHand, 0);
		qc::VRSetWeaponFrame (self, xHand, 0.0f);
	}
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// setHandThinkWithArg(xHand, $rockrun1, player_run);
	qc::setHandThinkWithArg (self, xHand, 6.0f, G->player_run);
	// if(!self.velocity_x && !self.velocity_y)
	t4 = !self->velocity.x;
	if (QI (t4))
	{
		t5 = !self->velocity.y;
	}
	if (t4 && t5)
	{
		// self.walkframe=0;
		self.set (&qfields::walkframe, 0.0f);
		// player_stand1(xHand);
		qc::player_stand1 (self, xHand);
		// return;
		return;
	}
	// if(self.weapon == WID_AXE)
	if (self->weapon == 2.0f)
	{
		// if(self.walkframe == 6) { self.walkframe = 0; }
		if (self->walkframe == 6.0f)
		{
			self.set (&qfields::walkframe, 0.0f);
		}
		// self.frame = $axrun1 + self.walkframe;
		self.set (&qfields::frame, self->walkframe);
		// else
		// if(self.walkframe == 6) { self.walkframe = 0; }
	}
	else
	{
		if (self->walkframe == 6.0f)
		{
			self.set (&qfields::walkframe, 0.0f);
		}
		// self.frame = self.frame + self.walkframe;
		t4 = self->frame + self->walkframe;
		self.set (&qfields::frame, t4);
		// if(footsteps == 1)
	}
	if (G->footsteps == 1.0f)
	{
		// if(self.waterlevel >= 2)
		if (self->waterlevel >= 2.0f)
		{
			// self.spawnsilent = 0;
			self.set (&qfields::spawnsilent, 0.0f);
			// self.old_velocity = self.origin;
			self.set (&qfields::old_velocity, self->origin);
			// else
			// self.spawnsilent = self.spawnsilent + vlen(self.origin - self.old_velocity);
		}
		else
		{
			t4 = self->spawnsilent;
			t4 = t4 + qbi::vlen (self->origin - self->old_velocity);
			self.set (&qfields::spawnsilent, t4);
			// self.old_velocity = self.origin;
			self.set (&qfields::old_velocity, self->origin);
			// if(self.flags & FL_ONGROUND)
			if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// if(self.spawnsilent > 95)
				if (self->spawnsilent > 95.0f)
				{
					// if(self.spawnsilent > 190)
					if (self->spawnsilent > 190.0f)
					{
						// self.spawnsilent = 0;
						self.set (&qfields::spawnsilent, 0.0f);
						// else
						// self.spawnsilent = 0.5*(self.spawnsilent - 95);
					}
					else
					{
						self.set (&qfields::spawnsilent, 0.5f * (self->spawnsilent - 95.0f));
						// if(!playerstepsilent(self))
					}
					t4 = bi::playerstepsilent (self);
					if (!QI (t4))
					{
						// r = random();
						r = qbi::random ();
						// if(r < 0.14)
						if (r < 0.140000001f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot1.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot1_wav, 0.5f, G->TRUE_);
							// else if(r < 0.29)
						}
						else if (r < 0.289999992f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot2.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot2_wav, 0.5f, G->TRUE_);
							// else if(r < 0.43)
						}
						else if (r < 0.430000007f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot3.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot3_wav, 0.5f, G->TRUE_);
							// else if(r < 0.58)
						}
						else if (r < 0.579999983f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot4.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot4_wav, 0.5f, G->TRUE_);
							// else if(r < 0.72)
						}
						else if (r < 0.720000029f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot5.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot5_wav, 0.5f, G->TRUE_);
							// else if(r < 0.86)
						}
						else if (r < 0.860000014f)
						{
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot6.wav", 0.5, ATTN_NORM);
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot6_wav, 0.5f, G->TRUE_);
							// else
							// VR_SoundVaried(self, CHAN_AUTO, "misc/foot7.wav", 0.5, ATTN_NORM);
						}
						else
						{
							qc::VR_SoundVaried (self, G->cVR_OffHand, qstr::misc_foot7_wav, 0.5f, G->TRUE_);
							// self.walkframe = self.walkframe + 1;
						}
					}
				}
			}
		}
	}
	self.set (&qfields::walkframe, self->walkframe + 1.0f);
	// };
}

// player.qc:200
void player_run_no_arg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_run_no_arg);
	// player_run(cVR_MainHand);
	qc::player_run (self, G->TRUE_);
	// };
}

// player.qc:210
void doThinkArgFn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::doThinkArgFn);
	// VR_PropFire_Think(self.thinkArg, self.thinkArgFn);
	qc::VR_PropFire_Think (E (G->self)->thinkArg, game::Fn (QI (E (G->self)->thinkArgFn.bits ())));
	// }
}

// player.qc:215
void doThink2ArgFn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::doThink2ArgFn);
	// VR_PropFire_Think(self.think2Arg, self.think2ArgFn);
	qc::VR_PropFire_Think (E (G->self)->think2Arg, game::Fn (QI (E (G->self)->think2ArgFn.bits ())));
	// }
}

// player.qc:221
void setThink (Ent self, float xFrame, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setThink);
	// self.frame = xFrame;
	self.set (&qfields::frame, xFrame);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = xFn;
	self.set (&qfields::think, xFn);
	// }
}

// player.qc:228
void setThinkWithArg (Ent self, float xArg, float xFrame, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setThinkWithArg);
	// self.thinkArg = xArg;
	self.set (&qfields::thinkArg, xArg);
	// self.thinkArgFn = xFn;
	self.set (&qfields::thinkArgFn, xFn);
	// setThink(xFrame, doThinkArgFn);
	qc::setThink (self, xFrame, G->doThinkArgFn);
	// }
}

// player.qc:236
void setThink2 (Ent self, float xFrame, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setThink2);
	// self.frame = xFrame;
	self.set (&qfields::frame, xFrame);
	// self.nextthink2 = time + 0.1;
	self.set (&qfields::nextthink2, G->time + 0.100000001f);
	// self.think2 = xFn;
	self.set (&qfields::think2, xFn);
	// }
}

// player.qc:243
void setThink2WithArg (Ent self, float xArg, float xFrame, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setThink2WithArg);
	// self.think2Arg = xArg;
	self.set (&qfields::think2Arg, xArg);
	// self.think2ArgFn = xFn;
	self.set (&qfields::think2ArgFn, xFn);
	// setThink2(xFrame, doThink2ArgFn);
	qc::setThink2 (self, xFrame, G->doThink2ArgFn);
	// }
}

// player.qc:250
void setHandThinkWithArg (Ent self, float xHand, float xFrame, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHandThinkWithArg);
	// if(xHand == cVR_OffHand) setThink2WithArg(xHand, xFrame, xFn);
	if (xHand == G->cVR_OffHand)
	{
		qc::setThink2WithArg (self, xHand, xFrame, xFn);
		// }
		return;
	}
	// else                  setThinkWithArg(xHand, xFrame, xFn);
	qc::setThinkWithArg (self, xHand, xFrame, xFn);
	// }
}

// player.qc:256
void setHandThink (Ent self, float xHand, float xFrame, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setHandThink);
	// if(xHand == cVR_OffHand) setThink2(xFrame, xFn);
	if (xHand == G->cVR_OffHand)
	{
		qc::setThink2 (self, xFrame, xFn);
		// }
		return;
	}
	// else                     setThink(xFrame, xFn);
	qc::setThink (self, xFrame, xFn);
	// }
}

// player.qc:265
void player_shot_pace (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot_pace);
	float k;
	// if(VRGetWeapon(xHand) != WID_SUPER_SHOTGUN)
	if (((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) != 5.0f)
	{
		// return;
		return;
	}
	// float k = 0.1 / max(0.25, cvar_hget(cvarh_vr_ssg_fire_anim_speed));
	k = 0.100000001f / qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_ssg_fire_anim_speed));
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.nextthink2 = time + k;
		self.set (&qfields::nextthink2, G->time + k);
		// };
		return;
	}
	// self.nextthink = time + k;
	self.set (&qfields::nextthink, G->time + k);
	// };
}

// player.qc:281
void player_shot1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot1);
	// void(float xHand) player_shot1 = { setHandThinkWithArg(xHand, $shotatt1, player_shot2); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 1); self.effects = self
	qc::setHandThinkWithArg (self, xHand, 113.0f, G->player_shot2);
	qc::player_shot_pace (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// player.qc:282
void player_shot2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot2);
	// void(float xHand) player_shot2 = { setHandThinkWithArg(xHand, $shotatt2, player_shot3); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg (self, xHand, 114.0f, G->player_shot3);
	qc::player_shot_pace (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
}

// player.qc:283
void player_shot3 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot3);
	// void(float xHand) player_shot3 = { setHandThinkWithArg(xHand, $shotatt3, player_shot4); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg (self, xHand, 115.0f, G->player_shot4);
	qc::player_shot_pace (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 3.0f);
}

// player.qc:284
void player_shot4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot4);
	// void(float xHand) player_shot4 = { setHandThinkWithArg(xHand, $shotatt4, player_shot5); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 116.0f, G->player_shot5);
	qc::player_shot_pace (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:285
void player_shot5 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot5);
	// void(float xHand) player_shot5 = { setHandThinkWithArg(xHand, $shotatt5, player_shot6); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg (self, xHand, 117.0f, G->player_shot6);
	qc::player_shot_pace (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 5.0f);
}

// player.qc:286
void player_shot6 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_shot6);
	// void(float xHand) player_shot6 = { setHandThinkWithArg(xHand, $shotatt6, player_run); player_shot_pace(xHand); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg (self, xHand, 118.0f, G->player_run);
	qc::player_shot_pace (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 6.0f);
}

// player.qc:288
void player_axe1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axe1);
	// void(float xHand) player_axe1 = { setHandThinkWithArg(xHand, $axatt1, player_axe2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg (self, xHand, 119.0f, G->player_axe2);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
}

// player.qc:289
void player_axe2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axe2);
	// void(float xHand) player_axe2 = { setHandThinkWithArg(xHand, $axatt2, player_axe3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg (self, xHand, 120.0f, G->player_axe3);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
}

// player.qc:290
void player_axe3 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axe3);
	// void(float xHand) player_axe3 = { setHandThinkWithArg(xHand, $axatt3, player_axe4); VRSetWeaponFrame(xHand, 3); W_FireAxe(xHand); };
	qc::setHandThinkWithArg (game::self (), xHand, 121.0f, G->player_axe4);
	qc::VRSetWeaponFrame (game::self (), xHand, 3.0f);
	qc::W_FireAxe (xHand);
}

// player.qc:291
void player_axe4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axe4);
	// void(float xHand) player_axe4 = { setHandThinkWithArg(xHand, $axatt4, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 122.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:293
void player_axeb1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axeb1);
	// void(float xHand) player_axeb1 = { setHandThinkWithArg(xHand, $axattb1, player_axeb2); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg (self, xHand, 125.0f, G->player_axeb2);
	qc::VRSetWeaponFrame (self, xHand, 5.0f);
}

// player.qc:294
void player_axeb2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axeb2);
	// void(float xHand) player_axeb2 = { setHandThinkWithArg(xHand, $axattb2, player_axeb3); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg (self, xHand, 126.0f, G->player_axeb3);
	qc::VRSetWeaponFrame (self, xHand, 6.0f);
}

// player.qc:295
void player_axeb3 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axeb3);
	// void(float xHand) player_axeb3 = { setHandThinkWithArg(xHand, $axattb3, player_axeb4); VRSetWeaponFrame(xHand, 7); W_FireAxe(xHand); };
	qc::setHandThinkWithArg (game::self (), xHand, 127.0f, G->player_axeb4);
	qc::VRSetWeaponFrame (game::self (), xHand, 7.0f);
	qc::W_FireAxe (xHand);
}

// player.qc:296
void player_axeb4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axeb4);
	// void(float xHand) player_axeb4 = { setHandThinkWithArg(xHand, $axattb4, player_run); VRSetWeaponFrame(xHand, 8); };
	qc::setHandThinkWithArg (self, xHand, 128.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 8.0f);
}

// player.qc:298
void player_axec1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axec1);
	// void(float xHand) player_axec1 = { setHandThinkWithArg(xHand, $axattc1, player_axec2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg (self, xHand, 131.0f, G->player_axec2);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
}

// player.qc:299
void player_axec2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axec2);
	// void(float xHand) player_axec2 = { setHandThinkWithArg(xHand, $axattc2, player_axec3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg (self, xHand, 132.0f, G->player_axec3);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
}

// player.qc:300
void player_axec3 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axec3);
	// void(float xHand) player_axec3 = { setHandThinkWithArg(xHand, $axattc3, player_axec4); VRSetWeaponFrame(xHand, 3); W_FireAxe(xHand); };
	qc::setHandThinkWithArg (game::self (), xHand, 133.0f, G->player_axec4);
	qc::VRSetWeaponFrame (game::self (), xHand, 3.0f);
	qc::W_FireAxe (xHand);
}

// player.qc:301
void player_axec4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axec4);
	// void(float xHand) player_axec4 = { setHandThinkWithArg(xHand, $axattc4, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 134.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:303
void player_axed1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axed1);
	// void(float xHand) player_axed1 = { setHandThinkWithArg(xHand, $axattd1, player_axed2); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg (self, xHand, 137.0f, G->player_axed2);
	qc::VRSetWeaponFrame (self, xHand, 5.0f);
}

// player.qc:304
void player_axed2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axed2);
	// void(float xHand) player_axed2 = { setHandThinkWithArg(xHand, $axattd2, player_axed3); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg (self, xHand, 138.0f, G->player_axed3);
	qc::VRSetWeaponFrame (self, xHand, 6.0f);
}

// player.qc:305
void player_axed3 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axed3);
	// void(float xHand) player_axed3 = { setHandThinkWithArg(xHand, $axattd3, player_axed4); VRSetWeaponFrame(xHand, 7); W_FireAxe(xHand); };
	qc::setHandThinkWithArg (game::self (), xHand, 139.0f, G->player_axed4);
	qc::VRSetWeaponFrame (game::self (), xHand, 7.0f);
	qc::W_FireAxe (xHand);
}

// player.qc:306
void player_axed4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axed4);
	// void(float xHand) player_axed4 = { setHandThinkWithArg(xHand, $axattd4, player_run); VRSetWeaponFrame(xHand, 8); };
	qc::setHandThinkWithArg (self, xHand, 140.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 8.0f);
}

// player.qc:312
void player_grapple1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_grapple1);
	// setHandThinkWithArg(xHand, $axattd1, player_grapple2);
	qc::setHandThinkWithArg (self, xHand, 137.0f, G->player_grapple2);
	// VRSetWeaponFrame(xHand, 1);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
	// W_FireGrapple(xHand);
	qc::W_FireGrapple (self, xHand);
	// };
}

// player.qc:319
void player_grapple2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_grapple2);
	// setHandThinkWithArg(xHand, $axattd2, player_grapple3);
	qc::setHandThinkWithArg (self, xHand, 138.0f, G->player_grapple3);
	// VRSetWeaponFrame(xHand, 2);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
	// };
}

// player.qc:325
void player_grapple3 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_grapple3);
	float t0;
	glm::vec3 v0;
	// if(!getHookOut(xHand))
	t0 = qc::getHookOut (self, xHand);
	if (!QI (t0))
	{
		// player_grapple5(xHand); // (QVR: the hook back in, drawn so at once: not empty for another tenth of a second)
		qc::player_grapple5 (self, xHand);
		// return;
		return;
	}
	// setHandThinkWithArg(xHand, $axattd3, player_grapple3);
	qc::setHandThinkWithArg (self, xHand, 139.0f, G->player_grapple3);
	// VRSetWeaponFrame(xHand, 2);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
	// if(vlen(getHook(xHand).origin - self.origin) >= 50)
	v0 = E (qc::getHook (self, xHand))->origin;
	t0 = qbi::vlen (v0 - self->origin) >= 50.0f;
	if (QI (t0))
	{
		// if(getOnHook(xHand))
		t0 = qc::getOnHook (self, xHand) != 0.0f;
		if (QI (t0))
		{
			// player_grapple4(xHand);
			qc::player_grapple4 (self, xHand);
			// return;
			return;
		}
		// };
	}
}

// player.qc:345
void player_grapple4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_grapple4);
	float t0;
	glm::vec3 v0;
	// if(!getHookOut(xHand))
	t0 = qc::getHookOut (self, xHand);
	if (!QI (t0))
	{
		// player_grapple5(xHand);
		qc::player_grapple5 (self, xHand);
		// return;
		return;
	}
	// setHandThinkWithArg(xHand, $deathc4, player_grapple4);
	qc::setHandThinkWithArg (self, xHand, 73.0f, G->player_grapple4);
	// VRSetWeaponFrame(xHand, 2);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
	// if(vlen(getHook(xHand).origin - self.origin) < 50 || !getOnHook(xHand))
	v0 = E (qc::getHook (self, xHand))->origin;
	if (qbi::vlen (v0 - self->origin) < 50.0f || !qc::getOnHook (self, xHand))
	{
		// player_grapple3(xHand);
		qc::player_grapple3 (self, xHand);
		// return;
		return;
	}
	// };
}

// player.qc:362
void player_grapple5 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_grapple5);
	// setHandThinkWithArg(xHand, $axattd4, player_run);
	qc::setHandThinkWithArg (self, xHand, 140.0f, G->player_run);
	// VRSetWeaponFrame(xHand, 0); // (QVR: the hook in the gun)
	qc::VRSetWeaponFrame (self, xHand, 0.0f);
	// };
}

// player.qc:372
void player_nail_BaseImpl (float xHand, float xOffset, float xNailAtt, game::Fn xNailFn, float xAmmoCount, game::Fn xFireFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_nail_BaseImpl);
	float t12;
	// if(xAmmoCount < 1 || !VRGetFireButtonPressed(xHand))
	if (xAmmoCount < 1.0f ||
	    !((E (G->self)->button0 * (xHand != G->cVR_OffHand)) + (E (G->self)->button3 * (xHand == G->cVR_OffHand))))
	{
		// player_run(xHand);
		qc::player_run (game::self (), xHand);
		// return;
		return;
	}
	// setHandThinkWithArg(xHand, xNailAtt, xNailFn);
	qc::setHandThinkWithArg (game::self (), xHand, xNailAtt, xNailFn);
	// VR_Haste_FramePace(xHand); // (hasted: a nail every 0.06 s, rogue_runes.qc)
	qc::VR_Haste_FramePace (game::self (), xHand);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// VRSetWeaponFrame(xHand, VRGetWeaponFrame(xHand) + 1);
	qc::VRSetWeaponFrame (game::self (),
	                      xHand,
	                      ((E (G->self)->weaponframe * (xHand != G->cVR_OffHand)) +
	                       (E (G->self)->weaponframe2 * (xHand == G->cVR_OffHand))) +
	                          1.0f);
	// if(VRGetWeaponFrame(xHand) == 9)
	if (((E (G->self)->weaponframe * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->weaponframe2 * (xHand == G->cVR_OffHand))) == 9.0f)
	{
		// VRSetWeaponFrame(xHand, 1);
		qc::VRSetWeaponFrame (game::self (), xHand, 1.0f);
	}
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// xOffset = -xOffset;
		xOffset = 0.0f - xOffset;
	}
	// if(cvar_hget(cvarh_vr_debug_gunfx))
	t12 = qbi::cvar_hget (G->cvarh_vr_debug_gunfx) != 0.0f;
	if (QI (t12))
	{
		// dprint(sprintf("nailside hand %g frame %g ox %g\n", xHand, VRGetWeaponFrame(xHand), xOffset));
		bi::dprint (bi::sprintf (qstr::nailside_hand_g_frame_g_ox,
		                         xHand,
		                         (E (G->self)->weaponframe * (xHand != G->cVR_OffHand)) +
		                             (E (G->self)->weaponframe2 * (xHand == G->cVR_OffHand)),
		                         xOffset));
	}
	// xFireFn(xHand, xOffset);
	QCALLD (xFireFn, xHand, xOffset);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.2, self));
	F (OFS_RETURN) = qc::RuneApplyHell (0.200000003f, G->self);
	qc::VRSetAttackFinished (game::self (), xHand, G->time + F (OFS_RETURN));
	// }
}

// player.qc:405
void player_nail_Impl (float xHand, float xOffset, float xNailAtt, game::Fn xNailFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_nail_Impl);
	// getCurrentAmmoOrClip(xHand), W_FireSpikes);
	F (OFS_RETURN) = qc::getCurrentAmmoOrClip (game::self (), xHand);
	qc::player_nail_BaseImpl (xHand, xOffset, xNailAtt, xNailFn, F (OFS_RETURN), G->W_FireSpikes);
	// }
}

// player.qc:411
void player_nail1 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_nail1);
	// player_nail_Impl(xHand, 2.35, $nailatt1, player_nail2);
	qc::player_nail_Impl (xHand, 2.3499999f, 103.0f, G->player_nail2);
	// }
}

// player.qc:416
void player_nail2 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_nail2);
	// player_nail_Impl(xHand, -2.35, $nailatt2, player_nail1);
	qc::player_nail_Impl (xHand, -2.3499999f, 104.0f, G->player_nail1);
	// }
}

// player.qc:421
void player_lava_nail_Impl (float xHand, float xOffset, float xNailAtt, game::Fn xNailFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_lava_nail_Impl);
	// getCurrentAmmoOrClip(xHand), W_FireLavaSpikes);
	F (OFS_RETURN) = qc::getCurrentAmmoOrClip (game::self (), xHand);
	qc::player_nail_BaseImpl (xHand, xOffset, xNailAtt, xNailFn, F (OFS_RETURN), G->W_FireLavaSpikes);
	// }
}

// player.qc:427
void player_lava_nail1 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_lava_nail1);
	// player_lava_nail_Impl(xHand, 2.35, $nailatt1, player_lava_nail2);
	qc::player_lava_nail_Impl (xHand, 2.3499999f, 103.0f, G->player_lava_nail2);
	// }
}

// player.qc:432
void player_lava_nail2 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_lava_nail2);
	// player_lava_nail_Impl(xHand, -2.35, $nailatt2, player_lava_nail1);
	qc::player_lava_nail_Impl (xHand, -2.3499999f, 104.0f, G->player_lava_nail1);
	// }
}

// player.qc:441
float player_light_Impl (Ent self, float xHand, float xLightAtt, game::Fn xLightFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_light_Impl);
	float t0;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// player_run(xHand);
		qc::player_run (self, xHand);
		// return FALSE;
		return 0.0f;
	}
	// setHandThinkWithArg(xHand, xLightAtt, xLightFn);
	qc::setHandThinkWithArg (self, xHand, xLightAtt, xLightFn);
	// VR_Haste_FramePace(xHand);
	qc::VR_Haste_FramePace (self, xHand);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// if(!VRGetFireButtonPressed(xHand))
	if (!QI ((self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand))))
	{
		// player_run(xHand);
		qc::player_run (self, xHand);
		// return FALSE;
		return 0.0f;
	}
	// VRSetWeaponFrame(xHand, VRGetWeaponFrame(xHand) + 1);
	qc::VRSetWeaponFrame (self,
	                      xHand,
	                      ((self->weaponframe * (xHand != G->cVR_OffHand)) +
	                       (self->weaponframe2 * (xHand == G->cVR_OffHand))) +
	                          1.0f);
	// if(VRGetWeaponFrame(xHand) == 5)
	if (((self->weaponframe * (xHand != G->cVR_OffHand)) + (self->weaponframe2 * (xHand == G->cVR_OffHand))) == 5.0f)
	{
		// VRSetWeaponFrame(xHand, 1);
		qc::VRSetWeaponFrame (self, xHand, 1.0f);
	}
	// SuperDamageSound();
	qc::SuperDamageSound (self);
	// return TRUE;
	return G->TRUE_;
}

// player.qc:468
void player_light1 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_light1);
	float t0;
	// if(!player_light_Impl(xHand, $light1, player_light2))
	t0 = qc::player_light_Impl (game::self (), xHand, 105.0f, G->player_light2);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO)
	if ((float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
	                  (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
	            (int)G->TRUE_) != 0.0f)
	{
		// W_FirePlasma(xHand);
		qc::W_FirePlasma (xHand);
		// player_run(xHand);
		qc::player_run (game::self (), xHand);
		// return;
		return;
	}
	// W_FireLightning(xHand);
	qc::W_FireLightning (xHand);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.2, self));
	F (OFS_RETURN) = qc::RuneApplyHell (0.200000003f, G->self);
	qc::VRSetAttackFinished (game::self (), xHand, G->time + F (OFS_RETURN));
	// };
}

// player.qc:488
void player_light2 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_light2);
	float t0;
	// if(!player_light_Impl(xHand, $light2, player_light1))
	t0 = qc::player_light_Impl (game::self (), xHand, 106.0f, G->player_light1);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO)
	if ((float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
	                  (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
	            (int)G->TRUE_) != 0.0f)
	{
		// };
		return;
	}
	// W_FireLightning(xHand);
	qc::W_FireLightning (xHand);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.2, self));
	F (OFS_RETURN) = qc::RuneApplyHell (0.200000003f, G->self);
	qc::VRSetAttackFinished (game::self (), xHand, G->time + F (OFS_RETURN));
	// };
}

// player.qc:510
void player_hammer1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_hammer1);
	// void(float xHand) player_hammer1 = { setHandThinkWithArg(xHand, $axatt1, player_hammer2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg (self, xHand, 119.0f, G->player_hammer2);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
}

// player.qc:511
void player_hammer2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_hammer2);
	// void(float xHand) player_hammer2 = { setHandThinkWithArg(xHand, $axatt2, player_hammer3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg (self, xHand, 120.0f, G->player_hammer3);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
}

// player.qc:512
void player_hammer3 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_hammer3);
	// void(float xHand) player_hammer3 = { setHandThinkWithArg(xHand, $axatt3, player_hammer4); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg (self, xHand, 121.0f, G->player_hammer4);
	qc::VRSetWeaponFrame (self, xHand, 3.0f);
}

// player.qc:513
void player_hammer4 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_hammer4);
	// void(float xHand) player_hammer4 = { setHandThinkWithArg(xHand, $axatt4, player_hammer5); VRSetWeaponFrame(xHand, 4); HIP_FireMjolnir(xHand); };
	qc::setHandThinkWithArg (game::self (), xHand, 122.0f, G->player_hammer5);
	qc::VRSetWeaponFrame (game::self (), xHand, 4.0f);
	qc::HIP_FireMjolnir (xHand);
}

// player.qc:514
void player_hammer5 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_hammer5);
	// void(float xHand) player_hammer5 = { setHandThinkWithArg(xHand, $axatt5, player_hammer6); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 123.0f, G->player_hammer6);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:515
void player_hammer6 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_hammer6);
	// void(float xHand) player_hammer6 = { setHandThinkWithArg(xHand, $axatt6, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 124.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:516
void player_mjolnir1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_mjolnir1);
	// void(float xHand) player_mjolnir1 = { setHandThinkWithArg(xHand, $axattc1, player_mjolnir2); VRSetWeaponFrame(xHand, 1); };
	qc::setHandThinkWithArg (self, xHand, 131.0f, G->player_mjolnir2);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
}

// player.qc:517
void player_mjolnir2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_mjolnir2);
	// void(float xHand) player_mjolnir2 = { setHandThinkWithArg(xHand, $axattc2, player_mjolnir3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg (self, xHand, 132.0f, G->player_mjolnir3);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
}

// player.qc:518
void player_mjolnir3 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_mjolnir3);
	// void(float xHand) player_mjolnir3 = { setHandThinkWithArg(xHand, $axattc3, player_mjolnir4); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg (self, xHand, 133.0f, G->player_mjolnir4);
	qc::VRSetWeaponFrame (self, xHand, 3.0f);
}

// player.qc:519
void player_mjolnir4 (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_mjolnir4);
	// void(float xHand) player_mjolnir4 = { setHandThinkWithArg(xHand, $axattc4, player_mjolnir5); VRSetWeaponFrame(xHand, 4); HIP_FireMjolnir(xHand); };
	qc::setHandThinkWithArg (game::self (), xHand, 134.0f, G->player_mjolnir5);
	qc::VRSetWeaponFrame (game::self (), xHand, 4.0f);
	qc::HIP_FireMjolnir (xHand);
}

// player.qc:520
void player_mjolnir5 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_mjolnir5);
	// void(float xHand) player_mjolnir5 = { setHandThinkWithArg(xHand, $axattc5, player_mjolnir6); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 135.0f, G->player_mjolnir6);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:521
void player_mjolnir6 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_mjolnir6);
	// void(float xHand) player_mjolnir6 = { setHandThinkWithArg(xHand, $axattc6, player_run); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 136.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:530
void player_laser_Impl (Ent self, float xHand, float xLaserAtt, game::Fn xLaserFn, float xFrame, float xStat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_laser_Impl);
	float t0;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// player_run(xHand);
		qc::player_run (self, xHand);
		// return;
		return;
	}
	// setHandThinkWithArg(xHand, xLaserAtt, xLaserFn);
	qc::setHandThinkWithArg (self, xHand, xLaserAtt, xLaserFn);
	// VR_Haste_FramePace(xHand);
	qc::VR_Haste_FramePace (self, xHand);
	// VRSetAttackFinished(xHand, time + RuneApplyHell(0.1, self));
	F (OFS_RETURN) = qc::RuneApplyHell (0.100000001f, self);
	qc::VRSetAttackFinished (self, xHand, G->time + F (OFS_RETURN));
	// VRSetWeaponFrame(xHand, xFrame);
	qc::VRSetWeaponFrame (self, xHand, xFrame);
	// if(xStat >= 0)
	if (xStat >= 0.0f)
	{
		// SuperDamageSound();
		qc::SuperDamageSound (self);
		// HIP_FireLaser(xHand, xStat);
		qc::HIP_FireLaser (self, xHand, xStat);
	}
	// }
}

// player.qc:549
void player_laser1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_laser1);
	// void(float xHand) player_laser1 = { player_laser_Impl(xHand, $nailatt1, player_laser3, 1, 0); }
	qc::player_laser_Impl (self, xHand, 103.0f, G->player_laser3, 1.0f, 0.0f);
}

// player.qc:550
void player_laser2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_laser2);
	// void(float xHand) player_laser2 = { player_laser_Impl(xHand, $nailatt2, player_laser3, 2, -1); }
	qc::player_laser_Impl (self, xHand, 104.0f, G->player_laser3, 2.0f, -1.0f);
}

// player.qc:551
void player_laser3 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_laser3);
	// void(float xHand) player_laser3 = { player_laser_Impl(xHand, $nailatt2, player_laser1, 4, 1); }
	qc::player_laser_Impl (self, xHand, 104.0f, G->player_laser1, 4.0f, 1.0f);
}

// player.qc:552
void player_laser4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_laser4);
	// void(float xHand) player_laser4 = { player_laser_Impl(xHand, $nailatt1, player_laser1, 5, -1); }
	qc::player_laser_Impl (self, xHand, 103.0f, G->player_laser1, 5.0f, -1.0f);
}

// player.qc:555
void player_rocket1 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_rocket1);
	// void(float xHand) player_rocket1 = { setHandThinkWithArg(xHand, $rockatt1, player_rocket2); VRSetWeaponFrame(xHand, 1); self.effects = self.effects | EF_MUZZLEF
	qc::setHandThinkWithArg (self, xHand, 107.0f, G->player_rocket2);
	qc::VRSetWeaponFrame (self, xHand, 1.0f);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// player.qc:556
void player_rocket2 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_rocket2);
	// void(float xHand) player_rocket2 = { setHandThinkWithArg(xHand, $rockatt2, player_rocket3); VRSetWeaponFrame(xHand, 2); };
	qc::setHandThinkWithArg (self, xHand, 108.0f, G->player_rocket3);
	qc::VRSetWeaponFrame (self, xHand, 2.0f);
}

// player.qc:557
void player_rocket3 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_rocket3);
	// void(float xHand) player_rocket3 = { setHandThinkWithArg(xHand, $rockatt3, player_rocket4); VRSetWeaponFrame(xHand, 3); };
	qc::setHandThinkWithArg (self, xHand, 109.0f, G->player_rocket4);
	qc::VRSetWeaponFrame (self, xHand, 3.0f);
}

// player.qc:558
void player_rocket4 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_rocket4);
	// void(float xHand) player_rocket4 = { setHandThinkWithArg(xHand, $rockatt4, player_rocket5); VRSetWeaponFrame(xHand, 4); };
	qc::setHandThinkWithArg (self, xHand, 110.0f, G->player_rocket5);
	qc::VRSetWeaponFrame (self, xHand, 4.0f);
}

// player.qc:559
void player_rocket5 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_rocket5);
	// void(float xHand) player_rocket5 = { setHandThinkWithArg(xHand, $rockatt5, player_rocket6); VRSetWeaponFrame(xHand, 5); };
	qc::setHandThinkWithArg (self, xHand, 111.0f, G->player_rocket6);
	qc::VRSetWeaponFrame (self, xHand, 5.0f);
}

// player.qc:560
void player_rocket6 (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_rocket6);
	// void(float xHand) player_rocket6 = { setHandThinkWithArg(xHand, $rockatt6, player_run); VRSetWeaponFrame(xHand, 6); };
	qc::setHandThinkWithArg (self, xHand, 112.0f, G->player_run);
	qc::VRSetWeaponFrame (self, xHand, 6.0f);
}

// player.qc:564
void PainSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PainSound);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float rs, t0;
	// if(self.health < 0)
	if (self->health < 0.0f)
	{
		// return;
		return;
	}
	// if(damage_attacker.classname == "teledeath")
	if (QCPP_SEQ (E (G->damage_attacker)->classname, qstr::teledeath))
	{
		// sound(self, CHAN_VOICE, "player/teledth1.wav", 1, ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_teledth1_wav, 1.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// if(self.watertype == CONTENT_WATER && self.waterlevel == 3)
	t0 = self->watertype == G->CONTENT_WATER_;
	if (QI (t0))
	{
		t1 = self->waterlevel == 3.0f;
	}
	if (t0 && t1)
	{
		// DeathBubbles(1);
		qc::DeathBubbles (self, 1.0f);
		// if(random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// sound(self, CHAN_VOICE, "player/drown1.wav", 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_drown1_wav, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// sound(self, CHAN_VOICE, "player/drown2.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_drown2_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// if(self.watertype == CONTENT_SLIME)
	if (self->watertype == G->CONTENT_SLIME_)
	{
		// if(self.waterlevel == 3)
		if (self->waterlevel == 3.0f)
		{
			// DeathBubbles(1);
			qc::DeathBubbles (self, 1.0f);
		}
		// if(random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// sound(self, CHAN_VOICE, "player/lburn1.wav", 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_lburn1_wav, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// sound(self, CHAN_VOICE, "player/lburn2.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_lburn2_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// if(self.watertype == CONTENT_LAVA)
	if (self->watertype == G->CONTENT_LAVA_)
	{
		// if(random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// sound(self, CHAN_VOICE, "player/lburn1.wav", 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_lburn1_wav, 1.0f, G->TRUE_);
			// return;
			return;
		}
		// sound(self, CHAN_VOICE, "player/lburn2.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_lburn2_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// self.axhitme = 0;
		self.set (&qfields::axhitme, 0.0f);
		// return;
		return;
	}
	// self.pain_finished = time + 0.5;
	self.set (&qfields::pain_finished, G->time + 0.5f);
	// if(self.axhitme == 1)
	if (self->axhitme == 1.0f)
	{
		// self.axhitme = 0;
		self.set (&qfields::axhitme, 0.0f);
		// VR_SoundVaried(self, CHAN_VOICE, QVR_SOUND_AXHIT_VOICE, 1, ATTN_NORM); // (his grunt: the player's voice, vr_voice)
		qc::VR_SoundVaried (self, G->VR_ATT_DAGGER_, Str (G->QVR_SOUND_AXHIT_VOICE_), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// rs = rint((random() * 5) + 1);
	t0 = qbi::random () * 5.0f;
	rs = qbi::rint (t0 + 1.0f);
	// self.noise = "";
	self.set (&qfields::noise, qstr::empty);
	// if(rs == 1)
	switch (qcpp_case (rs))
	{
		case 1:
			// self.noise = "player/pain1.wav";
			self.set (&qfields::noise, qstr::player_pain1_wav);
			// else if(rs == 2)
			break;
		case 2:
			// self.noise = "player/pain2.wav";
			self.set (&qfields::noise, qstr::player_pain2_wav);
			// else if(rs == 3)
			break;
		case 3:
			// self.noise = "player/pain3.wav";
			self.set (&qfields::noise, qstr::player_pain3_wav);
			// else if(rs == 4)
			break;
		case 4:
			// self.noise = "player/pain4.wav";
			self.set (&qfields::noise, qstr::player_pain4_wav);
			// else if(rs == 5)
			break;
		case 5:
			// self.noise = "player/pain5.wav";
			self.set (&qfields::noise, qstr::player_pain5_wav);
			// else
			// self.noise = "player/pain6.wav";
			break;
		default:
			self.set (&qfields::noise, qstr::player_pain6_wav);
			// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
			break;
	}
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// return;
}

// player.qc:647
void player_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain1);
	// void()    player_pain1 =    [    $pain1,    player_pain2    ] { PainSound(); };
	self.state (35.0f, G->player_pain2);
	qc::PainSound (self);
}

// player.qc:648
void player_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain2);
	// void()    player_pain2 =    [    $pain2,    player_pain3    ] {};
	game::self ().state (36.0f, G->player_pain3);
}

// player.qc:649
void player_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain3);
	// void()    player_pain3 =    [    $pain3,    player_pain4    ] {};
	game::self ().state (37.0f, G->player_pain4);
}

// player.qc:650
void player_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain4);
	// void()    player_pain4 =    [    $pain4,    player_pain5    ] {};
	game::self ().state (38.0f, G->player_pain5);
}

// player.qc:651
void player_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain5);
	// void()    player_pain5 =    [    $pain5,    player_pain6    ] {};
	game::self ().state (39.0f, G->player_pain6);
}

// player.qc:652
void player_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain6);
	// void()    player_pain6 =    [    $pain6,    player_run_no_arg    ] {};
	game::self ().state (40.0f, G->player_run_no_arg);
}

// player.qc:654
void player_axpain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axpain1);
	// void()    player_axpain1 =    [    $axpain1,    player_axpain2    ] { PainSound(); };
	self.state (29.0f, G->player_axpain2);
	qc::PainSound (self);
}

// player.qc:655
void player_axpain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axpain2);
	// void()    player_axpain2 =    [    $axpain2,    player_axpain3    ] {};
	game::self ().state (30.0f, G->player_axpain3);
}

// player.qc:656
void player_axpain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axpain3);
	// void()    player_axpain3 =    [    $axpain3,    player_axpain4    ] {};
	game::self ().state (31.0f, G->player_axpain4);
}

// player.qc:657
void player_axpain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axpain4);
	// void()    player_axpain4 =    [    $axpain4,    player_axpain5    ] {};
	game::self ().state (32.0f, G->player_axpain5);
}

// player.qc:658
void player_axpain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axpain5);
	// void()    player_axpain5 =    [    $axpain5,    player_axpain6    ] {};
	game::self ().state (33.0f, G->player_axpain6);
}

// player.qc:659
void player_axpain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_axpain6);
	// void()    player_axpain6 =    [    $axpain6,    player_run_no_arg    ] {};
	game::self ().state (34.0f, G->player_run_no_arg);
}

// player.qc:662
void player_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_pain);
	float t0;
	// if(self.weaponframe || self.weaponframe2)
	t0 = self->weaponframe;
	if (t0 || self->weaponframe2)
	{
		// PainSound();
		qc::PainSound (self);
		// self.axhitme = 0;
		self.set (&qfields::axhitme, 0.0f);
		// return;
		return;
	}
	// if(self.invisible_finished > time)
	if (self->invisible_finished > G->time)
	{
		// self.axhitme = 0;
		self.set (&qfields::axhitme, 0.0f);
		// return;        // eyes don't have pain frames
		return;
	}
	// if(self.weapon == WID_AXE)
	if (self->weapon == 2.0f)
	{
		// player_axpain1();
		qc::player_axpain1 (self);
		// };
		return;
	}
	// player_pain1();
	qc::player_pain1 (self);
	// };
}

// player.qc:693
void DeathBubblesSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DeathBubblesSpawn);
	int t1 = I (80793); // (read before written on a path: the VM's slot)
	int bubble, t0;
	// if((self.owner.waterlevel != 3) && (self.owner.health > 0))
	t0 = QI (E (self->owner)->waterlevel != 3.0f);
	if (t0)
	{
		t1 = QI (E (self->owner)->health > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// remove(self);    // remove bubble spawner
		bi::remove (self);
		// return;
		return;
	}
	// bubble = spawn();
	bubble = bi::spawn ().ofs ();
	// setmodel(bubble, "progs/s_bubble.spr");
	bi::setmodel (Ent (bubble), qstr::progs_s_bubble_spr);
	// setorigin(bubble, self.owner.origin + '0 0 24');
	bi::setorigin (Ent (bubble), E (self->owner)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// bubble.movetype = MOVETYPE_NOCLIP;
	Ent (bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// bubble.solid = SOLID_NOT;
	Ent (bubble).set (&qfields::solid, 0.0f);
	// bubble.velocity = '0 0 15';
	Ent (bubble).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 15.0f));
	// bubble.nextthink = time + 0.5;
	Ent (bubble).set (&qfields::nextthink, G->time + 0.5f);
	// bubble.think = bubble_bob;
	Ent (bubble).set (&qfields::think, G->bubble_bob);
	// bubble.classname = "bubble";
	Ent (bubble).set (&qfields::classname, qstr::bubble);
	// bubble.frame = 0;
	Ent (bubble).set (&qfields::frame, 0.0f);
	// bubble.cnt = 0;
	Ent (bubble).set (&qfields::cnt, 0.0f);
	// bubble.count = 20;
	Ent (bubble).set (&qfields::count, 20.0f);
	// setsize(bubble, '-8 -8 -8', '8 8 8');
	bi::setsize (Ent (bubble), glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.think = DeathBubblesSpawn;
	self.set (&qfields::think, G->DeathBubblesSpawn);
	// self.air_finished = self.air_finished + 1;
	self.set (&qfields::air_finished, self->air_finished + 1.0f);
	// if(self.air_finished >= self.bubble_count)
	if (self->air_finished >= self->bubble_count)
	{
		// remove(self);
		bi::remove (self);
	}
	// };
}

// player.qc:725
void DeathBubbles (Ent self, float num_bubbles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DeathBubbles);
	int bubble_spawner;
	// bubble_spawner = spawn();
	bubble_spawner = bi::spawn ().ofs ();
	// setorigin(bubble_spawner, self.origin);
	bi::setorigin (Ent (bubble_spawner), self->origin);
	// bubble_spawner.movetype = MOVETYPE_NONE;
	Ent (bubble_spawner).set (&qfields::movetype, 0.0f);
	// bubble_spawner.solid = SOLID_NOT;
	Ent (bubble_spawner).set (&qfields::solid, 0.0f);
	// bubble_spawner.nextthink = time + 0.01;
	Ent (bubble_spawner).set (&qfields::nextthink, G->time + 0.00999999978f);
	// bubble_spawner.think = DeathBubblesSpawn;
	Ent (bubble_spawner).set (&qfields::think, G->DeathBubblesSpawn);
	// bubble_spawner.air_finished = 0;
	Ent (bubble_spawner).set (&qfields::air_finished, 0.0f);
	// bubble_spawner.owner = self;
	Ent (bubble_spawner).set (&qfields::owner, self);
	// bubble_spawner.bubble_count = num_bubbles;
	Ent (bubble_spawner).set (&qfields::bubble_count, num_bubbles);
	// };
}

// player.qc:741
void DeathSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DeathSound);
	float rs, t0;
	// if(self.waterlevel == 3)
	if (self->waterlevel == 3.0f)
	{
		// DeathBubbles(20);
		qc::DeathBubbles (self, 20.0f);
		// sound(self, CHAN_VOICE, "player/h2odeath.wav", 1, ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_h2odeath_wav, 1.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// rs = rint ((random() * 4) + 1);
	t0 = qbi::random () * 4.0f;
	rs = qbi::rint (t0 + 1.0f);
	// if(rs == 1)
	if (rs == 1.0f)
	{
		// self.noise = "player/death1.wav";
		self.set (&qfields::noise, qstr::player_death1_wav);
	}
	// if(rs == 2)
	if (rs == 2.0f)
	{
		// self.noise = "player/death2.wav";
		self.set (&qfields::noise, qstr::player_death2_wav);
	}
	// if(rs == 3)
	if (rs == 3.0f)
	{
		// self.noise = "player/death3.wav";
		self.set (&qfields::noise, qstr::player_death3_wav);
	}
	// if(rs == 4)
	if (rs == 4.0f)
	{
		// self.noise = "player/death4.wav";
		self.set (&qfields::noise, qstr::player_death4_wav);
	}
	// if(rs == 5)
	if (rs == 5.0f)
	{
		// self.noise = "player/death5.wav";
		self.set (&qfields::noise, qstr::player_death5_wav);
	}
	// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NONE);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->cVR_OffHand);
	// return;
}

// player.qc:770
void PlayerDead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerDead);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// };
}

} // namespace qc

namespace gibblast
{
namespace
{
struct Blast
{
	glm::vec3 centre {0.0f};
	float time = -1.0f; // (the time it hurts at: one left by an error's jump is no blast later)
};
qvr::seat::SharedWorld<Blast, qvr::seat::Replication::Authoritative> blastNow {"gib blast"};
struct DirectHit
{
	int target = 0;
	float time = -1.0f;
};
qvr::seat::SharedWorld<DirectHit, qvr::seat::Replication::Authoritative> directNow {"direct blast hit"};
} // namespace

Scope::Scope (const glm::vec3& centre) : oldCentre {blastNow.get ().centre}, oldTime {blastNow.get ().time}
{
	QCPP_VM ();
	blastNow.get () = Blast {centre, G->time};
}
Scope::~Scope ()
{
	blastNow.get () = Blast {oldCentre, oldTime};
}

DirectScope::DirectScope (Ent targ, Ent inflictor, Ent attacker) :
    oldTarget {directNow.get ().target},
    oldTime {directNow.get ().time}
{
	QCPP_VM ();
	directNow.get () = DirectHit {targ.ofs (), G->time};
	// (T_RadiusDamage's own, set before a rocket's: its limbs near it may pop)
	G->vr_limb_blast_at = E (inflictor)->origin;
	G->vr_limb_blast_by = attacker;
	G->vr_limb_blast_time = G->time;
}
DirectScope::~DirectScope ()
{
	directNow.get () = DirectHit {oldTarget, oldTime};
}
bool direct (Ent targ)
{
	QCPP_VM ();
	return directNow.get ().time == G->time && directNow.get ().target == targ.ofs () && targ != G->world;
}

bool active ()
{
	QCPP_VM ();
	return blastNow.get ().time == G->time;
}

bool velocity (Ent self, glm::vec3& v)
{
	const glm::vec3 away = self->origin - blastNow.get ().centre;
	if (!active () || qbi::vlen (away) < 1.0f)
		return false;
	const glm::vec3 dir = qbi::normalize (away);
	const float speed = 200.0f + 150.0f * qbi::random ();
	v = dir * speed;
	v.x += 60.0f * qc::crandom ();
	v.y += 60.0f * qc::crandom ();
	v.z = qbi::max_ (v.z, 0.0f) + 60.0f + 60.0f * qbi::random (); // (a little lift: an arc, not a slide)
	return true;
}
} // namespace gibblast

namespace qc
{
// player.qc:777
glm::vec3 VelocityForDamage (Ent self, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VelocityForDamage);
	float t3;
	glm::vec3 v, v0;
	// (gibblast: thrown by a blast, away from its centre: an explosive box stands still, and its gibs only went up)
	const bool blast = gibblast::velocity (self, v);
	// if(vlen(damage_inflictor.velocity)>0)
	t3 = qbi::vlen (E (G->damage_inflictor)->velocity) > 0.0f;
	if (blast)
	{
	}
	else if (QI (t3))
	{
		// v = 0.2 * damage_inflictor.velocity;
		v = 0.200000003f * E (G->damage_inflictor)->velocity;
		// v = v + (25 * normalize(self.origin-damage_inflictor.origin));
		v0 = 25.0f * qbi::normalize (self->origin - E (G->damage_inflictor)->origin);
		v = v + v0;
		// v_z = 100 + 100 * random();
		t3 = 100.0f * qbi::random ();
		v.z = 100.0f + t3;
		// v_x = v_x + (50 * crandom());
		t3 = 50.0f * qc::crandom ();
		v.x = v.x + t3;
		// v_y = v_y + (50 * crandom());
		t3 = 50.0f * qc::crandom ();
		v.y = v.y + t3;
		// else
		// v_x = 100 * crandom();
	}
	else
	{
		v.x = 100.0f * qc::crandom ();
		// v_y = 100 * crandom();
		v.y = 100.0f * qc::crandom ();
		// v_z = 200 + 100 * random();
		t3 = 100.0f * qbi::random ();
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
		v = v * (blast ? 3.0f : 10.0f); // (a blast's: 10 sent them over 2000 units a second)
		// if(vr_gib_speed > 0)
	}
	if (G->vr_gib_speed > 0.0f)
	{
		// v = v * vr_gib_speed;
		v = v * G->vr_gib_speed;
	}
	// return v;
	return v;
}

// player.qc:819
void ThrowGib (Ent self, Str gibname, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ThrowGib);
	float t0;
	int new_, t1;
	// if(!VR_Limb_GibsWanted())
	t0 = qc::VR_Limb_GibsWanted (self);
	if (!QI (t0))
	{
		// return; // VR: its own limbs thrown instead (vr_gib_limbs 2; vr_limbs.qc)
		return;
	}
	// new = spawn();
	new_ = bi::spawn ().ofs ();
	// new.origin = self.origin;
	Ent (new_).set (&qfields::origin, self->origin);
	// setmodel(new, gibname);
	bi::setmodel (Ent (new_), gibname);
	// setsize(new, '0 0 0', '0 0 0');
	bi::setsize (Ent (new_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// new.velocity = VR_Gore_Fling(VelocityForDamage(dm)); // VR: harder with vr_gore 2
	Ent (new_).set (&qfields::velocity, qc::VR_Gore_Fling (qc::VelocityForDamage (self, dm)));
	// new.movetype = MOVETYPE_BOUNCE;
	Ent (new_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// new.solid = SOLID_NOT;
	Ent (new_).set (&qfields::solid, 0.0f);
	// new.avelocity_x = random()*600;
	t0 = qbi::random () * 600.0f;
	QSETF (new_, fld::avelocity_x, 189124, t0);
	// new.avelocity_y = random()*600;
	t0 = qbi::random () * 600.0f;
	QSETF (new_, fld::avelocity_y, 189128, t0);
	// new.avelocity_z = random()*600;
	t0 = qbi::random () * 600.0f;
	QSETF (new_, fld::avelocity_z, 189132, t0);
	// new.think = SUB_Remove;
	Ent (new_).set (&qfields::think, G->SUB_Remove);
	// new.ltime = time;
	Ent (new_).set (&qfields::ltime, G->time);
	// new.nextthink = time + 10 + random()*10;
	t0 = G->time + 10.0f;
	t1 = QI (qbi::random () * 10.0f);
	t0 = t0 + QF (t1);
	Ent (new_).set (&qfields::nextthink, t0);
	// new.frame = 0;
	Ent (new_).set (&qfields::frame, 0.0f);
	// new.flags = 0;
	Ent (new_).set (&qfields::flags, 0.0f);
	// new.stl_notice = STL_NOTICE_BODY; // QVR: monsters seeing it are alerted (vr_stealth.qc)
	Ent (new_).set (&qfields::stl_notice, G->TRUE_);
	// VR_MakeGibGrabbable(new);
	qc::VR_MakeGibGrabbable (Ent (new_));
	// VR_Gib_MakeDestroyable(new, 1);
	qc::VR_Gib_MakeDestroyable (Ent (new_), 1.0f);
	// VR_SmallGib_CarryMults(self, new); // VR: it carries this monster's small gib and brain counts (vr_smallgibs.qc)
	qc::VR_SmallGib_CarryMults (self, Ent (new_));
	// VR_Gore_WatchFling(new); // VR: it may stick to a ceiling or a wall (vr_gore_stick)
	qc::VR_Gore_WatchFling (Ent (new_));
	// particle2(self.origin, new.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	bi::particle2 (self->origin, E (new_)->velocity, G->TRUE_, 40.0f);
	// };
}

// player.qc:853
void HeadThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HeadThink);
	float t0;
	// self.nextthink = time + 10;
	self.set (&qfields::nextthink, G->time + 10.0f);
	// self.think = monster_check_remove_corpse;
	self.set (&qfields::think, G->monster_check_remove_corpse);
	// if(world.worldtype != 2 && cvar_hget(cvarh_vr_head_flies))
	t0 = E (G->world)->worldtype != 2.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_head_flies);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if(random()<0.1)
		t0 = qbi::random () < 0.100000001f;
		if (QI (t0))
		{
			// sound(self, 6, "misc/flys.wav", 0.7, ATTN_STATIC);
			qc::sound (self, 6.0f, qstr::misc_flys_wav, 0.699999988f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// self.vr_flies = TRUE; // QVR: it loops; stopped when the head goes (VR_Head_StopFlies, vr_carry.qc)
			self.set (&qfields::vr_flies, G->TRUE_);
			// dprint("head: flies at "); dprint(vtos(self.origin)); dprint("\n");
			game::dprint (qstr::head_flies_at, self->origin, qstr::nl);
		}
		// };
	}
}

// player.qc:871
void ThrowHead (Ent self, Str gibname, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ThrowHead);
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
	bi::dprint (bi::sprintf (qstr::gibbed_s_gib_speed_x_2f, self->classname.bits (), ternary));
	// VR_Gore_Gibbed(); // VR: blood all round (vr_gore, vr_carry.qc)
	qc::VR_Gore_Gibbed (self);
	// VR_SmallGib_Gibbed(dm); // VR: and small gibs (vr_smallgibs.qc)
	qc::VR_SmallGib_Gibbed (self, dm);
	// if(self.vr_ar_type > 0)
	if (self->vr_ar_type > 0.0f)
	{
		// VR_AgArmor_Shed(self, dm); // VR: and its armour's plates left, flying off (vr_agarmor.qc; before its limbs go)
		qc::VR_AgArmor_Shed (self, self, dm);
	}
	// VR_Limb_GibAll(dm); // VR: and its own limbs (vr_gib_limbs; vr_limbs.qc)
	qc::VR_Limb_GibAll (self, dm);
	// setmodel(self, gibname);
	bi::setmodel (self, ((int)self->flags & (int)G->FL_MONSTER_) ? qc::VR_Decap_OwnHead (self, gibname) : gibname);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// self.nextthink = time + 1.5;
	self.set (&qfields::nextthink, G->time + 1.5f);
	// self.movetype = MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.view_ofs = '0 0 8';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 8.0f));
	// setsize(self, '-10 -10 0', '10 10 10');
	bi::setsize (self, glm::vec3 (-10.0f, -10.0f, 0.0f), glm::vec3 (10.0f, 10.0f, 10.0f));
	// self.velocity = VelocityForDamage(dm);
	self.set (&qfields::velocity, qc::VelocityForDamage (self, dm));
	// self.origin_z = self.origin_z - 24;
	QSETF (self, fld::origin_z, 189246, self->origin.z - 24.0f);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.avelocity = crandom() * '0 600 0';
	v0 = qc::crandom () * glm::vec3 (0.0f, 600.0f, 0.0f);
	QSETV3 (self, fld::avelocity_x, 189256, v0);
	// self.gorging = TRUE;
	self.set (&qfields::gorging, G->TRUE_);
	// self.think = HeadThink;
	self.set (&qfields::think, G->HeadThink);
	// self.vr_corpse = 0; // VR: a head, no longer a corpse (vr_corpse_gib; a gremlin gorged on it)
	self.set (&qfields::vr_corpse, 0.0f);
	// self.vr_corpse_dying = 0; // (nor a body dying: vr_corpse_dying)
	self.set (&qfields::vr_corpse_dying, 0.0f);
	// self.vr_corpse_placed = 0; // (nor a mapper's corpse: vr_mg_corpses.qc)
	self.set (&qfields::vr_corpse_placed, 0.0f);
	// VR_MakeGibGrabbable(self);
	qc::VR_MakeGibGrabbable (self);
	// VR_Gib_MakeDestroyable(self, 1.5);
	qc::VR_Gib_MakeDestroyable (self, 1.5f);
	// VR_Gore_WatchFling(self); // VR: it may stick to a ceiling or a wall (vr_gore_stick)
	qc::VR_Gore_WatchFling (self);
	// particle2(self.origin, self.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	bi::particle2 (self->origin, self->velocity, G->TRUE_, 40.0f);
	// };
}

// player.qc:909
void GibPlayer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GibPlayer);
	int t0;
	// ThrowHead ("progs/h_player.mdl", self.health);
	qc::ThrowHead (self, qstr::progs_h_player_mdl, self->health);
	// ThrowGib("progs/gib1.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
	// ThrowGib("progs/gib2.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
	// ThrowGib("progs/gib3.mdl", self.health);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// if(damage_attacker.classname == "teledeath")
	if (QCPP_SEQ (E (G->damage_attacker)->classname, qstr::teledeath))
	{
		// sound(self, CHAN_VOICE, "player/teledth1.wav", 1, ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_teledth1_wav, 1.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// if(damage_attacker.classname == "teledeath2")
	if (QCPP_SEQ (E (G->damage_attacker)->classname, qstr::teledeath2))
	{
		// sound(self, CHAN_VOICE, "player/teledth1.wav", 1, ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_teledth1_wav, 1.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// if(random() < 0.5)
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "player/gib.wav", 1, ATTN_NONE);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_gib_wav, 1.0f, G->cVR_OffHand);
		// };
		return;
	}
	// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NONE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->cVR_OffHand);
	// };
}

// player.qc:939
void PlayerDie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerDie);
	const Ent self = game::self ();
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float i, t0;
	// if(MGH_Active()) self.MGH_killspree=0;
	t0 = qc::MGH_Active () != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::MGH_killspree, 0.0f);
	}
	// VR_FlatDual_Die(); // QVR: a flat-screen dual reload under way dropped (its guns where they are: a hand or a holster)
	qc::VR_FlatDual_Die ();
	// VR_ItemUtil_EntDelItem(self, IID_INVISIBILITY);
	qc::VR_ItemUtil_EntDelItem (G->self, G->AID_PLASMA_);
	// VR_ItemUtil_EntDelItem(self, IID_INVULNERABILITY);
	qc::VR_ItemUtil_EntDelItem (G->self, G->FL_CLIENT_);
	// VR_ItemUtil_EntDelItem(self, IID_SUIT);
	qc::VR_ItemUtil_EntDelItem (G->self, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// VR_ItemUtil_EntDelItem(self, IID_QUAD);
	qc::VR_ItemUtil_EntDelItem (G->self, G->MOVETYPE_BOUNCE_);
	// self.invisible_finished = 0;    // don't die as eyes
	self.set (&qfields::invisible_finished, 0.0f);
	// self.invincible_finished = 0;
	self.set (&qfields::invincible_finished, 0.0f);
	// self.super_damage_finished = 0;
	self.set (&qfields::super_damage_finished, 0.0f);
	// self.radsuit_finished = 0;
	self.set (&qfields::radsuit_finished, 0.0f);
	// self.lavasuit_finished = 0;
	self.set (&qfields::lavasuit_finished, 0.0f);
	// self.wetsuit_finished = 0;
	self.set (&qfields::wetsuit_finished, 0.0f);
	// self.effects = 0;    // 1998-07-23 Glowing corpse of players which had quad/pentagram until respawn fix by Maddes
	self.set (&qfields::effects, 0.0f);
	// self.modelindex = modelindex_player;    // don't use eyes
	self.set (&qfields::modelindex, G->modelindex_player);
	// self.empathy_finished = 0;
	self.set (&qfields::empathy_finished, 0.0f);
	// self.gravity = 1.0;
	self.set (&qfields::gravity, 1.0f);
	// self.shield_finished = 0;
	self.set (&qfields::shield_finished, 0.0f);
	// self.antigrav_finished = 0;
	self.set (&qfields::antigrav_finished, 0.0f);
	// VR_ItemUtil_EntDelItem(self, IID_EMPATHY_SHIELDS);
	qc::VR_ItemUtil_EntDelItem (G->self, G->IID_EMPATHY_SHIELDS_);
	// if((deathmatch || coop) && !MGH_Active())
	t0 = G->deathmatch || G->coop;
	if (QI (t0))
	{
		t1 = !qc::MGH_Active ();
	}
	if (t0 && t1)
	{
		// DropBackpack();
		qc::DropBackpack (self);
		// TeamDropFlagOfPlayer(self);
		qc::TeamDropFlagOfPlayer (G->self);
		// DropRune();
		qc::DropRune (self);
		// VR_DeathDrops(self); // every weapon as it was: its flags (the dagger) and its record (vr_wpnholster.qc)
		qc::VR_DeathDrops (G->self);
	}
	// if(self.ctf_killed == 2)
	if (self->ctf_killed == 2.0f)
	{
		// self.ctf_killed = 0;
		self.set (&qfields::ctf_killed, 0.0f);
		// else
		// self.ctf_killed = 1;
	}
	else
	{
		self.set (&qfields::ctf_killed, 1.0f);
		// self.weaponmodel = "";
	}
	self.set (&qfields::weaponmodel, qstr::empty);
	// self.weaponmodel2 = "";
	self.set (&qfields::weaponmodel2, qstr::empty);
	// self.view_ofs = '0 0 -8';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -8.0f));
	// self.deadflag = DEAD_DYING;
	self.set (&qfields::deadflag, G->TRUE_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.movetype = MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.think2 = SUB_Null;
	self.set (&qfields::think2, G->SUB_Null);
	// if(VR_DeathDoll_Make(self))
	t0 = qc::VR_DeathDoll_Make (G->self) != 0.0f;
	if (QI (t0))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// else if(self.velocity_z < 10)
	}
	else if (self->velocity.z < 10.0f)
	{
		// self.velocity_z = self.velocity_z + random()*300;
		t0 = self->velocity.z;
		t1 = qbi::random () * 300.0f;
		t0 = t0 + t1;
		QSETF (G->self, fld::velocity_z, 189434, t0);
	}
	qc::VR_ARENA_Fell (self); // (a co-op arena: down until the wave is cleared -- vr_arena_coop.cpp)
	// if(self.health < -40)
	if (self->health < -40.0f)
	{
		// GibPlayer();
		qc::GibPlayer (self);
		// return;
		return;
	}
	// DeathSound();
	qc::DeathSound (self);
	// self.angles_x = 0;
	QSETF (G->self, fld::angles_x, 189442, 0.0f);
	// self.angles_z = 0;
	QSETF (G->self, fld::angles_z, 189444, 0.0f);
	// if(self.weapon == WID_AXE)
	if (self->weapon == 2.0f)
	{
		// player_die_ax1();
		qc::player_die_ax1 ();
		// return;
		return;
	}
	// i = cvar_hget(cvarh_temp1);
	i = qbi::cvar_hget (G->cvarh_temp1);
	// if(!i)
	if (!QI (i))
	{
		// i = 1 + floor(random()*6);
		i = 1.0f + qbi::floor (qbi::random () * 6.0f);
	}
	// if(i == 1)
	if (i == 1.0f)
	{
		// player_diea1();
		qc::player_diea1 ();
		// };
		return;
	}
	// else if(i == 2)
	if (i == 2.0f)
	{
		// player_dieb1();
		qc::player_dieb1 ();
		// };
		return;
	}
	// else if(i == 3)
	if (i == 3.0f)
	{
		// player_diec1();
		qc::player_diec1 ();
		// };
		return;
	}
	// else if(i == 4)
	if (i == 4.0f)
	{
		// player_died1();
		qc::player_died1 ();
		// };
		return;
	}
	// player_diee1();
	qc::player_diee1 ();
	// };
}

// player.qc:1042
void set_suicide_frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::set_suicide_frame);
	// if(self.model != "progs/player.mdl")
	if (QI (QCPP_SNE (self->model, qstr::progs_player_mdl)))
	{
		// return;    // allready gibbed
		return;
	}
	// self.frame = $deatha11;
	self.set (&qfields::frame, 60.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.deadflag = DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// };
}

// player.qc:1053
void player_diea1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea1);
	// void()    player_diea1    =    [    $deatha1,    player_diea2    ] {};
	game::self ().state (50.0f, G->player_diea2);
}

// player.qc:1054
void player_diea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea2);
	// void()    player_diea2    =    [    $deatha2,    player_diea3    ] {};
	game::self ().state (51.0f, G->player_diea3);
}

// player.qc:1055
void player_diea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea3);
	// void()    player_diea3    =    [    $deatha3,    player_diea4    ] {};
	game::self ().state (52.0f, G->player_diea4);
}

// player.qc:1056
void player_diea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea4);
	// void()    player_diea4    =    [    $deatha4,    player_diea5    ] {};
	game::self ().state (53.0f, G->player_diea5);
}

// player.qc:1057
void player_diea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea5);
	// void()    player_diea5    =    [    $deatha5,    player_diea6    ] {};
	game::self ().state (54.0f, G->player_diea6);
}

// player.qc:1058
void player_diea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea6);
	// void()    player_diea6    =    [    $deatha6,    player_diea7    ] {};
	game::self ().state (55.0f, G->player_diea7);
}

// player.qc:1059
void player_diea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea7);
	// void()    player_diea7    =    [    $deatha7,    player_diea8    ] {};
	game::self ().state (56.0f, G->player_diea8);
}

// player.qc:1060
void player_diea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea8);
	// void()    player_diea8    =    [    $deatha8,    player_diea9    ] {};
	game::self ().state (57.0f, G->player_diea9);
}

// player.qc:1061
void player_diea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea9);
	// void()    player_diea9    =    [    $deatha9,    player_diea10    ] {};
	game::self ().state (58.0f, G->player_diea10);
}

// player.qc:1062
void player_diea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea10);
	// void()    player_diea10    =    [    $deatha10,    player_diea11    ] {};
	game::self ().state (59.0f, G->player_diea11);
}

// player.qc:1063
void player_diea11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diea11);
	// void()    player_diea11    =    [    $deatha11,    player_diea11 ] {PlayerDead(); };
	self.state (60.0f, G->player_diea11);
	qc::PlayerDead (self);
}

// player.qc:1065
void player_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb1);
	// void()    player_dieb1    =    [    $deathb1,    player_dieb2    ] {};
	game::self ().state (61.0f, G->player_dieb2);
}

// player.qc:1066
void player_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb2);
	// void()    player_dieb2    =    [    $deathb2,    player_dieb3    ] {};
	game::self ().state (62.0f, G->player_dieb3);
}

// player.qc:1067
void player_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb3);
	// void()    player_dieb3    =    [    $deathb3,    player_dieb4    ] {};
	game::self ().state (63.0f, G->player_dieb4);
}

// player.qc:1068
void player_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb4);
	// void()    player_dieb4    =    [    $deathb4,    player_dieb5    ] {};
	game::self ().state (64.0f, G->player_dieb5);
}

// player.qc:1069
void player_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb5);
	// void()    player_dieb5    =    [    $deathb5,    player_dieb6    ] {};
	game::self ().state (65.0f, G->player_dieb6);
}

// player.qc:1070
void player_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb6);
	// void()    player_dieb6    =    [    $deathb6,    player_dieb7    ] {};
	game::self ().state (66.0f, G->player_dieb7);
}

// player.qc:1071
void player_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb7);
	// void()    player_dieb7    =    [    $deathb7,    player_dieb8    ] {};
	game::self ().state (67.0f, G->player_dieb8);
}

// player.qc:1072
void player_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb8);
	// void()    player_dieb8    =    [    $deathb8,    player_dieb9    ] {};
	game::self ().state (68.0f, G->player_dieb9);
}

// player.qc:1073
void player_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_dieb9);
	// void()    player_dieb9    =    [    $deathb9,    player_dieb9    ] {PlayerDead(); };
	self.state (69.0f, G->player_dieb9);
	qc::PlayerDead (self);
}

// player.qc:1075
void player_diec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec1);
	// void()    player_diec1    =    [    $deathc1,    player_diec2    ] {};
	game::self ().state (70.0f, G->player_diec2);
}

// player.qc:1076
void player_diec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec2);
	// void()    player_diec2    =    [    $deathc2,    player_diec3    ] {};
	game::self ().state (71.0f, G->player_diec3);
}

// player.qc:1077
void player_diec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec3);
	// void()    player_diec3    =    [    $deathc3,    player_diec4    ] {};
	game::self ().state (72.0f, G->player_diec4);
}

// player.qc:1078
void player_diec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec4);
	// void()    player_diec4    =    [    $deathc4,    player_diec5    ] {};
	game::self ().state (73.0f, G->player_diec5);
}

// player.qc:1079
void player_diec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec5);
	// void()    player_diec5    =    [    $deathc5,    player_diec6    ] {};
	game::self ().state (74.0f, G->player_diec6);
}

// player.qc:1080
void player_diec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec6);
	// void()    player_diec6    =    [    $deathc6,    player_diec7    ] {};
	game::self ().state (75.0f, G->player_diec7);
}

// player.qc:1081
void player_diec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec7);
	// void()    player_diec7    =    [    $deathc7,    player_diec8    ] {};
	game::self ().state (76.0f, G->player_diec8);
}

// player.qc:1082
void player_diec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec8);
	// void()    player_diec8    =    [    $deathc8,    player_diec9    ] {};
	game::self ().state (77.0f, G->player_diec9);
}

// player.qc:1083
void player_diec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec9);
	// void()    player_diec9    =    [    $deathc9,    player_diec10    ] {};
	game::self ().state (78.0f, G->player_diec10);
}

// player.qc:1084
void player_diec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec10);
	// void()    player_diec10    =    [    $deathc10,    player_diec11    ] {};
	game::self ().state (79.0f, G->player_diec11);
}

// player.qc:1085
void player_diec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec11);
	// void()    player_diec11    =    [    $deathc11,    player_diec12    ] {};
	game::self ().state (80.0f, G->player_diec12);
}

// player.qc:1086
void player_diec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec12);
	// void()    player_diec12    =    [    $deathc12,    player_diec13    ] {};
	game::self ().state (81.0f, G->player_diec13);
}

// player.qc:1087
void player_diec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec13);
	// void()    player_diec13    =    [    $deathc13,    player_diec14    ] {};
	game::self ().state (82.0f, G->player_diec14);
}

// player.qc:1088
void player_diec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec14);
	// void()    player_diec14    =    [    $deathc14,    player_diec15    ] {};
	game::self ().state (83.0f, G->player_diec15);
}

// player.qc:1089
void player_diec15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diec15);
	// void()    player_diec15    =    [    $deathc15,    player_diec15 ] {PlayerDead(); };
	self.state (84.0f, G->player_diec15);
	qc::PlayerDead (self);
}

// player.qc:1091
void player_died1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died1);
	// void()    player_died1    =    [    $deathd1,    player_died2    ] {};
	game::self ().state (85.0f, G->player_died2);
}

// player.qc:1092
void player_died2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died2);
	// void()    player_died2    =    [    $deathd2,    player_died3    ] {};
	game::self ().state (86.0f, G->player_died3);
}

// player.qc:1093
void player_died3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died3);
	// void()    player_died3    =    [    $deathd3,    player_died4    ] {};
	game::self ().state (87.0f, G->player_died4);
}

// player.qc:1094
void player_died4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died4);
	// void()    player_died4    =    [    $deathd4,    player_died5    ] {};
	game::self ().state (88.0f, G->player_died5);
}

// player.qc:1095
void player_died5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died5);
	// void()    player_died5    =    [    $deathd5,    player_died6    ] {};
	game::self ().state (89.0f, G->player_died6);
}

// player.qc:1096
void player_died6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died6);
	// void()    player_died6    =    [    $deathd6,    player_died7    ] {};
	game::self ().state (90.0f, G->player_died7);
}

// player.qc:1097
void player_died7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died7);
	// void()    player_died7    =    [    $deathd7,    player_died8    ] {};
	game::self ().state (91.0f, G->player_died8);
}

// player.qc:1098
void player_died8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died8);
	// void()    player_died8    =    [    $deathd8,    player_died9    ] {};
	game::self ().state (92.0f, G->player_died9);
}

// player.qc:1099
void player_died9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_died9);
	// void()    player_died9    =    [    $deathd9,    player_died9    ] {PlayerDead(); };
	self.state (93.0f, G->player_died9);
	qc::PlayerDead (self);
}

// player.qc:1101
void player_diee1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee1);
	// void()    player_diee1    =    [    $deathe1,    player_diee2    ] {};
	game::self ().state (94.0f, G->player_diee2);
}

// player.qc:1102
void player_diee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee2);
	// void()    player_diee2    =    [    $deathe2,    player_diee3    ] {};
	game::self ().state (95.0f, G->player_diee3);
}

// player.qc:1103
void player_diee3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee3);
	// void()    player_diee3    =    [    $deathe3,    player_diee4    ] {};
	game::self ().state (96.0f, G->player_diee4);
}

// player.qc:1104
void player_diee4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee4);
	// void()    player_diee4    =    [    $deathe4,    player_diee5    ] {};
	game::self ().state (97.0f, G->player_diee5);
}

// player.qc:1105
void player_diee5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee5);
	// void()    player_diee5    =    [    $deathe5,    player_diee6    ] {};
	game::self ().state (98.0f, G->player_diee6);
}

// player.qc:1106
void player_diee6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee6);
	// void()    player_diee6    =    [    $deathe6,    player_diee7    ] {};
	game::self ().state (99.0f, G->player_diee7);
}

// player.qc:1107
void player_diee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee7);
	// void()    player_diee7    =    [    $deathe7,    player_diee8    ] {};
	game::self ().state (100.0f, G->player_diee8);
}

// player.qc:1108
void player_diee8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee8);
	// void()    player_diee8    =    [    $deathe8,    player_diee9    ] {};
	game::self ().state (101.0f, G->player_diee9);
}

// player.qc:1109
void player_diee9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_diee9);
	// void()    player_diee9    =    [    $deathe9,    player_diee9    ] {PlayerDead(); };
	self.state (102.0f, G->player_diee9);
	qc::PlayerDead (self);
}

// player.qc:1111
void player_die_ax1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax1);
	// void()    player_die_ax1    =    [    $axdeth1,    player_die_ax2    ] {};
	game::self ().state (41.0f, G->player_die_ax2);
}

// player.qc:1112
void player_die_ax2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax2);
	// void()    player_die_ax2    =    [    $axdeth2,    player_die_ax3    ] {};
	game::self ().state (42.0f, G->player_die_ax3);
}

// player.qc:1113
void player_die_ax3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax3);
	// void()    player_die_ax3    =    [    $axdeth3,    player_die_ax4    ] {};
	game::self ().state (43.0f, G->player_die_ax4);
}

// player.qc:1114
void player_die_ax4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax4);
	// void()    player_die_ax4    =    [    $axdeth4,    player_die_ax5    ] {};
	game::self ().state (44.0f, G->player_die_ax5);
}

// player.qc:1115
void player_die_ax5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax5);
	// void()    player_die_ax5    =    [    $axdeth5,    player_die_ax6    ] {};
	game::self ().state (45.0f, G->player_die_ax6);
}

// player.qc:1116
void player_die_ax6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax6);
	// void()    player_die_ax6    =    [    $axdeth6,    player_die_ax7    ] {};
	game::self ().state (46.0f, G->player_die_ax7);
}

// player.qc:1117
void player_die_ax7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax7);
	// void()    player_die_ax7    =    [    $axdeth7,    player_die_ax8    ] {};
	game::self ().state (47.0f, G->player_die_ax8);
}

// player.qc:1118
void player_die_ax8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax8);
	// void()    player_die_ax8    =    [    $axdeth8,    player_die_ax9    ] {};
	game::self ().state (48.0f, G->player_die_ax9);
}

// player.qc:1119
void player_die_ax9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_die_ax9);
	// void()    player_die_ax9    =    [    $axdeth9,    player_die_ax9    ] {PlayerDead(); };
	self.state (49.0f, G->player_die_ax9);
	qc::PlayerDead (self);
}

// player.qc:1122
void player_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::player_touch);
	float dot, doDamage, t0;
	glm::vec3 vec;
	// if(VR_ItemUtil_EntHasItem(self, IID_SHIELD))
	t0 = qc::VR_ItemUtil_EntHasItem (G->self, G->IID_SHIELD_) != 0.0f;
	if (QI (t0))
	{
		// if(other.classname == "player")
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// vec = normalize(other.origin - self.origin);
			vec = qbi::normalize (E (G->other)->origin - E (G->self)->origin);
			// dot = vec * v_forward;
			dot = qdot (vec, G->v_forward);
			// if(dot < 0.3)
			if (dot < 0.300000012f)
			{
				// return;
				return;
			}
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// other.velocity = v_forward * 500;
			G->other.set (&qfields::velocity, G->v_forward * 500.0f);
			// other.velocity_z = 250;
			QSETF (G->other, fld::velocity_z, 189646, 250.0f);
			// doDamage = FALSE;
			doDamage = G->cVR_OffHand;
			// if(TeamArmorDam(other, self, self, 15))
			t0 = qc::TeamArmorDam (G->other, G->self, G->self, 15.0f) != 0.0f;
			if (QI (t0))
			{
				// if(self.shield_death_time < time)
				if (E (G->self)->shield_death_time < G->time)
				{
					// doDamage = TRUE;
					doDamage = G->TRUE_;
				}
				// if(self.shield_death_time < time)
			}
			if (E (G->self)->shield_death_time < G->time)
			{
				// sound(self,CHAN_WEAPON,"enforcer/enfstop.wav", 1, ATTN_NORM);
				qc::sound (G->self, G->TRUE_, qstr::enforcer_enfstop_wav, 1.0f, G->TRUE_);
				// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
				// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
				qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
				// WriteVec3(MSG_BROADCAST, other.origin);
				qc::WriteVec3 (to::everyoneLossy (), E (G->other)->origin);
				// WriteByte(MSG_BROADCAST, 230);
				qc::WriteByte (to::everyoneLossy (), 230.0f);
				// WriteByte(MSG_BROADCAST, 5);
				qc::WriteByte (to::everyoneLossy (), 5.0f);
				// shield_spawn (self, v_forward);
				qc::shield_spawn (G->self, G->v_forward);
			}
			// if(doDamage)
			if (doDamage != 0.0f)
			{
				// T_Damage(other, self.shield_entity, self.shield_entity, 15);
				qc::T_Damage (G->other,
				              Ent (QI (E (G->self)->shield_entity.bits ())),
				              Ent (QI (E (G->self)->shield_entity.bits ())),
				              15.0f);
			}
			// };
		}
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void player_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::player_stand1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_run ()
{
	float* const qg = qcvm->globals;
	qc::player_run (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_run_no_arg ()
{
	float* const qg = qcvm->globals;
	qc::player_run_no_arg (game::self ());
	QCPP_DONEG ();
}
void doThinkArgFn ()
{
	float* const qg = qcvm->globals;
	qc::doThinkArgFn ();
	QCPP_DONEG ();
}
void doThink2ArgFn ()
{
	float* const qg = qcvm->globals;
	qc::doThink2ArgFn ();
	QCPP_DONEG ();
}
void setThink ()
{
	float* const qg = qcvm->globals;
	qc::setThink (game::self (), F (OFS_PARM0), game::Fn (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void setThinkWithArg ()
{
	float* const qg = qcvm->globals;
	qc::setThinkWithArg (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void setThink2 ()
{
	float* const qg = qcvm->globals;
	qc::setThink2 (game::self (), F (OFS_PARM0), game::Fn (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void setThink2WithArg ()
{
	float* const qg = qcvm->globals;
	qc::setThink2WithArg (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void setHandThinkWithArg ()
{
	float* const qg = qcvm->globals;
	qc::setHandThinkWithArg (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void setHandThink ()
{
	float* const qg = qcvm->globals;
	qc::setHandThink (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void player_shot_pace ()
{
	float* const qg = qcvm->globals;
	qc::player_shot_pace (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_shot1 ()
{
	float* const qg = qcvm->globals;
	qc::player_shot1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_shot2 ()
{
	float* const qg = qcvm->globals;
	qc::player_shot2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_shot3 ()
{
	float* const qg = qcvm->globals;
	qc::player_shot3 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_shot4 ()
{
	float* const qg = qcvm->globals;
	qc::player_shot4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_shot5 ()
{
	float* const qg = qcvm->globals;
	qc::player_shot5 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_shot6 ()
{
	float* const qg = qcvm->globals;
	qc::player_shot6 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axe1 ()
{
	float* const qg = qcvm->globals;
	qc::player_axe1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axe2 ()
{
	float* const qg = qcvm->globals;
	qc::player_axe2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axe3 ()
{
	float* const qg = qcvm->globals;
	qc::player_axe3 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axe4 ()
{
	float* const qg = qcvm->globals;
	qc::player_axe4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axeb1 ()
{
	float* const qg = qcvm->globals;
	qc::player_axeb1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axeb2 ()
{
	float* const qg = qcvm->globals;
	qc::player_axeb2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axeb3 ()
{
	float* const qg = qcvm->globals;
	qc::player_axeb3 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axeb4 ()
{
	float* const qg = qcvm->globals;
	qc::player_axeb4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axec1 ()
{
	float* const qg = qcvm->globals;
	qc::player_axec1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axec2 ()
{
	float* const qg = qcvm->globals;
	qc::player_axec2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axec3 ()
{
	float* const qg = qcvm->globals;
	qc::player_axec3 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axec4 ()
{
	float* const qg = qcvm->globals;
	qc::player_axec4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axed1 ()
{
	float* const qg = qcvm->globals;
	qc::player_axed1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axed2 ()
{
	float* const qg = qcvm->globals;
	qc::player_axed2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axed3 ()
{
	float* const qg = qcvm->globals;
	qc::player_axed3 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_axed4 ()
{
	float* const qg = qcvm->globals;
	qc::player_axed4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_grapple1 ()
{
	float* const qg = qcvm->globals;
	qc::player_grapple1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_grapple2 ()
{
	float* const qg = qcvm->globals;
	qc::player_grapple2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_grapple3 ()
{
	float* const qg = qcvm->globals;
	qc::player_grapple3 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_grapple4 ()
{
	float* const qg = qcvm->globals;
	qc::player_grapple4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_grapple5 ()
{
	float* const qg = qcvm->globals;
	qc::player_grapple5 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_nail_BaseImpl ()
{
	float* const qg = qcvm->globals;
	qc::player_nail_BaseImpl (F (OFS_PARM0),
	                          F (OFS_PARM1),
	                          F (OFS_PARM2),
	                          game::Fn (I (OFS_PARM3)),
	                          F (OFS_PARM4),
	                          game::Fn (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void player_nail_Impl ()
{
	float* const qg = qcvm->globals;
	qc::player_nail_Impl (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), game::Fn (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void player_nail1 ()
{
	float* const qg = qcvm->globals;
	qc::player_nail1 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_nail2 ()
{
	float* const qg = qcvm->globals;
	qc::player_nail2 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_lava_nail_Impl ()
{
	float* const qg = qcvm->globals;
	qc::player_lava_nail_Impl (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), game::Fn (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void player_lava_nail1 ()
{
	float* const qg = qcvm->globals;
	qc::player_lava_nail1 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_lava_nail2 ()
{
	float* const qg = qcvm->globals;
	qc::player_lava_nail2 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_light_Impl ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::player_light_Impl (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
}
void player_light1 ()
{
	float* const qg = qcvm->globals;
	qc::player_light1 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_light2 ()
{
	float* const qg = qcvm->globals;
	qc::player_light2 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_hammer1 ()
{
	float* const qg = qcvm->globals;
	qc::player_hammer1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_hammer2 ()
{
	float* const qg = qcvm->globals;
	qc::player_hammer2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_hammer3 ()
{
	float* const qg = qcvm->globals;
	qc::player_hammer3 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_hammer4 ()
{
	float* const qg = qcvm->globals;
	qc::player_hammer4 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_hammer5 ()
{
	float* const qg = qcvm->globals;
	qc::player_hammer5 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_hammer6 ()
{
	float* const qg = qcvm->globals;
	qc::player_hammer6 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_mjolnir1 ()
{
	float* const qg = qcvm->globals;
	qc::player_mjolnir1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_mjolnir2 ()
{
	float* const qg = qcvm->globals;
	qc::player_mjolnir2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_mjolnir3 ()
{
	float* const qg = qcvm->globals;
	qc::player_mjolnir3 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_mjolnir4 ()
{
	float* const qg = qcvm->globals;
	qc::player_mjolnir4 (F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_mjolnir5 ()
{
	float* const qg = qcvm->globals;
	qc::player_mjolnir5 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_mjolnir6 ()
{
	float* const qg = qcvm->globals;
	qc::player_mjolnir6 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_laser_Impl ()
{
	float* const qg = qcvm->globals;
	qc::player_laser_Impl (game::self (), F (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void player_laser1 ()
{
	float* const qg = qcvm->globals;
	qc::player_laser1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_laser2 ()
{
	float* const qg = qcvm->globals;
	qc::player_laser2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_laser3 ()
{
	float* const qg = qcvm->globals;
	qc::player_laser3 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_laser4 ()
{
	float* const qg = qcvm->globals;
	qc::player_laser4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_rocket1 ()
{
	float* const qg = qcvm->globals;
	qc::player_rocket1 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_rocket2 ()
{
	float* const qg = qcvm->globals;
	qc::player_rocket2 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_rocket3 ()
{
	float* const qg = qcvm->globals;
	qc::player_rocket3 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_rocket4 ()
{
	float* const qg = qcvm->globals;
	qc::player_rocket4 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_rocket5 ()
{
	float* const qg = qcvm->globals;
	qc::player_rocket5 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void player_rocket6 ()
{
	float* const qg = qcvm->globals;
	qc::player_rocket6 (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void PainSound ()
{
	float* const qg = qcvm->globals;
	qc::PainSound (game::self ());
	QCPP_DONEG ();
}
void player_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::player_pain1 (game::self ());
	QCPP_DONEG ();
}
void player_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::player_pain2 ();
	QCPP_DONEG ();
}
void player_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::player_pain3 ();
	QCPP_DONEG ();
}
void player_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::player_pain4 ();
	QCPP_DONEG ();
}
void player_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::player_pain5 ();
	QCPP_DONEG ();
}
void player_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::player_pain6 ();
	QCPP_DONEG ();
}
void player_axpain1 ()
{
	float* const qg = qcvm->globals;
	qc::player_axpain1 (game::self ());
	QCPP_DONEG ();
}
void player_axpain2 ()
{
	float* const qg = qcvm->globals;
	qc::player_axpain2 ();
	QCPP_DONEG ();
}
void player_axpain3 ()
{
	float* const qg = qcvm->globals;
	qc::player_axpain3 ();
	QCPP_DONEG ();
}
void player_axpain4 ()
{
	float* const qg = qcvm->globals;
	qc::player_axpain4 ();
	QCPP_DONEG ();
}
void player_axpain5 ()
{
	float* const qg = qcvm->globals;
	qc::player_axpain5 ();
	QCPP_DONEG ();
}
void player_axpain6 ()
{
	float* const qg = qcvm->globals;
	qc::player_axpain6 ();
	QCPP_DONEG ();
}
void player_pain ()
{
	float* const qg = qcvm->globals;
	qc::player_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DeathBubblesSpawn ()
{
	float* const qg = qcvm->globals;
	qc::DeathBubblesSpawn (game::self ());
	QCPP_DONEG ();
}
void DeathBubbles ()
{
	float* const qg = qcvm->globals;
	qc::DeathBubbles (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void DeathSound ()
{
	float* const qg = qcvm->globals;
	qc::DeathSound (game::self ());
	QCPP_DONEG ();
}
void PlayerDead ()
{
	float* const qg = qcvm->globals;
	qc::PlayerDead (game::self ());
	QCPP_DONEG ();
}
void VelocityForDamage ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VelocityForDamage (game::self (), F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void ThrowGib ()
{
	float* const qg = qcvm->globals;
	qc::ThrowGib (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void HeadThink ()
{
	float* const qg = qcvm->globals;
	qc::HeadThink (game::self ());
	QCPP_DONEG ();
}
void ThrowHead ()
{
	float* const qg = qcvm->globals;
	qc::ThrowHead (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void GibPlayer ()
{
	float* const qg = qcvm->globals;
	qc::GibPlayer (game::self ());
	QCPP_DONEG ();
}
void PlayerDie ()
{
	float* const qg = qcvm->globals;
	qc::PlayerDie ();
	QCPP_DONEG ();
}
void set_suicide_frame ()
{
	float* const qg = qcvm->globals;
	qc::set_suicide_frame (game::self ());
	QCPP_DONEG ();
}
void player_diea1 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea1 ();
	QCPP_DONEG ();
}
void player_diea2 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea2 ();
	QCPP_DONEG ();
}
void player_diea3 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea3 ();
	QCPP_DONEG ();
}
void player_diea4 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea4 ();
	QCPP_DONEG ();
}
void player_diea5 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea5 ();
	QCPP_DONEG ();
}
void player_diea6 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea6 ();
	QCPP_DONEG ();
}
void player_diea7 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea7 ();
	QCPP_DONEG ();
}
void player_diea8 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea8 ();
	QCPP_DONEG ();
}
void player_diea9 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea9 ();
	QCPP_DONEG ();
}
void player_diea10 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea10 ();
	QCPP_DONEG ();
}
void player_diea11 ()
{
	float* const qg = qcvm->globals;
	qc::player_diea11 (game::self ());
	QCPP_DONEG ();
}
void player_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb1 ();
	QCPP_DONEG ();
}
void player_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb2 ();
	QCPP_DONEG ();
}
void player_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb3 ();
	QCPP_DONEG ();
}
void player_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb4 ();
	QCPP_DONEG ();
}
void player_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb5 ();
	QCPP_DONEG ();
}
void player_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb6 ();
	QCPP_DONEG ();
}
void player_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb7 ();
	QCPP_DONEG ();
}
void player_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb8 ();
	QCPP_DONEG ();
}
void player_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::player_dieb9 (game::self ());
	QCPP_DONEG ();
}
void player_diec1 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec1 ();
	QCPP_DONEG ();
}
void player_diec2 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec2 ();
	QCPP_DONEG ();
}
void player_diec3 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec3 ();
	QCPP_DONEG ();
}
void player_diec4 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec4 ();
	QCPP_DONEG ();
}
void player_diec5 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec5 ();
	QCPP_DONEG ();
}
void player_diec6 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec6 ();
	QCPP_DONEG ();
}
void player_diec7 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec7 ();
	QCPP_DONEG ();
}
void player_diec8 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec8 ();
	QCPP_DONEG ();
}
void player_diec9 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec9 ();
	QCPP_DONEG ();
}
void player_diec10 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec10 ();
	QCPP_DONEG ();
}
void player_diec11 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec11 ();
	QCPP_DONEG ();
}
void player_diec12 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec12 ();
	QCPP_DONEG ();
}
void player_diec13 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec13 ();
	QCPP_DONEG ();
}
void player_diec14 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec14 ();
	QCPP_DONEG ();
}
void player_diec15 ()
{
	float* const qg = qcvm->globals;
	qc::player_diec15 (game::self ());
	QCPP_DONEG ();
}
void player_died1 ()
{
	float* const qg = qcvm->globals;
	qc::player_died1 ();
	QCPP_DONEG ();
}
void player_died2 ()
{
	float* const qg = qcvm->globals;
	qc::player_died2 ();
	QCPP_DONEG ();
}
void player_died3 ()
{
	float* const qg = qcvm->globals;
	qc::player_died3 ();
	QCPP_DONEG ();
}
void player_died4 ()
{
	float* const qg = qcvm->globals;
	qc::player_died4 ();
	QCPP_DONEG ();
}
void player_died5 ()
{
	float* const qg = qcvm->globals;
	qc::player_died5 ();
	QCPP_DONEG ();
}
void player_died6 ()
{
	float* const qg = qcvm->globals;
	qc::player_died6 ();
	QCPP_DONEG ();
}
void player_died7 ()
{
	float* const qg = qcvm->globals;
	qc::player_died7 ();
	QCPP_DONEG ();
}
void player_died8 ()
{
	float* const qg = qcvm->globals;
	qc::player_died8 ();
	QCPP_DONEG ();
}
void player_died9 ()
{
	float* const qg = qcvm->globals;
	qc::player_died9 (game::self ());
	QCPP_DONEG ();
}
void player_diee1 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee1 ();
	QCPP_DONEG ();
}
void player_diee2 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee2 ();
	QCPP_DONEG ();
}
void player_diee3 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee3 ();
	QCPP_DONEG ();
}
void player_diee4 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee4 ();
	QCPP_DONEG ();
}
void player_diee5 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee5 ();
	QCPP_DONEG ();
}
void player_diee6 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee6 ();
	QCPP_DONEG ();
}
void player_diee7 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee7 ();
	QCPP_DONEG ();
}
void player_diee8 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee8 ();
	QCPP_DONEG ();
}
void player_diee9 ()
{
	float* const qg = qcvm->globals;
	qc::player_diee9 (game::self ());
	QCPP_DONEG ();
}
void player_die_ax1 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax1 ();
	QCPP_DONEG ();
}
void player_die_ax2 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax2 ();
	QCPP_DONEG ();
}
void player_die_ax3 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax3 ();
	QCPP_DONEG ();
}
void player_die_ax4 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax4 ();
	QCPP_DONEG ();
}
void player_die_ax5 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax5 ();
	QCPP_DONEG ();
}
void player_die_ax6 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax6 ();
	QCPP_DONEG ();
}
void player_die_ax7 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax7 ();
	QCPP_DONEG ();
}
void player_die_ax8 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax8 ();
	QCPP_DONEG ();
}
void player_die_ax9 ()
{
	float* const qg = qcvm->globals;
	qc::player_die_ax9 (game::self ());
	QCPP_DONEG ();
}
void player_touch ()
{
	float* const qg = qcvm->globals;
	qc::player_touch ();
	QCPP_DONEG ();
}
} // namespace qct
