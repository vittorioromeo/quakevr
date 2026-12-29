// decls/copper_cu_t.h -- the game functions of copper/cu_t_ctrl.cpp ... copper/cu_t_void.cpp (4 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_teleport_flash (game::Ent self);
void cu_teleport_flasher (game::Ent self);
void cu_teleport_flash_delay (game::Ent self, float);
void cu_teleport_enter_limbo (game::Ent, game::Ent, float, float);
void cu_teleport_exit_limbo (game::Ent self, game::Ent);
void cu_teleport_limbo_think ();
float cu_teleport_check_for_client (game::Ent self, game::Ent);
void cu_teleport (game::Ent, game::Ent, float, float);
void cu_tpush_touch (game::Ent self);
void cu_spawn_tpush (game::Ent, game::Ent);
void cu_tdeath_touch ();
game::Ent cu_spawn_tdeath (glm::vec3, game::Ent);
void cu_teleport_touch ();
void cu_info_teleport_destination (game::Ent self);
float cu_teleport_target_acton (int);
float cu_teleport_target_check (game::Ent self, game::Ent);
void cu_teleport_target_use ();
void cu_info_teleport_target (game::Ent self);
void cu_teleport_hum (game::Ent self);
void cu_teleport_use (game::Ent self);
void cu_teleport_reactivate (game::Ent self);
void cu_trigger_teleport_setup (game::Ent self);
void cu_trigger_teleport (game::Ent self);
void cu_trigger_teleport_box (game::Ent self);
void cu_GotoNextMap ();
void cu_ExitIntermission ();
void cu_ClearItemEffects (game::Ent);
void cu_RestoreItemEffects (game::Ent);
game::Ent cu_LoopIntermissions ();
game::Ent cu_FindIntermission ();
game::Ent cu_FindNextIntermission (game::Ent);
game::Ent cu_FindPreviousIntermission (game::Ent);
void cu_move_player_to_intermission (game::Ent, game::Ent);
void cu_move_player_to_next_intermission (game::Ent self);
void cu_move_player_to_previous_intermission (game::Ent self);
void cu_move_players_to_intermission ();
void cu_execute_changelevel ();
float cu_changelevel_check_coop ();
void cu_changelevel_do (game::Ent self);
void cu_changelevel_touch ();
void cu_trigger_changelevel (game::Ent self);
void cu_target_changelevel (game::Ent self);
void cu_info_intermission (game::Ent self);
void cu_trigger_relay_msg (game::Ent self);
void cu_trigger_relay_release ();
void cu_trigger_relay_use ();
void cu_trigger_relay (game::Ent self);
float cu_target_state_compare (game::Ent self, game::Ent);
void cu_target_state_use ();
void cu_target_state (game::Ent self);
void cu_target_lock_do (game::Str, float);
void cu_lock_targets ();
void cu_unlock_targets ();
void cu_target_lock_use ();
void cu_target_lock (game::Ent self);
void cu_counter_reset (game::Ent self);
void cu_counter_use ();
void cu_trigger_counter (game::Ent self);
void cu_timer_think ();
void cu_timer_use ();
void cu_trigger_timer (game::Ent self);
void cu_target_playercount_go ();
void cu_target_playercount_go_delay ();
void cu_target_playercount_use ();
void cu_target_playercount (game::Ent self);
void cu_TintScreen (game::Ent, float);
void cu_TintScreenColor (game::Ent, float, glm::vec3);
void cu_void_unplunge (game::Ent);
float cu_void_salvation (game::Ent, game::Ent);
void cu_void_func_touch ();
void cu_void_fall_hitbottom ();
void cu_void_fall_unplunge ();
void cu_void_fallthink ();
void cu_player_void_monitor_think (game::Ent self);
void cu_player_spawn_void_monitor (game::Ent self);
void cu_void_trigger_touch ();
game::Ent cu_void_find_teleport (game::Ent);
void cu_void_lock (game::Ent self, float);
void cu_func_void (game::Ent self);
} // namespace qc
