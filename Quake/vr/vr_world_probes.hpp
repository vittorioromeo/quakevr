#pragma once
#include <glm/fwd.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::stealth
{
struct Ride;
}
namespace qvr::seatobs
{
struct WorldProbes
{
    struct Carve
    {
        int (&pending)();
        int (&pendingStep)();
        int (*carved)();
        za::U64 (*planHash)();
    } carve;
    struct Chunks
    {
        void (&clear)();
        void (&launch)(const glm::vec3&);
        void (&report)(int drawn, int trails, int lights, int health, int fireballs);
    } chunks;
    struct DebugDraw
    {
        int (&liftDirection)(int num);
        stealth::Ride (&ride)(int num, bool monster);
        void (&meters)(const glm::vec3&);
    } debug;
    void (&relay)(za::FunctionRef<void(bool, const char*)>);
};
} // namespace qvr::seatobs
