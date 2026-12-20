#pragma once
// Campaign-only state. References are bound once at startup. No player, VM
// field pointer or arena offer survives a call here.
namespace qvr::arenacards
{
struct Offer;
}
namespace qvr::solo
{
enum class Gear
{
    Lamp,
    SawCord
};
struct Meter
{
    bool (&readSpent)(float&);
    bool (&writeSpent)(float);
    float (&takeEarned)();
    bool (&gesture)(float& blow, bool (&held)[2], bool includeBodies);
};
struct Cards
{
    bool (&canOffer)();
    int (&poll)(arenacards::Offer&, int pick, bool countHeld, bool& accepted);
    bool (&debugOffer)();
};
struct Session
{
    bool (&read)(int seat, Gear gear, unsigned& value);
    void (&write)(int seat, Gear gear, unsigned value);
    const Meter& meter;
    const Cards& cards;
};
#ifdef QVR_SERVER_TU
extern const Meter meter;
extern const Cards cards;
void               registerHost();
#endif
#ifndef QVR_CLIENT_TU
void attach(const Session&);
#endif
[[nodiscard]] const Session& session();
} // namespace qvr::solo
