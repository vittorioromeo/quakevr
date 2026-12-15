#pragma once
namespace qvr::playersteps
{
struct Contact
{
    bool deep, sliding;
};
Contact hosted(int seat);
bool    localStep(int seatIndex, int ent, bool suppressed);
} // namespace qvr::playersteps
