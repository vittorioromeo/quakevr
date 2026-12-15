#pragma once
namespace qvr::seatobs
{
struct Identity
{
    int  entity{};
    int  colors{};
    char name[32]{};
};
Identity identity(int seat);
bool     localHands(int seat, int entity);
float    shells(int seat);
bool     lamp(int seat, float& distance);
bool     sendLookMessages();
} // namespace qvr::seatobs
