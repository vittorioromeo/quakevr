#pragma once
#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Bot poses belong to server simulation"
#endif
#include <glm/vec3.hpp>
namespace qvr::flatplay
{
// The server supplies the bot's own measurements and decisions. Standing hands use
// the level shoulder anchor, prone hands follow its drawn body. Slots use HAND_OFF / HAND_MAIN.
struct BotPoseIn
{
    glm::vec3 origin{0.f}; // its box's origin
    glm::vec3 eye{0.f};    // its eyes (origin + view_ofs)
    glm::vec3 aim{0.f};    // its view's angles
    glm::vec3 target{0.f}; // what it aims at (the guns turn to it, the swing comes down on it)
    bool      hasTarget{false};
    int       slot[2]{-1, -1}; // the Weapon Offsets slot each hand's weapon has (-1: an empty hand)
    double    now{0.0};        // the server's time
    double    swingAt{-1e9};   // when its main hand's overhead swing began (the server's time)
    float     windup{0.f}; // seconds its swing is held raised at the top beyond a player's (its telegraph, by skill)
    float     parry{0.f};  // its main hand's share of the parry's guard (0..1, the AI eases it)
    float     eyeHeight{1.75f}; // its standing eye height (metres): its arms' length with it
    // (botliearms) Lying down's share (0..1, eased: its prone box): its hands then off its lying body's shoulders (laid
    // under and behind `drawnEye`, the head every client draws) at flat-screen play's lying-down gun pose
    // (vr_flat_gun_*_prone), not reaching up to where a standing body's would be.
    float     lying{0.f};
    glm::vec3 drawnEye{0.f};
};
struct BotPoseOut
{
    glm::vec3 pos[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 rot[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    int       swingPhase{0}; // the main hand's swing: 0 none, 1 the windup (strikes nothing), 2 the strike and after it
};
void poseBot(const BotPoseIn& in, BotPoseOut& out);

} // namespace qvr::flatplay
