// game_consts.h -- the QuakeC constants the translation read through a merged immediate (a global that
// shared the value), named from the QuakeC comments: written by Misc/quakevr/game_consts.py (GAME_CPP_IDIOMS.md
// step 4); each the value the engine stores in that global at load. Do not edit by hand.
#pragma once

namespace qk
{

inline constexpr float AD_PLASMAGUN_REFIRE = 0.200000003f;
inline constexpr float DAMAGE_AIM = 2.0f;
inline constexpr float EF_MUZZLEFLASH = 2.0f;
inline constexpr float FL_CLIENT = 8.0f;
inline constexpr float FL_GODMODE = 64.0f;
inline constexpr float FL_MONSTER = 32.0f;
inline constexpr float FL_NOTARGET = 128.0f;
inline constexpr float FL_ONGROUND = 512.0f;
inline constexpr float QVR_AGS_LIGHTNING = 2.0f;
inline constexpr float QVR_AGS_NAIL = 1.0f;
inline constexpr float QVR_AGS_SPLASH = 4.0f;
inline constexpr float QVR_HITKIND_SHOT = 5.0f;
inline constexpr float QVR_HITKIND_SPLASH = 6.0f;
inline constexpr float QVR_WPNFLAG_SAW_RUNNING = 4.0f;
inline constexpr float QVR_WPNFLAG_USE_SECONDARY_AMMO = 1.0f;
inline constexpr float SOLID_TRIGGER = 1.0f;
inline constexpr float VR_ADMELEE_DGUARD = 4.0f;
inline constexpr float VR_ADMELEE_PHANTOM = 7.0f;
inline constexpr float VR_AGG_CAT_GUN = 1.0f;
inline constexpr float VR_AGG_CAT_PROP = 2.0f;
inline constexpr float VR_AGG_KIND_PRE = 1.0f;
inline constexpr float VR_AGG_KIND_WINDUP = 2.0f;
inline constexpr float VR_AGG_M_DELAY = 1.0f;
inline constexpr float VR_AGG_M_GUARD = 2.0f;
inline constexpr float VR_AGG_M_WINDUP = 4.0f;
inline constexpr float VR_AGG_RAISED = 2.0f;
inline constexpr float VR_AGG_REACTING = 1.0f;
inline constexpr float VR_AGG_SHOULDER = 0.200000003f;
inline constexpr float VR_AGK_TUG_EASE = 0.25f;
inline constexpr float VR_AGPAR_R = 5.0f;
inline constexpr float VR_AGPAR_SWING = 1.20000005f;
inline constexpr float VR_AGP_ANCHOR = 64.0f;
inline constexpr float VR_AGP_BODY = 32.0f;
inline constexpr float VR_AGP_CAST = 5.0f;
inline constexpr float VR_AGP_CAST_HOLD = 0.449999988f;
inline constexpr float VR_AGP_CAST_LOWER = 0.300000012f;
inline constexpr float VR_AGP_CAST_RAISE = 0.300000012f;
inline constexpr float VR_AGP_FIXED = 1.0f;
inline constexpr float VR_AGP_LEFT = 2.0f;
inline constexpr float VR_AGP_LEFTWPN = 8.0f;
inline constexpr float VR_AGP_POLE_SPAN = 11.0f;
inline constexpr float VR_AGP_PUNCH = 1.0f;
inline constexpr float VR_AGP_REACH = 128.0f;
inline constexpr float VR_AGP_SAW_REACH = 0.899999976f;
inline constexpr float VR_AGP_SAW_REACH_R = 0.920000017f;
inline constexpr float VR_AGP_SHOVE = 4.0f;
inline constexpr float VR_AGP_SHOVE_BACK = 0.159999996f;
inline constexpr float VR_AGP_SHOVE_PUSH = 0.119999997f;
inline constexpr float VR_AGP_SHOVE_RECOVER = 0.100000001f;
inline constexpr float VR_AGP_SHOVE_WIND = 0.180000007f;
inline constexpr float VR_AGP_SWING = 2.0f;
inline constexpr float VR_AGP_THRUST = 6.0f;
inline constexpr float VR_AGP_TWO = 16.0f;
inline constexpr float VR_AG_CODE_ADMELEE = 110.0f;
inline constexpr float VR_AG_CODE_DAGGER = 105.0f;
inline constexpr float VR_AG_CODE_HKSWORD = 104.0f;
inline constexpr float VR_AG_CODE_PLASMAGUN = 103.0f;
inline constexpr float VR_AG_CODE_SHADOWAXE = 101.0f;
inline constexpr float VR_AG_CODE_SPEAR = 106.0f;
inline constexpr float VR_AG_CODE_WIDOWMAKER = 102.0f;
inline constexpr float VR_AG_DZT_GUN = 4.0f;
inline constexpr float VR_AG_DZT_GUNTURN = 5.0f;
inline constexpr float VR_AG_DZT_STRETCH = 7.0f;
inline constexpr float VR_AG_DZT_TURN = 1.0f;
inline constexpr float VR_AG_DZT_TURNVEC = 6.0f;
inline constexpr float VR_AG_EF_HELD = 128.0f;
inline constexpr float VR_AG_FALL_STRUCK = 1.0f;
inline constexpr float VR_AG_MSP_BAND = 64.0f;
inline constexpr float VR_AG_PICKUP_REACH = 40.0f;
inline constexpr float VR_AG_PROBE = 12.0f;
inline constexpr float VR_AG_SAFE_DIST = 180.0f;
inline constexpr float VR_AG_STRIKE_DISARM = 2.0f;
inline constexpr float VR_AG_STRIKE_PARRY = 1.0f;
inline constexpr float VR_AG_STRIKE_R = 5.0f;
inline constexpr float VR_AG_STUCK = 2.5f;
inline constexpr float VR_AG_TAKE_FRAME = 0.100000001f;
inline constexpr float VR_AG_TAKE_UP = 0.0700000003f;
inline constexpr float VR_AG_TRY_DISARMED = 4.0f;
inline constexpr float VR_AG_TRY_HELD = 2.0f;
inline constexpr float VR_AG_TRY_MET = 1.0f;
inline constexpr float VR_AG_TUG_COOL = 0.800000012f;
inline constexpr float VR_AG_XPARTS = 10.0f;
inline constexpr float VR_AM_A_TAKE = 4.0f;
inline constexpr float VR_AM_DCROSSBOW = 5.0f;
inline constexpr float VR_AM_DGUARD = 4.0f;
inline constexpr float VR_AM_ENFORCER = 1.0f;
inline constexpr float VR_AM_KNIGHT = 2.0f;
inline constexpr float VR_ATT_BAYONET = 1.0f;
inline constexpr float VR_DV_DISARM = 2.0f;
inline constexpr float VR_ESHOVE_HEIGHT = 48.0f;
inline constexpr float VR_HANDFREE_LOCKED = 4.0f;
inline constexpr float VR_HAND_FIELD = 1.0f;
inline constexpr float VR_MTHING_CLUB = 5.0f;
inline constexpr float VR_MTHING_NONE = 4.0f;
inline constexpr float VR_SAW_TICK = 0.100000001f;
inline constexpr float VR_SWORDKIND_DAGGER = 12.0f;
inline constexpr float VR_SWORDKIND_SPEAR = 13.0f;

} // namespace qk
