#pragma once
#include <glm/vec3.hpp>
struct edict_s;
namespace qvr::modelcollide
{
enum class ModelcollideKind
{
    None,
    Monster,
    Object
};

struct Host
{
    bool (&kind)(int num, bool brush, bool small, ModelcollideKind& out, bool* alive);
    bool (&liveMonster)(int num);
    bool (&restsOnHand)(int seat, int num, int hand);
};
struct Contact
{
    int       entity{};
    glm::vec3 offset{0.f};
};
Contact contactFor(const edict_s* player, int hand);
Contact localContact(int seat, int hand);
} // namespace qvr::modelcollide
