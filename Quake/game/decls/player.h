// decls/player.h -- the game functions of player.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void player_stand1 (game::Ent self, float);
void player_run (game::Ent self, float);
void player_run_no_arg (game::Ent self);
void doThinkArgFn ();
void doThink2ArgFn ();
void setThink (game::Ent self, float, game::Fn);
void setThinkWithArg (game::Ent self, float, float, game::Fn);
void setThink2 (game::Ent self, float, game::Fn);
void setThink2WithArg (game::Ent self, float, float, game::Fn);
void setHandThinkWithArg (game::Ent self, float, float, game::Fn);
void setHandThink (game::Ent self, float, float, game::Fn);
void player_shot_pace (game::Ent self, float);
void player_shot1 (game::Ent self, float);
void player_shot2 (game::Ent self, float);
void player_shot3 (game::Ent self, float);
void player_shot4 (game::Ent self, float);
void player_shot5 (game::Ent self, float);
void player_shot6 (game::Ent self, float);
void player_axe1 (game::Ent self, float);
void player_axe2 (game::Ent self, float);
void player_axe3 (float);
void player_axe4 (game::Ent self, float);
void player_axeb1 (game::Ent self, float);
void player_axeb2 (game::Ent self, float);
void player_axeb3 (float);
void player_axeb4 (game::Ent self, float);
void player_axec1 (game::Ent self, float);
void player_axec2 (game::Ent self, float);
void player_axec3 (float);
void player_axec4 (game::Ent self, float);
void player_axed1 (game::Ent self, float);
void player_axed2 (game::Ent self, float);
void player_axed3 (float);
void player_axed4 (game::Ent self, float);
void player_grapple1 (game::Ent self, float);
void player_grapple2 (game::Ent self, float);
void player_grapple3 (game::Ent self, float);
void player_grapple4 (game::Ent self, float);
void player_grapple5 (game::Ent self, float);
void player_nail_BaseImpl (float, float, float, game::Fn, float, game::Fn);
void player_nail_Impl (float, float, float, game::Fn);
void player_nail1 (float);
void player_nail2 (float);
void player_lava_nail_Impl (float, float, float, game::Fn);
void player_lava_nail1 (float);
void player_lava_nail2 (float);
float player_light_Impl (game::Ent self, float, float, game::Fn);
void player_light1 (float);
void player_light2 (float);
void player_hammer1 (game::Ent self, float);
void player_hammer2 (game::Ent self, float);
void player_hammer3 (game::Ent self, float);
void player_hammer4 (float);
void player_hammer5 (game::Ent self, float);
void player_hammer6 (game::Ent self, float);
void player_mjolnir1 (game::Ent self, float);
void player_mjolnir2 (game::Ent self, float);
void player_mjolnir3 (game::Ent self, float);
void player_mjolnir4 (float);
void player_mjolnir5 (game::Ent self, float);
void player_mjolnir6 (game::Ent self, float);
void player_laser_Impl (game::Ent self, float, float, game::Fn, float, float);
void player_laser1 (game::Ent self, float);
void player_laser2 (game::Ent self, float);
void player_laser3 (game::Ent self, float);
void player_laser4 (game::Ent self, float);
void player_rocket1 (game::Ent self, float);
void player_rocket2 (game::Ent self, float);
void player_rocket3 (game::Ent self, float);
void player_rocket4 (game::Ent self, float);
void player_rocket5 (game::Ent self, float);
void player_rocket6 (game::Ent self, float);
void PainSound (game::Ent self);
void player_pain (game::Ent self, game::Ent, float);
void DeathBubblesSpawn (game::Ent self);
void DeathBubbles (game::Ent self, float);
void DeathSound (game::Ent self);
void PlayerDead (game::Ent self);
glm::vec3 VelocityForDamage (game::Ent self, float);
void ThrowGib (game::Ent self, game::Str, float);
void HeadThink (game::Ent self);
void ThrowHead (game::Ent self, game::Str, float);
void GibPlayer (game::Ent self);
void PlayerDie ();
void set_suicide_frame (game::Ent self);
void player_touch ();
} // namespace qc
