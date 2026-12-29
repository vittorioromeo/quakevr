// decls/vr_mg3_shub.h -- the game functions of vr_mg3_shub.cpp, vr_mg3_shub_test.cpp, vr_mg3_shub_zombie.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float MG3_Shub_Available ();
float MG3_Shub_Is (game::Ent);
float MG3_Shub_IsChild (game::Ent);
float MG3_SZombie_Is (game::Ent);
float MG3_FlatDot (glm::vec3, glm::vec3);
void MG3_Shub_Beam (game::Ent self, float, float, glm::vec3, glm::vec3);
void MG3_Shub_Blast (glm::vec3);
void MG3_Shub_CountMonster ();
void oldnew_attack (game::Ent);
void oldnew_finale_1 (game::Ent self);
void MG3_Shub_ThrowGibVec (glm::vec3, glm::vec3);
void oldnew_finale_4 ();
void oldnew_cleanup_think ();
void oldnew_cleanup_zombies ();
void oldnew_cleanup ();
void MG3_Shub_Wave (game::Str);
void oldnew_pain (game::Ent, float);
void monster_oldone_new_precache ();
void monster_oldone_new (game::Ent self);
void oldnew_spam_think2 ();
void oldnew_spam_think (game::Ent self);
void oldnew_spam_touch ();
void oldnew_spam_shot (game::Ent self, glm::vec3);
float MG3_Shub_SpamStep (float);
void spammer_think (game::Ent self);
void spawn_spammer (game::Ent self);
void oldnew_swipe ();
void spawn_swiper (game::Ent self);
void blast_touch ();
void blast ();
void eye_die (game::Ent self);
void tdeath_boss_touch ();
void spawn_boss_tdeath (glm::vec3, game::Ent);
game::Ent MG3_Shub_TurretEye (game::Ent self, glm::vec3, float);
void spawn_blaster (game::Ent self);
void spawn_vortex (game::Ent self);
void eye_chase (game::Ent self);
void eye_pain (game::Ent self, game::Ent, float);
void eye_touch ();
game::Ent MG3_Shub_SeekerEye (game::Ent self, glm::vec3);
void spawn_eye (game::Ent self);
void sphere_mis_touch ();
void actual_sphere ();
void spawn_sphere_manager (game::Ent self, float);
void sphere_chunk ();
void spawn_sphere_chunk_manager (game::Ent self, float);
void auto_gun (glm::vec3, float);
void oldnew_autogun_check (float, float, float);
void MG3_Shub_GrenadeHit ();
void monster_shub_eye (game::Ent self);
void monster_shub_seeker (game::Ent self);
glm::vec3 MG3_Shub_SphereDir (float);
void info_szombie_spawn (game::Ent self);
void MG3_SZombie_Precache ();
void MG3_SZombie_Setup (game::Ent self, glm::vec3);
void MG3_SZombie_Raise ();
void monster_szombie (game::Ent self);
void breakable_stop (game::Ent self);
void breakable_pain (game::Ent self, game::Ent, float);
void func_breakable (game::Ent self);
void MG3_ST_Total ();
void MG3_ST_TargetUse ();
float MG3_ST_Count (game::Str);
void MG3_ST_Report ();
game::Ent MG3_ST_Shub (game::Ent);
void MG3_ST_Wake (game::Ent, game::Ent);
float MG3_ST_KillChildren (game::Ent, float);
void MG3_ST_Attacks (game::Ent self, float, float);
void MG3_ST_Mark ();
float MG3_ST_Made (float, float, float, float, float);
game::Str MG3_ST_MadeStr ();
void MG3_ST_PhaseStep ();
void MG3_ST_EndStep ();
float MG3_ST_SZombies (float);
void MG3_ST_ZombieStep ();
void MG3_ST_DummyStep ();
void MG3_ShubTestFrame ();
} // namespace qc
