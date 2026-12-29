// decls/vr_embed.h -- the game functions of vr_embed_1108_test.cpp ... vr_embed_test.cpp (5 files): each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void VR_ET_To (float);
void VR_ET_Clean ();
void VR_ET_NextCase ();
game::Ent VR_ET_ThrowSword (game::Ent self, float, glm::vec3, glm::vec3, glm::vec3, float);
game::Ent VR_ET_ThrowAxe (game::Ent self, glm::vec3, glm::vec3, float);
game::Ent VR_ET_SwordAt (game::Ent self, glm::vec3, float, float);
float VR_ET_Resolved (game::Ent);
game::Ent VR_ET_Grunt (float);
glm::vec3 VR_ET_Chest (game::Ent);
glm::vec3 VR_ET_FaceWall (game::Ent self, float);
void VR_ET_CheckTip (game::Ent);
void VR_ET_Step ();
void VR_ET_Kinds (game::Ent self);
void VR_ET_View (game::Ent, glm::vec3, float, float);
void VR_ET_Scene ();
void VR_ET_AfterLoad ();
void VR_EH_Give (game::Ent self, float, float);
void VR_EH_HandTo (glm::vec3, float);
game::Ent VR_EH_Blade (game::Ent self);
glm::vec3 VR_EH_Target (game::Ent);
float VR_EH_Blow (float, float, float, float, float);
void VR_EH_ClearGibs ();
void VR_EH_NextCase (game::Ent self);
void VR_EH_Step ();
void VR_EH_Scene ();
glm::vec3 VR_EM_InHand (game::Ent self, glm::vec3);
float VR_EM_Speed (game::Ent);
void VR_EM_Walk (game::Ent self, glm::vec3);
float VR_EM_Blow (float, float, float);
void VR_EM_NextCase (game::Ent self);
void VR_EM_Step ();
void VR_EM_Scene ();
game::Ent VR_ETS_Gib (game::Ent, glm::vec3);
glm::vec3 VR_ETS_OnLine (game::Ent self, float);
void VR_ETB_Step ();
game::Ent VR_ETS_Head (game::Ent, glm::vec3);
game::Ent VR_ETS_Gripped ();
glm::vec3 VR_ETS_Side (glm::vec3);
glm::vec3 VR_ETS_OffHandOn (game::Ent, float, float);
float VR_ETS_OffHandStep (game::Ent, float, float);
void VR_ETS_PutOn (game::Ent, float);
void VR_ETS_Blow (game::Ent, game::Ent, float, float);
float VR_ETS_Off (game::Ent, game::Ent);
game::Ent VR_ETS_LetGo (game::Ent self, game::Ent, glm::vec3, glm::vec3);
void VR_ETS_Contact (game::Ent self, game::Ent, glm::vec3, float);
void VR_ETS_ToEmbedOff (game::Ent self, game::Ent);
void VR_ETS_Step ();
game::Ent VR_ETW_Blade (game::Ent self, game::Ent);
void VR_ETW_Step ();
void VR_EF_Pull (game::Ent self, game::Ent, float, float);
void VR_EF_Step ();
void VR_EC_Next (game::Ent self);
void VR_EC_Again (game::Ent self, game::Str);
void VR_EC_Step ();
game::Ent VR_LA_Gib (game::Ent self);
void VR_LA_Again (game::Ent self, game::Str);
void VR_LA_Next (game::Ent self);
void VR_LA_Step ();
float VR_FS_Deg (float);
void VR_FS_Step (game::Ent self);
void VR_Embed_TestFrame ();
float VR_EE_Blades ();
void VR_EE_Verdict ();
void VR_EE_NextCase (game::Ent self);
void VR_EE_Stab (float, float);
void VR_EE_Teleport (game::Ent, glm::vec3);
void VR_EE_InHand (game::Ent self, game::Str);
void VR_EE_Step ();
void VR_EE_Rest ();
void VR_EE_Scene ();
void VR_EE_After (game::Ent self);
void VR_EE_Heavy ();
float VR_EE_Frame (game::Ent);
void VR_EE_Ask (float);
void VR_E8_Begin ();
void VR_E8_Next (game::Ent self);
void VR_E8_Step ();
void VR_E9_Begin ();
void VR_E9_Next (game::Ent self);
void VR_E9_Step ();
void VR_EP_Begin ();
void VR_EP_Next (game::Ent self);
game::Ent VR_EP_Crate (float, float);
void VR_EP_Step ();
void VR_EQ_Begin ();
float VR_EQ_Across (game::Ent self, game::Ent);
void VR_EQ_Crate ();
void VR_EQ_Gib ();
void VR_EQ_Step ();
} // namespace qc
