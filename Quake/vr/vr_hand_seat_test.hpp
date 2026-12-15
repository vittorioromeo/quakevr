#pragma once
#ifndef QVR_NO_TESTS
namespace qvr
{
class SeatCtx;
namespace flatpress
{
bool checkReaches(const SeatCtx& a, const SeatCtx& b);
}
namespace lootbeams
{
bool checkSeats(const SeatCtx& a, const SeatCtx& b);
}
namespace playersteps
{
bool checkSeatSteps(const SeatCtx& first, const SeatCtx& second);
}
namespace modelcollide
{
bool checkSeatMotion(const SeatCtx& first, const SeatCtx& second);
}
namespace ragdoll
{
bool checkSeatLead(const SeatCtx& first, const SeatCtx& second);
}
namespace foegrab
{
bool checkSeatPins(const SeatCtx& first, const SeatCtx& second);
}
} // namespace qvr
#endif
