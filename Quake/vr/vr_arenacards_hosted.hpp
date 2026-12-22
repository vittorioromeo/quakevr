#pragma once
#include <glm/vec3.hpp>
namespace qvr::arenacards
{
constexpr int maxCards = 8; // the game's pool (Quake/game/vr_arena_perks.cpp)
struct Card
{
    int       bit{0};
    char      name[32]{};
    char      what[96]{};
    char      model[64]{};
    glm::vec3 colour{0.5f};
};

struct Offer
{
    int  serial{0}; // the QC's offer shown (0: none)
    int  count{0};
    Card cards[maxCards];
    char title[48]{};
    int  held{0}; // the perks the run holds, and the pool's size (the footer)
    int  pool{maxCards};
};
} // namespace qvr::arenacards
