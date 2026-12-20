#pragma once
#include "vr_agarmor.hpp"
#include <glm/vec3.hpp>
namespace qvr::posestudio::pages
{
struct Choice
{
    int  from{0};       // the entity it was read from (0: none yet)
    bool edited{false}; // kind or weapons changed since (Respawn makes them)
    int  kind{-1};      // toolgun::armed's
    int  weapon{-1}, weapon2{0};
    int  bayonet{0}; // 0 as spawned, 1 on (where one fits), 2 off: kept on the subject each frame
    int  armour{0}, pieces{agarmor::allPieces};
    int  piece{0}; // the piece < Piece > picks
    int  respawns{0};
};


namespace hosted
{
struct Sample
{
    glm::vec3 origin{};
    int       weapon{};
    bool      aiming{}, valid{};
};
struct Subject
{
    int (&previewKind)(int ent);
    void (&removePreview)(int seat, int ent);
    int (&addPreview)(int kind, int first, int second, const glm::vec3& at, float yaw);
    void (&holdPreview)(int ent, float yaw, bool aimed, const glm::vec3& at);
    Sample (&sample)(int ent);
    void (&seed)(int ent, Choice& choice);
    int (&replace)(int seat, int ent, const Choice& choice);
    void (&stop)(int aimedEnt, int dazzleEnt);
    void (&hold)(int ent, bool aimed, bool dazzle, glm::vec3 at, int bayonet, int& aimedEnt, int& dazzleEnt);
};
} // namespace hosted
} // namespace qvr::posestudio::pages
