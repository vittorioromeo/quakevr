// decls/ad_client.h -- the game functions of ad/ad_client.cpp ... ad/ad_client_power.cpp (10 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_mapvar_setuparray ();
float ad_query_mapvar (float);
void ad_update_mapvar (float, float);
void ad_mapvar_range (glm::vec3);
void ad_trigger_mapvar_base_use ();
void ad_trigger_mapvar_base (game::Ent self);
void ad_trigger_mapvar_query (game::Ent self);
void ad_trigger_mapvar_update (game::Ent self);
void ad_trigger_mapvar_toggle (game::Ent self);
void ad_trigger_mapvar_multiple_fire ();
void ad_trigger_mapvar_multiple ();
void ad_ResetDebuffScreen (game::Ent);
void ad_ResetDebuffBurning (game::Ent);
void ad_ResetDebuffRotting (game::Ent);
void ad_ResetDebuffPoisoned (game::Ent);
void ad_ResetDebuffBleeding (game::Ent);
void ad_ResetDebuffSystem (game::Ent);
void ad_ClientDeBuff ();
void ad_BleedDeBuff (game::Ent);
void ad_RotDeBuff (game::Ent, float);
void ad_BurnDeBuff (game::Ent self, game::Ent);
void ad_PoisonDeBuff (game::Ent);
void ad_ApplyFireDmg (game::Ent, float, float);
void ad_ResetPowerInvRing (game::Ent, float);
void ad_ResetPowerPent (game::Ent, float);
void ad_ResetPowerEnvSuit (game::Ent, float);
void ad_ResetPowerQuad (game::Ent, float);
void ad_ResetPowerSharp (game::Ent, float);
void ad_ResetPowerPiercer (game::Ent, float);
void ad_ResetPowerLavaShield (game::Ent, float);
void ad_ResetPowerAirTank (game::Ent, float);
void ad_ResetPowerBlastbelt (game::Ent, float);
void ad_ResetPowerJumpBoots (game::Ent, float);
void ad_ResetPowerSystem (game::Ent, float, float);
void ad_PlayLavaShieldSound (game::Ent);
void ad_PlayBlastBeltSound (game::Ent);
void ad_PlayPentagramSound (game::Ent);
void ad_func_ghook_touch ();
void ad_func_ghook_think (game::Ent self);
void ad_func_ghook_setup (game::Ent self);
void ad_func_ghook_on (game::Ent self);
void ad_func_ghook_off (game::Ent self);
void ad_func_grapplehook ();
void ad_Client_SetEvilSkill ();
void ad_Client_SyncEvilmode ();
float ad_Client_QueryEvilmode ();
void ad_GotoNextMap ();
game::Ent ad_SelectSpawnPoint ();
void ad_Client_LadderSounds (game::Ent);
void ad_ClientObituary (game::Ent, game::Ent);
void ad_FinishIntermissionCamera ();
void ad_NextIntermissionCamera ();
void ad_StartIntermissionCamera ();
void ad_info_null (game::Ent self);
void ad_info_target ();
void ad_info_skyroom (game::Ent self);
void ad_info_notnull ();
void ad_info_player_start (game::Ent self);
void ad_info_player_startdev (game::Ent self);
void ad_info_player_start2 (game::Ent self);
void ad_info_player_coop (game::Ent self);
void ad_info_player_deathmatch (game::Ent self);
void ad_info_teleport_angle (game::Ent self);
void ad_info_teleport_convert_updown (game::Ent self);
void ad_info_teleport_destination (game::Ent self);
void ad_info_teleportinstant_dest (game::Ent self);
void ad_info_camera_destination (game::Ent self);
void ad_info_intermission (game::Ent self);
void ad_info_command_use (game::Ent self);
void ad_info_command (game::Ent self);
void ad_info_multispawn (game::Ent self);
void ad_func_hordespawn (game::Ent self);
} // namespace qc
